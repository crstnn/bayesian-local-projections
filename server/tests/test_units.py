"""Unit tests for dates, options, request validation and result unpacking.

Transforms and data alignment run in the browser (blp-app/src/model/assemble.ts)."""

from __future__ import annotations

import json
import re
from dataclasses import fields
from pathlib import Path

import numpy as np
import pytest

from blp_api import create_app, options
from blp_api.config import Config
from blp_api.options import OptionsError, min_observations, parse_options, settings_vector
from blp_api.periods import label, parse_period
from blp_api.run_request import RequestError, parse_run_request
from blp_api.results import unpack


# --- periods ---------------------------------------------------------------

@pytest.mark.parametrize("value,freq,expected", [
    ("2000Q2", "q", "2000Q2"), ("2000:Q2", "q", "2000Q2"), ("2000-04-01", "q", "2000Q2"),
    ("2000-06", "q", "2000Q2"), (2000.25, "q", "2000Q2"), ("2000.75", "q", "2000Q4"),
    ("2000-05-01", "m", "2000-05"), ("2000M05", "m", "2000-05"), ("2000Q3", "m", "2000-07"),
])
def test_parse_period(value, freq, expected):
    assert label(parse_period(value, freq), freq) == expected


def test_decimal_dates_must_be_on_boundaries():
    with pytest.raises(ValueError):
        parse_period(2000.3, "q")


# --- options gating --------------------------------------------------------

def test_defaults_follow_specification():
    opts = parse_options({"frequency": "m"})
    assert (opts.p, opts.h_max, opts.trend, opts.leads, opts.prior, opts.identification) == (12, 60, True, True,
                                                                                           "shape", "raw")
    assert parse_options({}).p == 4 and opts.scc_lags == 1
    assert opts.impact_prior and opts.proxied and not opts.sign_asymmetry and not opts.piger_stockwell
    assert opts.peak == 18 and parse_options({}).peak == 6


def test_default_peak_stays_within_the_horizon():
    assert parse_options({"h_max": 4}).peak == 4
    assert parse_options({"h_max": 4, "peak": 2}).peak == 2
    assert parse_options({"peak": 0}).peak == 0


@pytest.mark.parametrize("raw,match", [
    ({"proxied": False, "identification": "normalize", "impact_prior": False}, "proxied"),
    ({"proxied": False}, "impact prior"),
    ({"identification": "iv", "piger_stockwell": True}, "Piger-Stockwell"),
    ({"h_max": 41}, "between 1 and 40"),
    ({"h_max": 10, "peak": 11}, "'peak' must be a whole number between 0 and 10"),
    ({"peak": -1}, "'peak'"),
    ({"flexibility": 6}, "'flexibility' must be one of 2, 4, 8, 12"),
    ({"p": 5}, "'p' must be a whole number between 1 and 4"),
    ({"frequency": "m", "p": 13}, "between 1 and 12"),
    ({"scc_lags": 10}, "'scc_lags' must be a whole number between 1 and 9"),
    ({"frequency": "m", "scc_lags": 25}, "between 1 and 24"),
    ({"scc_lags": 0}, "'scc_lags'"),
    ({"prior": "uninformative", "prior_only": True}, "nothing to simulate"),
])
def test_gating_rules(raw, match):
    with pytest.raises(OptionsError, match=match):
        parse_options(raw)


def test_settings_vector_layout():
    s = settings_vector(parse_options({"identification": "iv", "prior": "uninformative"}))
    assert len(s) == 20 and s[9] == 1 and s[8] == 0 and s[10] == 0 and s[13] == 9999 and s[17] == 6
    assert s[14:16] == [25, 475] and s[18] == 1 and s[19] == 8
    assert settings_vector(parse_options({"frequency": "m", "p": 12, "scc_lags": 24}))[18] == 24
    assert settings_vector(parse_options({"peak": 0, "flexibility": 2}))[17:] == [0, 1, 2]


def test_more_lagged_disturbances_need_a_longer_sample():
    base = min_observations(parse_options({}), 4, 3)
    assert min_observations(parse_options({"scc_lags": 9}), 4, 3) == base + 8


