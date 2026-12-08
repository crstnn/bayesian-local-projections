import { describe, expect, it } from 'vitest';
import { outlierPayload, outlierProblems, type Outlier } from './outliers';

const periods = Array.from({ length: 40 }, (_, i) => `${2000 + Math.floor(i / 4)}Q${(i % 4) + 1}`);
const opts = { p: 4, h_max: 20, piger_stockwell: false };
const keys = ['ocr', 'gdp'];

describe('outlier dates', () => {
  it('sends rows of the sample and response numbers', () => {
    const outliers: Outlier[] = [{ period: '2006Q1', responses: ['gdp'] }, { period: '2006Q2', responses: ['gdp', 'ocr'] }];
    expect(outlierProblems(outliers, periods, keys, opts)).toEqual([]);
    expect(outlierPayload(outliers, periods, keys)).toEqual([{ index: 24, responses: [1] }, { index: 25, responses: [0, 1] }]);
  });

  it('explains a date before every horizon has it in its sample', () => {
    const [problem] = outlierProblems([{ period: '2005Q4', responses: ['gdp'] }], periods, keys, opts);
    expect(problem).toContain('outlier dates start at 2006Q1');
  });

  it('starts one date later with long differences', () => {
    const ps = { ...opts, piger_stockwell: true };
    const [problem] = outlierProblems([{ period: '2006Q1', responses: ['gdp'] }], periods, keys, ps);
    expect(problem).toContain('outlier dates start at 2006Q2');
    expect(outlierProblems([{ period: '2006Q2', responses: ['gdp'] }], periods, keys, ps)).toEqual([]);
  });

  it('reports dates outside the sample, repeats, empty rows and dates with no response', () => {
    const problems = outlierProblems([
      { period: '1990Q1', responses: ['gdp'] }, { period: '2007Q1', responses: ['gdp'] },
      { period: '2007Q1', responses: ['ocr'] }, { period: '', responses: [] }, { period: '2008Q1', responses: ['removed'] },
    ], periods, keys, opts);
    expect(problems).toEqual(['1990Q1 is outside the sample.', '2007Q1 is listed more than once.',
                              'Choose a date for each outlier, or remove the empty row.',
                              'Choose at least one response variable for 2008Q1.']);
  });
});
