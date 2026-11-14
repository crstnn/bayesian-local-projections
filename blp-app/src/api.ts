import type { BlpResult, Dataset, FredInfo, Frequency, ModelOptions, RunEvent, SeriesSpec } from './types';
import type { Table } from './model/csv';

export const API_BASE = (import.meta.env.VITE_API_BASE_URL as string | undefined)?.replace(/\/$/, '')
  ?? 'http://localhost:8080';

export class ApiError extends Error {}

async function json<T>(resp: Response): Promise<T> {
  const body = await resp.json().catch(() => ({}));
  if (!resp.ok) throw new ApiError((body as { error?: string }).error ?? `Request failed (${resp.status}).`);
  return body as T;
}

export async function fredSeries(id: string, signal?: AbortSignal): Promise<FredInfo> {
  return json(await fetch(`${API_BASE}/api/fred/series?id=${encodeURIComponent(id)}`, { signal }));
}

export interface SampleWindow { start?: string; end?: string }

/** Ask the server to fetch FRED series, apply transforms and align all series. */
export async function assembleDataset(frequency: Frequency, specs: SeriesSpec[], table: Table | null,
                                      sample: SampleWindow): Promise<Dataset> {
  const series = specs.map((s) => {
    const base = { id: s.key, name: s.name, role: s.role, units: s.units, transform: s.transform };
    if (s.source === 'fred') return { ...base, source: 'fred', fred_id: s.fredId };
    if (!table || !(s.column in table.columns)) throw new ApiError(`Choose a data column for "${s.name}".`);
    return { ...base, source: 'upload', dates: table.dates, values: table.columns[s.column] };
  });
  return json(await fetch(`${API_BASE}/api/dataset`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ frequency, series, sample }),
  }));
}

export interface RunPayload {
  frequency: Frequency;
  periods: string[];
  options: ModelOptions;
  proxied_index: number | null;
  shock: { name: string; values: number[] };
  responses: { name: string; units: string; values: number[]; impact_sign: number }[];
  controls: { name: string; values: number[] }[];
}

/** Run an estimation, streaming progress events. If the connection drops
 * (e.g. a server restart during a deploy) the same request is submitted again:
 * results are deterministic, so the answer is unchanged. */
export async function runEstimation(payload: RunPayload, onEvent: (e: RunEvent) => void,
                                    signal: AbortSignal, maxResubmits = 2): Promise<BlpResult> {
  for (let attempt = 0; ; attempt++) {
    try {
      return await runOnce(payload, onEvent, signal);
    } catch (err) {
      const retriable = err instanceof TypeError || (err instanceof ApiError && err.message === 'stream-ended');
      if (signal.aborted || !retriable || attempt >= maxResubmits) {
        throw err instanceof ApiError && err.message === 'stream-ended'
          ? new ApiError('The connection to the server was lost. Please run the estimation again.')
          : err;
      }
      onEvent({ type: 'queued' });
      await new Promise((r) => setTimeout(r, 2000 * (attempt + 1)));
    }
  }
}

async function runOnce(payload: RunPayload, onEvent: (e: RunEvent) => void, signal: AbortSignal): Promise<BlpResult> {
  const resp = await fetch(`${API_BASE}/api/run`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(payload),
    signal,
  });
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
      if (event.type === 'result') return event.result;
      if (event.type === 'error') throw new ApiError(event.message);
      onEvent(event);
    }
  }
  throw new ApiError('stream-ended');
}
