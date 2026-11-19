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

  it('says an empty file is empty', () => {
    expect(() => parseTable('')).toThrow(/nothing to read/);
    expect(() => parseTable('﻿ \r\n')).toThrow(/nothing to read/);
  });
});

describe('number cells', () => {
  it('reads dot decimals with comma thousands separators', async () => {
    const { parseNumber } = await import('./csv');
    expect(parseNumber('1,234.5', 'x', 2)).toBe(1234.5);
    expect(parseNumber('-12,345', 'x', 2)).toBe(-12345);
    expect(() => parseNumber('1,5', 'x', 2)).toThrow(/mixes decimal marks/);
  });

  it('reads comma decimals when told to', async () => {
    const { parseNumber } = await import('./csv');
    expect(parseNumber('1,5', 'x', 2, ',')).toBe(1.5);
    expect(parseNumber('-0,25', 'x', 2, ',')).toBe(-0.25);
    expect(parseNumber('1.234,5', 'x', 2, ',')).toBe(1234.5);
    expect(parseNumber('12', 'x', 2, ',')).toBe(12);
  });

  it('accepts Unicode minus signs and spaces used as thousands separators', async () => {
    const { parseNumber } = await import('./csv');
    expect(parseNumber('\u22121.5', 'x', 2)).toBe(-1.5);
    expect(parseNumber('1\u00A0234.5', 'x', 2)).toBe(1234.5);
    expect(parseNumber('1\u202F234,5', 'x', 2, ',')).toBe(1234.5);
  });
});

describe('decimal mark detection', () => {
  it('picks commas only when a cell cannot be a thousands separator', async () => {
    const { detectDecimalMark } = await import('./csv');
    expect(detectDecimalMark(['1,5', '2', ''])).toBe(',');
    expect(detectDecimalMark(['1.234,5', '7'])).toBe(',');
    expect(detectDecimalMark(['1,234', '5'])).toBe('.');       // ambiguous: one thousand two hundred and thirty-four
    expect(detectDecimalMark(['1,234.5', '0.25'])).toBe('.');
    expect(detectDecimalMark(['NA', '#N/A'])).toBe('.');
  });
});

describe('text from any OS or app', () => {
  const rows = [['date', 'a', 'b'], ['2000Q1', '1.5', '2'], ['2000Q2', '3', '4.25']];
  const variants: [string, string][] = [
    ['Windows (\\r\\n)', rows.map((r) => r.join('\t')).join('\r\n') + '\r\n'],
    ['macOS and Linux (\\n)', rows.map((r) => r.join('\t')).join('\n') + '\n'],
    ['classic Mac (\\r)', rows.map((r) => r.join('\t')).join('\r') + '\r'],
    ['byte-order mark', '\uFEFF' + rows.map((r) => r.join(',')).join('\r\n')],
    ['trailing empty column', rows.map((r) => r.join('\t') + '\t').join('\n')],
    ['semicolons', rows.map((r) => r.join(';')).join('\n')],
  ];
  it.each(variants)('reads %s the same way', async (_, text) => {
    const { parseTable } = await import('./csv');
    expect(parseTable(text)).toEqual({ dateColumn: 'date', dates: ['2000Q1', '2000Q2'], names: ['a', 'b'], columns: { a: [1.5, 3], b: [2, 4.25] } });
  });

  it('reads decimal commas from a European-locale spreadsheet', async () => {
    const { parseTable } = await import('./csv');
    const text = 'date\ta\tb\r\n2000Q1\t1,5\t2\r\n2000Q2\t1.234,5\t-0,25\r\n';
    expect(parseTable(text).columns).toEqual({ a: [1.5, 1234.5], b: [2, -0.25] });
  });
});
