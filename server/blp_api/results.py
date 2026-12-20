"""Unpack the entry points' outputs into JSON for the frontend: the result
matrix R and summary vector S of both models (layouts in
codegen-tools/blp_webtool_entry.m and blp_regimes_entry.m), and the regime
weights W and threshold grid G of the state-dependent one."""

from __future__ import annotations

from collections.abc import Callable
from enum import IntEnum
from typing import Any

import numpy as np

from .options import BURN_IN, KEEP, SEED
from .run_request import RunInputs

# The serial correlation bands are 95% in both models (blp_estimate.m; sc_bands in blp_regimes_entry.m)
SERIAL_CORRELATION_COVERAGE = 0.95

BAND = ("mean", "lower", "upper")
# Serial correlation is reported at three orders, [1, L+1, L+4] for L = min(scc_lags, h_max)
# lagged previous-horizon disturbances: a mean, lower and upper block for each
N_SERIAL_CORRELATION_ORDERS = 3
SERIAL_CORRELATION_BLOCKS = tuple(f"serial_correlation_{position}_{part}"
                                  for position in range(N_SERIAL_CORRELATION_ORDERS) for part in BAND)

# Column blocks of R, in the order the entry points write them. Linear model
# (blp_webtool_entry.m): blocks with a column per response and shock side, then
# blocks with a column per response.
LINEAR_BY_SIDE_BLOCKS = ("lp_point", "lp_lower", "lp_upper", "blp_mean", "blp_median", "blp_lower", "blp_upper")
LINEAR_BY_RESPONSE_BLOCKS = (*SERIAL_CORRELATION_BLOCKS, "comparison_mean", "comparison_lower", "comparison_upper")
# State-dependent model (blp_regimes_entry.m): blocks with a column per response
# and regime, then blocks with a column per response.
REGIMES_BY_REGIME_BLOCKS = ("lp_point", "lp_lower", "lp_upper",
                            "lp_at_estimate_point", "lp_at_estimate_lower", "lp_at_estimate_upper",
                            "blp_mean", "blp_lower", "blp_upper")
REGIMES_BY_RESPONSE_BLOCKS = ("difference_mean", "difference_lower", "difference_upper", *SERIAL_CORRELATION_BLOCKS)
N_REGIMES = 2


class LinearSummary(IntEnum):
    """Positions in the linear model's summary vector S."""
    AVG_ABS_CROSS_CORRELATION = 0
    AVG_FIRST_ORDER_SERIAL_CORRELATION = 1
    AVG_NEXT_ORDER_SERIAL_CORRELATION = 2
    N_SIDES = 3            # 1, or 2 (positive and negative shock) with sign asymmetry
    N_SHOCKS = 4
    N_RESPONSES = 5
    H_MAX = 6
    FIRST_SERIAL_CORRELATION_ORDER = 7  # three orders from here


class RegimesSummary(IntEnum):
    """Positions in the state-dependent model's summary vector S."""
    THRESHOLD = 0
    THRESHOLD_PERCENTILE = 1  # as a share, 0 to 1
    THRESHOLD_SD = 2
    STARTING_THRESHOLD = 3
    MASS_NEAR_LOWER_END = 4
    MASS_NEAR_UPPER_END = 5
    AT_BOUND = 6
    FEW_OBSERVATIONS = 7
    N_RESPONSES = 8
    H_MAX = 9
    ESTIMATED = 10
    TRANSITION_SD = 11
    AVG_ABS_CROSS_CORRELATION = 12
    AVG_FIRST_ORDER_SERIAL_CORRELATION = 13
    AVG_NEXT_ORDER_SERIAL_CORRELATION = 14
    FIRST_SERIAL_CORRELATION_ORDER = 15  # three orders from here


class GridColumn(IntEnum):
    """Columns of the threshold grid G."""
    VALUE = 0
    POSTERIOR = 1
    PRIOR = 2
    PERCENTILE = 3  # as a share, 0 to 1


class WeightColumn(IntEnum):
    """Columns of the regime weights W (the weight on regime 0 over time)."""
    AT_ESTIMATE = 0
    AT_STARTING_THRESHOLD = 1


class _ResultBlocks:
    """The column blocks of R by name: `wide_names` blocks of `wide_width`
    columns each, then `narrow_names` blocks of `narrow_width` columns."""

    def __init__(self, R: np.ndarray, n_horizons: int, wide_names: tuple[str, ...], wide_width: int,
                 narrow_names: tuple[str, ...], narrow_width: int):
        self._first_column: dict[str, int] = {}
        self._width: dict[str, int] = {}
        next_column = 0
        for names, width in ((wide_names, wide_width), (narrow_names, narrow_width)):
            for name in names:
                self._first_column[name] = next_column
                self._width[name] = width
                next_column += width
        expected_shape = (n_horizons, next_column)
        if R.shape != expected_shape:
            raise ValueError(f"Unexpected result shape {R.shape}, expected {expected_shape}")
        self._R = R

    def __call__(self, name: str) -> np.ndarray:
        first = self._first_column[name]
        return self._R[:, first:first + self._width[name]]


