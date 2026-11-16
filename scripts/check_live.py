"""Go-live check for the Cloud Run API, over HTTP/2 like a browser.

    npm run check-live -- https://blp-api-<hash>.<region>.run.app

Starts one real estimation (the NZ test case), then checks what only the live
service can show:

1. Quick requests still get through while the run keeps a CPU busy (Cloud
   Run's adaptive concurrency stops routing to an instance over 90% CPU; one
   run per 2 vCPU should stay under it).
2. Leaving stops the run: the script resets the run's stream, as a closed
   browser tab does. Cloud Run only passes that on with HTTP/2 end to end.
   Confirm in the logs: Cloud Run > blp-api > Logs, search "nobody is waiting".

Uses one run of the usage budget (stopped early).
"""

from __future__ import annotations

import json
import sys
import time
from pathlib import Path
from urllib.parse import urlparse

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "server"))

from tests.closeness import FIXTURES, Fixture  # noqa: E402
from tests.h2client import H2Client  # noqa: E402
from tests.test_api_closeness import payload_from_fixture  # noqa: E402


def main(url: str) -> int:
    host = urlparse(url).hostname
    if not host:
        sys.exit(f"Not a URL: {url}")
    c = H2Client(host, 443, tls=True)
    payload = json.dumps(payload_from_fixture(Fixture.load(FIXTURES / "nz_baseline.json"))).encode()
    run = c.request("POST", "/api/run", payload)
    print("Started a run; waiting for progress...")
    c.pump_until(lambda: b'"progress"' in c.data[run] or run in c.ended, timeout=180)
    if run in c.ended:
        print("The run ended early:", c.data[run][-300:].decode(errors="replace"))
        return 1

    ok = True
    print("1. Quick requests during the run:")
    for i in range(5):
        start = time.monotonic()
        try:
            status, _ = c.get_json("/api/health", timeout=20)
        except TimeoutError:
            print(f"   request {i + 1}: no answer within 20 s")
            ok = False
            continue
        took = time.monotonic() - start
        print(f"   request {i + 1}: HTTP {status} in {took:.1f} s")
        ok &= status == 200 and took < 5
        time.sleep(2)

    c.reset(run)
    print("2. Reset the run's stream. In the logs, look for \"stopped after ... nobody is waiting for it\" "
          "within a few seconds of", time.strftime("%H:%M:%S"))
    print("\nPASS" if ok else "\nFAIL: quick requests were refused or slow during a run")
    return 0 if ok else 1


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1]))
