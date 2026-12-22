import { describe, expect, it } from 'vitest';
import { NZ_REGIMES } from './examples';
import { defaultOptions } from './options';
import { resetGroup } from './resetSettings';

const defaults = defaultOptions('q');

describe('resetting a group of settings', () => {
  it('is not offered when nothing in the group has changed', () => {
    expect(resetGroup('projection', defaults, defaults, false)).toBeNull();
    expect(resetGroup('shapePrior', { ...defaults, scc_lags: 3 }, defaults, false)).toBeNull();
  });

  it("resets only that group's settings", () => {
    const options = { ...defaults, scc_lags: 3, trend: false, flexibility: 2 };
    expect(resetGroup('projection', options, defaults, false)).toEqual({ ...defaults, flexibility: 2 });
    expect(resetGroup('shapePrior', options, defaults, false)).toEqual({ ...defaults, scc_lags: 3, trend: false });
  });

  it("goes back to an example's own settings", () => {
    const example = NZ_REGIMES.options;
    expect(resetGroup('projection', { ...example, piger_stockwell: false }, example, true)).toEqual(example);
    const atMedian = { ...example, regimes: { ...example.regimes, prior_centre: 'default' as const } };
    expect(resetGroup('thresholdPrior', atMedian, example, true)).toEqual(example);
  });

  it('is not offered for a change that is not on show', () => {
    const hiddenThreshold = { ...defaults, regimes: { ...defaults.regimes, threshold: 'value' as const, threshold_value: 7 } };
    expect(resetGroup('threshold', hiddenThreshold, defaults, true)).toBeNull();
    const imposed = { ...hiddenThreshold, regimes: { ...hiddenThreshold.regimes, estimate_threshold: false } };
    expect(resetGroup('threshold', imposed, defaults, true)).toEqual(defaults);
    expect(resetGroup('threshold', imposed, defaults, false)).toBeNull();
    // A horizon of 4 holds the peak at 4 whatever it is set to
    expect(resetGroup('shapePrior', { ...defaults, h_max: 4, peak: 4 }, defaults, false)).toBeNull();
    expect(resetGroup('otherPriors', { ...defaults, proxied: false, impact_prior: false }, defaults, false)).toBeNull();
  });
});
