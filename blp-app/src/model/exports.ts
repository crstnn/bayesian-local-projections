import type { BlpResult, RegimesResult } from '../types';

export type Cell = string | number;

/** A statistic that is not defined is left empty in the file. */
const blankIfNull = (value: number | null): Cell => value ?? '';

/** Text a spreadsheet would read as a formula (a series named "=A1", say). */
const LOOKS_LIKE_FORMULA = /^[=+\-@\t\r]/;

/** RFC 4180 CSV: cells with commas, quotes or newlines are quoted. Text that
 * starts like a formula gets a leading apostrophe so spreadsheets show it as text. */
export function toCsv(rows: Cell[][]): string {
  const csvCell = (cell: Cell) => {
    const text = typeof cell === 'string' && LOOKS_LIKE_FORMULA.test(cell) ? `'${cell}` : String(cell);
    const needsQuotes = /[",\n]/.test(text);
    return needsQuotes ? `"${text.replace(/"/g, '""')}"` : text;
  };
  return rows.map((row) => row.map(csvCell).join(',')).join('\n') + '\n';
}

/** Prefix of the Bayesian columns: a run from the prior alone has no estimates. */
const bayesPrefix = (result: BlpResult | RegimesResult) => (result.meta.options.prior_only ? 'prior' : 'blp');

/** Impulse responses in long format: one row per variable, shock side and horizon. */
export function irfRows(result: BlpResult): Cell[][] {
  const { blp, lp, labels } = result;
  const bayes = bayesPrefix(result);
  const rows: Cell[][] = [['variable', 'shock', 'horizon',
                           `${bayes}_mean`, `${bayes}_median`, `${bayes}_lower`, `${bayes}_upper`,
                           'lp_point', 'lp_lower', 'lp_upper']];
  labels.responses.forEach((responseName, response) => {
    for (let side = 0; side < result.l; side++) {
      for (let horizon = 0; horizon <= result.h_max; horizon++) {
        const at = <T>(bands: T[][][]) => bands[response][side][horizon];
        rows.push([responseName, labels.sides[side], horizon,
                   at(blp.mean), at(blp.median), at(blp.lower), at(blp.upper),
                   at(lp.point), at(lp.lower), at(lp.upper)]);
      }
    }
  });
  return rows;
}

/** What the serial correlation file needs: either model's result has it. */
type SerialCorrelationSource = Pick<BlpResult, 'serial_correlation' | 'h_max'> & { labels: { responses: string[] } };

/** Serial correlation diagnostics in long format, for the three orders
 * reported (1, 2 and 5 with one lagged disturbance). */
export function serialCorrelationRows(result: SerialCorrelationSource): Cell[][] {
  const rows: Cell[][] = [['variable', 'order', 'horizon', 'mean', 'lower_95', 'upper_95']];
  result.serial_correlation.forEach((diagnostic) => {
    result.labels.responses.forEach((responseName, response) => {
      for (let horizon = 0; horizon <= result.h_max; horizon++) {
        rows.push([responseName, diagnostic.order, horizon,
                   blankIfNull(diagnostic.mean[response][horizon]),
                   blankIfNull(diagnostic.lower[response][horizon]),
                   blankIfNull(diagnostic.upper[response][horizon])]);
      }
    });
  });
  return rows;
}

/** The state-dependent model's impulse responses: one row per variable,
 * regime and horizon, then the regime difference (regime 0 minus regime 1).
 * The classical LP is left out of a prior-only run, as on the page: it depends on the threshold. */
export function regimeIrfRows(result: RegimesResult): Cell[][] {
  const { blp, lp, lp_at_estimate: lpAtEstimate, difference, labels } = result;
  const [lowRegime, highRegime] = labels.regimes;
  const bayes = bayesPrefix(result);
  const classicalLpColumns = result.meta.options.prior_only ? [] : [
    'lp_point', 'lp_lower', 'lp_upper', 'lp_at_estimate_point', 'lp_at_estimate_lower', 'lp_at_estimate_upper'];
  const rows: Cell[][] = [['variable', 'regime', 'horizon', `${bayes}_mean`, `${bayes}_lower`, `${bayes}_upper`,
                           ...classicalLpColumns]];
  const noClassicalLp = classicalLpColumns.map((): Cell => '');  // the difference has none
  labels.responses.forEach((responseName, response) => {
    for (let regime = 0; regime < 2; regime++) {
      for (let horizon = 0; horizon <= result.h_max; horizon++) {
        const at = (bands: (number | null)[][][]) => blankIfNull(bands[response][regime][horizon]);
        const classicalLp = [at(lp.point), at(lp.lower), at(lp.upper),
                             at(lpAtEstimate.point), at(lpAtEstimate.lower), at(lpAtEstimate.upper)];
        rows.push([responseName, labels.regimes[regime], horizon,
                   at(blp.mean), at(blp.lower), at(blp.upper),
                   ...(classicalLpColumns.length ? classicalLp : [])]);
      }
    }
    for (let horizon = 0; horizon <= result.h_max; horizon++) {
      rows.push([responseName, `${lowRegime} minus ${highRegime}`, horizon,
                 blankIfNull(difference.mean[response][horizon]),
                 blankIfNull(difference.lower[response][horizon]),
                 blankIfNull(difference.upper[response][horizon]),
                 ...noClassicalLp]);
    }
  });
  return rows;
}

/** The threshold estimate, then the weight on the low regime over the sample. */
export function regimeWeightRows(result: RegimesResult): Cell[][] {
  const { threshold, labels, regime_weights: weights } = result;
  const lowRegimeColumn = `weight_on_${labels.regimes[0].replace(/\W+/g, '_')}`;
  const rows: Cell[][] = [
    ['threshold', blankIfNull(threshold.value)],
    ['threshold_percentile', blankIfNull(threshold.percentile)],
    ['threshold_sd', blankIfNull(threshold.sd)],
    ['starting_or_fixed_threshold', blankIfNull(threshold.start)],
    [],
    ['period', lowRegimeColumn, 'weight_at_starting_threshold'],
  ];
  labels.periods.forEach((period, observation) => {
    rows.push([period, blankIfNull(weights.estimate[observation]), blankIfNull(weights.start[observation])]);
  });
  return rows;
}

/** Save text as a file in the browser. */
export function downloadText(filename: string, text: string, type = 'text/csv'): void {
  // The byte order mark makes Excel read the file as UTF-8 (series names with accents or Greek letters).
  const byteOrderMark = type === 'text/csv' ? '\uFEFF' : '';
  const url = URL.createObjectURL(new Blob([byteOrderMark + text], { type }));
  Object.assign(document.createElement('a'), { href: url, download: filename }).click();
  // Some browsers start the download after click() returns.
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}
