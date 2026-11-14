"""FRED proxy tests with a fake HTTP session shaped like FRED API responses."""

from __future__ import annotations

import numpy as np
import pytest

from blp_api import create_app
from blp_api.config import Config
from blp_api.fred import FRED_OBS_URL, FRED_SERIES_URL, FredClient, FredError
from blp_api.periods import label

SERIES = {
    "GDPC1": {"id": "GDPC1", "title": "Real Gross Domestic Product", "units": "Billions of Chained 2017 Dollars",
              "units_short": "Bil. of Chn. 2017 $", "frequency_short": "Q", "seasonal_adjustment_short": "SAAR",
              "observation_start": "1947-01-01", "observation_end": "2026-07-01"},
    "UNRATE": {"id": "UNRATE", "title": "Unemployment Rate", "units": "Percent", "units_short": "%",
               "frequency_short": "M", "seasonal_adjustment_short": "SA",
               "observation_start": "1948-01-01", "observation_end": "2026-10-01"},
}


class FakeResponse:
    def __init__(self, status: int, body: dict):
        self.status_code, self._body = status, body

    def json(self):
        return self._body


class FakeSession:
    def __init__(self):
        self.calls: list[tuple[str, dict]] = []

    def get(self, url, params=None, timeout=None):
        self.calls.append((url, params))
        sid = params["series_id"]
        if sid not in SERIES:
            return FakeResponse(400, {"error_message": "Bad Request.  The series does not exist."})
        if url == FRED_SERIES_URL:
            return FakeResponse(200, {"seriess": [SERIES[sid]]})
        assert url == FRED_OBS_URL
        if sid == "GDPC1":
            obs = [{"date": "2000-01-01", "value": "100.0"}, {"date": "2000-04-01", "value": "."},
                   {"date": "2000-07-01", "value": "102.5"}]
        else:  # monthly series aggregated to quarterly by FRED when frequency=q
            obs = [{"date": "2000-01-01", "value": "4.0"}, {"date": "2000-04-01", "value": "3.9"}]
        return FakeResponse(200, {"observations": obs})


@pytest.fixture()
def fred():
    return FredClient("test-key", session=FakeSession())


def test_series_info_lists_usable_frequencies(fred):
    assert fred.series_info("GDPC1")["available_frequencies"] == ["q"]
    assert fred.series_info("UNRATE")["available_frequencies"] == ["m", "q"]


def test_quarterly_series_keeps_native_frequency_and_missing_values(fred):
    start, values, meta = fred.observations("GDPC1", "q")
    assert label(start, "q") == "2000Q1"
    assert values[0] == 100.0 and np.isnan(values[1]) and values[2] == 102.5
    assert meta["fred_id"] == "GDPC1"
    obs_params = fred.session.calls[-1][1]
    assert "frequency" not in obs_params and obs_params["api_key"] == "test-key"


def test_monthly_series_is_averaged_to_quarterly(fred):
    fred.observations("UNRATE", "q")
    obs_params = fred.session.calls[-1][1]
    assert obs_params["frequency"] == "q" and obs_params["aggregation_method"] == "avg"


def test_quarterly_series_cannot_be_used_monthly(fred):
    with pytest.raises(FredError, match="not available at a monthly"):
        fred.observations("GDPC1", "m")


def test_unknown_series_reports_fred_message(fred):
    with pytest.raises(FredError, match="does not exist"):
        fred.series_info("NOPE")


def test_responses_are_cached(fred):
    fred.series_info("GDPC1")
    fred.series_info("GDPC1")
    assert len(fred.session.calls) == 1


def test_dataset_endpoint_mixes_fred_and_uploaded_series():
    app = create_app(Config(runs_per_hour=0), fred=FredClient("k", session=FakeSession()))
    resp = app.test_client().post("/api/dataset", json={
        "frequency": "q",
        "series": [
            {"id": "s", "name": "Shock", "role": "shock", "source": "upload",
             "dates": ["2000Q1", "2000Q2", "2000Q3"], "values": [0.1, -0.2, 0.3]},
            {"id": "u", "name": "Unemployment", "role": "response", "source": "fred", "fred_id": "unrate"},
        ],
    })
    assert resp.status_code == 200, resp.get_json()
    body = resp.get_json()
    assert body["periods"] == ["2000Q1", "2000Q2"]
    assert next(s for s in body["series"] if s["id"] == "u")["values"] == [4.0, 3.9]
