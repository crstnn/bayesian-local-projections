import DownloadIcon from '@mui/icons-material/Download';
import {
  Alert, Box, Button, Chip, FormControlLabel, LinearProgress, Paper, Stack, Switch, Table, TableBody, TableCell,
  TableRow, Typography, useColorScheme,
} from '@mui/material';
import { type ReactNode, useEffect, useRef, useState } from 'react';
import { runParams, track } from '../analytics';
import { runEstimation, type RunPayload } from '../api';
import { downloadText, irfRows, serialCorrelationRows, toCsv } from '../model/exports';
import { chartTokens } from '../theme';
import type { BlpResult, RegimesResult } from '../types';
import RegimesResults from './RegimesResults';
import { bandTraces, ordinal, PLOT_CONFIG, panelLayout, type BandSeries } from './charts';
import { LoadBoundary } from './LoadBoundary';
import { DrawsInfo } from './OptionControls';
import { FadeIn } from './Motion';
import Plot from './Plot';

interface Running {
  kind: 'running';
  fraction: number;
  draw: number;
  total: number;
  queued: boolean;
  position?: number;
  waitSeconds?: number;
  shared?: boolean;
  retry?: { attempt: number; of: number; inSeconds: number };
}

type Status =
  | Running
  | { kind: 'done'; result: BlpResult | RegimesResult }
  | { kind: 'error'; message: string };

/** Identifies this browser tab to the server, so a run that joins one this tab
 * started earlier (Run again, or React re-running the effect in development)
 * is not reported as someone else's. */
const TAB_ID = crypto.randomUUID();

/** Runs one estimation on mount; the parent remounts it (via `key`) to run again. */
export default function ResultsStep({ payload }: { payload: RunPayload }) {
  const [status, setStatus] = useState<Status>({ kind: 'running', fraction: 0, draw: 0, total: 0, queued: false });
  const update = (patch: Partial<Running>) => setStatus((s) => (s.kind === 'running' ? { ...s, ...patch } : s));
  const ctrl = useRef<AbortController | null>(null);

  useEffect(() => {
    const c = new AbortController();
    ctrl.current = c;
    track('run_estimation', runParams(payload));
    runEstimation(payload, (e) => {
      if (e.type === 'progress') update({ fraction: e.fraction, draw: e.draw, total: e.total, queued: false, retry: undefined });
      if (e.type === 'queued') update({ queued: true, position: e.position, waitSeconds: e.wait_seconds, retry: undefined });
      if (e.type === 'started') update({ queued: false, shared: e.shared, retry: undefined });
      if (e.type === 'retrying') update({ retry: { attempt: e.attempt, of: e.of, inSeconds: e.in_seconds } });
    }, c.signal, undefined, TAB_ID)
      .then((result) => setStatus({ kind: 'done', result }))
      .catch((err: Error) => { if (!c.signal.aborted) setStatus({ kind: 'error', message: err.message }); });
    return () => c.abort();
  }, [payload]);

  if (status.kind === 'running') {
    return (
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Typography sx={{ mb: 1.5 }}>{runningTitle(status)}</Typography>
        <LinearProgress variant={status.total && !status.queued ? 'determinate' : 'indeterminate'}
                        value={status.fraction * 100} />
        <Typography variant="body2" color="text.secondary" sx={{ mt: 1.5 }}>
          {status.shared
            ? 'Someone else is running the same estimation, so you are sharing their run.'
            : payload.options.model === 'regimes'
              ? 'The state-dependent model takes longer than the linear one: a few minutes with an estimated threshold, less with a fixed one. A run that cannot finish in time stops early and says so.'
              : 'Typical runs take from under a minute to a few minutes depending on the horizon and number of variables.'}
        </Typography>
        <Button sx={{ mt: 2 }} onClick={() => { ctrl.current?.abort(); setStatus({ kind: 'error', message: 'Estimation cancelled.' }); }}>
          Cancel
        </Button>
      </Paper>
    );
  }
  if (status.kind === 'error') return <Alert severity="error">{status.message}</Alert>;
  const { result } = status;
  return (
    <FadeIn id="results">
      {'model' in result && result.model === 'regimes' ? <RegimesResults result={result} /> : <Results result={result as BlpResult} />}
    </FadeIn>
  );
}

