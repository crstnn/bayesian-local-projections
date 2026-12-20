import { serverVersion, type RunPayload } from './api';
import type { RegimeOptions } from './types';

type Params = Record<string, string | number | boolean>;

/** Sends an event to Google Analytics. gtag() exists only in production builds
 * (vite.config.ts), so this does nothing in development and tests. */
export function track(event: string, params: Params): void {
  (globalThis as { gtag?: (...args: unknown[]) => void }).gtag?.('event', event, params);
}

/** The settings of the state-dependent model that apply to this run: an estimated
 * threshold has a prior, an imposed one has a placement. The numeric values of both are
 * left out, as GA4 accepts at most 25 parameters per event. */
function regimeParams(regimes: RegimeOptions): Params {
  const thresholdParams: Params = regimes.estimate_threshold
    ? { threshold_prior: regimes.threshold_prior, prior_centre: regimes.prior_centre }
    : { threshold: regimes.threshold };
  return { estimate_threshold: regimes.estimate_threshold, gamma: regimes.gamma, ...thresholdParams };
}

/** The settings of a run, never the series names or values. */
export function runParams(p: RunPayload): Params {
  const { options } = p;
  const settings: Params = {
    model: options.model,
    p: options.p,
    scc_lags: options.scc_lags,
    h_max: options.h_max,
    peak: options.peak,
    flexibility: options.flexibility,
    trend: options.trend,
    piger_stockwell: options.piger_stockwell,
    leads: options.leads,
    sign_asymmetry: options.sign_asymmetry,
    proxied: options.proxied,
    identification: options.identification,
    prior: options.prior,
    impact_prior: options.impact_prior,
    prior_only: options.prior_only,
  };
  const sizes: Params = {
    frequency: p.frequency,
    responses: p.responses.length,
    controls: p.controls.length,
    periods: p.periods.length,
  };
  const versions: Params = { app_version: __APP_VERSION__, api_version: serverVersion() };
  const regimes = options.model === 'regimes' ? regimeParams(options.regimes) : {};
  return { ...settings, ...sizes, ...versions, ...regimes };
}
