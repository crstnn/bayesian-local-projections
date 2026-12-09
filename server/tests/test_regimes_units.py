"""Validation and settings of the state-dependent model (no C library needed)."""

from __future__ import annotations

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
    assert len(s) == 21
    assert s[12:19] == [1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 3.0]  # estimated, informative prior centred at the median, gamma 3


@pytest.mark.parametrize("raw,match", [
    ({"identification": "iv"}, "LP-IV"),
    ({"sign_asymmetry": True}, "Sign asymmetry"),
    ({"prior": "uninformative"}, "shape prior"),
    ({"prior_only": True}, "prior"),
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


def test_gamma_takes_only_the_listed_values():
    for g in (0.5, 1, 1.5, 2, 2.5, 3, 3.5):
        assert parse_options({"model": "regimes", "regimes": {"gamma": g}}).regimes.gamma == float(g)


def test_the_nz_example_has_just_enough_observations():
    # 4 responses, 3 controls, 2 outlier dates, long differences: the classical
    # comparison at h_max = 20 has 74 regressors and 78 observations
    opts = parse_options({"model": "regimes", "piger_stockwell": True, "identification": "normalize"})
    assert min_observations(opts, 4, 3, 2) == 100
    parse_run_request(regimes_payload(T=103))
    with pytest.raises(RequestError, match="at least 100"):
        parse_run_request({**regimes_payload(T=99), "outliers": [{"index": 80, "responses": [1]},
                                                                {"index": 81, "responses": [1]}]})


def test_a_fixed_threshold_must_leave_ten_percent_in_each_regime():
    # The transition variable runs evenly from -2 to 8 over 103 observations: 97 lie below 7.5 (94.2%)
    ok = {"estimate_threshold": False, "threshold": "value", "threshold_value": 0}
    assert parse_run_request(regimes_payload(regimes=ok)).transition is not None
    with pytest.raises(RequestError, match=r"94\.2th percentile"):
        parse_run_request(regimes_payload(regimes={**ok, "threshold_value": 7.5}))
    with pytest.raises(RequestError, match="prior centre"):
        parse_run_request(regimes_payload(regimes={"prior_centre": "value", "prior_centre_value": -1.9}))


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


def test_the_transition_variable_changes_the_cache_key():
    a = parse_run_request(regimes_payload())
    payload = regimes_payload()
    payload["transition"]["values"][0] += 1
    assert parse_run_request(payload).cache_key() != a.cache_key()
    linear = regimes_payload()
    linear["options"] = {"piger_stockwell": True, "identification": "normalize"}
    assert parse_run_request(linear).transition is None
