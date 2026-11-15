"""Flask API for the Bayesian Local Projections web tool."""

from __future__ import annotations

import logging

from flask import Flask, Response, jsonify, request, stream_with_context
from flask_cors import CORS

from .config import Config
from .dataset import DatasetError, assemble
from .env import load_env_files
from .fred import FredClient, FredError
from .periods import PeriodError
from .ratelimit import RateLimiter
from .run_request import RequestError, parse_run_request
from .runner import ResultCache, RunSlots, stream_run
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
    slots = RunSlots(config.run_slots)
    cache = ResultCache()
    limiter = RateLimiter(config.runs_per_hour)
    usage = UsageBudget(config.run_seconds_per_day, config.run_seconds_per_month, config.usage_file)

    def client_id() -> str:
        # Cloud Run's front end appends the caller's address to X-Forwarded-For.
        forwarded = request.headers.get("X-Forwarded-For", "")
        return forwarded.split(",")[0].strip() if forwarded else (request.remote_addr or "unknown")

    @app.errorhandler(413)
    def too_large(_):
        return jsonify(error="The request is too large."), 413

    @app.get("/api/health")
    def health():
        return jsonify(status="ok", env=config.env, version=config.version, fred=bool(config.fred_api_key),
                       usage=usage.snapshot())

    @app.get("/api/fred/series")
    def fred_series():
        series_id = (request.args.get("id") or "").strip().upper()
        if not series_id or len(series_id) > 40:
            return jsonify(error="Enter a FRED series ID."), 400
        try:
            return jsonify(fred.series_info(series_id))
        except FredError as exc:
            return jsonify(error=str(exc)), exc.status

    @app.post("/api/dataset")
    def dataset():
        payload = request.get_json(silent=True)
        if not isinstance(payload, dict):
            return jsonify(error="Request body must be JSON."), 400
        try:
            return jsonify(assemble(payload, fred.observations))
        except (DatasetError, PeriodError) as exc:
            return jsonify(error=str(exc)), 400
        except FredError as exc:
            return jsonify(error=str(exc)), exc.status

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
            return jsonify(error=reason), 503
        body = stream_run(inputs, slots=slots, cache=cache, lib_path=config.lib_path,
                          max_seconds=config.max_run_seconds, queue_wait=config.queue_wait_seconds,
                          usage=usage)
        return Response(stream_with_context(body), mimetype="application/x-ndjson",
                        headers={"Cache-Control": "no-cache", "X-Accel-Buffering": "no"})

    return app
