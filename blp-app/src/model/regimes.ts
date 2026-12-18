import type { RegimeOptions } from '../types';
import { MIN_TRANSITION_VALUES, THRESHOLD_PCT_RANGE } from './options';

/** Share of observations strictly below a value, as blp_regimes_estimate.m counts it. */
export function shareBelow(values: number[], value: number): number {
  return values.filter((v) => v < value).length / values.length;
}

/** MATLAB's prctile for a vector: the sorted values sit at the percentiles
 * 100*(i - 0.5)/n, with linear interpolation between them and the minimum or
 * maximum outside. */
export function matlabPrctile(values: number[], p: number): number {
  const s = [...values].sort((a, b) => a - b);
  const n = s.length;
  const pos = (p / 100) * n - 0.5;  // index (from 0) of the value at percentile p
  if (pos <= 0) return s[0];
  if (pos >= n - 1) return s[n - 1];
  const i = Math.floor(pos);
  return s[i] + (pos - i) * (s[i + 1] - s[i]);
}

/** The checks the server makes (server/blp_api/run_request.py), which repeat
 * and extend those of blp_regimes_estimate.m:
 * - estimating a threshold needs enough distinct values of the transition variable;
 * - a fixed threshold, however it is given, must have 10% to 90% of the sample
 *   below it (with a tolerance of one observation);
 * - so must a value given as the informative prior's centre. */
export function thresholdProblems(r: RegimeOptions, transition: number[], name: string): string[] {
  if (!transition.length) return [];
  const [lo, hi] = THRESHOLD_PCT_RANGE.map((x) => x / 100);
  const tol = 1 / transition.length;
  const outside = (v: number) => {
    const s = shareBelow(transition, v);
    return s < lo - tol || s > hi + tol ? s : null;
  };
  const problems: string[] = [];
  const distinct = new Set(transition).size;
  if (r.estimate_threshold && distinct < MIN_TRANSITION_VALUES) {
    problems.push(`${name} has only ${distinct} distinct values, too few to estimate a threshold (at least `
      + `${MIN_TRANSITION_VALUES}). Fix the threshold instead, at a value between them.`);
  }
  if (!r.estimate_threshold) {
    const byValue = r.threshold === 'value';
    const pct = r.threshold === 'percentile' ? r.threshold_value : 50;
    const level = byValue ? r.threshold_value : matlabPrctile(transition, pct);
    const s = outside(level);
    if (s !== null) {
      const how = byValue ? `An imposed threshold of ${r.threshold_value}`
        : `The ${pct}th percentile of ${name} (${Number(level.toPrecision(4))}) as the threshold`;
      problems.push(`${how} has ${(100 * s).toFixed(1)}% of the observations of ${name} below it; it must be between `
        + '10% and 90%, so that each regime has at least 10% of the observations.'
        + (byValue ? '' : ' Many of its values are equal: fix the threshold at a value between them instead.'));
    }
  }
  if (r.estimate_threshold && r.threshold_prior === 'informative' && r.prior_centre === 'value') {
    const s = outside(r.prior_centre_value);
    if (s !== null) {
      problems.push(`A prior centre of ${r.prior_centre_value} is at the ${(100 * s).toFixed(1)}th percentile of `
        + `${name}; it must be between the 10th and 90th percentiles.`);
    }
  }
  return problems;
}

/** Percentile (0-100) of a value in the transition variable, for the hints next to the inputs. */
export function percentileOf(values: number[], value: number): number | null {
  return values.length ? 100 * shareBelow(values, value) : null;
}

/** A regime counts as reached when some observation has at least this weight on it. */
export const REGIME_REACHED_WEIGHT = 0.9;

/** The largest weight any observation puts on the low and on the high regime
 * (weights are on the low regime; missing values are skipped). */
export function largestRegimeWeights(weights: (number | null)[]): [number, number] {
  const w = weights.filter((v): v is number => v !== null && Number.isFinite(v));
  return w.length ? [Math.max(...w), 1 - Math.min(...w)] : [NaN, NaN];
}
