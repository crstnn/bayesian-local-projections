import type { FredSeries } from './model/assemble';
import type { BlpResult, Frequency, ModelOptions, RegimeOptions, RegimesResult, RunEvent } from './types';

export const API_BASE = (import.meta.env.VITE_API_BASE_URL as string | undefined)?.replace(/\/$/, '')
  ?? 'http://localhost:8080';

export class ApiError extends Error {}

/** Cloud Run itself refused the request (every instance busy): worth retrying.
 * The API's own 429 (per-address limit) carries a JSON error and is not. Cloud
 * Run's refusal usually has no CORS headers, so the browser reports it as a
 * failed fetch (TypeError), which is retried the same way. */
class CapacityError extends Error {}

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

/** Waits between retries when every server instance is busy (seconds). */
const CAPACITY_BACKOFF = [5, 15, 30, 60];

/** Run an estimation, streaming progress events. If the stream breaks off
 * (e.g. a server restart during a deploy) the same request is submitted again:
 * results are deterministic, so the answer is unchanged. If the server is busy
 * or unreachable, it waits and tries again a few times. */
export async function runEstimation(payload: RunPayload, onEvent: (e: RunEvent) => void,
                                    signal: AbortSignal, maxResubmits = 2,
                                    runId: string = crypto.randomUUID()): Promise<BlpResult | RegimesResult> {
  let dropped = 0;
  let refused = 0;
  for (;;) {
    try {
      return await runOnce(payload, onEvent, signal, runId);
    } catch (err) {
      if (signal.aborted) throw err;
      if (err instanceof CapacityError || err instanceof TypeError) {
        if (refused >= CAPACITY_BACKOFF.length) {
          throw new ApiError('The server is busy or could not be reached. Please try again in a few minutes.');
        }
        const wait = CAPACITY_BACKOFF[refused++];
        onEvent({ type: 'retrying', attempt: refused, of: CAPACITY_BACKOFF.length, in_seconds: wait });
        await sleep(wait * 1000, signal);
        continue;
      }
      const lost = err instanceof ApiError && err.message === 'stream-ended';
      if (!lost || dropped >= maxResubmits) {
        throw err instanceof ApiError && err.message === 'stream-ended'
          ? new ApiError('The connection to the server was lost. Please run the estimation again.')
          : err;
      }
      dropped++;
      onEvent({ type: 'queued' });
      await sleep(2000 * dropped, signal);
    }
  }
}

function sleep(ms: number, signal: AbortSignal): Promise<void> {
  return new Promise((resolve, reject) => {
    const t = setTimeout(resolve, ms);
    signal.addEventListener('abort', () => { clearTimeout(t); reject(new DOMException('Aborted', 'AbortError')); },
                            { once: true });
  });
}

/** `runId` stays the same across resubmits of one run, so the server can tell
 * a resubmission joining its own earlier request from someone else's run. */
async function runOnce(payload: RunPayload, onEvent: (e: RunEvent) => void, signal: AbortSignal,
                       runId: string): Promise<BlpResult | RegimesResult> {
  const resp = await fetch(`${API_BASE}/api/run`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json', 'X-Run-Id': runId },
    body: JSON.stringify(payload),
    signal,
  });
  if (resp.status === 429 && !(resp.headers.get('content-type') ?? '').includes('json')) {
    throw new CapacityError();
  }
  if (!resp.ok || !resp.body) {
    await json(resp);
    throw new ApiError(`Request failed (${resp.status}).`);
  }
  const reader = resp.body.pipeThrough(new TextDecoderStream()).getReader();
  let buffer = '';
  for (;;) {
    const { value, done } = await reader.read();
    if (done) break;
    buffer += value;
    let nl: number;
    while ((nl = buffer.indexOf('\n')) >= 0) {
      const line = buffer.slice(0, nl).trim();
      buffer = buffer.slice(nl + 1);
      if (!line) continue;
      const event = JSON.parse(line) as RunEvent;
      // Results stored before the state-dependent model was added carry no model
      if (event.type === 'result') return { ...event.result, model: event.result.model ?? 'linear' } as BlpResult | RegimesResult;
      if (event.type === 'error') throw new ApiError(event.message);
      onEvent(event);
    }
  }
  throw new ApiError('stream-ended');
}
