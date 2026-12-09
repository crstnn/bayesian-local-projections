import type { RegimeOptions } from '../types';
import { THRESHOLD_PCT_RANGE } from './options';

/** Share of observations strictly below a value, as blp_regimes_estimate.m counts it. */
export function shareBelow(values: number[], value: number): number {
  return values.filter((v) => v < value).length / values.length;
}

/** The checks blp_regimes_estimate.m makes (the server repeats them): a value
 * for a fixed threshold, or for the informative prior's centre, must lie
 * between the 10th and 90th percentiles of the transition variable over the
 * sample, with a tolerance of one observation. Percentiles are already limited
 * to 10-90 by the inputs. */
export function thresholdProblems(r: RegimeOptions, transition: number[], name: string): string[] {
  if (!transition.length) return [];
  const [lo, hi] = THRESHOLD_PCT_RANGE.map((x) => x / 100);
  const tol = 1 / transition.length;
  const outside = (v: number) => {
    const s = shareBelow(transition, v);
    return s < lo - tol || s > hi + tol ? s : null;
  };
  const problems: string[] = [];
  if (!r.estimate_threshold && r.threshold === 'value') {
    const s = outside(r.threshold_value);
    if (s !== null) {
      problems.push(`A fixed threshold of ${r.threshold_value} is at the ${(100 * s).toFixed(1)}th percentile of `
        + `${name}; it must be between the 10th and 90th percentiles, so that each regime has at least 10% of the observations.`);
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
