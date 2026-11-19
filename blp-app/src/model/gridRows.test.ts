import { describe, expect, it } from 'vitest';
import type { Table } from './csv';
import { addedColumnIndex, dateOf, fredOnlyRanges, fredValue, gridRows, tableRowOf, type FredColumn } from './gridRows';
import { parsePeriod } from './periods';

const q = (label: string) => parsePeriod(label, 'q');
const table = (dates: string[]): Table => ({ dateColumn: 'date', dates, names: ['a'], columns: { a: dates.map((_, i) => i) } });

describe('data table columns', () => {
  it('finds the column that was added, so the table can scroll to it', () => {
    expect(addedColumnIndex(['date', 'a', 'fred:1'], ['date', 'a', 'New series', 'fred:1'])).toBe(2);
    expect(addedColumnIndex(['date', 'a'], ['date', 'a', 'fred:1'])).toBe(2);
  });

  it('finds nothing after a rename or a deletion', () => {
    expect(addedColumnIndex(['date', 'a', 'b'], ['date', 'a', 'c'])).toBe(-1);
    expect(addedColumnIndex(['date', 'a', 'b'], ['date', 'a'])).toBe(-1);
    expect(addedColumnIndex(['date', 'a'], ['date', 'a'])).toBe(-1);
  });
});

describe('data table rows', () => {
  it('gives an edited date its own label and period, and shows an unreadable one as typed', () => {
    expect(dateOf('2001-01-01', 'q')).toEqual({ label: '2001Q1', period: q('2001Q1') });
    expect(dateOf('2001-01-01', 'm')).toEqual({ label: '2001-01', period: parsePeriod('2001-01', 'm') });
    expect(dateOf('notadate', 'q')).toEqual({ label: 'notadate', period: null });
  });

  it('keeps the pasted rows and adds FRED-only dates before and after them', () => {
    const fred: FredColumn = { key: 'g', start: q('2000Q1'), values: [1, 2, 3, 4, 5, 6] };  // 2000Q1–2001Q2
    const rows = gridRows(table(['2000Q3', '2000Q4']), [fred], 'q');
    expect(rows.map((r) => [r.date, r.tableRow])).toEqual([
      ['2000Q1', null], ['2000Q2', null], ['2000Q3', 0], ['2000Q4', 1], ['2001Q1', null], ['2001Q2', null],
    ]);
    expect(rows.map((r) => fredValue(fred, r.period))).toEqual([1, 2, 3, 4, 5, 6]);
  });

  it('labels every readable date the same way, keeping the date as entered', () => {
    const fred: FredColumn = { key: 'g', start: q('2000Q1'), values: [1, 2, 3] };
    const rows = gridRows(table(['2000.25', '2000-07-01', 'soon']), [fred], 'q');
    expect(rows.map((r) => [r.label, r.date])).toEqual([
      ['2000Q1', '2000Q1'], ['2000Q2', '2000.25'], ['2000Q3', '2000-07-01'], ['soon', 'soon'],
    ]);
  });

  it('lists the date ranges only FRED reaches, before and after the pasted rows', () => {
    const fred: FredColumn = { key: 'g', start: q('1999Q3'), values: [1, 2, 3, 4, 5, 6, 7] };  // 1999Q3–2001Q1
    expect(fredOnlyRanges(gridRows(table(['2000Q1', '2000Q2']), [fred], 'q')))
      .toEqual([['1999Q3', '1999Q4'], ['2000Q3', '2001Q1']]);
    expect(fredOnlyRanges(gridRows(table(['1999Q3', '2001Q1']), [fred], 'q'))).toEqual([]);  // covers FRED's span
    expect(fredOnlyRanges(gridRows(null, [fred], 'q'))).toEqual([]);  // nothing pasted: nothing to tell apart
  });

  it('shows the FRED dates alone when nothing is pasted', () => {
    const rows = gridRows(null, [{ key: 'g', start: q('2010Q1'), values: [1, null, 3] }], 'q');
    expect(rows.map((r) => r.date)).toEqual(['2010Q1', '2010Q2', '2010Q3']);
  });

  it('ignores missing FRED values at the ends when extending the table', () => {
    const fred: FredColumn = { key: 'g', start: q('1999Q4'), values: [null, 7, 8] };  // data from 2000Q1
    expect(gridRows(table(['2000Q2']), [fred], 'q').map((r) => r.date)).toEqual(['2000Q1', '2000Q2']);
  });

  it('keeps the pasted rows as they are when their dates are unreadable', () => {
    const rows = gridRows(table(['soon', 'later']), [{ key: 'g', start: q('2000Q1'), values: [1] }], 'q');
    expect(rows.map((r) => r.date)).toEqual(['soon', 'later']);
  });

  it('maps grid rows back to pasted rows', () => {
    expect([tableRowOf('t3'), tableRowOf('p80'), tableRowOf(5)]).toEqual([3, null, null]);
  });
});
