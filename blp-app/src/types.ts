export type Frequency = 'q' | 'm';
/** A transition variable switches to the state-dependent (regime-switching) model. */
export type Role = 'shock' | 'response' | 'control' | 'transition';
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
  /** Lags of the responses and controls */
  p: number;
  /** Lagged previous-horizon disturbances used as serial correlation controls
   * (K in the paper); horizon h uses min(h, K) */
  scc_lags: number;
  h_max: number;
  /** Shape-prior peak horizon, in periods (0 to h_max) */
  peak: number;
  /** Shape-prior flexibility hyperparameter (lambda_smooth): a larger value smooths less */
  flexibility: number;
  trend: boolean;
  piger_stockwell: boolean;
  leads: boolean;
  sign_asymmetry: boolean;
  proxied: boolean;
  identification: Identification;
  prior: 'shape' | 'uninformative';
  impact_prior: boolean;
  prior_only: boolean;
  /** Settings of the state-dependent model (used only with a transition variable) */
  regimes: RegimeOptions;
}

export type Placement = 'default' | 'value' | 'percentile';

/** The state-dependent model's settings that users can change (server/blp_api/options.py). */
export interface RegimeOptions {
  estimate_threshold: boolean;
  /** The imposed threshold (default: the median). An estimated threshold starts at the prior's
   * centre, or at the median with the flat prior */
  threshold: Placement;
  threshold_value: number;
  threshold_prior: 'informative' | 'flat';
  /** Centre of the informative prior; default the median */
  prior_centre: Placement;
  prior_centre_value: number;
  gamma: number;
}

/** null where a statistic is not defined */
type Maybe = number | null;
type RegimeBands = Maybe[][][]; // [variable][regime][horizon], regime 0 (low transition variable) first

export interface RegimesResult {
  model: 'regimes';
  N: number;
  h_max: number;
  /** Classical state-dependent LP at the starting/calibrated threshold */
  lp: { point: RegimeBands; lower: RegimeBands; upper: RegimeBands };
  /** Classical LP at the estimated threshold */
  lp_at_estimate: { point: RegimeBands; lower: RegimeBands; upper: RegimeBands };
  blp: { mean: RegimeBands; lower: RegimeBands; upper: RegimeBands };
  /** Regime 0 minus regime 1, [variable][horizon] */
  difference: { mean: Maybe[][]; lower: Maybe[][]; upper: Maybe[][] };
  serial_correlation: BlpResult['serial_correlation'];
  summary: BlpResult['summary'];
  /** Weight on regime 0 over the sample */
  regime_weights: { estimate: Maybe[]; start: Maybe[] };
  threshold: {
    estimated: boolean;
    value: Maybe;
    /** 0 to 100 */
    percentile: Maybe;
    sd: Maybe;
    start: Maybe;
    mass_near_ends: [Maybe, Maybe] | null;
    at_bound: boolean;
    few_observations: boolean;
    /** The grid of threshold candidates: densities per unit of the transition
     * variable, and per percentile point (as in the MATLAB figure) */
    grid: {
      value: Maybe[]; posterior: Maybe[]; prior: Maybe[]; percentile: Maybe[];
      posterior_per_percentile: Maybe[]; prior_per_percentile: Maybe[];
    } | null;
  };
  labels: {
    responses: string[];
    units: string[];
    shock: string;
    controls: string[];
    periods: string[];
    transition: string;
    regimes: [string, string];
  };
  meta: BlpResult['meta'];
}

type Bands3 = number[][][]; // [variable][side][horizon]
type Bands2 = number[][]; // [variable][horizon]
/** null where the statistic is not defined (LP-IV: the proxied variable at horizon 0) */
type Diagnostic2 = (number | null)[][]; // [variable][horizon]

export interface BlpResult {
  model: 'linear';
  l: number;
  N: number;
  h_max: number;
  lp: { point: Bands3; lower: Bands3; upper: Bands3 };
  blp: { mean: Bands3; median: Bands3; lower: Bands3; upper: Bands3 };
  /** Three orders: 1, L+1 and L+4 for L = min(K, h_max) lagged disturbances (1, 2 and 5 when K = 1) */
  serial_correlation: { order: number; mean: Diagnostic2; lower: Diagnostic2; upper: Diagnostic2 }[];
  comparison: { mean: Bands2; lower: Bands2; upper: Bands2 } | null;
  summary: {
    avg_abs_cross_correlation: number | null;
    avg_first_order_serial_correlation: number | null;
    /** Order L+1 (the second of the three orders), averaged over horizons h ≥ L+1 */
    avg_next_order_serial_correlation: number | null;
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
  | { type: 'queued'; position?: number; wait_seconds?: number }
  | { type: 'started'; shared?: boolean }
  | { type: 'retrying'; attempt: number; of: number; in_seconds: number }
  | { type: 'heartbeat' }
  | { type: 'progress'; draw: number; total: number; fraction: number }
  | { type: 'result'; cached: boolean; result: BlpResult | RegimesResult }
  | { type: 'error'; code: string; message: string };
