"""Run estimations in isolated child processes, queue them fairly and stream
progress.

Each run gets a fresh process (spawn): the generated C keeps global state and
aborts the process on a runtime check failure, so isolation keeps the web
server healthy and makes every run reproducible from the fixed seed.

Within one instance, the Scheduler keeps a first-come-first-served queue in
front of a fixed number of run slots (one per vCPU). Requests with identical
inputs share one run: a second click, or a class all running the example,
costs one estimation. Waiting clients get their place in the queue and an
estimated wait; a request that would wait longer than the allowed time is
told so at once instead of after waiting.

Across instances (Cloud Run scaling out), the only shared state is the result
store (RESULTS_DIR, a mounted Cloud Storage bucket) and the usage budget, so
a result computed on one instance is served by every other one. Queues and
in-flight sharing are per instance by design: Cloud Run's per-instance
concurrency decides when it routes requests to another instance.
"""

from __future__ import annotations

import heapq
import json
import logging
import multiprocessing as mp
import os
import queue
import threading
import time
from collections import OrderedDict, deque
from pathlib import Path
from typing import Any, Callable, Iterator, Protocol

import numpy as np

from .results import build_result
from .run_request import RunInputs
from .usage import UsageBudget

log = logging.getLogger(__name__)

Event = dict[str, Any]
ProgressFn = Callable[[int, int], None]


class RunFailure(Exception):
    """A run that ended without a result; `message` is user-facing."""

    def __init__(self, code: str, message: str):
        super().__init__(message)
        self.code, self.message = code, message


# --- Results ------------------------------------------------------------------

class ResultCache:
    """Finished results by request hash: a small in-memory LRU, backed by a
    directory when one is given (shared by every instance, survives restarts)."""

    def __init__(self, size: int = 64, directory: str | None = None):
        self.size = size
        self.directory = Path(directory) if directory else None
        if self.directory:
            try:
                self.directory.mkdir(parents=True, exist_ok=True)
            except OSError:
                log.warning("Results folder %s is not available (bucket not mounted?); keeping results "
                            "in memory", self.directory)
                self.directory = None
        self._data: OrderedDict[str, dict[str, Any]] = OrderedDict()
        self._lock = threading.Lock()

    def get(self, key: str) -> dict[str, Any] | None:
        with self._lock:
            if key in self._data:
                self._data.move_to_end(key)
                return self._data[key]
        if self.directory:
            try:
                value = json.loads((self.directory / f"{key}.json").read_text(encoding="utf-8"))
            except FileNotFoundError:
                return None
            except (OSError, ValueError):
                log.warning("Could not read cached result %s", key)
                return None
            self._remember(key, value)
            return value
        return None

    def put(self, key: str, value: dict[str, Any]) -> None:
        self._remember(key, value)
        if self.directory:
            try:
                tmp = self.directory / f"{key}.{os.getpid()}.tmp"
                tmp.write_text(json.dumps(value, separators=(",", ":")), encoding="utf-8")
                os.replace(tmp, self.directory / f"{key}.json")
            except OSError:
                log.exception("Could not store result %s", key)

    def _remember(self, key: str, value: dict[str, Any]) -> None:
        with self._lock:
            self._data[key] = value
            self._data.move_to_end(key)
            while len(self._data) > self.size:
                self._data.popitem(last=False)


# --- Running one estimation -----------------------------------------------------

class Executor(Protocol):
    """Runs one estimation: (R, S) for the linear model, (R, W, G, S) for the state-dependent one."""
    def __call__(self, inputs: RunInputs, progress: ProgressFn, cancel: threading.Event,
                 max_seconds: float) -> tuple[np.ndarray, ...]: ...


