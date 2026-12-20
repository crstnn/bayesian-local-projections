"""Unpack the entry point's result matrix R and summary vector S (layout in
codegen-tools/blp_webtool_entry.m) into JSON for the frontend."""

from __future__ import annotations

from typing import Any

import numpy as np

from .options import BURN_IN, KEEP, SEED
from .run_request import RunInputs


def unpack(R: np.ndarray, S: np.ndarray) -> dict[str, Any]:
    """Split R into named arrays. IRF arrays are [variable][side][horizon];
    serial-correlation and comparison arrays are [variable][horizon].

    A serial correlation that is not defined is NaN in R (with LP-IV, the
    proxied variable at horizon 0, where the first stage fixes the fit) and
    None here, since NaN is not valid JSON."""
    S = np.asarray(S, dtype=float).ravel()
    l, N, h_max = int(S[3]), int(S[5]), int(S[6])
    H = h_max + 1
    R = np.asarray(R, dtype=float)
    w = l * N
    expected = 7 * w + 12 * N
    if R.shape != (H, expected):
        raise ValueError(f"Unexpected result shape {R.shape}, expected {(H, expected)}")

    def irf_block(i: int) -> list:
        blk = R[:, i * w:(i + 1) * w]  # columns ordered (variable j, side s) -> j*l + s
        return blk.T.reshape(N, l, H).tolist()

    def var_block(i: int) -> list:
        start = 7 * w + i * N
        return _nan_to_none(R[:, start:start + N].T)

    out = {
        "model": "linear",
        "l": l,
        "N": N,
        "h_max": h_max,
        "lp": {"point": irf_block(0), "lower": irf_block(1), "upper": irf_block(2)},
        "blp": {"mean": irf_block(3), "median": irf_block(4), "lower": irf_block(5), "upper": irf_block(6)},
        "serial_correlation": _serial_correlation(S[7:10], var_block),
        "comparison": (
            {"mean": var_block(9), "lower": var_block(10), "upper": var_block(11)} if l == 2 else None
        ),
        "summary": _summary(S[0:3]),
    }
    return out


def _serial_correlation(orders: np.ndarray, block) -> list:
    """Three orders, [1, L+1, L+4] for L lagged previous-horizon disturbances; block(i) is the i-th of their 9 blocks."""
    return [{"order": int(order), "mean": block(3 * k), "lower": block(3 * k + 1), "upper": block(3 * k + 2)}
            for k, order in enumerate(orders)]


def _summary(avg: np.ndarray) -> dict[str, float | None]:
    return {
        "avg_abs_cross_correlation": _finite(avg[0]),
        "avg_first_order_serial_correlation": _finite(avg[1]),
        # Order L+1, averaged over horizons h >= L+1 (None if there are none)
        "avg_next_order_serial_correlation": _finite(avg[2]),
    }


def _finite(x: float) -> float | None:
    return float(x) if np.isfinite(x) else None


def _nan_to_none(a: np.ndarray) -> list:
    return [[_finite(x) for x in row] for row in a]


