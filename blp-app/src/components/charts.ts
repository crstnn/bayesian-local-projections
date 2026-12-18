import type { ChartTokens } from '../theme';
import { withAlpha } from '../theme';

export interface BandSeries {
  name: string;
  /** null where there is no value: the line and band leave a gap there */
  center: (number | null)[];
  lower: (number | null)[];
  upper: (number | null)[];
  color: string;
  dashed?: boolean;
  bandAlpha?: number;
}

/** Traces for one panel: a shaded credible/confidence band plus its center
 * line for each series. Bands are drawn first so lines sit on top. */
/** 1 → '1st', 2 → '2nd', 3 → '3rd', 11 → '11th', 22 → '22nd', 12.5 → '12.5th'. */
export function ordinal(n: number): string {
  if (!Number.isInteger(n)) return `${n}th`;
  const tens = n % 100;
  const suffix = tens >= 11 && tens <= 13 ? 'th' : (['th', 'st', 'nd', 'rd'][n % 10] ?? 'th');
  return `${n}${suffix}`;
}

/** The outline of a band: along the upper bound and back along the lower one,
 * as one closed shape per run of points that have both bounds (a gap splits it). */
export function bandOutline(x: number[], lower: (number | null)[], upper: (number | null)[]):
  { x: (number | null)[]; y: (number | null)[] } {
  const out = { x: [] as (number | null)[], y: [] as (number | null)[] };
  let run: number[] = [];
  const close = () => {
    if (!run.length) return;
    if (out.x.length) { out.x.push(null); out.y.push(null); }
    const back = [...run].reverse();
    out.x.push(...run.map((i) => x[i]), ...back.map((i) => x[i]));
    out.y.push(...run.map((i) => upper[i]), ...back.map((i) => lower[i]));
    run = [];
  };
  x.forEach((_, i) => {
    if (lower[i] === null || upper[i] === null) close();
    else run.push(i);
  });
  close();
  return out;
}

export function bandTraces(x: number[], series: BandSeries[], showLegend: boolean): object[] {
  const bands = series.map((s) => ({
    type: 'scatter',
    mode: 'lines',
    ...bandOutline(x, s.lower, s.upper),
    fill: 'toself',
    fillcolor: withAlpha(s.color, s.bandAlpha ?? 0.18),
    line: { width: 0 },
    hoverinfo: 'skip',
    showlegend: false,
    name: `${s.name} band`,
  }));
  const lines = series.map((s) => ({
    type: 'scatter',
    mode: 'lines',
    x,
    y: s.center,
    name: s.name,
    line: { color: s.color, width: 2, dash: s.dashed ? 'dash' : 'solid' },
    customdata: s.lower.map((lo, i) => [lo, s.upper[i]]),
    hovertemplate: `${s.name}: %{y:.3f} [%{customdata[0]:.3f}, %{customdata[1]:.3f}]<extra></extra>`,
    showlegend: showLegend,
  }));
  return [...bands, ...lines];
}

export function panelLayout(t: ChartTokens, opts: { title: string; xTitle: string; yTitle: string;
  yRange?: [number, number]; showLegend: boolean; height?: number }): object {
  const axis = {
    gridcolor: t.grid,
    zerolinecolor: t.zero,
    zerolinewidth: 1.5,
    linecolor: t.baseline,
    tickfont: { color: t.muted, size: 11 },
    exponentformat: 'power', // 4×10⁻⁶ rather than SI prefixes like "4µ"
    title: { font: { color: t.textSecondary, size: 12 } },
  };
  return {
    title: { text: opts.title, font: { color: t.textPrimary, size: 14 }, x: 0, xanchor: 'left' },
    height: opts.height ?? 300,
    margin: { l: 56, r: 12, t: 40, b: opts.showLegend ? 72 : 44 },
    paper_bgcolor: 'rgba(0,0,0,0)',
    plot_bgcolor: 'rgba(0,0,0,0)',
    font: { color: t.textSecondary, family: '"Inter Variable", Inter, system-ui, sans-serif' },
    hovermode: 'x unified',
    hoverlabel: { bgcolor: t.surface, bordercolor: t.baseline, font: { color: t.textPrimary } },
    showlegend: opts.showLegend,
    legend: { orientation: 'h', y: -0.28, x: 0, font: { color: t.textSecondary, size: 11 } },
    xaxis: { ...axis, title: { ...axis.title, text: opts.xTitle }, zeroline: false },
    yaxis: { ...axis, title: { ...axis.title, text: opts.yTitle }, zeroline: true,
             ...(opts.yRange ? { range: opts.yRange } : {}) },
  };
}

/** Period labels are categories; show a handful, unrotated. */
export function withSparseDates(layout: object, nticks = 6): object {
  const l = layout as { xaxis: object };
  return { ...l, xaxis: { ...l.xaxis, nticks, tickangle: 0 } };
}

export const PLOT_CONFIG = {
  displaylogo: false,
  // No "Share chart" button: Plotly 4 shows it by default and it uploads the
  // chart and its data to Plotly Cloud. An empty server URL backs that up.
  showSendToCloud: false,
  plotlyServerURL: '',
  responsive: true,
  modeBarButtonsToRemove: ['lasso2d', 'select2d', 'autoScale2d'],
  toImageButtonOptions: { format: 'png', scale: 2 },
};
