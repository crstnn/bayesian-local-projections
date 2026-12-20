import { Paper } from '@mui/material';
import { PLOT_CONFIG, type PanelLayout } from './charts';
import Plot from './Plot';

/** One chart in an outlined panel. */
export default function ChartPanel({ data, layout }: { data: object[]; layout: PanelLayout }) {
  return (
    <Paper variant="outlined" sx={{ p: 1 }}>
      <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={data} layout={layout} />
    </Paper>
  );
}
