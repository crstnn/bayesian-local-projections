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
  date: string;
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

export function gridRows(table: Table | null, fred: FredColumn[], frequency: Frequency): GridRow[] {
  const fredPeriods = fred.flatMap((f) => {
    const valid = f.values.map((v, i) => (v === null || !Number.isFinite(v) ? null : f.start + i)).filter((p) => p !== null);
    return valid.length ? [Math.min(...valid), Math.max(...valid)] : [];
  });
  const fredFirst = fredPeriods.length ? Math.min(...fredPeriods) : null;
  const fredLast = fredPeriods.length ? Math.max(...fredPeriods) : null;
  const fredRows = (from: number, to: number): GridRow[] => {
    const rows: GridRow[] = [];
    for (let p = from; p <= to; p += 1) rows.push({ id: `p${p}`, date: periodLabel(p, frequency), tableRow: null, period: p });
    return rows;
  };

  if (!table) return fredFirst === null || fredLast === null ? [] : fredRows(fredFirst, fredLast);

  const own = table.dates.map((d, i): GridRow => ({ id: `t${i}`, date: d, tableRow: i, period: tablePeriod(d, frequency) }));
  const known = own.map((r) => r.period).filter((p): p is number => p !== null);
  if (fredFirst === null || fredLast === null || !known.length) return own;
  const first = Math.min(...known);
  const last = Math.max(...known);
  return [...fredRows(fredFirst, first - 1), ...own, ...fredRows(last + 1, fredLast)];
}

/** A FRED series' value in a row (null where it has none). */
export function fredValue(f: FredColumn, period: number | null): number | null {
  if (period === null) return null;
  const v = f.values[period - f.start];
  return v === undefined || v === null || !Number.isFinite(v) ? null : v;
}

/** Grid row id → pasted table row index (null for FRED-only rows). */
export function tableRowOf(id: string | number): number | null {
  const m = /^t(\d+)$/.exec(String(id));
  return m ? Number(m[1]) : null;
}
