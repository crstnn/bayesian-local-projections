import DownloadIcon from '@mui/icons-material/Download';
import {
  Alert, Box, Button, Chip, FormControlLabel, LinearProgress, Paper, Stack, Switch, Table, TableBody, TableCell,
  TableRow, Typography, useColorScheme,
} from '@mui/material';
import { type ReactNode, useEffect, useRef, useState } from 'react';
import { runEstimation, type RunPayload } from '../api';
import { chartTokens } from '../theme';
import type { BlpResult } from '../types';
import { bandTraces, PLOT_CONFIG, panelLayout, type BandSeries } from './charts';
import Plot from './Plot';

type Status =
  | { kind: 'running'; fraction: number; draw: number; total: number; queued: boolean }
  | { kind: 'done'; result: BlpResult }
  | { kind: 'error'; message: string };

/** Runs one estimation on mount; the parent remounts it (via `key`) to run again. */
export default function ResultsStep({ payload }: { payload: RunPayload }) {
  const [status, setStatus] = useState<Status>({ kind: 'running', fraction: 0, draw: 0, total: 0, queued: false });
  const ctrl = useRef<AbortController | null>(null);

  useEffect(() => {
    const c = new AbortController();
    ctrl.current = c;
    runEstimation(payload, (e) => {
      if (e.type === 'progress') setStatus({ kind: 'running', fraction: e.fraction, draw: e.draw, total: e.total, queued: false });
      if (e.type === 'queued') setStatus((s) => (s.kind === 'running' ? { ...s, queued: true } : s));
    }, c.signal)
      .then((result) => setStatus({ kind: 'done', result }))
      .catch((err: Error) => { if (!c.signal.aborted) setStatus({ kind: 'error', message: err.message }); });
    return () => c.abort();
  }, [payload]);

  if (status.kind === 'running') {
    return (
      <Paper variant="outlined" sx={{ p: 3 }}>
        <Typography gutterBottom>
          {status.queued ? 'Waiting for the server…' : status.total ? `Gibbs sampling: draw ${status.draw} of ${status.total}` : 'Starting the estimation…'}
        </Typography>
        <LinearProgress variant={status.total ? 'determinate' : 'indeterminate'} value={status.fraction * 100} />
        <Typography variant="body2" color="text.secondary" sx={{ mt: 1 }}>
          Typical runs take from under a minute to a few minutes depending on the horizon and number of variables.
        </Typography>
        <Button sx={{ mt: 2 }} onClick={() => { ctrl.current?.abort(); setStatus({ kind: 'error', message: 'Estimation cancelled.' }); }}>
          Cancel
        </Button>
      </Paper>
    );
  }
  if (status.kind === 'error') return <Alert severity="error">{status.message}</Alert>;
  return <Results result={status.result} />;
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
      <Paper variant="outlined" sx={{ p: 2 }}>
        <Stack direction="row" spacing={1} sx={{ flexWrap: 'wrap', gap: 1 }}>
          <Chip label={`${labels.periods[0] ?? ''}–${labels.periods.at(-1) ?? ''} · ${meta.observations} obs.`} />
          <Chip label={`${pct}% equal-tailed bands`} />
          <Chip label={opts.prior === 'shape' ? 'Shape prior' : 'Uninformative prior'} />
          <Chip label={{ raw: 'Raw responses', normalize: 'Unit-normalized', iv: 'LP-IV' }[opts.identification]} />
          {opts.piger_stockwell && <Chip label="Long differences (Piger-Stockwell)" />}
          {opts.sign_asymmetry && <Chip label="Sign asymmetry" />}
          {opts.prior_only && <Chip color="warning" label="Simulated from the prior" />}
          <Chip variant="outlined" label={`${meta.draws.keep} draws after ${meta.draws.burn_in} burn-in · ${meta.seconds}s`} />
        </Stack>
        <Stack direction="row" spacing={3} sx={{ mt: 2, flexWrap: 'wrap' }}>
          <FormControlLabel control={<Switch checked={showLp} onChange={(e) => setShowLp(e.target.checked)} />}
                            label={`Compare with classical LP${method} (Newey-West)`} />
          <FormControlLabel control={<Switch checked={showSc} onChange={(e) => setShowSc(e.target.checked)} />}
                            disabled={opts.prior_only} label="Serial correlation diagnostics" />
          <Box sx={{ flexGrow: 1 }} />
          <Button startIcon={<DownloadIcon />} onClick={() => downloadIrfs(result)}>Impulse responses (CSV)</Button>
          <Button startIcon={<DownloadIcon />} onClick={() => downloadSerialCorrelation(result)}>Diagnostics (CSV)</Button>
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
        Lines: posterior {opts.prior_only ? '(prior) ' : ''}mean{showLp ? ' (solid) and classical LP point estimate (dashed)' : ''}.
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
    const orders = [['order1', '1st'], ['order2', '2nd'], ['order5', '5th']] as const;
    return (
      <Stack spacing={2}>
        <Typography variant="h6">Serial correlation of the projection errors</Typography>
        <Paper variant="outlined" sx={{ p: 2, maxWidth: 640 }}>
          <Table size="small">
            <TableBody>
              <TableRow><TableCell>Average absolute correlation of errors across variables, per horizon</TableCell>
                <TableCell align="right">{result.summary.avg_abs_cross_correlation.toFixed(4)}</TableCell></TableRow>
              <TableRow><TableCell>Average first-order serial correlation (all variables and horizons)</TableCell>
                <TableCell align="right">{result.summary.avg_first_order_serial_correlation.toFixed(4)}</TableCell></TableRow>
              <TableRow><TableCell>Average second-order serial correlation (horizons h ≥ 2)</TableCell>
                <TableCell align="right">{result.summary.avg_second_order_serial_correlation.toFixed(4)}</TableCell></TableRow>
            </TableBody>
          </Table>
        </Paper>
        {orders.map(([key, label]) => (
          <Grid key={key}>
            {result.labels.responses.map((name, j) => (
              <Paper key={name} variant="outlined" sx={{ p: 1 }}>
                <Plot config={PLOT_CONFIG} useResizeHandler style={{ width: '100%' }}
                      data={bandTraces(x, [{ name: `${label}-order`, center: result.serial_correlation[key].mean[j],
                                            lower: result.serial_correlation[key].lower[j],
                                            upper: result.serial_correlation[key].upper[j], color: t.series[0] }], false)}
                      layout={panelLayout(t, { title: `${label}-order serial correlation · ${name}`,
                                               xTitle: `Horizon (${unit})`, yTitle: '', yRange: [-1, 1],
                                               showLegend: false, height: 240 })} />
              </Paper>
            ))}
          </Grid>
        ))}
        <Typography variant="body2" color="text.secondary">Posterior means with 95% credible intervals.</Typography>
      </Stack>
    );
}

