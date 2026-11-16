import { describe, expect, it } from 'vitest';
import { PLOT_CONFIG } from './charts';

describe('chart toolbar', () => {
  it("has no button that uploads a chart's data to Plotly Cloud", () => {
    expect(PLOT_CONFIG.showSendToCloud).toBe(false);
    expect(PLOT_CONFIG.plotlyServerURL).toBe('');
  });
});
