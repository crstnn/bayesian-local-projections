import { useEffect, useState } from 'react';
import { fredObservations, NetworkError } from '../api';
import type { FredSeries } from '../model/assemble';
import type { Frequency } from '../types';

/** FRED series fetched in this visit, by "ID|frequency" (kept across steps).
 * `retryable` marks a failure to reach the server, as opposed to an answer
 * such as "the series does not exist". */
export type FredEntry =
  | { status: 'loading' }
  | { status: 'ok'; data: FredSeries }
  | { status: 'error'; error: string; retryable: boolean };
const fredCache = new Map<string, FredEntry>();
const fredKey = (id: string, frequency: Frequency) => `${id.trim().toUpperCase()}|${frequency}`;
export const FRED_DEBOUNCE_MS = 700;

/** Look up a series' entry; `retry()` fetches again the ones that failed to reach the server. */
export type FredLookup = ((id: string) => FredEntry | undefined) & { retry: () => void };

/** Fetch each FRED series once, `delay` ms after its ID stops changing. The
 * Data step and the Add FRED series dialog share the cache, so a series
 * previewed in the dialog is not fetched again when it is added. */
export function useFredSeries(ids: string[], frequency: Frequency, delay = FRED_DEBOUNCE_MS): FredLookup {
  const [, setVersion] = useState(0);
  const [attempt, setAttempt] = useState(0);
  const wanted = [...new Set(ids.map((id) => id.trim().toUpperCase()).filter(Boolean))].sort().join(',');
  useEffect(() => {
    const missing = wanted.split(',').filter((id) => id && !fredCache.has(fredKey(id, frequency)));
    if (!missing.length) return;
    const ctrl = new AbortController();
    const timer = setTimeout(() => {
      missing.forEach(async (id) => {
        const key = fredKey(id, frequency);
        fredCache.set(key, { status: 'loading' });
        setVersion((v) => v + 1);
        try {
          fredCache.set(key, { status: 'ok', data: await fredObservations(id, frequency, ctrl.signal) });
        } catch (e) {
          if (ctrl.signal.aborted) {
            // The effect that replaced this one saw the entry as loading and skipped it: fetch it again
            fredCache.delete(key);
            setAttempt((a) => a + 1);
          } else {
            fredCache.set(key, { status: 'error', error: (e as Error).message, retryable: e instanceof NetworkError });
          }
        }
        setVersion((v) => v + 1);
      });
    }, delay);
    return () => { clearTimeout(timer); ctrl.abort(); };
  }, [wanted, frequency, delay, attempt]);
  const lookup = (id: string) => fredCache.get(fredKey(id, frequency));
  return Object.assign(lookup, {
    retry: () => {
      for (const id of wanted.split(',')) {
        const entry = fredCache.get(fredKey(id, frequency));
        if (entry?.status === 'error' && entry.retryable) fredCache.delete(fredKey(id, frequency));
      }
      setAttempt((a) => a + 1);
    },
  });
}
