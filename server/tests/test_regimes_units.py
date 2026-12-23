"""Validation and settings of the state-dependent model (no C library needed)."""

from __future__ import annotations

import json
import re
from pathlib import Path

import numpy as np
import pytest

from blp_api.options import OptionsError, min_observations, parse_options, regimes_settings_vector
from blp_api.run_request import RequestError, parse_run_request


def regimes_payload(T: int = 103, regimes: dict | None = None, **options) -> dict:
    rng = np.random.default_rng(1)
    return {
        "frequency": "q",
        "options": {"model": "regimes", "piger_stockwell": True, "identification": "normalize",
                    "regimes": regimes or {}, **options},
        "proxied_index": 0,
        "shock": {"name": "shock", "values": rng.standard_normal(T).tolist()},
        "transition": {"name": "debt", "values": np.linspace(-2, 8, T).tolist()},
        "responses": [{"name": f"y{j}", "values": rng.standard_normal(T).cumsum().tolist()} for j in range(4)],
        "controls": [{"name": f"x{j}", "values": rng.standard_normal(T).tolist()} for j in range(3)],
    }


def test_defaults_are_the_run_script_settings():
    s = regimes_settings_vector(parse_options({"model": "regimes", "piger_stockwell": True,
                                               "identification": "normalize"}))
    assert len(s) == 23 and s[19:] == [6.0, 1.0, 8.0, 0.0]
    assert s[12:19] == [1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 3.0]  # estimated, informative prior centred at the median, gamma 3


@pytest.mark.parametrize("raw,match", [
    ({"identification": "iv"}, "LP-IV"),
    ({"sign_asymmetry": True}, "Sign asymmetry"),
    ({"prior": "uninformative"}, "shape prior"),
    ({"proxied": False}, "impact prior"),
    ({"proxied": False, "impact_prior": False, "identification": "normalize"}, "proxied response"),
    ({"regimes": {"gamma": 4}}, "gamma"),
    ({"regimes": {"gamma": True}}, "gamma"),
    ({"regimes": {"threshold": "percentile", "threshold_value": 95}}, "between 10 and 90"),
    ({"regimes": {"prior_centre": "value"}}, "must be a number"),
    ({"regimes": {"threshold_prior": "uniform"}}, "informative"),
    ({"regimes": "flat"}, "JSON object"),
])
def test_unsupported_settings_are_rejected(raw, match):
    with pytest.raises(OptionsError, match=match):
        parse_options({"model": "regimes", **raw})


def test_an_estimated_threshold_starts_at_the_prior_centre():
    def settings(**regimes):
        return regimes_settings_vector(parse_options({"model": "regimes", "regimes": regimes}))[12:18]
    ignored = {"threshold": "value", "threshold_value": 7}
    assert settings(prior_centre="value", prior_centre_value=1.5, **ignored) == [1, 1, 1.5, 0, 1, 1.5]
    assert settings(prior_centre="percentile", prior_centre_value=30, **ignored) == [1, 2, 30, 0, 2, 30]
    assert settings(threshold_prior="flat", prior_centre="value", prior_centre_value=1.5, **ignored) == [1, 0, 0, 1, 0, 1.5]
    assert settings(estimate_threshold=False, **ignored)[:3] == [0, 1, 7]


def test_without_a_proxied_variable_there_is_no_impact_prior():
    settings = regimes_settings_vector(parse_options({"model": "regimes", "proxied": False, "impact_prior": False}))
    assert settings[6:8] == [0, 0]


def test_a_prior_only_run_holds_the_threshold_at_the_prior_centre():
    def settings(**regimes):
        s = regimes_settings_vector(parse_options({"model": "regimes", "prior_only": True, "regimes": regimes}))
        assert s[22] == 1
        return s[12:17]
    assert settings() == [0, 0, 0, 0, 0]
    assert settings(prior_centre="value", prior_centre_value=1.5) == [0, 1, 1.5, 0, 0]
    assert settings(threshold_prior="flat", prior_centre="value", prior_centre_value=1.5)[:2] == [0, 0]
    assert settings(estimate_threshold=False, threshold="percentile", threshold_value=30)[:3] == [0, 2, 30]


def test_gamma_takes_only_the_listed_values():
    for g in (0.5, 1, 1.5, 2, 2.5, 3, 3.5):
        assert parse_options({"model": "regimes", "regimes": {"gamma": g}}).regimes.gamma == float(g)


