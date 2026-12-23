/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry.c
 *
 * Code generation for function 'blp_webtool_entry'
 *
 */

/* Include files */
#include "blp_webtool_entry.h"
#include "any.h"
#include "blp_estimate.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_initialize.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void blp_webtool_entry(const emxArray_real_T *endog,
                       const emxArray_real_T *shock, const emxArray_real_T *bx,
                       const double sign_restr_data[],
                       const int sign_restr_size[1], const double settings[20],
                       const emxArray_real_T *dummies,
                       const double dummy_eq_data[], const int dummy_eq_size[2],
                       emxArray_real_T *R, double S[10])
{
  static rtDoubleCheckInfo g_emlrtDCI = {
      108,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      108,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  e_struct_T expl_temp;
  emxArray_boolean_T c_sign_restr_data;
  emxArray_real_T *compare;
  g_struct_T b_expl_temp;
  const double *bx_data;
  const double *dummies_data;
  double opts_lambda_impact;
  double opts_peak;
  double *R_data;
  double *compare_data;
  int b_sign_restr_size;
  int d_input_sizes_idx_1;
  int i;
  int i1;
  int i10;
  int i11;
  int i12;
  int i13;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int i7;
  int i8;
  int i9;
  int input_sizes_idx_1;
  int opts_sign_lag;
  int result;
  int shape_prior;
  signed char b_input_sizes_idx_1;
  signed char b_sizes_idx_1;
  signed char c_input_sizes_idx_1;
  signed char e_input_sizes_idx_1;
  signed char f_input_sizes_idx_1;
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
  if (!isInitialized_blp_webtool_entry) {
    blp_webtool_entry_initialize();
  }
  dummies_data = dummies->data;
  bx_data = bx->data;
  /* BLP_WEBTOOL_ENTRY  MATLAB Coder entry point for the BLP web tool. */
  /*  */
  /*    [R, S] = BLP_WEBTOOL_ENTRY(endog, shock, bx, sign_restr, settings,
   * dummies, dummy_eq) */
  /*  */
  /*    Turns the web tool's numeric settings into options for blp_estimate.m */
  /*    (in ../matlab, the single source of truth for the */
  /*    econometrics) and packs its results into one matrix. Settings the web */
  /*    tool doesn't expose take their defaults in blp_defaults.m. */
  /*  */
  /*    Inputs */
  /*      endog      T x N   response variables (N <= 5); column 1 is the
   * proxied */
  /*                         variable when proxy_first = 1 */
  /*      shock      T x 1   shock / proxy series */
  /*      bx         T x nbx block exogenous controls (0 <= nbx <= 5) */
  /*      sign_restr N x 1   impact sign restriction per response (+1, -1, 0) */
  /*      settings   1 x 20  see the SETTINGS table below */
  /*      dummies    T x d   one impulse dummy per outlier date (0 <= d <= 12)
   */
  /*      dummy_eq   N x d   1 where a dummy enters a response's equation, else
   * 0 */
  /*  */
  /*    Outputs */
  /*      R  (h_max+1) x (7*l*N + 12*N) result blocks, see RESULT LAYOUT below
   */
  /*      S  1 x 10 [avg_corrh avg_corr1 avg_corr2 l k N h_max sc_orders(1:3)]
   */
  /*         avg_corr2 is the average of order sc_orders(2); sc_orders are the
   */
  /*         orders of the three serial correlation blocks of R: [1, L+1, L+4]
   */
  /*         for L = min(scc_lags, h_max) lagged previous-horizon disturbances
   */
  /*  */
  /*    SETTINGS (index: name) */
  /*      1 p | 2 h_max | 3 monthly | 4 proxy_first | 5 trend | 6 ps_ld */
  /*      7 leads | 8 sign_asymmetry | 9 normalize | 10 iv */
  /*      11 shape prior (1) or uninformative (0: opts.uninformative, which also
   */
  /*      drops the impact priors, sign restrictions and first-stage prior) */
  /*      12 informative impact prior on the proxied variable | 13 prior_only */
  /*      14 seed | 15 N0 | 16 MM */
  /*      17 progress_every | 18 peak (shape-prior peak horizon; negative = */
  /*      the default for the frequency: 6 quarters or 18 months) | 19 scc_lags
   */
  /*      (number of lagged previous-horizon disturbances, K in the paper) */
  /*      20 lambda_smooth (shape-prior flexibility hyperparameter) */
  /*  */
  /*    RESULT LAYOUT (column blocks of R, in order; w = l*N) */
  /*      LP point, LP lower, LP upper                       3 blocks of width w
   */
  /*      BLP mean, BLP median, BLP lower, BLP upper         4 blocks of width w
   */
  /*      SC mean/lower/upper for each order in sc_orders    9 blocks of width N
   */
  /*                                   (NaN where undefined: LP-IV, proxied */
  /*                                   variable, horizon 0) */
  /*      Compare (positive vs negative shock) mean/lo/up    3 blocks of width N
   */
  /*                                                       (zeros unless l = 2)
   */
  /*  the web tool's long differences are Piger-Stockwell: */
  /*  ld and ps together */
  shape_prior = (settings[10] != 0.0);
  /*  the weak impact priors stay on without the informative one */
  if (settings[11] != 0.0) {
    opts_lambda_impact = 0.5;
    /*  the default in blp_defaults.m */
  } else {
    opts_lambda_impact = 15.0;
    /*  as weak as lambda_impact_others */
  }
  /*  the first-stage prior follows the informative impact prior */
  /*  progress reaches the web tool via coder.ceval */
  /*  (Fields are only written here, never read: MATLAB Coder fixes a struct's
   */
  /*  fields once one is read) */
  if (settings[17] >= 0.0) {
    opts_peak = settings[17];
    /*  user-chosen peak horizon */
  } else if (settings[2] != 0.0) {
    opts_peak = 18.0;
    /*  the monthly default in blp_defaults.m */
  } else {
    opts_peak = 6.0;
    /*  the quarterly default in blp_defaults.m */
  }
  /*  No controls arrive as a T x 0 matrix: the code's `~isequal(bx, 0)` test */
  /*  then adds zero columns, the same as the run script's `= 0`. */
  input_sizes_idx_1 = sign_restr_size[0];
  b_sign_restr_size = sign_restr_size[0];
  for (i = 0; i < input_sizes_idx_1; i++) {
    b_sign_restr_data[i] = (sign_restr_data[i] != 0.0);
  }
  c_sign_restr_data.data = &b_sign_restr_data[0];
  c_sign_restr_data.size = &b_sign_restr_size;
  c_sign_restr_data.allocatedSize = 5;
  c_sign_restr_data.numDimensions = 1;
  c_sign_restr_data.canFreeData = false;
  if (any(&c_sign_restr_data) && (shape_prior != 0)) {
    opts_sign_lag = 0;
    /*  impact-only restrictions in the web tool */
  } else {
    opts_sign_lag = -1;
  }
  emxInitStruct_struct_T(&expl_temp);
  expl_temp.sign_lag = opts_sign_lag;
  expl_temp.sign_restrictions.size[0] = sign_restr_size[0];
  if (input_sizes_idx_1 - 1 >= 0) {
    memcpy(&expl_temp.sign_restrictions.data[0], &sign_restr_data[0],
           (unsigned int)input_sizes_idx_1 * sizeof(double));
  }
  opts_sign_lag = expl_temp.block_exogenous_controls->size[0] *
                  expl_temp.block_exogenous_controls->size[1];
  expl_temp.block_exogenous_controls->size[0] = bx->size[0];
  expl_temp.block_exogenous_controls->size[1] = bx->size[1];
  emxEnsureCapacity_real_T(expl_temp.block_exogenous_controls, opts_sign_lag);
  input_sizes_idx_1 = bx->size[0] * bx->size[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    expl_temp.block_exogenous_controls->data[i] = bx_data[i];
  }
  expl_temp.dummy_equations.size[0] = dummy_eq_size[0];
  expl_temp.dummy_equations.size[1] = dummy_eq_size[1];
  opts_sign_lag = dummy_eq_size[0] * dummy_eq_size[1];
  if (opts_sign_lag - 1 >= 0) {
    memcpy(&expl_temp.dummy_equations.data[0], &dummy_eq_data[0],
           (unsigned int)opts_sign_lag * sizeof(double));
  }
  opts_sign_lag = expl_temp.dummies->size[0] * expl_temp.dummies->size[1];
  expl_temp.dummies->size[0] = dummies->size[0];
  expl_temp.dummies->size[1] = dummies->size[1];
  emxEnsureCapacity_real_T(expl_temp.dummies, opts_sign_lag);
  opts_sign_lag = dummies->size[0] * dummies->size[1];
  for (i = 0; i < opts_sign_lag; i++) {
    expl_temp.dummies->data[i] = dummies_data[i];
  }
  expl_temp.peak = opts_peak;
  expl_temp.lambda_smooth = settings[19];
  expl_temp.scc_lags = settings[18];
  expl_temp.print_every = settings[16];
  expl_temp.MM = settings[15];
  expl_temp.N0 = settings[14];
  expl_temp.seed = settings[13];
  expl_temp.prior_only = (settings[12] != 0.0);
  expl_temp.prior_iv = (double)shape_prior * settings[11];
  expl_temp.lambda_impact = opts_lambda_impact;
  expl_temp.impact_prior = shape_prior;
  expl_temp.smoothing = shape_prior;
  expl_temp.uninformative = 1.0 - (double)shape_prior;
  expl_temp.iv = settings[9];
  expl_temp.normalize = settings[8];
  expl_temp.sign_asymmetry = (settings[7] != 0.0);
  expl_temp.leads = settings[6];
  expl_temp.ps = settings[5];
  expl_temp.ld = settings[5];
  expl_temp.trend = settings[4];
  expl_temp.proxy_first = settings[3];
  expl_temp.monthly = (settings[2] != 0.0);
  expl_temp.h_max = settings[1];
  expl_temp.p = settings[0];
  emxInitStruct_struct_T1(&b_expl_temp);
  blp_estimate(endog, shock, &expl_temp, &b_expl_temp);
  emxFreeStruct_struct_T(&expl_temp);
  if (!(settings[1] + 1.0 >= 0.0)) {
    rtNonNegativeError(settings[1] + 1.0, &g_emlrtDCI);
  }
  if (settings[1] + 1.0 != (int)floor(settings[1] + 1.0)) {
    rtIntegerError(settings[1] + 1.0, &h_emlrtDCI);
  }
  emxInit_real_T(&compare, 2);
  opts_sign_lag = compare->size[0] * compare->size[1];
  compare->size[0] = (int)(settings[1] + 1.0);
  input_sizes_idx_1 = 3 * endog->size[1];
  compare->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(compare, opts_sign_lag);
  compare_data = compare->data;
  opts_sign_lag = (int)(settings[1] + 1.0) * input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    compare_data[i] = 0.0;
  }
  /*  positive vs negative shock (l = 2 only) */
  if (b_expl_temp.l == 2.0) {
    b = ((b_expl_temp.Bayes_irfs_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_compare->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = b_expl_temp.Bayes_irfs_compare->size[0];
    } else if ((b_expl_temp.Bayes_irfs_lower_compare->size[0] != 0) &&
               (b_expl_temp.Bayes_irfs_lower_compare->size[1] != 0)) {
      input_sizes_idx_1 = b_expl_temp.Bayes_irfs_lower_compare->size[0];
    } else if ((b_expl_temp.Bayes_irfs_upper_compare->size[0] != 0) &&
               (b_expl_temp.Bayes_irfs_upper_compare->size[1] != 0)) {
      input_sizes_idx_1 = b_expl_temp.Bayes_irfs_upper_compare->size[0];
    } else {
      input_sizes_idx_1 = b_expl_temp.Bayes_irfs_compare->size[0];
      if (b_expl_temp.Bayes_irfs_lower_compare->size[0] >
          b_expl_temp.Bayes_irfs_compare->size[0]) {
        input_sizes_idx_1 = b_expl_temp.Bayes_irfs_lower_compare->size[0];
      }
      if (b_expl_temp.Bayes_irfs_upper_compare->size[0] > input_sizes_idx_1) {
        input_sizes_idx_1 = b_expl_temp.Bayes_irfs_upper_compare->size[0];
      }
    }
    if ((b_expl_temp.Bayes_irfs_compare->size[0] != input_sizes_idx_1) &&
        ((b_expl_temp.Bayes_irfs_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_compare->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((b_expl_temp.Bayes_irfs_lower_compare->size[0] != input_sizes_idx_1) &&
        ((b_expl_temp.Bayes_irfs_lower_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_lower_compare->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((b_expl_temp.Bayes_irfs_upper_compare->size[0] != input_sizes_idx_1) &&
        ((b_expl_temp.Bayes_irfs_upper_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_upper_compare->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      b_input_sizes_idx_1 =
          (signed char)b_expl_temp.Bayes_irfs_compare->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes ||
        ((b_expl_temp.Bayes_irfs_lower_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_lower_compare->size[1] != 0))) {
      c_input_sizes_idx_1 =
          (signed char)b_expl_temp.Bayes_irfs_lower_compare->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes ||
        ((b_expl_temp.Bayes_irfs_upper_compare->size[0] != 0) &&
         (b_expl_temp.Bayes_irfs_upper_compare->size[1] != 0))) {
      sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_upper_compare->size[1];
    } else {
      sizes_idx_1 = 0;
    }
    opts_sign_lag = compare->size[0] * compare->size[1];
    compare->size[0] = input_sizes_idx_1;
    compare->size[1] =
        (b_input_sizes_idx_1 + c_input_sizes_idx_1) + sizes_idx_1;
    emxEnsureCapacity_real_T(compare, opts_sign_lag);
    compare_data = compare->data;
    opts_sign_lag = b_input_sizes_idx_1;
    for (i = 0; i < opts_sign_lag; i++) {
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        compare_data[i1 + compare->size[0] * i] =
            b_expl_temp.Bayes_irfs_compare->data[i1 + input_sizes_idx_1 * i];
      }
    }
    opts_sign_lag = c_input_sizes_idx_1;
    for (i = 0; i < opts_sign_lag; i++) {
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        compare_data[i1 + compare->size[0] * (i + b_input_sizes_idx_1)] =
            b_expl_temp.Bayes_irfs_lower_compare
                ->data[i1 + input_sizes_idx_1 * i];
      }
    }
    opts_sign_lag = sizes_idx_1;
    for (i = 0; i < opts_sign_lag; i++) {
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        compare_data[i1 + compare->size[0] * ((i + b_input_sizes_idx_1) +
                                              c_input_sizes_idx_1)] =
            b_expl_temp.Bayes_irfs_upper_compare
                ->data[i1 + input_sizes_idx_1 * i];
      }
    }
  }
  b = ((b_expl_temp.irfs->size[0] != 0) && (b_expl_temp.irfs->size[1] != 0));
  if (b) {
    result = b_expl_temp.irfs->size[0];
  } else if ((b_expl_temp.irfs_lower->size[0] != 0) &&
             (b_expl_temp.irfs_lower->size[1] != 0)) {
    result = b_expl_temp.irfs_lower->size[0];
  } else if ((b_expl_temp.irfs_upper->size[0] != 0) &&
             (b_expl_temp.irfs_upper->size[1] != 0)) {
    result = b_expl_temp.irfs_upper->size[0];
  } else if ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs->size[0];
  } else if ((b_expl_temp.Bayes_irfs_median->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs_median->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs_median->size[0];
  } else if ((b_expl_temp.Bayes_irfs_lower->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs_lower->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs_lower->size[0];
  } else if ((b_expl_temp.Bayes_irfs_upper->size[0] != 0) &&
             (b_expl_temp.Bayes_irfs_upper->size[1] != 0)) {
    result = b_expl_temp.Bayes_irfs_upper->size[0];
  } else if ((b_expl_temp.sc_pe->size[0] != 0) &&
             (b_expl_temp.sc_pe->size[1] != 0)) {
    result = b_expl_temp.sc_pe->size[0];
  } else if ((b_expl_temp.sc_lower->size[0] != 0) &&
             (b_expl_temp.sc_lower->size[1] != 0)) {
    result = b_expl_temp.sc_lower->size[0];
  } else if ((b_expl_temp.sc_upper->size[0] != 0) &&
             (b_expl_temp.sc_upper->size[1] != 0)) {
    result = b_expl_temp.sc_upper->size[0];
  } else if ((b_expl_temp.sc2_pe->size[0] != 0) &&
             (b_expl_temp.sc2_pe->size[1] != 0)) {
    result = b_expl_temp.sc2_pe->size[0];
  } else if ((b_expl_temp.sc2_lower->size[0] != 0) &&
             (b_expl_temp.sc2_lower->size[1] != 0)) {
    result = b_expl_temp.sc2_lower->size[0];
  } else if ((b_expl_temp.sc2_upper->size[0] != 0) &&
             (b_expl_temp.sc2_upper->size[1] != 0)) {
    result = b_expl_temp.sc2_upper->size[0];
  } else if ((b_expl_temp.sc5_pe->size[0] != 0) &&
             (b_expl_temp.sc5_pe->size[1] != 0)) {
    result = b_expl_temp.sc5_pe->size[0];
  } else if ((b_expl_temp.sc5_lower->size[0] != 0) &&
             (b_expl_temp.sc5_lower->size[1] != 0)) {
    result = b_expl_temp.sc5_lower->size[0];
  } else if ((b_expl_temp.sc5_upper->size[0] != 0) &&
             (b_expl_temp.sc5_upper->size[1] != 0)) {
    result = b_expl_temp.sc5_upper->size[0];
  } else if ((compare->size[0] != 0) && (compare->size[1] != 0)) {
    result = compare->size[0];
  } else {
    result = b_expl_temp.irfs->size[0];
    if (b_expl_temp.irfs_lower->size[0] > b_expl_temp.irfs->size[0]) {
      result = b_expl_temp.irfs_lower->size[0];
    }
    if (b_expl_temp.irfs_upper->size[0] > result) {
      result = b_expl_temp.irfs_upper->size[0];
    }
    if (b_expl_temp.Bayes_irfs->size[0] > result) {
      result = b_expl_temp.Bayes_irfs->size[0];
    }
    if (b_expl_temp.Bayes_irfs_median->size[0] > result) {
      result = b_expl_temp.Bayes_irfs_median->size[0];
    }
    if (b_expl_temp.Bayes_irfs_lower->size[0] > result) {
      result = b_expl_temp.Bayes_irfs_lower->size[0];
    }
    if (b_expl_temp.Bayes_irfs_upper->size[0] > result) {
      result = b_expl_temp.Bayes_irfs_upper->size[0];
    }
    if (b_expl_temp.sc_pe->size[0] > result) {
      result = b_expl_temp.sc_pe->size[0];
    }
    if (b_expl_temp.sc_lower->size[0] > result) {
      result = b_expl_temp.sc_lower->size[0];
    }
    if (b_expl_temp.sc_upper->size[0] > result) {
      result = b_expl_temp.sc_upper->size[0];
    }
    if (b_expl_temp.sc2_pe->size[0] > result) {
      result = b_expl_temp.sc2_pe->size[0];
    }
    if (b_expl_temp.sc2_lower->size[0] > result) {
      result = b_expl_temp.sc2_lower->size[0];
    }
    if (b_expl_temp.sc2_upper->size[0] > result) {
      result = b_expl_temp.sc2_upper->size[0];
    }
    if (b_expl_temp.sc5_pe->size[0] > result) {
      result = b_expl_temp.sc5_pe->size[0];
    }
    if (b_expl_temp.sc5_lower->size[0] > result) {
      result = b_expl_temp.sc5_lower->size[0];
    }
    if (b_expl_temp.sc5_upper->size[0] > result) {
      result = b_expl_temp.sc5_upper->size[0];
    }
    if (compare->size[0] > result) {
      result = compare->size[0];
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
  if ((b_expl_temp.Bayes_irfs->size[0] != result) &&
      ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
       (b_expl_temp.Bayes_irfs->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.Bayes_irfs_median->size[0] != result) &&
      ((b_expl_temp.Bayes_irfs_median->size[0] != 0) &&
       (b_expl_temp.Bayes_irfs_median->size[1] != 0))) {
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
  if ((b_expl_temp.sc_pe->size[0] != result) &&
      ((b_expl_temp.sc_pe->size[0] != 0) &&
       (b_expl_temp.sc_pe->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc_lower->size[0] != result) &&
      ((b_expl_temp.sc_lower->size[0] != 0) &&
       (b_expl_temp.sc_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc_upper->size[0] != result) &&
      ((b_expl_temp.sc_upper->size[0] != 0) &&
       (b_expl_temp.sc_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc2_pe->size[0] != result) &&
      ((b_expl_temp.sc2_pe->size[0] != 0) &&
       (b_expl_temp.sc2_pe->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc2_lower->size[0] != result) &&
      ((b_expl_temp.sc2_lower->size[0] != 0) &&
       (b_expl_temp.sc2_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc2_upper->size[0] != result) &&
      ((b_expl_temp.sc2_upper->size[0] != 0) &&
       (b_expl_temp.sc2_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc5_pe->size[0] != result) &&
      ((b_expl_temp.sc5_pe->size[0] != 0) &&
       (b_expl_temp.sc5_pe->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc5_lower->size[0] != result) &&
      ((b_expl_temp.sc5_lower->size[0] != 0) &&
       (b_expl_temp.sc5_lower->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.sc5_upper->size[0] != result) &&
      ((b_expl_temp.sc5_upper->size[0] != 0) &&
       (b_expl_temp.sc5_upper->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((compare->size[0] != result) &&
      ((compare->size[0] != 0) && (compare->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = b_expl_temp.irfs->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfs_lower->size[0] != 0) &&
                               (b_expl_temp.irfs_lower->size[1] != 0))) {
    shape_prior = b_expl_temp.irfs_lower->size[1];
  } else {
    shape_prior = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfs_upper->size[0] != 0) &&
                               (b_expl_temp.irfs_upper->size[1] != 0))) {
    d_input_sizes_idx_1 = b_expl_temp.irfs_upper->size[1];
  } else {
    d_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs->size[1] != 0))) {
    b_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs_median->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs_median->size[1] != 0))) {
    c_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_median->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs_lower->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs_lower->size[1] != 0))) {
    sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_lower->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.Bayes_irfs_upper->size[0] != 0) &&
                               (b_expl_temp.Bayes_irfs_upper->size[1] != 0))) {
    e_input_sizes_idx_1 = (signed char)b_expl_temp.Bayes_irfs_upper->size[1];
  } else {
    e_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc_pe->size[0] != 0) &&
                               (b_expl_temp.sc_pe->size[1] != 0))) {
    f_input_sizes_idx_1 = (signed char)b_expl_temp.sc_pe->size[1];
  } else {
    f_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc_lower->size[0] != 0) &&
                               (b_expl_temp.sc_lower->size[1] != 0))) {
    g_input_sizes_idx_1 = (signed char)b_expl_temp.sc_lower->size[1];
  } else {
    g_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc_upper->size[0] != 0) &&
                               (b_expl_temp.sc_upper->size[1] != 0))) {
    h_input_sizes_idx_1 = (signed char)b_expl_temp.sc_upper->size[1];
  } else {
    h_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc2_pe->size[0] != 0) &&
                               (b_expl_temp.sc2_pe->size[1] != 0))) {
    i_input_sizes_idx_1 = (signed char)b_expl_temp.sc2_pe->size[1];
  } else {
    i_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc2_lower->size[0] != 0) &&
                               (b_expl_temp.sc2_lower->size[1] != 0))) {
    j_input_sizes_idx_1 = (signed char)b_expl_temp.sc2_lower->size[1];
  } else {
    j_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc2_upper->size[0] != 0) &&
                               (b_expl_temp.sc2_upper->size[1] != 0))) {
    k_input_sizes_idx_1 = (signed char)b_expl_temp.sc2_upper->size[1];
  } else {
    k_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc5_pe->size[0] != 0) &&
                               (b_expl_temp.sc5_pe->size[1] != 0))) {
    l_input_sizes_idx_1 = (signed char)b_expl_temp.sc5_pe->size[1];
  } else {
    l_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc5_lower->size[0] != 0) &&
                               (b_expl_temp.sc5_lower->size[1] != 0))) {
    m_input_sizes_idx_1 = (signed char)b_expl_temp.sc5_lower->size[1];
  } else {
    m_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.sc5_upper->size[0] != 0) &&
                               (b_expl_temp.sc5_upper->size[1] != 0))) {
    n_input_sizes_idx_1 = (signed char)b_expl_temp.sc5_upper->size[1];
  } else {
    n_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((compare->size[0] != 0) && (compare->size[1] != 0))) {
    b_sizes_idx_1 = (signed char)compare->size[1];
  } else {
    b_sizes_idx_1 = 0;
  }
  opts_sign_lag = R->size[0] * R->size[1];
  R->size[0] = result;
  i2 = input_sizes_idx_1 + shape_prior;
  i3 = i2 + d_input_sizes_idx_1;
  i4 = i3 + b_input_sizes_idx_1;
  i5 = i4 + c_input_sizes_idx_1;
  i6 = i5 + sizes_idx_1;
  i7 = i6 + e_input_sizes_idx_1;
  i8 = i7 + f_input_sizes_idx_1;
  i9 = i8 + g_input_sizes_idx_1;
  i10 = i9 + h_input_sizes_idx_1;
  i11 = i10 + i_input_sizes_idx_1;
  i12 = i11 + j_input_sizes_idx_1;
  i13 = i12 + k_input_sizes_idx_1;
  R->size[1] = (((i13 + l_input_sizes_idx_1) + m_input_sizes_idx_1) +
                n_input_sizes_idx_1) +
               b_sizes_idx_1;
  emxEnsureCapacity_real_T(R, opts_sign_lag);
  R_data = R->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * i] = b_expl_temp.irfs->data[i1 + result * i];
    }
  }
  for (i = 0; i < shape_prior; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * (i + input_sizes_idx_1)] =
          b_expl_temp.irfs_lower->data[i1 + result * i];
    }
  }
  for (i = 0; i < d_input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((i + input_sizes_idx_1) + shape_prior)] =
          b_expl_temp.irfs_upper->data[i1 + result * i];
    }
  }
  opts_sign_lag = b_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * (((i + input_sizes_idx_1) + shape_prior) +
                                d_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs->data[i1 + result * i];
    }
  }
  opts_sign_lag = c_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + input_sizes_idx_1) + shape_prior) +
                                 d_input_sizes_idx_1) +
                                b_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs_median->data[i1 + result * i];
    }
  }
  opts_sign_lag = sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i2) + d_input_sizes_idx_1) +
                                 b_input_sizes_idx_1) +
                                c_input_sizes_idx_1)] =
          b_expl_temp.Bayes_irfs_lower->data[i1 + result * i];
    }
  }
  opts_sign_lag = e_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i3) + b_input_sizes_idx_1) +
                                 c_input_sizes_idx_1) +
                                sizes_idx_1)] =
          b_expl_temp.Bayes_irfs_upper->data[i1 + result * i];
    }
  }
  opts_sign_lag = f_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 +
             R->size[0] * ((((i + i4) + c_input_sizes_idx_1) + sizes_idx_1) +
                           e_input_sizes_idx_1)] =
          b_expl_temp.sc_pe->data[i1 + result * i];
    }
  }
  opts_sign_lag = g_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 +
             R->size[0] * ((((i + i5) + sizes_idx_1) + e_input_sizes_idx_1) +
                           f_input_sizes_idx_1)] =
          b_expl_temp.sc_lower->data[i1 + result * i];
    }
  }
  opts_sign_lag = h_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i6) + e_input_sizes_idx_1) +
                                 f_input_sizes_idx_1) +
                                g_input_sizes_idx_1)] =
          b_expl_temp.sc_upper->data[i1 + result * i];
    }
  }
  opts_sign_lag = i_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i7) + f_input_sizes_idx_1) +
                                 g_input_sizes_idx_1) +
                                h_input_sizes_idx_1)] =
          b_expl_temp.sc2_pe->data[i1 + result * i];
    }
  }
  opts_sign_lag = j_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i8) + g_input_sizes_idx_1) +
                                 h_input_sizes_idx_1) +
                                i_input_sizes_idx_1)] =
          b_expl_temp.sc2_lower->data[i1 + result * i];
    }
  }
  opts_sign_lag = k_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i9) + h_input_sizes_idx_1) +
                                 i_input_sizes_idx_1) +
                                j_input_sizes_idx_1)] =
          b_expl_temp.sc2_upper->data[i1 + result * i];
    }
  }
  opts_sign_lag = l_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i10) + i_input_sizes_idx_1) +
                                 j_input_sizes_idx_1) +
                                k_input_sizes_idx_1)] =
          b_expl_temp.sc5_pe->data[i1 + result * i];
    }
  }
  opts_sign_lag = m_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i11) + j_input_sizes_idx_1) +
                                 k_input_sizes_idx_1) +
                                l_input_sizes_idx_1)] =
          b_expl_temp.sc5_lower->data[i1 + result * i];
    }
  }
  opts_sign_lag = n_input_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i12) + k_input_sizes_idx_1) +
                                 l_input_sizes_idx_1) +
                                m_input_sizes_idx_1)] =
          b_expl_temp.sc5_upper->data[i1 + result * i];
    }
  }
  opts_sign_lag = b_sizes_idx_1;
  for (i = 0; i < opts_sign_lag; i++) {
    for (i1 = 0; i1 < result; i1++) {
      R_data[i1 + R->size[0] * ((((i + i13) + l_input_sizes_idx_1) +
                                 m_input_sizes_idx_1) +
                                n_input_sizes_idx_1)] =
          compare_data[i1 + result * i];
    }
  }
  emxFree_real_T(&compare);
  S[0] = b_expl_temp.avg_corrhmm;
  S[1] = b_expl_temp.avg_corrmm;
  S[2] = b_expl_temp.avg_corr2mm;
  S[3] = b_expl_temp.l;
  S[4] = b_expl_temp.k;
  S[5] = endog->size[1];
  S[6] = settings[1];
  S[7] = 1.0;
  S[8] = b_expl_temp.sc_orders[1];
  S[9] = b_expl_temp.sc_orders[2];
  emxFreeStruct_struct_T1(&b_expl_temp);
}

/* End of code generation (blp_webtool_entry.c) */