def unpack_regimes(R: np.ndarray, W: np.ndarray, G: np.ndarray, S: np.ndarray) -> dict[str, Any]:
    """Split the state-dependent model's outputs (layout in
    codegen-tools/blp_regimes_entry.m). IRF arrays are
    [variable][regime][horizon], regime 0 (low transition variable) first;
    the regime differences (regime 0 minus regime 1) are [variable][horizon].
    NaN (e.g. classical LP standard errors when a regression has no degrees
    of freedom left) becomes None."""
    S = np.asarray(S, dtype=float).ravel()
    N, h_max, estimated = int(S[8]), int(S[9]), bool(S[10])
    H = h_max + 1
    R = np.asarray(R, dtype=float)
    w = 2 * N
    if R.shape != (H, 9 * w + 12 * N):
        raise ValueError(f"Unexpected result shape {R.shape}, expected {(H, 9 * w + 12 * N)}")

    def regime_block(i: int) -> list:
        blk = R[:, i * w:(i + 1) * w]  # columns (variable j, regime r) -> 2j + r
        return [_nan_to_none(blk[:, 2 * j:2 * j + 2].T) for j in range(N)]

    def diff_block(i: int) -> list:
        start = 9 * w + i * N
        return _nan_to_none(R[:, start:start + N].T)

    G = np.asarray(G, dtype=float).reshape(-1, 4) if np.size(G) else np.zeros((0, 4))
    W = np.asarray(W, dtype=float).reshape(-1, 2)
    return {
        "model": "regimes",
        "N": N,
        "h_max": h_max,
        "lp": {"point": regime_block(0), "lower": regime_block(1), "upper": regime_block(2)},
        "lp_at_estimate": {"point": regime_block(3), "lower": regime_block(4), "upper": regime_block(5)},
        "blp": {"mean": regime_block(6), "lower": regime_block(7), "upper": regime_block(8)},
        "difference": {"mean": diff_block(0), "lower": diff_block(1), "upper": diff_block(2)},
        "serial_correlation": _serial_correlation(S[15:18], lambda i: diff_block(3 + i)),
        "summary": _summary(S[12:15]),
        "regime_weights": {"estimate": [_finite(x) for x in W[:, 0]], "start": [_finite(x) for x in W[:, 1]]},
        "threshold": {
            "estimated": estimated,
            "value": _finite(S[0]),
            "percentile": _finite(100 * S[1]),
            "sd": _finite(S[2]) if estimated else None,
            "start": _finite(S[3]),
            "mass_near_ends": [_finite(S[4]), _finite(S[5])] if estimated else None,
            "at_bound": bool(S[6]),
            "few_observations": bool(S[7]),
            "grid": _threshold_grid(G) if estimated and G.shape[0] else None,
        },
    }


def _halfwidth(x: np.ndarray) -> np.ndarray:
    """Width of the interval each point of an increasing grid stands for (as in blp_regimes_estimate.m)."""
    w = np.ones_like(x)
    if x.size >= 2:
        w[1:-1] = (x[2:] - x[:-2]) / 2
        w[0], w[-1] = (x[1] - x[0]) / 2, (x[-1] - x[-2]) / 2
    return w


def _threshold_grid(G: np.ndarray) -> dict[str, list]:
    """The threshold's grid of candidates with its posterior and prior: per
    unit of the transition variable, and per percentile point (the scale of
    the threshold figure in blp_regimes_plot.m, which is smooth where the
    candidates are evenly spaced in percentiles)."""
    value, post, prior, p = G[:, 0], G[:, 1], G[:, 2], G[:, 3]
    with np.errstate(divide="ignore", invalid="ignore"):
        per_point = _halfwidth(value) / _halfwidth(p) / 100  # original units per percentile point
    return {
        "value": [_finite(x) for x in value],
        "posterior": [_finite(x) for x in post],
        "prior": [_finite(x) for x in prior],
        "percentile": [_finite(100 * x) for x in p],
        "posterior_per_percentile": [_finite(x) for x in post * per_point],
        "prior_per_percentile": [_finite(x) for x in prior * per_point],
    }


def build_result(inputs: RunInputs, outputs: tuple[np.ndarray, ...], seconds: float) -> dict[str, Any]:
    """The JSON result: (R, S) from the linear model, (R, W, G, S) from the state-dependent one."""
    opts = inputs.options
    regimes = opts.model == "regimes"
    out = unpack_regimes(*outputs) if regimes else unpack(*outputs)
    out["labels"] = {
        "responses": inputs.response_names,
        "units": inputs.response_units,
        "shock": inputs.shock_name,
        "controls": inputs.control_names,
        "periods": inputs.periods,
    }
    if regimes:
        out["labels"]["transition"] = inputs.transition_name
        out["labels"]["regimes"] = [f"low {inputs.transition_name}", f"high {inputs.transition_name}"]
    else:
        out["labels"]["sides"] = ["positive shock", "negative shock"] if out["l"] == 2 else ["shock"]
    out["meta"] = {
        "options": opts.to_dict(),
        "coverage": opts.coverage,
        "serial_correlation_coverage": 0.95,
        "sign_restrictions": inputs.sign_restr.astype(int).tolist(),
        "draws": {"burn_in": BURN_IN, "keep": KEEP},
        "seed": SEED,
        "observations": int(inputs.shock.size),
        "seconds": round(seconds, 2),
    }
    return out
