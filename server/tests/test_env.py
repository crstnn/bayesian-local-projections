"""Per-environment .env loading (blp_api/env.py)."""

from __future__ import annotations

import os
import re

import pytest

from blp_api.config import Config
from blp_api.env import ENVIRONMENTS, SERVER_DIR, load_env_files

KEYS = ("APP_ENV", "FRED_API_KEY", "ALLOWED_ORIGINS", "RUN_SLOTS", "RUNS_PER_HOUR")


@pytest.fixture(autouse=True)
def clean_env(monkeypatch):
    for key in KEYS:
        monkeypatch.delenv(key, raising=False)
    yield
    for key in KEYS:  # load_env_files writes to os.environ directly
        os.environ.pop(key, None)


def write(path, text):
    path.write_text(text, encoding="utf-8")


def test_precedence_env_local_beats_local_beats_env(tmp_path, monkeypatch):
    monkeypatch.setenv("APP_ENV", "production")
    write(tmp_path / ".env.production", "ALLOWED_ORIGINS=https://site\nRUN_SLOTS=2\nRUNS_PER_HOUR=30\n")
    write(tmp_path / ".env.local", "RUN_SLOTS=4\nRUNS_PER_HOUR=5\n")
    write(tmp_path / ".env.production.local", "FRED_API_KEY=secret\nRUNS_PER_HOUR=7\n")
    write(tmp_path / ".env.development", "ALLOWED_ORIGINS=http://wrong-env\n")

    loaded = load_env_files(tmp_path)
    cfg = Config()
    assert [p.name for p in loaded] == [".env.production.local", ".env.local", ".env.production"]
    assert cfg.env == "production"
    assert cfg.fred_api_key == "secret"
    assert cfg.runs_per_hour == 7      # .env.production.local
    assert cfg.run_slots == 4          # .env.local
    assert cfg.allowed_origins == ("https://site",)


def test_real_environment_variables_win(tmp_path, monkeypatch):
    monkeypatch.setenv("FRED_API_KEY", "from-secret-manager")
    write(tmp_path / ".env.development.local", "FRED_API_KEY=from-file\n")
    load_env_files(tmp_path)
    assert Config().fred_api_key == "from-secret-manager"
    assert Config().env == "development"


def test_unknown_environment_is_rejected(monkeypatch):
    monkeypatch.setenv("APP_ENV", "prod")
    with pytest.raises(ValueError, match="APP_ENV"):
        load_env_files()


@pytest.mark.parametrize("env", ["development", "production"])
def test_committed_files_hold_no_secrets(env):
    lines = (SERVER_DIR / f".env.{env}").read_text(encoding="utf-8").splitlines()
    assigned = [line for line in lines if re.match(r"\s*(export\s+)?FRED_API_KEY\s*=", line)]
    assert not assigned, "secrets belong in a *.local file or Secret Manager"
    assert env in ENVIRONMENTS
