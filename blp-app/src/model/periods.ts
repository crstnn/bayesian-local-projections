import type { Frequency } from '../types';

/** Quarterly and monthly periods as integers so series align exactly:
 * quarterly year*4 + (quarter-1), monthly year*12 + (month-1).
 * Labels are 2000Q2 and 2000-05 (the run request and results use them). */

const QUARTER = /^\s*(\d{4})\s*[-:]?\s*[Qq]([1-4])\s*$/;
const ISO = /^\s*(\d{4})[-/](\d{1,2})(?:[-/](\d{1,2}))?\s*$/;
const MONTH_M = /^\s*(\d{4})[Mm](\d{1,2})\s*$/;

/** Parse 2000Q2, 2000:Q2, 2000-04-01, 2000-04, 2000M04 or a decimal year
 * (2000.25 = 2000Q2 or April 2000) into a period of the given frequency. */
export function parsePeriod(value: string | number, frequency: Frequency): number {
  if (typeof value === 'number') return fromDecimal(value, frequency);
  const text = value.trim();
  let m = QUARTER.exec(text);
  if (m) {
    const year = Number(m[1]);
    const quarter = Number(m[2]);
    return frequency === 'q' ? year * 4 + quarter - 1 : year * 12 + 3 * (quarter - 1);
  }
  m = ISO.exec(text) ?? MONTH_M.exec(text);
  if (m) {
    const year = Number(m[1]);
    const month = Number(m[2]);
    if (month < 1 || month > 12) throw new Error(`Unrecognised date: "${text}".`);
    return frequency === 'q' ? year * 4 + Math.floor((month - 1) / 3) : year * 12 + month - 1;
  }
  const decimal = Number(text);
  if (text !== '' && Number.isFinite(decimal)) return fromDecimal(decimal, frequency);
  throw new Error(`Unrecognised date: "${text}".`);
}

function fromDecimal(value: number, frequency: Frequency): number {
  if (!Number.isFinite(value) || value < 1000 || value > 3000) throw new Error(`Unrecognised date: ${value}.`);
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
