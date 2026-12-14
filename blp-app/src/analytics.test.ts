import { afterEach, describe, expect, it, vi } from 'vitest';
import { runParams, track } from './analytics';
import type { RunPayload } from './api';

afterEach(() => vi.unstubAllGlobals());

describe('track', () => {
  it('pushes the event and its parameters to the data layer', () => {
    const dataLayer: unknown[] = [];
    vi.stubGlobal('dataLayer', dataLayer);
    track('run_estimation', { responses: 3 });
    expect(dataLayer).toEqual([{ event: 'run_estimation', responses: 3 }]);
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
      options: { identification: 'normalize', prior: 'shape', h_max: 12 },
      proxied_index: 0,
      shock: { name: 'Shock', values: [1, 2, 3] },
      responses: [{ name: 'GDP', units: '', values: [1, 2, 3], impact_sign: 0 }],
      controls: [],
      outliers: [],
    } as unknown as RunPayload;
    const params = runParams(payload);
    expect(params).toEqual({
      frequency: 'quarterly', identification: 'normalize', prior: 'shape',
      h_max: 12, responses: 1, controls: 0, periods: 3,
    });
    expect(JSON.stringify(params)).not.toMatch(/GDP|Shock/);
  });
});
