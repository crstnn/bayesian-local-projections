import DownloadIcon from '@mui/icons-material/Download';
import {
  Alert, Box, Button, Chip, FormControlLabel, Paper, Stack, Switch, Table, TableBody, TableCell, TableRow, Typography,
  useColorScheme,
} from '@mui/material';
import { type ReactNode, useState } from 'react';
import { downloadText, regimeIrfRows, regimeWeightRows, serialCorrelationRows, toCsv } from '../model/exports';
import { largestRegimeWeights, REGIME_REACHED_WEIGHT } from '../model/regimes';
import { chartTokens } from '../theme';
import type { RegimesResult } from '../types';
import { bandTraces, PLOT_CONFIG, panelLayout, withSparseDates, type BandSeries } from './charts';
import ChartGrid from './ChartGrid';
import { LoadBoundary } from './LoadBoundary';
import { DrawsInfo } from './OptionControls';
import Plot from './Plot';
import SerialCorrelation from './SerialCorrelation';

/** Results of the state-dependent model: responses in each regime, their
 * difference, the threshold and the regime weights over the sample. */
export default function RegimesResults({ result }: { result: RegimesResult }) {
  const { mode, systemMode } = useColorScheme();
  const t = chartTokens((mode === 'system' ? systemMode : mode) === 'dark' ? 'dark' : 'light');
  const [showLp, setShowLp] = useState(false);
  const [showSc, setShowSc] = useState(false);
  const { labels, meta, threshold: th } = result;
  const opts = meta.options;
  const x = Array.from({ length: result.h_max + 1 }, (_, h) => h);
  const unit = opts.frequency === 'q' ? 'quarters' : 'months';
  const pct = Math.round(meta.coverage * 100);
  const [low, high] = labels.regimes;
  const lp = th.estimated ? result.lp_at_estimate : result.lp;
  const lpGaps = lp.point.some((byRegime) => byRegime.some((series) => series.some((v) => v === null)));
  // Four significant digits unless decimals are given: the transition variable can be on any scale
  const fmt = (v: number | null, d?: number) => (
    v === null ? 'n/a' : d === undefined ? String(Number(v.toPrecision(4))) : v.toFixed(d));
  const regimeColor = [t.series[0], t.series[1]];

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Stack direction="row" spacing={1} useFlexGap sx={{ flexWrap: 'wrap' }}>
          <Chip color="secondary" variant="outlined" label={`State-dependent · transition: ${labels.transition}`} />
          <Chip label={`${labels.periods[0] ?? ''}–${labels.periods.at(-1) ?? ''} · ${meta.observations} obs.`} />
          <Chip label={`${pct}% equal-tailed bands`} />
          <Chip label={th.estimated ? 'Threshold estimated' : 'Threshold imposed'} />
          <Chip label={opts.identification === 'normalize' ? 'Unit-normalized' : 'Raw responses'} />
          {opts.piger_stockwell && <Chip label="Long differences (Piger-Stockwell)" />}
          <Chip variant="outlined" label={<>{meta.draws.keep} draws after {meta.draws.burn_in} burn-in · {meta.seconds}s<DrawsInfo /></>} />
        </Stack>
        <Stack direction="row" spacing={3} useFlexGap sx={{ mt: 2, flexWrap: 'wrap', rowGap: 0.5 }}>
          <FormControlLabel control={<Switch checked={showLp} onChange={(e) => setShowLp(e.target.checked)} />}
                            label={`Compare with classical LP${th.estimated ? ' at the estimated threshold' : ''} (Newey-West)`} />
          <FormControlLabel control={<Switch checked={showSc} onChange={(e) => setShowSc(e.target.checked)} />}
                            label="Serial correlation diagnostics" />
          <Box sx={{ flexGrow: 1 }} />
          <Button startIcon={<DownloadIcon />}
                  onClick={() => downloadText('blp_regimes_impulse_responses.csv', toCsv(regimeIrfRows(result)))}>
            Impulse responses (CSV)
          </Button>
          <Button startIcon={<DownloadIcon />}
                  onClick={() => downloadText('blp_regimes_threshold_weights.csv', toCsv(regimeWeightRows(result)))}>
            Threshold and weights (CSV)
          </Button>
          <Button startIcon={<DownloadIcon />}
                  onClick={() => downloadText('blp_regimes_serial_correlation.csv', toCsv(serialCorrelationRows(result)))}>
            Diagnostics (CSV)
          </Button>
        </Stack>
      </Paper>

      <ThresholdSummary result={result} fmt={fmt} t={t} />

      <Typography variant="h6">Responses in each regime</Typography>
      <ChartGrid>
        {labels.responses.map((name, j) => {
          const series: BandSeries[] = [0, 1].map((g) => ({
            name: `BLP · ${labels.regimes[g]}`, center: result.blp.mean[j][g], lower: result.blp.lower[j][g],
            upper: result.blp.upper[j][g], color: regimeColor[g],
          }));
          if (showLp) {
            [0, 1].forEach((g) => series.push({
              name: `LP · ${labels.regimes[g]}`, center: lp.point[j][g], lower: lp.lower[j][g], upper: lp.upper[j][g],
              color: regimeColor[g], dashed: true, bandAlpha: 0.08,
            }));
          }
          return (
            <Paper key={name} variant="outlined" sx={{ p: 1 }}>
              <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={bandTraces(x, series, true)}
                    layout={panelLayout(t, { title: name, xTitle: `Horizon (${unit})`, yTitle: labels.units[j],
                                             showLegend: true })} />
            </Paper>
          );
        })}
      </ChartGrid>
      <Typography variant="body2" color="text.secondary">
        Lines: posterior mean in each regime{showLp ? ' (solid) and classical LP point estimate (dashed)' : ''}.
        Shaded: {pct}% credible interval{showLp ? ' and confidence interval' : ''}. Responses to
        {opts.identification === 'raw' ? ` a one-unit change in ${labels.shock},` : ` a shock that raises ${labels.responses[0]} by one unit on impact,`}
        {' '}with all the weight on one regime: {low} (below the threshold) or {high}.
        {showLp && lpGaps && ' The classical LP stops where its regression has at least as many regressors as observations.'}
      </Typography>

      <Typography variant="h6">Difference: {low} minus {high}</Typography>
      <ChartGrid>
        {labels.responses.map((name, j) => (
          <Paper key={name} variant="outlined" sx={{ p: 1 }}>
            <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                  data={bandTraces(x, [{ name: 'Difference', center: result.difference.mean[j],
                                        lower: result.difference.lower[j], upper: result.difference.upper[j],
                                        color: t.series[0] }], false)}
                  layout={panelLayout(t, { title: name, xTitle: `Horizon (${unit})`, yTitle: labels.units[j],
                                           showLegend: false })} />
          </Paper>
        ))}
      </ChartGrid>
      <Typography variant="body2" color="text.secondary">
        Posterior mean of the difference between the regimes' responses, with its {pct}% credible interval: where the
        band excludes zero, the response differs between the regimes.
      </Typography>

      <Typography variant="h6">Weight on the {low} regime</Typography>
      <LoadBoundary what="This chart">
        <Paper variant="outlined" sx={{ p: 1 }}>
          <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                data={[{ type: 'scatter', mode: 'lines', x: labels.periods, y: result.regime_weights.estimate,
                         name: th.estimated ? 'At the estimated threshold' : 'At the imposed threshold',
                         line: { color: t.series[0], width: 2 },
                         hovertemplate: '%{x}: %{y:.2f}<extra></extra>' }]}
                layout={withSparseDates(panelLayout(t, { title: `Weight on ${low}`, xTitle: '', yTitle: 'weight',
                                                         yRange: [0, 1], showLegend: false, height: 260 }), 12)} />
        </Paper>
      </LoadBoundary>
      <Typography variant="body2" color="text.secondary">
        1 when {labels.transition} is well below the threshold, 0 when well above it, with γ = {opts.regimes?.gamma ?? 3} setting
        how quickly it moves between the two.
      </Typography>

      {showSc && <SerialCorrelation result={result} x={x} unit={unit} t={t} />}
    </Stack>
  );
}

