"""Global estimation-time budget: the app's own cost ceiling.

Cloud Run bills (roughly) for the seconds an instance spends serving requests,
and estimations are nearly all of that. Counting their wall-clock seconds per
UTC day and month, and refusing new runs once either budget is used, keeps
spending inside Cloud Run's free tier no matter how many clients call the API.
Google's spend cap is the backstop for anything this does not see, but it lags
by hours; this check is immediate.

With USAGE_FILE set (Cloud Run mounts a Cloud Storage bucket for it) the
totals survive restarts and scale-to-zero; without it they live in memory.
Concurrent runs are each counted in full, so this over-counts billed time.
"""

from __future__ import annotations

import json
import logging
import os
import threading
from datetime import datetime, timezone
from pathlib import Path

log = logging.getLogger(__name__)


class UsageBudget:
    def __init__(self, per_day: int, per_month: int, path: str | None = None):
        self.per_day, self.per_month = per_day, per_month
        self.path = Path(path) if path else None
        self._lock = threading.Lock()
        self._state = {"day": "", "day_seconds": 0.0, "month": "", "month_seconds": 0.0}

    @staticmethod
    def _now() -> datetime:
        return datetime.now(timezone.utc)

    def _load(self) -> dict:
        """Current totals, reset at the start of each UTC day and month."""
        if self.path and self.path.is_file():
            try:
                self._state.update(json.loads(self.path.read_text(encoding="utf-8")))
            except (OSError, ValueError):
                log.warning("Could not read %s; keeping the in-memory totals", self.path)
        now = self._now()
        day, month = now.strftime("%Y-%m-%d"), now.strftime("%Y-%m")
        if self._state["day"] != day:
            self._state.update(day=day, day_seconds=0.0)
        if self._state["month"] != month:
            self._state.update(month=month, month_seconds=0.0)
        return self._state

    def _save(self) -> None:
        if not self.path:
            return
        try:
            tmp = self.path.with_suffix(".tmp")
            tmp.write_text(json.dumps(self._state), encoding="utf-8")
            os.replace(tmp, self.path)
        except OSError:
            log.exception("Could not write %s", self.path)

    def check(self) -> str | None:
        """None if a new estimation may start, else the reason it may not."""
        with self._lock:
            state = self._load()
            if self.per_month > 0 and state["month_seconds"] >= self.per_month:
                return ("The web tool has used its computing budget for this month. "
                        "It will be available again on the 1st (UTC).")
            if self.per_day > 0 and state["day_seconds"] >= self.per_day:
                return ("The web tool has used its computing budget for today. "
                        "Please try again tomorrow (UTC).")
            return None

    def record(self, seconds: float) -> None:
        with self._lock:
            state = self._load()
            state["day_seconds"] += seconds
            state["month_seconds"] += seconds
            self._save()

    def snapshot(self) -> dict:
        with self._lock:
            state = self._load()
            return {"day_seconds": round(state["day_seconds"]), "day_limit": self.per_day,
                    "month_seconds": round(state["month_seconds"]), "month_limit": self.per_month}
