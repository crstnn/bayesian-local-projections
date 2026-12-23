"""Validate a run request and convert it into the inputs of the MATLAB Coder
entry point. Everything the generated code would reject (it calls error(),
which can abort a standalone process) is checked here first."""

from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass
from typing import Any

import numpy as np

from .options import (
    MAX_CONTROLS,
    MAX_OBSERVATIONS,
    MAX_OUTLIERS,
    MAX_RESPONSES,
    MIN_TRANSITION_VALUES,
    REGIMES_MEMORY_LIMIT_MB,
    THRESHOLD_PCT_RANGE,
    ModelOptions,
    OptionsError,
    lost_observations,
    min_observations,
    parse_options,
    regime_regressors,
    regimes_settings_vector,
    regimes_working_memory_mb,
    settings_vector,
)

# In the cache key, so stored results from an older layout or model are not served
# (3: the weak impact priors stay on without the informative one).
RESULT_VERSION = 3

# Larger values overflow in the estimation's products of series
MAX_ABSOLUTE_VALUE = 1e100
VALUES_TOO_LARGE_MESSAGE = "Some values are too large to estimate with. Rescale the series (e.g. to billions)."
# Sign asymmetry estimates a response to each sign of the shock
MIN_SHOCKS_OF_EACH_SIGN = 10
# Characters kept of a series' name and of its units
MAX_NAME_LENGTH = 60
MAX_UNITS_LENGTH = 40


class RequestError(ValueError):
    """User-facing validation error."""


@dataclass
class RunInputs:
    options: ModelOptions
    endog: np.ndarray       # T x N, proxied variable first when options.proxied
    shock: np.ndarray       # T
    bx: np.ndarray          # T x nbx
    sign_restr: np.ndarray  # N
    dummies: np.ndarray     # T x d, one impulse dummy per outlier date
    dummy_eq: np.ndarray    # N x d, 1 where a dummy enters a response's equation
    settings: list[float]
    response_names: list[str]
    response_units: list[str]
    shock_name: str
    control_names: list[str]
    periods: list[str]
    transition: np.ndarray | None = None  # T, the state-dependent model's transition variable
    transition_name: str = ""

    def cache_key(self) -> str:
        """Identifies the request: the same data, settings and labels give the same key."""
        digest = hashlib.sha256()
        arrays = [self.endog, self.shock, self.bx, self.sign_restr, np.asarray(self.settings), self.dummies,
                  self.dummy_eq]
        if self.transition is not None:
            arrays.append(self.transition)
        for array in arrays:
            digest.update(np.ascontiguousarray(array, dtype=float).tobytes())
            digest.update(str(array.shape).encode())
        labels = [self.response_names, self.response_units, self.shock_name, self.control_names, self.periods,
                  RESULT_VERSION]
        if self.transition is not None:
            labels += [self.options.model, self.options.proxied, self.transition_name]
        digest.update(json.dumps(labels).encode())
        return digest.hexdigest()


@dataclass
class Outlier:
    """An outlier date: a row of the sample, and the responses (numbered as in the request) it applies to."""
    row: int
    responses: list[int]


