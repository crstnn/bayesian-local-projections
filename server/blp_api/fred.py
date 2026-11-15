"""FRED API proxy. The API key stays on the server (FRED_API_KEY), and FRED
does not allow browser (CORS) requests, so the frontend goes through here."""

from __future__ import annotations

import re

import time
from threading import Lock
from typing import Any

import numpy as np
import requests

from . import periods
from .periods import Frequency

FRED_SERIES_URL = "https://api.stlouisfed.org/fred/series"
FRED_OBS_URL = "https://api.stlouisfed.org/fred/series/observations"
# FRED frequency codes from highest to lowest (as in bnfiltering)
FRED_FREQUENCIES = ("d", "w", "bw", "m", "q", "sa", "a")
CACHE_SECONDS = 3600


class FredError(Exception):
    def __init__(self, message: str, status: int = 400):
        super().__init__(message)
        self.status = status


class FredClient:
    def __init__(self, api_key: str, session: requests.Session | None = None, timeout: float = 15.0):
        self.api_key = api_key
        self.session = session or requests.Session()
        self.timeout = timeout
        self._cache: dict[tuple, tuple[float, Any]] = {}
        self._lock = Lock()

    def _get(self, url: str, params: dict[str, Any]) -> dict[str, Any]:
        if not self.api_key:
            raise FredError("FRED access is not configured on this server.", 503)
        key = (url, tuple(sorted(params.items())))
        with self._lock:
            hit = self._cache.get(key)
            if hit and time.monotonic() - hit[0] < CACHE_SECONDS:
                return hit[1]
        try:
            resp = self.session.get(url, params={**params, "api_key": self.api_key, "file_type": "json"},
                                    timeout=self.timeout)
        except requests.RequestException:
            raise FredError("Could not reach FRED. Try again shortly.", 502) from None
        if resp.status_code == 400:
            message = _error_message(resp) or "FRED rejected the request."
            raise FredError(message, 400)
        if resp.status_code == 404:
            raise FredError("FRED series not found.", 404)
        if resp.status_code != 200:
            raise FredError("FRED is unavailable at the moment.", 502)
        data = resp.json()
        with self._lock:
            if len(self._cache) > 500:
                self._cache.clear()
            self._cache[key] = (time.monotonic(), data)
        return data

    def series_info(self, series_id: str) -> dict[str, Any]:
        data = self._get(FRED_SERIES_URL, {"series_id": series_id})
        seriess = data.get("seriess") or []
        if not seriess:
            raise FredError("FRED series not found.", 404)
        s = seriess[0]
        native = str(s.get("frequency_short", "")).lower()
        available = [f for f in ("m", "q")
                     if native in FRED_FREQUENCIES and FRED_FREQUENCIES.index(native) <= FRED_FREQUENCIES.index(f)]
        return {
            "id": s.get("id", series_id),
            "title": s.get("title", ""),
            "units": s.get("units", ""),
            "units_short": s.get("units_short", ""),
            "frequency": native,
            "seasonal_adjustment": s.get("seasonal_adjustment_short", ""),
            "start": s.get("observation_start"),
            "end": s.get("observation_end"),
            "available_frequencies": available,
        }

    def observations(self, series_id: str, frequency: Frequency) -> tuple[int, np.ndarray, dict[str, Any]]:
        """Observations aggregated (average) to the requested frequency, as a
        start period and a contiguous value array (NaN for missing)."""
        info = self.series_info(series_id)
        if frequency not in info["available_frequencies"]:
            word = {"q": "quarterly", "m": "monthly"}[frequency]
            raise FredError(f"{series_id} is not available at a {word} frequency (FRED frequency: "
                            f"{info['frequency'] or 'unknown'}).")
        params = {"series_id": series_id, "frequency": frequency, "aggregation_method": "avg", "limit": 100000,
                  "sort_order": "asc"}
        if info["frequency"] == frequency:
            params.pop("frequency")
            params.pop("aggregation_method")
        data = self._get(FRED_OBS_URL, params)
        obs = data.get("observations") or []
        pts = [(periods.parse_period(o["date"], frequency), _value(o.get("value"))) for o in obs]
        if not pts:
            raise FredError(f"FRED returned no observations for {series_id}.")
        start = pts[0][0]
        values = np.full(pts[-1][0] - start + 1, np.nan)
        for t, v in pts:
            values[t - start] = v
        meta = {"fred_id": info["id"], "title": info["title"], "units": info["units_short"] or info["units"],
                "seasonal_adjustment": info["seasonal_adjustment"], "native_frequency": info["frequency"]}
        return start, values, meta


def _value(v: Any) -> float:
    try:
        return float(v)
    except (TypeError, ValueError):
        return np.nan  # FRED uses "." for missing


def _error_message(resp: requests.Response) -> str | None:
    """FRED's message without its HTTP status prefix ("Bad Request.  ...")."""
    try:
        message = resp.json().get("error_message")
    except ValueError:
        return None
    if not message:
        return None
    return re.sub(r"^\s*Bad Request\.\s*", "", str(message)).strip() or None
