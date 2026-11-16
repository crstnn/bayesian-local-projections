"""Validate a run request and convert it into the inputs of the MATLAB Coder
entry point. Everything the generated code would reject (it calls error(),
which can abort a standalone process) is checked here first."""

from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass
from typing import Any

import numpy as np

from .options import MAX_CONTROLS, MAX_OBSERVATIONS, MAX_RESPONSES, ModelOptions, OptionsError, min_observations, parse_options, \
    settings_vector


class RequestError(ValueError):
    """User-facing validation error."""


@dataclass
class RunInputs:
    options: ModelOptions
    endog: np.ndarray       # T x N, proxied variable first when options.proxied
    shock: np.ndarray       # T
    bx: np.ndarray          # T x nbx
    sign_restr: np.ndarray  # N
    settings: list[float]
    response_names: list[str]
    response_units: list[str]
    shock_name: str
    control_names: list[str]
    periods: list[str]

    def cache_key(self) -> str:
        h = hashlib.sha256()
        for arr in (self.endog, self.shock, self.bx, self.sign_restr, np.asarray(self.settings)):
            h.update(np.ascontiguousarray(arr, dtype=float).tobytes())
            h.update(str(arr.shape).encode())
        h.update(json.dumps([self.response_names, self.response_units, self.shock_name,
                             self.control_names, self.periods]).encode())
        return h.hexdigest()


def parse_run_request(payload: Any) -> RunInputs:
    if not isinstance(payload, dict):
        raise RequestError("Request body must be a JSON object.")
    options_raw = payload.get("options") or {}
    if not isinstance(options_raw, dict):
        raise RequestError("Options must be a JSON object.")
    try:
        options = parse_options({**options_raw, "frequency": payload.get("frequency", "q")})
    except OptionsError as exc:
        raise RequestError(str(exc)) from None

    shock_raw = payload.get("shock") or {}
    responses_raw = payload.get("responses") or []
    controls_raw = payload.get("controls") or []
    if not isinstance(responses_raw, list) or not 1 <= len(responses_raw) <= MAX_RESPONSES:
        raise RequestError(f"Select between one and {MAX_RESPONSES} response variables.")
    if not isinstance(controls_raw, list) or len(controls_raw) > MAX_CONTROLS:
        raise RequestError(f"Select at most {MAX_CONTROLS} block exogenous controls.")
    # Each series is an object with its values (and optionally a name, units and impact sign).
    if not all(isinstance(s, dict) for s in [shock_raw, *responses_raw, *controls_raw]):
        raise RequestError("Each series must be a JSON object with its 'values'.")

    shock = _vector(shock_raw.get("values"), "shock series")
    T = shock.size
    if T > MAX_OBSERVATIONS:
        raise RequestError(f"The sample has {T} observations; the web tool allows at most {MAX_OBSERVATIONS}.")
    responses = [_vector(r.get("values"), _name(r, f"response {i + 1}"), T) for i, r in enumerate(responses_raw)]
    controls = [_vector(c.get("values"), _name(c, f"control {i + 1}"), T) for i, c in enumerate(controls_raw)]

    signs = []
    for r in responses_raw:
        s = r.get("impact_sign", 0)
        if s not in (-1, 0, 1):
            raise RequestError("Impact sign restrictions must be +1, -1 or 0.")
        signs.append(s)

    proxied_index = payload.get("proxied_index", 0 if options.proxied else None)
    order = list(range(len(responses)))
    if options.proxied:
        if not isinstance(proxied_index, int) or not 0 <= proxied_index < len(responses):
            raise RequestError("Choose which response variable the shock series proxies for.")
        order.remove(proxied_index)
        order.insert(0, proxied_index)  # the code treats the first response as the proxied one

    need = min_observations(options, len(responses), len(controls))
    if T < need:
        raise RequestError(f"The sample has {T} observations; these settings need at least {need}. "
                           "Use a longer sample, a shorter horizon or fewer lags/variables.")
    if any(np.max(np.abs(x)) > 1e100 for x in [shock, *responses, *controls]):
        raise RequestError("Some values are too large to estimate with. Rescale the series (e.g. to billions).")
    if np.ptp(shock) == 0:
        raise RequestError("The shock series is constant.")
    if options.sign_asymmetry and (np.sum(shock > 0) < 10 or np.sum(shock < 0) < 10):
        raise RequestError("Sign asymmetry needs at least 10 positive and 10 negative shock observations.")
    for i, r in enumerate(responses):
        if np.ptp(r) == 0:
            raise RequestError(f"'{_name(responses_raw[i], 'response')}' is constant.")

    endog = np.column_stack([responses[i] for i in order])
    bx = np.column_stack(controls) if controls else np.zeros((T, 0))
    periods = payload.get("periods") or []
    if not isinstance(periods, list):
        raise RequestError("The dates must be a list.")
    if periods and len(periods) != T:
        raise RequestError("The number of dates does not match the number of observations.")

    return RunInputs(
        options=options,
        endog=endog,
        shock=shock,
        bx=bx,
        sign_restr=np.array([signs[i] for i in order], dtype=float),
        settings=settings_vector(options),
        response_names=[_name(responses_raw[i], f"response {i + 1}") for i in order],
        response_units=[str(responses_raw[i].get("units") or "")[:40] for i in order],
        shock_name=_name(shock_raw, "shock"),
        control_names=[_name(c, f"control {i + 1}") for i, c in enumerate(controls_raw)],
        periods=[str(p) for p in periods],
    )


def _name(raw: dict, default: str) -> str:
    return str(raw.get("name") or default).strip()[:60] or default


def _vector(values: Any, what: str, length: int | None = None) -> np.ndarray:
    if not isinstance(values, list) or not values:
        raise RequestError(f"No values supplied for the {what}.")
    try:
        arr = np.array(values, dtype=float)
    except (TypeError, ValueError):
        raise RequestError(f"The {what} contains non-numeric values.") from None
    if arr.ndim != 1 or not np.all(np.isfinite(arr)):
        raise RequestError(f"The {what} must be a list of finite numbers without gaps.")
    if length is not None and arr.size != length:
        raise RequestError(f"The {what} has {arr.size} observations but the shock series has {length}.")
    return arr