def unpack(R: np.ndarray, S: np.ndarray) -> dict[str, Any]:
    """Split the linear model's R into named arrays. IRF arrays are
    [variable][side][horizon]; serial-correlation and comparison arrays are
    [variable][horizon].

    A serial correlation that is not defined is NaN in R (with LP-IV, the
    proxied variable at horizon 0, where the first stage fixes the fit) and
    None here, since NaN is not valid JSON. Any other NaN becomes None too."""
    S = np.asarray(S, dtype=float).ravel()
    n_sides = int(S[LinearSummary.N_SIDES])
    n_responses = int(S[LinearSummary.N_RESPONSES])
    h_max = int(S[LinearSummary.H_MAX])
    n_horizons = h_max + 1
    blocks = _ResultBlocks(np.asarray(R, dtype=float), n_horizons,
                           LINEAR_BY_SIDE_BLOCKS, n_sides * n_responses, LINEAR_BY_RESPONSE_BLOCKS, n_responses)

    def by_side(name: str) -> list:
        # Columns are ordered (response, side): response * n_sides + side
        by_response_and_side = blocks(name).T.reshape(n_responses, n_sides, n_horizons)
        return [_nan_to_none(sides) for sides in by_response_and_side]

    def by_response(name: str) -> list:
        return _nan_to_none(blocks(name).T)

    has_two_sides = n_sides == 2
    comparison = {part: by_response(f"comparison_{part}") for part in BAND} if has_two_sides else None
    return {
        "model": "linear",
        "l": n_sides,
        "N": n_responses,
        "h_max": h_max,
        "lp": {"point": by_side("lp_point"), "lower": by_side("lp_lower"), "upper": by_side("lp_upper")},
        "blp": {"mean": by_side("blp_mean"), "median": by_side("blp_median"), "lower": by_side("blp_lower"),
                "upper": by_side("blp_upper")},
        "serial_correlation": _serial_correlation(S, LinearSummary.FIRST_SERIAL_CORRELATION_ORDER, by_response),
        "comparison": comparison,
        "summary": _summary(S, LinearSummary),
    }


def _serial_correlation(S: np.ndarray, first_order_position: int, by_response: Callable[[str], list]) -> list:
    """The serial correlation by horizon at each of the three orders reported."""
    orders = S[first_order_position:first_order_position + N_SERIAL_CORRELATION_ORDERS]
    return [
        {"order": int(order), **{part: by_response(f"serial_correlation_{position}_{part}") for part in BAND}}
        for position, order in enumerate(orders)
    ]


def _summary(S: np.ndarray, positions: type[LinearSummary] | type[RegimesSummary]) -> dict[str, float | None]:
    return {
        "avg_abs_cross_correlation": _finite(S[positions.AVG_ABS_CROSS_CORRELATION]),
        "avg_first_order_serial_correlation": _finite(S[positions.AVG_FIRST_ORDER_SERIAL_CORRELATION]),
        # The second order reported (L+1), averaged over horizons h >= L+1 (None if there are none)
        "avg_next_order_serial_correlation": _finite(S[positions.AVG_NEXT_ORDER_SERIAL_CORRELATION]),
    }


def _finite(value: float) -> float | None:
    """NaN and infinities are not valid JSON."""
    return float(value) if np.isfinite(value) else None


def _nan_to_none(rows: np.ndarray) -> list:
    return [[_finite(value) for value in row] for row in rows]


