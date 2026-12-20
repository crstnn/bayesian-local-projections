import { describe, expect, it } from 'vitest';
import type { Table } from './csv';
import { columnRoles, newSpec, orderedSpecs, renameColumn, setColumnRole, sourceLabel, syncSpecsToTable } from './sources';

function table(names: string[]): Table {
  return { dateColumn: 'date', dates: ['2000Q1', '2000Q2'], names, columns: Object.fromEntries(names.map((n) => [n, [1, 2]])) };
}

describe('pasted columns and series', () => {
  it('gives a first paste default roles: shock, then responses, then controls', () => {
    const t = table(['shock', 'a', 'b', 'c', 'd', 'x1', 'x2']);
    const roles = columnRoles(syncSpecsToTable([], t, true), t);
    expect(roles).toEqual({ shock: 'shock', a: 'response', b: 'response', c: 'response', d: 'response',
                            x1: 'control', x2: 'control' });
  });

  it('leaves columns beyond the limits unused', () => {
    const names = Array.from({ length: 13 }, (_, i) => `c${i}`);
    const roles = columnRoles(syncSpecsToTable([], table(names), true), table(names));
    expect(Object.values(roles).filter((r) => r === 'control')).toHaveLength(5);
    expect([roles.c11, roles.c12]).toEqual(['unused', 'unused']);
  });

  it('keeps roles on a new paste, drops removed columns and leaves new ones unused', () => {
    const first = table(['shock', 'gdp', 'cpi']);
    const specs = setColumnRole(syncSpecsToTable([], first, true), 'cpi', 'control');
    const next = table(['shock', 'cpi', 'oil']);  // gdp removed, oil new
    const synced = syncSpecsToTable(specs, next, false);
    expect(columnRoles(synced, next)).toEqual({ shock: 'shock', cpi: 'control', oil: 'unused' });
  });

  it('counts the FRED series already there when it gives a first paste its roles', () => {
    const fredShock = { ...newSpec('fred', 'RR', '', 'shock'), fredId: 'RR' };
    const t = table(['gdp', 'cpi']);
    const roles = columnRoles(syncSpecsToTable([fredShock], t, true), t);
    expect(roles).toEqual({ gdp: 'response', cpi: 'response' });
  });

  it('starts a file that replaces the data afresh, with one series per column, keeping FRED series', () => {
    const fred = { ...newSpec('fred', 'GDPC1', '', 'control'), fredId: 'GDPC1' };
    const first = table(['gdp', 'cpi']);
    const specs = [...setColumnRole(syncSpecsToTable([], first, true), 'cpi', 'control'), fred];
    const replacement = table(['gdp', 'cpi', 'oil']);
    const synced = syncSpecsToTable(specs, replacement, true);
    expect(synced.filter((s) => s.source === 'upload').map((s) => s.column)).toEqual(['gdp', 'cpi', 'oil']);
    expect(columnRoles(synced, replacement)).toEqual({ gdp: 'shock', cpi: 'response', oil: 'response' });
    expect(synced).toContain(fred);
  });

  it('gives no default roles to a later paste or edit, even when every column is unused', () => {
    const t = table(['shock', 'gdp']);
    expect(syncSpecsToTable([], t, false)).toEqual([]);
  });

  it('keeps FRED series when the pasted data changes or is cleared', () => {
    const fred = { ...newSpec('fred', 'GDPC1'), fredId: 'GDPC1' };
    const t = table(['shock', 'ocr']);
    const specs = [...syncSpecsToTable([], t, true), fred];
    expect(syncSpecsToTable(specs, null, false)).toEqual([fred]);
  });

  it('gives each column at most one series', () => {
    const t = table(['shock', 'ocr']);
    let specs = syncSpecsToTable([], t, true);
    specs = setColumnRole(specs, 'ocr', 'control');
    specs = setColumnRole(specs, 'ocr', 'response');
    expect(specs.filter((s) => s.column === 'ocr')).toHaveLength(1);
    expect(columnRoles(setColumnRole(specs, 'ocr', 'unused'), t).ocr).toBe('unused');
  });

  it('keeps a series settings when only its role changes', () => {
    const t = table(['shock', 'gdp']);
    const specs = syncSpecsToTable([], t, true).map((s) => (s.column === 'gdp' ? { ...s, name: 'Real GDP', units: 'log' } : s));
    const gdp = setColumnRole(specs, 'gdp', 'control').find((s) => s.column === 'gdp')!;
    expect(gdp).toMatchObject({ name: 'Real GDP', units: 'log', role: 'control' });
  });

  it('orders series like the data panel: columns left to right, then FRED', () => {
    const t = table(['b', 'a']);
    const fred = { ...newSpec('fred', 'X'), fredId: 'X' };
    const specs = [fred, newSpec('upload', 'a', 'a'), newSpec('upload', 'b', 'b', 'shock')];
    expect(orderedSpecs(specs, t).map((s) => s.name)).toEqual(['b', 'a', 'X']);
  });

  it('describes where each series comes from', () => {
    expect(sourceLabel(newSpec('upload', 'OCR', 'OCR'))).toBe('Your data · column OCR');
    expect(sourceLabel({ ...newSpec('fred', 'g'), fredId: 'gdpc1' })).toBe('FRED · GDPC1');
  });

  it('renames a column everywhere: data, role and the series name, in place', () => {
    const t = table(['shock', 'gdp', 'cpi']);
    const specs = syncSpecsToTable([], t, true).map((s) => (s.column === 'gdp' ? { ...s, units: 'log' } : s));
    const out = renameColumn(t, specs, 'gdp', ' Real GDP ');
    if ('error' in out) throw new Error(out.error);
    expect(Object.keys(out.table.columns)).toEqual(['shock', 'Real GDP', 'cpi']);
    expect(out.specs.find((s) => s.column === 'Real GDP')).toMatchObject({ name: 'Real GDP', units: 'log', role: 'response' });
    expect(columnRoles(out.specs, out.table)['Real GDP']).toBe('response');
  });

  it('refuses empty or clashing names', () => {
    const t = table(['shock', 'gdp']);
    const fred = { ...newSpec('fred', 'FEDFUNDS'), fredId: 'FEDFUNDS' };
    const specs = [...syncSpecsToTable([], t, true), fred];
    expect(renameColumn(t, specs, 'gdp', '  ')).toEqual({ error: 'A column needs a name.' });
    expect(renameColumn(t, specs, 'gdp', 'shock')).toMatchObject({ error: expect.stringContaining("'shock'") });
    expect(renameColumn(t, specs, 'gdp', 'FEDFUNDS')).toMatchObject({ error: expect.stringContaining('FEDFUNDS') });
  });
});
