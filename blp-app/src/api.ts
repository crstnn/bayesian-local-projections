import type { FredSeries } from './model/assemble';
import type { BlpResult, Frequency, ModelOptions, RegimeOptions, RegimesResult, RunEvent } from './types';

export const API_BASE = (import.meta.env.VITE_API_BASE_URL as string | undefined)?.replace(/\/$/, '')
  ?? 'http://localhost:8080';

export class ApiError extends Error {}

/** Cloud Run itself refused the request (every instance busy, or one starting
 * or being replaced during a deploy): worth retrying. The API's own 429 and 503
 * (per-address limit, budget) carry a JSON error and are not. Cloud Run's
 * refusal usually has no CORS headers, so the browser reports it as a failed
 * fetch (TypeError), which is retried the same way. */
class CapacityError extends Error {}
const CLOUD_RUN_REFUSAL_STATUSES = [429, 502, 503, 504];

async function json<T>(resp: Response): Promise<T> {
  const body = await resp.json().catch(() => ({}));
  if (!resp.ok) throw new ApiError((body as { error?: string }).error ?? `Request failed (${resp.status}).`);
  return body as T;
}

let apiVersion = 'unknown';

/** Wake the server before it is needed. After about 15 idle minutes it shuts
 * down, and starting again takes 4-8 s (under half a second warm). Called when
 * the page loads, so it is up by the time the data is in, and again when the
 * FRED dialog opens, for a tab that has been left open. The answer is not
 * needed and any failure is ignored: lookups and runs report their own. */
export function warmUp(): void {
  fetch(`${API_BASE}/api/health`)
    .then((response) => response.json())
    .then((health: { version?: string }) => { if (health.version) apiVersion = health.version; })
    .catch(() => {});
}

/** The server's version, as its health check reported it when the page loaded. */
export function serverVersion(): string {
  return apiVersion;
}

/** The server couldn't be reached (offline, or the service not answering): worth trying again. */
export class NetworkError extends ApiError {}

/** One FRED series averaged to the frequency (the browser transforms and aligns it). */
export async function fredObservations(id: string, frequency: Frequency, signal?: AbortSignal): Promise<FredSeries> {
  let resp: Response;
  try {
    resp = await fetch(`${API_BASE}/api/fred/observations?id=${encodeURIComponent(id)}&freq=${frequency}`, { signal });
  } catch (e) {
    if (signal?.aborted) throw e;
    throw new NetworkError("Couldn't reach the server to look up this series. Check the connection and try again.");
  }
  return json(resp);
}

type LinearOptions = Omit<ModelOptions, 'regimes'>;

export interface RunPayload {
  frequency: Frequency;
  periods: string[];
  /** The state-dependent model needs a transition variable and its settings */
  options: (LinearOptions & { model: 'linear' }) | (LinearOptions & { model: 'regimes'; regimes: RegimeOptions });
  transition?: { name: string; values: number[] };
  proxied_index: number | null;
  shock: { name: string; values: number[] };
  responses: { name: string; units: string; values: number[]; impact_sign: number }[];
  controls: { name: string; values: number[] }[];
  /** Rows of the sample and response numbers, both from 0 */
  outliers: { index: number; responses: number[] }[];
}

/** The stream of a run ended without a result (e.g. the server restarted during a deploy). */
class StreamEndedError extends Error {}

/** Waits between retries when every server instance is busy. */
const CAPACITY_BACKOFF_SECONDS = [5, 15, 30, 60];
/** Wait before submitting again after a lost stream; doubled for the second time, and so on. */
const RESUBMIT_WAIT_MS = 2000;

/** Run an estimation, streaming progress events. If the stream breaks off
 * (e.g. a server restart during a deploy) the same request is submitted again:
 * results are deterministic, so the answer is unchanged. If the server is busy
 * or unreachable, it waits and tries again a few times. */
export async function runEstimation(payload: RunPayload, onEvent: (event: RunEvent) => void,
                                    signal: AbortSignal, maxResubmits = 2,
                                    runId: string = crypto.randomUUID()): Promise<BlpResult | RegimesResult> {
  let streamsLost = 0;
  let capacityRefusals = 0;
  for (;;) {
    try {
      return await runOnce(payload, onEvent, signal, runId);
    } catch (error) {
      if (signal.aborted) throw error;
      const serverBusyOrUnreachable = error instanceof CapacityError || error instanceof TypeError;
      if (serverBusyOrUnreachable) {
        if (capacityRefusals >= CAPACITY_BACKOFF_SECONDS.length) {
          throw new ApiError('The server is busy or could not be reached. Please try again in a few minutes.');
        }
        const waitSeconds = CAPACITY_BACKOFF_SECONDS[capacityRefusals];
        capacityRefusals += 1;
        onEvent({ type: 'retrying', attempt: capacityRefusals, of: CAPACITY_BACKOFF_SECONDS.length,
                  in_seconds: waitSeconds });
        await sleep(waitSeconds * 1000, signal);
        continue;
      }
      if (!(error instanceof StreamEndedError)) throw error;
      if (streamsLost >= maxResubmits) {
        throw new ApiError('The connection to the server was lost. Please run the estimation again.');
      }
      streamsLost += 1;
      onEvent({ type: 'queued' });
      await sleep(RESUBMIT_WAIT_MS * streamsLost, signal);
    }
  }
}

function sleep(milliseconds: number, signal: AbortSignal): Promise<void> {
  return new Promise((resolve, reject) => {
    const timer = setTimeout(resolve, milliseconds);
    const stopWaiting = () => {
      clearTimeout(timer);
      reject(new DOMException('Aborted', 'AbortError'));
    };
    signal.addEventListener('abort', stopWaiting, { once: true });
  });
}

/** The non-empty lines of a streamed response, as they arrive. */
async function* readLines(body: NonNullable<Response['body']>): AsyncGenerator<string> {
  const reader = body.pipeThrough(new TextDecoderStream()).getReader();
  let unfinishedLine = '';
  for (;;) {
    const { value: chunk, done } = await reader.read();
    if (done) return;
    const lines = (unfinishedLine + chunk).split('\n');
    unfinishedLine = lines.pop() ?? '';
    for (const line of lines) {
      if (line.trim()) yield line.trim();
    }
  }
}

/** `runId` stays the same across resubmits of one run, so the server can tell
 * a resubmission joining its own earlier request from someone else's run. */
async function runOnce(payload: RunPayload, onEvent: (event: RunEvent) => void, signal: AbortSignal,
                       runId: string): Promise<BlpResult | RegimesResult> {
  const response = await fetch(`${API_BASE}/api/run`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json', 'X-Run-Id': runId },
    body: JSON.stringify(payload),
    signal,
  });
  const isJson = (response.headers.get('content-type') ?? '').includes('json');
  if (CLOUD_RUN_REFUSAL_STATUSES.includes(response.status) && !isJson) throw new CapacityError();
  if (!response.ok || !response.body) {
    await json(response);  // throws the server's own error message when there is one
    throw new ApiError(`Request failed (${response.status}).`);
  }
  for await (const line of readLines(response.body)) {
    let event: RunEvent;
    try {
      event = JSON.parse(line) as RunEvent;
    } catch {
      throw new StreamEndedError();  // a line cut off or garbled on the way: submit again
    }
    if (event.type === 'error') throw new ApiError(event.message);
    if (event.type === 'result') {
      // Results stored before the state-dependent model was added carry no model
      return { ...event.result, model: event.result.model ?? 'linear' } as BlpResult | RegimesResult;
    }
    onEvent(event);
  }
  throw new StreamEndedError();
}
