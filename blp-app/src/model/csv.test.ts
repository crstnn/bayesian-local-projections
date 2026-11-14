import { describe, expect, it } from 'vitest';
import { parseTable } from './csv';

describe('parseTable', () => {
  it('reads a date column and numeric series, keeping gaps as null', () => {
    const t = parseTable('date,OCR,GDP\n2000Q1,6.5,100\n2000Q2,,101.5\n');
    expect(t.dateColumn).toBe('date');
    expect(t.dates).toEqual(['2000Q1', '2000Q2']);
    expect(t.columns.OCR).toEqual([6.5, null]);
    expect(t.columns.GDP).toEqual([100, 101.5]);
  });

  it('accepts tab-separated text pasted from a spreadsheet', () => {
    const t = parseTable('date\tshock\n2000.25\t0.1\n2000.5\t-0.2');
    expect(t.columns.shock).toEqual([0.1, -0.2]);
  });

  it('rejects non-numeric values with their location', () => {
    expect(() => parseTable('date,y\n2000Q1,abc')).toThrow(/line 2/);
  });
});
