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

/** Roles for the columns of a first paste, in order: the shock, then responses
 * up to their limit, then controls up to theirs, counting the roles that the
 * series already there (from FRED) take; later columns start unused. */
export function defaultColumnRoles(columnCount: number, existing: SeriesSpec[]): ColumnRole[] {
  const taken = (role: Role) => existing.filter((spec) => spec.role === role).length;
  let shocksLeft = 1 - taken('shock');
  let responsesLeft = MAX_RESPONSES - taken('response');
  let controlsLeft = MAX_CONTROLS - taken('control');
  return Array.from({ length: columnCount }, (): ColumnRole => {
    if (shocksLeft > 0) { shocksLeft -= 1; return 'shock'; }
    if (responsesLeft > 0) { responsesLeft -= 1; return 'response'; }
    if (controlsLeft > 0) { controlsLeft -= 1; return 'control'; }
    return 'unused';
  });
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
 * rest keep their settings, and new columns start unused. Data that replaces
 * everything (`isFirstData`: a first paste, or a file) starts its
 * columns afresh with default roles, keeping only the FRED series. */
export function syncSpecsToTable(specs: SeriesSpec[], table: Table | null, isFirstData: boolean): SeriesSpec[] {
  const names = table ? table.names : [];
  const kept = specs.filter((s) => s.source !== 'upload' || names.includes(s.column));
  if (!table || !isFirstData) return kept;
  const fredSpecs = specs.filter((s) => s.source !== 'upload');
  const roles = defaultColumnRoles(names.length, fredSpecs);
  return [...fredSpecs, ...names.flatMap((column, index) => {
    const role = roles[index];
    return role === 'unused' ? [] : [newSpec('upload', column, column, role)];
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

/** What the Data step says when the series' roles are not yet usable (none: an empty list). */
export function roleProblems(specs: SeriesSpec[], proxiedKey: string | null): string[] {
  const countWithRole = (role: Role) => specs.filter((spec) => spec.role === role).length;
  const responseCount = countWithRole('response');
  const transitionCount = countWithRole('transition');
  const proxiedIsAResponse = specs.some((spec) => spec.key === proxiedKey && spec.role === 'response');
  const names = specs.map((spec) => spec.name.trim());

  const problems: string[] = [];
  if (countWithRole('shock') !== 1) problems.push('Mark exactly one series as the shock / proxy.');
  if (responseCount < 1 || responseCount > MAX_RESPONSES) {
    problems.push(`Choose between 1 and ${MAX_RESPONSES} response variables.`);
  }
  if (countWithRole('control') > MAX_CONTROLS) {
    problems.push(`Choose at most ${MAX_CONTROLS} block exogenous controls.`);
  }
  if (transitionCount > 1) {
    problems.push('Mark at most one series as the transition variable; leave other candidates as Not used.');
  }
  if (proxiedKey && !proxiedIsAResponse) problems.push('The proxied variable must be one of the responses.');
  if (transitionCount === 1 && !proxiedKey) {
    problems.push('The state-dependent model needs a proxied response variable: choose Proxied on one of the responses.');
  }
  if (names.some((name) => !name)) problems.push('Give every series a name.');
  if (new Set(names).size !== names.length) problems.push('Series names must be distinct.');
  if (specs.some((spec) => spec.source === 'fred' && !spec.fredId.trim())) {
    problems.push('Enter a FRED ID for every FRED series.');
  }
  if (specs.some((spec) => spec.source === 'upload' && !spec.column)) {
    problems.push('Choose a data column for every uploaded series.');
  }
  return problems;
}

/** Why a name can't be used (or null): every column and series has its own name.
 * `exceptKey` is the series being renamed, which may keep its name. */
export function nameProblem(name: string, table: Table | null, specs: SeriesSpec[],
                            exceptKey: string | null): string | null {
  const trimmed = name.trim();
  if (!trimmed) return 'A series needs a name.';
  const isColumnName = (table ? table.names : []).includes(trimmed);
  const isOtherSeriesName = specs.some((spec) => spec.key !== exceptKey && spec.name.trim() === trimmed);
  return isColumnName || isOtherSeriesName ? `There is already a series called '${trimmed}'.` : null;
}

/** '1 shock · 4 responses · 3 controls · transition variable', or what is needed when there are no series. */
export function roleSummary(specs: SeriesSpec[]): string {
  if (!specs.length) return `1 shock, 1 to ${MAX_RESPONSES} responses, up to ${MAX_CONTROLS} controls.`;
  const countWithRole = (role: Role) => specs.filter((spec) => spec.role === role).length;
  const counted = (role: Role) => {
    const count = countWithRole(role);
    return `${count} ${role}${count === 1 ? '' : 's'}`;
  };
  const parts = [counted('shock'), counted('response'), counted('control')];
  if (countWithRole('transition')) parts.push('transition variable');
  return parts.join(' · ');
}

/** Remove a pasted column and the series that used it; the other columns keep
 * their roles. The table is null once its last column is gone. */
export function removeColumn(table: Table, specs: SeriesSpec[], column: string):
  { table: Table | null; specs: SeriesSpec[] } {
  const remainingNames = table.names.filter((name) => name !== column);
  const remainingColumns = Object.fromEntries(remainingNames.map((name) => [name, table.columns[name]]));
  return {
    table: remainingNames.length ? { ...table, names: remainingNames, columns: remainingColumns } : null,
    specs: specs.filter((spec) => !(spec.source === 'upload' && spec.column === column)),
  };
}

/** A new, empty column at the right, named 'New series' (or 'New series 2', ...).
 * Without a table yet, the new one takes `datesWithoutTable` (the FRED series' dates). */
export function addEmptyColumn(table: Table | null, datesWithoutTable: string[], specs: SeriesSpec[]): Table {
  const base: Table = table ?? { dateColumn: 'date', dates: datesWithoutTable, names: [], columns: {} };
  let name = 'New series';
  for (let suffix = 2; nameProblem(name, base, specs, null); suffix += 1) name = `New series ${suffix}`;
  const emptyValues = base.dates.map(() => null);
  return { ...base, names: [...base.names, name], columns: { ...base.columns, [name]: emptyValues } };
}
