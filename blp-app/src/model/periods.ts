import type { Frequency } from '../types';

/** Quarterly and monthly periods as integers so series align exactly:
 * quarterly year*4 + (quarter-1), monthly year*12 + (month-1).
 * Labels are 2000Q2 and 2000-05 (the run request and results use them). */

const QUARTER = /^\s*(\d{4})\s*[-:]?\s*[Qq]([1-4])\s*$/;
const QUARTER_FIRST = /^\s*[Qq]([1-4])[\s\-/]*(\d{4})\s*$/;   // Q2 2000, Q2-2000
const COLON = /^\s*(\d{4}):(\d{1,2})\s*$/;                     // 2000:2 (RATS, EViews)
const ISO = /^\s*(\d{4})[-/](\d{1,2})(?:[-/](\d{1,2}))?\s*$/;
const MONTH_M = /^\s*(\d{4})[Mm](\d{1,2})\s*$/;
const MONTH_NAME = /^\s*([A-Za-z]{3,9})\.?[\s\-/,]*(\d{4})\s*$/; // Apr 2000, April 2000, Apr-2000
const MONTHS = ['jan', 'feb', 'mar', 'apr', 'may', 'jun', 'jul', 'aug', 'sep', 'oct', 'nov', 'dec'];

const FORMATS = 'Use dates like 2000Q2, 2000-04-01, Apr 2000 or 2000.25.';
const unrecognised = (text: string) => new Error(`Unrecognised date: "${text}". ${FORMATS}`);

const fromQuarter = (year: number, quarter: number, frequency: Frequency) =>
  (frequency === 'q' ? year * 4 + quarter - 1 : year * 12 + 3 * (quarter - 1));
const fromMonth = (year: number, month: number, frequency: Frequency) =>
  (frequency === 'q' ? year * 4 + Math.floor((month - 1) / 3) : year * 12 + month - 1);

/** Parse 2000Q2, 2000:Q2, Q2 2000, 2000-04-01, 2000-04, 2000M04, Apr 2000,
 * 2000:2 (a quarter at quarterly frequency, a month at monthly) or a decimal
 * year (2000.25 = 2000Q2 or April 2000) into a period of the given frequency.
 * Day/month dates with slashes (01/04/2000) are not read: they mean different
 * months in different countries. */
export function parsePeriod(value: string | number, frequency: Frequency): number {
  if (typeof value === 'number') return fromDecimal(value, frequency);
  const text = value.trim();
  let m = QUARTER.exec(text);
  if (m) return fromQuarter(Number(m[1]), Number(m[2]), frequency);
  m = QUARTER_FIRST.exec(text);
  if (m) return fromQuarter(Number(m[2]), Number(m[1]), frequency);
  m = COLON.exec(text);
  if (m) {
    const n = Number(m[2]);
    if (frequency === 'q' && n >= 1 && n <= 4) return fromQuarter(Number(m[1]), n, frequency);
    if (frequency === 'm' && n >= 1 && n <= 12) return fromMonth(Number(m[1]), n, frequency);
    throw unrecognised(text);
  }
  m = ISO.exec(text) ?? MONTH_M.exec(text);
  if (m) {
    const month = Number(m[2]);
    if (month < 1 || month > 12) throw unrecognised(text);
    return fromMonth(Number(m[1]), month, frequency);
  }
  m = MONTH_NAME.exec(text);
  if (m) {
    const month = MONTHS.indexOf(m[1].slice(0, 3).toLowerCase()) + 1;
    const full = m[1].toLowerCase();
    // Three letters, or the whole name (not "Marx 2000")
    const known = month > 0 && (full.length === 3 || new Date(2000, month - 1).toLocaleString('en', { month: 'long' })
      .toLowerCase().startsWith(full) || (full === 'sept' && month === 9));
    if (known) return fromMonth(Number(m[2]), month, frequency);
  }
  const decimal = Number(text);
  if (text !== '' && Number.isFinite(decimal)) return fromDecimal(decimal, frequency);
  throw unrecognised(text);
}

function fromDecimal(value: number, frequency: Frequency): number {
  if (!Number.isFinite(value) || value < 1000 || value > 3000) throw unrecognised(String(value));
  const period = value * (frequency === 'q' ? 4 : 12);
  const rounded = Math.round(period);
  if (Math.abs(period - rounded) > 1e-6) {
    throw new Error(`Decimal date ${value} is not on a ${frequency === 'q' ? 'quarter' : 'month'} boundary.`);
  }
  return rounded;
}

export function periodLabel(period: number, frequency: Frequency): string {
  if (frequency === 'q') return `${Math.floor(period / 4)}Q${(period % 4) + 1}`;
  return `${Math.floor(period / 12)}-${String((period % 12) + 1).padStart(2, '0')}`;
}

/** Positions of a sample in a list of period labels, both inclusive. */
export interface SampleRange {
  first: number;
  last: number;
}

/** Where the sample from `start` to `end` sits in `periods`; null when either
 * label is not in the list or `end` comes before `start`. Each caller decides
 * what to do without a valid sample. */
export function sampleRange(periods: string[], start: string, end: string): SampleRange | null {
  const first = periods.indexOf(start);
  const last = periods.indexOf(end);
  const isValid = first >= 0 && last >= first;
  return isValid ? { first, last } : null;
}

/** The part of `values` inside a sample range. */
export function sliceSample<T>(values: T[], range: SampleRange): T[] {
  return values.slice(range.first, range.last + 1);
}
