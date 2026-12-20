"""Validate a run request and convert it into the inputs of the MATLAB Coder
entry point. Everything the generated code would reject (it calls error(),
which can abort a standalone process) is checked here first."""

from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass
from typing import Any

import numpy as np

from .options import MAX_CONTROLS, MAX_OBSERVATIONS, MAX_OUTLIERS, MAX_RESPONSES, MIN_TRANSITION_VALUES, REGIMES_MEMORY_LIMIT_MB, THRESHOLD_PCT_RANGE, ModelOptions, \
    OptionsError, regime_regressors, regimes_working_memory_mb, \
    lost_observations, min_observations, parse_options, regimes_settings_vector, settings_vector


# In the cache key, so results stored in an older layout are not served (2: serial correlation)
REGIMES_RESULT_VERSION = 2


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
        h = hashlib.sha256()
        arrays = [self.endog, self.shock, self.bx, self.sign_restr, np.asarray(self.settings), self.dummies,
                  self.dummy_eq]
        if self.transition is not None:
            arrays.append(self.transition)
        for arr in arrays:
            h.update(np.ascontiguousarray(arr, dtype=float).tobytes())
            h.update(str(arr.shape).encode())
        names = [self.response_names, self.response_units, self.shock_name, self.control_names, self.periods]
        if self.transition is not None:
            names += [self.options.model, self.transition_name, REGIMES_RESULT_VERSION]
        h.update(json.dumps(names).encode())
        return h.hexdigest()