def parse_run_request(payload: Any) -> RunInputs:
    if not isinstance(payload, dict):
        raise RequestError("Request body must be a JSON object.")
    options = _options(payload)

    shock_raw = payload.get("shock") or {}
    responses_raw = payload.get("responses") or []
    controls_raw = payload.get("controls") or []
    if not isinstance(responses_raw, list) or not 1 <= len(responses_raw) <= MAX_RESPONSES:
        raise RequestError(f"Select between 1 and {MAX_RESPONSES} response variables.")
    if not isinstance(controls_raw, list) or len(controls_raw) > MAX_CONTROLS:
        raise RequestError(f"Select at most {MAX_CONTROLS} block exogenous controls.")
    # Each series is an object with its values (and optionally a name, units and impact sign).
    if not all(isinstance(series, dict) for series in [shock_raw, *responses_raw, *controls_raw]):
        raise RequestError("Each series must be a JSON object with its 'values'.")

    shock = _series_values(shock_raw.get("values"), "shock series")
    n_observations = shock.size
    if n_observations > MAX_OBSERVATIONS:
        raise RequestError(f"The sample has {n_observations} observations; the web tool allows at most "
                           f"{MAX_OBSERVATIONS}. Choose a shorter sample.")
    response_names = [_display_name(raw, f"response {i + 1}") for i, raw in enumerate(responses_raw)]
    control_names = [_display_name(raw, f"control {i + 1}") for i, raw in enumerate(controls_raw)]
    responses = [_series_values(raw.get("values"), name, n_observations)
                 for raw, name in zip(responses_raw, response_names)]
    controls = [_series_values(raw.get("values"), name, n_observations)
                for raw, name in zip(controls_raw, control_names)]

    impact_signs = _impact_signs(responses_raw)
    if options.prior == "uninformative":
        impact_signs = [0] * len(impact_signs)
    # The estimation treats the first response as the proxied one: the responses in that order
    proxied_first = _proxied_first_order(payload, options, len(responses))

    outliers = _outliers(payload.get("outliers"), n_observations, len(responses), options)
    dummies = np.zeros((n_observations, len(outliers)))
    dummy_eq = np.zeros((len(responses), len(outliers)))
    for column, outlier in enumerate(outliers):
        equation_rows = [proxied_first.index(response) for response in outlier.responses]
        dummies[outlier.row, column] = 1
        dummy_eq[equation_rows, column] = 1

    required_observations = min_observations(options, len(responses), len(controls), len(outliers))
    if n_observations < required_observations:
        raise RequestError(f"The sample has {n_observations} observations; these settings need at least "
                           f"{required_observations}. Use a longer sample, a shorter horizon or fewer "
                           "lags/variables.")
    _check_series(options, shock, responses, responses_raw, controls)

    transition, transition_name = None, ""
    if options.model == "regimes":
        transition, transition_name = _transition(payload, options, n_observations, len(responses), len(controls),
                                                  len(outliers))

    periods = payload.get("periods") or []
    if not isinstance(periods, list):
        raise RequestError("The dates must be a list.")
    if periods and len(periods) != n_observations:
        raise RequestError("The number of dates does not match the number of observations.")

    is_regimes = options.model == "regimes"
    return RunInputs(
        options=options,
        endog=np.column_stack([responses[i] for i in proxied_first]),
        shock=shock,
        bx=np.column_stack(controls) if controls else np.zeros((n_observations, 0)),
        sign_restr=np.array([impact_signs[i] for i in proxied_first], dtype=float),
        dummies=dummies,
        dummy_eq=dummy_eq,
        settings=regimes_settings_vector(options) if is_regimes else settings_vector(options),
        response_names=[response_names[i] for i in proxied_first],
        response_units=[str(responses_raw[i].get("units") or "")[:MAX_UNITS_LENGTH] for i in proxied_first],
        shock_name=_display_name(shock_raw, "shock"),
        control_names=control_names,
        periods=[str(period) for period in periods],
        transition=transition,
        transition_name=transition_name,
    )


def _options(payload: dict) -> ModelOptions:
    options_raw = payload.get("options") or {}
    if not isinstance(options_raw, dict):
        raise RequestError("Options must be a JSON object.")
    try:
        return parse_options({**options_raw, "frequency": payload.get("frequency", "q")})
    except OptionsError as error:
        raise RequestError(str(error)) from None


def _impact_signs(responses_raw: list[dict]) -> list[int]:
    signs = []
    for response in responses_raw:
        sign = response.get("impact_sign", 0)
        if sign not in (-1, 0, 1):
            raise RequestError("Impact sign restrictions must be +1, -1 or 0.")
        signs.append(sign)
    return signs


def _proxied_first_order(payload: dict, options: ModelOptions, n_responses: int) -> list[int]:
    """The responses' positions in the request, with the proxied one moved to the front."""
    order = list(range(n_responses))
    if not options.proxied:
        return order
    proxied_index = payload.get("proxied_index", 0)
    if not isinstance(proxied_index, int) or not 0 <= proxied_index < n_responses:
        raise RequestError("Choose which response variable the shock series proxies for.")
    order.remove(proxied_index)
    order.insert(0, proxied_index)
    return order


def _check_series(options: ModelOptions, shock: np.ndarray, responses: list[np.ndarray],
                  responses_raw: list[dict], controls: list[np.ndarray]) -> None:
    """What the estimation cannot handle in the series themselves."""
    if any(np.max(np.abs(series)) > MAX_ABSOLUTE_VALUE for series in [shock, *responses, *controls]):
        raise RequestError(VALUES_TOO_LARGE_MESSAGE)
    if np.ptp(shock) == 0:
        raise RequestError("The shock series is constant.")
    if options.sign_asymmetry:
        too_few_positive = np.sum(shock > 0) < MIN_SHOCKS_OF_EACH_SIGN
        too_few_negative = np.sum(shock < 0) < MIN_SHOCKS_OF_EACH_SIGN
        if too_few_positive or too_few_negative:
            raise RequestError(f"Sign asymmetry needs at least {MIN_SHOCKS_OF_EACH_SIGN} positive and "
                               f"{MIN_SHOCKS_OF_EACH_SIGN} negative shock observations.")
    for response, raw in zip(responses, responses_raw):
        if np.ptp(response) == 0:
            raise RequestError(f"'{_display_name(raw, 'response')}' is constant.")