def _child(inputs: RunInputs, lib_path: str | None, out: "mp.Queue") -> None:
    """Child process entry: run the C library, report progress and result. A
    transition variable selects the state-dependent model."""
    i = inputs
    try:
        from .native import BLPLibrary  # imported here so the parent never loads the C library

        last = [0.0]

        def progress(g: int, total: int) -> None:
            now = time.monotonic()
            if now - last[0] >= 0.25 or g == total:
                last[0] = now
                out.put(("progress", g, total))

        lib = BLPLibrary(lib_path)
        if i.transition is None:
            outputs = lib.run(i.endog, i.shock, i.bx, i.sign_restr, i.settings, i.dummies, i.dummy_eq,
                              progress=progress)
        else:
            outputs = lib.run_regimes(i.endog, i.shock, i.transition, i.bx, i.sign_restr, i.settings, i.dummies,
                                      i.dummy_eq, progress=progress)
        out.put(("result", outputs))
    except Exception as exc:  # reported to the user as a failed run
        out.put(("error", f"{type(exc).__name__}: {exc}"))


# Shown when a run reaches the time limit (max_seconds)
TIME_LIMIT_MESSAGE = "The estimation took too long and was stopped. Try a shorter horizon or fewer variables."

# Draws between the first progress report and the first projection of the run's length
# (past the burn-in), and how far over the limit a projection must be to stop the run
# early. Early draws can be slower than the rest, so only a run that is clearly too
# large is stopped early; any other runs until it finishes or reaches the limit.
EARLY_STOP_AFTER_DRAWS = 60
EARLY_STOP_TIMES_THE_LIMIT = 2.0


class ProcessExecutor:
    """Runs the C library in a fresh child process."""

    def __init__(self, lib_path: str | None):
        self.lib_path = lib_path

    def __call__(self, inputs: RunInputs, progress: ProgressFn, cancel: threading.Event,
                 max_seconds: float) -> tuple[np.ndarray, ...]:
        ctx = mp.get_context("spawn")
        out: mp.Queue = ctx.Queue()
        proc = ctx.Process(target=_child, args=(inputs, self.lib_path, out), daemon=True)
        started = time.monotonic()
        first: tuple[float, int] | None = None  # time and draw of the first progress report
        try:
            proc.start()
            while True:
                if cancel.is_set():
                    raise RunFailure("cancelled", "The estimation was cancelled.")
                try:
                    msg = out.get(timeout=1.0)
                except queue.Empty:
                    if time.monotonic() - started > max_seconds:
                        raise RunFailure("timeout", TIME_LIMIT_MESSAGE)
                    if not proc.is_alive():
                        # The compiled code stops the process on a numerical failure, e.g.
                        # a square root of a negative variance when regressors are collinear.
                        raise RunFailure("failed", "The estimation stopped part-way. This usually means some series "
                                                   "move together exactly (for example a shock built from lags of a "
                                                   "response) or the sign restrictions are too tight.")
                    continue
                if msg[0] == "progress":
                    progress(msg[1], msg[2])
                    # Draws take about the same time each, so the pace between two
                    # reports gives the total: stop a run that cannot finish in time
                    # now, not at the limit.
                    now, draw, total = time.monotonic(), msg[1], msg[2]
                    if now - started > max_seconds:
                        raise RunFailure("timeout", TIME_LIMIT_MESSAGE)
                    if first is None:
                        first = (now, draw)
                    elif draw - first[1] >= EARLY_STOP_AFTER_DRAWS:
                        projected = (now - started) + (now - first[0]) / (draw - first[1]) * (total - draw)
                        if projected > EARLY_STOP_TIMES_THE_LIMIT * max_seconds:
                            raise RunFailure("timeout", "At its current pace this estimation would take about "
                                             f"{max(1, round(projected / 60))} minutes; the web tool allows "
                                             f"{max(1, round(max_seconds / 60))}. Try a shorter horizon, fewer "
                                             "variables or lags, or (state-dependent model) an imposed threshold.")
                elif msg[0] == "result":
                    return msg[1]
                else:
                    log.error("Estimation failed: %s", msg[1])  # details for the operator, not the user
                    raise RunFailure("failed", "The estimation failed. Check the data and options and try again.")
        finally:
            if proc.is_alive():
                proc.terminate()
                proc.join(timeout=5)


# --- Scheduling -----------------------------------------------------------------

