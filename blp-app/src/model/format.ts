import type { Frequency } from '../types';

/** 1 → '1st', 2 → '2nd', 3 → '3rd', 11 → '11th', 22 → '22nd', 12.5 → '12.5th'. */
export function ordinal(value: number): string {
  if (!Number.isInteger(value)) return `${value}th`;
  const lastTwoDigits = value % 100;
  const isTeen = lastTwoDigits >= 11 && lastTwoDigits <= 13;
  const suffix = isTeen ? 'th' : (['th', 'st', 'nd', 'rd'][value % 10] ?? 'th');
  return `${value}${suffix}`;
}

/** 15.52 → '15.5th', 21 → '21st': for percentiles, which are shown to one decimal. */
export const ordinalToOneDecimal = (value: number): string => ordinal(Math.round(value * 10) / 10);

/** Four significant digits unless `decimals` is given (a series can be on any scale); 'n/a' for no value. */
export function formatNumber(value: number | null, decimals?: number): string {
  if (value === null) return 'n/a';
  return decimals === undefined ? String(Number(value.toPrecision(4))) : value.toFixed(decimals);
}

/** What a horizon counts, for axis titles: 'Horizon (quarters)'. */
export const HORIZON_UNIT: Record<Frequency, string> = { q: 'quarters', m: 'months' };

/** What the responses are responses to, for the note under the charts. */
export function shockDescription(labels: { shock: string; responses: string[] }, identification: string): string {
  return identification === 'raw'
    ? `a one-unit change in ${labels.shock}`
    : `a shock that raises ${labels.responses[0]} by one unit on impact`;
}
