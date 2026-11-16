import { describe, expect, it } from 'vitest';
import type { Dataset, Frequency, SeriesSpec, Transform } from '../types';
import { assembleDataset, type FredSeries } from './assemble';
import { isIdentity } from './transforms';
import { parseTable } from './csv';
import fixture from './__fixtures__/assemble_parity.json';

/** The browser's data pipeline must reproduce the server-side Python pipeline
 * it replaced (fixture: inputs, real FRED series and the Python output). */
interface Case {
  name: string;
  frequency: Frequency;
  csv: string | null;
  specs: { key: string; name: string; role: SeriesSpec['role']; source: SeriesSpec['source'];
           column?: string; fredId?: string; transform: Transform }[];
  fredData: Record<string, FredSeries>;
  expected: Dataset;
}

describe.each(fixture as unknown as Case[])('parity with the previous Python pipeline: $name', (c) => {
  const specs: SeriesSpec[] = c.specs.map((s) => ({
    key: s.key, name: s.name, role: s.role, source: s.source, fredId: s.fredId ?? '', column: s.column ?? '',
    units: '', transform: s.transform, impactSign: 0,
  }));
  const ds = assembleDataset(c.frequency, specs, c.csv ? parseTable(c.csv) : null, (id) => c.fredData[id]);

  it('keeps the same sample', () => {
    expect(ds.periods).toEqual(c.expected.periods);
    expect(ds.available).toEqual(c.expected.available);
  });

  it('produces the same values', () => {
    for (const want of c.expected.series) {
      const got = ds.series.find((s) => s.id === want.id)!;
      expect(got.name).toBe(want.name);
      expect(got.role).toBe(want.role);
      // The old pipeline labelled transformed FRED series with FRED's raw units;
      // now they are left for the user to fill in.
      const spec = c.specs.find((s) => s.key === want.id)!;
      const transformed = spec.source === 'fred' && !isIdentity(spec.transform);
      expect(got.units).toBe(transformed ? '' : want.units);
      expect(got.values).toHaveLength(want.values.length);
      got.values.forEach((v, i) => {
        // Same IEEE doubles; log() may differ in the last bit between libraries
        expect(Math.abs(v - want.values[i])).toBeLessThanOrEqual(1e-12 * Math.max(1, Math.abs(want.values[i])));
      });
    }
  });

  it('gives the same notes (the Python one named no series when a gap set the end)', () => {
    const fixed = c.expected.warnings.filter((w) => !w.endsWith('because of .'));
    for (const w of fixed) expect(ds.warnings).toContain(w);
    expect(ds.warnings.some((w) => w.endsWith('because of .'))).toBe(false);
  });
});
