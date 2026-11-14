"""Per-client sliding-window rate limit for estimation runs (per instance).

Together with Cloud Run's max-instances and the billing spend cap this keeps
one client from using all capacity or running up costs."""

from __future__ import annotations

import threading
import time
from collections import defaultdict, deque


class RateLimiter:
    def __init__(self, per_hour: int):
        self.per_hour = per_hour
        self._hits: dict[str, deque[float]] = defaultdict(deque)
        self._lock = threading.Lock()

    def allow(self, client: str) -> tuple[bool, int]:
        """Record a request; returns (allowed, seconds until the next slot)."""
        if self.per_hour <= 0:
            return True, 0
        now = time.monotonic()
        with self._lock:
            hits = self._hits[client]
            while hits and now - hits[0] > 3600:
                hits.popleft()
            if len(hits) >= self.per_hour:
                return False, int(3600 - (now - hits[0])) + 1
            hits.append(now)
            if len(self._hits) > 10000:  # bound memory under abuse
                self._hits = defaultdict(deque, {k: v for k, v in self._hits.items() if v})
            return True, 0
