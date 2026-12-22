import type { ModelOptions, RegimeOptions } from '../types';
import { applyGating } from './options';

/** The boxes of settings on the Specification and Priors steps. */
export type SettingsGroup = 'projection' | 'identification' | 'regimes' | 'shapePrior' | 'otherPriors';

const GROUP_OPTIONS: Record<SettingsGroup, (keyof ModelOptions)[]> = {
  projection: ['p', 'scc_lags', 'h_max', 'trend', 'piger_stockwell', 'leads', 'sign_asymmetry'],
  identification: ['identification'],
  regimes: ['regimes'],
  shapePrior: ['prior', 'peak', 'flexibility'],
  otherPriors: ['impact_prior', 'prior_only'],
};

/** The state-dependent settings on show: a hidden one is no reason to offer a reset. */
function shownRegimeOptions(regimes: RegimeOptions): unknown[] {
  const { estimate_threshold, threshold_prior, gamma } = regimes;
  const placement = (kind: RegimeOptions['threshold'], value: number) => (kind === 'default' ? [kind] : [kind, value]);
  if (!estimate_threshold) return ['imposed', gamma, ...placement(regimes.threshold, regimes.threshold_value)];
  if (threshold_prior === 'flat') return ['flat', gamma];
  return ['informative', gamma, ...placement(regimes.prior_centre, regimes.prior_centre_value)];
}

/** `options` with one group of settings back at `defaults`, or null when that would change nothing on show. */
export function resetGroup(group: SettingsGroup, options: ModelOptions, defaults: ModelOptions,
                           stateDependent: boolean): ModelOptions | null {
  const names = GROUP_OPTIONS[group];
  const reset = { ...options, ...Object.fromEntries(names.map((name) => [name, defaults[name]])) };
  // Compared as they apply: the peak follows a shorter horizon, and some options need a proxied variable
  const before = applyGating(options, stateDependent);
  const after = applyGating(reset, stateDependent);
  const changes = names.some((name) => (name === 'regimes'
    ? stateDependent && String(shownRegimeOptions(before.regimes)) !== String(shownRegimeOptions(after.regimes))
    : before[name] !== after[name]));
  return changes ? reset : null;
}