function ThresholdSummary({ result, fmt, t }: {
  result: RegimesResult; fmt: (v: number | null, d?: number) => string; t: ReturnType<typeof chartTokens>;
}) {
  const { threshold: th, labels } = result;
  const [low, high] = labels.regimes;
  const rows: [string, ReactNode][] = th.estimated
    ? [['Estimate (posterior mean)', fmt(th.value)],
       ['Percentile of the transition variable', pctText(th.percentile)],
       ['Posterior standard deviation', fmt(th.sd)]]
    : [['Imposed threshold', fmt(th.value)], ['Percentile of the transition variable', pctText(th.percentile)]];
  const grid = th.grid;
  const most = largestRegimeWeights(result.regime_weights.estimate);
  const unreached = ([[low, most[0]], [high, most[1]]] as [string, number][]).filter(([, w]) => w < REGIME_REACHED_WEIGHT);
  return (
    <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
      <Typography variant="subtitle1" sx={{ mb: 1 }}>Threshold ({labels.transition})</Typography>
      <Box sx={{ display: 'grid', gap: 3, gridTemplateColumns: { xs: '1fr', md: grid ? '1fr 1.4fr' : '1fr' } }}>
        <Box>
          <Table size="small" sx={{ maxWidth: 480 }}>
            <TableBody>
              {rows.map(([k, v]) => (
                <TableRow key={k}><TableCell>{k}</TableCell><TableCell align="right">{v}</TableCell></TableRow>
              ))}
            </TableBody>
          </Table>
          <Typography variant="body2" color="text.secondary" sx={{ mt: 1.5 }}>
            Below the threshold is the {low} regime, above it the {high} regime.
          </Typography>
          {th.at_bound && (
            <Alert severity="warning" sx={{ mt: 2 }}>
              The threshold estimate piles up at an end of its range (posterior probability near the lower and upper
              ends: {fmt(th.mass_near_ends?.[0] ?? null, 2)} and {fmt(th.mass_near_ends?.[1] ?? null, 2)}). In small
              samples this usually means a regime with very few observations fits too closely. Try the informative prior,
              with a centre you choose.
            </Alert>
          )}
          {unreached.map(([regime, most]) => (
            <Alert key={regime} severity="warning" sx={{ mt: 2 }}>
              No observation is firmly in the {regime} regime: the largest weight on it is {fmt(Math.floor(most * 100) / 100, 2)}. Its
              responses are an extrapolation beyond the sample.
            </Alert>
          ))}
          {th.few_observations && !th.at_bound && (
            <Alert severity="warning" sx={{ mt: 2 }}>
              The estimate leaves fewer than 10% of the observations in one regime, so that regime's responses rest on
              very few observations. Check the threshold's posterior against its prior.
            </Alert>
          )}
        </Box>
        {grid && (
          <LoadBoundary what="This chart">
            <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                  data={[
                    { type: 'scatter', mode: 'lines', x: grid.percentile, y: grid.prior_per_percentile, name: 'Prior',
                      customdata: grid.value, line: { color: t.muted, width: 1.5, dash: 'dash' },
                      hovertemplate: `Prior %{y:.3g} (${labels.transition} %{customdata:.3g})<extra></extra>` },
                    { type: 'scatter', mode: 'lines', x: grid.percentile, y: grid.posterior_per_percentile,
                      name: 'Posterior', customdata: grid.value, line: { color: t.series[0], width: 2 },
                      hovertemplate: `Posterior %{y:.3g} (${labels.transition} %{customdata:.3g})<extra></extra>` },
                  ]}
                  layout={{
                    ...panelLayout(t, { title: 'Posterior and prior of the threshold',
                                        xTitle: `Percentile of ${labels.transition}`, yTitle: 'density per percentile point',
                                        showLegend: true, height: 280 }),
                    xaxis: { ...(panelLayout(t, { title: '', xTitle: `Percentile of ${labels.transition}`, yTitle: '',
                                                  showLegend: false }) as { xaxis: object }).xaxis,
                             range: massRange(grid.percentile, grid.posterior_per_percentile, grid.prior_per_percentile) },
                    // The posterior mean, as a dotted line (the MATLAB figure's)
                    shapes: th.percentile === null ? [] : [{ type: 'line', x0: th.percentile, x1: th.percentile, yref: 'paper',
                                                             y0: 0, y1: 1, line: { color: t.series[0], width: 1, dash: 'dot' } }],
                  }} />
          </LoadBoundary>
        )}
      </Box>
    </Paper>
  );
}

/** 15.5 -> '15.5th', 21 -> '21st' (the share of the sample below the threshold, in percent) */
function pctText(p: number | null): string {
  if (p === null) return 'n/a';
  const r = Math.round(p * 10) / 10;
  if (!Number.isInteger(r)) return `${r}th`;
  const mod = r % 100;
  return `${r}${mod >= 11 && mod <= 13 ? 'th' : ({ 1: 'st', 2: 'nd', 3: 'rd' } as Record<number, string>)[r % 10] ?? 'th'}`;
}

/** The part of the percentile axis where the posterior or the prior has visible
 * mass (above 1% of its peak), with a margin: the grid spans 0 to 100, but the
 * densities usually sit in a narrow stretch of it. */
function massRange(pct: (number | null)[], ...densities: (number | null)[][]): [number, number] {
  const keep = pct.flatMap((p, i) => (p !== null && densities.some((d) => {
    const peak = Math.max(...d.map((v) => v ?? 0));
    return (d[i] ?? 0) > 0.01 * peak;
  }) ? [p] : []));
  if (!keep.length) return [0, 100];
  return [Math.max(0, Math.min(...keep) - 5), Math.min(100, Math.max(...keep) + 5)];
}
