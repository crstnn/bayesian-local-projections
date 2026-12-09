/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * serial_correlation_pair_fcn.c
 *
 * Code generation for function 'serial_correlation_pair_fcn'
 *
 */

/* Include files */
#include "serial_correlation_pair_fcn.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void serial_correlation_pair_fcn(const emxArray_real_T *tmpm1,
                                 const double orders[3], double corr_out[3])
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      41,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      41,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      42,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      41,                           /* lineNo */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      41,                           /* lineNo */
      "serial_correlation_pair_fcn" /* fName */
  };
  emxArray_real_T *b_tmpm1;
  emxArray_real_T *idx_lag;
  emxArray_real_T *idx_now;
  const double *tmpm1_data;
  double *b_tmpm1_data;
  double *idx_lag_data;
  double *idx_now_data;
  int i1;
  int nnn;
  int oi;
  tmpm1_data = tmpm1->data;
  /*  James Morley */
  /*  Added Sept 2026; vectorized Sept 2026 */
  /*  Same computation as serial_correlation_fcn, but returns the serial */
  /*  correlation for several lag orders from a single call instead of one */
  /*  call per order. */
  /*  */
  /*  INPUTS */
  /*  */
  /* tmpm1       data to consider serial correlation in */
  /* orders      vector of lag orders to consider (e.g. [1 5]) */
  /* mn_out      mean of data */
  /*  */
  /*  OUTPUTS */
  /* corr_out    vector of nth-order serial correlations, one per entry of */
  /*             orders, in the same order as orders */
  /*  */
  /*  NOTE */
  /*  Replaces two separate serial_correlation_fcn calls (order 1 and order */
  /*  5) per (h,i,draw) with one call computing both, cutting the call count */
  /*  at this very hot diagnostic-only site in half. serial_correlation_fcn */
  /*  itself is left as-is; it's still used by moments_fcn.m at low call */
  /*  counts. The loop below is vectorized (elementwise products + sum() */
  /*  rather than an explicit accumulation loop) for the same reason -- same */
  /*  terms, same values, but sum()'s pairwise summation can differ from a */
  /*  strict left-to-right loop at the ~1e-15 relative level. This output */
  /*  only ever feeds the serial-correlation diagnostic plots, never the */
  /*  sampler, so that's immaterial here. */
  nnn = tmpm1->size[0];
  /*  compute deviations from the mean once, reuse across orders */
  emxInit_real_T(&idx_now, 2);
  idx_now_data = idx_now->data;
  emxInit_real_T(&idx_lag, 2);
  emxInit_real_T(&b_tmpm1, 1);
  for (oi = 0; oi < 3; oi++) {
    double cov_out;
    int i;
    int loop_ub;
    cov_out = orders[oi] + 1.0;
    if (nnn < cov_out) {
      idx_now->size[0] = 1;
      idx_now->size[1] = 0;
    } else if (rtIsInf(cov_out) && (cov_out == nnn)) {
      i = idx_now->size[0] * idx_now->size[1];
      idx_now->size[0] = 1;
      idx_now->size[1] = 1;
      emxEnsureCapacity_real_T(idx_now, i);
      idx_now_data = idx_now->data;
      idx_now_data[0] = rtNaN;
    } else if (floor(cov_out) == cov_out) {
      i = idx_now->size[0] * idx_now->size[1];
      idx_now->size[0] = 1;
      loop_ub = (int)((double)nnn - cov_out);
      idx_now->size[1] = loop_ub + 1;
      emxEnsureCapacity_real_T(idx_now, i);
      idx_now_data = idx_now->data;
      for (i1 = 0; i1 <= loop_ub; i1++) {
        idx_now_data[i1] = cov_out + (double)i1;
      }
    } else {
      eml_float_colon(cov_out, nnn, idx_now);
      idx_now_data = idx_now->data;
    }
    i = idx_lag->size[0] * idx_lag->size[1];
    idx_lag->size[0] = 1;
    loop_ub = idx_now->size[1];
    idx_lag->size[1] = idx_now->size[1];
    emxEnsureCapacity_real_T(idx_lag, i);
    idx_lag_data = idx_lag->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      idx_lag_data[i1] = idx_now_data[i1] - orders[oi];
    }
    indexShapeCheck(nnn, idx_now->size);
    indexShapeCheck(nnn, idx_lag->size);
    for (i1 = 0; i1 < loop_ub; i1++) {
      if (idx_now_data[i1] != (int)floor(idx_now_data[i1])) {
        rtIntegerError(idx_now_data[i1], &g_emlrtDCI);
      }
      i = (int)idx_now_data[i1];
      if ((i < 1) || (i > nnn)) {
        rtDynamicBoundsError(i, 1, nnn, &oc_emlrtBCI);
      }
    }
    for (i1 = 0; i1 < loop_ub; i1++) {
      if (idx_lag_data[i1] != (int)floor(idx_lag_data[i1])) {
        rtIntegerError(idx_lag_data[i1], &h_emlrtDCI);
      }
      i = (int)idx_lag_data[i1];
      if ((i < 1) || (i > nnn)) {
        rtDynamicBoundsError(i, 1, nnn, &pc_emlrtBCI);
      }
    }
    i = b_tmpm1->size[0];
    b_tmpm1->size[0] = idx_now->size[1];
    emxEnsureCapacity_real_T(b_tmpm1, i);
    b_tmpm1_data = b_tmpm1->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_tmpm1_data[i1] = tmpm1_data[(int)idx_now_data[i1] - 1] *
                         tmpm1_data[(int)idx_lag_data[i1] - 1];
    }
    cov_out = sum(b_tmpm1);
    indexShapeCheck(nnn, idx_now->size);
    indexShapeCheck(nnn, idx_now->size);
    i = b_tmpm1->size[0];
    b_tmpm1->size[0] = idx_now->size[1];
    emxEnsureCapacity_real_T(b_tmpm1, i);
    b_tmpm1_data = b_tmpm1->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      i = (int)idx_now_data[i1];
      if ((i < 1) || (i > nnn)) {
        rtDynamicBoundsError(i, 1, nnn, &qc_emlrtBCI);
      }
      b_tmpm1_data[i1] = tmpm1_data[i - 1];
    }
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_tmpm1_data[i1] *= b_tmpm1_data[i1];
    }
    double var_out;
    var_out = sum(b_tmpm1);
    corr_out[oi] = cov_out / var_out;
  }
  emxFree_real_T(&b_tmpm1);
  emxFree_real_T(&idx_lag);
  emxFree_real_T(&idx_now);
}

/* End of code generation (serial_correlation_pair_fcn.c) */
