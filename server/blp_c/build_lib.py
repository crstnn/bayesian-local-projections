"""Compile the MATLAB Coder generated C into a shared library.

    python server/blp_c/build_lib.py            -> server/blp_c/build/libblp.so (Linux, macOS)
                                                   server/blp_c/build/blp.dll   (Windows)

Used by the Dockerfile, CI and local development. Needs only a C compiler
(gcc, cc or clang; CC overrides); no MATLAB.
"""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
GENERATED = HERE / "generated"
BUILD = HERE / "build"


def library_path() -> Path:
    return BUILD / ("blp.dll" if sys.platform == "win32" else "libblp.so")


def build(compiler: str | None = None, extra_flags: list[str] | None = None) -> Path:
    cc = (compiler or os.environ.get("CC")
          or next((c for c in ("gcc", "cc", "clang") if shutil.which(c)), None))
    if not cc:
        raise SystemExit("No C compiler found: install gcc (MinGW on Windows) or clang, or set CC.")
    sources = sorted(str(p) for p in GENERATED.glob("*.c"))
    if not sources:
        raise SystemExit(f"No generated C in {GENERATED}; run `npm run codegen` (needs MATLAB).")
    BUILD.mkdir(exist_ok=True)
    out = library_path()
    flags = ["-O2", "-fwrapv", "-shared", "-I", str(GENERATED)]
    if sys.platform == "win32":
        flags += ["-Wl,--export-all-symbols"]  # MinGW: dllexport on one symbol would hide the rest
    else:
        flags += ["-fPIC"]
    flags += extra_flags or []
    cmd = [cc, *flags, *sources, "-o", str(out), "-lm"]
    print(" ".join(cmd[:8]), f"... ({len(sources)} files) -o {out}")
    subprocess.run(cmd, check=True)
    return out


if __name__ == "__main__":
    build(extra_flags=sys.argv[1:])
