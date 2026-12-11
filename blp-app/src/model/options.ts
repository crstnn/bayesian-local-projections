import type { Frequency, Identification, ModelOptions } from '../types';

// The limits and defaults below mirror server/blp_api/options.py; a backend test compares the two files.
export const DEFAULT_H_MAX: Record<Frequency, number> = { q: 20, m: 60 };
export const H_MAX_LIMIT: Record<Frequency, number> = { q: 40, m: 120 };
/** Lags of the responses and controls (p): up to a year, which is the default. */
export const DEFAULT_P: Record<Frequency, number> = { q: 4, m: 12 };
/** Series per role. */
export const MAX_RESPONSES = 4;
export const MAX_CONTROLS = 5;
/** Outlier dates, each with its own dummy. */
export const MAX_OUTLIERS = 12;
export const P_LIMIT: Record<Frequency, number> = { q: 4, m: 12 };
/** Lagged previous-horizon disturbances (K). */
export const SCC_LAGS_LIMIT: Record<Frequency, number> = { q: 9, m: 24 };
/** Shape-prior peak horizon from the paper: 6 quarters, 18 months. */
export const DEFAULT_PEAK: Record<Frequency, number> = { q: 6, m: 18 };
/** Shape-prior flexibility hyperparameter (lambda_smooth in the MATLAB code). */
export const FLEXIBILITY_CHOICES = [2, 4, 8, 12];
export const DEFAULT_FLEXIBILITY = 8;

/** Defaults of the MATLAB code (blp_defaults.m; see server/blp_api/options.py). */
export function defaultOptions(frequency: Frequency): ModelOptions {
  return {
    p: DEFAULT_P[frequency],
    scc_lags: 1,
    h_max: DEFAULT_H_MAX[frequency],
    peak: DEFAULT_PEAK[frequency],
    flexibility: DEFAULT_FLEXIBILITY,
    trend: true,
    piger_stockwell: false,
    leads: true,
    sign_asymmetry: false,
    proxied: true,
    identification: 'raw',
    prior: 'shape',
    impact_prior: true,
    prior_only: false,
  };
}

export interface Availability {
  identification: Record<Identification, string | null>; // null = available, else the reason
  impactPrior: string | null;
}

/** Which options are available, with the reason when they are not. Mirrors
 * the server's gating rules so the UI never sends an invalid combination. */
export function availability(opts: ModelOptions): Availability {
  const noProxy = opts.proxied ? null : 'Needs a proxied response variable (Data step).';
  return {
    identification: {
      raw: null,
      normalize: noProxy,
      iv: noProxy ?? (opts.piger_stockwell ? 'Not available with the Piger-Stockwell specification.' : null),
    },
    impactPrior: noProxy,
  };
}

/** Bring options back into a valid state after a change elsewhere
 * (e.g. removing the proxied variable or switching on Piger-Stockwell). */
export function applyGating(opts: ModelOptions): ModelOptions {
  const next = { ...opts };
  const avail = availability(next);
  if (avail.identification[next.identification]) next.identification = 'raw';
  if (avail.impactPrior) next.impact_prior = false;
  next.peak = Math.min(Math.max(next.peak, 0), next.h_max); // the peak must lie within the horizon
  return next;
}
