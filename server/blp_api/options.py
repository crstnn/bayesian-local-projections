"""Model options exposed in the web tool, their defaults, the gating rules
from the original specification, and the settings vector passed to the
MATLAB Coder entry point (codegen-tools/blp_webtool_entry.m)."""

from __future__ import annotations

from dataclasses import asdict, dataclass, replace
from typing import Any, Literal

# Fixed in the web tool: seed and 25 burn-in + 475 retained Gibbs draws (blp_defaults.m).
SEED = 9999
BURN_IN = 25
KEEP = 475
PROGRESS_EVERY = 20

MAX_RESPONSES = 4
MAX_CONTROLS = 5
MAX_OUTLIERS = 12  # outlier dates, each with its own dummy
MAX_OBSERVATIONS = 2000  # 500 years quarterly, 166 monthly: bounds memory and run time
H_MAX_LIMIT = {"q": 40, "m": 120}
DEFAULT_H_MAX = {"q": 20, "m": 60}
# Lags of the responses and controls (p): up to a year, which is the default
DEFAULT_P = {"q": 4, "m": 12}
P_LIMIT = {"q": 4, "m": 12}
# Lagged previous-horizon disturbances (K): the caps keep run times in bounds
SCC_LAGS_LIMIT = {"q": 9, "m": 24}
# Shape-prior peak horizon: the paper's values (run script), in periods
DEFAULT_PEAK = {"q": 6, "m": 18}
# Shape-prior flexibility hyperparameter (lambda_smooth): a larger value smooths less
FLEXIBILITY_CHOICES = [2, 4, 8, 12]
DEFAULT_FLEXIBILITY = 8

# State-dependent model: transition smoothness choices (James Morley, 9 Dec 2026)
GAMMA_CHOICES = (0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5)
DEFAULT_GAMMA = 3.0
# A threshold or a prior centre must leave at least this share of observations in each regime
THRESHOLD_PCT_RANGE = (10.0, 90.0)
# Estimating a threshold needs a transition variable with at least this many distinct
# values (an indicator such as 0/1 leaves nothing to estimate: impose the threshold instead)
MIN_TRANSITION_VALUES = 10
# Working memory the threshold sampler may precompute (see regimes_working_memory_mb):
# a run has a 2 GiB instance to itself, shared with the server process
REGIMES_MEMORY_LIMIT_MB = 768

# The linear model's regression keeps at least this many residual degrees of
# freedom at the longest horizon; the state-dependent model's, at least this
# many observations there
MIN_RESIDUAL_DEGREES_OF_FREEDOM = 10

Identification = Literal["raw", "normalize", "iv"]
Prior = Literal["shape", "uninformative"]
Model = Literal["linear", "regimes"]
Placement = Literal["default", "value", "percentile"]
# How the state-dependent entry point receives a placement (settings 14 and 17 of blp_regimes_entry.m)
PLACEMENT_CODE: dict[str, float] = {"default": 0.0, "value": 1.0, "percentile": 2.0}


@dataclass(frozen=True)
class RegimeOptions:
    """Settings of the state-dependent model that users can change. The rest
    (Beta prior tightness, flat-prior trimming, regime-difference prior, the
    collapsed sampler and its grid) keep the defaults in blp_defaults.m."""
    estimate_threshold: bool = True
    # The imposed threshold (default: the median). An estimated threshold starts at the
    # prior's centre, or at the median with the flat prior (James Morley, 20 Dec 2026)
    threshold: Placement = "default"
    threshold_value: float = 0.0
    threshold_prior: Literal["informative", "flat"] = "informative"
    # Centre of the informative prior: the default is the median
    prior_centre: Placement = "default"
    prior_centre_value: float = 0.0
    gamma: float = DEFAULT_GAMMA


class OptionsError(ValueError):
    """Raised for an invalid combination of options; the message is user-facing."""


