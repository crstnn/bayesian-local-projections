"""Configuration from environment variables, which the per-environment files
in server/ fill in (see blp_api/env.py and server/.env.example)."""

from __future__ import annotations

import os
import re
from dataclasses import dataclass, field


def _int(name: str, default: int) -> int:
    return int(os.environ.get(name, default))


@dataclass(frozen=True)
class Config:
    env: str = field(default_factory=lambda: os.environ.get("APP_ENV", "development"))
    fred_api_key: str = field(default_factory=lambda: os.environ.get("FRED_API_KEY", ""))
    # Space-, comma- or semicolon-separated (spaces avoid comma escaping in deploy tooling)
    allowed_origins: tuple[str, ...] = field(default_factory=lambda: tuple(
        o for o in re.split(r"[\s,;]+", os.environ.get("ALLOWED_ORIGINS", "http://localhost:5173")) if o))
    # Concurrent estimations per instance. Each run keeps one core busy; keep
    # Cloud Run's CPU below 90% (RUN_SLOTS = vCPUs / 2) or its adaptive
    # concurrency stops routing new requests to the instance.
    run_slots: int = field(default_factory=lambda: _int("RUN_SLOTS", 1))
    max_run_seconds: int = field(default_factory=lambda: _int("MAX_RUN_SECONDS", 540))
    queue_wait_seconds: int = field(default_factory=lambda: _int("QUEUE_WAIT_SECONDS", 300))
    # Cloud Run's request timeout: queueing plus running must fit inside it
    request_timeout_seconds: int = field(default_factory=lambda: _int("REQUEST_TIMEOUT_SECONDS", 900))
    # Starting guess for a run's length (queue wait estimates); learned from runs
    typical_run_seconds: int = field(default_factory=lambda: _int("TYPICAL_RUN_SECONDS", 90))
    # Finished results shared by every instance (a mounted bucket); unset = memory only
    results_dir: str | None = field(default_factory=lambda: os.environ.get("RESULTS_DIR") or None)
    # Estimation seconds per UTC day / month for all clients together (0 = unlimited)
    run_seconds_per_day: int = field(default_factory=lambda: _int("RUN_SECONDS_PER_DAY", 0))
    run_seconds_per_month: int = field(default_factory=lambda: _int("RUN_SECONDS_PER_MONTH", 0))
    # Per-instance usage files, summed across instances (a mounted bucket); unset = memory only
    usage_dir: str | None = field(default_factory=lambda: os.environ.get("USAGE_DIR") or None)
    runs_per_hour: int = field(default_factory=lambda: _int("RUNS_PER_HOUR", 100))
    lib_path: str | None = field(default_factory=lambda: os.environ.get("BLP_LIB_PATH") or None)
    version: str = field(default_factory=lambda: os.environ.get("APP_VERSION", "dev"))