function Grid({ children }: { children: ReactNode }) {
  return (
    <Box sx={{ display: 'grid', gap: 2, gridTemplateColumns: { xs: '1fr', md: '1fr 1fr', xl: '1fr 1fr 1fr' } }}>
      {children}
    </Box>
  );
}

function csvCell(v: string | number): string {
  const s = String(v);
  return /[",\n]/.test(s) ? `"${s.replace(/"/g, '""')}"` : s;
}

function download(name: string, rows: (string | number)[][]) {
  const blob = new Blob([rows.map((r) => r.map(csvCell).join(',')).join('\n') + '\n'], { type: 'text/csv' });
  const url = URL.createObjectURL(blob);
  const a = Object.assign(document.createElement('a'), { href: url, download: name });
  a.click();
  URL.revokeObjectURL(url);
}

function downloadIrfs(r: BlpResult) {
  const rows: (string | number)[][] = [['variable', 'shock', 'horizon', 'blp_mean', 'blp_median', 'blp_lower',
    'blp_upper', 'lp_point', 'lp_lower', 'lp_upper']];
  r.labels.responses.forEach((name, j) => {
    for (let s = 0; s < r.l; s++) {
      for (let h = 0; h <= r.h_max; h++) {
        rows.push([name, r.labels.sides[s], h, r.blp.mean[j][s][h], r.blp.median[j][s][h], r.blp.lower[j][s][h],
                   r.blp.upper[j][s][h], r.lp.point[j][s][h], r.lp.lower[j][s][h], r.lp.upper[j][s][h]]);
      }
    }
  });
  download('blp_impulse_responses.csv', rows);
}

function downloadSerialCorrelation(r: BlpResult) {
  const rows: (string | number)[][] = [['variable', 'order', 'horizon', 'mean', 'lower_95', 'upper_95']];
  (['order1', 'order2', 'order5'] as const).forEach((key) => {
    r.labels.responses.forEach((name, j) => {
      for (let h = 0; h <= r.h_max; h++) {
        const sc = r.serial_correlation[key];
        rows.push([name, key.replace('order', ''), h, sc.mean[j][h], sc.lower[j][h], sc.upper[j][h]]);
      }
    });
  });
  download('blp_serial_correlation.csv', rows);
}
