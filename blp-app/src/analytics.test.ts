import { afterEach, describe, expect, it, vi } from 'vitest';
import { runParams, track } from './analytics';
import type { RunPayload } from './api';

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
  it('reports the settings and sizes of a run but no series names or values', () => {
    const payload = {
      frequency: 'quarterly',
      periods: ['2000Q1', '2000Q2', '2000Q3'],
      options: { model: 'regimes', identification: 'normalize', prior: 'shape', h_max: 12 },
      proxied_index: 0,
      shock: { name: 'Shock', values: [1, 2, 3] },
      responses: [{ name: 'GDP', units: '', values: [1, 2, 3], impact_sign: 0 }],
      controls: [],
      outliers: [],
    } as unknown as RunPayload;
    const params = runParams(payload);
    expect(params).toEqual({
      model: 'regimes', frequency: 'quarterly', identification: 'normalize', prior: 'shape',
      h_max: 12, responses: 1, controls: 0, periods: 3,
      app_version: __APP_VERSION__, api_version: 'unknown',
    });
    expect(JSON.stringify(params)).not.toMatch(/GDP|Shock/);
  });
});
