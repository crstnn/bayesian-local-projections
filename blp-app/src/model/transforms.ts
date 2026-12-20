import type { Frequency, Transform } from '../types';

const LAGS: Record<Transform['d_code'], number> = { nd: 0, d1: 1, d4: 4, d12: 12 };
const SCALES: Record<Transform['p_code'], number> = { np: 1, p1: 100, p4: 400, p12: 1200 };

// The year-on-year difference and the annualising scale exist at each frequency under its own code
const ANNUAL_DIFFERENCE: Record<Frequency, Transform['d_code']> = { q: 'd4', m: 'd12' };
const ANNUALISED_SCALE: Record<Frequency, Transform['p_code']> = { q: 'p4', m: 'p12' };

/** The same transform at another frequency: a 4-quarter difference becomes a
 * 12-month one and ×400 becomes ×1200 (and back), so a series keeps its meaning
 * and its menus can still show the choice. */
export function transformForFrequency(transform: Transform, frequency: Frequency): Transform {
  const isAnnualDifference = Object.values(ANNUAL_DIFFERENCE).includes(transform.d_code);
  const isAnnualisedScale = Object.values(ANNUALISED_SCALE).includes(transform.p_code);
  return {
    ...transform,
    d_code: isAnnualDifference ? ANNUAL_DIFFERENCE[frequency] : transform.d_code,
    p_code: isAnnualisedScale ? ANNUALISED_SCALE[frequency] : transform.p_code,
  };
}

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
