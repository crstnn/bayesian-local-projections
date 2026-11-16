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
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Definitions */
void serial_correlation_pair_fcn(const emxArray_real_T *tmpm1,
                                 double corr_out[3])
{
  static rtBoundsCheckInfo m_emlrtBCI = {
      41,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      41,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      42,                           /* lineNo */
      "dev",                        /* aName */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      41,                           /* lineNo */
      "serial_correlation_pair_fcn" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      41,                           /* lineNo */
      "serial_correlation_pair_fcn" /* fName */
  };
  static const signed char iv[3] = {1, 2, 5};
  emxArray_real_T *b_tmpm1;
  emxArray_real_T *idx_lag;
  emxArray_real_T *idx_now;
  const double *tmpm1_data;
  double *b_tmpm1_data;
  double *idx_lag_data;
  double *idx_now_data;
  int i2;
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
    int i1;
    int loop_ub;
    int scalarLB;
    int vectorUB;
    signed char i;
    i = iv[oi];
    if (nnn < i + 1) {
      idx_now->size[0] = 1;
      idx_now->size[1] = 0;
    } else {
      vectorUB = idx_now->size[0] * idx_now->size[1];
      idx_now->size[0] = 1;
      i1 = nnn - i;
      idx_now->size[1] = i1;
      emxEnsureCapacity_real_T(idx_now, vectorUB);
      idx_now_data = idx_now->data;
      vectorUB = i1 - 1;
      for (i2 = 0; i2 <= vectorUB; i2++) {
        idx_now_data[i2] = ((unsigned int)i + (unsigned int)i2) + 1U;
      }
    }
    vectorUB = idx_lag->size[0] * idx_lag->size[1];
    idx_lag->size[0] = 1;
    loop_ub = idx_now->size[1];
    idx_lag->size[1] = idx_now->size[1];
    emxEnsureCapacity_real_T(idx_lag, vectorUB);
    idx_lag_data = idx_lag->data;
    scalarLB = (idx_now->size[1] / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i2 = 0; i2 <= vectorUB; i2 += 2) {
      _mm_storeu_pd(
          &idx_lag_data[i2],
          _mm_sub_pd(_mm_loadu_pd(&idx_now_data[i2]), _mm_set1_pd(iv[oi])));
    }
    for (i2 = scalarLB; i2 < loop_ub; i2++) {
      idx_lag_data[i2] = idx_now_data[i2] - ((double)(i + 1) - 1.0);
    }
    indexShapeCheck(nnn, idx_now->size);
    indexShapeCheck(nnn, idx_lag->size);
    for (i2 = 0; i2 < loop_ub; i2++) {
      i1 = (int)idx_now_data[i2];
      if (idx_now_data[i2] != i1) {
        rtIntegerError(idx_now_data[i2], &b_emlrtDCI);
      }
      if ((i1 < 1) || (i1 > nnn)) {
        rtDynamicBoundsError(i1, 1, nnn, &m_emlrtBCI);
      }
    }
    vectorUB = idx_lag->size[1];
    for (i2 = 0; i2 < vectorUB; i2++) {
      if (idx_lag_data[i2] != (int)floor(idx_lag_data[i2])) {
        rtIntegerError(idx_lag_data[i2], &c_emlrtDCI);
      }
      i1 = (int)idx_lag_data[i2];
      if ((i1 < 1) || (i1 > nnn)) {
        rtDynamicBoundsError(i1, 1, nnn, &n_emlrtBCI);
      }
    }
    i1 = b_tmpm1->size[0];
    b_tmpm1->size[0] = idx_now->size[1];
    emxEnsureCapacity_real_T(b_tmpm1, i1);
    b_tmpm1_data = b_tmpm1->data;
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_tmpm1_data[i2] = tmpm1_data[(int)idx_now_data[i2] - 1] *
                         tmpm1_data[(int)idx_lag_data[i2] - 1];
    }
    cov_out = sum(b_tmpm1);
    indexShapeCheck(nnn, idx_now->size);
    indexShapeCheck(nnn, idx_now->size);
    vectorUB = b_tmpm1->size[0];
    b_tmpm1->size[0] = idx_now->size[1];
    emxEnsureCapacity_real_T(b_tmpm1, vectorUB);
    b_tmpm1_data = b_tmpm1->data;
    for (i2 = 0; i2 < loop_ub; i2++) {
      vectorUB = (int)idx_now_data[i2];
      if ((vectorUB < 1) || (vectorUB > nnn)) {
        rtDynamicBoundsError(vectorUB, 1, nnn, &o_emlrtBCI);
      }
      b_tmpm1_data[i2] = tmpm1_data[vectorUB - 1];
    }
    vectorUB = scalarLB - 2;
    for (i2 = 0; i2 <= vectorUB; i2 += 2) {
      __m128d r;
      r = _mm_loadu_pd(&b_tmpm1_data[i2]);
      _mm_storeu_pd(&b_tmpm1_data[i2], _mm_mul_pd(r, r));
    }
    for (i2 = scalarLB; i2 < loop_ub; i2++) {
      b_tmpm1_data[i2] *= b_tmpm1_data[i2];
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
