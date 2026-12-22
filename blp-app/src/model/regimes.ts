import type { RegimeOptions } from '../types';
import { MIN_TRANSITION_VALUES, THRESHOLD_PCT_RANGE } from './options';

/** Share of observations strictly below a value, as blp_regimes_estimate.m counts it. */
export function shareBelow(values: number[], value: number): number {
  return values.filter((v) => v < value).length / values.length;
}

/** MATLAB's prctile for a vector: the sorted values sit at the percentiles
 * 100*(i - 0.5)/n, with linear interpolation between them and the minimum or
 * maximum outside. */
export function matlabPrctile(values: number[], percentile: number): number {
  const sorted = [...values].sort((a, b) => a - b);
  const count = sorted.length;
  const position = (percentile / 100) * count - 0.5;  // index (from 0) of the value at this percentile
  if (position <= 0) return sorted[0];
  if (position >= count - 1) return sorted[count - 1];
  const indexBelow = Math.floor(position);
  const shareOfTheWayUp = position - indexBelow;
  return sorted[indexBelow] + shareOfTheWayUp * (sorted[indexBelow + 1] - sorted[indexBelow]);
}

/** The share of the sample below `value` when it leaves a regime too few observations, else null:
 * 10% to 90% must be below it, with a tolerance of one observation. */
function shareOutsideRange(transition: number[], value: number): number | null {
  const [minShare, maxShare] = THRESHOLD_PCT_RANGE.map((percent) => percent / 100);
  const oneObservation = 1 / transition.length;
  const share = shareBelow(transition, value);
  const leavesBothRegimes = share >= minShare - oneObservation && share <= maxShare + oneObservation;
  return leavesBothRegimes ? null : share;
}

const asPercent = (share: number) => (100 * share).toFixed(1);

/** The checks the server makes (server/blp_api/run_request.py), which repeat
 * and extend those of blp_regimes_estimate.m, on the settings of the Specification step:
 * - estimating a threshold needs enough distinct values of the transition variable;
 * - an imposed threshold, however it is given, must have 10% to 90% of the sample below it. */
export function thresholdLevelProblems(options: RegimeOptions, transition: number[], name: string): string[] {
  if (!transition.length) return [];
  const problems: string[] = [];
  const distinctValues = new Set(transition).size;
  if (options.estimate_threshold && distinctValues < MIN_TRANSITION_VALUES) {
    problems.push(`${name} has only ${distinctValues} distinct values, too few to estimate a threshold (at least `
      + `${MIN_TRANSITION_VALUES}). Impose the threshold instead, at a value between them.`);
  }

  if (!options.estimate_threshold) {
    const givenAsValue = options.threshold === 'value';
    const percentile = options.threshold === 'percentile' ? options.threshold_value : 50;  // the default is the median
    const threshold = givenAsValue ? options.threshold_value : matlabPrctile(transition, percentile);
    const share = shareOutsideRange(transition, threshold);
    if (share !== null) {
      const subject = givenAsValue
        ? `An imposed threshold of ${options.threshold_value}`
        : `The ${percentile}th percentile of ${name} (${Number(threshold.toPrecision(4))}) as the threshold`;
      // A percentile can only fail when many values are equal (the median of a 0/1 indicator, say)
      const hint = givenAsValue ? '' : ' Many of its values are equal: impose the threshold at a value between them instead.';
      problems.push(`${subject} has ${asPercent(share)}% of the observations of ${name} below it; it must be between `
        + '10% and 90%, so that each regime has at least 10% of the observations.' + hint);
    }
  }

  return problems;
}

/** The server's checks on the prior on an estimated threshold (Priors step):
 * - the flat prior needs a range to search;
 * - a value given as the informative prior's centre must have 10% to 90% of the sample below it. */
export function thresholdPriorProblems(options: RegimeOptions, transition: number[], name: string): string[] {
  if (!transition.length || !options.estimate_threshold) return [];
  const problems: string[] = [];
  if (options.threshold_prior === 'flat') {
    // The flat prior searches between these percentiles; when they are equal the range is empty
    const [lowestPercentile, highestPercentile] = THRESHOLD_PCT_RANGE;
    const lowest = matlabPrctile(transition, lowestPercentile);
    const highest = matlabPrctile(transition, highestPercentile);
    if (lowest >= highest) {
      problems.push(`With the flat prior the threshold is searched between the ${lowestPercentile}th and `
        + `${highestPercentile}th percentiles of ${name}, and both are ${Number(lowest.toPrecision(4))}: too many of `
        + 'its values are equal. Use the informative prior, or impose the threshold.');
    }
  }

  const centreGivenAsValue = options.threshold_prior === 'informative' && options.prior_centre === 'value';
  if (centreGivenAsValue) {
    const share = shareOutsideRange(transition, options.prior_centre_value);
    if (share !== null) {
      problems.push(`A prior centre of ${options.prior_centre_value} is at the ${asPercent(share)}th percentile of `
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
