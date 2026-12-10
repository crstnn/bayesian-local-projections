"""The ctypes binding against the generated C headers: argument order, kinds
and array sizes. A mismatch would read or write past a buffer instead of
failing a result check."""

from __future__ import annotations

import ctypes
import re
from pathlib import Path

import pytest

from blp_api import native

GENERATED = Path(__file__).resolve().parents[1] / "blp_c" / "generated"
KINDS = {"emxArray_real_T": native.EmxPtr, "double": ctypes.POINTER(ctypes.c_double),
         "int": ctypes.POINTER(ctypes.c_int)}


def prototype(entry: str) -> list[tuple[str, str, int | None]]:
    """(C type, name, declared length or None) for each argument of an entry point."""
    text = (GENERATED / f"{entry}.h").read_text()
    args = re.search(rf"\b{entry}\((.*?)\);", text, re.S).group(1)
    out = []
    for arg in args.split(","):
        m = re.fullmatch(r"(?:const )?(\w+) \*?(\w+)(?:\[(\d*)\])?", " ".join(arg.split()))
        assert m, f"unexpected argument: {arg!r}"
        out.append((m.group(1), m.group(2), int(m.group(3)) if m.group(3) else None))
    return out


@pytest.mark.parametrize("entry,settings,summary", [
    ("blp_webtool_entry", native.N_SETTINGS, native.N_SUMMARY),
    ("blp_regimes_entry", native.N_REGIME_SETTINGS, native.N_REGIME_SUMMARY),
])
def test_array_sizes_match_the_generated_header(entry, settings, summary):
    sizes = {name: n for _, name, n in prototype(entry) if n is not None}
    assert sizes["settings"] == settings and sizes["S"] == summary
    assert sizes["sign_restr_size"] == 1 and sizes["dummy_eq_size"] == 2


def test_the_threshold_grid_buffer_covers_the_generated_bound():
    types = (GENERATED / "blp_webtool_entry_types.h").read_text()
    bounds = {int(n) for n in re.findall(r"emxArray_real_T_(\d+) threshold_grid;", types)}
    assert bounds and max(bounds) <= native.MAX_GRID, f"G can have {bounds} rows; the buffer has {native.MAX_GRID}"


@pytest.mark.parametrize("entry", ["blp_webtool_entry", "blp_regimes_entry"])
def test_argument_kinds_match_the_generated_header(entry, lib_path):
    declared = getattr(native.BLPLibrary(lib_path).lib, entry).argtypes
    assert [KINDS[ctype] for ctype, _, _ in prototype(entry)] == list(declared)
