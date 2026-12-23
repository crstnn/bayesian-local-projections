import { describe, expect, it } from 'vitest';
import type { BlpResult, RegimesResult } from '../types';
import { irfRows, regimeIrfRows, serialCorrelationRows, toCsv } from './exports';

// Two responses, sign asymmetry (two shock sides), horizons 0..1.
const band = (base: number) => [[[base, base + 1], [base + 2, base + 3]], [[base + 4, base + 5], [base + 6, base + 7]]];
const sc = (base: number) => [[base, base + 0.1], [base + 0.2, base + 0.3]];
const result = {
  l: 2, N: 2, h_max: 1,
  lp: { point: band(100), lower: band(200), upper: band(300) },
  blp: { mean: band(0), median: band(10), lower: band(20), upper: band(30) },
  serial_correlation: [
    { order: 1, mean: sc(0.1), lower: sc(-0.1), upper: sc(0.3) },
    { order: 2, mean: sc(0.2), lower: sc(0), upper: sc(0.4) },
    { order: 5, mean: sc(0.5), lower: sc(0.3), upper: sc(0.7) },
  ],
  labels: { responses: ['OCR', 'GDP, real'], sides: ['positive shock', 'negative shock'] },
  meta: { options: { prior_only: false } },
} as unknown as BlpResult;

const regimes = (priorOnly: boolean) => ({
  h_max: 1,
  lp: result.lp,
  lp_at_estimate: { point: band(400), lower: band(500), upper: band(600) },
  blp: result.blp,
  difference: { mean: sc(0.1), lower: sc(-0.1), upper: sc(0.3) },
  labels: { responses: ['OCR', 'GDP'], regimes: ['low debt', 'high debt'] },
  meta: { options: { prior_only: priorOnly } },
}) as unknown as RegimesResult;

describe('exports', () => {
  it('quotes cells containing commas, quotes or newlines', () => {
    expect(toCsv([['a', 'b,c', 'say "hi"'], [1, 2.5, 'x\ny']]))
      .toBe('a,"b,c","say ""hi"""\n1,2.5,"x\ny"\n');
  });

  it('keeps text that starts like a formula as text, but not negative numbers', () => {
    expect(toCsv([['=SUM(A1)', '-GDP', '@x', 'GDP'], [-1.5, 0, 2, 3]]))
      .toBe("'=SUM(A1),'-GDP,'@x,GDP\n-1.5,0,2,3\n");
  });

  it('writes impulse responses in long format by variable, side and horizon', () => {
    const rows = irfRows(result);
    expect(rows).toHaveLength(1 + 2 * 2 * 2);
    expect(rows[1]).toEqual(['OCR', 'positive shock', 0, 0, 10, 20, 30, 100, 200, 300]);
    expect(rows[4]).toEqual(['OCR', 'negative shock', 1, 3, 13, 23, 33, 103, 203, 303]);
    expect(rows[5][0]).toBe('GDP, real');
  });

  it('writes the regimes and their difference', () => {
    const rows = regimeIrfRows(regimes(false));
    expect(rows).toHaveLength(1 + 2 * 3 * 2);
    expect(rows.every((row) => row.length === 12)).toBe(true);
    expect(rows[0].slice(3, 7)).toEqual(['blp_mean', 'blp_lower', 'blp_upper', 'lp_point']);
    expect(rows[1]).toEqual(['OCR', 'low debt', 0, 0, 20, 30, 100, 200, 300, 400, 500, 600]);
    expect(rows[5].slice(1)).toEqual(['low debt minus high debt', 0, 0.1, -0.1, 0.3, '', '', '', '', '', '']);
  });

  it('names the columns of a prior-only run after the prior', () => {
    const linear = irfRows({ ...result, meta: { options: { prior_only: true } } } as unknown as BlpResult);
    expect(linear[0].slice(3, 8)).toEqual(['prior_mean', 'prior_median', 'prior_lower', 'prior_upper', 'lp_point']);
    const rows = regimeIrfRows(regimes(true));
    expect(rows[0]).toEqual(['variable', 'regime', 'horizon', 'prior_mean', 'prior_lower', 'prior_upper']);
    expect(rows[1]).toEqual(['OCR', 'low debt', 0, 0, 20, 30]);
    expect(rows.every((row) => row.length === 6)).toBe(true);
  });

  it('writes serial correlation for each order reported', () => {
    const rows = serialCorrelationRows(result);
    expect(rows).toHaveLength(1 + 3 * 2 * 2);
    expect(rows[1]).toEqual(['OCR', 1, 0, 0.1, -0.1, 0.3]);
    expect(rows.at(-1)).toEqual(['GDP, real', 5, 1, 0.8, 0.6, 1]);
  });

  it('leaves a statistic that is not defined empty', () => {
    // LP-IV: nothing is estimated for the proxied variable at horizon 0
    const undefinedAtImpact = [[null, 0.2], [0.3, 0.4]];
    const iv = { ...result, serial_correlation: [{ order: 4, mean: undefinedAtImpact, lower: undefinedAtImpact,
                                                   upper: undefinedAtImpact }] } as unknown as BlpResult;
    const rows = serialCorrelationRows(iv);
    expect(rows[1]).toEqual(['OCR', 4, 0, '', '', '']);
    expect(rows[2]).toEqual(['OCR', 4, 1, 0.2, 0.2, 0.2]);
    expect(toCsv(rows.slice(1, 2))).toBe('OCR,4,0,,,\n');
  });
});
