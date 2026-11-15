import Papa from 'papaparse';

export interface Table {
  dateColumn: string;
  dates: string[];
  columns: Record<string, (number | null)[]>;
}

/** Parse pasted or uploaded CSV/TSV text. The first column holds dates
 * (e.g. 2000Q2, 2000-04-01, 2000.25); every other column is a series. */
export function parseTable(text: string): Table {
  const parsed = Papa.parse<string[]>(text.trim(), { skipEmptyLines: 'greedy', delimiter: '' });
  if (parsed.errors.length && !parsed.data.length) throw new Error(parsed.errors[0].message);
  const rows = parsed.data.map((r) => r.map((c) => c.trim()));
  if (rows.length < 2) throw new Error('Paste a header row and at least one row of data.');
  const header = rows[0];
  if (header.length < 2) throw new Error('Need a date column and at least one series column.');

  const names = header.map((h, i) => h || `Column ${i + 1}`);
  if (new Set(names).size !== names.length) throw new Error('Column headers must be distinct.');
  const body = rows.slice(1);
  const columns: Table['columns'] = {};
  names.slice(1).forEach((name, j) => {
    columns[name] = body.map((r, i) => parseNumber(r[j + 1], name, i + 2));
  });
  return { dateColumn: names[0], dates: body.map((r) => r[0] ?? ''), columns };
}

export function parseNumber(cell: string | undefined, column: string, line: number): number | null {
  if (cell === undefined || cell === '' || ['.', 'NA', 'NaN', 'nan', '#N/A'].includes(cell)) return null;
  // Commas only as thousands separators (1,234.5); a decimal comma (1,5) would silently become 15.
  if (cell.includes(',') && !/^[-+]?\d{1,3}(,\d{3})+(\.\d*)?([eE][-+]?\d+)?$/.test(cell)) {
    throw new Error(`"${cell}" in column ${column}, line ${line}: use a dot for decimals (commas only between thousands).`);
  }
  const value = Number(cell.replace(/,/g, ''));
  if (!Number.isFinite(value)) throw new Error(`"${cell}" in column ${column}, line ${line} is not a number.`);
  return value;
}
