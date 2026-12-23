/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_regimes_entry.c
 *
 * Code generation for function 'blp_regimes_entry'
 *
 */

/* Include files */
#include "blp_regimes_entry.h"
#include "any.h"
#include "assertValidSizeArg.h"
#include "blp_regimes_estimate.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_initialize.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "moments_fcn.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Declarations */
static void sc_bands(const emxArray_real_T *draws, double N, double H,
                     emxArray_real_T *B);

/* Function Definitions */
static void sc_bands(const emxArray_real_T *draws, double N, double H,
                     emxArray_real_T *B)
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      154,       /* lineNo */
      "m",       /* aName */
      "sc_bands" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      154,       /* lineNo */
      "m",       /* aName */
      "sc_bands" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      154,       /* lineNo */
      "m",       /* aName */
      "sc_bands" /* fName */
  };
  emxArray_real_T *b_m;
  emxArray_real_T *b_varargin_2;
  emxArray_real_T *m;
  emxArray_real_T *varargin_1;
  emxArray_real_T *varargin_3;
  double *b_m_data;
  double *m_data;
  double *varargin_1_data;
  double *varargin_2_data;
  double *varargin_3_data;
  int N_tmp;
  int i;
  int i1;
  int n;
  int n_tmp;
  int u0;
  int varargin_2;
  signed char b_input_sizes_idx_1;
  signed char input_sizes_idx_1;
  signed char sizes_idx_1;
  bool b;
  bool empty_non_axis_sizes;
  /*  Mean and 95% band of a serial correlation by horizon, as blp_estimate.m */
  /*  reports them for the linear model (moments_fcn rows: N per horizon) */
  emxInit_real_T(&m, 2);
  b_moments_fcn(draws, m);
  m_data = m->data;
  if (m->size[1] < 1) {
    rtDynamicBoundsError(1, 1, m->size[1], &qc_emlrtBCI);
  }
  assertValidSizeArg(N);
  assertValidSizeArg(H);
  n_tmp = m->size[0];
  n = m->size[0];
  if (m->size[0] < 1) {
    n = 1;
  }
  u0 = m->size[0];
  if (u0 >= n) {
    n = u0;
  }
  if ((int)N > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)H > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  varargin_2 = (int)H;
  if ((int)H < 0) {
    x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
  }
  N_tmp = (int)N * (int)H;
  if (N_tmp != m->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  if (m->size[1] < 4) {
    rtDynamicBoundsError(4, 1, m->size[1], &pc_emlrtBCI);
  }
  assertValidSizeArg(N);
  assertValidSizeArg(H);
  n = m->size[0];
  if (m->size[0] < 1) {
    n = 1;
  }
  u0 = m->size[0];
  if (u0 >= n) {
    n = u0;
  }
  if ((int)N > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)H > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (N_tmp != m->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  if (m->size[1] < 5) {
    rtDynamicBoundsError(5, 1, m->size[1], &oc_emlrtBCI);
  }
  assertValidSizeArg(N);
  assertValidSizeArg(H);
  n = m->size[0];
  if (m->size[0] < 1) {
    n = 1;
  }
  u0 = m->size[0];
  if (u0 >= n) {
    n = u0;
  }
  if ((int)N > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)H > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (N_tmp != m->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_m, 1);
  n = b_m->size[0];
  b_m->size[0] = m->size[0];
  emxEnsureCapacity_real_T(b_m, n);
  b_m_data = b_m->data;
  for (i = 0; i < n_tmp; i++) {
    b_m_data[i] = m_data[i];
  }
  N_tmp = (int)N;
  u0 = (int)N;
  emxInit_real_T(&varargin_1, 2);
  n = varargin_1->size[0] * varargin_1->size[1];
  varargin_1->size[0] = varargin_2;
  varargin_1->size[1] = N_tmp;
  emxEnsureCapacity_real_T(varargin_1, n);
  varargin_1_data = varargin_1->data;
  for (i = 0; i < N_tmp; i++) {
    for (i1 = 0; i1 < varargin_2; i1++) {
      varargin_1_data[i1 + varargin_1->size[0] * i] = b_m_data[i + u0 * i1];
    }
  }
  n = b_m->size[0];
  b_m->size[0] = m->size[0];
  emxEnsureCapacity_real_T(b_m, n);
  b_m_data = b_m->data;
  for (i = 0; i < n_tmp; i++) {
    b_m_data[i] = m_data[i + m->size[0] * 3];
  }
  emxInit_real_T(&b_varargin_2, 2);
  n = b_varargin_2->size[0] * b_varargin_2->size[1];
  b_varargin_2->size[0] = varargin_2;
  b_varargin_2->size[1] = N_tmp;
  emxEnsureCapacity_real_T(b_varargin_2, n);
  varargin_2_data = b_varargin_2->data;
  for (i = 0; i < N_tmp; i++) {
    for (i1 = 0; i1 < varargin_2; i1++) {
      varargin_2_data[i1 + b_varargin_2->size[0] * i] =
          b_m_data[i + N_tmp * i1];
    }
  }
  n = b_m->size[0];
  b_m->size[0] = m->size[0];
  emxEnsureCapacity_real_T(b_m, n);
  b_m_data = b_m->data;
  for (i = 0; i < n_tmp; i++) {
    b_m_data[i] = m_data[i + m->size[0] * 4];
  }
  emxFree_real_T(&m);
  emxInit_real_T(&varargin_3, 2);
  n = varargin_3->size[0] * varargin_3->size[1];
  varargin_3->size[0] = varargin_2;
  varargin_3->size[1] = N_tmp;
  emxEnsureCapacity_real_T(varargin_3, n);
  varargin_3_data = varargin_3->data;
  for (i = 0; i < N_tmp; i++) {
    for (i1 = 0; i1 < varargin_2; i1++) {
      varargin_3_data[i1 + varargin_3->size[0] * i] = b_m_data[i + N_tmp * i1];
    }
  }
  emxFree_real_T(&b_m);
  b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
  if (b) {
    u0 = (int)H;
  } else {
    u0 = varargin_2;
    if (b_varargin_2->size[0] > (int)H) {
      u0 = b_varargin_2->size[0];
    }
    if (varargin_3->size[0] > u0) {
      u0 = varargin_2;
    }
  }
  if ((varargin_1->size[0] != u0) &&
      ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_varargin_2->size[0] != u0) &&
      ((b_varargin_2->size[0] != 0) && (b_varargin_2->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((varargin_3->size[0] != u0) &&
      ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (u0 == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = (signed char)varargin_1->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || b) {
    b_input_sizes_idx_1 = (signed char)b_varargin_2->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || b) {
    sizes_idx_1 = (signed char)varargin_3->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  n = B->size[0] * B->size[1];
  B->size[0] = u0;
  B->size[1] = (input_sizes_idx_1 + b_input_sizes_idx_1) + sizes_idx_1;
  emxEnsureCapacity_real_T(B, n);
  m_data = B->data;
  n = input_sizes_idx_1;
  for (i = 0; i < n; i++) {
    for (i1 = 0; i1 < u0; i1++) {
      m_data[i1 + B->size[0] * i] = varargin_1_data[i1 + u0 * i];
    }
  }
  emxFree_real_T(&varargin_1);
  n = b_input_sizes_idx_1;
  for (i = 0; i < n; i++) {
    for (i1 = 0; i1 < u0; i1++) {
      m_data[i1 + B->size[0] * (i + input_sizes_idx_1)] =
          varargin_2_data[i1 + u0 * i];
    }
  }
  emxFree_real_T(&b_varargin_2);
  n = sizes_idx_1;
  for (i = 0; i < n; i++) {
    for (i1 = 0; i1 < u0; i1++) {
      m_data[i1 +
             B->size[0] * ((i + input_sizes_idx_1) + b_input_sizes_idx_1)] =
          varargin_3_data[i1 + u0 * i];
    }
  }
  emxFree_real_T(&varargin_3);
}

void blp_regimes_entry(const emxArray_real_T *endog,
                       const emxArray_real_T *shock, const emxArray_real_T *tv,
                       const emxArray_real_T *bx,
                       const double sign_restr_data[],
                       const int sign_restr_size[1], const double settings[24],
                       const emxArray_real_T *dummies,
                       const double dummy_eq_data[], const int dummy_eq_size[2],
                       emxArray_real_T *R, emxArray_real_T *W, double G_data[],
                       int G_size[2], double S[18])
{
  static d_struct_T b_expl_temp;
  emxArray_boolean_T c_sign_restr_data;
  emxArray_real_T *varargin_13;
  emxArray_real_T *varargin_14;
  emxArray_real_T *varargin_15;
  j_struct_T expl_temp;
  const double *bx_data;
  const double *dummies_data;
  double cpct_data;
  double cval_data;
  double level_data;
  double level_pct_data;
  double opts_lambda_impact;
  double opts_peak;
  double *R_data;
  double *W_data;
  double *varargin_14_data;
  double *varargin_15_data;
  int b_input_sizes_idx_1;
  int b_sign_restr_size;
  int c_input_sizes_idx_1;
  int d_input_sizes_idx_1;
  int e_input_sizes_idx_1;
  int f_input_sizes_idx_1;
  int i;
  int i1;
  int i10;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int i7;
  int i8;
  int i9;
  int input_sizes_idx_1;
  int level_pct_size_idx_0;
  int opts_sign_lag;
  int result;
  signed char g_input_sizes_idx_1;
  signed char h_input_sizes_idx_1;
  signed char i_input_sizes_idx_1;
  signed char j_input_sizes_idx_1;
  signed char k_input_sizes_idx_1;
  signed char l_input_sizes_idx_1;
  signed char m_input_sizes_idx_1;
  signed char n_input_sizes_idx_1;
  signed char sizes_idx_1;
  bool b_sign_restr_data[5];
  bool b;
  bool empty_non_axis_sizes;
  bool opts_estimate_threshold;
  if (!isInitialized_blp_webtool_entry) {
    blp_webtool_entry_initialize();
  }
  dummies_data = dummies->data;
  bx_data = bx->data;
  /* BLP_REGIMES_ENTRY  MATLAB Coder entry point for the state-dependent model.
   */
  /*  */
  /*    [R, W, G, S] = BLP_REGIMES_ENTRY(endog, shock, tv, bx, sign_restr,
   * settings, dummies, dummy_eq) */
  /*  */
  /*    Turns the web tool's numeric settings into options for */
  /*    blp_regimes_estimate.m (in ../matlab) and packs its */
  /*    results into matrices. Settings the web tool doesn't expose take their
   */
  /*    defaults in blp_defaults.m (model 'regimes'). */
  /*  */
  /*    Inputs */
  /*      endog      T x N   response variables (N <= 5); column 1 is the
   * proxied */
  /*                         variable when proxy_first = 1 */
  /*      shock      T x 1   shock series */
  /*      tv         T x 1   transition variable, in its original units */
  /*      bx         T x nbx block exogenous controls (0 <= nbx <= 5) */
  /*      sign_restr N x 1   impact sign restriction per response (+1, -1, 0) */
  /*      settings   1 x 24  see the SETTINGS table below */
  /*      dummies    T x d   one impulse dummy per outlier date (0 <= d <= 12)
   */
  /*      dummy_eq   N x d   1 where a dummy enters a response's equation, else
   * 0 */
  /*  */
  /*    Outputs */
  /*      R  (h_max+1) x (18*N + 3*N + 9*N) result blocks, see RESULT LAYOUT
   * below */
  /*      W  T x 2   weight on regime 0 over time: at the estimated (or fixed)
   */
  /*                 threshold, then at the starting/calibrated threshold */
  /*      G  n x 4   threshold grid (original units), posterior density, prior
   */
  /*                 density (both per original unit) and the grid's percentile
   */
  /*                 (0 to 1); n = 0 when the threshold is fixed */
  /*      S  1 x 18  [threshold, its percentile (0 to 1), posterior sd,
   * starting/ */
  /*                 calibrated threshold, posterior mass near the lower and the
   */
  /*                 upper end, piles up at an end (0/1), fewer than 10% of */
  /*                 observations in a regime (0/1), N, h_max, */
  /*                 estimate_threshold, sd of the transition variable, */
  /*                 avg_corrh, avg_corr1, avg_corr2, sc_orders(1:3)] (the last
   */
  /*                 six as in blp_webtool_entry.m) */
  /*  */
  /*    SETTINGS (index: name) */
  /*      1 p | 2 h_max | 3 monthly | 4 trend | 5 ps_ld | 6 leads | 7 normalize
   */
  /*      8 informative impact prior on the proxied variable | 9 seed | 10 N0 */
  /*      11 MM | 12 progress_every */
  /*      13 estimate_threshold | 14 threshold level: 0 default, 1 value, */
  /*      2 percentile | 15 level | 16 flat prior (1) or informative (0) */
  /*      17 prior centre: 0 default (the median), 1 value, 2 percentile */
  /*      18 centre | 19 logistic_gamma | 20 peak (negative = the default for */
  /*      the frequency) | 21 scc_lags | 22 lambda_smooth | 23 prior_only */
  /*      24 proxy_first */
  /*  */
  /*    RESULT LAYOUT (column blocks of R, in order). Blocks of width 2N hold,
   */
  /*    for each response, regime 0 (low transition variable) then regime 1. */
  /*      LP point, lower, upper at the starting/calibrated threshold   3 x 2N
   */
  /*      LP point, lower, upper at the estimated threshold             3 x 2N
   */
  /*      BLP mean, lower, upper                                        3 x 2N
   */
  /*      BLP regime 0 minus regime 1: mean, lower, upper               3 x N */
  /*      Serial correlation of the residuals at each of sc_orders: */
  /*      mean, lower, upper (95%)                                      9 x N */
  /*  Optional settings are empty when not set: variable-size, so
   * blp_regimes_estimate */
  /*  can test them with isempty (a fixed [] could not hold a value) */
  input_sizes_idx_1 = 0;
  level_pct_size_idx_0 = 0;
  b_input_sizes_idx_1 = 0;
  c_input_sizes_idx_1 = 0;
  if (settings[13] == 1.0) {
    input_sizes_idx_1 = 1;
    level_data = settings[14];
  } else if (settings[13] == 2.0) {
    level_pct_size_idx_0 = 1;
    level_pct_data = settings[14];
  }
  if (settings[16] == 1.0) {
    b_input_sizes_idx_1 = 1;
    cval_data = settings[17];
  } else if (settings[16] == 2.0) {
    c_input_sizes_idx_1 = 1;
    cpct_data = settings[17];
  }
  emxInitStruct_struct_T5(&expl_temp);
  expl_temp.threshold_prior.size[0] = 1;
  expl_temp.threshold_prior.size[1] = 11;
  for (i = 0; i < 11; i++) {
    expl_temp.threshold_prior.data[i] = cv2[i];
  }
  if (settings[15] != 0.0) {
    expl_temp.threshold_prior.size[0] = 1;
    expl_temp.threshold_prior.size[1] = 4;
    expl_temp.threshold_prior.data[0] = 'f';
    expl_temp.threshold_prior.data[1] = 'l';
    expl_temp.threshold_prior.data[2] = 'a';
    expl_temp.threshold_prior.data[3] = 't';
  }
  /*  long differences are Piger-Stockwell: ld and ps together */
  /*  the weak impact priors stay on without the informative one */
  if (settings[7] != 0.0) {
    opts_lambda_impact = 0.5;
    /*  the default in blp_defaults.m */
  } else {
    opts_lambda_impact = 15.0;
    /*  as weak as lambda_impact_others */
  }
  opts_estimate_threshold = (settings[12] != 0.0);
  /*  blp_regimes_estimate's own defaults, passed explicitly so their types are
   * fixed */
  /*  what an empty grid_spacing becomes with the collapsed sampler */
  /*  progress reaches the web tool via coder.ceval */
  if (settings[19] >= 0.0) {
    opts_peak = settings[19];
  } else if (settings[2] != 0.0) {
    opts_peak = 18.0;
    /*  the monthly default in blp_defaults.m */
  } else {
    opts_peak = 6.0;
    /*  the quarterly default in blp_defaults.m */
  }
  /*  none: T x 0, the same as the run script's 0 */
  d_input_sizes_idx_1 = sign_restr_size[0];
  b_sign_restr_size = sign_restr_size[0];
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    b_sign_restr_data[i] = (sign_restr_data[i] != 0.0);
  }
  c_sign_restr_data.data = &b_sign_restr_data[0];
  c_sign_restr_data.size = &b_sign_restr_size;
  c_sign_restr_data.allocatedSize = 5;
  c_sign_restr_data.numDimensions = 1;
  c_sign_restr_data.canFreeData = false;
  if (any(&c_sign_restr_data)) {
    opts_sign_lag = 0;
    /*  impact-only restrictions in the web tool */
  } else {
    opts_sign_lag = -1;
  }
  expl_temp.sign_lag = opts_sign_lag;
  expl_temp.sign_restrictions.size[0] = sign_restr_size[0];
  if (d_input_sizes_idx_1 - 1 >= 0) {
    memcpy(&expl_temp.sign_restrictions.data[0], &sign_restr_data[0],
           (unsigned int)d_input_sizes_idx_1 * sizeof(double));
  }
  opts_sign_lag = expl_temp.block_exogenous_controls->size[0] *
                  expl_temp.block_exogenous_controls->size[1];
  expl_temp.block_exogenous_controls->size[0] = bx->size[0];
  expl_temp.block_exogenous_controls->size[1] = bx->size[1];
  emxEnsureCapacity_real_T(expl_temp.block_exogenous_controls, opts_sign_lag);
  d_input_sizes_idx_1 = bx->size[0] * bx->size[1];
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    expl_temp.block_exogenous_controls->data[i] = bx_data[i];
  }
  expl_temp.dummy_equations.size[0] = dummy_eq_size[0];
  expl_temp.dummy_equations.size[1] = dummy_eq_size[1];
  opts_sign_lag = dummy_eq_size[0] * dummy_eq_size[1];
  if (opts_sign_lag - 1 >= 0) {
    memcpy(&expl_temp.dummy_equations.data[0], &dummy_eq_data[0],
           (unsigned int)opts_sign_lag * sizeof(double));
  }
  d_input_sizes_idx_1 = expl_temp.dummies->size[0] * expl_temp.dummies->size[1];
  expl_temp.dummies->size[0] = dummies->size[0];
  expl_temp.dummies->size[1] = dummies->size[1];
  emxEnsureCapacity_real_T(expl_temp.dummies, d_input_sizes_idx_1);
  opts_sign_lag = dummies->size[0] * dummies->size[1];
  for (i = 0; i < opts_sign_lag; i++) {
    expl_temp.dummies->data[i] = dummies_data[i];
  }
  expl_temp.peak = opts_peak;
  for (i = 0; i < 10; i++) {
    expl_temp.grid_spacing[i] = cv3[i];
  }
  expl_temp.threshold_trim = 10.0 * (double)(settings[15] != 0.0);
  expl_temp.logistic_gamma = settings[18];
  expl_temp.threshold_prior_center_pct.size[0] = c_input_sizes_idx_1;
  expl_temp.threshold_prior_center_pct.size[1] = 1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    expl_temp.threshold_prior_center_pct.data[0] = cpct_data;
  }
  expl_temp.threshold_prior_center_value.size[0] = b_input_sizes_idx_1;
  expl_temp.threshold_prior_center_value.size[1] = 1;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    expl_temp.threshold_prior_center_value.data[0] = cval_data;
  }
  expl_temp.threshold_level_pct.size[0] = level_pct_size_idx_0;
  expl_temp.threshold_level_pct.size[1] = 1;
  for (i = 0; i < level_pct_size_idx_0; i++) {
    expl_temp.threshold_level_pct.data[0] = level_pct_data;
  }
  expl_temp.threshold_level.size[0] = input_sizes_idx_1;
  expl_temp.threshold_level.size[1] = 1;
  for (i = 0; i < input_sizes_idx_1; i++) {
    expl_temp.threshold_level.data[0] = level_data;
  }
  expl_temp.estimate_threshold = opts_estimate_threshold;
  expl_temp.prior_only = (settings[22] != 0.0);
  expl_temp.lambda_smooth = settings[21];
  expl_temp.scc_lags = settings[20];
  expl_temp.print_every = settings[11];
  expl_temp.MM = settings[10];
  expl_temp.N0 = settings[9];
  expl_temp.seed = settings[8];
  expl_temp.lambda_impact = opts_lambda_impact;
  expl_temp.proxy_first = settings[23];
  expl_temp.normalize = settings[6];
  expl_temp.leads = settings[5];
  expl_temp.ps = settings[4];
  expl_temp.ld = settings[4];
  expl_temp.trend = settings[3];
  expl_temp.monthly = (settings[2] != 0.0);
  expl_temp.h_max = settings[1];
  expl_temp.p = settings[0];
  emxInitStruct_struct_T6(&b_expl_temp);
  blp_regimes_estimate(endog, shock, tv, &expl_temp, &b_expl_temp);
  emxFreeStruct_struct_T5(&expl_temp);
  emxInit_real_T(&varargin_13, 2);
  sc_bands(b_expl_temp.corrmm, endog->size[1], settings[1] + 1.0, varargin_13);
  W_data = varargin_13->data;
  emxInit_real_T(&varargin_14, 2);
  sc_bands(b_expl_temp.corr2mm, endog->size[1], settings[1] + 1.0, varargin_14);
  varargin_14_data = varargin_14->data;
  emxInit_real_T(&varargin_15, 2);
  sc_bands(b_expl_temp.corr5mm, endog->size[1], settings[1] + 1.0, varargin_15);
  varargin_15_data = varargin_15->data;
  b = ((b_expl_temp.irfs->size[0] != 0) && (b_expl_temp.irfs->size[1] != 0));
  if (b) {
    result = b_expl_temp.irfs->size[0];
  } else if ((b_expl_temp.irfs_lower->size[0] != 0) &&
             (b_expl_temp.irfs_lower->size[1] != 0)) {
    result = b_expl_temp.irfs_lower->size[0];
  } else if ((b_expl_temp.irfs_upper->size[0] != 0) &&
             (b_expl_temp.irfs_upper->size[1] != 0)) {
    result = b_expl_temp.irfs_upper->size[0];
  } else if ((b_expl_temp.irfs_bayes_threshold->size[0] != 0) &&
             (b_expl_temp.irfs_bayes_threshold->size[1] != 0)) {
    result = b_expl_temp.irfs_bayes_threshold->size[0];
  } else if ((b_expl_temp.irfs_bayes_threshold_lower->size[0] != 0) &&
             (b_expl_temp.irfs_bayes_threshold_lower->size[1] != 0)) {
    result = b_expl_temp.irfs_bayes_threshold_lower->size[0];
  } else if ((b_expl_temp.irfs_bayes_threshold_upper->size[0] != 0) &&
             (b_expl_temp.irfs_bayes_threshold_upper->size[1] != 0)) {
    result = b_expl_temp.irfs_bayes_threshold_upper->size[0];
  } else if ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs->size[0];
  } else if ((b_expl_temp.Bayes_irfs_lower->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs_lower->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs_lower->size[0];
  } else if ((b_expl_temp.Bayes_irfs_upper->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs_upper->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs_upper->size[0];
  } else if ((b_expl_temp.irfs_diff_regimes->size[0] != 0) &&
             (b_expl_temp.irfs_diff_regimes->size[1] != 0)) {
    result = b_expl_temp.irfs_diff_regimes->size[0];
  } else if ((b_expl_temp.irfs_diff_regimes_lower->size[0] != 0) &&
             (b_expl_temp.irfs_diff_regimes_lower->size[1] != 0)) {
    result = b_expl_temp.irfs_diff_regimes_lower->size[0];
  } else if ((b_expl_temp.irfs_diff_regimes_upper->size[0] != 0) &&
             (b_expl_temp.irfs_diff_regimes_upper->size[1] != 0)) {
    result = b_expl_temp.irfs_diff_regimes_upper->size[0];
  } else if ((varargin_13->size[0] != 0) && (varargin_13->size[1] != 0)) {
    result = varargin_13->size[0];
  } else if ((varargin_14->size[0] != 0) && (varargin_14->size[1] != 0)) {
    result = varargin_14->size[0];
  } else if ((varargin_15->size[0] != 0) && (varargin_15->size[1] != 0)) {
    result = varargin_15->size[0];
  } else {
    result = b_expl_temp.irfs->size[0];
    if (b_expl_temp.irfs_lower->size[0] > b_expl_temp.irfs->size[0]) {
      result = b_expl_temp.irfs_lower->size[0];
    }
    if (b_expl_temp.irfs_upper->size[0] > result) {
      result = b_expl_temp.irfs_upper->size[0];
    }
    if (b_expl_temp.irfs_bayes_threshold->size[0] > result) {
      result = b_expl_temp.irfs_bayes_threshold->size[0];
    }
    if (b_expl_temp.irfs_bayes_threshold_lower->size[0] > result) {
      result = b_expl_temp.irfs_bayes_threshold_lower->size[0];
    }
    if (b_expl_temp.irfs_bayes_threshold_upper->size[0] > result) {
      result = b_expl_temp.irfs_bayes_threshold_upper->size[0];
    }
    if (b_expl_temp.Bayes_irfs->size[0] > result) {
      result = b_expl_temp.Bayes_irfs->size[0];
    }
    if (b_expl_temp.Bayes_irfs_lower->size[0] > result) {
      result = b_expl_temp.Bayes_irfs_lower->size[0];
    }
    if (b_expl_temp.Bayes_irfs_upper->size[0] > result) {
      result = b_expl_temp.Bayes_irfs_upper->size[0];
    }
    if (b_expl_temp.irfs_diff_regimes->size[0] > result) {
      result = b_expl_temp.irfs_diff_regimes->size[0];
    }
    if (b_expl_temp.irfs_diff_regimes_lower->size[0] > result) {
      result = b_expl_temp.irfs_diff_regimes_lower->size[0];
    }
    if (b_expl_temp.irfs_diff_regimes_upper->size[0] > result) {
      result = b_expl_temp.irfs_diff_regimes_upper->size[0];
    }
    if (varargin_13->size[0] > result) {
      result = varargin_13->size[0];
    }
    if (varargin_14->size[0] > result) {
      result = varargin_14->size[0];
    }
    if (varargin_15->size[0] > result) {
      result = varargin_15->size[0];
    }
  }
  if ((b_expl_temp.irfs->size[0] != result) &&
      ((b_expl_temp.irfs->size[0] != 0) && (b_expl_temp.irfs->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_lower->size[0] != result) &&
      ((b_expl_temp.irfs_lower->size[0] != 0) &&
       (b_expl_temp.irfs_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_upper->size[0] != result) &&
      ((b_expl_temp.irfs_upper->size[0] != 0) &&
       (b_expl_temp.irfs_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_bayes_threshold->size[0] != result) &&
      ((b_expl_temp.irfs_bayes_threshold->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_bayes_threshold_lower->size[0] != result) &&
      ((b_expl_temp.irfs_bayes_threshold_lower->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_bayes_threshold_upper->size[0] != result) &&
      ((b_expl_temp.irfs_bayes_threshold_upper->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.Bayes_irfs->size[0] != result) &&
      ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
       (b_expl_temp.Bayes_irfs->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.Bayes_irfs_lower->size[0] != result) &&
      ((b_expl_temp.Bayes_irfs_lower->size[0] != 0) &&
       (b_expl_temp.Bayes_irfs_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.Bayes_irfs_upper->size[0] != result) &&
      ((b_expl_temp.Bayes_irfs_upper->size[0] != 0) &&
       (b_expl_temp.Bayes_irfs_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_diff_regimes->size[0] != result) &&
      ((b_expl_temp.irfs_diff_regimes->size[0] != 0) &&
       (b_expl_temp.irfs_diff_regimes->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_diff_regimes_lower->size[0] != result) &&
      ((b_expl_temp.irfs_diff_regimes_lower->size[0] != 0) &&
       (b_expl_temp.irfs_diff_regimes_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfs_diff_regimes_upper->size[0] != result) &&
      ((b_expl_temp.irfs_diff_regimes_upper->size[0] != 0) &&
       (b_expl_temp.irfs_diff_regimes_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((varargin_13->size[0] != result) &&
      ((varargin_13->size[0] != 0) && (varargin_13->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((varargin_14->size[0] != result) &&
      ((varargin_14->size[0] != 0) && (varargin_14->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((varargin_15->size[0] != result) &&
      ((varargin_15->size[0] != 0) && (varargin_15->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || b) {
    d_input_sizes_idx_1 = b_expl_temp.irfs->size[1];
  } else {
    d_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfs_lower->size[0] != 0) &&
                               (b_expl_temp.irfs_lower->size[1] != 0))) {
    c_input_sizes_idx_1 = b_expl_temp.irfs_lower->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfs_upper->size[0] != 0) &&
                               (b_expl_temp.irfs_upper->size[1] != 0))) {
    b_input_sizes_idx_1 = b_expl_temp.irfs_upper->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_expl_temp.irfs_bayes_threshold->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold->size[1] != 0))) {
    input_sizes_idx_1 = b_expl_temp.irfs_bayes_threshold->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_expl_temp.irfs_bayes_threshold_lower->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold_lower->size[1] != 0))) {
    e_input_sizes_idx_1 = b_expl_temp.irfs_bayes_threshold_lower->size[1];
  } else {
    e_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_expl_temp.irfs_bayes_threshold_upper->size[0] != 0) &&
       (b_expl_temp.irfs_bayes_threshold_upper->size[1] != 0))) {
    f_input_sizes_idx_1 = b_expl_temp.irfs_bayes_threshold_upper->size[1];
  } else {
    f_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs->size[1] != 0))) {
    g_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs->size[1];
  } else {
    g_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs_lower->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs_lower->size[1] != 0))) {
    h_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_lower->size[1];
  } else {
    h_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs_upper->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs_upper->size[1] != 0))) {
    i_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_upper->size[1];
  } else {
    i_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfs_diff_regimes->size[0] != 0) &&
                               (b_expl_temp.irfs_diff_regimes->size[1] != 0))) {
    j_input_sizes_idx_1 = (signed char)b_expl_temp.irfs_diff_regimes->size[1];
  } else {
    j_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_expl_temp.irfs_diff_regimes_lower->size[0] != 0) &&
       (b_expl_temp.irfs_diff_regimes_lower->size[1] != 0))) {
    k_input_sizes_idx_1 =
        (signed char)b_expl_temp.irfs_diff_regimes_lower->size[1];
  } else {
    k_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_expl_temp.irfs_diff_regimes_upper->size[0] != 0) &&
       (b_expl_temp.irfs_diff_regimes_upper->size[1] != 0))) {
    l_input_sizes_idx_1 =
        (signed char)b_expl_temp.irfs_diff_regimes_upper->size[1];
  } else {
    l_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((varargin_13->size[0] != 0) && (varargin_13->size[1] != 0))) {
    m_input_sizes_idx_1 = (signed char)varargin_13->size[1];
  } else {
    m_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((varargin_14->size[0] != 0) && (varargin_14->size[1] != 0))) {
    n_input_sizes_idx_1 = (signed char)varargin_14->size[1];
  } else {
    n_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((varargin_15->size[0] != 0) && (varargin_15->size[1] != 0))) {
    sizes_idx_1 = (signed char)varargin_15->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  opts_sign_lag = R->size[0] * R->size[1];
  R->size[0] = result;
  level_pct_size_idx_0 = d_input_sizes_idx_1 + c_input_sizes_idx_1;
  i1 = level_pct_size_idx_0 + b_input_sizes_idx_1;
  i2 = i1 + input_sizes_idx_1;
  i3 = i2 + e_input_sizes_idx_1;
  i4 = i3 + f_input_sizes_idx_1;
  i5 = i4 + g_input_sizes_idx_1;
  i6 = i5 + h_input_sizes_idx_1;
  i7 = i6 + i_input_sizes_idx_1;
  i8 = i7 + j_input_sizes_idx_1;
  i9 = i8 + k_input_sizes_idx_1;
  R->size[1] = (((i9 + l_input_sizes_idx_1) + m_input_sizes_idx_1) +
                n_input_sizes_idx_1) +
               sizes_idx_1;
  emxEnsureCapacity_real_T(R, opts_sign_lag);
  R_data = R->data;
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * i] = b_expl_temp.irfs->data[i10 + result * i];
    }
  }
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * (i + d_input_sizes_idx_1)] =
          b_expl_temp.irfs_lower->data[i10 + result * i];
    }
  }
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 +
             R->size[0] * ((i + d_input_sizes_idx_1) + c_input_sizes_idx_1)] =
          b_expl_temp.irfs_upper->data[i10 + result * i];
    }
  }
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 +
             R->size[0] * (((i + d_input_sizes_idx_1) + c_input_sizes_idx_1) +
                           b_input_sizes_idx_1)] =
          b_expl_temp.irfs_bayes_threshold->data[i10 + result * i];
    }
  }
  for (i = 0; i < e_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 +
             R->size[0] * ((((i + d_input_sizes_idx_1) + c_input_sizes_idx_1) +
                            b_input_sizes_idx_1) +
                           input_sizes_idx_1)] =
          b_expl_temp.irfs_bayes_threshold_lower->data[i10 + result * i];
    }
  }
  for (i = 0; i < f_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 +
             R->size[0] * ((((i + level_pct_size_idx_0) + b_input_sizes_idx_1) +
                            input_sizes_idx_1) +
                           e_input_sizes_idx_1)] =
          b_expl_temp.irfs_bayes_threshold_upper->data[i10 + result * i];
    }
  }
  opts_sign_lag = g_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] *
                       ((((i + i1) + input_sizes_idx_1) + e_input_sizes_idx_1) +
                        f_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs->data[i10 + result * i];
    }
  }
  opts_sign_lag = h_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i2) + e_input_sizes_idx_1) +
                                  f_input_sizes_idx_1) +
                                 g_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs_lower->data[i10 + result * i];
    }
  }
  opts_sign_lag = i_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i3) + f_input_sizes_idx_1) +
                                  g_input_sizes_idx_1) +
                                 h_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs_upper->data[i10 + result * i];
    }
  }
  opts_sign_lag = j_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i4) + g_input_sizes_idx_1) +
                                  h_input_sizes_idx_1) +
                                 i_input_sizes_idx_1)] =
          b_expl_temp.irfs_diff_regimes->data[i10 + result * i];
    }
  }
  opts_sign_lag = k_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i5) + h_input_sizes_idx_1) +
                                  i_input_sizes_idx_1) +
                                 j_input_sizes_idx_1)] =
          b_expl_temp.irfs_diff_regimes_lower->data[i10 + result * i];
    }
  }
  opts_sign_lag = l_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i6) + i_input_sizes_idx_1) +
                                  j_input_sizes_idx_1) +
                                 k_input_sizes_idx_1)] =
          b_expl_temp.irfs_diff_regimes_upper->data[i10 + result * i];
    }
  }
  opts_sign_lag = m_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i7) + j_input_sizes_idx_1) +
                                  k_input_sizes_idx_1) +
                                 l_input_sizes_idx_1)] =
          W_data[i10 + result * i];
    }
  }
  emxFree_real_T(&varargin_13);
  opts_sign_lag = n_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i8) + k_input_sizes_idx_1) +
                                  l_input_sizes_idx_1) +
                                 m_input_sizes_idx_1)] =
          varargin_14_data[i10 + result * i];
    }
  }
  emxFree_real_T(&varargin_14);
  d_input_sizes_idx_1 = sizes_idx_1;
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    for (i10 = 0; i10 < result; i10++) {
      R_data[i10 + R->size[0] * ((((i + i9) + l_input_sizes_idx_1) +
                                  m_input_sizes_idx_1) +
                                 n_input_sizes_idx_1)] =
          varargin_15_data[i10 + result * i];
    }
  }
  emxFree_real_T(&varargin_15);
  if (b_expl_temp.regime_weights->size[0] !=
      b_expl_temp.regime_weights_bayes->size[0]) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  d_input_sizes_idx_1 = b_expl_temp.regime_weights_bayes->size[0];
  opts_sign_lag = W->size[0] * W->size[1];
  W->size[0] = b_expl_temp.regime_weights_bayes->size[0];
  W->size[1] = 2;
  emxEnsureCapacity_real_T(W, opts_sign_lag);
  W_data = W->data;
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    W_data[i] = b_expl_temp.regime_weights_bayes->data[i];
  }
  opts_sign_lag = b_expl_temp.regime_weights->size[0];
  for (i = 0; i < opts_sign_lag; i++) {
    W_data[i + W->size[0]] = b_expl_temp.regime_weights->data[i];
  }
  if (b_expl_temp.threshold_post_density.size[0] !=
      b_expl_temp.threshold_grid.size[0]) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if (b_expl_temp.threshold_prior_density.size[0] !=
      b_expl_temp.threshold_grid.size[0]) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if (b_expl_temp.threshold_grid_p.size[0] !=
      b_expl_temp.threshold_grid.size[0]) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  opts_sign_lag = b_expl_temp.threshold_grid.size[0];
  G_size[0] = b_expl_temp.threshold_grid.size[0];
  G_size[1] = 4;
  if (opts_sign_lag - 1 >= 0) {
    memcpy(&G_data[0], &b_expl_temp.threshold_grid.data[0],
           (unsigned int)opts_sign_lag * sizeof(double));
  }
  opts_sign_lag = b_expl_temp.threshold_post_density.size[0];
  for (i = 0; i < opts_sign_lag; i++) {
    G_data[i + G_size[0]] = b_expl_temp.threshold_post_density.data[i];
  }
  opts_sign_lag = b_expl_temp.threshold_prior_density.size[0];
  for (i = 0; i < opts_sign_lag; i++) {
    G_data[i + G_size[0] * 2] = b_expl_temp.threshold_prior_density.data[i];
  }
  opts_sign_lag = b_expl_temp.threshold_grid_p.size[0];
  for (i = 0; i < opts_sign_lag; i++) {
    G_data[i + G_size[0] * 3] = b_expl_temp.threshold_grid_p.data[i];
  }
  S[0] = b_expl_temp.threshold_original_units;
  S[1] = b_expl_temp.threshold_prctile;
  S[2] = b_expl_temp.threshold_sd_original;
  S[3] = b_expl_temp.threshold_level_fixed_original;
  S[4] = b_expl_temp.threshold_bound_mass[0];
  S[5] = b_expl_temp.threshold_bound_mass[1];
  S[6] = b_expl_temp.threshold_at_bound;
  S[7] = b_expl_temp.threshold_few_obs;
  S[8] = endog->size[1];
  S[9] = settings[1];
  S[10] = opts_estimate_threshold;
  S[11] = b_expl_temp.sigma_indicator;
  S[12] = b_expl_temp.avg_corrhmm;
  S[13] = b_expl_temp.avg_corrmm;
  S[14] = b_expl_temp.avg_corr2mm;
  S[15] = b_expl_temp.sc_orders[0];
  S[16] = b_expl_temp.sc_orders[1];
  S[17] = b_expl_temp.sc_orders[2];
  emxFreeStruct_struct_T6(&b_expl_temp);
}

/* End of code generation (blp_regimes_entry.c) */
