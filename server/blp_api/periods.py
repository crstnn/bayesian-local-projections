"""Quarterly and monthly periods as integers, so series from FRED and from
uploads can be aligned exactly.

A period is an integer count: quarterly ``year*4 + (quarter-1)``, monthly
``year*12 + (month-1)``. Labels are ``2000Q2`` and ``2000-05``.
"""

from __future__ import annotations

import math
import re
from typing import Literal

Frequency = Literal["q", "m"]

_QUARTER = re.compile(r"^\s*(\d{4})\s*[-:]?\s*[Qq]([1-4])\s*$")
_ISO = re.compile(r"^\s*(\d{4})[-/](\d{1,2})(?:[-/](\d{1,2}))?\s*$")
_MONTH_M = re.compile(r"^\s*(\d{4})[Mm](\d{1,2})\s*$")


class PeriodError(ValueError):
    pass


def parse_period(value: object, frequency: Frequency) -> int:
    """Parse a date into a period of the given frequency.

    Accepts ISO dates (``2000-04-01``, ``2000-04``), ``2000Q2``/``2000:Q2``,
    ``2000M04`` and decimal years as used in the MATLAB data
    (``2000.25`` = 2000Q2 or April 2000).
    """
    if isinstance(value, bool):
        raise PeriodError(f"Unrecognised date: {value!r}")
    if isinstance(value, (int, float)):
        return _from_decimal(float(value), frequency)

    text = str(value).strip()
    if m := _QUARTER.match(text):
        year, quarter = int(m.group(1)), int(m.group(2))
        if frequency == "q":
            return year * 4 + quarter - 1
        return year * 12 + 3 * (quarter - 1)
    if m := (_ISO.match(text) or _MONTH_M.match(text)):
        year, month = int(m.group(1)), int(m.group(2))
        if not 1 <= month <= 12:
            raise PeriodError(f"Unrecognised date: {text!r}")
        if frequency == "q":
            return year * 4 + (month - 1) // 3
        return year * 12 + month - 1
    try:
        return _from_decimal(float(text), frequency)
    except ValueError:
        raise PeriodError(f"Unrecognised date: {text!r}") from None


def _from_decimal(value: float, frequency: Frequency) -> int:
    if not math.isfinite(value) or not 1000 <= value <= 3000:
        raise PeriodError(f"Unrecognised date: {value!r}")
    per_year = 4 if frequency == "q" else 12
    period = value * per_year
    rounded = round(period)
    if abs(period - rounded) > 1e-6:
        raise PeriodError(f"Decimal date {value} is not on a {('quarter', 'month')[frequency == 'm']} boundary.")
    return int(rounded)


def label(period: int, frequency: Frequency) -> str:
    if frequency == "q":
        return f"{period // 4}Q{period % 4 + 1}"
    return f"{period // 12}-{period % 12 + 1:02d}"


def fred_date(period: int, frequency: Frequency) -> str:
    """First day of the period, as FRED uses for observation dates."""
    if frequency == "q":
        return f"{period // 4}-{3 * (period % 4) + 1:02d}-01"
    return f"{period // 12}-{period % 12 + 1:02d}-01"
