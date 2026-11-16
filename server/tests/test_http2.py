"""End to end over HTTP/2 cleartext, as Cloud Run (--use-http2) talks to the
container: gunicorn's ASGI worker, the real app and the compiled library.

Checks the two things HTTP/2 is there for:
* a long estimation stream doesn't hold up other requests on the same
  connection;
* resetting the stream (what Cloud Run does when the browser goes away)
  stops the run.

Linux and macOS only (gunicorn doesn't run on Windows); CI runs it.
"""

from __future__ import annotations

import json
import os
import socket
import subprocess
import sys
import time
from pathlib import Path

import pytest

from tests.closeness import FIXTURES, Fixture
from tests.test_api_closeness import payload_from_fixture

pytest.importorskip("h2")
pytestmark = pytest.mark.skipif(sys.platform == "win32", reason="gunicorn does not run on Windows")

from tests.h2client import H2Client  # noqa: E402

SERVER = Path(__file__).resolve().parents[1]


def _free_port() -> int:
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        return s.getsockname()[1]


@pytest.fixture()
def server(lib_path):
    port = _free_port()
    env = {**os.environ, "APP_ENV": "development", "BLP_LIB_PATH": str(lib_path), "RUN_SLOTS": "1",
           "RUNS_PER_HOUR": "0"}
    # Same settings as the Docker image: gunicorn reads server/gunicorn.conf.py
    proc = subprocess.Popen([sys.executable, "-m", "gunicorn", "--bind", f"127.0.0.1:{port}"],
                            cwd=SERVER, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        try:
            socket.create_connection(("127.0.0.1", port), timeout=1).close()
            break
        except OSError:
            time.sleep(0.2)
    else:
        proc.kill()
        pytest.fail("gunicorn did not start:\n" + proc.stdout.read().decode(errors="replace"))
    yield port
    proc.terminate()
    proc.wait(timeout=10)


def test_long_run_does_not_block_and_a_reset_stops_it(server):
    client = H2Client("127.0.0.1", server)
    payload = json.dumps(payload_from_fixture(Fixture.load(FIXTURES / "nz_baseline.json"))).encode()
    run = client.request("POST", "/api/run", payload)
    client.pump_until(lambda: b'"progress"' in client.data[run])

    # Same connection, while the run streams: answered at once
    status, health = client.get_json("/api/health", timeout=10)
    assert status == 200 and health["runs"]["running"] == 1

    client.reset(run)
    deadline = time.monotonic() + 20
    while client.get_json("/api/health", timeout=10)[1]["runs"]["running"] != 0:
        assert time.monotonic() < deadline, "the run kept going after its stream was reset"
        time.sleep(0.5)
