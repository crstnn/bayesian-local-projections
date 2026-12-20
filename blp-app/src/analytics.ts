import { serverVersion, type RunPayload } from './api';

type Params = Record<string, string | number | boolean>;

/** Sends an event to Google Analytics. gtag() exists only in production builds
 * (vite.config.ts), so this does nothing in development and tests. */
export function track(event: string, params: Params): void {
  (globalThis as { gtag?: (...args: unknown[]) => void }).gtag?.('event', event, params);
}

/** The settings of a run, never the series names or values. */
export function runParams(p: RunPayload): Params {
  return {
    model: p.options.model,
    frequency: p.frequency,
    identification: p.options.identification,
    prior: p.options.prior,
    h_max: p.options.h_max,
    responses: p.responses.length,
    controls: p.controls.length,
    periods: p.periods.length,
    app_version: __APP_VERSION__,
    api_version: serverVersion(),
  };
}
