import { detectDecimalMark, parseNumber, parseTable, splitRows, type Table } from './csv';

/** Grid field of the date column (data columns use their header as field). */
export const DATE_FIELD = '__date';

export interface Anchor { row: number; field: string }

/** Split clipboard text from a spreadsheet (tab-separated) or a CSV, from any
 * OS or app: every line ending, a leading byte-order mark and a final newline
 * are handled. */
export function splitClipboard(text: string): string[][] {
  return splitRows(text);
}

const isNumberLike = (cell: string) => {
  try {
    parseNumber(cell, '', 0, detectDecimalMark([cell]));
    return true;
  } catch {
    return false;
  }
};

/** A header row has at least one non-numeric cell after the date column. */
export function looksLikeHeader(row: string[]): boolean {
  return row.length > 1 && row.slice(1).some((c) => c !== '' && !isNumberLike(c));
}

/** Apply a paste the way a spreadsheet does. A paste with a header row into an
 * empty grid, or at the top-left cell, replaces the table; anything else fills
 * cells from the anchor, adding rows as needed (extra columns are ignored). */
export function pasteIntoTable(table: Table | null, text: string, anchor: Anchor | null): Table {
  const rows = splitClipboard(text);
  if (!rows.length) return table ?? parseTable(text);
  const atTopLeft = !anchor || (anchor.row === 0 && anchor.field === DATE_FIELD);
  if (!table || (atTopLeft && looksLikeHeader(rows[0]))) return parseTable(text);
  if (!anchor) return table;

  const fields = [DATE_FIELD, ...Object.keys(table.columns)];
  const first = fields.indexOf(anchor.field);
  if (first < 0) return table;
  // The decimal mark is decided by the numbers alone (not dates like 2000.25)
  const mark = detectDecimalMark(rows.flatMap((cells) => cells.filter((_, j) => fields[first + j] !== DATE_FIELD)));
  const dates = [...table.dates];
  const columns = Object.fromEntries(Object.entries(table.columns).map(([k, v]) => [k, [...v]]));
  rows.forEach((cells, i) => {
    const r = anchor.row + i;
    while (dates.length <= r) {
      dates.push('');
      Object.values(columns).forEach((v) => v.push(null));
    }
    cells.forEach((cell, j) => {
      const field = fields[first + j];
      if (field === undefined) return;
      if (field === DATE_FIELD) dates[r] = cell;
      else columns[field][r] = parseNumber(cell, field, r + 2, mark);
    });
  });
  return { ...table, dates, columns };
}

/** Set one cell (from an edit in the grid). */
export function setCell(table: Table, row: number, field: string, value: string | number | null): Table {
  if (field === DATE_FIELD) {
    const dates = [...table.dates];
    dates[row] = String(value ?? '');
    return { ...table, dates };
  }
  const col = [...table.columns[field]];
  col[row] = typeof value === 'number' && Number.isFinite(value) ? value : null;
  return { ...table, columns: { ...table.columns, [field]: col } };
}

/** Rows that differ between two versions of a table (new rows included), so
 * the grid can highlight what a paste changed. A new set of columns counts as
 * every row changing. */
export function changedRows(before: Table | null, after: Table): number[] {
  const names = Object.keys(after.columns);
  const sameColumns = !!before && names.length === Object.keys(before.columns).length
    && names.every((c) => c in before.columns);
  return after.dates.flatMap((d, i) => {
    if (!before || !sameColumns || i >= before.dates.length || before.dates[i] !== d) return [i];
    return names.some((c) => !Object.is(before.columns[c][i], after.columns[c][i])) ? [i] : [];
  });
}