const ORDINAL = ['', 'next', '2nd', '3rd'];

function minutes(seconds: number): string {
  const m = Math.max(1, Math.round(seconds / 60));
  return m === 1 ? 'about a minute' : `about ${m} minutes`;
}

function runningTitle(s: Running): string {
  if (s.retry) {
    return `The server is busy or could not be reached. Trying again in ${s.retry.inSeconds} s `
      + `(attempt ${s.retry.attempt} of ${s.retry.of})…`;
  }
  if (s.queued) {
    if (!s.position) return 'Waiting for the server…';
    const place = s.position === 1 ? 'You are next in line' : `You are ${ORDINAL[s.position] ?? `${s.position}th`} in line`;
    return s.waitSeconds ? `${place}: ${minutes(s.waitSeconds)} until your run starts.` : `${place}.`;
  }
  return s.total ? `Gibbs sampling: draw ${s.draw} of ${s.total}` : 'Starting the estimation…';
}

function Results({ result }: { result: BlpResult }) {
  const { mode, systemMode } = useColorScheme();
  const t = chartTokens((mode === 'system' ? systemMode : mode) === 'dark' ? 'dark' : 'light');
  const [showLp, setShowLp] = useState(false);
  const [showSc, setShowSc] = useState(false);
  const { labels, meta } = result;
  const opts = meta.options;
  const H = result.h_max + 1;
  const x = Array.from({ length: H }, (_, h) => h);
  const unit = opts.frequency === 'q' ? 'quarters' : 'months';
  const pct = Math.round(meta.coverage * 100);
  const bayes = opts.prior_only ? 'Prior' : 'BLP';
  const bandWord = opts.prior_only ? 'prior interval' : 'credible interval';
  const method = opts.identification === 'iv' ? '-IV' : '';

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        {/* useFlexGap: spacing as a gap, so rows that wrap on a narrow screen start at the left edge too */}
        <Stack direction="row" spacing={1} useFlexGap sx={{ flexWrap: 'wrap' }}>
          <Chip label={`${labels.periods[0] ?? ''}–${labels.periods.at(-1) ?? ''} · ${meta.observations} obs.`} />
          <Chip label={`${pct}% equal-tailed bands`} />
          <Chip label={opts.prior === 'shape' ? 'Shape prior' : 'Uninformative prior'} />
          <Chip label={{ raw: 'Raw responses', normalize: 'Unit-normalized', iv: 'LP-IV' }[opts.identification]} />
          {opts.piger_stockwell && <Chip label="Long differences (Piger-Stockwell)" />}
          {opts.sign_asymmetry && <Chip label="Sign asymmetry" />}
          {opts.scc_lags > 1 && <Chip label={`${opts.scc_lags} serial correlation control lags`} />}
          {opts.prior_only && <Chip color="warning" label="Simulated from the prior" />}
          <Chip variant="outlined" label={<>{meta.draws.keep} draws after {meta.draws.burn_in} burn-in · {meta.seconds}s<DrawsInfo /></>} />
        </Stack>
        <Stack direction="row" spacing={3} useFlexGap sx={{ mt: 2, flexWrap: 'wrap', rowGap: 0.5 }}>
          <FormControlLabel control={<Switch checked={showLp} onChange={(e) => setShowLp(e.target.checked)} />}
                            label={`Compare with classical LP${method} (Newey-West)`} />
          <FormControlLabel control={<Switch checked={showSc} onChange={(e) => setShowSc(e.target.checked)} />}
                            disabled={opts.prior_only} label="Serial correlation diagnostics" />
          <Box sx={{ flexGrow: 1 }} />
          <Button startIcon={<DownloadIcon />} onClick={() => downloadIrfs(result)}>Impulse responses (CSV)</Button>
          {/* No diagnostics for a simulation from the prior: there are no projection errors to examine */}
          <Button startIcon={<DownloadIcon />} disabled={opts.prior_only}
                  onClick={() => downloadSerialCorrelation(result)}>Diagnostics (CSV)</Button>
        </Stack>
      </Paper>

      <Grid>
        {labels.responses.map((name, j) => {
          const series: BandSeries[] = [];
          for (let s = 0; s < result.l; s++) {
            const side = result.l === 2 ? ` (${labels.sides[s]})` : '';
            series.push({ name: `${bayes}${method}${side}`, center: result.blp.mean[j][s], lower: result.blp.lower[j][s],
                          upper: result.blp.upper[j][s], color: t.series[result.l === 2 ? s : 0] });
            if (showLp) {
              series.push({ name: `LP${method}${side}`, center: result.lp.point[j][s], lower: result.lp.lower[j][s],
                            upper: result.lp.upper[j][s], color: t.series[result.l === 2 ? s : 1], dashed: true,
                            bandAlpha: 0.1 });
            }
          }
          const legend = series.length > 1;
          return (
            <Paper key={name} variant="outlined" sx={{ p: 1 }}>
              <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }} data={bandTraces(x, series, legend)}
                    layout={panelLayout(t, { title: `${name}`, xTitle: `Horizon (${unit})`, yTitle: labels.units[j],
                                             showLegend: legend })} />
            </Paper>
          );
        })}
      </Grid>
      <Typography variant="body2" color="text.secondary">
        Lines: {opts.prior_only ? 'prior' : 'posterior'} mean{showLp ? ' (solid) and classical LP point estimate (dashed)' : ''}.
        Shaded: {pct}% {bandWord}{showLp ? ' and confidence interval' : ''}. Responses to
        {opts.identification === 'raw' ? ` a one-unit change in ${labels.shock}` : ` a shock that raises ${labels.responses[0]} by one unit on impact`}.
      </Typography>

      {result.comparison && (
        <>
          <Typography variant="h6">Positive minus negative shock</Typography>
          <Grid>
            {labels.responses.map((name, j) => (
              <Paper key={name} variant="outlined" sx={{ p: 1 }}>
                <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                      data={bandTraces(x, [{ name: 'Difference', center: result.comparison!.mean[j],
                                            lower: result.comparison!.lower[j], upper: result.comparison!.upper[j],
                                            color: t.series[0] }], false)}
                      layout={panelLayout(t, { title: name, xTitle: `Horizon (${unit})`, yTitle: labels.units[j],
                                               showLegend: false })} />
              </Paper>
            ))}
          </Grid>
        </>
      )}

      {showSc && !opts.prior_only && <SerialCorrelation result={result} x={x} unit={unit} t={t} />}
    </Stack>
  );
}

function SerialCorrelation({ result, x, unit, t }: {
  result: BlpResult; x: number[]; unit: string; t: ReturnType<typeof chartTokens>;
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
          <Grid key={sc.order}>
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
          </Grid>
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

/** A group of charts. If Plotly can't be loaded the group shows one message;
 * the rest of the results, and the CSV files, stay usable. */
function Grid({ children }: { children: ReactNode }) {
  return (
    <LoadBoundary what="These charts">
      <Box sx={{ display: 'grid', gap: 2, gridTemplateColumns: { xs: '1fr', md: '1fr 1fr', xl: '1fr 1fr 1fr' } }}>
        {children}
      </Box>
    </LoadBoundary>
  );
}

function downloadIrfs(r: BlpResult) {
  downloadText('blp_impulse_responses.csv', toCsv(irfRows(r)));
}

function downloadSerialCorrelation(r: BlpResult) {
  downloadText('blp_serial_correlation.csv', toCsv(serialCorrelationRows(r)));
}