def _transition(payload: dict, options: ModelOptions, n_observations: int, n_responses: int, n_controls: int,
                n_outliers: int) -> tuple[np.ndarray, str]:
    """The state-dependent model's transition variable and its name, checked against the threshold settings."""
    transition_raw = payload.get("transition") or {}
    if not isinstance(transition_raw, dict):
        raise RequestError("The transition variable must be a JSON object with its 'values'.")
    name = _display_name(transition_raw, "transition variable")
    transition = _series_values(transition_raw.get("values"), name, n_observations)
    if np.max(np.abs(transition)) > MAX_ABSOLUTE_VALUE:
        raise RequestError(VALUES_TOO_LARGE_MESSAGE)
    _check_threshold_settings(options, transition, name)
    _check_transition_variation(options, transition, name, n_responses, n_controls, n_outliers)
    memory_mb = regimes_working_memory_mb(options, n_observations, n_responses, n_controls)
    if memory_mb > REGIMES_MEMORY_LIMIT_MB:
        raise RequestError(
            f"This specification is too large to estimate the threshold in the web tool: it needs about "
            f"{memory_mb:,.0f} MB of working memory (the limit is {REGIMES_MEMORY_LIMIT_MB}). Use a shorter "
            "horizon or sample, fewer lags, responses or controls, or impose the threshold. The MATLAB code "
            "has no such limit.")
    return transition, name


def matlab_prctile(values: np.ndarray, percentile: float) -> float:
    """MATLAB's prctile for a vector: the sorted values sit at the percentiles
    100*(i - 0.5)/n, with linear interpolation between them and the minimum
    or maximum outside."""
    ordered = np.sort(np.asarray(values, dtype=float))
    percentiles_of_values = 100 * (np.arange(1, ordered.size + 1) - 0.5) / ordered.size
    return float(np.interp(percentile, percentiles_of_values, ordered))


def _check_threshold_settings(options: ModelOptions, transition: np.ndarray, name: str) -> None:
    """The checks blp_regimes_estimate.m makes with error(): a value (fixed
    threshold, or the informative prior's centre) must lie between the 10th and
    90th percentiles of the transition variable, counting the share of
    observations below it, with a tolerance of one observation."""
    regime_options = options.regimes
    assert regime_options is not None
    if np.std(transition) == 0:
        raise RequestError(f"The transition variable '{name}' is constant.")
    min_share, max_share = (percent / 100 for percent in THRESHOLD_PCT_RANGE)
    one_observation = 1 / transition.size

    def share_below(value: float) -> float:
        return float(np.sum(transition < value)) / transition.size

    def leaves_both_regimes(share: float) -> bool:
        return min_share - one_observation <= share <= max_share + one_observation

    estimated = regime_options.estimate_threshold
    distinct_values = np.unique(transition).size
    if estimated and distinct_values < MIN_TRANSITION_VALUES:
        raise RequestError(f"'{name}' has only {distinct_values} distinct values, too few to estimate a threshold "
                           f"(at least {MIN_TRANSITION_VALUES}). Impose the threshold instead, at a value between them.")

    lowest_percentile, highest_percentile = THRESHOLD_PCT_RANGE
    if estimated and regime_options.threshold_prior == "flat":
        # The flat prior searches between these percentiles (threshold_trim in blp_regimes_entry.m);
        # when they are equal the range is empty and the compiled code stops
        lowest = matlab_prctile(transition, lowest_percentile)
        highest = matlab_prctile(transition, highest_percentile)
        if lowest >= highest:
            raise RequestError(f"With the flat prior the threshold is searched between the {lowest_percentile:g}th and "
                               f"{highest_percentile:g}th percentiles of '{name}', and both are {lowest:g}: too many of "
                               "its values are equal. Use the informative prior, or impose the threshold.")

    if not estimated:
        given_as_value = regime_options.threshold == "value"
        if given_as_value:
            threshold = regime_options.threshold_value
            subject = f"An imposed threshold of {threshold:g}"
            hint = ""
        else:
            # blp_regimes_estimate.m only checks a value; a percentile of a variable with many
            # equal values (the median of a 0/1 indicator, say) can leave a regime empty too
            is_percentile = regime_options.threshold == "percentile"
            percentile = regime_options.threshold_value if is_percentile else 50.0  # the default is the median
            threshold = matlab_prctile(transition, percentile)
            subject = f"The {percentile:g}th percentile of '{name}' ({threshold:g}) as the threshold"
            hint = " Many of its values are equal: impose the threshold at a value between them instead."
        share = share_below(threshold)
        if not leaves_both_regimes(share):
            raise RequestError(f"{subject} has {100 * share:.1f}% of the observations of '{name}' below it; it must "
                               "be between 10% and 90%, so that each regime has at least 10% of the observations."
                               + hint)

    centre_given_as_value = (estimated and regime_options.threshold_prior == "informative"
                             and regime_options.prior_centre == "value")
    if centre_given_as_value:
        share = share_below(regime_options.prior_centre_value)
        if not leaves_both_regimes(share):
            raise RequestError(f"A prior centre of {regime_options.prior_centre_value:g} is at the "
                               f"{100 * share:.1f}th percentile of '{name}'; it must be between the 10th and 90th "
                               "percentiles.")


