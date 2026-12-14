import type { RunPayload } from './api';

type Params = Record<string, string | number | boolean>;

/** Pushes an event to Tag Manager's data layer, where a Custom Event trigger
 * forwards it to Google Analytics. The data layer exists only in production
 * builds (vite.config.ts), so this does nothing in development and tests. */
export function track(event: string, params: Params): void {
  (globalThis as { dataLayer?: unknown[] }).dataLayer?.push({ event, ...params });
}

/** The settings of a run, never the series names or values. */
export function runParams(p: RunPayload): Params {
  return {
    frequency: p.frequency,
    identification: p.options.identification,
    prior: p.options.prior,
    h_max: p.options.h_max,
    responses: p.responses.length,
    controls: p.controls.length,
    periods: p.periods.length,
  };
}
