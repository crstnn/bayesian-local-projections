"""The state-dependent model: the compiled library (layer L2) and the full
HTTP path (layer L3) reproduce the MATLAB results in
server/tests/fixtures_regimes (written by codegen-tools/export_regimes_fixtures.m)."""

from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path

import numpy as np
import pytest

from blp_api import create_app
from blp_api.config import Config
from blp_api.native import BLPLibrary
from blp_api.options import BURN_IN, KEEP
from blp_api.results import unpack_regimes
from tests.closeness import EXACT_RTOL_OF_SCALE, compare_exact, decode
from tests.test_matlab_closeness import _current_source_hash

FIXTURES = Path(__file__).resolve().parent / "fixtures_regimes"
FIXTURE_PATHS = sorted(FIXTURES.glob("*.json"))
BLOCKS = ("lp_point", "lp_lower", "lp_upper", "lp_est_point", "lp_est_lower", "lp_est_upper",
          "blp_mean", "blp_lower", "blp_upper")
DIFF_BLOCKS = ("diff_mean", "diff_lower", "diff_upper", *(f"sc{o}_{b}" for o in (1, 2, 3) for b in ("mean", "lower", "upper")))


@dataclass
class RegimesFixture:
    name: str
    meta: dict
    dates: np.ndarray
    endog: np.ndarray
    shock: np.ndarray
    transition: np.ndarray
    bx: np.ndarray
    sign_restr: np.ndarray
    settings: list[float]
    dummies: np.ndarray
    dummy_eq: np.ndarray
    outputs: tuple[np.ndarray, np.ndarray, np.ndarray, np.ndarray]

    @classmethod
    def load(cls, path: Path) -> "RegimesFixture":
        fx = json.loads(path.read_text())
        i, o = fx["inputs"], fx["outputs"]
        return cls(fx["name"], fx["meta"], decode(i["dates"]).ravel(), decode(i["endog"]), decode(i["shock"]).ravel(),
                   decode(i["transition"]).ravel(), decode(i["bx"]), decode(i["sign_restr"]).ravel(),
                   decode(i["settings"]).ravel().tolist(), decode(i["dummies"]), decode(i["dummy_eq"]),
                   (decode(o["R"]), decode(o["W"]), decode(o["G"]), decode(o["S"]).ravel()))


def blocks(R: np.ndarray, W: np.ndarray, G: np.ndarray, S: np.ndarray) -> dict[str, np.ndarray]:
    N = int(S[8])
    w = 2 * N
    out = {name: R[:, i * w:(i + 1) * w] for i, name in enumerate(BLOCKS)}
    out.update({name: R[:, 9 * w + i * N:9 * w + (i + 1) * N] for i, name in enumerate(DIFF_BLOCKS)})
    out.update({"weights": W, "grid": G, "threshold": S[:6], "flags": S[6:]})
    return out


def is_prior_only(fx: RegimesFixture) -> bool:
    return bool(fx.settings[22])


def test_fixtures_exist():
    assert FIXTURE_PATHS, "no fixtures: run codegen-tools/export_regimes_fixtures.m"


@pytest.mark.parametrize("path", FIXTURE_PATHS, ids=lambda p: p.stem)
def test_fixture_matches_matlab_sources(path: Path):
    fx = RegimesFixture.load(path)
    assert fx.meta["source_hash"] == _current_source_hash(), (
        f"{fx.name} was exported from older MATLAB sources: rerun export_regimes_fixtures in codegen-tools/")


@pytest.mark.parametrize("path", FIXTURE_PATHS, ids=lambda p: p.stem)
def test_library_matches_matlab(path: Path, lib_path):
    fx = RegimesFixture.load(path)
    got = BLPLibrary(lib_path).run_regimes(fx.endog, fx.shock, fx.transition, fx.bx, fx.sign_restr, fx.settings,
                                           fx.dummies, fx.dummy_eq)
    want = blocks(*fx.outputs)
    # When the threshold piles up at an end of its range (flagged by the run), one
    # regime has very few observations and the classical LP at the estimated
    # threshold is nearly singular: a threshold difference of 1e-14 moves its
    # coefficients by up to ~1e-3 of their scale at the last identified horizon
    ill_conditioned = bool(want["flags"][0])
    failed = []
    for name, actual in blocks(*got).items():
        # Residuals of coefficients drawn without the data: the serial correlations mean
        # nothing, magnify rounding, and are not shown
        if is_prior_only(fx) and name.startswith("sc"):
            continue
        if is_prior_only(fx) and name == "flags":
            averages = slice(6, 9)
            actual, want[name] = np.delete(actual, averages), np.delete(want[name], averages)
        max_abs, rel, ok = compare_exact(actual, want[name])
        if not ok and ill_conditioned and name.startswith("lp_est_"):
            ok = rel <= 2e-3
        if not ok:
            failed.append(f"{name}: max|diff| {max_abs:.3g}, diff/scale {rel:.3g}")
    assert not failed, f"{fx.name} differs from MATLAB:\n  " + "\n  ".join(failed)


