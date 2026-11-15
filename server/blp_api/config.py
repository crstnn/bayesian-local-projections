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
    run_slots: int = field(default_factory=lambda: _int("RUN_SLOTS", os.cpu_count() or 1))
    max_run_seconds: int = field(default_factory=lambda: _int("MAX_RUN_SECONDS", 840))
    queue_wait_seconds: int = field(default_factory=lambda: _int("QUEUE_WAIT_SECONDS", 120))
    runs_per_hour: int = field(default_factory=lambda: _int("RUNS_PER_HOUR", 30))
    lib_path: str | None = field(default_factory=lambda: os.environ.get("BLP_LIB_PATH") or None)
    version: str = field(default_factory=lambda: os.environ.get("APP_VERSION", "dev"))
