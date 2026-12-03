import type { BlpResult } from '../types';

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
export function serialCorrelationRows(r: BlpResult): Cell[][] {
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

/** Save text as a file in the browser. */
export function downloadText(filename: string, text: string, type = 'text/csv'): void {
  const url = URL.createObjectURL(new Blob([text], { type }));
  Object.assign(document.createElement('a'), { href: url, download: filename }).click();
  URL.revokeObjectURL(url);
}
