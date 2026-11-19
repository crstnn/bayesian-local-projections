import Papa from 'papaparse';

export interface Table {
  dateColumn: string;
  dates: string[];
  /** Column names in the order they appear. Kept apart from `columns` because
   * an object lists integer-like keys ("3", "2019") first, which would reorder
   * the columns (and so their default roles). */
  names: string[];
  columns: Record<string, (number | null)[]>;
}

/** Number style of pasted or uploaded data: '.' (1,234.5) or ',' (1.234,5,
 * as Excel and Sheets copy in many European locales). */
export type DecimalMark = '.' | ',';

/** Cells read as missing values: blanks, the usual NA spellings, dashes used
 * as placeholders, and the error values Excel and Bloomberg put in cells. */
const MISSING = ['', '.', 'NA', 'NaN', 'nan', '#N/A', 'N/A', 'n/a', '-', '–', '—', 'NULL', 'null',
  '#N/A N/A', '#DIV/0!', '#VALUE!', '#REF!', '#NUM!', '#NAME?', '#NULL!'];

/** Clipboard and file text from any OS or app: no byte-order mark, and every
 * line ending (Windows \r\n, macOS and Linux \n, classic Mac \r) as \n. */
export function normalizeText(text: string): string {
  return text.replace(/^\uFEFF/, '').replace(/\r\n?/g, '\n');
}

/** Spaces and signs some apps put inside numbers: non-breaking and thin spaces
 * as thousands separators (fr, ru: "1 234,5"), Unicode minus (Numbers, Word). */
const isMissing = (raw: string, cleaned: string) => MISSING.includes(raw.trim()) || MISSING.includes(cleaned);

function cleanNumber(cell: string): string {
  return cell.replace(/[\u00A0\u2007\u2009\u202F ']/g, '').replace(/[\u2212\u2012\u2013]/g, '-');
}

const DECIMAL_COMMA = /^[-+]?\d+,\d+([eE][-+]?\d+)?$/;     // 1,5   0,25   12,3456
const EURO_THOUSANDS = /^[-+]?\d{1,3}(\.\d{3})+(,\d*)?$/;  // 1.234,5   12.345.678
const US_NUMBER = /^[-+]?(\d{1,3}(,\d{3})+|\d+)(\.\d*)?([eE][-+]?\d+)?$/;

/** Which decimal mark a block of cells uses. Commas count as decimal marks only
 * when some cell can't be a thousands separator (1,5 or 0,25) and no cell has a
 * decimal point; "1,234" alone stays one thousand two hundred and thirty-four. */
export function detectDecimalMark(cells: string[]): DecimalMark {
  let commaDecimal = false;
  for (const raw of cells) {
    const c = cleanNumber(raw);
    if (isMissing(raw, c)) continue;
    if (/\d\.\d/.test(c) && !EURO_THOUSANDS.test(c)) return '.';
    if ((DECIMAL_COMMA.test(c) && !/^[-+]?\d{1,3},\d{3}$/.test(c)) || (EURO_THOUSANDS.test(c) && c.includes(','))) {
      commaDecimal = true;
    }
  }
  return commaDecimal ? ',' : '.';
}

/** Split pasted or uploaded text into trimmed cells (tabs, commas or semicolons). */
export function splitRows(text: string): string[][] {
  const parsed = Papa.parse<string[]>(normalizeText(text).replace(/\n$/, ''), { delimiter: '', skipEmptyLines: false });
  if (parsed.errors.length && !parsed.data.length) throw new Error(parsed.errors[0].message);
  return parsed.data.map((r) => r.map((c) => c.trim()));
}

/** Parse pasted or uploaded CSV/TSV text. The first column holds dates
 * (e.g. 2000Q2, 2000-04-01, 2000.25); every other column is a series. */
export function parseTable(text: string): Table {
  if (!normalizeText(text).trim()) throw new Error('There is nothing to read: the file or the pasted text is empty.');
  let rows = splitRows(normalizeText(text).trim()).filter((r) => r.some((c) => c !== ''));
  if (rows.length < 2) throw new Error('Paste at least two rows, with dates in the first column and one column per series.');
  // A trailing empty column (some spreadsheets copy one) is dropped
  const width = Math.max(...rows.map((r) => r.length));
  const empty = (j: number) => rows.every((r) => (r[j] ?? '') === '');
  let last = width - 1;
  while (last > 0 && empty(last)) last -= 1;
  rows = rows.map((r) => r.slice(0, last + 1));
  if (rows[0].length < 2) throw new Error('Need a date column and at least one series column.');

  // Without a header row the first row is data: name the columns instead of
  // turning that row's date and values into names.
  const hasHeader = isHeaderRow(rows[0]);
  const header = hasHeader ? rows[0] : rows[0].map((_, i) => (i === 0 ? 'date' : `Series ${i}`));
  const names = header.map((h, i) => h || `Column ${i + 1}`);
  if (new Set(names).size !== names.length) throw new Error('Column headers must be distinct.');
  const body = hasHeader ? rows.slice(1) : rows;
  if (!body.length) throw new Error('Paste at least two rows, with dates in the first column and one column per series.');
  const lineOf = (i: number) => i + (hasHeader ? 2 : 1);
  const mark = detectDecimalMark(body.flatMap((r) => r.slice(1)));
  const columns: Table['columns'] = {};
  names.slice(1).forEach((name, j) => {
    columns[name] = body.map((r, i) => parseNumber(r[j + 1], name, lineOf(i), mark));
  });
  return { dateColumn: names[0], dates: body.map((r) => r[0] ?? ''), names: names.slice(1), columns };
}

/** A header row: a series cell holds text (a name), or the date cell has no
 * digits (date, Quarter, or blank). A data row has a date, so a mistyped date
 * (2001Q5) next to numbers stays data and is reported, not taken as names. */
export function isHeaderRow(row: string[]): boolean {
  return row.slice(1).some(isText) || !/\d/.test(row[0] ?? '');
}

/** A cell that is neither a number nor a missing value (NA, blank, #N/A…),
 * such as a series name in a header row. */
export function isText(cell: string): boolean {
  try {
    parseNumber(cell, '', 0, detectDecimalMark([cell]));
    return false;
  } catch {
    return true;
  }
}

export function parseNumber(cell: string | undefined, column: string, line: number,
                            mark: DecimalMark = '.'): number | null {
  if (cell === undefined) return null;
  const c = cleanNumber(cell);
  if (isMissing(cell, c)) return null;
  let plain: string;
  if (mark === ',') {
    if (!DECIMAL_COMMA.test(c) && !EURO_THOUSANDS.test(c) && !/^[-+]?\d+([eE][-+]?\d+)?$/.test(c)) {
      throw new Error(`"${cell}" in column ${column}, line ${line} is not a number.`);
    }
    plain = c.replace(/\./g, '').replace(',', '.');
  } else {
    // Commas only as thousands separators (1,234.5); anything else is ambiguous
    if (c.includes(',') && !US_NUMBER.test(c)) {
      throw new Error(`"${cell}" in column ${column}, line ${line}: mixes decimal marks. Use 1234.5 or 1234,5.`);
    }
    plain = c.replace(/,/g, '');
  }
  const value = Number(plain);
  if (!Number.isFinite(value)) throw new Error(`"${cell}" in column ${column}, line ${line} is not a number.`);
  return value;
}
