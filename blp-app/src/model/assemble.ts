import type { AssembledSeries, Dataset, Frequency, Role, SeriesSpec } from '../types';
import type { Table } from './csv';
import { parsePeriod, periodLabel } from './periods';
import { applyTransform, isIdentity } from './transforms';

/** A FRED series as the API returns it: averaged to the chosen frequency. */
export interface FredSeries {
  id: string;
  frequency: Frequency;
  start: string;
  values: (number | null)[];
  info: { fred_id: string; title: string; units: string; seasonal_adjustment: string; native_frequency: string };
}

interface Series {
  id: string;
  name: string;
  role: Role;
  units: string;
  source: 'fred' | 'upload';
  start: number;
  values: (number | null)[];
  meta: Record<string, unknown>;
}

/** Turn the user's own column into a contiguous series (null = missing). */
export function seriesFromColumn(dates: string[], values: (number | null)[], frequency: Frequency,
                                 name: string): { start: number; values: (number | null)[] } {
  const points: [number, number | null][] = [];
  dates.forEach((d, i) => {
    if (d.trim() === '' && values[i] === null) return; // blank row
    if (d.trim() === '') {
      const before = dates.slice(0, i).reverse().find((x) => x.trim() !== '');
      throw new Error(`'${name}' has a value in a row with no date${before ? ` (after ${before})` : ''}. `
        + 'Add the date, or clear the value.');
    }
    let period: number;
    try {
      period = parsePeriod(d, frequency);
    } catch (e) {
      throw new Error(`'${name}', row ${i + 1}: ${(e as Error).message}`, { cause: e });
    }
    points.push([period, values[i] ?? null]);
  });
  if (!points.length) throw new Error(`'${name}' has no values.`);
  points.sort((a, b) => a[0] - b[0]);
  for (let i = 1; i < points.length; i++) {
    if (points[i][0] === points[i - 1][0]) {
      const hint = frequency === 'q' ? ' Is it monthly data? Set Frequency to Monthly.' : '';
      throw new Error(`'${name}': several dates fall in the same period at the selected frequency.${hint}`);
    }
  }
  const perYear = frequency === 'q' ? 4 : 12;
  if (points.length > 2 && points.every((p, i) => i === 0 || (p[0] - points[i - 1][0]) % perYear === 0)) {
    throw new Error(`'${name}': the dates are a year apart. The tool needs quarterly or monthly data.`);
  }
  if (frequency === 'm' && points.length > 2 && points.every((p, i) => i === 0 || (p[0] - points[i - 1][0]) % 3 === 0)) {
    throw new Error(`'${name}': the dates are three months apart. Is it quarterly data? Set Frequency to Quarterly.`);
  }
  const start = points[0][0];
  const out: (number | null)[] = Array(points[points.length - 1][0] - start + 1).fill(null);
  points.forEach(([t, v]) => { out[t - start] = v; });
  return { start, values: out };
}

const firstValid = (s: Series) => {
  const i = s.values.findIndex((v) => v !== null);
  if (i < 0) throw new Error(`'${s.name}' has no valid observations.`);
  return s.start + i;
};
const lastValid = (s: Series) => {
  for (let i = s.values.length - 1; i >= 0; i--) if (s.values[i] !== null) return s.start + i;
  return s.start - 1;
};
const valueAt = (s: Series, t: number) => (t < s.start || t >= s.start + s.values.length ? null : s.values[t - s.start]);

/** How the note about gaps in the data starts (the Data step shows it next to the table). */
export const GAP_NOTE = 'Some series have missing values';

/** Without gaps the sample is the whole common span. A gap in any series (for
 * example a month FRED never published) would otherwise block the estimation,
 * so use the longest stretch where every series has values (the latest on a tie). */
