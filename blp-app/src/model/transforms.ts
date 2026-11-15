import type { Transform } from '../types';

const LAGS: Record<Transform['d_code'], number> = { nd: 0, d1: 1, d4: 4, d12: 12 };
const SCALES: Record<Transform['p_code'], number> = { np: 1, p1: 100, p4: 400, p12: 1200 };

export const isIdentity = (t: Transform) => !t.take_log && t.p_code === 'np' && t.d_code === 'nd';

/** Log (optional), then difference, then scale. Observations lost to
 * differencing become null, so dates stay aligned. */
export function applyTransform(values: (number | null)[], t: Transform): (number | null)[] {
  let y = values.map((v) => (v === null || !Number.isFinite(v) ? null : v));
  if (t.take_log) {
    if (y.some((v) => v !== null && v <= 0)) throw new Error('Cannot take logs of zero or negative values.');
    y = y.map((v) => (v === null ? null : Math.log(v)));
  }
  const lag = LAGS[t.d_code];
  if (lag) {
    y = y.map((v, i) => {
      const prev = i >= lag ? y[i - lag] : null;
      return v === null || prev === null ? null : v - prev;
    });
  }
  const scale = SCALES[t.p_code];
  return y.map((v) => (v === null ? null : v * scale));
}
