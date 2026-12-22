import type { Frequency, ModelOptions } from '../types';
import { HORIZON_UNIT } from './format';
import { DEFAULT_FLEXIBILITY, DEFAULT_GAMMA, DEFAULT_PEAK } from './options';

/** One folded setting as its closed section describes it. */
export interface SettingSummary {
  text: string;
  /** Differs from the default */
  changed: boolean;
}

export function projectionSummary(options: ModelOptions): SettingSummary[] {
  return [
    { text: `K = ${options.scc_lags}`, changed: options.scc_lags !== 1 },
    { text: options.trend ? 'time trend' : 'no time trend', changed: !options.trend },
    { text: options.leads ? 'leads and lags of the shock' : 'no leads and lags of the shock', changed: !options.leads },
  ];
}

export function transitionSummary(gamma: number): SettingSummary[] {
  return [{ text: `transition smoothness γ = ${gamma}`, changed: gamma !== DEFAULT_GAMMA }];
}

export function shapePriorSummary(options: ModelOptions, frequency: Frequency): SettingSummary[] {
  const defaultPeak = Math.min(DEFAULT_PEAK[frequency], options.h_max);
  return [
    { text: `peak horizon ${options.peak} ${HORIZON_UNIT[frequency]}`, changed: options.peak !== defaultPeak },
    { text: `flexibility ${options.flexibility}`, changed: options.flexibility !== DEFAULT_FLEXIBILITY },
  ];
}