def unpack_regimes(R: np.ndarray, W: np.ndarray, G: np.ndarray, S: np.ndarray) -> dict[str, Any]:
    """Split the state-dependent model's outputs. IRF arrays are
    [variable][regime][horizon], regime 0 (low transition variable) first;
    the regime differences (regime 0 minus regime 1) are [variable][horizon].
    NaN (e.g. classical LP standard errors when a regression has no degrees
    of freedom left) becomes None."""
    S = np.asarray(S, dtype=float).ravel()
    n_responses = int(S[RegimesSummary.N_RESPONSES])
    h_max = int(S[RegimesSummary.H_MAX])
    estimated = bool(S[RegimesSummary.ESTIMATED])
    blocks = _ResultBlocks(np.asarray(R, dtype=float), h_max + 1,
                           REGIMES_BY_REGIME_BLOCKS, N_REGIMES * n_responses,
                           REGIMES_BY_RESPONSE_BLOCKS, n_responses)

    def by_regime(name: str) -> list:
        # Columns are ordered (response, regime): response * 2 + regime
        block = blocks(name)
        return [_nan_to_none(block[:, N_REGIMES * response:N_REGIMES * (response + 1)].T)
                for response in range(n_responses)]

    def by_response(name: str) -> list:
        return _nan_to_none(blocks(name).T)

    n_grid_columns, n_weight_columns = len(GridColumn), len(WeightColumn)
    G = np.asarray(G, dtype=float).reshape(-1, n_grid_columns) if np.size(G) else np.zeros((0, n_grid_columns))
    W = np.asarray(W, dtype=float).reshape(-1, n_weight_columns)
    has_grid = estimated and G.shape[0] > 0
    mass_near_ends = [_finite(S[RegimesSummary.MASS_NEAR_LOWER_END]), _finite(S[RegimesSummary.MASS_NEAR_UPPER_END])]
    return {
        "model": "regimes",
        "N": n_responses,
        "h_max": h_max,
        "lp": {"point": by_regime("lp_point"), "lower": by_regime("lp_lower"), "upper": by_regime("lp_upper")},
        "lp_at_estimate": {"point": by_regime("lp_at_estimate_point"), "lower": by_regime("lp_at_estimate_lower"),
                           "upper": by_regime("lp_at_estimate_upper")},
        "blp": {"mean": by_regime("blp_mean"), "lower": by_regime("blp_lower"), "upper": by_regime("blp_upper")},
        "difference": {part: by_response(f"difference_{part}") for part in BAND},
        "serial_correlation": _serial_correlation(S, RegimesSummary.FIRST_SERIAL_CORRELATION_ORDER, by_response),
        "summary": _summary(S, RegimesSummary),
        "regime_weights": {
            "estimate": [_finite(weight) for weight in W[:, WeightColumn.AT_ESTIMATE]],
            "start": [_finite(weight) for weight in W[:, WeightColumn.AT_STARTING_THRESHOLD]],
        },
        "threshold": {
            "estimated": estimated,
            "value": _finite(S[RegimesSummary.THRESHOLD]),
            "percentile": _finite(100 * S[RegimesSummary.THRESHOLD_PERCENTILE]),
            "sd": _finite(S[RegimesSummary.THRESHOLD_SD]) if estimated else None,
            "start": _finite(S[RegimesSummary.STARTING_THRESHOLD]),
            "mass_near_ends": mass_near_ends if estimated else None,
            "at_bound": bool(S[RegimesSummary.AT_BOUND]),
            "few_observations": bool(S[RegimesSummary.FEW_OBSERVATIONS]),
            "grid": _threshold_grid(G) if has_grid else None,
        },
    }


def _grid_interval_widths(grid: np.ndarray) -> np.ndarray:
    """Width of the interval each point of an increasing grid stands for: half
    the distance to each neighbour (as in blp_regimes_estimate.m)."""
    widths = np.ones_like(grid)
    if grid.size >= 2:
        widths[1:-1] = (grid[2:] - grid[:-2]) / 2
        widths[0] = (grid[1] - grid[0]) / 2
        widths[-1] = (grid[-1] - grid[-2]) / 2
    return widths


def _threshold_grid(G: np.ndarray) -> dict[str, list]:
    """The threshold's grid of candidates with its posterior and prior: per
    unit of the transition variable, and per percentile point (the scale of
    the threshold figure in blp_regimes_plot.m, which is smooth where the
    candidates are evenly spaced in percentiles)."""
    value = G[:, GridColumn.VALUE]
    posterior = G[:, GridColumn.POSTERIOR]
    prior = G[:, GridColumn.PRIOR]
    percentile_share = G[:, GridColumn.PERCENTILE]
    with np.errstate(divide="ignore", invalid="ignore"):
        units_per_percentile_point = _grid_interval_widths(value) / _grid_interval_widths(percentile_share) / 100

    def finite(values: np.ndarray) -> list:
        return [_finite(x) for x in values]

    return {
        "value": finite(value),
        "posterior": finite(posterior),
        "prior": finite(prior),
        "percentile": finite(100 * percentile_share),
        "posterior_per_percentile": finite(posterior * units_per_percentile_point),
        "prior_per_percentile": finite(prior * units_per_percentile_point),
    }


def build_result(inputs: RunInputs, outputs: tuple[np.ndarray, ...], seconds: float) -> dict[str, Any]:
    """The JSON result: (R, S) from the linear model, (R, W, G, S) from the state-dependent one."""
    options = inputs.options
    is_regimes = options.model == "regimes"
    result = unpack_regimes(*outputs) if is_regimes else unpack(*outputs)
    labels = {
        "responses": inputs.response_names,
        "units": inputs.response_units,
        "shock": inputs.shock_name,
        "controls": inputs.control_names,
        "periods": inputs.periods,
    }
    if is_regimes:
        labels["transition"] = inputs.transition_name
        labels["regimes"] = [f"low {inputs.transition_name}", f"high {inputs.transition_name}"]
    else:
        labels["sides"] = ["positive shock", "negative shock"] if result["l"] == 2 else ["shock"]
    result["labels"] = labels
    result["meta"] = {
        "options": options.to_dict(),
        "coverage": options.coverage,
        "serial_correlation_coverage": SERIAL_CORRELATION_COVERAGE,
        "sign_restrictions": inputs.sign_restr.astype(int).tolist(),
        "draws": {"burn_in": BURN_IN, "keep": KEEP},
        "seed": SEED,
        "observations": int(inputs.shock.size),
        "seconds": round(seconds, 2),
    }
    return result
