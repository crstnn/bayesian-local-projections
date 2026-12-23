import DownloadIcon from '@mui/icons-material/Download';
import { Box, Button, Chip, FormControlLabel, Paper, Stack, Switch, Typography } from '@mui/material';
import { useState } from 'react';
import { downloadText, regimeIrfRows, regimeWeightRows, serialCorrelationRows, toCsv } from '../model/exports';
import { HORIZON_UNIT, shockDescription } from '../model/format';
import { DEFAULT_GAMMA } from '../model/options';
import { useChartTokens } from '../theme';
import type { RegimesResult } from '../types';
import ChartGrid from './ChartGrid';
import ChartPanel from './ChartPanel';
import { bandTraces, PLOT_CONFIG, panelLayout, withSparseDates, type BandSeries } from './charts';
import DifferenceCharts from './DifferenceCharts';
import { LoadBoundary } from './LoadBoundary';
import Plot from './Plot';
import { ChangedSettingsChips, DrawsChip, SampleChip } from './ResultChips';
import SerialCorrelation from './SerialCorrelation';
import ThresholdSummary from './ThresholdSummary';

const REGIME_INDICES = [0, 1];  // 0: low transition variable, 1: high
const CLASSICAL_LP_BAND_ALPHA = 0.08;
const WEIGHT_CHART_DATE_TICKS = 12;

/** Results of the state-dependent model: responses in each regime, their
 * difference, the threshold and the regime weights over the sample. */
