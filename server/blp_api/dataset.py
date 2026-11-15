"""Assemble the analysis dataset: fetch FRED series, apply transforms, align
uploaded and FRED series on common dates and apply the sample window."""

from __future__ import annotations

from dataclasses import dataclass, field
from typing import Any, Callable, Literal

import numpy as np

from . import periods
from .periods import Frequency, PeriodError
from .transforms import Transform, TransformError

Role = Literal["shock", "response", "control"]
ROLES = ("shock", "response", "control")


class DatasetError(ValueError):
    """User-facing problem with the supplied data."""


@dataclass
class Series:
    id: str
    name: str
    role: Role
    start: int  # first period
    values: np.ndarray  # one value per consecutive period, NaN = missing
    units: str = ""
    source: str = "upload"
    meta: dict[str, Any] = field(default_factory=dict)

    @property
    def end(self) -> int:
        return self.start + len(self.values) - 1


FredFetcher = Callable[[str, Frequency], tuple[int, np.ndarray, dict[str, Any]]]


def assemble(payload: dict[str, Any], fetch_fred: FredFetcher) -> dict[str, Any]:
    frequency = payload.get("frequency")
    if frequency not in ("q", "m"):
        raise DatasetError("Frequency must be quarterly ('q') or monthly ('m').")
    raw_series = payload.get("series") or []
    if not isinstance(raw_series, list) or not raw_series:
        raise DatasetError("Add at least a shock series and one response variable.")

    series = [_load_series(s, frequency, fetch_fred) for s in raw_series]
    _check_roles(series)

    start = max(_first_valid(s) for s in series)
    end = min(_last_valid(s) for s in series)
    if end < start:
        raise DatasetError("The series have no dates in common.")

    sample = payload.get("sample") or {}
    warnings: list[str] = []
    if not (sample.get("start") or sample.get("end")):
        start, end, gap_note = _longest_complete_window(series, start, end, frequency)
        if gap_note:
            warnings.append(gap_note)
    available = (start, end)
    try:
        if sample.get("start"):
            start = max(start, periods.parse_period(sample["start"], frequency))
        if sample.get("end"):
            end = min(end, periods.parse_period(sample["end"], frequency))
    except PeriodError as exc:
        raise DatasetError(str(exc)) from None
    if end < start:
        raise DatasetError("The selected sample window contains no observations.")

    out_series = []
    for s in series:
        window = s.values[start - s.start:end - s.start + 1]
        missing = np.flatnonzero(~np.isfinite(window))
        if missing.size:
            gaps = ", ".join(periods.label(start + int(i), frequency) for i in missing[:5])
            more = "" if missing.size <= 5 else f" and {missing.size - 5} more"
            raise DatasetError(f"'{s.name}' has missing values in the selected sample ({gaps}{more}). "
                               "Choose a start and end that avoid them.")
        out_series.append({
            "id": s.id, "name": s.name, "role": s.role, "units": s.units, "source": s.source,
            "values": window.tolist(), "meta": s.meta,
        })

    # Only worth mentioning when some series start (or end) earlier than others
    firsts = {s.name: _first_valid(s) for s in series}
    lasts = {s.name: _last_valid(s) for s in series}
    if len(set(firsts.values())) > 1:
        limiting = [name for name, first in firsts.items() if first == available[0]]
        warnings.append(f"The common sample starts in {periods.label(available[0], frequency)} "
                        f"because of {', '.join(limiting)}.")
    if len(set(lasts.values())) > 1:
        limiting = [name for name, last in lasts.items() if last == available[1]]
        warnings.append(f"The common sample ends in {periods.label(available[1], frequency)} "
                        f"because of {', '.join(limiting)}.")

    return {
        "frequency": frequency,
        "periods": [periods.label(t, frequency) for t in range(start, end + 1)],
        "available": {"start": periods.label(available[0], frequency), "end": periods.label(available[1], frequency)},
        "series": out_series,
        "warnings": warnings,
    }


def _load_series(raw: dict[str, Any], frequency: Frequency, fetch_fred: FredFetcher) -> Series:
    sid = str(raw.get("id") or raw.get("name") or "series")
    name = str(raw.get("name") or sid).strip()[:60] or sid
    role = raw.get("role")
    if role not in ROLES:
        raise DatasetError(f"'{name}': role must be one of {', '.join(ROLES)}.")
    try:
        transform = Transform.parse(raw.get("transform"))
    except TransformError as exc:
        raise DatasetError(f"'{name}': {exc}") from None

    source = raw.get("source", "upload")
    meta: dict[str, Any] = {}
    if source == "fred":
        fred_id = str(raw.get("fred_id") or "").strip().upper()
        if not fred_id:
            raise DatasetError(f"'{name}': enter a FRED series ID.")
        start, values, meta = fetch_fred(fred_id, frequency)
        units = str(raw.get("units") or meta.get("units") or "")
    elif source == "upload":
        start, values = _from_upload(raw, frequency, name)
        units = str(raw.get("units") or "")
    else:
        raise DatasetError(f"'{name}': unknown source {source!r}.")

    try:
        values = transform.apply(values)
    except TransformError as exc:
        raise DatasetError(f"'{name}': {exc}") from None
    if not transform.is_identity:
        meta = {**meta, "transform": {"take_log": transform.take_log, "p_code": transform.p_code,
                                      "d_code": transform.d_code}}
    return Series(sid, name, role, start, values, units=units[:40], source=source, meta=meta)


