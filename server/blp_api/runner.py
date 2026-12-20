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


# Seconds between progress reports sent from the child process (the last draw is always sent)
PROGRESS_INTERVAL_SECONDS = 0.25


def _child(inputs: RunInputs, lib_path: str | None, out: "mp.Queue") -> None:
    """Child process entry: run the C library, report progress and result. A
    transition variable selects the state-dependent model. Messages to the
    parent: ("progress", draw, total), ("result", outputs) or ("error", details)."""
    try:
        from .native import BLPLibrary  # imported here so the parent never loads the C library

        last_report = 0.0

        def report_progress(draw: int, total: int) -> None:
            nonlocal last_report
            now = time.monotonic()
            if now - last_report >= PROGRESS_INTERVAL_SECONDS or draw == total:
                last_report = now
                out.put(("progress", draw, total))

        library = BLPLibrary(lib_path)
        if inputs.transition is None:
            outputs = library.run(inputs.endog, inputs.shock, inputs.bx, inputs.sign_restr, inputs.settings,
                                  inputs.dummies, inputs.dummy_eq, progress=report_progress)
        else:
            outputs = library.run_regimes(inputs.endog, inputs.shock, inputs.transition, inputs.bx,
                                          inputs.sign_restr, inputs.settings, inputs.dummies, inputs.dummy_eq,
                                          progress=report_progress)
        out.put(("result", outputs))
    except Exception as error:  # reported to the user as a failed run
        out.put(("error", f"{type(error).__name__}: {error}"))


# What the user is told when a run ends without a result
TIME_LIMIT_MESSAGE = "The estimation took too long and was stopped. Try a shorter horizon or fewer variables."
CANCELLED_MESSAGE = "The estimation was cancelled."
# The compiled code stops the process on a numerical failure, e.g. a square
# root of a negative variance when regressors are collinear
STOPPED_PART_WAY_MESSAGE = ("The estimation stopped part-way. This usually means some series move together exactly "
                            "(for example a shock built from lags of a response) or the sign restrictions are too "
                            "tight.")
FAILED_MESSAGE = "The estimation failed. Check the data and options and try again."

# Draws between the first progress report and the first projection of the run's length
# (past the burn-in), and how far over the limit a projection must be to stop the run
# early. Early draws can be slower than the rest, so only a run that is clearly too
# large is stopped early; any other runs until it finishes or reaches the limit.
EARLY_STOP_AFTER_DRAWS = 60
EARLY_STOP_TIMES_THE_LIMIT = 2.0
# How long the parent waits for a message before checking the time limit and the child again
MESSAGE_WAIT_SECONDS = 1.0


def _about_minutes(seconds: float) -> int:
    return max(1, round(seconds / 60))


class _PaceCheck:
    """Stops a run early whose pace shows it would take far longer than the
    limit. Draws take about the same time each, so the time between two
    progress reports gives the run's length."""

    def __init__(self, started: float, max_seconds: float):
        self.started, self.max_seconds = started, max_seconds
        self.first_report: tuple[float, int] | None = None  # time and draw

    def check(self, now: float, draw: int, total: int) -> None:
        if now - self.started > self.max_seconds:
            raise RunFailure("timeout", TIME_LIMIT_MESSAGE)
        if self.first_report is None:
            self.first_report = (now, draw)
            return
        first_time, first_draw = self.first_report
        draws_timed = draw - first_draw
        if draws_timed < EARLY_STOP_AFTER_DRAWS:
            return
        seconds_per_draw = (now - first_time) / draws_timed
        projected_seconds = (now - self.started) + seconds_per_draw * (total - draw)
        if projected_seconds > EARLY_STOP_TIMES_THE_LIMIT * self.max_seconds:
            raise RunFailure("timeout", f"At its current pace this estimation would take about "
                             f"{_about_minutes(projected_seconds)} minutes; the web tool allows "
                             f"{_about_minutes(self.max_seconds)}. Try a shorter horizon, fewer variables or lags, "
                             "or (state-dependent model) an imposed threshold.")