@dataclass(frozen=True)
class ModelOptions:
    frequency: Literal["q", "m"] = "q"
    p: int = DEFAULT_P["q"]
    scc_lags: int = 1
    h_max: int = DEFAULT_H_MAX["q"]
    peak: int = DEFAULT_PEAK["q"]
    flexibility: int = DEFAULT_FLEXIBILITY
    trend: bool = True
    piger_stockwell: bool = False
    leads: bool = True
    sign_asymmetry: bool = False
    proxied: bool = True
    identification: Identification = "raw"
    prior: Prior = "shape"
    impact_prior: bool = True
    prior_only: bool = False
    model: Model = "linear"
    regimes: RegimeOptions | None = None

    @property
    def coverage(self) -> float:
        """Of the bands shown: wide for a simulation from the prior, to show its spread."""
        return 0.99 if self.prior_only else 0.68

    def to_dict(self) -> dict[str, Any]:
        return asdict(self)


_BOOL_FIELDS = ("trend", "piger_stockwell", "leads", "sign_asymmetry", "proxied", "impact_prior", "prior_only")


def parse_options(raw: dict[str, Any] | None) -> ModelOptions:
    """Validate user options and apply the gating rules.

    Gating (the original specification and the run script's checks):
    * normalize, LP-IV and the impact prior need a proxied response variable;
    * LP-IV is not available with the Piger-Stockwell long-difference option;
    * the uninformative prior can't be simulated from.
    """
    raw = dict(raw or {})
    frequency = raw.get("frequency", "q")
    if frequency not in ("q", "m"):
        raise OptionsError("Frequency must be quarterly ('q') or monthly ('m').")

    values: dict[str, Any] = {"frequency": frequency}
    for name in _BOOL_FIELDS:
        if name in raw:
            if not isinstance(raw[name], bool):
                raise OptionsError(f"Option '{name}' must be true or false.")
            values[name] = raw[name]

    values["p"] = _int_option(raw, "p", DEFAULT_P[frequency], 1, P_LIMIT[frequency])
    values["h_max"] = _int_option(raw, "h_max", DEFAULT_H_MAX[frequency], 1, H_MAX_LIMIT[frequency])
    values["scc_lags"] = _int_option(raw, "scc_lags", 1, 1, SCC_LAGS_LIMIT[frequency])
    values["peak"] = _int_option(raw, "peak", min(DEFAULT_PEAK[frequency], values["h_max"]), 0, values["h_max"])
    flexibility = raw.get("flexibility", DEFAULT_FLEXIBILITY)
    if isinstance(flexibility, bool) or flexibility not in FLEXIBILITY_CHOICES:
        raise OptionsError("Option 'flexibility' must be one of " + ", ".join(map(str, FLEXIBILITY_CHOICES)) + ".")
    values["flexibility"] = int(flexibility)

    identification = raw.get("identification", "raw")
    if identification not in ("raw", "normalize", "iv"):
        raise OptionsError("Identification must be 'raw', 'normalize' or 'iv'.")
    values["identification"] = identification

    prior = raw.get("prior", "shape")
    if prior not in ("shape", "uninformative"):
        raise OptionsError("Prior must be 'shape' or 'uninformative'.")
    values["prior"] = prior

    model = raw.get("model", "linear")
    if model not in ("linear", "regimes"):
        raise OptionsError("Model must be 'linear' or 'regimes'.")
    values["model"] = model
    if model == "regimes":
        values["regimes"] = _regime_options(raw.get("regimes"))

    opts = ModelOptions(**values)

    if opts.model == "regimes":
        # What the state-dependent code supports (BLP_gibbs_regimes_core.m)
        if opts.identification == "iv":
            raise OptionsError("LP-IV is not available for the state-dependent model.")
        if opts.sign_asymmetry:
            raise OptionsError("Sign asymmetry is not available for the state-dependent model.")
        if opts.prior != "shape":
            raise OptionsError("The state-dependent model uses the shape prior.")
        if opts.prior_only and opts.regimes is not None:
            opts = replace(opts, regimes=_threshold_held_at_prior_centre(opts.regimes))

    if opts.prior == "uninformative" and opts.prior_only:
        raise OptionsError("The uninformative prior is flat for the impulse responses, so there is nothing to simulate.")
    if not opts.proxied:
        if opts.identification != "raw":
            raise OptionsError("Unit-normalized responses and LP-IV need a proxied response variable.")
        if opts.impact_prior:
            raise OptionsError("The impact prior needs a proxied response variable.")
    if opts.identification == "iv" and opts.piger_stockwell:
        raise OptionsError("LP-IV is not available with the Piger-Stockwell long-difference specification.")
    return opts


