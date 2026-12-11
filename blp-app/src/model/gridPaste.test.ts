import { describe, expect, it } from 'vitest';
import { parseTable, type Table } from './csv';
import { changedRows, DATE_FIELD, hasDateColumn, NEW_COLUMN, pasteIntoTable, setCell, startsWithHeader } from './gridPaste';

const base = () => parseTable('date\tA\tB\n2000Q1\t1\t2\n2000Q2\t3\t4\n');

describe('pasteIntoTable', () => {
  it('replaces an empty grid with a pasted table including its header', () => {
    const t = pasteIntoTable(null, 'date\tX\n2001Q1\t5\n', null);
    expect(Object.keys(t.columns)).toEqual(['X']);
    expect(t.dates).toEqual(['2001Q1']);
  });

  it('fills cells from the top-left cell too, skipping a header row, and never replaces the table', () => {
    const t = pasteIntoTable(base(), 'date,C\n1999Q4,9\n', { row: 0, field: DATE_FIELD });
    expect(t.names).toEqual(['A', 'B']);
    expect(t.dates).toEqual(['1999Q4', '2000Q2']);
    expect(t.columns.A).toEqual([9, 3]);
  });

  it('puts values pasted from a read-only column into new columns, named by a copied header', () => {
    const t = pasteIntoTable(base(), 'Shock\n0.5\n0.7\n', { row: 0, field: NEW_COLUMN }, ['Shock']);
    expect(t.names).toEqual(['A', 'B', 'Shock 2']);
    expect(t.columns['Shock 2']).toEqual([0.5, 0.7]);
    const u = pasteIntoTable(base(), '5\t6\n', { row: 1, field: NEW_COLUMN });
    expect(u.names).toEqual(['A', 'B', 'New series', 'New series 2']);
    expect(u.columns['New series 2']).toEqual([null, 6]);
  });

  it('asks for a cell when none is selected', () => {
    expect(() => pasteIntoTable(base(), 'date,C\n1999Q4,9\n', null)).toThrow(/Click the cell to paste into/);
  });

  it('fills cells from the anchor like a spreadsheet and adds rows', () => {
    const t = pasteIntoTable(base(), '7\t8\t99\n9\t10\t99\n', { row: 1, field: 'A' });
    expect(t.columns.A).toEqual([1, 7, 9]);
    expect(t.columns.B).toEqual([2, 8, 10]);
    expect(t.dates).toEqual(['2000Q1', '2000Q2', '']);
  });

  it('pastes dates into the date column and treats NA as missing', () => {
    const t = pasteIntoTable(base(), '2000Q3\tNA\n', { row: 1, field: DATE_FIELD });
    expect(t.dates[1]).toBe('2000Q3');
    expect(t.columns.A[1]).toBeNull();
  });

  it('rejects text in a number column', () => {
    expect(() => pasteIntoTable(base(), 'abc\n', { row: 0, field: 'A' })).toThrow(/not a number/);
  });
});

describe('helpers', () => {
  it('detects header rows', () => {
    expect(startsWithHeader([['date', 'GDP']], true)).toBe(true);
    expect(startsWithHeader([['2000Q1', '1.5', '']], true)).toBe(false);
  });

  it('sets single cells', () => {
    expect(setCell(base(), 0, 'B', 5).columns.B).toEqual([5, 4]);
    expect(setCell(base(), 0, 'B', Number.NaN).columns.B[0]).toBeNull();
    expect(setCell(base(), 1, DATE_FIELD, '2000Q3').dates).toEqual(['2000Q1', '2000Q3']);
  });
});

describe('changedRows', () => {
  const base: Table = { dateColumn: 'date', dates: ['2000Q1', '2000Q2'], names: ['y'], columns: { y: [1, 2] } };

  it('finds edited and added rows', () => {
    const after: Table = { ...base, dates: [...base.dates, '2000Q3'], columns: { y: [1, 5, 3] } };
    expect(changedRows(base, after)).toEqual([1, 2]);
  });

  it('treats a new table or new columns as all rows changed', () => {
    expect(changedRows(null, base)).toEqual([0, 1]);
    expect(changedRows(base, { ...base, names: ['z'], columns: { z: [1, 2] } })).toEqual([0, 1]);
  });

  it('finds nothing when the paste changed nothing', () => {
    expect(changedRows(base, { ...base, columns: { y: [1, 2] } })).toEqual([]);
  });
});

describe('hasDateColumn', () => {
  it('tells a table with dates from values alone', () => {
    expect(hasDateColumn('date\tX\n2001Q1\t5\n', 'q')).toBe(true);
    expect(hasDateColumn('2000.25,5\n2000.5,6\n', 'q')).toBe(true);
    expect(hasDateColumn('0.5\n0.7\n', 'q')).toBe(false);
    expect(hasDateColumn('0.5\t1.2\n0.7\t1.4\n', 'q')).toBe(false);
    expect(hasDateColumn('Shock\tGDP\n0.5\t1.2\n', 'q')).toBe(false);
  });
});
