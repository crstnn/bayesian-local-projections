"""Layer L3: the full HTTP path (validation, request building, the streamed
run in a child process, result unpacking) reproduces MATLAB. Uses the
nz_baseline fixture, which has the web tool's fixed 500/1500 draws."""

from __future__ import annotations

import json

import numpy as np
import pytest

from blp_api import create_app
from blp_api.config import Config
from blp_api.options import BURN_IN, KEEP
from blp_api.results import unpack
from tests.closeness import EXACT_RTOL_OF_SCALE, FIXTURES, Fixture


def options_from_settings(s: list[float]) -> dict:
    ident = "iv" if s[9] else ("normalize" if s[8] else "raw")
    return {"p": int(s[0]), "h_max": int(s[1]), "proxied": bool(s[3]), "trend": bool(s[4]),
            "piger_stockwell": bool(s[5]), "leads": bool(s[6]), "sign_asymmetry": bool(s[7]),
            "identification": ident, "prior": "shape" if s[10] else "uninformative",
            "impact_prior": bool(s[11]), "prior_only": bool(s[12]),
            **({"peak": int(s[17])} if s[17] > 0 else {})}


def payload_from_fixture(fx: Fixture) -> dict:
    return {
        "frequency": "m" if fx.settings[2] else "q",
        "options": options_from_settings(fx.settings),
        "proxied_index": 0,
        "shock": {"name": "shock", "values": fx.shock.tolist()},
        "responses": [{"name": f"y{j + 1}", "values": fx.endog[:, j].tolist(),
                       "impact_sign": int(fx.sign_restr[j])} for j in range(fx.endog.shape[1])],
        "controls": [{"name": f"x{j + 1}", "values": fx.bx[:, j].tolist()} for j in range(fx.bx.shape[1])],
    }


def run_stream(client, payload) -> list[dict]:
    resp = client.post("/api/run", json=payload)
    assert resp.status_code == 200, resp.get_data(as_text=True)
    return [json.loads(line) for line in resp.get_data(as_text=True).splitlines() if line.strip()]


def assert_nested_close(got, want, path=""):
    got, want = np.asarray(got, dtype=float), np.asarray(want, dtype=float)
    assert got.shape == want.shape, f"{path}: shape {got.shape} vs {want.shape}"
    scale = float(np.max(np.abs(want))) if want.size else 1.0
    assert np.max(np.abs(got - want), initial=0.0) <= EXACT_RTOL_OF_SCALE * max(scale, 1e-300) + 1e-12, path


@pytest.fixture()
def client(lib_path):
    app = create_app(Config(lib_path=str(lib_path), runs_per_hour=0))
    return app.test_client()


def test_api_run_matches_matlab(client):
    fx = Fixture.load(FIXTURES / "nz_baseline.json")
    assert fx.settings[14:16] == [BURN_IN, KEEP], "nz_baseline must use the web tool's draws"

    lines = run_stream(client, payload_from_fixture(fx))
    kinds = [line["type"] for line in lines]
    assert kinds[0] == "started" and kinds[-1] == "result", kinds
    progress = [line for line in lines if line["type"] == "progress"]
    assert progress and progress[-1]["draw"] == progress[-1]["total"] == BURN_IN + KEEP

    got = lines[-1]["result"]
    want = unpack(fx.R, fx.S)
    for group in ("lp", "blp"):
        for key in want[group]:
            assert_nested_close(got[group][key], want[group][key], f"{group}.{key}")
    for order, blocks in want["serial_correlation"].items():
        for key in blocks:
            assert_nested_close(got["serial_correlation"][order][key], blocks[key], f"sc.{order}.{key}")
    for key, value in want["summary"].items():
        assert abs(got["summary"][key] - value) <= 1e-8, key

    # A repeated identical request is answered from the cache.
    again = run_stream(client, payload_from_fixture(fx))
    assert again[-1]["type"] == "result" and again[-1]["cached"] is True
