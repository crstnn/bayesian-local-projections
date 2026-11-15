"""Per-environment configuration files for the backend.

APP_ENV selects the environment (development by default; the production
image sets production). Files are read from the server/ folder, highest
precedence first:

    real environment variables         (e.g. Cloud Run, Secret Manager, your shell)
    .env.<APP_ENV>.local               secrets and personal overrides, gitignored
    .env.local                         overrides for every environment, gitignored
    .env.<APP_ENV>                     committed, non-secret settings

A value set by a higher-precedence source is never overwritten by a lower one.
See server/.env.example for every setting.
"""

from __future__ import annotations

import os
from pathlib import Path

from dotenv import dotenv_values

SERVER_DIR = Path(__file__).resolve().parents[1]
ENVIRONMENTS = ("development", "production", "test")


def app_env() -> str:
    env = os.environ.get("APP_ENV", "development").strip().lower() or "development"
    if env not in ENVIRONMENTS:
        raise ValueError(f"APP_ENV must be one of {', '.join(ENVIRONMENTS)}, got {env!r}")
    return env


def env_files(env: str, base: Path = SERVER_DIR) -> list[Path]:
    """Files for this environment, highest precedence first."""
    return [base / f".env.{env}.local", base / ".env.local", base / f".env.{env}"]


def load_env_files(base: Path = SERVER_DIR) -> list[Path]:
    """Load the environment's files into os.environ without overriding
    anything already set. Returns the files that were read."""
    env = app_env()
    os.environ["APP_ENV"] = env
    loaded = []
    for path in env_files(env, base):
        if not path.is_file():
            continue
        for key, value in dotenv_values(path).items():
            if value is not None and key not in os.environ:
                os.environ[key] = value
        loaded.append(path)
    return loaded