def _threshold_held_at_prior_centre(regimes: RegimeOptions) -> RegimeOptions:
    """The settings of a prior-only run: the prior responses do not depend on the threshold,
    and holding it saves the time of drawing it."""
    if not regimes.estimate_threshold:
        return regimes
    has_centre = regimes.threshold_prior == "informative"
    return replace(regimes, estimate_threshold=False, threshold=regimes.prior_centre if has_centre else "default",
                   threshold_value=regimes.prior_centre_value)


def _regime_options(raw: Any) -> RegimeOptions:
    raw = raw if raw is not None else {}
    if not isinstance(raw, dict):
        raise OptionsError("The state-dependent settings must be a JSON object.")
    values: dict[str, Any] = {}
    if "estimate_threshold" in raw:
        if not isinstance(raw["estimate_threshold"], bool):
            raise OptionsError("Option 'estimate_threshold' must be true or false.")
        values["estimate_threshold"] = raw["estimate_threshold"]
    for placement_field, value_field in (("threshold", "threshold_value"), ("prior_centre", "prior_centre_value")):
        placement = raw.get(placement_field, "default")
        if placement not in PLACEMENT_CODE:
            raise OptionsError(f"Option '{placement_field}' must be 'default', 'value' or 'percentile'.")
        values[placement_field] = placement
        if placement != "default":
            values[value_field] = _placement_value(raw.get(value_field), value_field, placement)
    prior = raw.get("threshold_prior", "informative")
    if prior not in ("informative", "flat"):
        raise OptionsError("Option 'threshold_prior' must be 'informative' or 'flat'.")
    values["threshold_prior"] = prior
    gamma = raw.get("gamma", DEFAULT_GAMMA)
    if not _is_number(gamma) or float(gamma) not in GAMMA_CHOICES:
        choices = ", ".join(f"{choice:g}" for choice in GAMMA_CHOICES)
        raise OptionsError(f"Option 'gamma' must be one of {choices}.")
    values["gamma"] = float(gamma)
    return RegimeOptions(**values)


def _is_number(value: Any) -> bool:
    """An int or float, not a bool (which Python counts as an int)."""
    return isinstance(value, (int, float)) and not isinstance(value, bool)


def _placement_value(value: Any, field: str, placement: str) -> float:
    """The number given with a placement: any finite value, or a percentile within THRESHOLD_PCT_RANGE."""
    is_finite_number = _is_number(value) and value == value and abs(value) != float("inf")  # NaN != NaN
    if not is_finite_number:
        raise OptionsError(f"Option '{field}' must be a number.")
    lowest_percentile, highest_percentile = THRESHOLD_PCT_RANGE
    if placement == "percentile" and not lowest_percentile <= value <= highest_percentile:
        raise OptionsError(f"Option '{field}' must be a percentile between {lowest_percentile:g} and "
                           f"{highest_percentile:g}.")
    return float(value)


def _int_option(raw: dict[str, Any], name: str, default: int, lowest: int, highest: int) -> int:
    value = raw.get(name, default)
    if isinstance(value, bool) or not isinstance(value, int) or not lowest <= value <= highest:
        raise OptionsError(f"Option '{name}' must be a whole number between {lowest} and {highest}.")
    return value


