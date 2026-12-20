import { describe, expect, it } from 'vitest';
import { transformForFrequency } from './transforms';

describe('a change of frequency', () => {
  it('keeps a year-on-year difference and an annualised scale', () => {
    const quarterly = { take_log: true, d_code: 'd4', p_code: 'p4' } as const;
    const monthly = transformForFrequency(quarterly, 'm');
    expect(monthly).toEqual({ take_log: true, d_code: 'd12', p_code: 'p12' });
    expect(transformForFrequency(monthly, 'q')).toEqual(quarterly);
  });

  it('leaves the other transforms alone', () => {
    const transform = { take_log: false, d_code: 'd1', p_code: 'p1' } as const;
    expect(transformForFrequency(transform, 'm')).toEqual(transform);
  });
});