def parse_run_request(payload: Any) -> RunInputs:
    if not isinstance(payload, dict):
        raise RequestError("Request body must be a JSON object.")
    options_raw = payload.get("options") or {}
    if not isinstance(options_raw, dict):
        raise RequestError("Options must be a JSON object.")
    try:
        options = parse_options({**options_raw, "frequency": payload.get("frequency", "q")})
    except OptionsError as exc:
        raise RequestError(str(exc)) from None

    shock_raw = payload.get("shock") or {}
    responses_raw = payload.get("responses") or []
    controls_raw = payload.get("controls") or []
    if not isinstance(responses_raw, list) or not 1 <= len(responses_raw) <= MAX_RESPONSES:
        raise RequestError(f"Select between 1 and {MAX_RESPONSES} response variables.")
    if not isinstance(controls_raw, list) or len(controls_raw) > MAX_CONTROLS:
        raise RequestError(f"Select at most {MAX_CONTROLS} block exogenous controls.")
    # Each series is an object with its values (and optionally a name, units and impact sign).
    if not all(isinstance(s, dict) for s in [shock_raw, *responses_raw, *controls_raw]):
        raise RequestError("Each series must be a JSON object with its 'values'.")

    shock = _vector(shock_raw.get("values"), "shock series")
    T = shock.size
    if T > MAX_OBSERVATIONS:
        raise RequestError(f"The sample has {T} observations; the web tool allows at most {MAX_OBSERVATIONS}.")
    responses = [_vector(r.get("values"), _name(r, f"response {i + 1}"), T) for i, r in enumerate(responses_raw)]
    controls = [_vector(c.get("values"), _name(c, f"control {i + 1}"), T) for i, c in enumerate(controls_raw)]

    signs = []
    for r in responses_raw:
        s = r.get("impact_sign", 0)
        if s not in (-1, 0, 1):
            raise RequestError("Impact sign restrictions must be +1, -1 or 0.")
        signs.append(s)

    proxied_index = payload.get("proxied_index", 0 if options.proxied else None)
    order = list(range(len(responses)))
    if options.proxied:
        if not isinstance(proxied_index, int) or not 0 <= proxied_index < len(responses):
            raise RequestError("Choose which response variable the shock series proxies for.")
        order.remove(proxied_index)
        order.insert(0, proxied_index)  # the code treats the first response as the proxied one

    outliers = _outliers(payload.get("outliers"), T, len(responses), options)
    dummies = np.zeros((T, len(outliers)))
    dummy_eq = np.zeros((len(responses), len(outliers)))
    for j, (row, in_responses) in enumerate(outliers):
        dummies[row, j] = 1
        dummy_eq[[order.index(i) for i in in_responses], j] = 1

    need = min_observations(options, len(responses), len(controls), len(outliers))
    if T < need:
        raise RequestError(f"The sample has {T} observations; these settings need at least {need}. "
                           "Use a longer sample, a shorter horizon or fewer lags/variables.")
    if any(np.max(np.abs(x)) > 1e100 for x in [shock, *responses, *controls]):
        raise RequestError("Some values are too large to estimate with. Rescale the series (e.g. to billions).")
    if np.ptp(shock) == 0:
        raise RequestError("The shock series is constant.")
    if options.sign_asymmetry and (np.sum(shock > 0) < 10 or np.sum(shock < 0) < 10):
        raise RequestError("Sign asymmetry needs at least 10 positive and 10 negative shock observations.")
    for i, r in enumerate(responses):
        if np.ptp(r) == 0:
            raise RequestError(f"'{_name(responses_raw[i], 'response')}' is constant.")

    transition, transition_name = None, ""
    if options.model == "regimes":
        transition_raw = payload.get("transition") or {}
        if not isinstance(transition_raw, dict):
            raise RequestError("The transition variable must be a JSON object with its 'values'.")
        transition_name = _name(transition_raw, "transition variable")
        transition = _vector(transition_raw.get("values"), transition_name, T)
        if np.max(np.abs(transition)) > 1e100:
            raise RequestError("Some values are too large to estimate with. Rescale the series (e.g. to billions).")
        _check_threshold_settings(options, transition, transition_name)
        _check_transition_variation(options, transition, transition_name, len(responses), len(controls),
                                    len(outliers))
        memory = regimes_working_memory_mb(options, T, len(responses), len(controls))
        if memory > REGIMES_MEMORY_LIMIT_MB:
            raise RequestError(
                f"This specification is too large to estimate the threshold in the web tool: it needs about "
                f"{memory:,.0f} MB of working memory (the limit is {REGIMES_MEMORY_LIMIT_MB}). Use a shorter "
                "horizon or sample, fewer lags, responses or controls, or fix the threshold. The MATLAB code "
                "has no such limit.")

    endog = np.column_stack([responses[i] for i in order])
    bx = np.column_stack(controls) if controls else np.zeros((T, 0))
    periods = payload.get("periods") or []
    if not isinstance(periods, list):
        raise RequestError("The dates must be a list.")
    if periods and len(periods) != T:
        raise RequestError("The number of dates does not match the number of observations.")

    return RunInputs(
        options=options,
        endog=endog,
        shock=shock,
        bx=bx,
        sign_restr=np.array([signs[i] for i in order], dtype=float),
        dummies=dummies,
        dummy_eq=dummy_eq,
        settings=regimes_settings_vector(options) if options.model == "regimes" else settings_vector(options),
        response_names=[_name(responses_raw[i], f"response {i + 1}") for i in order],
        response_units=[str(responses_raw[i].get("units") or "")[:40] for i in order],
        shock_name=_name(shock_raw, "shock"),
        control_names=[_name(c, f"control {i + 1}") for i, c in enumerate(controls_raw)],
        periods=[str(p) for p in periods],
        transition=transition,
        transition_name=transition_name,
    )


def matlab_prctile(x: np.ndarray, p: float) -> float:
    """MATLAB's prctile for a vector: the sorted values sit at the percentiles
    100*(i - 0.5)/n, with linear interpolation between them and the minimum
    or maximum outside."""
    s = np.sort(np.asarray(x, dtype=float))
    return float(np.interp(p, 100 * (np.arange(1, s.size + 1) - 0.5) / s.size, s))


