import { afterEach, describe, expect, it, vi } from 'vitest';
import { API_BASE, ApiError, fredObservations, NetworkError, runEstimation, serverVersion, warmUp, type RunPayload } from './api';
import type { RunEvent } from './types';

const payload = {} as RunPayload;

function streamResponse(lines: object[]): Response {
  const body = lines.map((l) => JSON.stringify(l)).join('\n') + '\n';
  return new Response(body, { status: 200, headers: { 'content-type': 'application/x-ndjson' } });
}

afterEach(() => {
  vi.unstubAllGlobals();
  vi.useRealTimers();
});

describe('warmUp', () => {
  it('asks the server for its health once, so it starts up before the first real request', () => {
    const fetchMock = vi.fn().mockResolvedValue(new Response('{}'));
    vi.stubGlobal('fetch', fetchMock);
    warmUp();
    expect(fetchMock).toHaveBeenCalledTimes(1);
    expect(fetchMock).toHaveBeenCalledWith(`${API_BASE}/api/health`);
  });

  it('keeps the server version from the health check', async () => {
    expect(serverVersion()).toBe('unknown');
    vi.stubGlobal('fetch', vi.fn().mockResolvedValue(new Response('{"status":"ok","version":"0.9.5"}')));
    warmUp();
    await vi.waitFor(() => expect(serverVersion()).toBe('0.9.5'));
  });

  it('ignores a server that cannot be reached', async () => {
    const rejection = Promise.reject(new TypeError('Failed to fetch'));
    vi.stubGlobal('fetch', vi.fn().mockReturnValue(rejection));
    expect(() => warmUp()).not.toThrow();
    await rejection.catch(() => {});
    await new Promise((r) => setTimeout(r, 0)); // an unhandled rejection would fail the run here
  });
});

describe('fredObservations', () => {
  it('says the server could not be reached, in words, so the lookup can be tried again', async () => {
    vi.stubGlobal('fetch', vi.fn().mockRejectedValue(new TypeError('Failed to fetch')));
    const err = await fredObservations('GDPC1', 'q').catch((e: Error) => e);
    expect(err).toBeInstanceOf(NetworkError);
    expect((err as Error).message).toMatch(/Couldn't reach the server/);
  });

  it('passes on the server\'s own message, which is not worth retrying', async () => {
    vi.stubGlobal('fetch', vi.fn().mockResolvedValue(
      new Response(JSON.stringify({ error: 'The series does not exist.' }), { status: 400 })));
    const err = await fredObservations('NOPE', 'q').catch((e: Error) => e);
    expect(err).toBeInstanceOf(ApiError);
    expect(err).not.toBeInstanceOf(NetworkError);
    expect((err as Error).message).toBe('The series does not exist.');
  });
});

describe('runEstimation', () => {
  it('waits and retries when the server is busy or unreachable', async () => {
    vi.useFakeTimers();
    const fetchMock = vi.fn()
      .mockRejectedValueOnce(new TypeError('Failed to fetch'))           // Cloud Run 429 without CORS
      .mockResolvedValueOnce(new Response('Rate exceeded.', { status: 429 }))  // readable Cloud Run 429
      .mockResolvedValueOnce(streamResponse([{ type: 'result', cached: true, result: { ok: 1 } }]));
    vi.stubGlobal('fetch', fetchMock);
    const events: RunEvent[] = [];
    const run = runEstimation(payload, (e) => events.push(e), new AbortController().signal);
    await vi.runAllTimersAsync();
    await expect(run).resolves.toEqual({ ok: 1, model: 'linear' });  // a result stored without a model is linear
    expect(events).toEqual([
      { type: 'retrying', attempt: 1, of: 4, in_seconds: 5 },
      { type: 'retrying', attempt: 2, of: 4, in_seconds: 15 },
    ]);
  });

  it('retries a gateway error from Cloud Run, but not the budget message from the API', async () => {
    vi.useFakeTimers();
    vi.stubGlobal('fetch', vi.fn()
      .mockResolvedValueOnce(new Response('<html>Service Unavailable</html>', { status: 503 }))
      .mockResolvedValueOnce(streamResponse([{ type: 'result', cached: true, result: { ok: 3 } }])));
    const run = runEstimation(payload, () => {}, new AbortController().signal);
    await vi.runAllTimersAsync();
    await expect(run).resolves.toEqual({ ok: 3, model: 'linear' });

    vi.stubGlobal('fetch', vi.fn().mockResolvedValue(new Response(
      JSON.stringify({ error: 'The web tool has used its computing budget for today.' }),
      { status: 503, headers: { 'content-type': 'application/json' } })));
    await expect(runEstimation(payload, () => {}, new AbortController().signal))
      .rejects.toThrow('computing budget');
  });

  it('submits again when a line of the stream arrives garbled', async () => {
    vi.useFakeTimers();
    const garbled = new Response('{"type":"queu\n', { status: 200, headers: { 'content-type': 'application/x-ndjson' } });
    vi.stubGlobal('fetch', vi.fn()
      .mockResolvedValueOnce(garbled)
      .mockResolvedValueOnce(streamResponse([{ type: 'result', cached: true, result: { ok: 4 } }])));
    const run = runEstimation(payload, () => {}, new AbortController().signal);
    await vi.runAllTimersAsync();
    await expect(run).resolves.toEqual({ ok: 4, model: 'linear' });
  });

  it('does not retry the per-address limit, which says why', async () => {
    vi.stubGlobal('fetch', vi.fn().mockResolvedValue(new Response(
      JSON.stringify({ error: 'Too many estimations from this address.' }),
      { status: 429, headers: { 'content-type': 'application/json' } })));
    await expect(runEstimation(payload, () => {}, new AbortController().signal))
      .rejects.toThrow('Too many estimations');
  });

  it('gives up after the last retry with a clear message', async () => {
    vi.useFakeTimers();
    vi.stubGlobal('fetch', vi.fn().mockRejectedValue(new TypeError('Failed to fetch')));
    const run = runEstimation(payload, () => {}, new AbortController().signal);
    const outcome = expect(run).rejects.toThrow('busy or could not be reached');
    await vi.runAllTimersAsync();
    await outcome;
  });

  it('passes queue position and sharing through', async () => {
    vi.stubGlobal('fetch', vi.fn().mockResolvedValue(streamResponse([
      { type: 'queued', position: 2, wait_seconds: 150 },
      { type: 'started', shared: true },
      { type: 'result', cached: false, result: { ok: 2 } },
    ])));
    const events: RunEvent[] = [];
    await expect(runEstimation(payload, (e) => events.push(e), new AbortController().signal)).resolves.toEqual({ ok: 2, model: 'linear' });
    expect(events).toEqual([{ type: 'queued', position: 2, wait_seconds: 150 }, { type: 'started', shared: true }]);
  });
});
