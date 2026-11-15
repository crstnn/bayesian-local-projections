"""Run estimations in isolated child processes and stream progress.

Each run gets a fresh process (spawn): the generated C keeps global state and
aborts the process on a runtime check failure, so isolation keeps the web
server healthy and makes every run reproducible from the fixed seed. Progress
from the C callback reaches the request thread through a queue and is streamed
to the browser as NDJSON lines.
"""

from __future__ import annotations

import json
import logging
import multiprocessing as mp
import queue
import threading
import time
from collections import OrderedDict
from typing import Any, Iterator

from .run_request import RunInputs
from .results import build_result
from .usage import UsageBudget

log = logging.getLogger(__name__)


class RunSlots:
    """Limits concurrent estimations (one per vCPU by default)."""

    def __init__(self, slots: int):
        self._sem = threading.BoundedSemaphore(max(1, slots))

    def acquire(self, timeout: float) -> bool:
        return self._sem.acquire(timeout=timeout)

    def release(self) -> None:
        self._sem.release()


class ResultCache:
    """Small in-memory LRU cache of finished results, keyed by request hash."""

    def __init__(self, size: int = 64):
        self.size = size
        self._data: OrderedDict[str, dict[str, Any]] = OrderedDict()
        self._lock = threading.Lock()

    def get(self, key: str) -> dict[str, Any] | None:
        with self._lock:
            if key in self._data:
                self._data.move_to_end(key)
                return self._data[key]
        return None

    def put(self, key: str, value: dict[str, Any]) -> None:
        with self._lock:
            self._data[key] = value
            self._data.move_to_end(key)
            while len(self._data) > self.size:
                self._data.popitem(last=False)


def _child(endog, shock, bx, sign_restr, settings, lib_path, out: "mp.Queue") -> None:
    """Child process entry: run the C library, report progress and result."""
    try:
        from .native import BLPLibrary  # imported here so the parent never loads the C library

        last = [0.0]

        def progress(g: int, total: int) -> None:
            now = time.monotonic()
            if now - last[0] >= 0.25 or g == total:
                last[0] = now
                out.put(("progress", g, total))

        lib = BLPLibrary(lib_path)
        R, S = lib.run(endog, shock, bx, sign_restr, settings, progress=progress)
        out.put(("result", R, S))
    except Exception as exc:  # reported to the user as a failed run
        out.put(("error", f"{type(exc).__name__}: {exc}"))


def _line(obj: dict[str, Any]) -> str:
    return json.dumps(obj, separators=(",", ":")) + "\n"


def stream_run(inputs: RunInputs, *, slots: RunSlots, cache: ResultCache, lib_path: str | None,
               max_seconds: float, queue_wait: float, usage: UsageBudget | None = None) -> Iterator[str]:
    """Generator of NDJSON lines: queued/started/progress/heartbeat, then a
    final result or error line."""
    key = inputs.cache_key()
    cached = cache.get(key)
    if cached is not None:
        yield _line({"type": "result", "cached": True, "result": cached})
        return

    waited = 0.0
    while not slots.acquire(timeout=2.0):
        waited += 2.0
        if waited >= queue_wait:
            yield _line({"type": "error", "code": "busy",
                         "message": "The server is busy with other estimations. Please try again in a minute."})
            return
        yield _line({"type": "queued"})

    if usage is not None and (reason := usage.check()):  # re-checked: budget may be used up while queued
        slots.release()
        yield _line({"type": "error", "code": "budget", "message": reason})
        return

    ctx = mp.get_context("spawn")
    out: mp.Queue = ctx.Queue()
    proc = ctx.Process(target=_child, args=(inputs.endog, inputs.shock, inputs.bx, inputs.sign_restr,
                                            inputs.settings, lib_path, out), daemon=True)
    started = time.monotonic()
    last_sent = started
    try:
        proc.start()
        yield _line({"type": "started"})
        while True:
            try:
                msg = out.get(timeout=1.0)
            except queue.Empty:
                now = time.monotonic()
                if now - started > max_seconds:
                    yield _line({"type": "error", "code": "timeout",
                                 "message": "The estimation took too long and was stopped. Try a shorter "
                                            "horizon or fewer variables."})
                    return
                if not proc.is_alive():
                    yield _line({"type": "error", "code": "failed",
                                 "message": "The estimation stopped unexpectedly. Check the data and options "
                                            "(e.g. sign restrictions that are too tight) and try again."})
                    return
                if now - last_sent > 10:
                    last_sent = now
                    yield _line({"type": "heartbeat"})
                continue

            kind = msg[0]
            if kind == "progress":
                last_sent = time.monotonic()
                yield _line({"type": "progress", "draw": msg[1], "total": msg[2],
                             "fraction": round(msg[1] / msg[2], 4)})
            elif kind == "result":
                result = build_result(inputs, msg[1], msg[2], time.monotonic() - started)
                cache.put(key, result)
                yield _line({"type": "result", "cached": False, "result": result})
                return
            else:
                log.error("Estimation failed: %s", msg[1])  # details for the operator, not the user
                yield _line({"type": "error", "code": "failed",
                             "message": "The estimation failed. Check the data and options and try again."})
                return
    finally:
        # Also runs when the client disconnects (the generator is closed).
        if proc.is_alive():
            proc.terminate()
            proc.join(timeout=5)
        slots.release()
        if usage is not None:
            usage.record(time.monotonic() - started)
