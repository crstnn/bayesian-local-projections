"""Minimal HTTP/2 client for the end-to-end checks: cleartext to a local
gunicorn (tests/test_http2.py) or TLS to Cloud Run (scripts/check_live.py).
One connection, several streams, and stream resets, which is what a browser
does when a tab closes."""

from __future__ import annotations

import json
import socket
import ssl
import time

import h2.config
import h2.connection
import h2.errors
import h2.events


class H2Client:
    def __init__(self, host: str, port: int, tls: bool = False, timeout: float = 60):
        self.host = host
        sock = socket.create_connection((host, port), timeout=timeout)
        if tls:
            ctx = ssl.create_default_context()
            ctx.set_alpn_protocols(["h2"])
            sock = ctx.wrap_socket(sock, server_hostname=host)
            if sock.selected_alpn_protocol() != "h2":
                raise ConnectionError(f"{host} did not negotiate HTTP/2")
        self.sock, self.scheme = sock, "https" if tls else "http"
        self.conn = h2.connection.H2Connection(h2.config.H2Configuration(client_side=True))
        self.conn.initiate_connection()
        self.sock.sendall(self.conn.data_to_send())
        self.data: dict[int, bytes] = {}
        self.status: dict[int, int] = {}
        self.ended: set[int] = set()

    def request(self, method: str, path: str, body: bytes = b"") -> int:
        """Opens a stream; returns its id."""
        sid = self.conn.get_next_available_stream_id()
        headers = [(":method", method), (":path", path), (":scheme", self.scheme), (":authority", self.host)]
        if body:
            headers += [("content-type", "application/json"), ("content-length", str(len(body)))]
        self.conn.send_headers(sid, headers, end_stream=not body)
        if body:
            self.conn.send_data(sid, body, end_stream=True)
        self.sock.sendall(self.conn.data_to_send())
        self.data[sid] = b""
        return sid

    def pump_until(self, cond, timeout: float = 60) -> None:
        """Reads frames until cond() is true; TimeoutError after `timeout` s."""
        deadline = time.monotonic() + timeout
        while not cond():
            if time.monotonic() > deadline:
                raise TimeoutError(f"waited {timeout} s")
            for event in self.conn.receive_data(self.sock.recv(65536)):
                if isinstance(event, h2.events.ResponseReceived):
                    self.status[event.stream_id] = int(dict(event.headers)[b":status"])
                elif isinstance(event, h2.events.DataReceived):
                    self.data[event.stream_id] = self.data.get(event.stream_id, b"") + event.data
                    self.conn.acknowledge_received_data(event.flow_controlled_length, event.stream_id)
                elif isinstance(event, (h2.events.StreamEnded, h2.events.StreamReset)):
                    self.ended.add(event.stream_id)
            self.sock.sendall(self.conn.data_to_send())

    def get_json(self, path: str, timeout: float = 20) -> tuple[int, dict]:
        """A whole GET on its own stream: (status, parsed body)."""
        sid = self.request("GET", path)
        self.pump_until(lambda: sid in self.ended, timeout=timeout)
        return self.status.get(sid, 0), json.loads(self.data[sid] or b"{}")

    def reset(self, sid: int) -> None:
        """Cancels a stream, as a browser does when the tab closes."""
        self.conn.reset_stream(sid, error_code=h2.errors.ErrorCodes.CANCEL)
        self.sock.sendall(self.conn.data_to_send())