def test_the_nz_example_has_just_enough_observations():
    # 4 responses, 3 controls, 2 outlier dates, long differences: the classical
    # comparison at h = 0 has 78 regressors (38 per regime and the 2 dummies) and 98 observations
    opts = parse_options({"model": "regimes", "piger_stockwell": True, "identification": "normalize"})
    assert min_observations(opts, 4, 3, 2) == 84
    parse_run_request(regimes_payload(T=103))
    with pytest.raises(RequestError, match="at least 84"):
        parse_run_request({**regimes_payload(T=83), "outliers": [{"index": 80, "responses": [1]},
                                                                {"index": 81, "responses": [1]}]})


def test_a_small_model_still_needs_observations_at_the_longest_horizon():
    # 2 responses, 1 lag: the impact regression needs 10 observations, the 20-quarter horizon 21 more than its 11
    opts = parse_options({"model": "regimes", "p": 1, "trend": False, "leads": False})
    assert min_observations(opts, 2, 0) == 1 + 20 + 10 + 1


def test_a_fixed_threshold_must_leave_ten_percent_in_each_regime():
    # The transition variable runs evenly from -2 to 8 over 103 observations: 97 lie below 7.5 (94.2%)
    ok = {"estimate_threshold": False, "threshold": "value", "threshold_value": 0}
    assert parse_run_request(regimes_payload(regimes=ok)).transition is not None
    with pytest.raises(RequestError, match=r"94\.2% of the observations"):
        parse_run_request(regimes_payload(regimes={**ok, "threshold_value": 7.5}))
    with pytest.raises(RequestError, match="prior centre"):
        parse_run_request(regimes_payload(regimes={"prior_centre": "value", "prior_centre_value": -1.9}))


def test_an_imposed_threshold_sends_no_prior_centre():
    centre = {"prior_centre": "value", "prior_centre_value": 50}
    imposed = parse_run_request(regimes_payload(regimes={"estimate_threshold": False, **centre}))
    assert imposed.settings[16] == 0
    with pytest.raises(RequestError, match="prior centre"):
        parse_run_request(regimes_payload(regimes=centre))


def test_the_transition_variable_is_required_and_checked():
    payload = regimes_payload()
    del payload["transition"]
    with pytest.raises(RequestError, match="No values"):
        parse_run_request(payload)
    payload = regimes_payload()
    payload["transition"]["values"] = [1.0] * 103
    with pytest.raises(RequestError, match="constant"):
        parse_run_request(payload)
    payload = regimes_payload()
    payload["transition"]["values"] = payload["transition"]["values"][:-1]
    with pytest.raises(RequestError, match="observations"):
        parse_run_request(payload)


def test_threshold_densities_are_converted_to_percentile_points():
    from blp_api.results import _threshold_grid
    value = np.linspace(0, 10, 11)        # a uniform density of 1/10 per unit over 0 to 10
    p = np.linspace(0, 1, 11)             # spread evenly over the percentiles
    G = np.column_stack([value, np.full(11, 0.1), np.full(11, 0.2), p])
    grid = _threshold_grid(G)
    assert np.allclose(grid["posterior_per_percentile"], 0.01)  # all the mass over 100 percentile points
    assert np.allclose(grid["prior_per_percentile"], 0.02)
    assert grid["percentile"][-1] == 100


def test_models_too_large_to_estimate_the_threshold_are_refused():
    from blp_api.options import REGIMES_MEMORY_LIMIT_MB, regimes_working_memory_mb
    nz = parse_options({"model": "regimes", "piger_stockwell": True})
    monthly = parse_options({"model": "regimes", "frequency": "m", "piger_stockwell": True})
    # Only the impact horizon is precomputed, so only the largest specifications reach the limit
    assert 4 < regimes_working_memory_mb(nz, 103, 4, 3) < 5
    assert regimes_working_memory_mb(monthly, 480, 4, 3) < 200
    assert regimes_working_memory_mb(monthly, 2000, 4, 5) > REGIMES_MEMORY_LIMIT_MB

    rng = np.random.default_rng(2)
    payload = regimes_payload(T=2000)
    payload["frequency"] = "m"
    payload["transition"]["values"] = rng.standard_normal(2000).tolist()
    payload["controls"] += [{"name": f"x{j}", "values": rng.standard_normal(2000).tolist()} for j in (3, 4)]
    with pytest.raises(RequestError, match="too large to estimate the threshold.*99. MB"):
        parse_run_request(payload)
    # The fixed threshold needs none of that memory
    payload["options"]["regimes"] = {"estimate_threshold": False}
    assert parse_run_request(payload).transition is not None


