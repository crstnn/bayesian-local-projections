import { Box } from '@mui/material';
import { ROLE_LABEL } from '../model/dataTable';
import { useChartTokens } from '../theme';
import type { Dataset } from '../types';
import { PLOT_CONFIG, panelLayout, withSparseDates } from './charts';
import { LoadBoundary } from './LoadBoundary';
import Plot from './Plot';

/** Small multiples of the aligned series, with the chosen sample shaded. */
export default function PreviewPlots({ dataset, start, end }: { dataset: Dataset; start: string; end: string }) {
  const tokens = useChartTokens();
  const { periods } = dataset;
  const sampleStartIndex = Math.max(0, periods.indexOf(start));
  const sampleEndIndex = Math.max(sampleStartIndex, periods.indexOf(end));
  const sampleShading = {
    type: 'rect',
    xref: 'x',
    yref: 'paper',
    x0: periods[sampleStartIndex],
    x1: periods[sampleEndIndex],
    y0: 0,
    y1: 1,
    fillcolor: tokens.grid,
    opacity: 0.5,
    line: { width: 0 },
    layer: 'below',
  };

  return (
    <LoadBoundary what="These charts">
      <Box sx={{ display: 'grid', gap: 2, gridTemplateColumns: { xs: '1fr', md: '1fr 1fr', lg: '1fr 1fr 1fr' } }}>
        {dataset.series.map((series) => {
          const trace = {
            type: 'scatter',
            mode: 'lines',
            x: periods,
            y: series.values,
            name: series.name,
            line: { color: tokens.series[0], width: 2 },
            hovertemplate: '%{x}: %{y:.3f}<extra></extra>',
          };
          const layout = {
            ...withSparseDates(panelLayout(tokens, {
              title: `${series.name} · ${ROLE_LABEL[series.role]}`,
              xTitle: '',
              yTitle: series.units,
              showLegend: false,
              height: 220,
            })),
            shapes: [sampleShading],
          };
          return (
            <Plot key={series.id} config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={[trace]}
                  layout={layout} />
          );
        })}
      </Box>
    </LoadBoundary>
  );
}
