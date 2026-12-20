import type { BlpResult, RegimesResult } from '../types';

export type Cell = string | number;

/** RFC 4180 CSV: cells with commas, quotes or newlines are quoted. */
export function toCsv(rows: Cell[][]): string {
  const cell = (v: Cell) => {
    const s = String(v);
    return /[",\n]/.test(s) ? `"${s.replace(/"/g, '""')}"` : s;
  };
  return rows.map((r) => r.map(cell).join(',')).join('\n') + '\n';
}

/** Impulse responses in long format: one row per variable, shock side and horizon. */
export function irfRows(r: BlpResult): Cell[][] {
  const rows: Cell[][] = [['variable', 'shock', 'horizon', 'blp_mean', 'blp_median', 'blp_lower', 'blp_upper',
                           'lp_point', 'lp_lower', 'lp_upper']];
  r.labels.responses.forEach((name, j) => {
    for (let s = 0; s < r.l; s++) {
      for (let h = 0; h <= r.h_max; h++) {
        rows.push([name, r.labels.sides[s], h, r.blp.mean[j][s][h], r.blp.median[j][s][h], r.blp.lower[j][s][h],
                   r.blp.upper[j][s][h], r.lp.point[j][s][h], r.lp.lower[j][s][h], r.lp.upper[j][s][h]]);
      }
    }
  });
  return rows;
}

/** Serial correlation diagnostics in long format, for the three orders
 * reported (1, 2 and 5 with one lagged disturbance). A statistic that is not
 * defined is left empty. */
export function serialCorrelationRows(r: Pick<BlpResult, 'serial_correlation' | 'h_max'> & { labels: { responses: string[] } }): Cell[][] {
  const rows: Cell[][] = [['variable', 'order', 'horizon', 'mean', 'lower_95', 'upper_95']];
  r.serial_correlation.forEach((sc) => {
    r.labels.responses.forEach((name, j) => {
      for (let h = 0; h <= r.h_max; h++) {
        rows.push([name, sc.order, h, sc.mean[j][h] ?? '', sc.lower[j][h] ?? '', sc.upper[j][h] ?? '']);
      }
    });
  });
  return rows;
}

/** The state-dependent model's impulse responses: one row per variable,
 * regime and horizon, then the regime difference (regime 0 minus regime 1). */
export function regimeIrfRows(r: RegimesResult): Cell[][] {
  const v = (x: number | null) => x ?? '';
  const rows: Cell[][] = [['variable', 'regime', 'horizon', 'blp_mean', 'blp_lower', 'blp_upper',
                           'lp_point', 'lp_lower', 'lp_upper', 'lp_at_estimate_point', 'lp_at_estimate_lower',
                           'lp_at_estimate_upper']];
  r.labels.responses.forEach((name, j) => {
    for (let g = 0; g < 2; g++) {
      for (let h = 0; h <= r.h_max; h++) {
        rows.push([name, r.labels.regimes[g], h, v(r.blp.mean[j][g][h]), v(r.blp.lower[j][g][h]), v(r.blp.upper[j][g][h]),
                   v(r.lp.point[j][g][h]), v(r.lp.lower[j][g][h]), v(r.lp.upper[j][g][h]),
                   v(r.lp_at_estimate.point[j][g][h]), v(r.lp_at_estimate.lower[j][g][h]), v(r.lp_at_estimate.upper[j][g][h])]);
      }
    }
    for (let h = 0; h <= r.h_max; h++) {
      rows.push([name, `${r.labels.regimes[0]} minus ${r.labels.regimes[1]}`, h, v(r.difference.mean[j][h]),
                 v(r.difference.lower[j][h]), v(r.difference.upper[j][h]), '', '', '', '', '', '']);
    }
  });
  return rows;
}

/** The threshold estimate, then the weight on the low regime over the sample. */
export function regimeWeightRows(r: RegimesResult): Cell[][] {
  const v = (x: number | null) => x ?? '';
  const th = r.threshold;
  const rows: Cell[][] = [
    ['threshold', v(th.value)], ['threshold_percentile', v(th.percentile)], ['threshold_sd', v(th.sd)],
    ['starting_or_fixed_threshold', v(th.start)], [],
    ['period', `weight_on_${r.labels.regimes[0].replace(/\W+/g, '_')}`, 'weight_at_starting_threshold'],
  ];
  r.labels.periods.forEach((p, t) => rows.push([p, v(r.regime_weights.estimate[t]), v(r.regime_weights.start[t])]));
  return rows;
}

/** Save text as a file in the browser. */
export function downloadText(filename: string, text: string, type = 'text/csv'): void {
  const url = URL.createObjectURL(new Blob([text], { type }));
  Object.assign(document.createElement('a'), { href: url, download: filename }).click();
  URL.revokeObjectURL(url);
}
