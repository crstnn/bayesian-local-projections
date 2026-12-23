import type { Frequency, ModelOptions } from '../types';
import { HORIZON_UNIT } from './format';
import { DEFAULT_FLEXIBILITY, DEFAULT_P, DEFAULT_PEAK } from './options';

/** Labels for the settings of a run that differ from the defaults and that the results do not show otherwise. */
export function changedSettings(options: ModelOptions & { frequency: Frequency }): string[] {
  const { frequency } = options;
  const labels: string[] = [];
  if (options.scc_lags !== 1) labels.push(`${options.scc_lags} serial correlation control lags`);
  if (options.p !== DEFAULT_P[frequency]) labels.push(`${options.p} ${options.p === 1 ? 'lag' : 'lags'} of the variables`);
  if (!options.trend) labels.push('No time trend');
  if (!options.leads) labels.push('No leads and lags of the shock');
  if (options.prior === 'shape') {
    // A horizon shorter than the default peak brings the peak down with it
    if (options.peak !== Math.min(DEFAULT_PEAK[frequency], options.h_max)) {
      labels.push(`Peak horizon ${options.peak} ${HORIZON_UNIT[frequency]}`);
    }
    if (options.flexibility !== DEFAULT_FLEXIBILITY) labels.push(`Flexibility ${options.flexibility}`);
  }
  // Without a proxied variable or with the uninformative prior there is no impact prior to switch off
  if (options.proxied && options.prior === 'shape' && !options.impact_prior) labels.push('No impact prior');
  return labels;
}
