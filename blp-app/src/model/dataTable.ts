import type { AssembledSeries, Dataset, Role, Transform } from '../types';

export interface TableColumn {
  key: string;
  name: string;
  role: Role;
  units: string;
  /** e.g. "FRED GDPC1 · log × 100 · 4-period difference" or "Uploaded" */
  source: string;
}

export interface TableRow {
  id: number;
  period: string;
  inSample: boolean;
  values: Record<string, number>;
}

export interface TableModel {
  columns: TableColumn[];
  rows: TableRow[];
}

export const ROLE_LABEL: Record<Role, string> = {
  shock: 'Shock',
  response: 'Response',
  control: 'Control',
};
const ROLE_ORDER: Role[] = ['shock', 'response', 'control'];

const SCALE: Record<Transform['p_code'], string> = { np: '', p1: '× 100', p4: '× 400', p12: '× 1200' };
const DIFF: Record<Transform['d_code'], string> = {
  nd: '', d1: '1-period difference', d4: '4-period difference', d12: '12-period difference',
};

/** Plain-language transform, matching the labels on the Data step. */
export function describeTransform(t: Partial<Transform> | undefined): string {
  if (!t) return '';
  const level = [t.take_log ? 'log' : '', SCALE[t.p_code ?? 'np']].filter(Boolean).join(' ');
  return [level, DIFF[t.d_code ?? 'nd']].filter(Boolean).join(' · ');
}

export function describeSource(s: AssembledSeries): string {
  const meta = s.meta as { fred_id?: string; transform?: Transform };
  const origin = s.source === 'fred' ? `FRED ${meta.fred_id ?? ''}`.trim() : 'Uploaded';
  return [origin, describeTransform(meta.transform)].filter(Boolean).join(' · ');
}

/** Rows are every aligned period (the server's common sample); rows outside
 * the chosen start/end are flagged so the table can de-emphasise them. */
export function buildTableModel(dataset: Dataset, start: string, end: string): TableModel {
  const ordered = [...dataset.series].sort((a, b) => ROLE_ORDER.indexOf(a.role) - ROLE_ORDER.indexOf(b.role));
  const columns = ordered.map((s) => ({
    key: s.id, name: s.name, role: s.role, units: s.units, source: describeSource(s),
  }));
  const i0 = dataset.periods.indexOf(start);
  const i1 = dataset.periods.indexOf(end);
  const rows = dataset.periods.map((period, i) => ({
    id: i,
    period,
    inSample: i0 >= 0 && i1 >= i0 && i >= i0 && i <= i1,
    values: Object.fromEntries(ordered.map((s) => [s.id, s.values[i]])),
  }));
  return { columns, rows };
}

function csvCell(v: string | number): string {
  const s = String(v);
  return /[",\n]/.test(s) ? `"${s.replace(/"/g, '""')}"` : s;
}

/** CSV with a header row of names and a second row describing role and
 * source, so an exported file records exactly what was estimated. */
export function tableCsv(model: TableModel, sampleOnly: boolean): string {
  const rows = sampleOnly ? model.rows.filter((r) => r.inSample) : model.rows;
  const lines = [
    ['date', ...model.columns.map((c) => c.name)],
    ['', ...model.columns.map((c) => `${ROLE_LABEL[c.role]}: ${c.source}${c.units ? ` (${c.units})` : ''}`)],
    ...rows.map((r) => [r.period, ...model.columns.map((c) => r.values[c.key])]),
  ];
  return lines.map((l) => l.map(csvCell).join(',')).join('\n') + '\n';
}