def _check_threshold_settings(options: ModelOptions, z: np.ndarray, name: str) -> None:
    """The checks blp_regimes_estimate.m makes with error(): a value (fixed
    threshold, or the informative prior's centre) must lie between the 10th and
    90th percentiles of the transition variable, counting the share of
    observations below it, with a tolerance of one observation."""
    r = options.regimes
    assert r is not None
    if np.std(z) == 0:
        raise RequestError(f"The transition variable '{name}' is constant.")
    lo, hi = (x / 100 for x in THRESHOLD_PCT_RANGE)
    tol = 1 / z.size

    def share_below(value: float) -> float:
        return float(np.sum(z < value)) / z.size

    distinct = np.unique(z).size
    if r.estimate_threshold and distinct < MIN_TRANSITION_VALUES:
        raise RequestError(f"'{name}' has only {distinct} distinct values, too few to estimate a threshold "
                           f"(at least {MIN_TRANSITION_VALUES}). Fix the threshold instead, at a value between them.")
    if not r.estimate_threshold:
        if r.threshold == "value":
            level, how = r.threshold_value, f"An imposed threshold of {r.threshold_value:g}"
        else:
            # blp_regimes_estimate.m only checks a value; a percentile of a variable with many
            # equal values (the median of a 0/1 indicator, say) can leave a regime empty too
            pct = r.threshold_value if r.threshold == "percentile" else 50.0
            level = matlab_prctile(z, pct)
            how = f"The {pct:g}th percentile of '{name}' ({level:g}) as the threshold"
        share = share_below(level)
        if not lo - tol <= share <= hi + tol:
            hint = ("" if r.threshold == "value"
                    else " Many of its values are equal: fix the threshold at a value between them instead.")
            raise RequestError(f"{how} has {100 * share:.1f}% of the observations of '{name}' below it; it must "
                               "be between 10% and 90%, so that each regime has at least 10% of the observations."
                               + hint)
    if r.estimate_threshold and r.threshold_prior == "informative" and r.prior_centre == "value":
        share = share_below(r.prior_centre_value)
        if not lo - tol <= share <= hi + tol:
            raise RequestError(f"A prior centre of {r.prior_centre_value:g} is at the {100 * share:.1f}th percentile "
                               f"of '{name}'; it must be between the 10th and 90th percentiles.")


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


def _outliers(raw: Any, T: int, n_resp: int, options: ModelOptions) -> list[tuple[int, list[int]]]:
    """Outlier dates from the request, [{"index": row of the sample, "responses": [response numbers]}, ...]
    (both counted from 0, responses in the request's order), as (row, responses) pairs."""
    if raw is None:
        return []
    if not isinstance(raw, list) or len(raw) > MAX_OUTLIERS or not all(isinstance(o, dict) for o in raw):
        raise RequestError(f"Outlier dates must be a list of at most {MAX_OUTLIERS}.")
    first = lost_observations(options)  # earlier dates are outside the longest horizon's sample
    pairs = []
    for o in raw:
        row, responses = o.get("index"), o.get("responses")
        if type(row) is not int or not first <= row < T:
            raise RequestError(f"Each outlier date must be in the sample, after its first {first} observations "
                               "(the lags and the maximum horizon, and one more with long differences).")
        if (not isinstance(responses, list) or not responses or len(set(responses)) != len(responses)
                or not all(type(i) is int and 0 <= i < n_resp for i in responses)):
            raise RequestError("Choose at least one response variable for each outlier date.")
        pairs.append((row, responses))
    if len({row for row, _ in pairs}) != len(pairs):
        raise RequestError("Each outlier date can be listed only once.")
    return pairs


def _name(raw: dict, default: str) -> str:
    return str(raw.get("name") or default).strip()[:60] or default


def _vector(values: Any, what: str, length: int | None = None) -> np.ndarray:
    if not isinstance(values, list) or not values:
        raise RequestError(f"No values supplied for the {what}.")
    try:
        arr = np.array(values, dtype=float)
    except (TypeError, ValueError):
        raise RequestError(f"The {what} contains non-numeric values.") from None
    if arr.ndim != 1 or not np.all(np.isfinite(arr)):
        raise RequestError(f"The {what} must be a list of finite numbers without gaps.")
    if length is not None and arr.size != length:
        raise RequestError(f"The {what} has {arr.size} observations but the shock series has {length}.")
    return arr
