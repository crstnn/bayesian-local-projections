"""Print a SHA-256 hash of the MATLAB sources that the generated C and the
MATLAB fixtures are built from.

Line endings are normalised so the hash is identical on Windows (CRLF) and
Linux (LF). Used by codegen-tools/build_codegen.m, export_fixtures.m and the
CI staleness check.
"""

from __future__ import annotations

import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _posix(path: Path) -> str:
    """Sort key: plain strings, so the order is the same on Windows (whose paths compare without case) and Linux."""
    return path.as_posix()


SOURCES = [
    ROOT / "matlab" / "BLP_gibbs_linear_core.m",
    # blp_estimate.m is the compiled estimation (the web tool's entry point calls it)
    ROOT / "matlab" / "blp_estimate.m",
    ROOT / "matlab" / "blp_defaults.m",
    # the state-dependent model (blp_regimes_entry.m calls blp_regimes_estimate.m)
    ROOT / "matlab" / "BLP_gibbs_regimes_core.m",
    ROOT / "matlab" / "blp_regimes_estimate.m",
    # check_reference.m runs the NZ script against the web tool's entry point
    ROOT / "matlab" / "BLP_Gibbs_linear_NZ_run.m",
    ROOT / "matlab" / "data_NZ.xlsx",
    *sorted((ROOT / "matlab" / "_func").glob("*.m"), key=_posix),
    *sorted((ROOT / "codegen-tools").glob("*.m"), key=_posix),
    *sorted((ROOT / "codegen-tools" / "c").glob("*.[ch]"), key=_posix),
]


def source_hash() -> str:
    digest = hashlib.sha256()
    for path in SOURCES:
        digest.update(path.relative_to(ROOT).as_posix().encode())
        digest.update(b"\0")
        digest.update(path.read_bytes().replace(b"\r\n", b"\n"))
        digest.update(b"\0")
    return digest.hexdigest()


if __name__ == "__main__":
    sys.stdout.write(source_hash() + "\n")
