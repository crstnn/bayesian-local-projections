"""Download OpenBLAS for Windows into server/blp_c/openblas (build_lib.py looks there).

    python server/blp_c/fetch_openblas.py

The official release archive, checked against its published SHA-256.
"""

from __future__ import annotations

import hashlib
import io
import sys
import urllib.request
import zipfile
from pathlib import Path

VERSION = "0.3.34"
SHA256 = "e9cb6134541f36c27346d5fc5995652f060fba227cebbbabcbda5a5a44d7c76b"
URL = f"https://github.com/OpenMathLib/OpenBLAS/releases/download/v{VERSION}/OpenBLAS-{VERSION}-x64.zip"
DEST = Path(__file__).resolve().parent / "openblas"


def fetch() -> Path:
    if (DEST / "include" / "cblas.h").exists():
        print(f"OpenBLAS already in {DEST}")
        return DEST
    print(f"Downloading {URL}")
    with urllib.request.urlopen(URL) as response:
        data = response.read()
    digest = hashlib.sha256(data).hexdigest()
    if digest != SHA256:
        raise SystemExit(f"Checksum mismatch for {URL}: got {digest}")
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        archive.extractall(DEST)
    print(f"OpenBLAS {VERSION} in {DEST}")
    return DEST


if __name__ == "__main__":
    if sys.platform != "win32":
        raise SystemExit("Windows only: use apt-get (Linux) or brew (macOS), see build_lib.py.")
    fetch()
