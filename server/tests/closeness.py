"""Closeness checks between backend results and the MATLAB fixtures
(server/tests/fixtures, written by matlab-codegen/export_fixtures.m).

Two levels:

* exact     The generated C uses MATLAB's random number generators and the
            same seed, so results agree up to floating-point noise between
            MATLAB's linear algebra libraries and the generated loops
            (observed: at most ~1e-6 of each block's magnitude).
* statistical  For sign-restricted cases a tiny floating-point difference can
            flip one accept/reject decision, after which the Gibbs chains
            follow different (equally valid) paths. Then only Monte Carlo
            agreement can be expected.
"""

from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path

import numpy as np

FIXTURES = Path(__file__).resolve().parent / "fixtures"

# Agreement to ~5 significant digits of each block's magnitude. Real logic
# errors move results by O(magnitude), so this is far from both.
EXACT_RTOL_OF_SCALE = 1e-5
# Statistical agreement: posterior means within this fraction of MATLAB's band
# width (see statistically_close).
STATISTICAL_BAND_FRACTION = 0.25

IRF_BLOCKS = ("lp_point", "lp_lower", "lp_upper", "blp_mean", "blp_median", "blp_lower", "blp_upper")
# sc1/sc2/sc5: the three serial correlation orders reported ([1, L+1, L+4], i.e.
# 1st, 2nd and 5th with one lagged disturbance), named after the baseline.
VAR_BLOCKS = ("sc1_mean", "sc1_lower", "sc1_upper", "sc2_mean", "sc2_lower", "sc2_upper",
              "sc5_mean", "sc5_lower", "sc5_upper", "cmp_mean", "cmp_lower", "cmp_upper")
SUMMARY = ("avg_abs_cross_corr", "avg_first_order", "avg_next_order", "sc_orders")


def decode(m: dict) -> np.ndarray:
    """Matrix stored as {shape, column-major data} by export_fixtures.m."""
    shape = tuple(int(s) for s in m["shape"])
    if not m["data"]:
        return np.zeros(shape)
    return np.array(m["data"], dtype=float).reshape(shape, order="F")


@dataclass
class Fixture:
    name: str
    restricted: bool
    meta: dict
    endog: np.ndarray
    shock: np.ndarray
    bx: np.ndarray
    sign_restr: np.ndarray
    settings: list[float]
    R: np.ndarray
    S: np.ndarray

    @classmethod
    def load(cls, path: Path) -> "Fixture":
        fx = json.loads(path.read_text())
        i, o = fx["inputs"], fx["outputs"]
        return cls(fx["name"], bool(fx["restricted"]), fx["meta"], decode(i["endog"]),
                   decode(i["shock"]).ravel(), decode(i["bx"]), decode(i["sign_restr"]).ravel(),
                   decode(i["settings"]).ravel().tolist(), decode(o["R"]), decode(o["S"]).ravel())


def all_fixtures() -> list[Path]:
    return sorted(FIXTURES.glob("*.json"))


def split_blocks(R: np.ndarray, S: np.ndarray) -> dict[str, np.ndarray]:
    l, N = int(S[3]), int(S[5])
    w = l * N
    blocks = {name: R[:, i * w:(i + 1) * w] for i, name in enumerate(IRF_BLOCKS)}
    base = 7 * w
    blocks.update({name: R[:, base + i * N:base + (i + 1) * N] for i, name in enumerate(VAR_BLOCKS)})
    blocks.update({name: np.array([S[i]]) for i, name in enumerate(SUMMARY[:3])})
    blocks["sc_orders"] = S[7:10]
    return blocks


@dataclass
class BlockReport:
    block: str
    max_abs_diff: float
    max_diff_over_scale: float
    passed: bool
    mode: str  # "exact" or "statistical"


