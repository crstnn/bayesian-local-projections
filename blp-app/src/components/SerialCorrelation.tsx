import { Paper, Stack, Table, TableBody, TableCell, TableRow, Typography } from '@mui/material';
import type { chartTokens } from '../theme';
import type { BlpResult, RegimesResult } from '../types';
import { bandTraces, ordinal, PLOT_CONFIG, panelLayout } from './charts';
import ChartGrid from './ChartGrid';
import Plot from './Plot';

/** Serial correlation of the projection errors: the averages, then each of the three orders by horizon. */
export default function SerialCorrelation({ result, x, unit, t }: {
  result: BlpResult | RegimesResult; x: number[]; unit: string; t: ReturnType<typeof chartTokens>;
}) {
    const next = result.serial_correlation[1].order;
    const show = (v: number | null) => (v === null ? 'n/a' : v.toFixed(4));
    const iv = result.meta.options.identification === 'iv';
    return (
      <Stack spacing={2}>
        <Typography variant="h6">Serial correlation of the projection errors</Typography>
        <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 }, maxWidth: 640 }}>
          <Table size="small">
            <TableBody>
              <TableRow><TableCell>Average absolute correlation of errors across variables, per horizon</TableCell>
                <TableCell align="right">{show(result.summary.avg_abs_cross_correlation)}</TableCell></TableRow>
              <TableRow><TableCell>Average first-order serial correlation (all variables and horizons)</TableCell>
                <TableCell align="right">{show(result.summary.avg_first_order_serial_correlation)}</TableCell></TableRow>
              {next > result.h_max
                ? <TableRow><TableCell colSpan={2}>No average {ordinal(next)}-order serial correlation: it is taken over
                    horizons h ≥ {next}, and the maximum horizon is {result.h_max}.</TableCell></TableRow>
                : <TableRow><TableCell>Average {ordinal(next)}-order serial correlation (horizons h ≥ {next})</TableCell>
                    <TableCell align="right">{show(result.summary.avg_next_order_serial_correlation)}</TableCell></TableRow>}
            </TableBody>
          </Table>
        </Paper>
        {result.serial_correlation.map((sc) => (
          <ChartGrid key={sc.order}>
            {result.labels.responses.map((name, j) => (
              <Paper key={name} variant="outlined" sx={{ p: 1 }}>
                <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                      data={bandTraces(x, [{ name: `${ordinal(sc.order)}-order`, center: sc.mean[j],
                                            lower: sc.lower[j], upper: sc.upper[j], color: t.series[0] }], false)}
                      layout={panelLayout(t, { title: `${ordinal(sc.order)}-order serial correlation · ${name}`,
                                               xTitle: `Horizon (${unit})`, yTitle: '', yRange: [-1, 1],
                                               showLegend: false, height: 240 })} />
              </Paper>
            ))}
          </ChartGrid>
        ))}
        <Typography variant="body2" color="text.secondary">
          Posterior means with 95% credible intervals. The {ordinal(next)} order is the lowest that
          {next === 2 ? ' the control (one lag of the previous-horizon disturbance) leaves' : ` the ${next - 1} control lags leave`},
          so it shows whether enough lags were included.
          {iv && ` With LP-IV nothing is estimated for ${result.labels.responses[0]} at horizon 0, so no statistic is shown there.`}
        </Typography>
      </Stack>
    );
}
