import type { ChartTokens } from '../theme';
import { withAlpha } from '../theme';

/** null where there is no value: lines and bands leave a gap there */
type Values = (number | null)[];

export interface BandSeries {
  name: string;
  center: Values;
  lower: Values;
  upper: Values;
  color: string;
  dashed?: boolean;
  bandAlpha?: number;
}

const DEFAULT_BAND_ALPHA = 0.18;

/** The outline of a band: along the upper bound and back along the lower one,
 * as one closed shape per run of points that have both bounds (a gap splits it). */
export function bandOutline(x: number[], lower: Values, upper: Values): { x: Values; y: Values } {
  const outline = { x: [] as Values, y: [] as Values };
  let currentRun: number[] = [];  // positions of consecutive points that have both bounds
  const closeCurrentRun = () => {
    if (!currentRun.length) return;
    const isFirstShape = outline.x.length === 0;
    if (!isFirstShape) {  // Plotly starts a new shape after a null
      outline.x.push(null);
      outline.y.push(null);
    }
    const backwards = [...currentRun].reverse();
    outline.x.push(...currentRun.map((i) => x[i]), ...backwards.map((i) => x[i]));
    outline.y.push(...currentRun.map((i) => upper[i]), ...backwards.map((i) => lower[i]));
    currentRun = [];
  };
  x.forEach((_, i) => {
    const hasBothBounds = lower[i] !== null && upper[i] !== null;
    if (hasBothBounds) currentRun.push(i);
    else closeCurrentRun();
  });
  closeCurrentRun();
  return outline;
}

/** Traces for one panel: a shaded credible/confidence band plus its center
 * line for each series. Bands are drawn first so lines sit on top. */
export function bandTraces(x: number[], seriesList: BandSeries[], showLegend: boolean): object[] {
  const bands = seriesList.map((series) => ({
    type: 'scatter',
    mode: 'lines',
    ...bandOutline(x, series.lower, series.upper),
    fill: 'toself',
    fillcolor: withAlpha(series.color, series.bandAlpha ?? DEFAULT_BAND_ALPHA),
    line: { width: 0 },
    hoverinfo: 'skip',
    showlegend: false,
    name: `${series.name} band`,
  }));
  const lines = seriesList.map((series) => ({
    type: 'scatter',
    mode: 'lines',
    x,
    y: series.center,
    name: series.name,
    line: { color: series.color, width: 2, dash: series.dashed ? 'dash' : 'solid' },
    customdata: series.lower.map((lowerValue, i) => [lowerValue, series.upper[i]]),
    hovertemplate: `${series.name}: %{y:.3f} [%{customdata[0]:.3f}, %{customdata[1]:.3f}]<extra></extra>`,
    showlegend: showLegend,
  }));
  return [...bands, ...lines];
}

export interface PanelOptions {
  title: string;
  xTitle: string;
  yTitle: string;
  xRange?: [number, number];
  yRange?: [number, number];
  showLegend: boolean;
  height?: number;
}

/** A Plotly layout; `xaxis` is typed so that callers can adjust it. */
export interface PanelLayout {
  xaxis: Record<string, unknown>;
  [setting: string]: unknown;
}

const DEFAULT_PANEL_HEIGHT = 300;

/** The layout every chart panel shares: title, axes and legend in the theme's colours. */
export function panelLayout(tokens: ChartTokens, options: PanelOptions): PanelLayout {
  const axis = {
    gridcolor: tokens.grid,
    zerolinecolor: tokens.zero,
    zerolinewidth: 1.5,
    linecolor: tokens.baseline,
    tickfont: { color: tokens.muted, size: 11 },
    exponentformat: 'power', // 4×10⁻⁶ rather than SI prefixes like "4µ"
    title: { font: { color: tokens.textSecondary, size: 12 } },
  };
  const bottomMargin = options.showLegend ? 72 : 44;
  return {
    title: { text: options.title, font: { color: tokens.textPrimary, size: 14 }, x: 0, xanchor: 'left' },
    height: options.height ?? DEFAULT_PANEL_HEIGHT,
    margin: { l: 56, r: 12, t: 40, b: bottomMargin },
    // Opaque so a downloaded PNG stays readable on a page of another colour.
    paper_bgcolor: tokens.surface,
    plot_bgcolor: 'rgba(0,0,0,0)',
    font: { color: tokens.textSecondary, family: '"Inter Variable", Inter, system-ui, sans-serif' },
    hovermode: 'x unified',
    hoverlabel: { bgcolor: tokens.surface, bordercolor: tokens.baseline, font: { color: tokens.textPrimary } },
    showlegend: options.showLegend,
    legend: { orientation: 'h', y: -0.28, x: 0, font: { color: tokens.textSecondary, size: 11 } },
    xaxis: {
      ...axis,
      title: { ...axis.title, text: options.xTitle },
      zeroline: false,
      ...(options.xRange ? { range: options.xRange } : {}),
    },
    yaxis: {
      ...axis,
      title: { ...axis.title, text: options.yTitle },
      zeroline: true,
      ...(options.yRange ? { range: options.yRange } : {}),
    },
  };
}

/** Period labels are categories; show a handful, unrotated. */
export function withSparseDates(layout: PanelLayout, tickCount = 6): PanelLayout {
  return { ...layout, xaxis: { ...layout.xaxis, nticks: tickCount, tickangle: 0 } };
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
