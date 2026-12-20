"""Run queue (blp_api/runner.py Scheduler) and the ASGI adapter, with a fake
estimation that tests can pause and release."""

from __future__ import annotations

import asyncio
import contextvars
import json
import threading
import time
from concurrent.futures import ThreadPoolExecutor

import numpy as np
import pytest

import blp_api.runner as runner
from blp_api.asgi import WsgiToAsgi
from blp_api.run_request import parse_run_request
from blp_api.runner import ResultCache, RunFailure, Scheduler
from blp_api.usage import UsageBudget
from tests.test_units import run_payload


@pytest.fixture(autouse=True)
def fake_results(monkeypatch):
    monkeypatch.setattr(runner, "build_result", lambda inputs, outputs, seconds: {"h_max": inputs.options.h_max})


def inputs(h_max=4):
    return parse_run_request(run_payload(h_max=h_max))


class FakeRuns:
    """Executor whose runs wait until released; records the order they start."""

    def __init__(self, auto=False):
        self.started: list[int] = []
        self.release: dict[int, threading.Event] = {}
        self.cancelled: list[int] = []
        self.auto = auto
        self._lock = threading.Lock()

    def gate(self, h_max: int) -> threading.Event:
        with self._lock:
            return self.release.setdefault(h_max, threading.Event())

    def __call__(self, inputs, progress, cancel, max_seconds):
        h = inputs.options.h_max
        with self._lock:
            self.started.append(h)
        progress(1, 2)
        gate = self.gate(h)
        while not (self.auto or gate.is_set()):
            if cancel.is_set():
                self.cancelled.append(h)
                raise RunFailure("cancelled", "cancelled")
            time.sleep(0.01)
        progress(2, 2)
        return np.zeros(1), np.zeros(1)


def scheduler(runs, slots=1, queue_wait=300.0, cache=None, **kw):
    return Scheduler(slots, cache or ResultCache(), runs, max_run_seconds=60, queue_wait=queue_wait,
                     typical_run_seconds=90, poll=0.05, **kw)


class Client(threading.Thread):
    """Reads one request's stream in the background, like a browser."""

    def __init__(self, sched, inp, stop_after=None, client=""):
        super().__init__(daemon=True)
        self.stream, self.events = sched.stream(inp, client), []
        self.stop_after = stop_after
        self.start()

    def run(self):
        for line in self.stream:
            self.events.append(json.loads(line))
            if self.stop_after and self.events[-1]["type"] == self.stop_after:
                self.stream.close()  # what a disconnect does to the response
                return

    def types(self):
        return [e["type"] for e in self.events]

    def final(self, timeout=5):
        self.join(timeout)
        assert not self.is_alive(), f"stream did not finish: {self.types()}"
        return self.events[-1]


def wait_until(cond, timeout=5):
    end = time.monotonic() + timeout
    while time.monotonic() < end:
        if cond():
            return
        time.sleep(0.01)
    raise AssertionError("timed out")


def test_runs_start_first_come_first_served():
    runs = FakeRuns()
    s = scheduler(runs)
    # A request joins the queue when its stream is first read (in the client's
    # thread), so wait for each to be answered before the next one arrives.
    clients = []
    for h in (4, 5, 6):
        clients.append(Client(s, inputs(h)))
        wait_until(lambda: clients[-1].events)
    wait_until(lambda: runs.started == [4])
    assert [c.events[0].get("position") for c in clients[1:]] == [1, 2]
    for h in (4, 5, 6):
        runs.gate(h).set()
    assert [c.final()["result"]["h_max"] for c in clients] == [4, 5, 6]
    assert runs.started == [4, 5, 6]


def test_identical_requests_share_one_run():
    runs = FakeRuns()
    s = scheduler(runs)
    first = Client(s, inputs())
    wait_until(lambda: runs.started)
    second = Client(s, inputs())
    wait_until(lambda: "started" in second.types())
    runs.gate(4).set()
    assert first.final()["type"] == second.final()["type"] == "result"
    assert runs.started == [4]
    assert [e for e in second.events if e["type"] == "started"][0]["shared"] is True


def test_rejoining_your_own_run_is_not_reported_as_shared():
    """A resubmitted request (same browser run id) joins its earlier one
    without being told someone else started it."""
    runs = FakeRuns()
    s = scheduler(runs)
    Client(s, inputs(), client="run-a")
    wait_until(lambda: runs.started)
    again = Client(s, inputs(), client="run-a")
    other = Client(s, inputs(), client="run-b")
    wait_until(lambda: "started" in again.types() and "started" in other.types())
    runs.gate(4).set()
    started = lambda c: [e for e in c.events if e["type"] == "started"][0]["shared"]  # noqa: E731
    assert started(again) is False and started(other) is True
    again.final(), other.final()


def test_finished_results_are_served_without_running_again():
    runs = FakeRuns(auto=True)
    s = scheduler(runs)
    assert Client(s, inputs()).final()["cached"] is False
    again = Client(s, inputs()).final()
    assert again["cached"] is True and runs.started == [4]


