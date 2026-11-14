export type Frequency = 'q' | 'm';
export type Role = 'shock' | 'response' | 'control';
export type Source = 'upload' | 'fred';
export type ImpactSign = -1 | 0 | 1;
export type Identification = 'raw' | 'normalize' | 'iv';

export interface Transform {
  take_log: boolean;
  p_code: 'np' | 'p1' | 'p4' | 'p12';
  d_code: 'nd' | 'd1' | 'd4' | 'd12';
}

export interface SeriesSpec {
  key: string;
  name: string;
  role: Role;
  source: Source;
  fredId: string;
  column: string; // uploaded column header when source = 'upload'
  units: string;
  transform: Transform;
  impactSign: ImpactSign;
}

export interface FredInfo {
  id: string;
  title: string;
  units: string;
  units_short: string;
  frequency: string;
  seasonal_adjustment: string;
  start: string;
  end: string;
  available_frequencies: Frequency[];
}

export interface AssembledSeries {
  id: string;
  name: string;
  role: Role;
  units: string;
  source: Source;
  values: number[];
  meta: Record<string, unknown>;
}

export interface Dataset {
  frequency: Frequency;
  periods: string[];
  available: { start: string; end: string };
  series: AssembledSeries[];
  warnings: string[];
}

export interface ModelOptions {
  p: number;
  h_max: number;
  trend: boolean;
  piger_stockwell: boolean;
  leads: boolean;
  sign_asymmetry: boolean;
  proxied: boolean;
  identification: Identification;
  prior: 'shape' | 'uninformative';
  impact_prior: boolean;
  prior_only: boolean;
}

type Bands3 = number[][][]; // [variable][side][horizon]
type Bands2 = number[][]; // [variable][horizon]

export interface BlpResult {
  l: number;
  N: number;
  h_max: number;
  lp: { point: Bands3; lower: Bands3; upper: Bands3 };
  blp: { mean: Bands3; median: Bands3; lower: Bands3; upper: Bands3 };
  serial_correlation: Record<'order1' | 'order2' | 'order5', { mean: Bands2; lower: Bands2; upper: Bands2 }>;
  comparison: { mean: Bands2; lower: Bands2; upper: Bands2 } | null;
  summary: {
    avg_abs_cross_correlation: number;
    avg_first_order_serial_correlation: number;
    avg_second_order_serial_correlation: number;
  };
  labels: {
    responses: string[];
    units: string[];
    shock: string;
    controls: string[];
    sides: string[];
    periods: string[];
  };
  meta: {
    options: ModelOptions & { frequency: Frequency };
    coverage: number;
    serial_correlation_coverage: number;
    sign_restrictions: number[];
    draws: { burn_in: number; keep: number };
    seed: number;
    observations: number;
    seconds: number;
  };
}

export type RunEvent =
  | { type: 'queued' }
  | { type: 'started' }
  | { type: 'heartbeat' }
  | { type: 'progress'; draw: number; total: number; fraction: number }
  | { type: 'result'; cached: boolean; result: BlpResult }
  | { type: 'error'; code: string; message: string };
