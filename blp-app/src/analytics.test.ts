import { afterEach, describe, expect, it, vi } from 'vitest';
import { runParams, track } from './analytics';
import type { RunPayload } from './api';
import { defaultOptions, defaultRegimeOptions } from './model/options';
import type { RegimeOptions } from './types';

afterEach(() => vi.unstubAllGlobals());

describe('track', () => {
  it('sends the event and its parameters to Google Analytics', () => {
    const gtag = vi.fn();
    vi.stubGlobal('gtag', gtag);
    track('run_estimation', { responses: 3 });
    expect(gtag).toHaveBeenCalledWith('event', 'run_estimation', { responses: 3 });
  });

  it('does nothing without the Google tag (development builds)', () => {
    expect(() => track('run_estimation', {})).not.toThrow();
  });
});

describe('runParams', () => {
  const series = { name: 'GDP', units: '', values: [1, 2, 3], impact_sign: 0 };

  function payloadFor(options: object): RunPayload {
    return {
      frequency: 'q',
      periods: ['2000Q1', '2000Q2', '2000Q3'],
      options,
      proxied_index: 0,
      shock: { name: 'Shock', values: [1, 2, 3] },
      responses: [series],
      controls: [],
      outliers: [],
    } as unknown as RunPayload;
  }

  const linear = { ...defaultOptions('q'), model: 'linear' as const };
  const regimes = (overrides: Partial<RegimeOptions>) =>
    ({ ...linear, model: 'regimes' as const, regimes: { ...defaultRegimeOptions(), ...overrides } });

  it('reports every setting and size of a linear run but no series names or values', () => {
    const params = runParams(payloadFor(linear));
    expect(params).toMatchObject({
      model: 'linear', p: 4, scc_lags: linear.scc_lags, h_max: linear.h_max, peak: linear.peak,
      flexibility: linear.flexibility, trend: linear.trend, piger_stockwell: linear.piger_stockwell,
      leads: linear.leads, sign_asymmetry: linear.sign_asymmetry, proxied: linear.proxied,
      identification: linear.identification, prior: linear.prior, impact_prior: linear.impact_prior,
      prior_only: linear.prior_only, frequency: 'q', responses: 1, controls: 0, periods: 3,
      app_version: __APP_VERSION__, api_version: 'unknown',
    });
    expect(params).not.toHaveProperty('gamma');
    expect(JSON.stringify(params)).not.toMatch(/GDP|Shock/);
  });

  it('adds the prior of an estimated threshold, not a placement', () => {
    const params = runParams(payloadFor(regimes({ estimate_threshold: true })));
    expect(params).toMatchObject({ model: 'regimes', estimate_threshold: true, threshold_prior: 'informative', prior_centre: 'default' });
    expect(params).toHaveProperty('gamma');
    expect(params).not.toHaveProperty('threshold');
  });

  it('adds the placement of an imposed threshold, not a prior', () => {
    const params = runParams(payloadFor(regimes({ estimate_threshold: false, threshold: 'percentile' })));
    expect(params).toMatchObject({ estimate_threshold: false, threshold: 'percentile' });
    expect(params).not.toHaveProperty('threshold_prior');
  });

  it('stays within the 25 parameters GA4 accepts per event', () => {
    for (const estimate_threshold of [true, false]) {
      expect(Object.keys(runParams(payloadFor(regimes({ estimate_threshold}))))).toHaveLength(estimate_threshold ? 25 : 24);
    }
  });
});
