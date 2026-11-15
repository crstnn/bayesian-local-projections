"""Series transformations, with the same codes and labels as bnfiltering.com
(take_log, p_code, d_code) so users of both tools see the same choices."""

from __future__ import annotations

from dataclasses import dataclass

import numpy as np

D_CODES = {"nd": 0, "d1": 1, "d4": 4, "d12": 12}
P_CODES = {"np": 1.0, "p1": 100.0, "p4": 400.0, "p12": 1200.0}


class TransformError(ValueError):
    pass


@dataclass(frozen=True)
class Transform:
    take_log: bool = False
    p_code: str = "np"
    d_code: str = "nd"

    @classmethod
    def parse(cls, raw: dict | None) -> "Transform":
        raw = raw or {}
        if not isinstance(raw, dict):
            raise TransformError("transform must be an object with take_log, p_code and d_code.")
        t = cls(
            take_log=bool(raw.get("take_log", False)),
            p_code=str(raw.get("p_code", "np")),
            d_code=str(raw.get("d_code", "nd")),
        )
        if t.p_code not in P_CODES:
            raise TransformError(f"Unknown scaling code {t.p_code!r}.")
        if t.d_code not in D_CODES:
            raise TransformError(f"Unknown differencing code {t.d_code!r}.")
        return t

    @property
    def is_identity(self) -> bool:
        return not self.take_log and self.p_code == "np" and self.d_code == "nd"

    def apply(self, values: np.ndarray) -> np.ndarray:
        """Log (optional), then difference, then scale. Leading observations
        lost to differencing become NaN so the dates stay aligned."""
        y = np.asarray(values, dtype=float).copy()
        if self.take_log:
            with np.errstate(invalid="ignore", divide="ignore"):
                if np.any(y[np.isfinite(y)] <= 0):
                    raise TransformError("Cannot take logs of zero or negative values.")
                y = np.log(y)
        lag = D_CODES[self.d_code]
        if lag:
            out = np.full_like(y, np.nan)
            out[lag:] = y[lag:] - y[:-lag]
            y = out
        return y * P_CODES[self.p_code]