def test_results_are_shared_between_instances(tmp_path):
    runs_a, runs_b = FakeRuns(auto=True), FakeRuns(auto=True)
    a = scheduler(runs_a, cache=ResultCache(directory=str(tmp_path)))
    b = scheduler(runs_b, cache=ResultCache(directory=str(tmp_path)))
    Client(a, inputs()).final()
    assert Client(b, inputs()).final()["cached"] is True and runs_b.started == []


def test_queued_requests_get_a_position_and_estimated_wait():
    runs = FakeRuns()
    s = scheduler(runs)
    Client(s, inputs(4))
    wait_until(lambda: runs.started)
    waiting = Client(s, inputs(5))
    wait_until(lambda: waiting.events)
    first = waiting.events[0]
    assert first["type"] == "queued" and first["position"] == 1
    # The running job reported half its draws: the wait estimate follows its progress
    assert 0 <= first["wait_seconds"] <= 90
    runs.gate(4).set(), runs.gate(5).set()
    waiting.final()


def test_a_request_that_would_wait_too_long_is_told_at_once():
    runs = FakeRuns()
    s = scheduler(runs, queue_wait=50)
    Client(s, inputs(4))
    wait_until(lambda: runs.started)
    Client(s, inputs(5))          # next in line: the running job reports it is nearly done
    # 6 would start after 5's whole run (~90 s), past the 50 s limit
    late = Client(s, inputs(6))
    event = late.final(timeout=1)
    assert event["type"] == "error" and event["code"] == "busy" and "minute" in event["message"]
    assert runs.started == [4]
    runs.gate(4).set(), runs.gate(5).set()


def test_leaving_the_queue_drops_the_job():
    runs = FakeRuns()
    s = scheduler(runs)
    Client(s, inputs(4))
    wait_until(lambda: runs.started)
    leaver = Client(s, inputs(5), stop_after="queued")
    leaver.final()
    wait_until(lambda: s.snapshot()["queued"] == 0)
    runs.gate(4).set()
    wait_until(lambda: s.snapshot()["running"] == 0)
    assert runs.started == [4]


def test_a_run_stops_when_everyone_waiting_for_it_leaves():
    runs = FakeRuns()
    s = scheduler(runs)
    one = Client(s, inputs(), stop_after="progress")
    one.final()
    wait_until(lambda: runs.cancelled == [4])
    wait_until(lambda: s.snapshot()["running"] == 0)


def test_a_shared_run_continues_while_someone_still_waits():
    runs = FakeRuns()
    s = scheduler(runs)
    stays = Client(s, inputs())
    wait_until(lambda: runs.started)
    Client(s, inputs(), stop_after="started").final()
    time.sleep(0.1)
    assert runs.cancelled == []
    runs.gate(4).set()
    assert stays.final()["type"] == "result"


def test_budget_is_checked_when_the_run_starts():
    budget = UsageBudget(per_day=1, per_month=0)
    budget.record(5)
    event = Client(scheduler(FakeRuns(auto=True), usage=budget), inputs()).final()
    assert event["code"] == "budget" and "00:00 UTC" in event["message"]


def test_failures_reach_every_waiting_client():
    def failing(inputs, progress, cancel, max_seconds):
        time.sleep(0.05)
        raise RunFailure("failed", "The estimation failed.")
    s = scheduler(failing)
    a, b = Client(s, inputs()), Client(s, inputs())
    assert a.final()["code"] == b.final()["code"] == "failed"


def test_load_many_clients_few_distinct_requests():
    """30 clients, 5 distinct requests, 1 slot: 5 runs, everyone answered,
    in arrival order of the distinct requests."""
    runs = FakeRuns(auto=True)
    s = scheduler(runs)
    clients = [Client(s, inputs(4 + i % 5)) for i in range(30)]
    finals = [c.final(timeout=10) for c in clients]
    assert all(f["type"] == "result" for f in finals)
    assert sorted(runs.started) == [4, 5, 6, 7, 8] and len(runs.started) == 5
    assert s.snapshot() == {"slots": 1, "running": 0, "queued": 0, "typical_seconds": s.snapshot()["typical_seconds"]}


# --- ASGI adapter ---------------------------------------------------------------

def _wsgi_stream(log):
    def app(environ, start_response):
        start_response("200 OK", [("Content-Type", "text/plain")])

        def body():
            try:
                for i in range(1000):
                    log.append(i)
                    yield f"{i}\n".encode()
                    time.sleep(0.01)
            finally:
                log.append("closed")
        return body()
    return app


def _drive(app, receive_messages, send):
    async def main():
        queue: asyncio.Queue = asyncio.Queue()
        for m in receive_messages:
            queue.put_nowait(m)
        scope = {"type": "http", "method": "GET", "path": "/", "headers": [], "query_string": b"",
                 "http_version": "2"}
        await asyncio.wait_for(app(scope, queue.get, send), timeout=5)
    asyncio.run(main())