def settings_vector(opts: ModelOptions) -> list[float]:
    """The 1x20 settings vector documented in blp_webtool_entry.m (its numbers in the comments)."""
    return [
        float(opts.p),                                # 1 p
        float(opts.h_max),                            # 2 h_max
        float(opts.frequency == "m"),                 # 3 monthly
        float(opts.proxied),                          # 4 proxied
        float(opts.trend),                            # 5 trend
        float(opts.piger_stockwell),                  # 6 Piger-Stockwell long differences
        float(opts.leads),                            # 7 leads
        float(opts.sign_asymmetry),                   # 8 sign asymmetry
        float(opts.identification == "normalize"),    # 9 normalize
        float(opts.identification == "iv"),           # 10 LP-IV
        float(opts.prior == "shape"),                 # 11 shape prior
        float(opts.impact_prior),                     # 12 informative impact prior
        float(opts.prior_only),                       # 13 prior only
        float(SEED),                                  # 14 seed
        float(BURN_IN),                               # 15 burn-in draws
        float(KEEP),                                  # 16 retained draws
        float(PROGRESS_EVERY),                        # 17 progress report every this many draws
        float(opts.peak),                             # 18 peak
        float(opts.scc_lags),                         # 19 serial correlation control lags
        float(opts.flexibility),                      # 20 lambda_smooth
    ]


def regimes_settings_vector(opts: ModelOptions) -> list[float]:
    """The 1x24 settings vector documented in blp_regimes_entry.m (its numbers in the comments)."""
    regime_options = opts.regimes or RegimeOptions()
    estimated = regime_options.estimate_threshold
    flat = regime_options.threshold_prior == "flat"
    # The flat prior has no centre, and an imposed threshold no prior: blp_regimes_estimate.m
    # would still check a centre given as a value
    centre_code = 0.0 if flat or not estimated else PLACEMENT_CODE[regime_options.prior_centre]
    if estimated:
        # An estimated threshold starts at the prior's centre (the code's own default for 'default')
        level_code = centre_code
        level_value = regime_options.prior_centre_value if centre_code else 0.0
    else:
        level_code = PLACEMENT_CODE[regime_options.threshold]
        level_value = regime_options.threshold_value
    return [
        float(opts.p),                                # 1 p
        float(opts.h_max),                            # 2 h_max
        float(opts.frequency == "m"),                 # 3 monthly
        float(opts.trend),                            # 4 trend
        float(opts.piger_stockwell),                  # 5 Piger-Stockwell long differences
        float(opts.leads),                            # 6 leads
        float(opts.identification == "normalize"),    # 7 normalize
        float(opts.impact_prior),                     # 8 informative impact prior
        float(SEED),                                  # 9 seed
        float(BURN_IN),                               # 10 burn-in draws
        float(KEEP),                                  # 11 retained draws
        float(PROGRESS_EVERY),                        # 12 progress report every this many draws
        float(estimated),                             # 13 estimate the threshold
        level_code,                                   # 14 threshold level: placement
        level_value,                                  # 15 threshold level: value or percentile
        float(flat),                                  # 16 flat prior
        centre_code,                                  # 17 prior centre: placement
        regime_options.prior_centre_value,            # 18 prior centre: value or percentile
        regime_options.gamma,                         # 19 logistic gamma
        float(opts.peak),                             # 20 peak
        float(opts.scc_lags),                         # 21 serial correlation control lags
        float(opts.flexibility),                      # 22 lambda_smooth
        float(opts.prior_only),                       # 23 prior only
        float(opts.proxied),                          # 24 proxied
    ]


def _shock_count(opts: ModelOptions) -> int:
    """One shock, or two (positive and negative) with sign asymmetry."""
    return 2 if opts.sign_asymmetry else 1