# --- run request validation ------------------------------------------------

def run_payload(T=103, **options):
    rng = np.random.default_rng(1)
    return {
        "frequency": "q",
        "options": options,
        "proxied_index": 1,
        "shock": {"name": "MP shock", "values": rng.normal(size=T).tolist()},
        "responses": [{"name": "GDP", "values": rng.normal(size=T).tolist(), "impact_sign": -1},
                      {"name": "OCR", "values": rng.normal(size=T).tolist(), "impact_sign": 1}],
        "controls": [{"name": "Oil", "values": rng.normal(size=T).tolist()}],
    }


def test_proxied_response_is_moved_first():
    inputs = parse_run_request(run_payload())
    assert inputs.response_names == ["OCR", "GDP"]
    assert inputs.sign_restr.tolist() == [1, -1]
    assert inputs.endog.shape == (103, 2) and inputs.bx.shape == (103, 1)


def test_the_uninformative_prior_leaves_out_the_sign_restrictions():
    assert parse_run_request(run_payload(prior="uninformative")).sign_restr.tolist() == [0, 0]


OTHER_VALUES = {"p": 2, "h_max": 12, "scc_lags": 2, "peak": 3, "flexibility": 2, "trend": False, "piger_stockwell": True,
                "leads": False, "identification": "normalize", "impact_prior": False, "prior_only": True}
LINEAR_ONLY = {"sign_asymmetry": True, "prior": "uninformative"}
OTHER_REGIME_VALUES = {"estimate_threshold": False, "threshold_prior": "flat", "gamma": 2}


def test_every_setting_changes_the_cache_key():
    def key(**options):
        payload = run_payload(T=200, **options)
        payload["transition"] = {"name": "debt", "values": np.random.default_rng(2).normal(size=200).tolist()}
        return parse_run_request(payload).cache_key()

    def changed_one_at_a_time(values):
        return [{name: value} for name, value in values.items()]

    linear = [{}, *changed_one_at_a_time({**OTHER_VALUES, **LINEAR_ONLY})]
    regimes = [{"model": "regimes", **change} for change in [
        {}, *changed_one_at_a_time(OTHER_VALUES),
        *({"regimes": change} for change in changed_one_at_a_time(OTHER_REGIME_VALUES)),
        {"regimes": {"prior_centre": "percentile", "prior_centre_value": 30}},
        {"regimes": {"estimate_threshold": False, "threshold": "percentile", "threshold_value": 30}}]]
    keys = [key(**options) for options in linear + regimes]
    assert len(set(keys)) == len(keys)
    assert set(OTHER_VALUES) | set(LINEAR_ONLY) | {"frequency", "proxied", "model", "regimes"} == {
        field.name for field in fields(options.ModelOptions)}


@pytest.mark.parametrize("part, value, match", [
    ("options", [1, 2], "Options must be a JSON object"),
    ("shock", "MP shock", "Each series must be a JSON object"),
    ("responses", [3, 4], "Each series must be a JSON object"),
    ("controls", ["Oil"], "Each series must be a JSON object"),
    ("periods", "2000Q1", "The dates must be a list"),
])
def test_parts_of_the_wrong_type_are_rejected(part, value, match):
    payload = run_payload()
    payload[part] = value
    with pytest.raises(RequestError, match=match):
        parse_run_request(payload)


def test_short_samples_are_rejected():
    with pytest.raises(RequestError, match="at least"):
        parse_run_request(run_payload(T=40))


def test_absurdly_large_values_are_rejected():
    payload = run_payload()
    payload["responses"][0]["values"] = [v * 1e200 for v in payload["responses"][0]["values"]]
    with pytest.raises(RequestError, match="too large"):
        parse_run_request(payload)


def test_sign_asymmetry_needs_both_signs():
    payload = run_payload()
    payload["shock"]["values"] = [abs(v) + 0.1 for v in payload["shock"]["values"]]
    payload["options"] = {"sign_asymmetry": True}
    with pytest.raises(RequestError, match="positive and 10 negative"):
        parse_run_request(payload)


