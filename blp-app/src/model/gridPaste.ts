import { detectDecimalMark, isHeaderRow, isText, parseNumber, parseTable, splitRows, type Table } from './csv';

/** Grid field of the date column (data columns use their header as field). */
export const DATE_FIELD = '__date';

export interface Anchor { row: number; field: string }

/** Split clipboard text from a spreadsheet (tab-separated) or a CSV, from any
 * OS or app: every line ending, a leading byte-order mark and a final newline
 * are handled. */
export function splitClipboard(text: string): string[][] {
  return splitRows(text);
}

/** Whether a pasted block starts with a header row. From the date column, the
 * same rule as for a new table (isHeaderRow). From a series column there is no
 * date to go by: the first row is names only when every filled cell is text
 * and data follows, so a single mistyped value is reported, not dropped. */
export function startsWithHeader(rows: string[][], fromDateColumn: boolean): boolean {
  const first = rows[0] ?? [];
  if (fromDateColumn) return first.length > 1 && isHeaderRow(first);
  return rows.length > 1 && first.some((c) => c !== '') && first.every((c) => c === '' || isText(c));
}

/** Apply a paste the way a spreadsheet does. A paste with a header row into an
 * empty grid, or at the top-left cell, replaces the table; anything else fills
 * cells from the anchor, adding rows as needed and new columns for cells past
 * the last one. */
export function pasteIntoTable(table: Table | null, text: string, anchor: Anchor | null): Table {
  const rows = splitClipboard(text);
  if (!rows.length) return table ?? parseTable(text);
  const atTopLeft = !anchor || (anchor.row === 0 && anchor.field === DATE_FIELD);
  if (!table || (atTopLeft && startsWithHeader(rows, true))) return parseTable(text);
  if (!anchor) return table;
  // A header copied with the cells (e.g. a column with its name) isn't data: skip it
  if (startsWithHeader(rows, anchor.field === DATE_FIELD)) rows.shift();
  if (!rows.length) return table;

  const names = [...table.names];
  const first = [DATE_FIELD, ...names].indexOf(anchor.field);
  if (first < 0) return table;
  const columns = Object.fromEntries(names.map((k) => [k, [...table.columns[k]]]));
  // Cells past the last column go into new columns, named like "Add series → Empty column".
  const width = Math.max(...rows.map((r) => r.length));
  for (let j = names.length + 1; j < first + width; j += 1) {
    let name = 'New series';
    for (let i = 2; name in columns; i += 1) name = `New series ${i}`;
    names.push(name);
    columns[name] = table.dates.map(() => null);
  }
  const fields = [DATE_FIELD, ...names];
  // The decimal mark is decided by the numbers alone (not dates like 2000.25)
  const mark = detectDecimalMark(rows.flatMap((cells) => cells.filter((_, j) => fields[first + j] !== DATE_FIELD)));
  const dates = [...table.dates];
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
  return { ...table, dates, names, columns };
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
  const names = after.names;
  const sameColumns = !!before && names.length === before.names.length && names.every((c) => c in before.columns);
  return after.dates.flatMap((d, i) => {
    if (!before || !sameColumns || i >= before.dates.length || before.dates[i] !== d) return [i];
    return names.some((c) => !Object.is(before.columns[c][i], after.columns[c][i])) ? [i] : [];
  });
}
