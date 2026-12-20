import type { Dataset } from '../types';
import { MAX_CONTROLS, MAX_RESPONSES } from './options';
import { sampleRange } from './periods';

const ROLE_INSTRUCTIONS = `Choose a role for each series in the table: 1 shock, 1 to ${MAX_RESPONSES} responses, `
  + `up to ${MAX_CONTROLS} controls, and optionally a transition variable for the state-dependent model.`;

const periodCount = (count: number) => `${count} period${count === 1 ? '' : 's'}`;

/** The line under the Data heading: the sample the model uses, or what is still needed. */
export function dataStatusText(input: {
  dataset: Dataset | null;
  sampleStart: string;
  sampleEnd: string;
  /** Rows in the data table, which can be more than the model uses */
  tableRowCount: number;
  fetchingFred: boolean;
  hasError: boolean;
  hasData: boolean;
}): string {
  const { dataset } = input;
  if (!dataset) {
    if (input.fetchingFred) return 'Fetching FRED series…';
    if (input.hasError) return "These series can't be combined yet: see the message below.";
    return input.hasData ? ROLE_INSTRUCTIONS : 'Your own series, FRED series, or both, in one table.';
  }
  const availableCount = dataset.periods.length;
  const available = `${dataset.available.start}–${dataset.available.end}`;
  // The chosen Start and End (the pickers keep them in order), or the whole common span
  const sample = sampleRange(dataset.periods, input.sampleStart, input.sampleEnd);
  const usedCount = sample ? sample.last - sample.first + 1 : availableCount;
  const sampleSentence = usedCount < availableCount
    ? `The model uses ${periodCount(usedCount)}, ${input.sampleStart}–${input.sampleEnd}, out of `
      + `${availableCount} (${available}) where every series in it has values.`
    : `The model uses ${periodCount(availableCount)}, ${available}: the dates where every series in it has values.`;
  const tableHasOtherRows = input.tableRowCount > usedCount;
  return sampleSentence + (tableHasOtherRows ? ' The other rows are shown for reference.' : '');
}
