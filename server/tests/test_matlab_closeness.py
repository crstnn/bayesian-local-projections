"""Layer L2: the compiled library, called from Python, reproduces the MATLAB
results stored in the fixtures. Also checks that the generated C and the
fixtures were produced from the current MATLAB sources."""

from __future__ import annotations

import importlib.util
from pathlib import Path

import pytest

from blp_api.native import BLPLibrary
from tests.closeness import Fixture, all_fixtures, compare_fixture

ROOT = Path(__file__).resolve().parents[2]
FIXTURE_PATHS = all_fixtures()


def _current_source_hash() -> str:
    spec = importlib.util.spec_from_file_location("source_hash", ROOT / "scripts" / "source_hash.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.source_hash()


def test_fixtures_exist():
    assert FIXTURE_PATHS, "no fixtures: run matlab-codegen/export_fixtures.m"


def test_generated_c_matches_matlab_sources():
    recorded = (ROOT / "server" / "blp_c" / "generated" / "SOURCE_HASH").read_text().strip()
    assert recorded == _current_source_hash(), (
        "The MATLAB sources changed since the C was generated: run build_codegen('lib') in matlab-codegen/")


@pytest.mark.parametrize("path", FIXTURE_PATHS, ids=lambda p: p.stem)
def test_fixture_matches_matlab_sources(path: Path):
    fx = Fixture.load(path)
    assert fx.meta["source_hash"] == _current_source_hash(), (
        f"{fx.name} was exported from older MATLAB sources: rerun export_fixtures in matlab-codegen/")


@pytest.mark.parametrize("path", FIXTURE_PATHS, ids=lambda p: p.stem)
def test_backend_matches_matlab(path: Path, lib_path, closeness_results):
    fx = Fixture.load(path)
    R, S = BLPLibrary(lib_path).run(fx.endog, fx.shock, fx.bx, fx.sign_restr, fx.settings, fx.dummies, fx.dummy_eq)
    reports = compare_fixture(fx, R, S)
    closeness_results[fx.name] = reports
    failed = [f"{r.block} ({r.mode}): max|diff| {r.max_abs_diff:.3g}, diff/scale {r.max_diff_over_scale:.3g}"
              for r in reports if not r.passed]
    assert not failed, f"{fx.name} differs from MATLAB:\n  " + "\n  ".join(failed)