class ProcessExecutor:
    """Runs the C library in a fresh child process."""

    def __init__(self, lib_path: str | None):
        self.lib_path = lib_path

    def __call__(self, inputs: RunInputs, progress: ProgressFn, cancel: threading.Event,
                 max_seconds: float) -> tuple[np.ndarray, ...]:
        context = mp.get_context("spawn")
        messages: mp.Queue = context.Queue()
        child = context.Process(target=_child, args=(inputs, self.lib_path, messages), daemon=True)
        started = time.monotonic()
        pace = _PaceCheck(started, max_seconds)
        try:
            child.start()
            while True:
                if cancel.is_set():
                    raise RunFailure("cancelled", CANCELLED_MESSAGE)
                try:
                    kind, *content = messages.get(timeout=MESSAGE_WAIT_SECONDS)
                except queue.Empty:
                    if time.monotonic() - started > max_seconds:
                        raise RunFailure("timeout", TIME_LIMIT_MESSAGE)
                    if not child.is_alive():
                        raise RunFailure("failed", STOPPED_PART_WAY_MESSAGE)
                    continue
                if kind == "progress":
                    draw, total = content
                    progress(draw, total)
                    pace.check(time.monotonic(), draw, total)
                elif kind == "result":
                    (outputs,) = content
                    return outputs
                else:
                    log.error("Estimation failed: %s", content[0])  # details for the operator, not the user
                    raise RunFailure("failed", FAILED_MESSAGE)
        finally:
            if child.is_alive():
                child.terminate()
                child.join(timeout=5)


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


def _ndjson_line(event: Event) -> str:
    return json.dumps(event, separators=(",", ":")) + "\n"


def _error_event(code: str, message: str, **details: Any) -> Event:
    return {"type": "error", "code": code, "message": message, **details}


def _result_event(result: dict[str, Any], cached: bool) -> Event:
    return {"type": "result", "cached": cached, "result": result}


def _wait_in_words(seconds: float) -> str:
    minutes = _about_minutes(seconds)
    return "about a minute" if minutes == 1 else f"about {minutes} minutes"


# Below this share of draws done, a run's remaining time is estimated from the typical run instead
MIN_FRACTION_FOR_PACE_ESTIMATE = 0.05
# A running job is never estimated to have less than this share of a typical run left
MIN_REMAINING_SHARE = 0.1
# A heartbeat keeps the connection open when nothing else was sent for this long
HEARTBEAT_SECONDS = 10
# Weight of the latest run in the running estimate of a typical run's length
LATEST_RUN_WEIGHT = 0.3