export default function RegimesResults({ result }: { result: RegimesResult }) {
  const tokens = useChartTokens();
  const [showClassicalLp, setShowClassicalLp] = useState(false);
  const [showSerialCorrelation, setShowSerialCorrelation] = useState(false);
  const { labels, meta, threshold } = result;
  const options = meta.options;
  const horizons = Array.from({ length: result.h_max + 1 }, (_, horizon) => horizon);
  const horizonUnit = HORIZON_UNIT[options.frequency];
  const coveragePercent = Math.round(meta.coverage * 100);
  const [lowRegime, highRegime] = labels.regimes;
  const regimeColors = [tokens.series[0], tokens.series[1]];
  const gamma = options.regimes?.gamma ?? DEFAULT_GAMMA;
  // The prior responses do not depend on the threshold, so nothing about it is shown with them
  const priorOnly = options.prior_only;
  const bayesLabel = priorOnly ? 'Prior' : 'BLP';
  const distribution = priorOnly ? 'prior' : 'posterior';
  const intervalName = priorOnly ? 'prior interval' : 'credible interval';

  // With an estimated threshold the comparison is the classical LP at that estimate
  const classicalLp = threshold.estimated ? result.lp_at_estimate : result.lp;
  const classicalLpHasGaps = classicalLp.point.some(
    (byRegime) => byRegime.some((byHorizon) => byHorizon.some((value) => value === null)));
  const classicalLpSwitchLabel = `Compare with classical LP${threshold.estimated ? ' at the estimated threshold' : ''} `
    + '(Newey-West)';

  /** The series of one response's chart: BLP in each regime, then the classical LP in each when shown. */
  const responseSeries = (responseIndex: number): BandSeries[] => {
    const blpSeries = REGIME_INDICES.map((regime) => ({
      name: `${bayesLabel} · ${labels.regimes[regime]}`,
      center: result.blp.mean[responseIndex][regime],
      lower: result.blp.lower[responseIndex][regime],
      upper: result.blp.upper[responseIndex][regime],
      color: regimeColors[regime],
    }));
    if (!showClassicalLp) return blpSeries;
    const classicalLpSeries = REGIME_INDICES.map((regime) => ({
      name: `LP · ${labels.regimes[regime]}`,
      center: classicalLp.point[responseIndex][regime],
      lower: classicalLp.lower[responseIndex][regime],
      upper: classicalLp.upper[responseIndex][regime],
      color: regimeColors[regime],
      dashed: true,
      bandAlpha: CLASSICAL_LP_BAND_ALPHA,
    }));
    return [...blpSeries, ...classicalLpSeries];
  };

  const weightTrace = {
    type: 'scatter',
    mode: 'lines',
    x: labels.periods,
    y: result.regime_weights.estimate,
    name: threshold.estimated ? 'At the estimated threshold' : 'At the imposed threshold',
    line: { color: tokens.series[0], width: 2 },
    hovertemplate: '%{x}: %{y:.2f}<extra></extra>',
  };
  const weightLayout = withSparseDates(
    panelLayout(tokens, {
      title: `Weight on ${lowRegime}`, xTitle: '', yTitle: 'weight', yRange: [0, 1], showLegend: false, height: 260,
    }),
    WEIGHT_CHART_DATE_TICKS);

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Stack direction="row" spacing={1} useFlexGap sx={{ flexWrap: 'wrap' }}>
          <Chip color="secondary" variant="outlined" label={`State-dependent · transition: ${labels.transition}`} />
          <SampleChip periods={labels.periods} meta={meta} />
          <Chip label={`${coveragePercent}% equal-tailed bands`} />
          {priorOnly
            ? <Chip color="warning" label="Simulated from the prior" />
            : <Chip label={threshold.estimated ? 'Threshold estimated' : 'Threshold imposed'} />}
          <Chip label={options.identification === 'normalize' ? 'Unit-normalized' : 'Raw responses'} />
          {options.piger_stockwell && <Chip label="Long differences (Piger-Stockwell)" />}
          <ChangedSettingsChips meta={meta} />
          <DrawsChip meta={meta} />
        </Stack>
        <Stack direction="row" spacing={3} useFlexGap sx={{ mt: 2, flexWrap: 'wrap', rowGap: 0.5 }}>
          <FormControlLabel
            disabled={priorOnly}
            control={<Switch checked={showClassicalLp} onChange={(event) => setShowClassicalLp(event.target.checked)} />}
            label={classicalLpSwitchLabel} />
          <FormControlLabel
            disabled={priorOnly}
            control={<Switch checked={showSerialCorrelation}
                             onChange={(event) => setShowSerialCorrelation(event.target.checked)} />}
            label="Serial correlation diagnostics" />
          <Box sx={{ flexGrow: 1 }} />
          <Button startIcon={<DownloadIcon />}
                  onClick={() => downloadText('blp_regimes_impulse_responses.csv', toCsv(regimeIrfRows(result)))}>
            Impulse responses (CSV)
          </Button>
          <Button startIcon={<DownloadIcon />} disabled={priorOnly}
                  onClick={() => downloadText('blp_regimes_threshold_weights.csv', toCsv(regimeWeightRows(result)))}>
            Threshold and weights (CSV)
          </Button>
          <Button startIcon={<DownloadIcon />} disabled={priorOnly}
                  onClick={() => downloadText('blp_regimes_serial_correlation.csv', toCsv(serialCorrelationRows(result)))}>
            Diagnostics (CSV)
          </Button>
        </Stack>
      </Paper>

      {!priorOnly && <ThresholdSummary result={result} tokens={tokens} />}

      <Typography variant="h6">Responses in each regime</Typography>
      <ChartGrid>
        {labels.responses.map((responseName, responseIndex) => {
          const layout = panelLayout(tokens, {
            title: responseName,
            xTitle: `Horizon (${horizonUnit})`,
            yTitle: labels.units[responseIndex],
            showLegend: true,
          });
          const traces = bandTraces(horizons, responseSeries(responseIndex), true);
          return <ChartPanel key={responseName} data={traces} layout={layout} />;
        })}
      </ChartGrid>
      <Typography variant="body2" color="text.secondary">
        Lines: {distribution} mean in each regime{showClassicalLp ? ' (solid) and classical LP point estimate (dashed)' : ''}.
        Shaded: {coveragePercent}% {intervalName}{showClassicalLp ? ' and confidence interval' : ''}. Responses
        to {shockDescription(labels, options.identification)},
        {' '}with all the weight on one regime: {lowRegime} (below the threshold) or {highRegime}.
        {showClassicalLp && classicalLpHasGaps
          && ' The classical LP stops where its regression has at least as many regressors as observations.'}
      </Typography>

      <Typography variant="h6">Difference: {lowRegime} minus {highRegime}</Typography>
      <DifferenceCharts responses={labels.responses} units={labels.units} difference={result.difference}
                        horizons={horizons} horizonUnit={horizonUnit} tokens={tokens} />
      <Typography variant="body2" color="text.secondary">
        {priorOnly ? 'Prior' : 'Posterior'} mean of the difference between the regimes' responses, with its {coveragePercent}% {intervalName}
        {!priorOnly && ': where the band excludes zero, the response differs between the regimes'}.
      </Typography>

      {!priorOnly && (
        <>
          <Typography variant="h6">Weight on the {lowRegime} regime</Typography>
          <LoadBoundary what="This chart">
            <Paper variant="outlined" sx={{ p: 1 }}>
              <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={[weightTrace]}
                    layout={weightLayout} />
            </Paper>
          </LoadBoundary>
          <Typography variant="body2" color="text.secondary">
            1 when {labels.transition} is well below the threshold, 0 when well above it, with γ = {gamma} setting
            how quickly it moves between the two.
          </Typography>
        </>
      )}

      {showSerialCorrelation && (
        <SerialCorrelation result={result} horizons={horizons} horizonUnit={horizonUnit} tokens={tokens} />
      )}
    </Stack>
  );
}
