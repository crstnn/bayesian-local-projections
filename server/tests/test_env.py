"""Backend .env loading (blp_api/env.py)."""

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


def test_local_file_overrides_committed_environment_file(tmp_path, monkeypatch):
    monkeypatch.setenv("APP_ENV", "production")
    (tmp_path / ".env.production").write_text("ALLOWED_ORIGINS=https://site\nRUNS_PER_HOUR=30\n")
    (tmp_path / ".env").write_text("FRED_API_KEY=secret\nRUNS_PER_HOUR=7\n")
    (tmp_path / ".env.development").write_text("ALLOWED_ORIGINS=http://wrong-env\n")

    loaded = load_env_files(tmp_path)
    cfg = Config()
    assert [p.name for p in loaded] == [".env", ".env.production"]
    assert (cfg.env, cfg.fred_api_key, cfg.runs_per_hour) == ("production", "secret", 7)
    assert cfg.allowed_origins == ("https://site",)


def test_real_environment_variables_win(tmp_path, monkeypatch):
    monkeypatch.setenv("FRED_API_KEY", "from-secret-manager")
    (tmp_path / ".env").write_text("FRED_API_KEY=from-file\n")
    load_env_files(tmp_path)
    assert Config().fred_api_key == "from-secret-manager"
    assert Config().env == "development"


def test_unknown_environment_is_rejected(monkeypatch):
    monkeypatch.setenv("APP_ENV", "prod")
    with pytest.raises(ValueError, match="APP_ENV"):
        load_env_files()


@pytest.mark.parametrize("env", ENVIRONMENTS)
def test_committed_files_hold_no_secrets(env):
    lines = (SERVER_DIR / f".env.{env}").read_text(encoding="utf-8").splitlines()
    assert not [line for line in lines if re.match(r"\s*(export\s+)?FRED_API_KEY\s*=", line)], \
        "secrets belong in server/.env (gitignored) or Secret Manager"