def test_asgi_closes_the_response_when_a_send_fails():
    log, sent = [], []

    async def send(message):
        sent.append(message)
        if len(sent) > 3:
            raise ConnectionResetError("client gone")
    _drive(WsgiToAsgi(_wsgi_stream(log), threads=2), [{"type": "http.request", "body": b""}], send)
    assert log[-1] == "closed" and len(log) < 10


def test_asgi_closes_the_response_on_http_disconnect():
    log, sent = [], []

    async def send(message):
        sent.append(message)

    async def main():
        queue: asyncio.Queue = asyncio.Queue()
        queue.put_nowait({"type": "http.request", "body": b""})
        scope = {"type": "http", "method": "GET", "path": "/", "headers": [], "query_string": b"",
                 "http_version": "2"}
        task = asyncio.create_task(WsgiToAsgi(_wsgi_stream(log), threads=2)(scope, queue.get, send))
        await asyncio.sleep(0.1)
        queue.put_nowait({"type": "http.disconnect"})
        await asyncio.wait_for(task, timeout=5)
    asyncio.run(main())
    assert log[-1] == "closed" and len(log) < 100


def test_asgi_serves_the_flask_app():
    from blp_api import create_app
    from blp_api.config import Config
    sent = []

    async def send(message):
        sent.append(message)

    async def main():
        queue: asyncio.Queue = asyncio.Queue()
        queue.put_nowait({"type": "http.request", "body": b""})
        scope = {"type": "http", "method": "GET", "path": "/api/health", "headers": [], "query_string": b"",
                 "http_version": "2", "client": ("203.0.113.9", 5000), "server": ("api", 8080)}
        await asyncio.wait_for(WsgiToAsgi(create_app(Config(fred_api_key="x")))(scope, queue.get, send), 5)
    asyncio.run(main())
    assert sent[0]["status"] == 200
    body = json.loads(b"".join(m.get("body", b"") for m in sent[1:]))
    assert body["status"] == "ok" and body["runs"]["slots"] >= 1


class ContextCopyingPool(ThreadPoolExecutor):
    """Runs each task in a copy of the submitter's context, as ThreadPoolExecutor
    does from Python 3.14, so the test catches the same failure on older Pythons."""

    def submit(self, fn, /, *args, **kwargs):
        return super().submit(contextvars.copy_context().run, fn, *args, **kwargs)


def test_a_finished_result_reaches_the_browser_through_the_asgi_adapter(monkeypatch):
    # The production path end to end: Flask's /api/run behind WsgiToAsgi, each
    # chunk read in a pool task with its own context (Python 3.14 and later). A cached
    # result is one line, then the end of the stream.
    from blp_api import create_app
    from blp_api.config import Config

    app = create_app(Config(runs_per_hour=0))
    sched = app.extensions["blp_scheduler"]
    monkeypatch.setattr(sched, "stream", lambda inputs, client="": iter(
        [json.dumps({"type": "result", "cached": True, "result": {"ok": 1}}) + "\n"]))
    body = json.dumps(run_payload()).encode()
    sent: list = []

    async def send(message):
        sent.append(message)

    async def main():
        queue: asyncio.Queue = asyncio.Queue()
        queue.put_nowait({"type": "http.request", "body": body})
        scope = {"type": "http", "method": "POST", "path": "/api/run", "query_string": b"",
                 "headers": [(b"content-type", b"application/json")], "http_version": "2"}
        adapter = WsgiToAsgi(app, threads=8)
        adapter.pool = ContextCopyingPool(max_workers=8)
        await asyncio.wait_for(adapter(scope, queue.get, send), timeout=5)

    asyncio.run(main())
    assert sent[0]["status"] == 200
    text = b"".join(m.get("body", b"") for m in sent[1:]).decode()
    assert json.loads(text)["cached"] is True
    assert sent[-1] == {"type": "http.response.body", "body": b"", "more_body": False}


def test_a_resubmit_just_after_a_disconnect_gets_a_fresh_run():
    """The browser drops the stream and resubmits at once, while the abandoned run
    is still being stopped: the resubmit must not get that run's 'cancelled'."""
    let_first_run_stop = threading.Event()
    calls = []

    def run(inputs, progress, cancel, max_seconds):
        calls.append(cancel)
        progress(1, 2)
        if len(calls) == 1:  # the abandoned run: it takes a while to stop
            while not cancel.is_set():
                time.sleep(0.01)
            let_first_run_stop.wait(5)
            raise runner.RunFailure("cancelled", "cancelled")
        return np.zeros(1), np.zeros(1)

    s = scheduler(run, slots=2)
    Client(s, inputs(4), stop_after="progress", client="run-1").final()
    wait_until(lambda: calls and calls[0].is_set())
    resubmit = Client(s, inputs(4), client="run-1")
    wait_until(lambda: len(calls) == 2)
    let_first_run_stop.set()
    assert resubmit.final()["type"] == "result", resubmit.types()
