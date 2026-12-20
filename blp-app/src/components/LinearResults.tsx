import DownloadIcon from '@mui/icons-material/Download';
import { Box, Button, Chip, FormControlLabel, Paper, Stack, Switch, Typography } from '@mui/material';
import { useState } from 'react';
import { downloadText, irfRows, serialCorrelationRows, toCsv } from '../model/exports';
import { HORIZON_UNIT, shockDescription } from '../model/format';
import { useChartTokens } from '../theme';
import type { BlpResult, Identification } from '../types';
import ChartGrid from './ChartGrid';
import ChartPanel from './ChartPanel';
import { bandTraces, panelLayout, type BandSeries } from './charts';
import DifferenceCharts from './DifferenceCharts';
import { DrawsChip, SampleChip } from './ResultChips';
import SerialCorrelation from './SerialCorrelation';

const IDENTIFICATION_CHIP: Record<Identification, string> = {
  raw: 'Raw responses', normalize: 'Unit-normalized', iv: 'LP-IV',
};
const CLASSICAL_LP_BAND_ALPHA = 0.1;

/** Results of the linear model: the responses, the positive-minus-negative
 * difference under sign asymmetry, and the serial correlation diagnostics. */
export default function LinearResults({ result }: { result: BlpResult }) {
  const tokens = useChartTokens();
  const [showClassicalLp, setShowClassicalLp] = useState(false);
  const [showSerialCorrelation, setShowSerialCorrelation] = useState(false);
  const { labels, meta } = result;
  const options = meta.options;
  const horizons = Array.from({ length: result.h_max + 1 }, (_, horizon) => horizon);
  const horizonUnit = HORIZON_UNIT[options.frequency];
  const coveragePercent = Math.round(meta.coverage * 100);
  // A simulation from the prior has no projection errors to examine
  const priorOnly = options.prior_only;
  const bayesLabel = priorOnly ? 'Prior' : 'BLP';
  const intervalName = priorOnly ? 'prior interval' : 'credible interval';
  const ivSuffix = options.identification === 'iv' ? '-IV' : '';
  const sideCount = result.l;  // 1, or 2 (positive and negative shock) with sign asymmetry
  const twoSided = sideCount === 2;

  /** The series of one response's chart: BLP for each side, each followed by its classical LP when shown. */
  const responseSeries = (responseIndex: number): BandSeries[] => {
    const seriesList: BandSeries[] = [];
    for (let side = 0; side < sideCount; side++) {
      const sideLabel = twoSided ? ` (${labels.sides[side]})` : '';
      seriesList.push({
        name: `${bayesLabel}${ivSuffix}${sideLabel}`,
        center: result.blp.mean[responseIndex][side],
        lower: result.blp.lower[responseIndex][side],
        upper: result.blp.upper[responseIndex][side],
        color: tokens.series[twoSided ? side : 0],
      });
      if (showClassicalLp) {
        seriesList.push({
          name: `LP${ivSuffix}${sideLabel}`,
          center: result.lp.point[responseIndex][side],
          lower: result.lp.lower[responseIndex][side],
          upper: result.lp.upper[responseIndex][side],
          color: tokens.series[twoSided ? side : 1],
          dashed: true,
          bandAlpha: CLASSICAL_LP_BAND_ALPHA,
        });
      }
    }
    return seriesList;
  };

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        {/* useFlexGap: spacing as a gap, so rows that wrap on a narrow screen start at the left edge too */}
        <Stack direction="row" spacing={1} useFlexGap sx={{ flexWrap: 'wrap' }}>
          <SampleChip periods={labels.periods} meta={meta} />
          <Chip label={`${coveragePercent}% equal-tailed bands`} />
          <Chip label={options.prior === 'shape' ? 'Shape prior' : 'Uninformative prior'} />
          <Chip label={IDENTIFICATION_CHIP[options.identification]} />
          {options.piger_stockwell && <Chip label="Long differences (Piger-Stockwell)" />}
          {options.sign_asymmetry && <Chip label="Sign asymmetry" />}
          {options.scc_lags > 1 && <Chip label={`${options.scc_lags} serial correlation control lags`} />}
          {priorOnly && <Chip color="warning" label="Simulated from the prior" />}
          <DrawsChip meta={meta} />
        </Stack>
        <Stack direction="row" spacing={3} useFlexGap sx={{ mt: 2, flexWrap: 'wrap', rowGap: 0.5 }}>
          <FormControlLabel
            control={<Switch checked={showClassicalLp} onChange={(event) => setShowClassicalLp(event.target.checked)} />}
            label={`Compare with classical LP${ivSuffix} (Newey-West)`} />
          <FormControlLabel
            control={<Switch checked={showSerialCorrelation}
                             onChange={(event) => setShowSerialCorrelation(event.target.checked)} />}
            disabled={priorOnly} label="Serial correlation diagnostics" />
          <Box sx={{ flexGrow: 1 }} />
          <Button startIcon={<DownloadIcon />}
                  onClick={() => downloadText('blp_impulse_responses.csv', toCsv(irfRows(result)))}>
            Impulse responses (CSV)
          </Button>
          <Button startIcon={<DownloadIcon />} disabled={priorOnly}
                  onClick={() => downloadText('blp_serial_correlation.csv', toCsv(serialCorrelationRows(result)))}>
            Diagnostics (CSV)
          </Button>
        </Stack>
      </Paper>

      <ChartGrid>
        {labels.responses.map((responseName, responseIndex) => {
          const seriesList = responseSeries(responseIndex);
          const showLegend = seriesList.length > 1;
          const layout = panelLayout(tokens, {
            title: responseName,
            xTitle: `Horizon (${horizonUnit})`,
            yTitle: labels.units[responseIndex],
            showLegend,
          });
          return <ChartPanel key={responseName} data={bandTraces(horizons, seriesList, showLegend)} layout={layout} />;
        })}
      </ChartGrid>
      <Typography variant="body2" color="text.secondary">
        Lines: {priorOnly ? 'prior' : 'posterior'} mean{showClassicalLp ? ' (solid) and classical LP point estimate (dashed)' : ''}.
        Shaded: {coveragePercent}% {intervalName}{showClassicalLp ? ' and confidence interval' : ''}. Responses
        to {shockDescription(labels, options.identification)}.
      </Typography>

      {result.comparison && (
        <>
          <Typography variant="h6">Positive minus negative shock</Typography>
          <DifferenceCharts responses={labels.responses} units={labels.units} difference={result.comparison}
                            horizons={horizons} horizonUnit={horizonUnit} tokens={tokens} />
        </>
      )}

      {showSerialCorrelation && !priorOnly && (
        <SerialCorrelation result={result} horizons={horizons} horizonUnit={horizonUnit} tokens={tokens} />
      )}
    </Stack>
  );
}