def test_the_proxied_variable_changes_the_cache_key():
    """The responses are the same without the impact prior, but the result names the settings."""
    proxied = regimes_payload(identification="raw", impact_prior=False)
    unproxied = regimes_payload(identification="raw", impact_prior=False, proxied=False)
    unproxied["proxied_index"] = None
    assert parse_run_request(proxied).cache_key() != parse_run_request(unproxied).cache_key()


def test_the_transition_variable_changes_the_cache_key():
    a = parse_run_request(regimes_payload())
    payload = regimes_payload()
    payload["transition"]["values"][0] += 1
    assert parse_run_request(payload).cache_key() != a.cache_key()
    linear = regimes_payload()
    linear["options"] = {"piger_stockwell": True, "identification": "normalize"}
    assert parse_run_request(linear).transition is None


# The same cases as the app's tests (blp-app/src/model/regimes.test.ts)
RULES = json.loads((Path(__file__).resolve().parents[2]
                    / "blp-app/src/model/__fixtures__/threshold_rules.json").read_text(encoding="utf-8"))


def test_percentiles_match_matlab():
    from blp_api.run_request import matlab_prctile
    c = RULES["percentiles"]
    got = [matlab_prctile(np.array(c["values"]), p) for p in c["p"]]
    assert np.allclose(got, c["expected"], rtol=0, atol=1e-12)


@pytest.mark.parametrize("case", RULES["cases"], ids=lambda c: c["name"])
def test_threshold_rules_shared_with_the_app(case):
    from blp_api.run_request import _check_threshold_settings
    opts = parse_options({"model": "regimes", "regimes": case["regimes"]})
    z = np.array(RULES["series"][case["series"]], dtype=float)
    if case["problem"] is None:
        _check_threshold_settings(opts, z, "debt")
    else:
        with pytest.raises(RequestError, match=re.escape(case["problem"])):
            _check_threshold_settings(opts, z, "debt")


def test_a_transition_variable_that_is_mostly_one_value_is_refused():
    # 4 responses, 3 controls: 38 regressors per regime, and 98 observations at the impact horizon
    opts = {"estimate_threshold": False, "threshold": "value", "threshold_value": 0.05}
    payload = regimes_payload(regimes=opts)
    payload["transition"]["values"] = [0.0] * 5 + [0.1 * j for j in range(1, 40)] + [0.0] * 59
    assert parse_run_request(payload).transition is not None
    payload["transition"]["values"] = [0.0] * 5 + [0.1 * j for j in range(1, 39)] + [0.0] * 60
    with pytest.raises(RequestError, match=r"'debt' equals 0 in 60 of the 98 observations.*leaves 38.*more than 38"):
        parse_run_request(payload)


def test_the_flat_prior_needs_a_range_between_the_10th_and_90th_percentiles():
    payload = regimes_payload(regimes={"threshold_prior": "flat"}, p=1, h_max=4)
    payload["responses"] = payload["responses"][:2]
    payload["controls"] = []
    values = [0.0] * 103
    for position, value in zip(range(0, 103, 8), np.linspace(-3, 3, 13)):
        values[position] = value  # 6 below zero and 6 above: the 10th and 90th percentiles are both 0
    payload["transition"]["values"] = values
    with pytest.raises(RequestError, match="both are 0.*informative prior"):
        parse_run_request(payload)
    payload["options"]["regimes"] = {"threshold_prior": "informative"}
    assert parse_run_request(payload).transition is not None


def test_an_indicator_as_transition_variable_needs_a_fixed_threshold_between_its_values():
    payload = regimes_payload()
    payload["transition"]["values"] = [0.0, 1.0] * 43 + [0.0] * 17
    with pytest.raises(RequestError, match="only 2 distinct values"):
        parse_run_request(payload)
    # Fixed at the default (the median, which is 0 here): nothing lies below it
    payload["options"]["regimes"] = {"estimate_threshold": False}
    with pytest.raises(RequestError, match=r"50th percentile of 'debt' \(0\).*0\.0% of the observations.*between them"):
        parse_run_request(payload)
    payload["options"]["regimes"] = {"estimate_threshold": False, "threshold": "value", "threshold_value": 0.5}
    assert parse_run_request(payload).transition is not None
