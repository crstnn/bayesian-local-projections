"""Unit tests for dates, transforms, data assembly, options and validation."""

from __future__ import annotations

import numpy as np
import pytest

from blp_api import create_app
from blp_api.config import Config
from blp_api.dataset import DatasetError, assemble
from blp_api.options import OptionsError, parse_options, settings_vector
from blp_api.periods import label, parse_period
from blp_api.run_request import RequestError, parse_run_request
from blp_api.results import unpack
from blp_api.transforms import Transform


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


# --- transforms (bnfiltering codes) ----------------------------------------

def test_transform_log_difference_scale():
    y = np.exp(np.array([1.0, 1.5, 2.5]))
    out = Transform(take_log=True, p_code="p4", d_code="d1").apply(y)
    assert np.isnan(out[0])
    np.testing.assert_allclose(out[1:], [200.0, 400.0])


def test_transform_rejects_log_of_nonpositive():
    with pytest.raises(ValueError):
        Transform(take_log=True).apply(np.array([1.0, 0.0]))


# --- dataset assembly ------------------------------------------------------

def fake_fred(series_id, frequency):
    start = parse_period("1999Q1", "q")
    return start, np.arange(1.0, 41.0), {"units": "Index", "fred_id": series_id}


def test_assemble_aligns_on_common_dates():
    payload = {
        "frequency": "q",
        "series": [
            {"id": "s", "name": "Shock", "role": "shock", "source": "upload", "start": "2000Q1",
             "values": [0.1] * 12},
            {"id": "y", "name": "GDP", "role": "response", "source": "fred", "fred_id": "gdpc1",
             "transform": {"take_log": True, "p_code": "p1", "d_code": "nd"}},
        ],
        "sample": {"start": "2000Q3"},
    }
    out = assemble(payload, fake_fred)
    assert out["periods"][0] == "2000Q3" and out["periods"][-1] == "2002Q4"
    assert out["available"] == {"start": "2000Q1", "end": "2002Q4"}
    gdp = next(s for s in out["series"] if s["id"] == "y")
    assert gdp["values"][0] == pytest.approx(100 * np.log(7.0))
    assert gdp["meta"]["fred_id"] == "GDPC1"


def test_gaps_shrink_the_default_sample_to_the_longest_complete_stretch():
    payload = {"frequency": "q", "series": [
        {"name": "Shock", "role": "shock", "start": "2000Q1", "values": [1, 2, 3, None, 5, 6]},
        {"name": "Y", "role": "response", "start": "2000Q1", "values": [1, None, 3, 4, 5, 6]},
    ]}
    ds = assemble(payload, fake_fred)
    assert ds["periods"] == ["2001Q1", "2001Q2"]
    assert "2000Q2, 2000Q4" in ds["warnings"][0]


def test_gaps_inside_a_chosen_sample_are_an_error():
    payload = {"frequency": "q", "sample": {"start": "2000Q1", "end": "2000Q4"}, "series": [
        {"name": "Shock", "role": "shock", "start": "2000Q1", "values": [1, 2, None, 4]},
        {"name": "Y", "role": "response", "start": "2000Q1", "values": [1, 2, 3, 4]},
    ]}
    with pytest.raises(DatasetError, match="missing values in the selected sample"):
        assemble(payload, fake_fred)


def test_assemble_requires_one_shock():
    payload = {"frequency": "q", "series": [{"name": "Y", "role": "response", "start": "2000Q1", "values": [1]}]}
    with pytest.raises(DatasetError, match="exactly one shock"):
        assemble(payload, fake_fred)


# --- options gating --------------------------------------------------------

def test_defaults_follow_specification():
    opts = parse_options({"frequency": "m"})
    assert (opts.p, opts.h_max, opts.trend, opts.leads, opts.prior, opts.identification) == (4, 60, True, True,
                                                                                           "shape", "raw")
    assert opts.impact_prior and opts.proxied and not opts.sign_asymmetry and not opts.piger_stockwell


@pytest.mark.parametrize("raw,match", [
    ({"proxied": False, "identification": "normalize", "impact_prior": False}, "proxied"),
    ({"proxied": False}, "impact prior"),
    ({"identification": "iv", "piger_stockwell": True}, "Piger-Stockwell"),
    ({"h_max": 41}, "between 1 and 40"),
])
def test_gating_rules(raw, match):
    with pytest.raises(OptionsError, match=match):
        parse_options(raw)


def test_settings_vector_layout():
    s = settings_vector(parse_options({"identification": "iv", "prior": "uninformative"}))
    assert len(s) == 17 and s[9] == 1 and s[8] == 0 and s[10] == 0 and s[13] == 9999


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


def test_short_samples_are_rejected():
    with pytest.raises(RequestError, match="at least"):
        parse_run_request(run_payload(T=40))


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
    out = unpack(R, np.array([0.1, 0.2, 0.3, l, l, N, h_max]))
    # variable j=1, side s=0 of the BLP mean block (block 3) is column 3*w + 1*l + 0
    assert out["blp"]["mean"][1][0] == R[:, 3 * w + 2].tolist()
    assert out["serial_correlation"]["order2"]["lower"][2] == R[:, 7 * w + 4 * N + 2].tolist()
    assert out["comparison"] is not None and out["summary"]["avg_second_order_serial_correlation"] == 0.3


def test_sample_warnings_only_when_series_differ():
    same = {"frequency": "q", "series": [
        {"name": "Shock", "role": "shock", "start": "2000Q1", "values": [1, 2, 3, 4]},
        {"name": "Y", "role": "response", "start": "2000Q1", "values": [1, 2, 3, 4]},
    ]}
    assert assemble(same, fake_fred)["warnings"] == []

    later = {"frequency": "q", "series": [
        {"name": "Shock", "role": "shock", "start": "2000Q2", "values": [1, 2, 3]},
        {"name": "Y", "role": "response", "start": "2000Q1", "values": [1, 2, 3, 4, 5]},
    ]}
    assert assemble(later, fake_fred)["warnings"] == [
        "The common sample starts in 2000Q2 because of Shock.",
        "The common sample ends in 2000Q4 because of Shock.",
    ]


def test_transform_must_be_an_object():
    from blp_api.transforms import Transform, TransformError
    with pytest.raises(TransformError, match="object"):
        Transform.parse("log_diff")
