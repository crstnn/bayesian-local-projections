import type { ModelOptions } from '../types';

/** An outlier date: an impulse dummy in the equations of the chosen responses. */
export interface Outlier {
  period: string;
  /** Series keys of the responses whose equations get the dummy */
  responses: string[];
}

type SampleOptions = Pick<ModelOptions, 'p' | 'h_max' | 'piger_stockwell'>;

/** Observations at the start of the sample that an outlier date cannot fall
 * in: the dummy has to be in every horizon's regression, which with long
 * differences starts one observation later. */
export function firstOutlierIndex(options: SampleOptions): number {
  return options.p + Number(options.piger_stockwell) + options.h_max;
}

export function firstOutlierReason(options: SampleOptions): string {
  return options.piger_stockwell
    ? 'the lags, one more for long differences, and the maximum horizon'
    : 'the lags and the maximum horizon';
}

/** Why the outlier dates can't be used as they are (empty when they can).
 * `periods` is the sample; `responseKeys` the responses in the model. */
export function outlierProblems(outliers: Outlier[], periods: string[], responseKeys: string[],
                                options: SampleOptions): string[] {
  const problems: string[] = [];
  const first = firstOutlierIndex(options);
  const seen = new Set<string>();
  for (const o of outliers) {
    if (!o.period) {
      problems.push('Choose a date for each outlier, or remove the empty row.');
      continue;
    }
    const index = periods.indexOf(o.period);
    if (seen.has(o.period)) problems.push(`${o.period} is listed more than once.`);
    seen.add(o.period);
    if (index < 0) problems.push(`${o.period} is outside the sample.`);
    else if (index < first) {
      problems.push(`${o.period} is too early: outlier dates start at ${periods[first] ?? 'a later date'}, after the `
        + `first ${first} observations (${firstOutlierReason(options)}).`);
    }
    if (!o.responses.some((k) => responseKeys.includes(k))) {
      problems.push(`Choose at least one response variable for ${o.period}.`);
    }
  }
  return [...new Set(problems)];
}

/** The outlier dates as the API takes them: rows of the sample and response
 * numbers, both from 0. Call only when outlierProblems() is empty. */
export function outlierPayload(outliers: Outlier[], periods: string[],
                               responseKeys: string[]): { index: number; responses: number[] }[] {
  return outliers.map((o) => ({
    index: periods.indexOf(o.period),
    responses: responseKeys.flatMap((k, i) => (o.responses.includes(k) ? [i] : [])),
  }));
}
