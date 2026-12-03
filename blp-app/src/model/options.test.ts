import { describe, expect, it } from 'vitest';
import { applyGating, availability, defaultOptions, maxSccLags } from './options';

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

  it('allows serial correlation control lags up to half the horizon', () => {
    // round(h_max / 2) as in MATLAB: 10 of 20 quarters, 30 of 60 months, 3 of 5
    expect([20, 60, 5, 1].map(maxSccLags)).toEqual([10, 30, 3, 1]);
    const choices = { ...defaultOptions('q'), scc_lags: 10 };
    expect(applyGating({ ...choices, h_max: 8 }).scc_lags).toBe(4);
    expect(applyGating(choices).scc_lags).toBe(10);
  });
});
