"""Model options exposed in the web tool, their defaults, the gating rules
from the original specification, and the settings vector passed to the
MATLAB Coder entry point (matlab-codegen/blp_webtool_entry.m)."""

from __future__ import annotations

from dataclasses import asdict, dataclass
from typing import Any, Literal

# Fixed in the web tool (see blp_defaults.m and the run scripts): seed for
# reproducibility and 25 burn-in + 475 retained Gibbs draws. The draws are
# close to independent, so results are close to those of longer runs; the
# MATLAB code takes any number.
SEED = 9999
BURN_IN = 25
KEEP = 475
PROGRESS_EVERY = 20

MAX_RESPONSES = 5
MAX_CONTROLS = 5
MAX_OBSERVATIONS = 2000  # 500 years quarterly, 166 monthly: bounds memory and run time
H_MAX_LIMIT = {"q": 40, "m": 120}
DEFAULT_H_MAX = {"q": 20, "m": 60}
# Lags of the responses and controls (p): a year by default, up to two years
DEFAULT_P = {"q": 4, "m": 12}
P_LIMIT = {"q": 8, "m": 24}
# Shape-prior peak horizon: the paper's values (run script), in periods
DEFAULT_PEAK = {"q": 6, "m": 18}

Identification = Literal["raw", "normalize", "iv"]
Prior = Literal["shape", "uninformative"]


class OptionsError(ValueError):
    """Raised for an invalid combination of options; the message is user-facing."""


@dataclass(frozen=True)
class ModelOptions:
    frequency: Literal["q", "m"] = "q"
    p: int = 4
    scc_lags: int = 1
    h_max: int = 20
    peak: int = 6
    trend: bool = True
    piger_stockwell: bool = False
    leads: bool = True
    sign_asymmetry: bool = False
    proxied: bool = True
    identification: Identification = "raw"
    prior: Prior = "shape"
    impact_prior: bool = True
    prior_only: bool = False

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
    values["scc_lags"] = _int_option(raw, "scc_lags", 1, 1, max_scc_lags(values["h_max"]))
    values["peak"] = _int_option(raw, "peak", min(DEFAULT_PEAK[frequency], values["h_max"]), 1, values["h_max"])

    identification = raw.get("identification", "raw")
    if identification not in ("raw", "normalize", "iv"):
        raise OptionsError("Identification must be 'raw', 'normalize' or 'iv'.")
    values["identification"] = identification

    prior = raw.get("prior", "shape")
    if prior not in ("shape", "uninformative"):
        raise OptionsError("Prior must be 'shape' or 'uninformative'.")
    values["prior"] = prior

    opts = ModelOptions(**values)

    if not opts.proxied:
        if opts.identification != "raw":
            raise OptionsError("Unit-normalized responses and LP-IV need a proxied response variable.")
        if opts.impact_prior:
            raise OptionsError("The impact prior needs a proxied response variable.")
    if opts.identification == "iv" and opts.piger_stockwell:
        raise OptionsError("LP-IV is not available with the Piger-Stockwell long-difference specification.")
    return opts


def max_scc_lags(h_max: int) -> int:
    """Most lagged previous-horizon disturbances (K) the API accepts: half the
    horizon, rounded as MATLAB's round(h_max/2). The diagnostic for whether K
    is large enough is the serial correlation of order K+1, which only
    horizons h >= K+1 can show, so a larger K would leave too few to check."""
    return max(1, (h_max + 1) // 2)


def _int_option(raw: dict[str, Any], name: str, default: int, lo: int, hi: int) -> int:
    value = raw.get(name, default)
    if isinstance(value, bool) or not isinstance(value, int) or not lo <= value <= hi:
        raise OptionsError(f"Option '{name}' must be a whole number between {lo} and {hi}.")
    return value


def settings_vector(opts: ModelOptions) -> list[float]:
    """The 1x19 settings vector documented in blp_webtool_entry.m."""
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
    ]


def min_observations(opts: ModelOptions, n_resp: int, n_controls: int) -> int:
    """Smallest sample length T for which the longest-horizon regression keeps
    at least 10 residual degrees of freedom."""
    k = 2 if opts.sign_asymmetry else 1
    per_lag = n_resp + n_controls + (k if opts.leads else 0)
    regressors = k + 1 + int(opts.trend) + n_controls + opts.p * per_lag
    regressors += min(opts.scc_lags, opts.h_max)  # serial correlation controls (horizon h has min(h, K))
    if opts.leads:
        regressors += k * min(opts.p, opts.h_max)
    if opts.identification == "iv":
        regressors += 2 if opts.sign_asymmetry else 1
    lost = opts.p + int(opts.piger_stockwell) + opts.h_max
    return regressors + 10 + lost
