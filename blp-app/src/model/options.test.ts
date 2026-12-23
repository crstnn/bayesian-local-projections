import { describe, expect, it } from 'vitest';
import { NZ_LINEAR, NZ_REGIMES } from './examples';
import {
  applyGating, availability, defaultOptions, defaultRegimeOptions, DEFAULT_P, P_LIMIT, SCC_LAGS_LIMIT,
  withoutTransitionValues,
} from './options';

describe('options when the data changes', () => {
  it('drops values in the units of the previous transition variable, but keeps percentiles', () => {
    const regimes = { ...defaultRegimeOptions(), gamma: 2 };
    expect(withoutTransitionValues({ ...regimes, prior_centre: 'value', prior_centre_value: 5,
                                     threshold: 'value', threshold_value: 7 })).toEqual(regimes);
    const byPercentile = { ...regimes, prior_centre: 'percentile' as const, prior_centre_value: 20 };
    expect(withoutTransitionValues(byPercentile)).toEqual(byPercentile);
  });

  it('gives the examples every option, so none is left over from before', () => {
    const allOptions = Object.keys(defaultOptions('q')).sort();
    for (const example of [NZ_LINEAR, NZ_REGIMES]) expect(Object.keys(example.options).sort()).toEqual(allOptions);
    expect(NZ_LINEAR.options).toEqual({ ...defaultOptions('q'), identification: 'normalize' });
  });
});

describe('options gating', () => {
  it('uses the specification defaults', () => {
    const q = defaultOptions('q');
    expect(q).toMatchObject({ p: 4, h_max: 20, trend: true, leads: true, prior: 'shape', impact_prior: true });
    expect(defaultOptions('m').h_max).toBe(60);
    expect([defaultOptions('q').p, defaultOptions('m').p]).toEqual([4, 12]);
    expect(q.scc_lags).toBe(1);
    expect([defaultOptions('q').peak, defaultOptions('m').peak]).toEqual([6, 18]);
  });

  it('keeps the peak horizon within the maximum horizon', () => {
    expect(applyGating({ ...defaultOptions('q'), h_max: 4 }).peak).toBe(4);
    expect(applyGating({ ...defaultOptions('q'), peak: 3 }).peak).toBe(3);
    expect(applyGating({ ...defaultOptions('q'), peak: 0 }).peak).toBe(0);
  });

  it('leaves the chosen options alone, so a short horizon on the way does not lose the peak', () => {
    const choices = { ...defaultOptions('q'), h_max: 2 };       // e.g. while typing 20 -> 12
    expect(applyGating(choices).peak).toBe(2);                   // in effect while the horizon is 2
    expect(choices.peak).toBe(6);                                // the choice itself is untouched
    expect(applyGating({ ...choices, h_max: 12 }).peak).toBe(6); // and applies again at 12
  });

  it('needs a proxied variable for normalize, IV and the impact prior', () => {
    const opts = { ...defaultOptions('q'), proxied: false, identification: 'iv' as const };
    expect(availability(opts).identification.normalize).toMatch(/proxied/);
    expect(applyGating(opts)).toMatchObject({ identification: 'raw', impact_prior: false });
  });

  it('disables IV with Piger-Stockwell but keeps normalize', () => {
    const opts = { ...defaultOptions('q'), piger_stockwell: true, identification: 'iv' as const };
    const avail = availability(opts);
    expect(avail.identification.iv).toMatch(/Piger-Stockwell/);
    expect(avail.identification.normalize).toBeNull();
    expect(applyGating(opts).identification).toBe('raw');
  });

  it('turns off what the state-dependent model cannot do', () => {
    const opts = { ...defaultOptions('q'), identification: 'iv' as const, sign_asymmetry: true,
                   prior: 'uninformative' as const, prior_only: true };
    const avail = availability(opts, true);
    expect(avail.identification.iv).toBe('Not available for the state-dependent model.');
    const { signAsymmetry, uninformative } = avail.matlabOnly;
    expect(signAsymmetry).toMatch(/opts\.sign_asymmetry = true/);
    expect(uninformative).toMatch(/opts\.uninformative = 1/);
    expect(Object.values(availability(opts).matlabOnly)).toEqual([null, null]);
    expect(applyGating(opts, true)).toMatchObject({ identification: 'raw', sign_asymmetry: false, prior: 'shape',
                                                   prior_only: true });
    // The linear model keeps them all
    expect(applyGating(opts)).toMatchObject({ identification: 'iv', sign_asymmetry: true, prior: 'uninformative' });
  });

  it('leaves out the impact prior and prior-only runs with the uninformative prior', () => {
    const opts = { ...defaultOptions('q'), prior: 'uninformative' as const, prior_only: true };
    expect(availability(opts).priorOnly).toMatch(/nothing to simulate/);
    expect(applyGating(opts)).toMatchObject({ prior: 'uninformative', impact_prior: false, prior_only: false });
    // The state-dependent model uses the shape prior instead
    expect(applyGating(opts, true)).toMatchObject({ prior: 'shape', impact_prior: true, prior_only: true });
  });

  it('caps the lags by frequency', () => {
    expect(P_LIMIT).toEqual({ q: 4, m: 12 });
    expect(DEFAULT_P).toEqual(P_LIMIT);
    expect(SCC_LAGS_LIMIT).toEqual({ q: 9, m: 24 });
  });
});
