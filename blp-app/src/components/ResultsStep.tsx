import { Alert, Button, LinearProgress, Paper, Typography } from '@mui/material';
import { useEffect, useRef, useState } from 'react';
import { runParams, track } from '../analytics';
import { runEstimation, type RunPayload } from '../api';
import { ordinal } from '../model/format';
import type { BlpResult, RegimesResult, RunEvent } from '../types';
import LinearResults from './LinearResults';
import { FadeIn } from './Motion';
import RegimesResults from './RegimesResults';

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
  | { kind: 'error'; message: string }
  | { kind: 'cancelled' };

/** Identifies this browser tab to the server, so a run that joins one this tab
 * started earlier (Try again, or React re-running the effect in development)
 * is not reported as someone else's. */
const TAB_ID = crypto.randomUUID();

/** What a server event changes in the progress display (null: nothing). */
function progressPatch(event: RunEvent): Partial<Running> | null {
  switch (event.type) {
    case 'progress':
      return { fraction: event.fraction, draw: event.draw, total: event.total, queued: false, retry: undefined };
    case 'queued':
      return { queued: true, position: event.position, waitSeconds: event.wait_seconds, retry: undefined };
    case 'started':
      return { queued: false, shared: event.shared, retry: undefined };
    case 'retrying':
      return { retry: { attempt: event.attempt, of: event.of, inSeconds: event.in_seconds } };
    default:
      return null;
  }
}

const SHARED_RUN_NOTE = 'Someone else is running the same estimation, so you are sharing their run.';
const LINEAR_RUN_NOTE = 'Typical runs take from under a minute to a few minutes depending on the horizon and number '
  + 'of variables.';
const REGIMES_RUN_NOTE = 'The state-dependent model takes longer than the linear one: a minute or two with an '
  + 'estimated threshold, less with an imposed one. A run that cannot finish in time stops early and says so.';

function runNote(shared: boolean | undefined, model: RunPayload['options']['model']): string {
  if (shared) return SHARED_RUN_NOTE;
  return model === 'regimes' ? REGIMES_RUN_NOTE : LINEAR_RUN_NOTE;
}

const INITIAL_STATUS: Status = { kind: 'running', fraction: 0, draw: 0, total: 0, queued: false };

/** Runs one estimation on mount. After an error or a cancel it offers to try
 * again, which the parent does by remounting it (via `key`). A finished run
 * needs no second try: the seed is fixed, so the same settings give the same result. */
export default function ResultsStep({ payload, onTryAgain }: { payload: RunPayload; onTryAgain: () => void }) {
  const [status, setStatus] = useState<Status>(INITIAL_STATUS);
  const abortControllerRef = useRef<AbortController | null>(null);

  useEffect(() => {
    const abortController = new AbortController();
    abortControllerRef.current = abortController;
    const showProgress = (event: RunEvent) => {
      const patch = progressPatch(event);
      if (patch) setStatus((current) => (current.kind === 'running' ? { ...current, ...patch } : current));
    };
    track('run_estimation', runParams(payload));
    runEstimation(payload, showProgress, abortController.signal, undefined, TAB_ID)
      .then((result) => setStatus({ kind: 'done', result }))
      .catch((error: Error) => {
        if (!abortController.signal.aborted) setStatus({ kind: 'error', message: error.message });
      });
    return () => abortController.abort();
  }, [payload]);

  const cancel = () => {
    abortControllerRef.current?.abort();
    setStatus({ kind: 'cancelled' });
  };

  if (status.kind === 'running') {
    const drawsKnown = status.total > 0 && !status.queued;
    return (
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Typography sx={{ mb: 1.5 }}>{runningTitle(status)}</Typography>
        <LinearProgress variant={drawsKnown ? 'determinate' : 'indeterminate'} value={status.fraction * 100} />
        <Typography variant="body2" color="text.secondary" sx={{ mt: 1.5 }}>
          {runNote(status.shared, payload.options.model)}
        </Typography>
        <Button sx={{ mt: 2 }} onClick={cancel}>Cancel</Button>
      </Paper>
    );
  }
  const tryAgain = <Button color="inherit" size="small" onClick={onTryAgain}>Try again</Button>;
  if (status.kind === 'error') return <Alert severity="error" action={tryAgain}>{status.message}</Alert>;
  if (status.kind === 'cancelled') return <Alert severity="info" action={tryAgain}>Estimation cancelled.</Alert>;
  const { result } = status;
  return (
    <FadeIn id="results">
      {result.model === 'regimes' ? <RegimesResults result={result} /> : <LinearResults result={result} />}
    </FadeIn>
  );
}

function aboutMinutes(seconds: number): string {
  const minutes = Math.max(1, Math.round(seconds / 60));
  return minutes === 1 ? 'about a minute' : `about ${minutes} minutes`;
}

/** The line above the progress bar: retrying, the place in the queue, or the draw reached. */
function runningTitle(status: Running): string {
  if (status.retry) {
    const { inSeconds, attempt, of } = status.retry;
    return `The server is busy or could not be reached. Trying again in ${inSeconds} s (attempt ${attempt} of ${of})…`;
  }
  if (status.queued) {
    if (!status.position) return 'Waiting for the server…';
    const place = status.position === 1 ? 'You are next in line' : `You are ${ordinal(status.position)} in line`;
    return status.waitSeconds ? `${place}: ${aboutMinutes(status.waitSeconds)} until your run starts.` : `${place}.`;
  }
  return status.total ? `Gibbs sampling: draw ${status.draw} of ${status.total}` : 'Starting the estimation…';
}
