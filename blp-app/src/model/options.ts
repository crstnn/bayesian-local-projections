import type { Frequency, Identification, ModelOptions } from '../types';

export const DEFAULT_H_MAX: Record<Frequency, number> = { q: 20, m: 60 };
export const H_MAX_LIMIT: Record<Frequency, number> = { q: 40, m: 120 };

/** Defaults from the original MATLAB run script (see server/blp_api/options.py). */
export function defaultOptions(frequency: Frequency): ModelOptions {
  return {
    p: 4,
    h_max: DEFAULT_H_MAX[frequency],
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
  return next;
}
