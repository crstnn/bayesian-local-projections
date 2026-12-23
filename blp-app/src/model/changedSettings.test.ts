import { describe, expect, it } from 'vitest';
import { changedSettings } from './changedSettings';
import { defaultOptions } from './options';

const quarterly = { ...defaultOptions('q'), frequency: 'q' as const };

describe('labels for changed settings', () => {
  it('has none at the defaults', () => {
    expect(changedSettings(quarterly)).toEqual([]);
    expect(changedSettings({ ...defaultOptions('m'), frequency: 'm' })).toEqual([]);
  });

  it('names each setting that differs', () => {
    expect(changedSettings({ ...quarterly, scc_lags: 3, p: 1, trend: false, leads: false, peak: 4, flexibility: 2,
                             impact_prior: false })).toEqual([
      '3 serial correlation control lags', '1 lag of the variables', 'No time trend', 'No leads and lags of the shock',
      'Peak horizon 4 quarters', 'Flexibility 2', 'No impact prior',
    ]);
  });

  it('leaves out settings that had no part in the run', () => {
    expect(changedSettings({ ...quarterly, prior: 'uninformative', peak: 4, flexibility: 2 })).toEqual([]);
    expect(changedSettings({ ...quarterly, proxied: false, impact_prior: false })).toEqual([]);
    expect(changedSettings({ ...quarterly, prior: 'uninformative', impact_prior: false })).toEqual([]);
    expect(changedSettings({ ...quarterly, h_max: 4, peak: 4 })).toEqual([]);
  });
});
