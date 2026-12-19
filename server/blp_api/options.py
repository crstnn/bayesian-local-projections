"""Model options exposed in the web tool, their defaults, the gating rules
from the original specification, and the settings vector passed to the
MATLAB Coder entry point (codegen-tools/blp_webtool_entry.m)."""

from __future__ import annotations

from dataclasses import asdict, dataclass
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
# values (an indicator such as 0/1 leaves nothing to estimate: fix the threshold instead)
MIN_TRANSITION_VALUES = 10
# Working memory the threshold sampler may precompute (see regimes_working_memory_mb):
# a run has a 2 GiB instance to itself, shared with the server process
REGIMES_MEMORY_LIMIT_MB = 768

Identification = Literal["raw", "normalize", "iv"]
Prior = Literal["shape", "uninformative"]
Model = Literal["linear", "regimes"]
Placement = Literal["default", "value", "percentile"]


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
    p: int = 4
    scc_lags: int = 1
    h_max: int = 20
    peak: int = 6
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
        return 0.99 if self.prior_only else 0.68

    def to_dict(self) -> dict[str, Any]:
        return asdict(self)


_BOOL_FIELDS = ("trend", "piger_stockwell", "leads", "sign_asymmetry", "proxied", "impact_prior", "prior_only")


def parse_options(raw: dict[str, Any] | None) -> ModelOptions:
    """Validate user options and apply the gating rules.

    Gating (the original specification and the run script's checks):
    * normalize, LP-IV and the impact prior need a proxied response variable;
    * LP-IV is not available with the Piger-Stockwell long-difference option.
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
        if opts.prior_only:
            raise OptionsError("Simulating from the prior is not available for the state-dependent model.")
        if not opts.proxied:
            raise OptionsError("The state-dependent model needs a proxied response variable.")

    if not opts.proxied:
        if opts.identification != "raw":
            raise OptionsError("Unit-normalized responses and LP-IV need a proxied response variable.")
        if opts.impact_prior:
            raise OptionsError("The impact prior needs a proxied response variable.")
    if opts.identification == "iv" and opts.piger_stockwell:
        raise OptionsError("LP-IV is not available with the Piger-Stockwell long-difference specification.")
    return opts

def _regime_options(raw: Any) -> RegimeOptions:
    raw = raw if raw is not None else {}
    if not isinstance(raw, dict):
        raise OptionsError("The state-dependent settings must be a JSON object.")
    values: dict[str, Any] = {}
    if "estimate_threshold" in raw:
        if not isinstance(raw["estimate_threshold"], bool):
            raise OptionsError("Option 'estimate_threshold' must be true or false.")
        values["estimate_threshold"] = raw["estimate_threshold"]
    for kind, value in (("threshold", "threshold_value"), ("prior_centre", "prior_centre_value")):
        placement = raw.get(kind, "default")
        if placement not in ("default", "value", "percentile"):
            raise OptionsError(f"Option '{kind}' must be 'default', 'value' or 'percentile'.")
        values[kind] = placement
        if placement != "default":
            x = raw.get(value)
            if isinstance(x, bool) or not isinstance(x, (int, float)) or x != x or abs(x) == float("inf"):
                raise OptionsError(f"Option '{value}' must be a number.")
            lo, hi = THRESHOLD_PCT_RANGE
            if placement == "percentile" and not lo <= x <= hi:
                raise OptionsError(f"Option '{value}' must be a percentile between {lo:g} and {hi:g}.")
            values[value] = float(x)
    prior = raw.get("threshold_prior", "informative")
    if prior not in ("informative", "flat"):
        raise OptionsError("Option 'threshold_prior' must be 'informative' or 'flat'.")
    values["threshold_prior"] = prior
    gamma = raw.get("gamma", DEFAULT_GAMMA)
    if isinstance(gamma, bool) or not isinstance(gamma, (int, float)) or float(gamma) not in GAMMA_CHOICES:
        raise OptionsError(f"Option 'gamma' must be one of {', '.join(f'{g:g}' for g in GAMMA_CHOICES)}.")
    values["gamma"] = float(gamma)
    return RegimeOptions(**values)


def _int_option(raw: dict[str, Any], name: str, default: int, lo: int, hi: int) -> int:
    value = raw.get(name, default)
    if isinstance(value, bool) or not isinstance(value, int) or not lo <= value <= hi:
        raise OptionsError(f"Option '{name}' must be a whole number between {lo} and {hi}.")
    return value


def settings_vector(opts: ModelOptions) -> list[float]:
    """The 1x20 settings vector documented in blp_webtool_entry.m."""
    return [
        float(opts.p),
        float(opts.h_max),
        float(opts.frequency == "m"),
        float(opts.proxied),
        float(opts.trend),
        float(opts.piger_stockwell),
        float(opts.leads),
        float(opts.sign_asymmetry),
        float(opts.identification == "normalize"),
        float(opts.identification == "iv"),
        float(opts.prior == "shape"),
        float(opts.impact_prior),
        float(opts.prior_only),
        float(SEED),
        float(BURN_IN),
        float(KEEP),
        float(PROGRESS_EVERY),
        float(opts.peak),
        float(opts.scc_lags),
        float(opts.flexibility),
    ]


def regimes_settings_vector(opts: ModelOptions) -> list[float]:
    """The 1x22 settings vector documented in blp_regimes_entry.m."""
    r = opts.regimes or RegimeOptions()
    placement = {"default": 0.0, "value": 1.0, "percentile": 2.0}
    flat = r.threshold_prior == "flat"
    # The flat prior has no centre, and an imposed threshold no prior: blp_regimes_estimate.m
    # would still check a centre given as a value
    centre = 0.0 if flat or not r.estimate_threshold else placement[r.prior_centre]
    if r.estimate_threshold:
        level, level_value = centre, (r.prior_centre_value if centre else 0.0)
    else:
        level, level_value = placement[r.threshold], r.threshold_value
    return [
        float(opts.p),
        float(opts.h_max),
        float(opts.frequency == "m"),
        float(opts.trend),
        float(opts.piger_stockwell),
        float(opts.leads),
        float(opts.identification == "normalize"),
        float(opts.impact_prior),
        float(SEED),
        float(BURN_IN),
        float(KEEP),
        float(PROGRESS_EVERY),
        float(r.estimate_threshold),
        level,
        level_value,
        float(flat),
        centre,
        r.prior_centre_value,
        r.gamma,
        float(opts.peak),
        float(opts.scc_lags),
        float(opts.flexibility),
    ]


def _core_regressors(opts: ModelOptions, n_resp: int, n_controls: int, lagged_shocks: bool) -> int:
    """Regressors every LP regression has for one set of coefficients: the
    shock(s), intercept, trend and controls, and p lags of the responses and
    controls (with long differences the own lags are differenced and the others
    in levels: the same number) and, if `lagged_shocks`, of the shock(s)."""
    k = 2 if opts.sign_asymmetry else 1
    per_lag = n_resp + n_controls + (k if lagged_shocks else 0)
    return k + 1 + int(opts.trend) + n_controls + opts.p * per_lag


def min_observations(opts: ModelOptions, n_resp: int, n_controls: int, n_outliers: int = 0) -> int:
    """Smallest sample length T for which the longest-horizon regression keeps
    at least 10 residual degrees of freedom (linear model), or for which the
    impact regression of the state-dependent model's classical comparison keeps
    at least one and its longest horizon keeps enough observations to run."""
    k = 2 if opts.sign_asymmetry else 1
    leads = k * min(opts.p, opts.h_max) if opts.leads else 0
    if opts.model == "regimes":
        # CLP_logistic_smoothing_fcn.m at h = 0 (no leads yet): each regime has its own
        # core coefficients and the dummies are shared. The responses are scaled by this
        # regression's impact; later horizons with too few observations come back as NaN.
        per_regime = _core_regressors(opts, n_resp, n_controls, opts.leads)
        impact = 2 * per_regime + n_outliers + 1 + lost_observations(opts) - opts.h_max
        # With fewer observations at the longest horizon the compiled code stops or returns
        # missing responses (found by running it: reliable from about 11 in several specifications)
        longest = 10 + leads + min(opts.scc_lags, opts.h_max) + lost_observations(opts)
        return max(impact, longest)
    regressors = _core_regressors(opts, n_resp, n_controls, opts.leads) + n_outliers + leads
    regressors += min(opts.scc_lags, opts.h_max)  # serial correlation controls (horizon h has min(h, K))
    if opts.identification == "iv":
        regressors += k
    return regressors + 10 + lost_observations(opts)


def regime_regressors(opts: ModelOptions, n_resp: int, n_controls: int) -> int:
    """Regressors of one regime in the state-dependent model's regressions."""
    return _core_regressors(opts, n_resp, n_controls, opts.leads)


def regimes_working_memory_mb(opts: ModelOptions, T: int, n_resp: int, n_controls: int) -> float:
    """Megabytes the threshold sampler precomputes (BLP_gibbs_regimes_core.m, U_xb):
    for each response at the impact horizon (threshold_loglik_horizons = 0), the
    outer products of each observation's regressors, (observations x regressors^2)
    doubles. Nothing when the threshold is fixed."""
    r = opts.regimes
    if r is None or not r.estimate_threshold:
        return 0.0
    n_x = _core_regressors(opts, n_resp, n_controls, opts.leads)  # one regime's, in the sampler
    rows = max(T - (lost_observations(opts) - opts.h_max), 0)
    return 8 * n_resp * rows * n_x ** 2 / 2 ** 20

def lost_observations(opts: ModelOptions) -> int:
    """Observations at the start of the sample that the longest horizon's
    regression cannot use: the lags, one more with long differences, and h_max."""
    return opts.p + int(opts.piger_stockwell) + opts.h_max
