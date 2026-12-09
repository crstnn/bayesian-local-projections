import { describe, expect, it } from 'vitest';
import type { Dataset, SeriesSpec } from '../types';
import { defaultOptions, defaultRegimeOptions } from './options';
import { buildRunPayload } from './payload';
import { matlabPrctile, percentileOf, thresholdProblems } from './regimes';

// 0, 1, ..., 99: a value v has v observations below it
const z = Array.from({ length: 100 }, (_, i) => i);

describe('threshold checks', () => {
  it('counts the observations strictly below a value', () => {
    expect(percentileOf(z, 32)).toBe(32);
    expect(percentileOf(z, 32.5)).toBe(33);
    expect(percentileOf([], 1)).toBeNull();
  });

  it('keeps a fixed threshold between the 10th and 90th percentiles, with one observation to spare', () => {
    const fixed = { ...defaultRegimeOptions(), estimate_threshold: false, threshold: 'value' as const };
    expect(thresholdProblems({ ...fixed, threshold_value: 10 }, z, 'debt')).toEqual([]);
    expect(thresholdProblems({ ...fixed, threshold_value: 90 }, z, 'debt')).toEqual([]);
    expect(thresholdProblems({ ...fixed, threshold_value: 8 }, z, 'debt')[0]).toMatch(/8\.0% of the observations of debt/);
    expect(thresholdProblems({ ...fixed, threshold_value: 92 }, z, 'debt')).toHaveLength(1);
  });

  it('computes percentiles as MATLAB does', () => {
    // prctile([3 1 4 1.5 9 2.5], [0 10 25 50 90 100]) in MATLAB
    const got = [0, 10, 25, 50, 90, 100].map((p) => matlabPrctile([3, 1, 4, 1.5, 9, 2.5], p));
    [1, 1.05, 1.5, 2.75, 8.5, 9].forEach((want, i) => expect(got[i]).toBeCloseTo(want, 12));
  });

  it('asks for a fixed threshold between the values of an indicator', () => {
    const indicator = [...Array(60).fill(0), ...Array(40).fill(1)];
    expect(thresholdProblems(defaultRegimeOptions(), indicator, 'recession')[0]).toMatch(/only 2 distinct values/);
    const fixed = { ...defaultRegimeOptions(), estimate_threshold: false };
    expect(thresholdProblems(fixed, indicator, 'recession')[0])
      .toMatch(/50th percentile of recession \(0\).*0\.0%.*between them/);
    expect(thresholdProblems({ ...fixed, threshold: 'value', threshold_value: 0.5 }, indicator, 'recession')).toEqual([]);
  });

  it('checks the prior centre only when the informative prior is used', () => {
    const centre = { ...defaultRegimeOptions(), prior_centre: 'value' as const, prior_centre_value: 95 };
    expect(thresholdProblems(centre, z, 'debt')[0]).toMatch(/prior centre/);
    expect(thresholdProblems({ ...centre, threshold_prior: 'flat' }, z, 'debt')).toEqual([]);
    // A value as the starting point of an estimated threshold is not restricted
    expect(thresholdProblems({ ...defaultRegimeOptions(), threshold: 'value', threshold_value: 99 }, z, 'debt')).toEqual([]);
  });
});

describe('the request for the state-dependent model', () => {
  const spec = (key: string, role: SeriesSpec['role']): SeriesSpec => ({
    key, name: key, role, source: 'upload', fredId: '', column: key, units: '',
    transform: { take_log: false, p_code: 'np', d_code: 'nd' }, impactSign: 0,
  });
  const periods = Array.from({ length: 100 }, (_, i) => `${2000 + Math.floor(i / 4)}Q${(i % 4) + 1}`);
  const dataset: Dataset = {
    frequency: 'q', periods, available: { start: periods[0], end: periods[99] }, warnings: [],
    series: ['s', 'y', 'debt'].map((id) => ({ id, name: id, role: 'response', units: '', source: 'upload', meta: {}, values: z })),
  };

  it('sends the transition variable and its settings', () => {
    const specs = [spec('s', 'shock'), spec('y', 'response'), spec('debt', 'transition')];
    const p = buildRunPayload(dataset, specs, 'y', periods[10], periods[99], defaultOptions('q'));
    expect(p.options.model).toBe('regimes');
    expect(p.options.model === 'regimes' && p.options.regimes.gamma).toBe(3);
    expect(p.transition).toEqual({ name: 'debt', values: z.slice(10) });
    expect(p.responses.map((r) => r.name)).toEqual(['y']);
  });

  it('sends the linear model without them', () => {
    const p = buildRunPayload(dataset, [spec('s', 'shock'), spec('y', 'response')], 'y', periods[0], periods[99],
                              defaultOptions('q'));
    expect(p.options.model).toBe('linear');
    expect('regimes' in p.options).toBe(false);
    expect(p.transition).toBeUndefined();
  });

  it('refuses a fixed threshold outside the 10th to 90th percentiles of the sample', () => {
    const opts = { ...defaultOptions('q'),
                   regimes: { ...defaultRegimeOptions(), estimate_threshold: false, threshold: 'value' as const,
                              threshold_value: 15 } };
    const specs = [spec('s', 'shock'), spec('y', 'response'), spec('debt', 'transition')];
    // Over the whole sample 15 is at the 15th percentile; from observation 10 on, at the 5.6th
    expect(() => buildRunPayload(dataset, specs, 'y', periods[0], periods[99], opts)).not.toThrow();
    expect(() => buildRunPayload(dataset, specs, 'y', periods[10], periods[99], opts)).toThrow(/5\.6% of the observations/);
  });
});
