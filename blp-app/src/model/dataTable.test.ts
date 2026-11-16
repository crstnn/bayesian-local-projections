import { describe, expect, it } from 'vitest';
import type { Dataset } from '../types';
import { buildTableModel, describeTransform, tableCsv } from './dataTable';

const dataset: Dataset = {
  frequency: 'q',
  periods: ['2000Q1', '2000Q2', '2000Q3', '2000Q4'],
  available: { start: '2000Q1', end: '2000Q4' },
  warnings: [],
  series: [
    { id: 'gdp', name: 'GDP', role: 'response', units: 'log pts', source: 'fred', values: [1, 2, 3, 4],
      meta: { fred_id: 'GDPC1', transform: { take_log: true, p_code: 'p1', d_code: 'd4' } } },
    { id: 'oil', name: 'Oil, Brent', role: 'control', units: '', source: 'upload', values: [5, 6, 7, 8], meta: {} },
    { id: 'mp', name: 'MP shock', role: 'shock', units: '', source: 'upload', values: [0.1, -0.2, 0.3, 0], meta: {} },
  ],
};

describe('data table model', () => {
  it('orders columns shock, responses, controls and describes their source', () => {
    const model = buildTableModel(dataset, '2000Q2', '2000Q3');
    expect(model.columns.map((c) => c.key)).toEqual(['mp', 'gdp', 'oil']);
    expect(model.columns[1].source).toBe('FRED GDPC1 · log × 100 · 4-period difference');
    expect(model.columns[0].source).toBe('Your data');
  });

  it('flags rows outside the chosen sample window', () => {
    const model = buildTableModel(dataset, '2000Q2', '2000Q3');
    expect(model.rows.map((r) => r.inSample)).toEqual([false, true, true, false]);
    expect(model.rows[1].values).toEqual({ mp: -0.2, gdp: 2, oil: 6 });
  });

  it('describes transforms in plain language', () => {
    expect(describeTransform({ take_log: false, p_code: 'np', d_code: 'nd' })).toBe('');
    expect(describeTransform({ take_log: false, p_code: 'p4', d_code: 'd1' })).toBe('× 400 · 1-period difference');
  });

  it('exports the sample with a provenance row and quotes names with commas', () => {
    const csv = tableCsv(buildTableModel(dataset, '2000Q2', '2000Q3'), true).trim().split('\n');
    expect(csv[0]).toBe('date,MP shock,GDP,"Oil, Brent"');
    expect(csv[1]).toBe(',Shock: Your data,Response: FRED GDPC1 · log × 100 · 4-period difference (log pts),Control: Your data');
    expect(csv.slice(2)).toEqual(['2000Q2,-0.2,2,6', '2000Q3,0.3,3,7']);
  });
});
