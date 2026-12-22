import { describe, expect, it } from 'vitest';
import { defaultOptions, defaultRegimeOptions } from './options';
import { projectionSummary, type SettingSummary, shapePriorSummary, transitionSummary } from './settingsSummary';

const changed = (summary: SettingSummary[]) => summary.filter((s) => s.changed).map((s) => s.text);

describe('summaries of the folded settings', () => {
  it.each(['q', 'm'] as const)('marks nothing as changed at the defaults (%s)', (frequency) => {
    const options = defaultOptions(frequency);
    expect(changed([...projectionSummary(options), ...transitionSummary(defaultRegimeOptions().gamma),
                    ...shapePriorSummary(options, frequency)])).toEqual([]);
  });

  it('marks every setting that differs from its default', () => {
    const options = { ...defaultOptions('q'), scc_lags: 3, trend: false, leads: false, peak: 4, flexibility: 2 };
    expect(changed(projectionSummary(options))).toEqual(['K = 3', 'no time trend', 'no leads and lags of the shock']);
    expect(changed(transitionSummary(2.5))).toEqual(['transition smoothness γ = 2.5']);
    expect(changed(shapePriorSummary(options, 'q'))).toEqual(['peak horizon 4 quarters', 'flexibility 2']);
  });

  it('takes the default peak within a shorter horizon as unchanged', () => {
    expect(changed(shapePriorSummary({ ...defaultOptions('q'), h_max: 4, peak: 4 }, 'q'))).toEqual([]);
  });
});