function longestCompleteWindow(series: Series[], start: number, end: number, frequency: Frequency) {
  const complete: boolean[] = [];
  for (let t = start; t <= end; t++) complete.push(series.every((s) => valueAt(s, t) !== null));
  if (complete.every(Boolean)) return { start, end, note: null as string | null };
  if (!complete.some(Boolean)) throw new Error('The series have no period in common where all of them have values.');
  let best = { length: 0, lo: 0, hi: -1 };
  let runStart: number | null = null;
  [...complete, false].forEach((ok, i) => {
    if (ok && runStart === null) runStart = i;
    else if (!ok && runStart !== null) {
      if (i - runStart >= best.length) best = { length: i - runStart, lo: runStart, hi: i - 1 };
      runStart = null;
    }
  });
  const gaps = complete.flatMap((ok, i) => (ok ? [] : [start + i]));
  const shown = gaps.slice(0, 5).map((g) => periodLabel(g, frequency)).join(', ')
    + (gaps.length > 5 ? ` and ${gaps.length - 5} more` : '');
  const lo = start + best.lo;
  const hi = start + best.hi;
  return {
    start: lo,
    end: hi,
    note: `${GAP_NOTE} (${shown}), so the sample is the longest stretch without gaps: `
      + `${periodLabel(lo, frequency)}–${periodLabel(hi, frequency)}.`,
  };
}

/** Build the analysis dataset from the series table, the user's own data and
 * the fetched FRED series: transform each series, then align them on their
 * common dates. Throws an Error with a user-facing message. */
export function assembleDataset(frequency: Frequency, specs: SeriesSpec[], table: Table | null,
                                fred: (id: string) => FredSeries | undefined): Dataset {
  const series: Series[] = specs.map((spec) => {
    const name = spec.name.trim() || 'series';
    let start: number;
    let raw: (number | null)[];
    let meta: Record<string, unknown> = {};
    let units = spec.units;
    if (spec.source === 'fred') {
      const f = fred(spec.fredId.trim().toUpperCase());
      if (!f) throw new Error(`'${name}': FRED series ${spec.fredId} is not loaded yet.`);
      start = parsePeriod(f.start, frequency);
      raw = f.values;
      meta = { fred_id: f.info.fred_id, title: f.info.title, seasonal_adjustment: f.info.seasonal_adjustment };
      // FRED's units describe the raw series, so they only label it untransformed
      units = spec.units || (isIdentity(spec.transform) ? f.info.units : '');
    } else {
      if (!table || !(spec.column in table.columns)) throw new Error(`Choose a data column for '${name}'.`);
      ({ start, values: raw } = seriesFromColumn(table.dates, table.columns[spec.column], frequency, name));
    }
    let values: (number | null)[];
    try {
      values = applyTransform(raw, spec.transform);
    } catch (e) {
      throw new Error(`'${name}': ${(e as Error).message}`, { cause: e });
    }
    if (!isIdentity(spec.transform)) meta = { ...meta, transform: spec.transform };
    return { id: spec.key, name, role: spec.role, units: units.slice(0, 40), source: spec.source, start, values, meta };
  });

  let start = Math.max(...series.map(firstValid));
  let end = Math.min(...series.map(lastValid));
  if (end < start) {
    const ranges = series.map((s) => `${s.name} ${periodLabel(firstValid(s), frequency)}–${periodLabel(lastValid(s), frequency)}`);
    throw new Error(`The series in the model have no dates in common (${ranges.join('; ')}). `
      + "Change or remove the series whose dates fall outside the others'.");
  }
  const available = { start, end };
  const warnings: string[] = [];
  const window = longestCompleteWindow(series, start, end, frequency);
  ({ start, end } = window);
  if (window.note) warnings.push(window.note);

  const firsts = series.map(firstValid);
  const lasts = series.map(lastValid);
  if (new Set(firsts).size > 1) {
    const limiting = series.filter((_, i) => firsts[i] === available.start).map((s) => s.name);
    warnings.push(`The common sample starts in ${periodLabel(available.start, frequency)} because of ${limiting.join(', ')}.`);
  }
  if (new Set(lasts).size > 1) {
    const limiting = series.filter((_, i) => lasts[i] === available.end).map((s) => s.name);
    warnings.push(`The common sample ends in ${periodLabel(available.end, frequency)} because of ${limiting.join(', ')}.`);
  }

  const periods: string[] = [];
  for (let t = start; t <= end; t++) periods.push(periodLabel(t, frequency));
  const out: AssembledSeries[] = series.map((s) => ({
    id: s.id, name: s.name, role: s.role, units: s.units, source: s.source, meta: s.meta,
    values: periods.map((_, i) => valueAt(s, start + i) as number),
  }));
  return {
    frequency,
    periods,
    available: { start: periodLabel(start, frequency), end: periodLabel(end, frequency) },
    series: out,
    warnings,
  };
}
