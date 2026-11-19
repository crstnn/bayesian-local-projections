import { describe, expect, it } from 'vitest';
import { retryOnce } from './LoadBoundary';

describe('loading a part of the app', () => {
  const failing = (times: number) => {
    let calls = 0;
    return () => { calls += 1; return calls <= times ? Promise.reject(new Error('offline')) : Promise.resolve(calls); };
  };

  it('tries once more after a failure', async () => {
    expect(await retryOnce(failing(0), 1)).toBe(1);
    expect(await retryOnce(failing(1), 1)).toBe(2);
  });

  it('reports the failure when the second attempt fails too', async () => {
    await expect(retryOnce(failing(2), 1)).rejects.toThrow('offline');
  });
});
