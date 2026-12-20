import { Alert, Box, Paper, Table, TableBody, TableCell, TableRow, Typography } from '@mui/material';
import { formatNumber, ordinalToOneDecimal } from '../model/format';
import { largestRegimeWeights, REGIME_REACHED_WEIGHT } from '../model/regimes';
import type { ChartTokens } from '../theme';
import type { RegimesResult } from '../types';
import { PLOT_CONFIG, panelLayout } from './charts';
import { LoadBoundary } from './LoadBoundary';
import Plot from './Plot';

type Density = (number | null)[];

// The threshold chart shows the percentiles where a density is above this share of its peak...
const VISIBLE_SHARE_OF_PEAK = 0.01;
// ...with this margin, in percentile points, on each side
const PERCENTILE_AXIS_MARGIN = 5;

/** The part of the percentile axis where the posterior or the prior has visible
 * mass: the grid spans 0 to 100, but the densities usually sit in a narrow stretch of it. */
function visiblePercentileRange(percentiles: (number | null)[], densities: Density[]): [number, number] {
  const peaks = densities.map((density) => Math.max(...density.map((value) => value ?? 0)));
  const hasVisibleMass = (gridIndex: number) => densities.some(
    (density, densityIndex) => (density[gridIndex] ?? 0) > VISIBLE_SHARE_OF_PEAK * peaks[densityIndex]);
  const visiblePercentiles = percentiles.filter(
    (percentile, gridIndex): percentile is number => percentile !== null && hasVisibleMass(gridIndex));
  if (!visiblePercentiles.length) return [0, 100];
  return [
    Math.max(0, Math.min(...visiblePercentiles) - PERCENTILE_AXIS_MARGIN),
    Math.min(100, Math.max(...visiblePercentiles) + PERCENTILE_AXIS_MARGIN),
  ];
}

/** Rounded down, so that a weight just under the 0.9 that counts as reached is not shown as 0.90. */
const roundDownToTwoDecimals = (weight: number) => Math.floor(weight * 100) / 100;

/** The threshold of the state-dependent model: its estimate (or the imposed
 * value), warnings about the regimes it leaves, and its posterior against its prior. */
export default function ThresholdSummary({ result, tokens }: { result: RegimesResult; tokens: ChartTokens }) {
  const { threshold, labels } = result;
  const [lowRegime, highRegime] = labels.regimes;
  const percentileText = threshold.percentile === null ? 'n/a' : ordinalToOneDecimal(threshold.percentile);
  const percentileRow = { label: 'Percentile of the transition variable', value: percentileText };
  const rows = threshold.estimated
    ? [
        { label: 'Estimate (posterior mean)', value: formatNumber(threshold.value) },
        percentileRow,
        { label: 'Posterior standard deviation', value: formatNumber(threshold.sd) },
      ]
    : [{ label: 'Imposed threshold', value: formatNumber(threshold.value) }, percentileRow];

  const [largestLowWeight, largestHighWeight] = largestRegimeWeights(result.regime_weights.estimate);
  const regimesNotReached = [
    { regime: lowRegime, largestWeight: largestLowWeight },
    { regime: highRegime, largestWeight: largestHighWeight },
  ].filter(({ largestWeight }) => largestWeight < REGIME_REACHED_WEIGHT);
  const [massNearLowerEnd, massNearUpperEnd] = threshold.mass_near_ends ?? [null, null];

  const grid = threshold.grid;
  const gridColumns = { xs: '1fr', md: grid ? '1fr 1.4fr' : '1fr' };

  return (
    <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
      <Typography variant="subtitle1" sx={{ mb: 1 }}>Threshold ({labels.transition})</Typography>
      <Box sx={{ display: 'grid', gap: 3, gridTemplateColumns: gridColumns }}>
        <Box>
          <Table size="small" sx={{ maxWidth: 480 }}>
            <TableBody>
              {rows.map(({ label, value }) => (
                <TableRow key={label}>
                  <TableCell>{label}</TableCell>
                  <TableCell align="right">{value}</TableCell>
                </TableRow>
              ))}
            </TableBody>
          </Table>
          <Typography variant="body2" color="text.secondary" sx={{ mt: 1.5 }}>
            Below the threshold is the {lowRegime} regime, above it the {highRegime} regime.
          </Typography>
          {threshold.at_bound && (
            <Alert severity="warning" sx={{ mt: 2 }}>
              The threshold estimate piles up at an end of its range (posterior probability near the lower and upper
              ends: {formatNumber(massNearLowerEnd, 2)} and {formatNumber(massNearUpperEnd, 2)}). In small
              samples this usually means a regime with very few observations fits too closely. Try the informative prior,
              with a centre you choose.
            </Alert>
          )}
          {regimesNotReached.map(({ regime, largestWeight }) => (
            <Alert key={regime} severity="warning" sx={{ mt: 2 }}>
              No observation is firmly in the {regime} regime: the largest weight on it
              is {formatNumber(roundDownToTwoDecimals(largestWeight), 2)}. Its
              responses are an extrapolation beyond the sample.
            </Alert>
          ))}
          {threshold.few_observations && !threshold.at_bound && (
            <Alert severity="warning" sx={{ mt: 2 }}>
              The estimate leaves fewer than 10% of the observations in one regime, so that regime's responses rest on
              very few observations. Check the threshold's posterior against its prior.
            </Alert>
          )}
        </Box>
        {grid && (
          <LoadBoundary what="This chart">
            <ThresholdDensityChart grid={grid} posteriorMeanPercentile={threshold.percentile}
                                   transitionName={labels.transition} tokens={tokens} />
          </LoadBoundary>
        )}
      </Box>
    </Paper>
  );
}

/** The threshold's posterior and prior over the percentiles of the transition variable. */
function ThresholdDensityChart({ grid, posteriorMeanPercentile, transitionName, tokens }: {
  grid: NonNullable<RegimesResult['threshold']['grid']>;
  posteriorMeanPercentile: number | null;
  transitionName: string;
  tokens: ChartTokens;
}) {
  const posteriorColor = tokens.series[0];
  const densityTrace = (name: string, density: Density, line: object) => ({
    type: 'scatter',
    mode: 'lines',
    x: grid.percentile,
    y: density,
    name,
    customdata: grid.value,  // the threshold in the units of the transition variable, for the hover text
    line,
    hovertemplate: `${name} %{y:.3g} (${transitionName} %{customdata:.3g})<extra></extra>`,
  });
  const traces = [
    densityTrace('Prior', grid.prior_per_percentile, { color: tokens.muted, width: 1.5, dash: 'dash' }),
    densityTrace('Posterior', grid.posterior_per_percentile, { color: posteriorColor, width: 2 }),
  ];
  // The posterior mean, as a dotted vertical line (as in the MATLAB figure)
  const posteriorMeanLine = posteriorMeanPercentile === null ? [] : [{
    type: 'line',
    x0: posteriorMeanPercentile,
    x1: posteriorMeanPercentile,
    yref: 'paper',
    y0: 0,
    y1: 1,
    line: { color: posteriorColor, width: 1, dash: 'dot' },
  }];
  const layout = {
    ...panelLayout(tokens, {
      title: 'Posterior and prior of the threshold',
      xTitle: `Percentile of ${transitionName}`,
      yTitle: 'density per percentile point',
      xRange: visiblePercentileRange(grid.percentile, [grid.posterior_per_percentile, grid.prior_per_percentile]),
      showLegend: true,
      height: 280,
    }),
    shapes: posteriorMeanLine,
  };
  return <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={traces} layout={layout} />;
}
