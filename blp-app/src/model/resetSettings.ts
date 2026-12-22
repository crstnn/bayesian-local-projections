import type { ModelOptions, Placement, RegimeOptions } from '../types';
import { applyGating } from './options';

/** The boxes of settings on the Specification and Priors steps. */
export type SettingsGroup = 'projection' | 'identification' | 'threshold' | 'shapePrior' | 'thresholdPrior' | 'otherPriors';

type RegimeGroup = 'threshold' | 'thresholdPrior';

const GROUP_OPTIONS: Record<Exclude<SettingsGroup, RegimeGroup>, (keyof ModelOptions)[]> = {
  projection: ['p', 'scc_lags', 'h_max', 'trend', 'piger_stockwell', 'leads', 'sign_asymmetry'],
  identification: ['identification'],
  shapePrior: ['prior', 'peak', 'flexibility'],
  otherPriors: ['impact_prior', 'prior_only'],
};

const REGIME_GROUP_OPTIONS: Record<RegimeGroup, (keyof RegimeOptions)[]> = {
  threshold: ['estimate_threshold', 'threshold', 'threshold_value', 'gamma'],
  thresholdPrior: ['threshold_prior', 'prior_centre', 'prior_centre_value'],
};

/** The settings of a group on show: a hidden one is no reason to offer a reset. */
function shownRegimeOptions(group: RegimeGroup, regimes: RegimeOptions): string {
  const placement = (kind: Placement, value: number) => (kind === 'default' ? [kind] : [kind, value]);
  if (group === 'thresholdPrior') {
    return String(regimes.threshold_prior === 'flat'
      ? ['flat'] : ['informative', ...placement(regimes.prior_centre, regimes.prior_centre_value)]);
  }
  return String(regimes.estimate_threshold
    ? ['estimated', regimes.gamma] : ['imposed', regimes.gamma, ...placement(regimes.threshold, regimes.threshold_value)]);
}

function pick<T extends object>(source: T, names: (keyof T)[]): Partial<T> {
  return Object.fromEntries(names.map((name) => [name, source[name]])) as Partial<T>;
}

/** `options` with one group of settings back at `defaults`, or null when that would change nothing on show. */
export function resetGroup(group: SettingsGroup, options: ModelOptions, defaults: ModelOptions,
                           stateDependent: boolean): ModelOptions | null {
  if (group === 'threshold' || group === 'thresholdPrior') {
    const regimes = { ...options.regimes, ...pick(defaults.regimes, REGIME_GROUP_OPTIONS[group]) };
    const changes = shownRegimeOptions(group, options.regimes) !== shownRegimeOptions(group, regimes);
    return stateDependent && changes ? { ...options, regimes } : null;
  }
  const names = GROUP_OPTIONS[group];
  const reset = { ...options, ...pick(defaults, names) };
  // Compared as they apply: the peak follows a shorter horizon, and some options need a proxied variable
  const before = applyGating(options, stateDependent);
  const after = applyGating(reset, stateDependent);
  return names.some((name) => before[name] !== after[name]) ? reset : null;
}