def _check_transition_variation(options: ModelOptions, transition: np.ndarray, name: str, n_resp: int,
                                n_controls: int, n_outliers: int) -> None:
    """Observations with equal values of the transition variable have equal
    regime weights, so they identify one set of coefficients, not two: each
    horizon's classical regression needs more observations away from the most
    common value than one regime has regressors, or the compiled code stops."""
    regressors_per_regime = regime_regressors(options, n_resp, n_controls)
    first_observation = lost_observations(options) - options.h_max
    for horizon in range(options.h_max + 1):
        sample = transition[first_observation:transition.size - horizon]
        has_classical_regression = sample.size > 2 * regressors_per_regime + n_outliers
        if not has_classical_regression:
            continue
        values, counts = np.unique(sample, return_counts=True)
        most_common_value, most_common_count = values[counts.argmax()], counts.max()
        observations_with_other_values = sample.size - most_common_count
        if observations_with_other_values <= regressors_per_regime:
            raise RequestError(
                f"'{name}' equals {most_common_value:g} in {most_common_count} of the {sample.size} observations "
                f"the model uses, which leaves {observations_with_other_values} with other values; these settings "
                f"need more than {regressors_per_regime}, so that both regimes can be told apart. Use a transition "
                "variable that varies more, or fewer lags, responses or controls.")


def _outliers(raw: Any, n_observations: int, n_responses: int, options: ModelOptions) -> list[Outlier]:
    """Outlier dates from the request, [{"index": row of the sample, "responses": [response numbers]}, ...]
    (both counted from 0, responses in the request's order)."""
    if raw is None:
        return []
    if not isinstance(raw, list) or len(raw) > MAX_OUTLIERS or not all(isinstance(entry, dict) for entry in raw):
        raise RequestError(f"Outlier dates must be a list of at most {MAX_OUTLIERS}.")
    first_usable_row = lost_observations(options)  # earlier dates are outside the longest horizon's sample
    outliers = []
    for entry in raw:
        row, responses = entry.get("index"), entry.get("responses")
        if type(row) is not int or not first_usable_row <= row < n_observations:
            raise RequestError(f"Each outlier date must be in the sample, after its first {first_usable_row} "
                               "observations (the lags and the maximum horizon, and one more with long differences).")
        if not _are_distinct_responses(responses, n_responses):
            raise RequestError("Choose at least one response variable for each outlier date.")
        outliers.append(Outlier(row, responses))
    rows = {outlier.row for outlier in outliers}
    if len(rows) != len(outliers):
        raise RequestError("Each outlier date can be listed only once.")
    return outliers


def _are_distinct_responses(responses: Any, n_responses: int) -> bool:
    """A non-empty list of response numbers, each in range and listed once."""
    if not isinstance(responses, list) or not responses:
        return False
    all_in_range = all(type(response) is int and 0 <= response < n_responses for response in responses)
    return all_in_range and len(set(responses)) == len(responses)


def _display_name(raw: dict, default: str) -> str:
    return str(raw.get("name") or default).strip()[:MAX_NAME_LENGTH] or default


def _series_values(values: Any, description: str, expected_length: int | None = None) -> np.ndarray:
    """A series from the request as an array; `description` names it in the error messages."""
    if not isinstance(values, list) or not values:
        raise RequestError(f"No values supplied for the {description}.")
    try:
        series = np.array(values, dtype=float)
    except (TypeError, ValueError):
        raise RequestError(f"The {description} contains non-numeric values.") from None
    if series.ndim != 1 or not np.all(np.isfinite(series)):
        raise RequestError(f"The {description} must be a list of finite numbers without gaps.")
    if expected_length is not None and series.size != expected_length:
        raise RequestError(f"The {description} has {series.size} observations but the shock series has "
                           f"{expected_length}.")
    return series
