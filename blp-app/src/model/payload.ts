import type { RunPayload } from '../api';
import type { Dataset, ModelOptions, SeriesSpec } from '../types';
import { outlierPayload, outlierProblems, type Outlier } from './outliers';
import { thresholdProblems } from './regimes';

/** Build the /api/run request from the aligned dataset, the series roles and
 * the chosen sample window. */
export function buildRunPayload(dataset: Dataset, specs: SeriesSpec[], proxiedKey: string | null,
                                start: string, end: string, options: ModelOptions,
                                outliers: Outlier[] = []): RunPayload {
  const i0 = dataset.periods.indexOf(start);
  const i1 = dataset.periods.indexOf(end);
  if (i0 < 0 || i1 < i0) throw new Error('Choose a valid sample window.');
  const slice = (v: number[]) => v.slice(i0, i1 + 1);
  const byId = new Map(dataset.series.map((s) => [s.id, s]));
  const pick = (role: SeriesSpec['role']) => specs.filter((s) => s.role === role && byId.has(s.key));

  const shock = pick('shock')[0];
  const responses = pick('response');
  const proxiedIndex = proxiedKey ? responses.findIndex((s) => s.key === proxiedKey) : -1;
  const periods = dataset.periods.slice(i0, i1 + 1);
  const responseKeys = responses.map((s) => s.key);
  const transition = pick('transition')[0];
  const transitionValues = transition ? slice(byId.get(transition.key)!.values) : null;
  const problems = [
    ...outlierProblems(outliers, periods, responseKeys, options),
    ...(transition ? thresholdProblems(options.regimes, transitionValues!, transition.name) : []),
  ];
  if (problems.length) throw new Error(problems[0]);
  const { regimes, ...linear } = options;
  return {
    frequency: dataset.frequency,
    periods,
    options: transition
      ? { ...linear, proxied: proxiedIndex >= 0, model: 'regimes', regimes }
      : { ...linear, proxied: proxiedIndex >= 0, model: 'linear' },
    ...(transition ? { transition: { name: transition.name, values: transitionValues! } } : {}),
    proxied_index: proxiedIndex >= 0 ? proxiedIndex : null,
    shock: { name: shock.name, values: slice(byId.get(shock.key)!.values) },
    responses: responses.map((s) => ({ name: s.name, units: byId.get(s.key)!.units || s.units,
                                       values: slice(byId.get(s.key)!.values), impact_sign: s.impactSign })),
    controls: pick('control').map((s) => ({ name: s.name, values: slice(byId.get(s.key)!.values) })),
    outliers: outlierPayload(outliers, periods, responseKeys),
  };
}