def _core_regressors(opts: ModelOptions, n_resp: int, n_controls: int, lagged_shocks: bool) -> int:
    """Regressors every LP regression has for one set of coefficients: the
    shock(s), intercept, trend and controls, and p lags of the responses and
    controls (with long differences the own lags are differenced and the others
    in levels: the same number) and, if `lagged_shocks`, of the shock(s)."""
    shocks = _shock_count(opts)
    per_lag = n_resp + n_controls + (shocks if lagged_shocks else 0)
    intercept = 1
    return shocks + intercept + int(opts.trend) + n_controls + opts.p * per_lag


def min_observations(opts: ModelOptions, n_resp: int, n_controls: int, n_outliers: int = 0) -> int:
    """Smallest sample length T for which the longest-horizon regression keeps
    at least MIN_RESIDUAL_DEGREES_OF_FREEDOM residual degrees of freedom (linear
    model), or for which the impact regression of the state-dependent model's
    classical comparison keeps at least one and its longest horizon keeps
    enough observations to run."""
    shocks = _shock_count(opts)
    leads = shocks * min(opts.p, opts.h_max) if opts.leads else 0
    serial_correlation_controls = min(opts.scc_lags, opts.h_max)  # horizon h has min(h, K)
    if opts.model == "regimes":
        # CLP_logistic_smoothing_fcn.m at h = 0 (no leads yet): each regime has its own
        # core coefficients and the dummies are shared. The responses are scaled by this
        # regression's impact; later horizons with too few observations come back as NaN.
        per_regime = _core_regressors(opts, n_resp, n_controls, opts.leads)
        for_impact_regression = 2 * per_regime + n_outliers + 1 + lost_observations_at_impact(opts)
        # With fewer observations at the longest horizon the compiled code stops or returns
        # missing responses (found by running it: reliable from about 11 in several specifications)
        for_longest_horizon = (MIN_RESIDUAL_DEGREES_OF_FREEDOM + leads + serial_correlation_controls
                               + lost_observations(opts))
        return max(for_impact_regression, for_longest_horizon)
    regressors = _core_regressors(opts, n_resp, n_controls, opts.leads) + n_outliers + leads
    regressors += serial_correlation_controls
    if opts.identification == "iv":
        regressors += shocks
    return regressors + MIN_RESIDUAL_DEGREES_OF_FREEDOM + lost_observations(opts)


def regime_regressors(opts: ModelOptions, n_resp: int, n_controls: int) -> int:
    """Regressors of one regime in the state-dependent model's regressions."""
    return _core_regressors(opts, n_resp, n_controls, opts.leads)


BYTES_PER_DOUBLE = 8
BYTES_PER_MB = 2 ** 20


def regimes_working_memory_mb(opts: ModelOptions, T: int, n_resp: int, n_controls: int) -> float:
    """Megabytes the threshold sampler precomputes (BLP_gibbs_regimes_core.m, U_xb):
    for each response at the impact horizon (threshold_loglik_horizons = 0), the
    outer products of each observation's regressors, (observations x regressors^2)
    doubles. Nothing when the threshold is fixed."""
    regime_options = opts.regimes
    if regime_options is None or not regime_options.estimate_threshold:
        return 0.0
    regressors = regime_regressors(opts, n_resp, n_controls)  # one regime's, in the sampler
    observations_at_impact = max(T - lost_observations_at_impact(opts), 0)
    doubles = n_resp * observations_at_impact * regressors ** 2
    return doubles * BYTES_PER_DOUBLE / BYTES_PER_MB


def lost_observations(opts: ModelOptions) -> int:
    """Observations at the start of the sample that the longest horizon's
    regression cannot use: the lags, one more with long differences, and h_max."""
    return lost_observations_at_impact(opts) + opts.h_max


def lost_observations_at_impact(opts: ModelOptions) -> int:
    """Observations at the start of the sample that the impact regression cannot use:
    the lags, and one more with long differences."""
    return opts.p + int(opts.piger_stockwell)
