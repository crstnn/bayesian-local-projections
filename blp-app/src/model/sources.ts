import type { Table } from './csv';
import { MAX_CONTROLS, MAX_RESPONSES } from './options';
import type { Role, SeriesSpec, Source, Transform } from '../types';

/** A pasted column's role, or 'unused' when it isn't part of the model. */
export type ColumnRole = Role | 'unused';

const NO_TRANSFORM: Transform = { take_log: false, p_code: 'np', d_code: 'nd' };

let keyCounter = 0;
export function newSpec(source: Source, name: string, column = '', role: Role = 'response'): SeriesSpec {
  keyCounter += 1;
  return { key: `s${Date.now().toString(36)}${keyCounter}`, name, role, source, fredId: '', column, units: '',
    transform: { ...NO_TRANSFORM }, impactSign: 0 };
}

/** Roles for a first paste: the first column is the shock, then responses
 * up to their limit, then controls up to theirs; later columns start unused. */
export function defaultColumnRole(index: number): ColumnRole {
  if (index === 0) return 'shock';
  if (index <= MAX_RESPONSES) return 'response';
  return index <= MAX_RESPONSES + MAX_CONTROLS ? 'control' : 'unused';
}

/** The role of each pasted column, from the series that use it. */
export function columnRoles(specs: SeriesSpec[], table: Table | null): Record<string, ColumnRole> {
  const roles: Record<string, ColumnRole> = {};
  for (const c of table ? table.names : []) {
    roles[c] = specs.find((s) => s.source === 'upload' && s.column === c)?.role ?? 'unused';
  }
  return roles;
}

/** Give a pasted column a role: adds its series, changes its role, or removes
 * it ('unused'). Each column feeds at most one series. */
export function setColumnRole(specs: SeriesSpec[], column: string, role: ColumnRole): SeriesSpec[] {
  const existing = specs.find((s) => s.source === 'upload' && s.column === column);
  if (role === 'unused') return specs.filter((s) => s !== existing);
  if (existing) return specs.map((s) => (s === existing ? { ...s, role } : s));
  return [...specs, newSpec('upload', column, column, role)];
}

/** After new or edited data: series of columns that are gone are dropped, the
 * rest keep their settings, and new columns start unused. A first paste (no
 * pasted series yet) gives every column its default role. */
export function syncSpecsToTable(specs: SeriesSpec[], table: Table | null): SeriesSpec[] {
  const names = table ? table.names : [];
  const kept = specs.filter((s) => s.source !== 'upload' || names.includes(s.column));
  if (!table || specs.some((s) => s.source === 'upload')) return kept;
  return [...kept, ...names.flatMap((c, i) => {
    const role = defaultColumnRole(i);
    return role === 'unused' ? [] : [newSpec('upload', c, c, role)];
  })];
}

/** Series in the order the data panel shows them: pasted columns left to
 * right, then FRED series in the order they were added. */
export function orderedSpecs(specs: SeriesSpec[], table: Table | null): SeriesSpec[] {
  const names = table ? table.names : [];
  const pasted = specs.filter((s) => s.source === 'upload')
    .sort((a, b) => names.indexOf(a.column) - names.indexOf(b.column));
  return [...pasted, ...specs.filter((s) => s.source === 'fred')];
}

/** Where a series' data comes from, in words. */
export function sourceLabel(spec: SeriesSpec): string {
  return spec.source === 'fred'
    ? `FRED · ${spec.fredId.trim().toUpperCase() || 'no ID yet'}`
    : `Your data · column ${spec.column}`;
}

/** Rename a pasted column: the header is the series' name, so the column's
 * data, its role and its series' settings move to the new name. Returns an
 * error message instead when the name is empty or already taken. */
export function renameColumn(table: Table, specs: SeriesSpec[], from: string, to: string):
  { table: Table; specs: SeriesSpec[] } | { error: string } {
  const name = to.trim();
  if (name === from) return { table, specs };
  if (!name) return { error: 'A column needs a name.' };
  const taken = table.names.includes(name)
    || specs.some((s) => s.source === 'fred' && s.name.trim() === name);
  if (taken) return { error: `There is already a series called '${name}'.` };
  const names = table.names.map((c) => (c === from ? name : c));
  const columns = Object.fromEntries(names.map((c) => [c, table.columns[c === name ? from : c]]));
  return {
    table: { ...table, names, columns },
    specs: specs.map((s) => (s.source === 'upload' && s.column === from ? { ...s, column: name, name } : s)),
  };
}