def _from_upload(raw: dict[str, Any], frequency: Frequency, name: str) -> tuple[int, np.ndarray]:
    values = raw.get("values")
    if not isinstance(values, list) or not values:
        raise DatasetError(f"'{name}': no values supplied.")
    nums = np.array([_to_float(v) for v in values], dtype=float)

    dates = raw.get("dates")
    try:
        if dates:
            if len(dates) != len(nums):
                raise DatasetError(f"'{name}': {len(dates)} dates but {len(nums)} values.")
            idx = [periods.parse_period(d, frequency) for d in dates]
        elif raw.get("start"):
            first = periods.parse_period(raw["start"], frequency)
            idx = list(range(first, first + len(nums)))
        else:
            raise DatasetError(f"'{name}': supply dates or a start date.")
    except PeriodError as exc:
        raise DatasetError(f"'{name}': {exc}") from None

    order = np.argsort(idx)
    idx_sorted = np.asarray(idx)[order]
    if np.any(np.diff(idx_sorted) == 0):
        hint = " Is it monthly data? Set Frequency to Monthly." if frequency == "q" else ""
        raise DatasetError(f"'{name}': several dates fall in the same period at the selected frequency.{hint}")
    start = int(idx_sorted[0])
    out = np.full(int(idx_sorted[-1]) - start + 1, np.nan)
    out[idx_sorted - start] = nums[order]
    return start, out


def _to_float(v: Any) -> float:
    if v is None or (isinstance(v, str) and v.strip() in ("", ".", "NA", "NaN", "nan")):
        return np.nan
    if isinstance(v, bool):
        raise DatasetError("Values must be numbers.")
    try:
        return float(v)
    except (TypeError, ValueError):
        raise DatasetError(f"Value {v!r} is not a number.") from None


def _longest_complete_window(series: list[Series], start: int, end: int,
                             frequency: Frequency) -> tuple[int, int, str | None]:
    """Without a chosen sample, a gap in any series (e.g. a month FRED never
    published) would block loading altogether. Use the longest stretch where
    every series has a value instead (the latest one on a tie) and say why."""
    complete = np.ones(end - start + 1, dtype=bool)
    for s in series:
        complete &= np.isfinite(s.values[start - s.start:end - s.start + 1])
    if complete.all():
        return start, end, None
    if not complete.any():
        raise DatasetError("The series have no period in common where all of them have values.")
    best, run_start = (0, 0, -1), None
    for i, ok in enumerate(np.append(complete, False)):
        if ok and run_start is None:
            run_start = i
        elif not ok and run_start is not None:
            if i - run_start >= best[0]:
                best = (i - run_start, run_start, i - 1)
            run_start = None
    _, lo, hi = best
    gaps = [start + int(i) for i in np.flatnonzero(~complete)]
    shown = ", ".join(periods.label(g, frequency) for g in gaps[:5]) + ("" if len(gaps) <= 5 else f" and {len(gaps) - 5} more")
    note = (f"Some series have missing values ({shown}), so the sample is the longest stretch without gaps: "
            f"{periods.label(start + lo, frequency)}–{periods.label(start + hi, frequency)}.")
    return start + lo, start + hi, note


def _first_valid(s: Series) -> int:
    ok = np.flatnonzero(np.isfinite(s.values))
    if not ok.size:
        raise DatasetError(f"'{s.name}' has no valid observations.")
    return s.start + int(ok[0])


def _last_valid(s: Series) -> int:
    ok = np.flatnonzero(np.isfinite(s.values))
    return s.start + int(ok[-1])


def _check_roles(series: list[Series]) -> None:
    counts = {r: sum(s.role == r for s in series) for r in ROLES}
    if counts["shock"] != 1:
        raise DatasetError("Select exactly one shock series.")
    if not 1 <= counts["response"] <= 5:
        raise DatasetError("Select between one and five response variables.")
    if counts["control"] > 5:
        raise DatasetError("Select at most five block exogenous controls.")
    names = [s.name for s in series]
    if len(set(names)) != len(names):
        raise DatasetError("Each series needs a distinct name.")