class _Job:
    def __init__(self, key: str, inputs: RunInputs):
        self.key, self.inputs = key, inputs
        self.state = "queued"           # queued -> running -> done
        self.subscribers: set[queue.Queue] = set()
        self.clients: dict[queue.Queue, str] = {}  # who each subscriber is (browser run id; "" = unknown)
        self.started = 0.0
        self.fraction = 0.0
        self.last_progress: Event | None = None
        self.cancel = threading.Event()


def _line(obj: Event) -> str:
    return json.dumps(obj, separators=(",", ":")) + "\n"


def _minutes(seconds: float) -> str:
    m = max(1, round(seconds / 60))
    return "about a minute" if m == 1 else f"about {m} minutes"


class Scheduler:
    """First-come-first-served queue in front of `slots` concurrent runs, with
    identical requests sharing one run (see the module docstring)."""

    def __init__(self, slots: int, cache: ResultCache, executor: Executor, *, max_run_seconds: float,
                 queue_wait: float, usage: UsageBudget | None = None, typical_run_seconds: float = 90.0,
                 poll: float = 2.0, clock: Callable[[], float] = time.monotonic):
        self.slots = max(1, slots)
        self.cache, self.executor, self.usage = cache, executor, usage
        self.max_run_seconds, self.queue_wait, self.poll = max_run_seconds, queue_wait, poll
        self.typical = typical_run_seconds  # updated from finished runs
        self.clock = clock
        self._cond = threading.Condition()
        self._queue: deque[_Job] = deque()
        self._jobs: dict[str, _Job] = {}    # queued or running, by key
        self._running: set[_Job] = set()
        self._workers_started = False

    # Workers start on the first request, so apps that never run (tests,
    # health checks) don't keep idle threads.
    def _ensure_workers(self) -> None:
        if not self._workers_started:
            self._workers_started = True
            for i in range(self.slots):
                threading.Thread(target=self._worker, name=f"blp-run-{i}", daemon=True).start()

    # -- waiting-time estimate (call with the lock held) --
    def _remaining(self, job: _Job, now: float) -> float:
        elapsed = now - job.started
        if job.fraction >= 0.05:
            return max(0.0, elapsed / job.fraction - elapsed)
        return max(self.typical - elapsed, 0.1 * self.typical)

    def _wait_for(self, ahead: int) -> float:
        """Estimated seconds until a job with `ahead` queued jobs in front starts."""
        now = self.clock()
        free = [self._remaining(j, now) for j in self._running] + [0.0] * (self.slots - len(self._running))
        heapq.heapify(free)
        for _ in range(ahead):
            heapq.heappush(free, heapq.heappop(free) + self.typical)
        return free[0]

    def _queue_status(self, job: _Job) -> Event:
        ahead = self._queue.index(job)
        return {"type": "queued", "position": ahead + 1, "wait_seconds": round(self._wait_for(ahead))}

    def snapshot(self) -> dict[str, Any]:
        """Queue state for /api/health."""
        with self._cond:
            return {"slots": self.slots, "running": len(self._running), "queued": len(self._queue),
                    "typical_seconds": round(self.typical)}

    # -- request side --
    def stream(self, inputs: RunInputs, client: str = "") -> Iterator[str]:
        """NDJSON lines for one request: queued/started/progress/heartbeat,
        then a final result or error line. `client` identifies the browser
        run (resubmits after a dropped connection reuse it), so joining a job
        only counts as shared when someone else is waiting for it too."""
        key = inputs.cache_key()
        cached = self.cache.get(key)
        if cached is not None:
            yield _line({"type": "result", "cached": True, "result": cached})
            return

        sub: queue.Queue = queue.Queue()
        status: Event | None = None
        too_long: float | None = None
        with self._cond:  # never yield while holding the lock
            job = self._jobs.get(key)
            shared = job is not None and any(not client or c != client for c in job.clients.values())
            if job is None:
                wait = self._wait_for(len(self._queue))
                if wait > self.queue_wait:
                    too_long = wait
                else:
                    job = _Job(key, inputs)
                    self._jobs[key] = job
                    self._queue.append(job)
                    self._ensure_workers()
                    self._cond.notify()
            if job is not None:
                job.subscribers.add(sub)
                job.clients[sub] = client
                if job.state == "running":
                    sub.put({"type": "started"})
                    if job.last_progress:
                        sub.put(job.last_progress)
                elif len(self._running) >= self.slots:
                    # Only report a queue when the job really waits: with a free
                    # slot a worker picks it up at once and "started" follows.
                    status = self._queue_status(job)
        if job is None:
            yield _line({"type": "error", "code": "busy", "wait_seconds": round(too_long or 0),
                         "message": f"The server is busy: the wait is {_minutes(too_long or 0)}. "
                                    "Please try again later."})
            return

        try:
            if status is not None:
                yield _line(status)
            arrived = last_sent = self.clock()
            while True:
                try:
                    event = sub.get(timeout=self.poll)
                except queue.Empty:
                    with self._cond:
                        status = self._queue_status(job) if job.state == "queued" else None
                    now = self.clock()
                    if status is not None:
                        if now - arrived > self.queue_wait:
                            yield _line({"type": "error", "code": "busy",
                                         "message": "The server is busier than expected. Please try again later."})
                            return
                        yield _line(status)
                        last_sent = now
                    elif now - last_sent > 10:
                        yield _line({"type": "heartbeat"})
                        last_sent = now
                    continue
                if event is None:
                    return
                if event["type"] == "started":
                    event = {**event, "shared": shared}
                yield _line(event)
                last_sent = self.clock()
        finally:
            # Also runs when the client disconnects (the generator is closed):
            # a job nobody is waiting for leaves the queue or is stopped.
            with self._cond:
                job.subscribers.discard(sub)
                job.clients.pop(sub, None)
                if not job.subscribers and job.state != "done":
                    if job.state == "queued":
                        self._queue.remove(job)
                        self._jobs.pop(job.key, None)
                    else:
                        job.cancel.set()

    # -- worker side --
    def _publish(self, job: _Job, event: Event | None) -> None:
        with self._cond:
            for sub in job.subscribers:
                sub.put(event)

    def _finish(self, job: _Job, event: Event) -> None:
        with self._cond:
            job.state = "done"
            self._running.discard(job)
            self._jobs.pop(job.key, None)
            for sub in job.subscribers:
                sub.put(event)
                sub.put(None)

    def _worker(self) -> None:
        while True:
            with self._cond:
                while not self._queue:
                    self._cond.wait()
                job = self._queue.popleft()
                job.state, job.started = "running", self.clock()
                self._running.add(job)
            try:
                self._run(job)
            except Exception:  # never let a worker thread die
                log.exception("Unexpected error in run %s", job.key)
                self._finish(job, {"type": "error", "code": "failed",
                                   "message": "The estimation failed. Please try again."})

    def _run(self, job: _Job) -> None:
        if job.cancel.is_set():  # everyone left just as it was picked up
            self._finish(job, {"type": "error", "code": "cancelled", "message": "The estimation was cancelled."})
            return
        # Another instance may have finished the same request while this one waited.
        cached = self.cache.get(job.key)
        if cached is not None:
            self._finish(job, {"type": "result", "cached": True, "result": cached})
            return
        if self.usage is not None and (reason := self.usage.check()):
            self._finish(job, {"type": "error", "code": "budget", "message": reason})
            return

        self._publish(job, {"type": "started"})

        def progress(g: int, total: int) -> None:
            event = {"type": "progress", "draw": g, "total": total, "fraction": round(g / total, 4)}
            with self._cond:
                job.fraction, job.last_progress = g / total, event
            self._publish(job, event)

        started = self.clock()
        try:
            outputs = self.executor(job.inputs, progress, job.cancel, self.max_run_seconds)
        except RunFailure as exc:
            if exc.code == "cancelled":
                log.info("Run %s stopped after %.0f s: nobody is waiting for it", job.key[:12],
                         self.clock() - started)
            self._finish(job, {"type": "error", "code": exc.code, "message": exc.message})
            return
        finally:
            if self.usage is not None:
                self.usage.record(self.clock() - started)
        seconds = self.clock() - started
        self.typical = 0.7 * self.typical + 0.3 * seconds
        result = build_result(job.inputs, outputs, seconds)
        self.cache.put(job.key, result)
        self._finish(job, {"type": "result", "cached": False, "result": result})