def test_api_returns_validation_errors_as_400():
    client = create_app(Config(runs_per_hour=0)).test_client()
    resp = client.post("/api/run", json=run_payload(T=40))
    assert resp.status_code == 400 and "at least" in resp.get_json()["error"]


# --- result unpacking ------------------------------------------------------

def test_unpack_layout():
    l, N, h_max = 2, 3, 4
    H, w = h_max + 1, l * N
    R = np.arange(H * (7 * w + 12 * N), dtype=float).reshape(H, -1)
    R[0, 7 * w] = np.nan
    R[1, 0] = np.nan  # the classical LP point of the first variable and side, at horizon 1
    out = unpack(R, np.array([0.1, 0.2, np.nan, l, l, N, h_max, 1, 4, 7]))
    # variable j=1, side s=0 of the BLP mean block (block 3) is column 3*w + 1*l + 0
    assert out["blp"]["mean"][1][0] == R[:, 3 * w + 2].tolist()
    assert out["lp"]["point"][0][0][1] is None
    assert [sc["order"] for sc in out["serial_correlation"]] == [1, 4, 7]
    assert out["serial_correlation"][1]["lower"][2] == R[:, 7 * w + 4 * N + 2].tolist()
    first = out["serial_correlation"][0]["mean"][0]
    assert first[0] is None and first[1:] == R[1:, 7 * w].tolist()
    assert out["comparison"] is not None and out["summary"]["avg_first_order_serial_correlation"] == 0.2
    assert out["summary"]["avg_next_order_serial_correlation"] is None
    json.dumps(out, allow_nan=False)


# --- MATLAB closeness helpers ----------------------------------------------

def test_statistical_closeness_allows_monte_carlo_error_only():
    from tests.closeness import statistically_close
    mean = np.array([[1.0, -2.0, np.nan, 0.5]])
    lower, upper = mean - 1.0, mean + 1.0
    lower[0, 3] = upper[0, 3] = 0.5
    chance = mean + np.array([[0.065, -0.2, np.nan, 0.0]])
    assert statistically_close(chance, mean, lower, upper).all()
    moved = mean + np.array([[1.0, 0.0, 0.0, 0.01]])
    assert statistically_close(moved, mean, lower, upper).tolist() == [[False, True, True, False]]
    assert not statistically_close(np.array([[np.nan]]), np.array([[1.0]]), np.array([[0.0]]), np.array([[2.0]])).any()


def test_a_diverged_sign_restricted_run_is_judged_statistically():
    from tests.closeness import Fixture, compare_fixture
    l, N, H = 1, 2, 3
    w = l * N
    rng = np.random.default_rng(0)
    R = rng.standard_normal((H, 7 * w + 12 * N))
    R[:, 5 * w:6 * w], R[:, 6 * w:7 * w] = R[:, 3 * w:4 * w] - 1, R[:, 3 * w:4 * w] + 1
    for k in range(3):
        base = 7 * w + 3 * k * N
        R[:, base + N:base + 2 * N], R[:, base + 2 * N:base + 3 * N] = R[:, base:base + N] - 1, R[:, base:base + N] + 1
    R[:, 7 * w + 9 * N:] = 0
    S = np.array([0.1, 0.2, 0.3, l, 1, N, H - 1, 1, 2, 5])
    fx = Fixture("case", True, {}, np.zeros((1, N)), np.zeros(1), np.zeros((1, 0)), np.zeros(N), [],
                 np.zeros((1, 0)), np.zeros((N, 0)), R, S)
    other = R.copy()
    other[:, 3 * w:7 * w] += 0.05
    reports = {r.block: r for r in compare_fixture(fx, other, S)}
    assert reports["blp_mean"].mode == "statistical" and all(r.passed for r in reports.values())
    other[:, 3 * w:4 * w] += 2.0
    assert not {r.block: r for r in compare_fixture(fx, other, S)}["blp_mean"].passed
    fx.restricted = False
    assert not all(r.passed for r in compare_fixture(fx, R + 1e-3, S))


# --- security --------------------------------------------------------------

