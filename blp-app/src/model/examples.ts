import type { ImpactSign, ModelOptions, SeriesSpec } from '../types';
import type { Table } from './csv';
import { defaultOptions, defaultRegimeOptions } from './options';
import type { Outlier } from './outliers';
import { newSpec, type ColumnRole } from './sources';

/** An example data set's settings: the role of each column, and all the model options. */
export interface Example {
  roles: Record<string, ColumnRole>;
  options: ModelOptions;
}

/** The New Zealand applications in the original run scripts: the Romer-Romer
 * type shock proxies for the OCR; world variables are block exogenous controls.
 * The linear example leaves the debt series out; the state-dependent one uses
 * it as the transition variable (BLP_Gibbs_regimes_NZ_run.m). */
export const NZ_EXAMPLE_URL = `${import.meta.env.BASE_URL}examples/nz_quarterly.csv`;

const NZ_LINEAR_ROLES: Record<string, ColumnRole> = {
  RR_shock: 'shock',
  OCR: 'response',
  GDP: 'response',
  Inflation: 'response',
  TWI: 'response',
  World_IP: 'control',
  Oil: 'control',
  Commodities: 'control',
  Debt: 'unused',
};
const NZ_UNITS: Record<string, string> = { OCR: 'ppts', GDP: 'log', Inflation: 'ppts', TWI: 'log', Debt: '% of GDP' };
const NZ_IMPACT_SIGNS: Record<string, ImpactSign> = { OCR: 1, GDP: -1, Inflation: -1, TWI: 1 };
const NZ_PROXIED_COLUMN = 'OCR';
// Covid dummies in the GDP equation, as in the run scripts
const NZ_OUTLIERS = [{ period: '2020Q2', columns: ['GDP'] }, { period: '2020Q3', columns: ['GDP'] }];

/** Unit-normalized, as in the run script. */
export const NZ_LINEAR: Example = {
  roles: NZ_LINEAR_ROLES,
  options: { ...defaultOptions('q'), identification: 'normalize' },
};

/** Long differences, and the threshold's prior centred at 0 (debt is a gap). */
export const NZ_REGIMES: Example = {
  roles: { ...NZ_LINEAR_ROLES, Debt: 'transition' },
  options: {
    ...defaultOptions('q'),
    identification: 'normalize',
    piger_stockwell: true,
    regimes: { ...defaultRegimeOptions(), prior_centre: 'value', prior_centre_value: 0 },
  },
};

/** The series, proxied variable and outlier dates of an NZ example, for its data table. */
export function nzExampleSeries(example: Example, table: Table):
  { specs: SeriesSpec[]; proxiedKey: string | null; outliers: Outlier[] } {
  const specs = table.names.flatMap((column) => {
    const role = example.roles[column] ?? 'unused';
    if (role === 'unused') return [];
    return [{
      ...newSpec('upload', column, column, role),
      units: NZ_UNITS[column] ?? '',
      impactSign: NZ_IMPACT_SIGNS[column] ?? 0,
    }];
  });
  const keyOfColumn = (column: string) => specs.find((spec) => spec.name === column)?.key ?? '';
  return {
    specs,
    proxiedKey: keyOfColumn(NZ_PROXIED_COLUMN) || null,
    outliers: NZ_OUTLIERS.map(({ period, columns }) => ({ period, responses: columns.map(keyOfColumn) })),
  };
}