class Scheduler:
    """First-come-first-served queue in front of `slots` concurrent runs, with
    identical requests sharing one run (see the module docstring)."""

    def __init__(self, slots: int, cache: ResultCache, executor: Executor, *, max_run_seconds: float,
                 queue_wait: float, usage: UsageBudget | None = None, typical_run_seconds: float = 90.0,
                 poll: float = 2.0, clock: Callable[[], float] = time.monotonic):
        self.slots = max(1, slots)
        self.cache, self.executor, self.usage = cache, executor, usage
        self.max_run_seconds = max_run_seconds
        self.max_queue_wait_seconds = queue_wait  # a longer expected wait is refused as busy
        self.poll_seconds = poll                  # how often a waiting request checks its place in the queue
        self.typical_run_seconds = typical_run_seconds  # updated from finished runs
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
            for index in range(self.slots):
                threading.Thread(target=self._worker, name=f"blp-run-{index}", daemon=True).start()

    # -- waiting-time estimate (call with the lock held) --
    def _seconds_left(self, job: _Job, now: float) -> float:
        elapsed = now - job.started
        if job.fraction >= MIN_FRACTION_FOR_PACE_ESTIMATE:
            return max(0.0, elapsed / job.fraction - elapsed)
        return max(self.typical_run_seconds - elapsed, MIN_REMAINING_SHARE * self.typical_run_seconds)

    def _estimated_wait(self, jobs_ahead: int) -> float:
        """Estimated seconds until a job with `jobs_ahead` queued jobs in front starts.
        Each job ahead takes the slot that frees up first, for one typical run."""
        now = self.clock()
        idle_slots = self.slots - len(self._running)
        slot_free_in = [self._seconds_left(job, now) for job in self._running] + [0.0] * idle_slots
        heapq.heapify(slot_free_in)
        for _ in range(jobs_ahead):
            heapq.heappush(slot_free_in, heapq.heappop(slot_free_in) + self.typical_run_seconds)
        return slot_free_in[0]

    def _queue_event(self, job: _Job) -> Event:
        jobs_ahead = self._queue.index(job)
        return {"type": "queued", "position": jobs_ahead + 1, "wait_seconds": round(self._estimated_wait(jobs_ahead))}

    def snapshot(self) -> dict[str, Any]:
        """Queue state for /api/health."""
        with self._cond:
            return {"slots": self.slots, "running": len(self._running), "queued": len(self._queue),
                    "typical_seconds": round(self.typical_run_seconds)}

    # -- request side --
    def stream(self, inputs: RunInputs, run_id: str = "") -> Iterator[str]:
        """NDJSON lines for one request: queued/started/progress/heartbeat,
        then a final result or error line. `run_id` identifies the browser
        run (resubmits after a dropped connection reuse it), so joining a job
        only counts as shared when someone else is waiting for it too."""
        key = inputs.cache_key()
        cached = self.cache.get(key)
        if cached is not None:
            yield _ndjson_line(_result_event(cached, cached=True))
            return

        subscriber: queue.Queue = queue.Queue()
        with self._cond:  # never yield while holding the lock
            job, shared, queue_event, refused_wait = self._join_or_enqueue(key, inputs, subscriber, run_id)
        if job is None:
            busy_message = f"The server is busy: the wait is {_wait_in_words(refused_wait)}. Please try again later."
            yield _ndjson_line(_error_event("busy", busy_message, wait_seconds=round(refused_wait)))
            return

        try:
            if queue_event is not None:
                yield _ndjson_line(queue_event)
            arrived = last_sent = self.clock()
            while True:
                try:
                    event = subscriber.get(timeout=self.poll_seconds)
                except queue.Empty:
                    with self._cond:
                        queue_event = self._queue_event(job) if job.state == "queued" else None
                    now = self.clock()
                    if queue_event is not None:
                        if now - arrived > self.max_queue_wait_seconds:
                            yield _ndjson_line(_error_event(
                                "busy", "The server is busier than expected. Please try again later."))
                            return
                        yield _ndjson_line(queue_event)
                        last_sent = now
                    elif now - last_sent > HEARTBEAT_SECONDS:
                        yield _ndjson_line({"type": "heartbeat"})
                        last_sent = now
                    continue
                if event is None:  # the job finished: its last event was sent
                    return
                if event["type"] == "started":
                    event = {**event, "shared": shared}
                yield _ndjson_line(event)
                last_sent = self.clock()
        finally:
            # Also runs when the client disconnects (the generator is closed):
            # a job nobody is waiting for leaves the queue or is stopped.
            with self._cond:
                self._leave(job, subscriber)

    def _join_or_enqueue(self, key: str, inputs: RunInputs, subscriber: queue.Queue,
                         run_id: str) -> tuple[_Job | None, bool, Event | None, float]:
        """Join the job already queued or running for this request, or queue a
        new one (call with the lock held). Returns the job (None when the wait
        would be too long), whether someone else is waiting for it too, the
        queue event to send first (None when the job starts at once), and the
        refused wait in seconds."""
        job = self._jobs.get(key)
        if job is not None and job.cancel.is_set():
            # Being stopped because everyone left: a new request (such as the same browser
            # resubmitting after a dropped connection) gets a fresh run, not the stopped one
            job = None
        shared = job is not None and _has_other_client(job, run_id)
        if job is None:
            wait = self._estimated_wait(len(self._queue))
            if wait > self.max_queue_wait_seconds:
                return None, False, None, wait
            job = _Job(key, inputs)
            self._jobs[key] = job
            self._queue.append(job)
            self._ensure_workers()
            self._cond.notify()
        job.subscribers.add(subscriber)
        job.clients[subscriber] = run_id
        queue_event = None
        if job.state == "running":
            subscriber.put({"type": "started"})
            if job.last_progress:
                subscriber.put(job.last_progress)
        elif len(self._running) >= self.slots:
            # Only report a queue when the job really waits: with a free
            # slot a worker picks it up at once and "started" follows.
            queue_event = self._queue_event(job)
        return job, shared, queue_event, 0.0

    def _leave(self, job: _Job, subscriber: queue.Queue) -> None:
        """A request stops waiting for its job (call with the lock held)."""
        job.subscribers.discard(subscriber)
        job.clients.pop(subscriber, None)
        if job.subscribers or job.state == "done":
            return
        if job.state == "queued":
            self._queue.remove(job)
            self._jobs.pop(job.key, None)
        else:
            job.cancel.set()

    # -- worker side --
    def _publish(self, job: _Job, event: Event | None) -> None:
        with self._cond:
            for subscriber in job.subscribers:
                subscriber.put(event)

    def _finish(self, job: _Job, event: Event) -> None:
        with self._cond:
            job.state = "done"
            self._running.discard(job)
            if self._jobs.get(job.key) is job:  # a fresh run of the same request may have replaced it
                self._jobs.pop(job.key)
            for subscriber in job.subscribers:
                subscriber.put(event)
                subscriber.put(None)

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
                self._finish(job, _error_event("failed", "The estimation failed. Please try again."))

    def _run(self, job: _Job) -> None:
        if job.cancel.is_set():  # everyone left just as it was picked up
            self._finish(job, _error_event("cancelled", CANCELLED_MESSAGE))
            return
        # Another instance may have finished the same request while this one waited.
        cached = self.cache.get(job.key)
        if cached is not None:
            self._finish(job, _result_event(cached, cached=True))
            return
        if self.usage is not None and (reason := self.usage.check()):
            self._finish(job, _error_event("budget", reason))
            return

        self._publish(job, {"type": "started"})

        def progress(draw: int, total: int) -> None:
            event = {"type": "progress", "draw": draw, "total": total, "fraction": round(draw / total, 4)}
            with self._cond:
                job.fraction, job.last_progress = draw / total, event
            self._publish(job, event)

        started = self.clock()
        try:
            outputs = self.executor(job.inputs, progress, job.cancel, self.max_run_seconds)
        except RunFailure as failure:
            if failure.code == "cancelled":
                log.info("Run %s stopped after %.0f s: nobody is waiting for it", job.key[:12],
                         self.clock() - started)
            self._finish(job, _error_event(failure.code, failure.message))
            return
        finally:
            if self.usage is not None:
                self.usage.record(self.clock() - started)
        seconds = self.clock() - started
        self.typical_run_seconds = (1 - LATEST_RUN_WEIGHT) * self.typical_run_seconds + LATEST_RUN_WEIGHT * seconds
        result = build_result(job.inputs, outputs, seconds)
        self.cache.put(job.key, result)
        self._finish(job, _result_event(result, cached=False))


def _has_other_client(job: _Job, run_id: str) -> bool:
    """True if someone other than this browser run is already waiting for the job
    (a request without a run id counts as someone else)."""
    return any(not run_id or other != run_id for other in job.clients.values())