def test_rate_limit_cannot_be_dodged_with_a_forged_forwarded_header(monkeypatch):
    from blp_api.runner import Scheduler
    monkeypatch.setattr(Scheduler, "stream", lambda self, inputs, client="": iter(['{"type":"result"}\n']))
    client = create_app(Config(runs_per_hour=2)).test_client()
    statuses = []
    for i in range(4):
        # The caller forges a new first entry each time; Cloud Run appends the real address last.
        headers = {"X-Forwarded-For": f"10.0.0.{i}, 203.0.113.7"}
        statuses.append(client.post("/api/run", json=run_payload(), headers=headers).status_code)
    assert statuses == [200, 200, 429, 429]
    # A different real address has its own allowance
    assert client.post("/api/run", json=run_payload(), headers={"X-Forwarded-For": "203.0.113.8"}).status_code == 200


def test_the_app_and_the_server_share_limits_and_defaults():
    source = (Path(__file__).resolve().parents[2] / "blp-app/src/model/options.ts").read_text(encoding="utf-8")
    app = {}
    for name, value in re.findall(r"^export const ([A-Z_]+)[^=]*= ([^;]+);", source, re.M):
        app[name] = json.loads(re.sub(r"(\w+):", r'"\1":', value)) if value[0] in "{[" else int(value)
    names = ("MAX_RESPONSES", "MAX_CONTROLS", "MAX_OUTLIERS", "H_MAX_LIMIT", "DEFAULT_H_MAX", "DEFAULT_P", "P_LIMIT",
             "SCC_LAGS_LIMIT", "DEFAULT_PEAK", "FLEXIBILITY_CHOICES", "DEFAULT_FLEXIBILITY", "GAMMA_CHOICES", "DEFAULT_GAMMA",
             "THRESHOLD_PCT_RANGE", "MIN_TRANSITION_VALUES")
    server = {name: getattr(options, name) for name in names}
    assert app == {k: list(v) if isinstance(v, tuple) else v for k, v in server.items()}


def test_more_than_four_responses_are_rejected():
    payload = run_payload()
    payload["responses"] = [dict(payload["responses"][0], name=f"Y{i}") for i in range(5)]
    with pytest.raises(RequestError, match="between 1 and 4"):
        parse_run_request(payload)
    payload["responses"].pop()
    assert len(parse_run_request(payload).response_names) == 4


def test_outlier_dates_become_dummies_in_the_chosen_equations():
    payload = run_payload()
    payload["outliers"] = [{"index": 60, "responses": [0]}, {"index": 61, "responses": [0, 1]}]
    inputs = parse_run_request(payload)
    assert inputs.dummies.shape == (103, 2) and inputs.dummies[60, 0] == 1 and inputs.dummies.sum() == 2
    # GDP is sent first but OCR is proxied, so GDP is the second equation
    assert inputs.dummy_eq.tolist() == [[0, 1], [1, 1]]
    assert parse_run_request(run_payload()).dummies.shape == (103, 0)


@pytest.mark.parametrize("outliers, match", [
    ([{"index": 10, "responses": [0]}], "after its first 24"),
    ([{"index": 103, "responses": [0]}], "after its first 24"),
    ([{"index": True, "responses": [0]}], "after its first 24"),
    ([{"index": 60, "responses": []}], "at least one response"),
    ([{"index": 60, "responses": [2]}], "at least one response"),
    ([{"index": 60, "responses": [0]}, {"index": 60, "responses": [1]}], "only once"),
    ([{"index": 30 + i, "responses": [0]} for i in range(13)], "at most 12"),
    ("2020Q2", "at most 12"),
])
def test_invalid_outlier_dates_are_rejected(outliers, match):
    payload = run_payload()
    payload["outliers"] = outliers
    with pytest.raises(RequestError, match=match):
        parse_run_request(payload)


def test_outlier_dates_start_one_later_with_long_differences():
    payload = run_payload()
    payload["options"] = dict(payload.get("options", {}), piger_stockwell=True)
    payload["outliers"] = [{"index": 24, "responses": [0]}]
    with pytest.raises(RequestError, match="after its first 25"):
        parse_run_request(payload)
    payload["outliers"] = [{"index": 25, "responses": [0]}]
    assert parse_run_request(payload).dummies[25, 0] == 1


