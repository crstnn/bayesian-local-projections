import { describe, expect, it } from 'vitest';
import { ordinal } from '../model/format';
import { bandOutline, bandTraces, PLOT_CONFIG } from './charts';

describe('chart toolbar', () => {
  it("has no button that uploads a chart's data to Plotly Cloud", () => {
    expect(PLOT_CONFIG.showSendToCloud).toBe(false);
    expect(PLOT_CONFIG.plotlyServerURL).toBe('');
  });
});

describe('serial correlation panels', () => {
  it('names the orders reported', () => {
    expect([1, 2, 3, 5, 11, 12, 13, 22, 25, 28, 101].map(ordinal))
      .toEqual(['1st', '2nd', '3rd', '5th', '11th', '12th', '13th', '22nd', '25th', '28th', '101st']);
  });

  it('names a percentile that is not a whole number', () => {
    expect([12.5, 31.2].map(ordinal)).toEqual(['12.5th', '31.2th']);
  });

  it('keeps a statistic that is not defined as a gap', () => {
    const [band, line] = bandTraces([0, 1, 2], [{ name: '1st-order', center: [null, 0.1, 0.2], lower: [null, 0, 0.1],
                                                  upper: [null, 0.2, 0.3], color: '#000000' }], false) as
      { y: (number | null)[] }[];
    expect(line.y).toEqual([null, 0.1, 0.2]);
    expect(band.y).toEqual([0.2, 0.3, 0.1, 0]);
  });

  it('closes a band where its bounds stop, and starts a new one after a gap', () => {
    expect(bandOutline([0, 1, 2, 3], [0, 1, null, null], [2, 3, null, null]))
      .toEqual({ x: [0, 1, 1, 0], y: [2, 3, 1, 0] });
    expect(bandOutline([0, 1, 2, 3], [0, null, 1, 1], [2, null, 3, 3]))
      .toEqual({ x: [0, 0, null, 2, 3, 3, 2], y: [2, 0, null, 3, 3, 1, 1] });
  });
});
