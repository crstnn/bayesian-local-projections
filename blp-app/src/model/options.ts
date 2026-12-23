import type { Frequency, Identification, ModelOptions, RegimeOptions } from '../types';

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

/** Transition smoothness choices for the state-dependent model. */
export const GAMMA_CHOICES = [0.5, 1, 1.5, 2, 2.5, 3, 3.5];
/** The paper's transition smoothness. */
export const DEFAULT_GAMMA = 3;
/** A threshold or prior centre must leave at least 10% of the observations in each regime. */
export const THRESHOLD_PCT_RANGE: [number, number] = [10, 90];
/** Distinct values of the transition variable needed to estimate a threshold. */
export const MIN_TRANSITION_VALUES = 10;

/** The state-dependent model's defaults (blp_defaults.m, model 'regimes'). */
export function defaultRegimeOptions(): RegimeOptions {
  return {
    estimate_threshold: true,
    threshold: 'default',
    threshold_value: 0,
    threshold_prior: 'informative',
    prior_centre: 'default',
    prior_centre_value: 0,
    gamma: DEFAULT_GAMMA,
  };
}

/** A change of frequency resets the settings counted in periods to that frequency's defaults,
 * and keeps the serial correlation lags within its limit. */
export function optionsForFrequency(options: ModelOptions, frequency: Frequency): ModelOptions {
  return {
    ...options,
    p: DEFAULT_P[frequency],
    h_max: DEFAULT_H_MAX[frequency],
    peak: DEFAULT_PEAK[frequency],
    scc_lags: Math.min(options.scc_lags, SCC_LAGS_LIMIT[frequency]),
  };
}

/** Without a threshold or prior centre given as a value: it is in the units of the transition
 * variable it was typed for. A percentile suits any variable, so it stays. */
export function withoutTransitionValues(regimes: RegimeOptions): RegimeOptions {
  const next = { ...regimes };
  if (next.threshold === 'value') Object.assign(next, { threshold: 'default', threshold_value: 0 });
  if (next.prior_centre === 'value') Object.assign(next, { prior_centre: 'default', prior_centre_value: 0 });
  return next;
}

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
    regimes: defaultRegimeOptions(),
  };
}

export interface Availability {
  identification: Record<Identification, string | null>; // null = available, else the reason
  impactPrior: string | null;
  priorOnly: string | null;
  /** Options left to the MATLAB code, with how to use them there; null = available here */
  matlabOnly: { signAsymmetry: string | null; uninformative: string | null };
}

const STATE_DEPENDENT_SCRIPT = 'BLP_Gibbs_regimes_NZ_run.m';
const STATE_DEPENDENT_IN_MATLAB = {
  signAsymmetry: 'The MATLAB code can combine sign asymmetry with the state-dependent model: set opts.sign_asymmetry = '
    + `true in ${STATE_DEPENDENT_SCRIPT}. It is left out here because it can take a long time to run.`,
  uninformative: 'The MATLAB code can run the state-dependent model with the uninformative prior: set '
    + `opts.uninformative = 1 in ${STATE_DEPENDENT_SCRIPT} and remove the settings listed next to it.`,
};
const ALL_AVAILABLE = { signAsymmetry: null, uninformative: null };

/** Which options are available, with the reason when they are not. Mirrors
 * the server's gating rules so the UI never sends an invalid combination.
 * `stateDependent`: a transition variable is chosen. */
export function availability(opts: ModelOptions, stateDependent = false): Availability {
  const noProxy = opts.proxied ? null : 'Needs a proxied response variable (Data step).';
  const uninformative = opts.prior === 'uninformative' && !stateDependent;
  const notForStateDependent = stateDependent ? 'Not available for the state-dependent model.' : null;
  return {
    identification: {
      raw: null,
      normalize: noProxy,
      iv: noProxy ?? notForStateDependent ?? (opts.piger_stockwell ? 'Not available with the Piger-Stockwell specification.' : null),
    },
    impactPrior: noProxy ?? (uninformative ? 'Not part of the uninformative prior.' : null),
    priorOnly: uninformative
      ? 'The uninformative prior is flat for the impulse responses, so there is nothing to simulate.' : null,
    matlabOnly: stateDependent ? STATE_DEPENDENT_IN_MATLAB : ALL_AVAILABLE,
  };
}

/** Bring options back into a valid state after a change elsewhere
 * (e.g. removing the proxied variable or switching on Piger-Stockwell). */
export function applyGating(opts: ModelOptions, stateDependent = false): ModelOptions {
  const next = { ...opts };
  const avail = availability(next, stateDependent);
  if (avail.identification[next.identification]) next.identification = 'raw';
  if (avail.impactPrior) next.impact_prior = false;
  if (avail.priorOnly) next.prior_only = false;
  if (avail.matlabOnly.signAsymmetry) next.sign_asymmetry = false;
  if (avail.matlabOnly.uninformative) next.prior = 'shape';
  next.peak = Math.min(Math.max(next.peak, 0), next.h_max); // the peak must lie within the horizon
  return next;
}
