import { describe, expect, it } from 'vitest';
import type { Dataset } from '../types';
import { dataStatusText } from './dataStatus';

const dataset = {
  frequency: 'q',
  periods: ['2000Q1', '2000Q2', '2000Q3', '2000Q4'],
  available: { start: '2000Q1', end: '2000Q4' },
  series: [],
  warnings: [],
} as unknown as Dataset;
const noData = { dataset: null, sampleStart: '', sampleEnd: '', tableRowCount: 0, fetchingFred: false, hasError: false, hasData: false };

describe('the line under the Data heading', () => {
  it('describes the whole common sample', () => {
    expect(dataStatusText({ ...noData, dataset, sampleStart: '2000Q1', sampleEnd: '2000Q4', tableRowCount: 4, hasData: true }))
      .toBe('The model uses 4 periods, 2000Q1–2000Q4: the dates where every series in it has values.');
  });

  it('describes a narrower sample, and mentions rows the model leaves out', () => {
    expect(dataStatusText({ ...noData, dataset, sampleStart: '2000Q2', sampleEnd: '2000Q2', tableRowCount: 6, hasData: true }))
      .toBe('The model uses 1 period, 2000Q2–2000Q2, out of 4 (2000Q1–2000Q4) where every series in it has values.'
        + ' The other rows are shown for reference.');
  });

  it('says what is still needed when there is no sample yet', () => {
    expect(dataStatusText(noData)).toBe('Your own series, FRED series, or both, in one table.');
    expect(dataStatusText({ ...noData, hasData: true })).toMatch(/^Choose a role for each series/);
    expect(dataStatusText({ ...noData, hasData: true, hasError: true })).toMatch(/can't be combined yet/);
    expect(dataStatusText({ ...noData, hasData: true, hasError: true, fetchingFred: true })).toBe('Fetching FRED series…');
  });
});
