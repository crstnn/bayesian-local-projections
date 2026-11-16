import { describe, expect, it } from 'vitest';
import type { SeriesSpec, Transform } from '../types';
import { assembleDataset, seriesFromColumn, type FredSeries } from './assemble';
import { parseTable } from './csv';
import { parsePeriod, periodLabel } from './periods';
import { applyTransform } from './transforms';

const NONE: Transform = { take_log: false, p_code: 'np', d_code: 'nd' };
const spec = (key: string, role: SeriesSpec['role'], extra: Partial<SeriesSpec> = {}): SeriesSpec => ({
  key, name: key, role, source: 'upload', fredId: '', column: key, units: '', transform: NONE, impactSign: 0, ...extra,
});

describe('periods', () => {
  it.each([
    ['2000Q2', 'q', '2000Q2'], ['2000:Q2', 'q', '2000Q2'], ['2000-04-01', 'q', '2000Q2'], ['2000-06', 'q', '2000Q2'],
    [2000.25, 'q', '2000Q2'], ['2000.75', 'q', '2000Q4'], ['2000-05-01', 'm', '2000-05'], ['2000M05', 'm', '2000-05'],
    ['2000Q3', 'm', '2000-07'],
  ] as const)('parses %s at %s as %s', (value, freq, expected) => {
    expect(periodLabel(parsePeriod(value, freq), freq)).toBe(expected);
  });

  it('rejects decimal dates off a boundary', () => {
    expect(() => parsePeriod(2000.3, 'q')).toThrow(/boundary/);
  });
});

describe('transforms', () => {
  it('logs, differences, then scales', () => {
    const out = applyTransform([Math.exp(1), Math.exp(1.5), Math.exp(2.5)], { take_log: true, p_code: 'p4', d_code: 'd1' });
    expect(out[0]).toBeNull();
    expect(out[1]).toBeCloseTo(200);
    expect(out[2]).toBeCloseTo(400);
  });

  it('rejects logs of non-positive values', () => {
    expect(() => applyTransform([1, 0], { ...NONE, take_log: true })).toThrow(/logs/);
  });
});

describe('assembleDataset', () => {
  const fredGdp: FredSeries = {
    id: 'GDPC1', frequency: 'q', start: '1999Q1', values: Array.from({ length: 40 }, (_, i) => i + 1),
    info: { fred_id: 'GDPC1', title: 'Real GDP', units: 'Bil. Chn. 2017 $', seasonal_adjustment: 'SAAR', native_frequency: 'q' },
  };

  it('aligns uploaded and FRED series on common dates and applies transforms', () => {
    const table = parseTable(`date,Shock\n${Array.from({ length: 12 }, (_, i) => `${2000 + Math.floor(i / 4)}Q${(i % 4) + 1},0.1`).join('\n')}\n`);
    const ds = assembleDataset('q', [
      spec('Shock', 'shock'),
      spec('GDP', 'response', { source: 'fred', fredId: 'gdpc1', column: '', transform: { take_log: true, p_code: 'p1', d_code: 'nd' } }),
    ], table, (id) => (id === 'GDPC1' ? fredGdp : undefined));
    expect(ds.periods[0]).toBe('2000Q1');
    expect(ds.periods.at(-1)).toBe('2002Q4');
    const gdp = ds.series.find((s) => s.id === 'GDP')!;
    expect(gdp.values[0]).toBeCloseTo(100 * Math.log(5));
    expect(gdp.units).toBe('');  // FRED's units would mislabel log GDP x 100
    const raw = assembleDataset('q', [spec('Shock', 'shock'), spec('GDP', 'response', { source: 'fred', fredId: 'GDPC1', column: '' })],
                                table, () => fredGdp);
    expect(raw.series.find((s) => s.id === 'GDP')!.units).toBe('Bil. Chn. 2017 $');
    expect(gdp.meta.fred_id).toBe('GDPC1');
  });

  it('uses the longest stretch without gaps and says why', () => {
    const table = parseTable('date,S,Y\n2000Q1,1,1\n2000Q2,2,\n2000Q3,3,3\n2000Q4,,4\n2001Q1,5,5\n2001Q2,6,6\n');
    const ds = assembleDataset('q', [spec('S', 'shock'), spec('Y', 'response')], table, () => undefined);
    expect(ds.periods).toEqual(['2001Q1', '2001Q2']);
    expect(ds.warnings[0]).toContain('2000Q2, 2000Q4');
  });

  it('only mentions the sample limits when series differ', () => {
    const same = parseTable('date,S,Y\n2000Q1,1,1\n2000Q2,2,2\n2000Q3,3,3\n');
    expect(assembleDataset('q', [spec('S', 'shock'), spec('Y', 'response')], same, () => undefined).warnings).toEqual([]);

    const later = parseTable('date,S,Y\n2000Q1,,1\n2000Q2,1,2\n2000Q3,2,3\n2000Q4,3,4\n2001Q1,,5\n');
    expect(assembleDataset('q', [spec('S', 'shock'), spec('Y', 'response')], later, () => undefined).warnings).toEqual([
      'The common sample starts in 2000Q2 because of S.',
      'The common sample ends in 2000Q4 because of S.',
    ]);
  });

  it('lists every series range when they do not overlap', () => {
    const table = parseTable('date,Shock\n1980Q1,1\n1980Q2,2\n');
    expect(() => assembleDataset('q', [
      spec('Shock', 'shock'), spec('GDP', 'response', { source: 'fred', fredId: 'GDPC1', column: '' }),
    ], table, () => fredGdp)).toThrow('no dates in common (Shock 1980Q1–1980Q2; GDP 1999Q1–2008Q4)');
  });

  it('explains monthly dates loaded as quarterly', () => {
    expect(() => seriesFromColumn(['2000-01', '2000-02'], [1, 2], 'q', 's')).toThrow(/Set Frequency to Monthly/);
  });

  it('explains quarterly dates loaded as monthly', () => {
    expect(() => seriesFromColumn(['2000Q1', '2000Q2', '2000Q3'], [1, 2, 3], 'm', 's')).toThrow(/Set Frequency to Quarterly/);
    expect(() => seriesFromColumn(['2000.25', '2000.5', '2000.75'], [1, 2, 3], 'm', 's')).toThrow(/quarterly data/);
    expect(seriesFromColumn(['2000-01', '2000-02', '2000-04'], [1, 2, 3], 'm', 's').values).toEqual([1, 2, null, 3]);
  });

  it('reports a FRED series that is still loading', () => {
    expect(() => assembleDataset('q', [spec('S', 'shock', { source: 'fred', fredId: 'X' }), spec('Y', 'response')], null,
                                 () => undefined)).toThrow(/not loaded yet/);
  });
});
