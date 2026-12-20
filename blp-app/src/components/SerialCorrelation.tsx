import { Paper, Stack, Table, TableBody, TableCell, TableRow, Typography } from '@mui/material';
import type { ReactNode } from 'react';
import { ordinal } from '../model/format';
import type { ChartTokens } from '../theme';
import type { BlpResult, RegimesResult } from '../types';
import ChartGrid from './ChartGrid';
import ChartPanel from './ChartPanel';
import { bandTraces, panelLayout } from './charts';

const formatCorrelation = (value: number | null) => (value === null ? 'n/a' : value.toFixed(4));

function SummaryRow({ label, value }: { label: ReactNode; value: string }) {
  return (
    <TableRow>
      <TableCell>{label}</TableCell>
      <TableCell align="right">{value}</TableCell>
    </TableRow>
  );
}

/** Serial correlation of the projection errors: the averages, then each of the three orders by horizon. */
export default function SerialCorrelation({ result, horizons, horizonUnit, tokens }: {
  result: BlpResult | RegimesResult; horizons: number[]; horizonUnit: string; tokens: ChartTokens;
}) {
  const { summary, labels } = result;
  // The second of the three orders reported: one more than the number of control lags
  const nextOrder = result.serial_correlation[1].order;
  const controlLags = nextOrder - 1;
  const hasHorizonsForNextOrder = nextOrder <= result.h_max;
  const isLpIv = result.meta.options.identification === 'iv';
  const whatLeavesNextOrder = controlLags === 1
    ? ' the control (one lag of the previous-horizon disturbance) leaves'
    : ` the ${controlLags} control lags leave`;

  return (
    <Stack spacing={2}>
      <Typography variant="h6">Serial correlation of the projection errors</Typography>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 }, maxWidth: 640 }}>
        <Table size="small">
          <TableBody>
            <SummaryRow label="Average absolute correlation of errors across variables, per horizon"
                        value={formatCorrelation(summary.avg_abs_cross_correlation)} />
            <SummaryRow label="Average first-order serial correlation (all variables and horizons)"
                        value={formatCorrelation(summary.avg_first_order_serial_correlation)} />
            {hasHorizonsForNextOrder ? (
              <SummaryRow label={<>Average {ordinal(nextOrder)}-order serial correlation (horizons h ≥ {nextOrder})</>}
                          value={formatCorrelation(summary.avg_next_order_serial_correlation)} />
            ) : (
              <TableRow>
                <TableCell colSpan={2}>
                  No average {ordinal(nextOrder)}-order serial correlation: it is taken over
                  horizons h ≥ {nextOrder}, and the maximum horizon is {result.h_max}.
                </TableCell>
              </TableRow>
            )}
          </TableBody>
        </Table>
      </Paper>
      {result.serial_correlation.map((diagnostic) => {
        const orderName = `${ordinal(diagnostic.order)}-order`;
        return (
          <ChartGrid key={diagnostic.order}>
            {labels.responses.map((responseName, responseIndex) => {
              const band = {
                name: orderName,
                center: diagnostic.mean[responseIndex],
                lower: diagnostic.lower[responseIndex],
                upper: diagnostic.upper[responseIndex],
                color: tokens.series[0],
              };
              const layout = panelLayout(tokens, {
                title: `${orderName} serial correlation · ${responseName}`,
                xTitle: `Horizon (${horizonUnit})`,
                yTitle: '',
                yRange: [-1, 1],
                showLegend: false,
                height: 240,
              });
              return <ChartPanel key={responseName} data={bandTraces(horizons, [band], false)} layout={layout} />;
            })}
          </ChartGrid>
        );
      })}
      <Typography variant="body2" color="text.secondary">
        Posterior means with 95% credible intervals. The {ordinal(nextOrder)} order is the lowest that
        {whatLeavesNextOrder},
        so it shows whether enough lags were included.
        {isLpIv && ` With LP-IV nothing is estimated for ${labels.responses[0]} at horizon 0, so no statistic is shown there.`}
      </Typography>
    </Stack>
  );
}
