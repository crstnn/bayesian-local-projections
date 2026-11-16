"""Flask API for the Bayesian Local Projections web tool."""

from __future__ import annotations

import logging
import math
import re

from flask import Flask, Response, jsonify, request
from flask_cors import CORS

from .config import Config
from .env import load_env_files
from .fred import FredClient, FredError
from .periods import label
from .ratelimit import RateLimiter
from .run_request import RequestError, parse_run_request
from .runner import ProcessExecutor, ResultCache, Scheduler
from .usage import UsageBudget

MAX_BODY_BYTES = 5 * 1024 * 1024


def create_app(config: Config | None = None, fred: FredClient | None = None) -> Flask:
    """Build the app. Without an explicit config, settings come from the
    environment's .env files (see blp_api/env.py) and real env vars."""
    loaded = []
    if config is None:
        loaded = load_env_files()
        config = Config()
    app = Flask(__name__)
    app.logger.setLevel(logging.INFO)
    if loaded:
        app.logger.info("Config for %s from %s", config.env, ", ".join(p.name for p in loaded))
    if not config.fred_api_key:
        app.logger.warning("FRED_API_KEY is not set: FRED lookups will be unavailable (see server/.env.example).")
    app.config["MAX_CONTENT_LENGTH"] = MAX_BODY_BYTES
    CORS(app, resources={r"/api/*": {"origins": list(config.allowed_origins)}})

    fred = fred or FredClient(config.fred_api_key)
    limiter = RateLimiter(config.runs_per_hour)
    usage = UsageBudget(config.run_seconds_per_day, config.run_seconds_per_month, config.usage_dir)
    queue_wait = config.queue_wait_seconds
    if queue_wait + config.max_run_seconds + 30 > config.request_timeout_seconds:
        queue_wait = max(0, config.request_timeout_seconds - config.max_run_seconds - 30)
        app.logger.warning("QUEUE_WAIT_SECONDS lowered to %d so a queued run still finishes inside "
                           "REQUEST_TIMEOUT_SECONDS", queue_wait)
    scheduler = Scheduler(config.run_slots, ResultCache(directory=config.results_dir),
                          ProcessExecutor(config.lib_path), max_run_seconds=config.max_run_seconds,
                          queue_wait=queue_wait, usage=usage, typical_run_seconds=config.typical_run_seconds)
    app.extensions["blp_scheduler"] = scheduler
    app.extensions["blp_usage"] = usage

    def client_id() -> str:
        # Cloud Run's front end appends the caller's real address as the LAST
        # entry of X-Forwarded-For; earlier entries are whatever the caller sent,
        # so trusting them would let anyone dodge the rate limit.
        forwarded = request.headers.get("X-Forwarded-For", "")
        last = forwarded.split(",")[-1].strip() if forwarded else ""
        return last or request.remote_addr or "unknown"

    @app.errorhandler(413)
    def too_large(_):
        return jsonify(error="The request is too large."), 413

    # Every error from the API is JSON, like the rest of its answers
    @app.errorhandler(404)
    def not_found(_):
        return jsonify(error="There is nothing at this address."), 404

    @app.errorhandler(405)
    def method_not_allowed(exc):
        return jsonify(error="This address doesn't accept that method."), 405, {"Allow": ", ".join(exc.valid_methods)}

    @app.get("/api/health")
    def health():
        return jsonify(status="ok", env=config.env, version=config.version, fred=bool(config.fred_api_key),
                       usage=usage.snapshot(), runs=scheduler.snapshot())

    @app.get("/api/fred/observations")
    def fred_observations():
        """One FRED series averaged to the requested frequency. The browser
        keeps it and does transforms and alignment itself; the FRED key stays
        on the server."""
        series_id = (request.args.get("id") or "").strip().upper()
        frequency = request.args.get("freq", "q")
        if not series_id or len(series_id) > 40:
            return jsonify(error="Enter a FRED series ID."), 400
        if not re.fullmatch(r"[A-Z0-9_.]+", series_id):
            return jsonify(error="FRED series IDs contain only letters, digits, '_' and '.'."), 400
        if frequency not in ("q", "m"):
            return jsonify(error="Frequency must be 'q' or 'm'."), 400
        try:
            start, values, info = fred.observations(series_id, frequency)
        except FredError as exc:
            return jsonify(error=str(exc)), exc.status
        return jsonify(id=info["fred_id"], frequency=frequency, start=label(start, frequency),
                       values=[v if math.isfinite(v) else None for v in values.tolist()], info=info)

    @app.post("/api/run")
    def run():
        try:
            inputs = parse_run_request(request.get_json(silent=True))
        except RequestError as exc:
            return jsonify(error=str(exc)), 400
        allowed, retry_after = limiter.allow(client_id())
        if not allowed:
            resp = jsonify(error="Too many estimations from this address. Please try again later.")
            resp.headers["Retry-After"] = str(retry_after)
            return resp, 429
        if reason := usage.check():
            return jsonify(error=reason, code="budget"), 503
        # A random id per browser run (kept across resubmits), so a resubmitted
        # request that joins its own earlier one isn't reported as shared
        run_client = (request.headers.get("X-Run-Id") or "")[:64]
        body = scheduler.stream(inputs, run_client)
        # A plain generator, not stream_with_context: the stream needs nothing
        # from the request, and the ASGI adapter reads each chunk in a pool task
        # with its own context (Python 3.14 and later), where Flask's context can't be closed.
        return Response(body, mimetype="application/x-ndjson",
                        headers={"Cache-Control": "no-cache", "X-Accel-Buffering": "no"})

    return app