def test_samples_longer_than_the_limit_are_rejected():
    with pytest.raises(RequestError, match="at most 2000"):
        parse_run_request(run_payload(T=2001))


def test_failed_runs_do_not_reveal_internal_errors(monkeypatch):
    import blp_api.runner as runner
    from blp_api.runner import ProcessExecutor, ResultCache, Scheduler

    class FakeQueue:
        def get(self, timeout):
            return ("error", r"RuntimeError: secret detail at C:\internal\path")

    class FakeProc:
        def start(self): pass
        def is_alive(self): return False
        def join(self, timeout=None): pass

    class FakeCtx:
        def Queue(self): return FakeQueue()
        def Process(self, **kw): return FakeProc()

    monkeypatch.setattr(runner.mp, "get_context", lambda _: FakeCtx())
    sched = Scheduler(1, ResultCache(), ProcessExecutor(None), max_run_seconds=10, queue_wait=300)
    lines = list(sched.stream(parse_run_request(run_payload())))
    assert "secret detail" not in "".join(lines) and "internal" not in "".join(lines)
    assert '"code":"failed"' in lines[-1]


def test_a_run_that_dies_suggests_the_usual_causes(monkeypatch):
    """The compiled code stops its process on a numerical failure (e.g. collinear series)."""
    import queue

    import blp_api.runner as runner
    from blp_api.runner import ProcessExecutor, ResultCache, Scheduler

    class SilentQueue:
        def get(self, timeout):
            raise queue.Empty

    class DeadProc:
        def start(self): pass
        def is_alive(self): return False
        def join(self, timeout=None): pass

    class FakeCtx:
        def Queue(self): return SilentQueue()
        def Process(self, **kw): return DeadProc()

    monkeypatch.setattr(runner.mp, "get_context", lambda _: FakeCtx())
    sched = Scheduler(1, ResultCache(), ProcessExecutor(None), max_run_seconds=10, queue_wait=300)
    last = list(sched.stream(parse_run_request(run_payload())))[-1]
    assert '"code":"failed"' in last and "move together exactly" in last


@pytest.mark.parametrize("limit,stopped", [(100, True), (300, False), (540, False)])
def test_a_run_too_slow_to_finish_is_stopped_early(monkeypatch, limit, stopped):
    """One draw a second, 500 draws: stopped after a few progress reports when that is more
    than twice the limit; a run projected to be only somewhat over is left to run."""
    import blp_api.runner as runner
    from blp_api.runner import ProcessExecutor, ResultCache, Scheduler

    clock = [0.0]
    events = [(10.0, ("progress", 20, 500)), (30.0, ("progress", 40, 500)), (50.0, ("progress", 60, 500)),
              (70.0, ("progress", 80, 500)), (490.0, ("result", ()))]

    class TimedQueue:
        def get(self, timeout):
            clock[0], msg = events.pop(0)
            return msg

    class Proc:
        def start(self): pass
        def is_alive(self): return bool(events)
        def terminate(self): events.clear()
        def join(self, timeout=None): pass

    class FakeCtx:
        def Queue(self): return TimedQueue()
        def Process(self, **kw): return Proc()

    monkeypatch.setattr(runner.mp, "get_context", lambda _: FakeCtx())
    monkeypatch.setattr(runner.time, "monotonic", lambda: clock[0])
    monkeypatch.setattr(runner, "build_result", lambda inputs, outputs, seconds: {})
    sched = Scheduler(1, ResultCache(), ProcessExecutor(None), max_run_seconds=limit, queue_wait=300)
    last = json.loads(list(sched.stream(parse_run_request(run_payload())))[-1])
    if stopped:
        assert last["code"] == "timeout" and "about 8 minutes" in last["message"] and clock[0] == 70.0
    else:
        assert last["type"] == "result"


def test_unknown_addresses_and_methods_get_json_errors():
    client = create_app(Config(runs_per_hour=0)).test_client()
    missing = client.get("/nope")
    assert missing.status_code == 404 and "error" in missing.get_json()
    wrong = client.get("/api/run")
    assert wrong.status_code == 405 and "error" in wrong.get_json()
    assert "POST" in wrong.headers["Allow"]
