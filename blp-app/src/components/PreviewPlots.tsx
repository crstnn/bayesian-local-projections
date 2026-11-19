import { Box, useColorScheme } from '@mui/material';
import type { Dataset } from '../types';
import { chartTokens } from '../theme';
import { PLOT_CONFIG, panelLayout } from './charts';
import { LoadBoundary } from './LoadBoundary';
import Plot from './Plot';

const ROLE: Record<string, string> = { shock: 'Shock', response: 'Response', control: 'Control' };

/** Period labels are categories; show a handful, unrotated. */
function withSparseDates(layout: object): object {
  const l = layout as { xaxis: object };
  return { ...l, xaxis: { ...l.xaxis, nticks: 6, tickangle: 0 } };
}

/** Small multiples of the aligned series, with the chosen sample shaded. */
export default function PreviewPlots({ dataset, start, end }: { dataset: Dataset; start: string; end: string }) {
  const { mode, systemMode } = useColorScheme();
  const t = chartTokens((mode === 'system' ? systemMode : mode) === 'dark' ? 'dark' : 'light');
  const i0 = Math.max(0, dataset.periods.indexOf(start));
  const i1 = Math.max(i0, dataset.periods.indexOf(end));
  const x = dataset.periods;

  return (
    <LoadBoundary what="These charts">
    <Box sx={{ display: 'grid', gap: 2, gridTemplateColumns: { xs: '1fr', md: '1fr 1fr', lg: '1fr 1fr 1fr' } }}>
      {dataset.series.map((s) => (
        <Plot key={s.id} config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
              data={[{ type: 'scatter', mode: 'lines', x, y: s.values, name: s.name,
                       line: { color: t.series[0], width: 2 },
                       hovertemplate: `%{x}: %{y:.3f}<extra></extra>` }]}
              layout={{
                ...withSparseDates(panelLayout(t, { title: `${s.name} · ${ROLE[s.role]}`, xTitle: '', yTitle: s.units,
                                                    showLegend: false, height: 220 })),
                shapes: [{ type: 'rect', xref: 'x', yref: 'paper', x0: x[i0], x1: x[i1], y0: 0, y1: 1,
                           fillcolor: t.grid, opacity: 0.5, line: { width: 0 }, layer: 'below' }],
              }} />
      ))}
    </Box>
    </LoadBoundary>
  );
}
