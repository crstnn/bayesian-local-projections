"""Serve the Flask (WSGI) app over ASGI, for gunicorn's ASGI worker.

Why ASGI: Cloud Run only tells the container that a browser went away when
it talks HTTP/2 end to end (`--use-http2`). Gunicorn's ASGI worker serves each
HTTP/2 stream as its own task and keeps reading the connection, so a long
estimation stream neither blocks other requests on the same connection nor
misses the reset when the browser leaves. (Its threaded worker serves one
connection's streams one after another.)

The adapter reads the response one chunk at a time in a worker thread. When
the client disconnects, it stops reading and closes the response, which runs
the stream's cleanup: a run nobody is waiting for leaves the queue or is
stopped. Generic WSGI-to-ASGI adapters keep producing output into a buffer
after a disconnect, which would leave the run going.
"""

from __future__ import annotations

import asyncio
import io
import sys
from concurrent.futures import ThreadPoolExecutor
from typing import Any, Awaitable, Callable

Scope = dict[str, Any]
Message = dict[str, Any]
Receive = Callable[[], Awaitable[Message]]
Send = Callable[[Message], Awaitable[None]]

_DONE = object()


def _environ(scope: Scope, body: bytes) -> dict[str, Any]:
    server = scope.get("server") or ("localhost", 80)
    environ: dict[str, Any] = {
        "REQUEST_METHOD": scope["method"],
        "SCRIPT_NAME": scope.get("root_path", "").encode("utf8").decode("latin1"),
        "PATH_INFO": scope["path"].encode("utf8").decode("latin1"),
        "QUERY_STRING": scope.get("query_string", b"").decode("latin1"),
        "SERVER_NAME": str(server[0]),
        "SERVER_PORT": str(server[1] or 0),
        "SERVER_PROTOCOL": f"HTTP/{scope.get('http_version', '1.1')}",
        "wsgi.version": (1, 0),
        "wsgi.url_scheme": scope.get("scheme", "http"),
        "wsgi.input": io.BytesIO(body),
        "wsgi.errors": sys.stderr,
        "wsgi.multithread": True,
        "wsgi.multiprocess": False,
        "wsgi.run_once": False,
        "CONTENT_LENGTH": str(len(body)),
    }
    if scope.get("client"):
        environ["REMOTE_ADDR"], environ["REMOTE_PORT"] = scope["client"][0], str(scope["client"][1])
    for raw_name, raw_value in scope.get("headers", []):
        name, value = raw_name.decode("latin1").upper().replace("-", "_"), raw_value.decode("latin1")
        if name == "CONTENT_LENGTH":
            continue
        key = name if name == "CONTENT_TYPE" else f"HTTP_{name}"
        environ[key] = f"{environ[key]},{value}" if key in environ else value
    return environ


class WsgiToAsgi:
    def __init__(self, app: Callable, threads: int = 32, max_body: int = 8 * 1024 * 1024):
        self.app, self.max_body = app, max_body
        self.pool = ThreadPoolExecutor(max_workers=threads, thread_name_prefix="wsgi")

    async def __call__(self, scope: Scope, receive: Receive, send: Send) -> None:
        if scope["type"] == "lifespan":
            while True:
                message = await receive()
                if message["type"] == "lifespan.startup":
                    await send({"type": "lifespan.startup.complete"})
                elif message["type"] == "lifespan.shutdown":
                    await send({"type": "lifespan.shutdown.complete"})
                    return
        if scope["type"] != "http":
            return

        body = bytearray()
        while True:
            message = await receive()
            if message["type"] == "http.disconnect":
                return
            body += message.get("body", b"")
            if len(body) > self.max_body:
                await send({"type": "http.response.start", "status": 413,
                            "headers": [(b"content-type", b"text/plain")]})
                await send({"type": "http.response.body", "body": b"Request too large"})
                return
            if not message.get("more_body", False):
                break

        loop = asyncio.get_running_loop()
        started: dict[str, Any] = {}

        def start_response(status: str, headers: list[tuple[str, str]], exc_info: Any = None):
            started["status"] = int(status.split(" ", 1)[0])
            started["headers"] = [(k.lower().encode("latin1"), v.encode("latin1")) for k, v in headers]
            return lambda data: (_ for _ in ()).throw(RuntimeError("write() is not supported"))

        result = await loop.run_in_executor(self.pool, self.app, _environ(scope, bytes(body)), start_response)
        chunks = iter(result)
        gone = asyncio.Event()

        async def watch() -> None:
            while (await receive())["type"] != "http.disconnect":
                pass
            gone.set()

        watcher = loop.create_task(watch())
        try:
            first = await loop.run_in_executor(self.pool, next, chunks, _DONE)
            await send({"type": "http.response.start", "status": started["status"], "headers": started["headers"]})
            chunk = first
            while chunk is not _DONE and not gone.is_set():
                if chunk:
                    await send({"type": "http.response.body", "body": chunk, "more_body": True})
                chunk = await loop.run_in_executor(self.pool, next, chunks, _DONE)
            if not gone.is_set():
                await send({"type": "http.response.body", "body": b"", "more_body": False})
        except OSError:
            pass  # the client went away mid-send (gunicorn raises an OSError subclass)
        finally:
            watcher.cancel()
            close = getattr(result, "close", None)
            if close is not None:
                await loop.run_in_executor(self.pool, close)
