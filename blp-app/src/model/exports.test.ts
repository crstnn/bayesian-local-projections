import { describe, expect, it } from 'vitest';
import type { BlpResult } from '../types';
import { irfRows, serialCorrelationRows, toCsv } from './exports';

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
} as unknown as BlpResult;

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
