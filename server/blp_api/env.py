"""Load the backend's .env files.

APP_ENV picks the environment: development (default) or production (set in
the Docker image). Highest precedence first:

    real environment variables   e.g. Cloud Run, Secret Manager, your shell
    server/.env                  your secrets and local overrides (gitignored)
    server/.env.<APP_ENV>        committed, non-secret settings

A value is never overwritten by a lower-precedence source. Every setting is
documented in server/.env.example.
"""

from __future__ import annotations

import os
from pathlib import Path

from dotenv import load_dotenv

SERVER_DIR = Path(__file__).resolve().parents[1]
ENVIRONMENTS = ("development", "production")


def load_env_files(base: Path = SERVER_DIR) -> list[Path]:
    """Load server/.env then server/.env.<APP_ENV> without overriding
    variables that are already set. Returns the files that were read."""
    env = os.environ.setdefault("APP_ENV", "development").strip().lower()
    if env not in ENVIRONMENTS:
        raise ValueError(f"APP_ENV must be one of {', '.join(ENVIRONMENTS)}, got {env!r}")
    loaded = [p for p in (base / ".env", base / f".env.{env}") if p.is_file()]
    for path in loaded:
        load_dotenv(path, override=False)
    return loaded
