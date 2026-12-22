import type { RunPayload } from '../api';
import type { Dataset, ModelOptions, SeriesSpec } from '../types';
import { outlierPayload, outlierProblems, type Outlier } from './outliers';
import { sampleRange, sliceSample } from './periods';
import { thresholdLevelProblems, thresholdPriorProblems } from './regimes';

/** Build the /api/run request from the aligned dataset, the series roles and
 * the chosen sample window. */
export function buildRunPayload(dataset: Dataset, specs: SeriesSpec[], proxiedKey: string | null,
                                start: string, end: string, options: ModelOptions,
                                outliers: Outlier[] = []): RunPayload {
  const sample = sampleRange(dataset.periods, start, end);
  if (!sample) throw new Error('Choose a valid sample window.');
  const seriesById = new Map(dataset.series.map((series) => [series.id, series]));
  const specsWithRole = (role: SeriesSpec['role']) => (
    specs.filter((spec) => spec.role === role && seriesById.has(spec.key)));
  const assembled = (spec: SeriesSpec) => seriesById.get(spec.key)!;
  const sampleValues = (spec: SeriesSpec) => sliceSample(assembled(spec).values, sample);

  const shock = specsWithRole('shock')[0];
  const responses = specsWithRole('response');
  const controls = specsWithRole('control');
  const transition = specsWithRole('transition').at(0);
  const proxiedIndex = proxiedKey ? responses.findIndex((spec) => spec.key === proxiedKey) : -1;
  const hasProxied = proxiedIndex >= 0;
  const periods = sliceSample(dataset.periods, sample);
  const responseKeys = responses.map((spec) => spec.key);
  const transitionValues = transition ? sampleValues(transition) : null;

  const problems = [
    ...[
      ...outlierProblems(outliers, periods, responseKeys, options),
      ...(transition ? thresholdLevelProblems(options.regimes, transitionValues!, transition.name) : []),
    ].map((problem) => `${problem} (Specification step)`),
    ...(transition ? thresholdPriorProblems(options.regimes, transitionValues!, transition.name) : []),
  ];
  if (problems.length) throw new Error(problems[0]);

  // A transition variable selects the state-dependent model; only that model takes the regime settings
  const { regimes: regimeOptions, ...linearOptions } = options;
  const modelOptions: RunPayload['options'] = transition
    ? { ...linearOptions, proxied: hasProxied, model: 'regimes', regimes: regimeOptions }
    : { ...linearOptions, proxied: hasProxied, model: 'linear' };
  return {
    frequency: dataset.frequency,
    periods,
    options: modelOptions,
    ...(transition ? { transition: { name: transition.name, values: transitionValues! } } : {}),
    proxied_index: hasProxied ? proxiedIndex : null,
    shock: { name: shock.name, values: sampleValues(shock) },
    responses: responses.map((spec) => ({
      name: spec.name,
      units: assembled(spec).units || spec.units,
      values: sampleValues(spec),
      impact_sign: spec.impactSign,
    })),
    controls: controls.map((spec) => ({ name: spec.name, values: sampleValues(spec) })),
    outliers: outlierPayload(outliers, periods, responseKeys),
  };
}
