from __future__ import annotations

import sys
from pathlib import Path

import pytest

SERVER = Path(__file__).resolve().parents[1]
if str(SERVER) not in sys.path:
    sys.path.insert(0, str(SERVER))

from blp_api.native import default_library_path  # noqa: E402
from tests.closeness import markdown_table  # noqa: E402

REPORT_DIR = SERVER / "test-report"
_results: dict = {}


@pytest.fixture(scope="session")
def lib_path() -> Path:
    path = default_library_path()
    if not path.exists():
        pytest.skip(f"compiled library missing ({path}); run python blp_c/build_lib.py")
    return path


@pytest.fixture(scope="session")
def closeness_results() -> dict:
    return _results


def pytest_sessionfinish(session, exitstatus):
    if _results:
        REPORT_DIR.mkdir(exist_ok=True)
        (REPORT_DIR / "closeness.md").write_text(markdown_table(_results), encoding="utf-8")
