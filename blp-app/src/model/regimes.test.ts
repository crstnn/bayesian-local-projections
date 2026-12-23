import { describe, expect, it } from 'vitest';
import type { Dataset, RegimeOptions, SeriesSpec } from '../types';
import rules from './__fixtures__/threshold_rules.json';
import { defaultOptions, defaultRegimeOptions } from './options';
import { buildRunPayload } from './payload';
import { largestRegimeWeights, matlabPrctile, percentileOf, thresholdLevelProblems, thresholdPriorProblems } from './regimes';
import { roleProblems } from './sources';

// 0, 1, ..., 99: a value v has v observations below it
const z = Array.from({ length: 100 }, (_, i) => i);

describe('threshold checks', () => {
  it('counts the observations strictly below a value', () => {
    expect(percentileOf(z, 32)).toBe(32);
    expect(percentileOf(z, 32.5)).toBe(33);
    expect(percentileOf([], 1)).toBeNull();
  });

  it('computes percentiles as MATLAB does', () => {
    const { values, p, expected } = rules.percentiles;
    p.forEach((pct, i) => expect(matlabPrctile(values, pct)).toBeCloseTo(expected[i], 12));
  });

  // The same cases as the server's tests (server/tests/test_regimes_units.py)
  it.each(rules.cases)('$name', (c) => {
    const series = rules.series[c.series as keyof typeof rules.series];
    const regimes = { ...defaultRegimeOptions(), ...(c.regimes as Partial<RegimeOptions>) };
    const problems = [...thresholdLevelProblems(regimes, series, 'debt'), ...thresholdPriorProblems(regimes, series, 'debt')];
    if (c.problem === null) expect(problems).toEqual([]);
    else expect(problems[0]).toContain(c.problem);
  });

  it('says how to fix an indicator used as the transition variable', () => {
    const fixed = { ...defaultRegimeOptions(), estimate_threshold: false };
    expect(thresholdLevelProblems(fixed, rules.series.indicator, 'recession')[0])
      .toMatch(/50th percentile of recession \(0\).*between them/);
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

  it('needs no proxied variable', () => {
    const specs = [spec('s', 'shock'), spec('y', 'response'), spec('debt', 'transition')];
    expect(roleProblems(specs, null)).toEqual([]);
    const p = buildRunPayload(dataset, specs, null, periods[0], periods[99], defaultOptions('q'));
    expect(p.proxied_index).toBeNull();
    expect(p.options).toMatchObject({ model: 'regimes', proxied: false });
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

describe('largestRegimeWeights', () => {
  it('gives the largest weight on each regime, skipping missing values', () => {
    const [low, high] = largestRegimeWeights([0.2, null, 0.82, 0.04]);
    expect(low).toBeCloseTo(0.82);
    expect(high).toBeCloseTo(0.96);
  });
});
