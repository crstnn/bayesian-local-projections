"""Unpack the entry point's result matrix R and summary vector S (layout in
matlab-codegen/blp_webtool_entry.m) into JSON for the frontend."""

from __future__ import annotations

from typing import Any

import numpy as np

from .options import BURN_IN, KEEP, SEED
from .run_request import RunInputs


def unpack(R: np.ndarray, S: np.ndarray) -> dict[str, Any]:
    """Split R into named arrays. IRF arrays are [variable][side][horizon];
    serial-correlation and comparison arrays are [variable][horizon]."""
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
        return R[:, start:start + N].T.tolist()

    out = {
        "l": l,
        "N": N,
        "h_max": h_max,
        "lp": {"point": irf_block(0), "lower": irf_block(1), "upper": irf_block(2)},
        "blp": {"mean": irf_block(3), "median": irf_block(4), "lower": irf_block(5), "upper": irf_block(6)},
        "serial_correlation": {
            f"order{order}": {"mean": var_block(3 * k), "lower": var_block(3 * k + 1), "upper": var_block(3 * k + 2)}
            for k, order in enumerate((1, 2, 5))
        },
        "comparison": (
            {"mean": var_block(9), "lower": var_block(10), "upper": var_block(11)} if l == 2 else None
        ),
        "summary": {
            "avg_abs_cross_correlation": float(S[0]),
            "avg_first_order_serial_correlation": float(S[1]),
            "avg_second_order_serial_correlation": float(S[2]),
        },
    }
    return out


def build_result(inputs: RunInputs, R: np.ndarray, S: np.ndarray, seconds: float) -> dict[str, Any]:
    out = unpack(R, S)
    opts = inputs.options
    out["labels"] = {
        "responses": inputs.response_names,
        "units": inputs.response_units,
        "shock": inputs.shock_name,
        "controls": inputs.control_names,
        "sides": ["positive shock", "negative shock"] if out["l"] == 2 else ["shock"],
        "periods": inputs.periods,
    }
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
