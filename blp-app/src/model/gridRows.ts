import type { Table } from './csv';
import { parsePeriod, periodLabel } from './periods';
import type { Frequency } from '../types';

/** A FRED series shown in the data table (raw values at the chosen frequency). */
export interface FredColumn {
  key: string;
  start: number;            // period index of values[0]
  values: (number | null)[];
}

/** One row of the data table. Rows from the pasted table keep their order and
 * stay editable; rows only FRED series reach (before or after the pasted dates,
 * or every row when nothing is pasted) are read-only. */
export interface GridRow {
  id: string;
  date: string;             // as entered (pasted rows) or the period's label (FRED-only rows)
  label: string;            // what the table shows: the period's label when the date can be read, so
                            // 2000.25 and 2000-04-01 both show as 2000Q2 next to FRED's dates
  tableRow: number | null;  // index in the pasted table, or null for a FRED-only row
  period: number | null;    // period index, when the date can be read
}

export function tablePeriod(date: string, frequency: Frequency): number | null {
  try {
    return parsePeriod(date, frequency);
  } catch {
    return null;
  }
}

/** What a row shows for a date as entered, and the period it stands for. The
 * table uses it for every row, and again for a row whose date was just edited. */
export function dateOf(date: string, frequency: Frequency): Pick<GridRow, 'label' | 'period'> {
  const period = tablePeriod(date, frequency);
  return { label: period === null ? date : periodLabel(period, frequency), period };
}

export function gridRows(table: Table | null, fred: FredColumn[], frequency: Frequency): GridRow[] {
  const fredPeriods = fred.flatMap((f) => {
    const valid = f.values.map((v, i) => (v === null || !Number.isFinite(v) ? null : f.start + i)).filter((p) => p !== null);
    return valid.length ? [Math.min(...valid), Math.max(...valid)] : [];
  });
  const fredFirst = fredPeriods.length ? Math.min(...fredPeriods) : null;
  const fredLast = fredPeriods.length ? Math.max(...fredPeriods) : null;
  const fredRows = (from: number, to: number): GridRow[] => {
    const rows: GridRow[] = [];
    for (let p = from; p <= to; p += 1) {
      const label = periodLabel(p, frequency);
      rows.push({ id: `p${p}`, date: label, label, tableRow: null, period: p });
    }
    return rows;
  };

  if (!table) return fredFirst === null || fredLast === null ? [] : fredRows(fredFirst, fredLast);

  const own = table.dates.map((d, i): GridRow => ({ id: `t${i}`, date: d, tableRow: i, ...dateOf(d, frequency) }));
  const known = own.map((r) => r.period).filter((p): p is number => p !== null);
  if (fredFirst === null || fredLast === null || !known.length) return own;
  const first = Math.min(...known);
  const last = Math.max(...known);
  return [...fredRows(fredFirst, first - 1), ...own, ...fredRows(last + 1, fredLast)];
}

/** The date ranges (first and last label) of the rows only FRED series reach,
 * before and after the pasted rows. Empty when nothing is pasted: then every
 * row is FRED's and there is nothing to tell apart. */
export function fredOnlyRanges(rows: GridRow[]): [string, string][] {
  if (!rows.some((r) => r.tableRow !== null)) return [];
  const ranges: [string, string][] = [];
  let open: GridRow | null = null;
  rows.forEach((r, i) => {
    if (r.tableRow !== null) return;
    open ??= r;
    if (i === rows.length - 1 || rows[i + 1].tableRow !== null) {
      ranges.push([open.label, r.label]);
      open = null;
    }
  });
  return ranges;
}

/** A FRED series' value in a row (null where it has none). */
export function fredValue(f: FredColumn, period: number | null): number | null {
  if (period === null) return null;
  const v = f.values[period - f.start];
  return v === undefined || v === null || !Number.isFinite(v) ? null : v;
}

/** The position of the first column that is new in `after`, or -1 when no
 * column was added (the same columns, fewer, or only a rename). A column added
 * to a wide table lands out of sight on the right, so the table scrolls to it. */
export function addedColumnIndex(before: string[], after: string[]): number {
  if (after.length <= before.length) return -1;
  return after.findIndex((field) => !before.includes(field));
}

/** Grid row id → pasted table row index (null for FRED-only rows). */
export function tableRowOf(id: string | number): number | null {
  const m = /^t(\d+)$/.exec(String(id));
  return m ? Number(m[1]) : null;
}
