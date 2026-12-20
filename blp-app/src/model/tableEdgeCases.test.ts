import { describe, expect, it } from 'vitest';
import { seriesFromColumn } from './assemble';
import { parseTable } from './csv';
import { DATE_FIELD, pasteIntoTable } from './gridPaste';
import { parsePeriod } from './periods';
import { syncSpecsToTable } from './sources';

// Data people paste in practice: each case once made the table lose or
// misplace data, or stop with an unclear message.

describe('pasted tables', () => {
  it('reads a paste without a header row as data, naming the columns', () => {
    const t = parseTable('2000Q1\t1.2\t3\n2000Q2\t1.3\t4');
    expect(t.names).toEqual(['Series 1', 'Series 2']);
    expect(t.dates).toEqual(['2000Q1', '2000Q2']);
    expect(t.columns['Series 1']).toEqual([1.2, 1.3]);
  });

  it('still reads a header of years as a header', () => {
    expect(parseTable('date,2019,2020\n2000Q1,1,2').names).toEqual(['2019', '2020']);
  });

  it('keeps a first data row with missing values as data', () => {
    expect(parseTable('2000Q1\tNA\t2\n2000Q2\t1.6\t3').dates).toEqual(['2000Q1', '2000Q2']);
    expect(parseTable('2000Q1\t\t\n2000Q2\t1.6\t3').dates).toEqual(['2000Q1', '2000Q2']);
  });

  it('reports a mistyped date in the first row instead of taking the row as names', () => {
    expect(parseTable('2001Q5\t1\n2001Q6\t2').dates).toEqual(['2001Q5', '2001Q6']);  // flagged later as dates
  });

  it('keeps columns with number-like names in their place, so default roles follow the columns', () => {
    const t = parseTable('date,rate,1,2\n2000Q1,5,1,2\n2000Q2,6,3,4');
    expect(t.names).toEqual(['rate', '1', '2']);
    expect(syncSpecsToTable([], t, true).map((s) => [s.column, s.role]))
      .toEqual([['rate', 'shock'], ['1', 'response'], ['2', 'response']]);
  });

  it('reads placeholder dashes, NULL and spreadsheet error cells as missing values', () => {
    const cells = ['-', '–', '—', 'NULL', '#DIV/0!', '#VALUE!', '#N/A N/A'];
    const t = parseTable(['date,x', ...cells.map((c, i) => `${2000 + i}Q1,${c}`)].join('\n'));
    expect(t.columns.x).toEqual(cells.map(() => null));
  });
});

describe('pastes into an existing table', () => {
  const t = parseTable('date,a,b\n2000Q1,1,10\n2000Q2,2,20');

  it('adds columns for cells past the last one instead of dropping them', () => {
    const next = pasteIntoTable(t, '5\t50\t500', { row: 0, field: 'a' });
    expect(next.names).toEqual(['a', 'b', 'New series']);
    expect(next.columns['New series']).toEqual([500, null]);
  });

  it('adds rows below the last one', () => {
    const next = pasteIntoTable(t, '3\n4', { row: 2, field: 'a' });
    expect(next.columns.a).toEqual([1, 2, 3, 4]);
    expect(next.dates).toEqual(['2000Q1', '2000Q2', '', '']);
  });

  it('skips a header row pasted at the top-left cell instead of replacing the table', () => {
    expect(pasteIntoTable(t, 'date\tc\n2000Q1\t7', { row: 0, field: DATE_FIELD }).columns.a).toEqual([7, 2]);
    expect(pasteIntoTable(t, 'date\t2019\n2000Q1\t7', { row: 0, field: DATE_FIELD }).columns.a).toEqual([7, 2]);
  });

  it('fills cells from the top-left cell when the paste has no header', () => {
    const next = pasteIntoTable(t, '2000Q1\t5\t50', { row: 0, field: DATE_FIELD });
    expect(next.names).toEqual(['a', 'b']);
    expect(next.columns.a).toEqual([5, 2]);
  });

  it('skips a header copied with a column of values', () => {
    expect(pasteIntoTable(t, 'GDP\n5\n6', { row: 0, field: 'a' }).columns.a).toEqual([5, 6]);
    expect(pasteIntoTable(t, 'date\tGDP\n2001Q1\t5', { row: 1, field: DATE_FIELD }).dates).toEqual(['2000Q1', '2001Q1']);
  });

  it('reports a mistyped value rather than dropping it as a header', () => {
    expect(() => pasteIntoTable(t, '1..5', { row: 0, field: 'a' })).toThrow(/not a number/);
  });
});

describe('dates', () => {
  it.each([
    ['Q2 2000', 'q', '2000Q2'], ['Q2-2000', 'q', '2000Q2'], ['2000:2', 'q', '2000Q2'], ['2000:04', 'm', '2000-04'],
    ['Apr 2000', 'm', '2000-04'], ['April 2000', 'm', '2000-04'], ['Apr-2000', 'q', '2000Q2'], ['Sept 2000', 'm', '2000-09'],
  ] as const)('reads %s at frequency %s as %s', (text, freq, label) => {
    expect(parsePeriod(text, freq)).toBe(parsePeriod(label, freq));
  });

  it('refuses day/month dates with slashes, which differ by country, and says what works', () => {
    expect(() => parsePeriod('01/04/2000', 'q')).toThrow(/Use dates like 2000Q2/);
    expect(() => parsePeriod('Marx 2000', 'm')).toThrow(/Unrecognised date/);
    expect(() => parsePeriod('2000:5', 'q')).toThrow(/Unrecognised date/);
    expect(() => parsePeriod('36526', 'q')).toThrow(/Use dates like 2000Q2/);  // a spreadsheet's date number
  });

  it('names the row when a value has no date', () => {
    expect(() => seriesFromColumn(['2000Q1', '2000Q2', ''], [1, 2, 3], 'q', 'x'))
      .toThrow("'x' has a value in a row with no date (after 2000Q2).");
  });

  it('stops annual data instead of spreading it over quarters or months', () => {
    expect(() => seriesFromColumn(['2000', '2001', '2002'], [1, 2, 3], 'q', 'x')).toThrow(/a year apart/);
    expect(() => seriesFromColumn(['2000-01', '2001-01', '2002-01'], [1, 2, 3], 'm', 'x')).toThrow(/a year apart/);
  });
});
