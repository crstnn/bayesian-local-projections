"""Compile the MATLAB Coder generated C into a shared library.

    python server/blp_c/build_lib.py            -> server/blp_c/build/libblp.so (Linux, macOS)
                                                   server/blp_c/build/blp.dll   (Windows)

Used by the Dockerfile, CI and local development. Needs a C compiler (gcc, cc
or clang; CC overrides) and OpenBLAS with its LAPACKE interface; no MATLAB.

    Linux    apt-get install libopenblas-dev liblapacke-dev
    macOS    brew install openblas
    Windows  python server/blp_c/fetch_openblas.py

OPENBLAS_DIR points at another OpenBLAS (a folder with include/ and lib/).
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
OPENBLAS = HERE / "openblas"


def library_path() -> Path:
    return BUILD / ("blp.dll" if sys.platform == "win32" else "libblp.so")


def openblas_flags() -> tuple[list[str], list[str], Path | None]:
    """Compiler flags, linker flags and (Windows) the DLL to place beside ours."""
    root = os.environ.get("OPENBLAS_DIR")
    if not root and sys.platform == "win32":
        root = str(OPENBLAS)
    if not root and sys.platform == "darwin" and shutil.which("brew"):
        root = subprocess.run(["brew", "--prefix", "openblas"], capture_output=True, text=True).stdout.strip()
    if not root:
        return [], ["-llapacke", "-lopenblas"], None  # system packages; Debian ships LAPACKE separately
    base = Path(root)
    if not (base / "include" / "cblas.h").exists():
        raise SystemExit(f"OpenBLAS not found in {base}: see the top of {Path(__file__).name} for how to install it.")
    dll = base / "bin" / "libopenblas.dll"
    return ["-I", str(base / "include")], ["-L", str(base / "lib"), "-lopenblas"], dll if dll.exists() else None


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
    include, link, dll = openblas_flags()
    cmd = [cc, *flags, *include, *sources, "-o", str(out), *link, "-lm"]
    print(" ".join(cmd[:8]), f"... ({len(sources)} files) -o {out}")
    subprocess.run(cmd, check=True)
    if dll:
        shutil.copy2(dll, BUILD / dll.name)  # Windows looks for it beside blp.dll
    return out


if __name__ == "__main__":
    build(extra_flags=sys.argv[1:])