def payload_from_fixture(fx: RegimesFixture) -> dict:
    s = fx.settings
    placement = {0: "default", 1: "value", 2: "percentile"}
    regimes = {"estimate_threshold": bool(s[12]), "threshold": placement[int(s[13])],
               "threshold_prior": "flat" if s[15] else "informative", "prior_centre": placement[int(s[16])],
               "gamma": s[18]}
    if s[13]:
        regimes["threshold_value"] = s[14]
    if s[16]:
        regimes["prior_centre_value"] = s[17]
    return {
        "frequency": "m" if s[2] else "q",
        "options": {"model": "regimes", "regimes": regimes, "p": int(s[0]), "h_max": int(s[1]),
                    "trend": bool(s[3]), "piger_stockwell": bool(s[4]), "leads": bool(s[5]),
                    "identification": "normalize" if s[6] else "raw", "impact_prior": bool(s[7]),
                    "proxied": bool(s[23]), "prior_only": bool(s[22]),
                    "scc_lags": int(s[20]), "flexibility": int(s[21]),
                    **({"peak": int(s[19])} if s[19] >= 0 else {})},
        "proxied_index": 0,
        "shock": {"name": "shock", "values": fx.shock.tolist()},
        "transition": {"name": "debt", "values": fx.transition.tolist()},
        "responses": [{"name": f"y{j + 1}", "values": fx.endog[:, j].tolist(),
                       "impact_sign": int(fx.sign_restr[j])} for j in range(fx.endog.shape[1])],
        "controls": [{"name": f"x{j + 1}", "values": fx.bx[:, j].tolist()} for j in range(fx.bx.shape[1])],
        "outliers": [{"index": int(np.argmax(fx.dummies[:, j])), "responses": np.flatnonzero(fx.dummy_eq[:, j]).tolist()}
                     for j in range(fx.dummies.shape[1])],
    }


def _close(got, want, path: str) -> None:
    got = np.array(got, dtype=float)  # None -> NaN
    want = np.array(want, dtype=float)
    _, _, ok = compare_exact(got, want)
    assert ok, f"{path} differs from MATLAB beyond {EXACT_RTOL_OF_SCALE:g} of its scale"


# Quick cases: an estimated threshold (with its grid), a fixed one, no proxied variable and the prior alone
@pytest.mark.parametrize("name", ["regimes_two_responses", "regimes_fixed_value", "regimes_no_proxy",
                                  "regimes_no_impact_prior", "regimes_prior_only"])
def test_api_run_matches_matlab(lib_path, name):
    fx = RegimesFixture.load(FIXTURES / f"{name}.json")
    assert fx.settings[9:11] == [BURN_IN, KEEP], f"{name} must use the web tool's draws"
    client = create_app(Config(lib_path=str(lib_path), runs_per_hour=0)).test_client()
    resp = client.post("/api/run", json=payload_from_fixture(fx))
    assert resp.status_code == 200, resp.get_data(as_text=True)
    lines = [json.loads(line) for line in resp.get_data(as_text=True).splitlines() if line.strip()]
    assert lines[-1]["type"] == "result", lines[-1]

    got, want = lines[-1]["result"], unpack_regimes(*fx.outputs)
    assert got["model"] == "regimes" and got["labels"]["regimes"] == ["low debt", "high debt"]
    for group in ("lp", "lp_at_estimate", "blp", "difference"):
        for key in want[group]:
            _close(got[group][key], want[group][key], f"{group}.{key}")
    if not is_prior_only(fx):
        for sc, sc_want in zip(got["serial_correlation"], want["serial_correlation"], strict=True):
            assert sc["order"] == sc_want["order"]
            for key in ("mean", "lower", "upper"):
                _close(sc[key], sc_want[key], f"serial_correlation {sc['order']}.{key}")
        _close(list(got["summary"].values()), list(want["summary"].values()), "summary")
    _close(got["regime_weights"]["estimate"], want["regime_weights"]["estimate"], "regime_weights")
    for key in ("value", "percentile", "start"):
        _close([got["threshold"][key]], [want["threshold"][key]], f"threshold.{key}")
    assert (got["threshold"]["grid"] is None) == (not fx.settings[12])