def compare_exact(actual: np.ndarray, expected: np.ndarray) -> tuple[float, float, bool]:
    if actual.shape != expected.shape:
        return float("inf"), float("inf"), False
    if not expected.size:
        return 0.0, 0.0, True
    # NaN marks a statistic that is not defined (e.g. LP-IV, proxied variable,
    # horizon 0): it must be NaN in the same places, and the rest must agree.
    undefined = np.isnan(expected)
    if not np.array_equal(np.isnan(actual), undefined):
        return float("inf"), float("inf"), False
    if undefined.all():
        return 0.0, 0.0, True
    actual, expected = actual[~undefined], expected[~undefined]
    diff = np.abs(actual - expected)
    scale = float(np.max(np.abs(expected)))
    if scale == 0.0:
        scale = 1.0
    max_diff = float(np.max(diff))
    return max_diff, max_diff / scale, bool(max_diff <= EXACT_RTOL_OF_SCALE * scale + 1e-12)



def statistically_close(actual_mean: np.ndarray, expected_mean: np.ndarray,
                        expected_lower: np.ndarray, expected_upper: np.ndarray) -> np.ndarray:
    """Elementwise: is the backend's posterior mean within Monte Carlo error of
    MATLAB's, given MATLAB's equal-tailed band at the same horizon and variable
    (68%, 99% for prior-only runs, 95% for serial correlations)?

    Returns a boolean array with the shape of expected_mean. Entries that are
    NaN in both (a statistic that is not defined) count as close.
    """
    # Two independent runs of 475 near-independent draws have posterior means
    # about sqrt(2/475) = 0.065 posterior standard deviations apart. The
    # narrowest band here (68%) is about 2 standard deviations wide, so a
    # quarter of the band width is at least 0.5 standard deviations: far more
    # than chance gives in any of the hundreds of cells compared, and far less
    # than a logic error, which moves results by about a band width.
    width = expected_upper - expected_lower
    floor = 1e-6 * max(1.0, float(np.nanmax(np.abs(expected_mean), initial=0.0)))  # a band of zero width
    both_undefined = np.isnan(actual_mean) & np.isnan(expected_mean)
    with np.errstate(invalid="ignore"):
        close = np.abs(actual_mean - expected_mean) <= STATISTICAL_BAND_FRACTION * width + floor
    return close | both_undefined


def compare_fixture(fx: Fixture, R: np.ndarray, S: np.ndarray) -> list[BlockReport]:
    got, want = split_blocks(R, S), split_blocks(fx.R, fx.S)
    reports = []
    for name in want:
        max_abs, rel, ok = compare_exact(got[name], want[name])
        reports.append(BlockReport(name, max_abs, rel, ok, "exact"))

    if fx.restricted and not all(r.passed for r in reports):
        # Chains may have diverged after an accept/reject flip: judge the
        # Bayesian blocks statistically against MATLAB's bands.
        stat = {}
        for prefix in ("blp", "sc1", "sc2", "sc5", "cmp"):
            mean = "blp_mean" if prefix == "blp" else f"{prefix}_mean"
            if want[mean].size:
                stat[prefix] = bool(np.all(statistically_close(
                    got[mean], want[mean], want[f"{prefix}_lower"], want[f"{prefix}_upper"])))
        for r in reports:
            prefix = r.block.split("_")[0]
            if prefix in stat and not r.block.startswith("lp_"):
                r.passed, r.mode = stat[prefix], "statistical"
            elif r.block in SUMMARY[:3]:
                r.mode = "statistical"
                r.passed = r.max_abs_diff < 0.05  # averages of correlations, bounded by 1
    return reports


def markdown_table(results: dict[str, list[BlockReport]]) -> str:
    lines = ["# MATLAB vs backend closeness", "",
             f"Exact tolerance: max |diff| <= {EXACT_RTOL_OF_SCALE:g} x max |MATLAB value| per block.", "",
             "| case | block | max abs diff | diff / scale | mode | result |",
             "|---|---|---:|---:|---|---|"]
    for case, reports in sorted(results.items()):
        for r in reports:
            lines.append(f"| {case} | {r.block} | {r.max_abs_diff:.3g} | {r.max_diff_over_scale:.3g} | "
                         f"{r.mode} | {'pass' if r.passed else '**FAIL**'} |")
    return "\n".join(lines) + "\n"
