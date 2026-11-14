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
#include "BLP_gibbs_linear_core.h"
#include "CLP_fcn.h"
#include "abs.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_initialize.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "mean.h"
#include "median.h"
#include "minOrMax.h"
#include "moments_fcn.h"
#include "norminv.h"
#include "rng.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "std.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void minus(emxArray_real_T *in1, const emxArray_real_T *in2,
                  const emxArray_real_T *in3);

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void sc_moments(const emxArray_real_T *corr_draws, double N,
                       double h_max, emxArray_real_T *pe, emxArray_real_T *lo,
                       emxArray_real_T *hi);

/* Function Definitions */
static void minus(emxArray_real_T *in1, const emxArray_real_T *in2,
                  const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  if (in3->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in3->size[1];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_1_1 = (in3->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)] -
          in3_data[i1 * stride_1_0 + in3->size[0] * (i * stride_1_1)];
    }
  }
}

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  if (in1->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in1->size[1];
  }
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in1->size[0] != 1);
  stride_1_1 = (in1->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)] +
          in1_data[i1 * stride_1_0 + in1->size[0] * (i * stride_1_1)];
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }
  emxFree_real_T(&b_in2);
}

static void rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "NaN values cannot be converted to logicals.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void sc_moments(const emxArray_real_T *corr_draws, double N,
                       double h_max, emxArray_real_T *pe, emxArray_real_T *lo,
                       emxArray_real_T *hi)
{
  static rtBoundsCheckInfo g_emlrtBCI = {
      288,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      288,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      288,         /* lineNo */
      "pe",        /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      289,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      289,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      290,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      290,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      285,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      285,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,          /* nDims */
      288,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,          /* nDims */
      289,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,          /* nDims */
      290,         /* lineNo */
      "sc_moments" /* fName */
  };
  emxArray_real_T *b_pms;
  emxArray_real_T *pms;
  emxArray_real_T *tmpm1;
  emxArray_real_T *y;
  double rows_data[5];
  double dv[2];
  const double *corr_draws_data;
  double b_var_out;
  double *hi_data;
  double *lo_data;
  double *pms_data;
  double *tmpm1_data;
  double *y_data;
  int b_input_sizes[2];
  int input_sizes[2];
  int b_loop_ub;
  int c_loop_ub;
  int c_pms;
  int d_pms;
  int e_pms;
  int h;
  int i = 0;
  int i1;
  unsigned int i_ndx;
  int input_sizes_tmp;
  unsigned int jjj;
  int loop_ub;
  int loop_ub_tmp;
  int rows_size_idx_1 = 0;
  corr_draws_data = corr_draws->data;
  /* SC_MOMENTS  95% posterior moments of residual serial correlation, reshaped
   */
  /*    to (h_max+1) x N as in the run script. */
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Calculates moments given simulated draws */
  /*  */
  /*  INPUTS */
  /*  */
  /* fnl_mat        simulated draws */
  /* c_level        confidence level (e.g., 95%) for equal-tailed bands */
  /*  */
  /*  OUTPUTS */
  /* sort_out       moments (mean, std dev, median, (1-c_level)/2,
   * 1-(1-c_level)/2, correlations b/w draws) for simulated draws */
  /* MATLAB Coder: array grown in a loop (no effect in MATLAB) */
  emxInit_real_T(&pms, 2);
  pms_data = pms->data;
  pms->size[0] = 0;
  pms->size[1] = 0;
  if (corr_draws->size[1] >= 1) {
    loop_ub = corr_draws->size[0];
    rows_size_idx_1 =
        (int)ceil(0.025000000000000022 * (double)corr_draws->size[0]);
    i = (int)ceil(0.975 * (double)corr_draws->size[0]);
  }
  i_ndx = 1U;
  emxInit_real_T(&tmpm1, 1);
  emxInit_real_T(&b_pms, 2);
  while (i_ndx <= (unsigned int)corr_draws->size[1]) {
    double b_cov_out;
    double c_cov_out;
    double c_var_out;
    double cov_out;
    double d_cov_out;
    double d_var_out;
    double med_out;
    double mn_out;
    double std_out;
    double var_out;
    if ((int)i_ndx > corr_draws->size[1]) {
      rtDynamicBoundsError((int)i_ndx, 1, corr_draws->size[1], &emlrtBCI);
    }
    input_sizes_tmp = corr_draws->size[0];
    loop_ub_tmp = tmpm1->size[0];
    tmpm1->size[0] = corr_draws->size[0];
    emxEnsureCapacity_real_T(tmpm1, loop_ub_tmp);
    tmpm1_data = tmpm1->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      tmpm1_data[i1] =
          corr_draws_data[i1 + corr_draws->size[0] * ((int)i_ndx - 1)];
    }
    mn_out = mean(tmpm1);
    std_out = b_std(tmpm1);
    med_out = median(tmpm1);
    /*  James Morley */
    /*  Updated 31 July 2026 */
    /*  Calculates serial correlation for a given horizon */
    /*  */
    /*  INPUTS */
    /*  */
    /* tmpm1       data to consider serial correlation in */
    /* order       order of serial correlation to consider */
    /* mn_out      mean of data */
    /*  */
    /*  OUTPUTS */
    /* sort_out       moments (mean, std dev, median, 0.025, 0.975, correlations
     * b/w draws) for simulated draws */
    var_out = 0.0;
    cov_out = 0.0;
    for (jjj = 2U; jjj <= (unsigned int)corr_draws->size[0]; jjj++) {
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &d_emlrtBCI);
      }
      if ((int)jjj - 1 > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj - 1, 1, input_sizes_tmp, &e_emlrtBCI);
      }
      b_var_out =
          corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                          1] -
          mn_out;
      cov_out +=
          b_var_out *
          (corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                           2] -
           mn_out);
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &f_emlrtBCI);
      }
      var_out += b_var_out * b_var_out;
    }
    /* calculates nth order serial correlation */
    /*  James Morley */
    /*  Updated 31 July 2026 */
    /*  Calculates serial correlation for a given horizon */
    /*  */
    /*  INPUTS */
    /*  */
    /* tmpm1       data to consider serial correlation in */
    /* order       order of serial correlation to consider */
    /* mn_out      mean of data */
    /*  */
    /*  OUTPUTS */
    /* sort_out       moments (mean, std dev, median, 0.025, 0.975, correlations
     * b/w draws) for simulated draws */
    c_var_out = 0.0;
    b_cov_out = 0.0;
    for (jjj = 6U; jjj <= (unsigned int)corr_draws->size[0]; jjj++) {
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &d_emlrtBCI);
      }
      if ((int)jjj - 5 > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj - 5, 1, input_sizes_tmp, &e_emlrtBCI);
      }
      b_var_out =
          corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                          1] -
          mn_out;
      b_cov_out +=
          b_var_out *
          (corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                           6] -
           mn_out);
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &f_emlrtBCI);
      }
      c_var_out += b_var_out * b_var_out;
    }
    /* calculates nth order serial correlation */
    /*  James Morley */
    /*  Updated 31 July 2026 */
    /*  Calculates serial correlation for a given horizon */
    /*  */
    /*  INPUTS */
    /*  */
    /* tmpm1       data to consider serial correlation in */
    /* order       order of serial correlation to consider */
    /* mn_out      mean of data */
    /*  */
    /*  OUTPUTS */
    /* sort_out       moments (mean, std dev, median, 0.025, 0.975, correlations
     * b/w draws) for simulated draws */
    d_var_out = 0.0;
    c_cov_out = 0.0;
    for (jjj = 11U; jjj <= (unsigned int)corr_draws->size[0]; jjj++) {
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &d_emlrtBCI);
      }
      if ((int)jjj - 10 > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj - 10, 1, input_sizes_tmp, &e_emlrtBCI);
      }
      b_var_out =
          corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                          1] -
          mn_out;
      c_cov_out +=
          b_var_out *
          (corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                           11] -
           mn_out);
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &f_emlrtBCI);
      }
      d_var_out += b_var_out * b_var_out;
    }
    /* calculates nth order serial correlation */
    /*  James Morley */
    /*  Updated 31 July 2026 */
    /*  Calculates serial correlation for a given horizon */
    /*  */
    /*  INPUTS */
    /*  */
    /* tmpm1       data to consider serial correlation in */
    /* order       order of serial correlation to consider */
    /* mn_out      mean of data */
    /*  */
    /*  OUTPUTS */
    /* sort_out       moments (mean, std dev, median, 0.025, 0.975, correlations
     * b/w draws) for simulated draws */
    b_var_out = 0.0;
    d_cov_out = 0.0;
    for (jjj = 21U; jjj <= (unsigned int)corr_draws->size[0]; jjj++) {
      double cov_out_tmp;
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &d_emlrtBCI);
      }
      if ((int)jjj - 20 > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj - 20, 1, input_sizes_tmp, &e_emlrtBCI);
      }
      cov_out_tmp =
          corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                          1] -
          mn_out;
      d_cov_out +=
          cov_out_tmp *
          (corr_draws_data[((int)jjj + corr_draws->size[0] * ((int)i_ndx - 1)) -
                           21] -
           mn_out);
      if ((int)jjj > input_sizes_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_tmp, &f_emlrtBCI);
      }
      b_var_out += cov_out_tmp * cov_out_tmp;
    }
    /* calculates nth order serial correlation */
    sort(tmpm1);
    tmpm1_data = tmpm1->data;
    loop_ub_tmp = (int)ceil(0.975 * (double)corr_draws->size[0]);
    if ((loop_ub_tmp < 1) || (loop_ub_tmp > tmpm1->size[0])) {
      rtDynamicBoundsError(loop_ub_tmp, 1, tmpm1->size[0], &b_emlrtBCI);
    }
    loop_ub_tmp = (int)ceil(0.025000000000000022 * (double)corr_draws->size[0]);
    if ((loop_ub_tmp < 1) || (loop_ub_tmp > tmpm1->size[0])) {
      rtDynamicBoundsError(loop_ub_tmp, 1, tmpm1->size[0], &c_emlrtBCI);
    }
    if ((pms->size[1] != 9) && ((pms->size[0] != 0) && (pms->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((pms->size[0] != 0) && (pms->size[1] != 0)) {
      input_sizes_tmp = pms->size[0];
    } else {
      input_sizes_tmp = 0;
    }
    loop_ub_tmp = b_pms->size[0] * b_pms->size[1];
    b_pms->size[0] = input_sizes_tmp + 1;
    b_pms->size[1] = 9;
    emxEnsureCapacity_real_T(b_pms, loop_ub_tmp);
    lo_data = b_pms->data;
    for (i1 = 0; i1 < 9; i1++) {
      for (h = 0; h < input_sizes_tmp; h++) {
        lo_data[h + b_pms->size[0] * i1] = pms_data[h + input_sizes_tmp * i1];
      }
    }
    lo_data[input_sizes_tmp] = mn_out;
    lo_data[input_sizes_tmp + b_pms->size[0]] = std_out;
    lo_data[input_sizes_tmp + b_pms->size[0] * 2] = med_out;
    lo_data[input_sizes_tmp + b_pms->size[0] * 3] =
        tmpm1_data[rows_size_idx_1 - 1];
    lo_data[input_sizes_tmp + b_pms->size[0] * 4] = tmpm1_data[i - 1];
    lo_data[input_sizes_tmp + b_pms->size[0] * 5] = cov_out / var_out;
    lo_data[input_sizes_tmp + b_pms->size[0] * 6] = b_cov_out / c_var_out;
    lo_data[input_sizes_tmp + b_pms->size[0] * 7] = c_cov_out / d_var_out;
    lo_data[input_sizes_tmp + b_pms->size[0] * 8] = d_cov_out / b_var_out;
    loop_ub_tmp = pms->size[0] * pms->size[1];
    pms->size[0] = b_pms->size[0];
    pms->size[1] = 9;
    emxEnsureCapacity_real_T(pms, loop_ub_tmp);
    pms_data = pms->data;
    loop_ub_tmp = b_pms->size[0] * 9;
    for (i1 = 0; i1 < loop_ub_tmp; i1++) {
      pms_data[i1] = lo_data[i1];
    }
    i_ndx++;
  }
  emxFree_real_T(&b_pms);
  emxFree_real_T(&tmpm1);
  if (!(h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(h_max + 1.0, &b_emlrtDCI);
  }
  if (h_max + 1.0 != (int)floor(h_max + 1.0)) {
    rtIntegerError(h_max + 1.0, &emlrtDCI);
  }
  i = (int)(h_max + 1.0);
  loop_ub_tmp = pe->size[0] * pe->size[1];
  pe->size[0] = (int)(h_max + 1.0);
  b_loop_ub = (int)N;
  pe->size[1] = (int)N;
  emxEnsureCapacity_real_T(pe, loop_ub_tmp);
  tmpm1_data = pe->data;
  input_sizes_tmp = (int)(h_max + 1.0) * (int)N;
  for (i1 = 0; i1 < input_sizes_tmp; i1++) {
    tmpm1_data[i1] = 0.0;
  }
  loop_ub_tmp = lo->size[0] * lo->size[1];
  lo->size[0] = (int)(h_max + 1.0);
  lo->size[1] = (int)N;
  emxEnsureCapacity_real_T(lo, loop_ub_tmp);
  lo_data = lo->data;
  for (i1 = 0; i1 < input_sizes_tmp; i1++) {
    lo_data[i1] = 0.0;
  }
  loop_ub_tmp = hi->size[0] * hi->size[1];
  hi->size[0] = (int)(h_max + 1.0);
  hi->size[1] = (int)N;
  emxEnsureCapacity_real_T(hi, loop_ub_tmp);
  hi_data = hi->data;
  for (i1 = 0; i1 < input_sizes_tmp; i1++) {
    hi_data[i1] = 0.0;
  }
  emxInit_real_T(&y, 2);
  y_data = y->data;
  if ((int)(h_max + 1.0) - 1 >= 0) {
    if (N < 1.0) {
      y->size[0] = 1;
      y->size[1] = 0;
    } else {
      loop_ub_tmp = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = (int)(N - 1.0) + 1;
      emxEnsureCapacity_real_T(y, loop_ub_tmp);
      y_data = y->data;
      loop_ub_tmp = (int)(N - 1.0);
      input_sizes_tmp = (((int)(N - 1.0) + 1) / 2) << 1;
      loop_ub = input_sizes_tmp - 2;
      for (i1 = 0; i1 <= loop_ub; i1 += 2) {
        __m128d r;
        dv[0] = i1;
        dv[1] = i1 + 1;
        r = _mm_loadu_pd(&dv[0]);
        _mm_storeu_pd(&y_data[i1], _mm_add_pd(r, _mm_set1_pd(1.0)));
      }
      for (i1 = input_sizes_tmp; i1 <= loop_ub_tmp; i1++) {
        y_data[i1] = (double)i1 + 1.0;
      }
    }
    c_loop_ub = y->size[1];
    c_pms = pms->size[0];
    d_pms = pms->size[0];
    e_pms = pms->size[0];
  }
  for (h = 0; h < i; h++) {
    double tmp_data[5];
    rows_size_idx_1 = y->size[1];
    b_var_out = N * (double)h;
    loop_ub = (c_loop_ub / 2) << 1;
    loop_ub_tmp = loop_ub - 2;
    for (i1 = 0; i1 <= loop_ub_tmp; i1 += 2) {
      _mm_storeu_pd(&rows_data[i1], _mm_add_pd(_mm_set1_pd(b_var_out),
                                               _mm_loadu_pd(&y_data[i1])));
    }
    for (i1 = loop_ub; i1 < c_loop_ub; i1++) {
      rows_data[i1] = b_var_out + y_data[i1];
    }
    if ((h + 1 < 1) || (h + 1 > (int)(h_max + 1.0))) {
      rtDynamicBoundsError(h + 1, 1, (int)(h_max + 1.0), &i_emlrtBCI);
    }
    if (pms->size[1] < 1) {
      rtDynamicBoundsError(1, 1, pms->size[1], &h_emlrtBCI);
    }
    for (i1 = 0; i1 < rows_size_idx_1; i1++) {
      input_sizes_tmp = (int)rows_data[i1];
      if ((input_sizes_tmp < 1) || (input_sizes_tmp > c_pms)) {
        rtDynamicBoundsError(input_sizes_tmp, 1, c_pms, &g_emlrtBCI);
      }
      tmp_data[i1] = pms_data[input_sizes_tmp - 1];
    }
    b_input_sizes[0] = 1;
    b_input_sizes[1] = b_loop_ub;
    input_sizes[0] = 1;
    input_sizes[1] = rows_size_idx_1;
    rtSubAssignSizeCheck(&b_input_sizes[0], 2, &input_sizes[0], 2, &b_emlrtECI);
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      tmpm1_data[h + pe->size[0] * i1] = tmp_data[i1];
    }
    if (pms->size[1] < 4) {
      rtDynamicBoundsError(4, 1, pms->size[1], &j_emlrtBCI);
    }
    for (i1 = 0; i1 < rows_size_idx_1; i1++) {
      input_sizes_tmp = (int)rows_data[i1];
      if ((input_sizes_tmp < 1) || (input_sizes_tmp > d_pms)) {
        rtDynamicBoundsError(input_sizes_tmp, 1, d_pms, &k_emlrtBCI);
      }
      tmp_data[i1] = pms_data[(input_sizes_tmp + pms->size[0] * 3) - 1];
    }
    b_input_sizes[0] = 1;
    b_input_sizes[1] = b_loop_ub;
    input_sizes[0] = 1;
    input_sizes[1] = rows_size_idx_1;
    rtSubAssignSizeCheck(&b_input_sizes[0], 2, &input_sizes[0], 2, &c_emlrtECI);
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      lo_data[h + lo->size[0] * i1] = tmp_data[i1];
    }
    if (pms->size[1] < 5) {
      rtDynamicBoundsError(5, 1, pms->size[1], &l_emlrtBCI);
    }
    for (i1 = 0; i1 < rows_size_idx_1; i1++) {
      input_sizes_tmp = (int)rows_data[i1];
      if ((input_sizes_tmp < 1) || (input_sizes_tmp > e_pms)) {
        rtDynamicBoundsError(input_sizes_tmp, 1, e_pms, &m_emlrtBCI);
      }
      tmp_data[i1] = pms_data[(input_sizes_tmp + pms->size[0] * 4) - 1];
    }
    b_input_sizes[0] = 1;
    b_input_sizes[1] = b_loop_ub;
    input_sizes[0] = 1;
    input_sizes[1] = rows_size_idx_1;
    rtSubAssignSizeCheck(&b_input_sizes[0], 2, &input_sizes[0], 2, &d_emlrtECI);
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      hi_data[h + hi->size[0] * i1] = tmp_data[i1];
    }
  }
  emxFree_real_T(&y);
  emxFree_real_T(&pms);
}

void blp_webtool_entry(const emxArray_real_T *endog,
                       const emxArray_real_T *shock, const emxArray_real_T *bx,
                       const double sign_restr_data[],
                       const int sign_restr_size[1], const double settings[17],
                       emxArray_real_T *R, double S[7])
{
  static rtBoundsCheckInfo ab_emlrtBCI = {
      223,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_webtool_entry"   /* fName */
  };
  static rtBoundsCheckInfo bb_emlrtBCI = {
      228,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo cb_emlrtBCI = {
      228,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo db_emlrtBCI = {
      240,                /* lineNo */
      "B_mean",           /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo eb_emlrtBCI = {
      240,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo fb_emlrtBCI = {
      240,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo g_emlrtBCI = {
      96,                         /* lineNo */
      "block_exogenous_controls", /* aName */
      "blp_webtool_entry"         /* fName */
  };
  static rtBoundsCheckInfo gb_emlrtBCI = {
      241,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      97,                         /* lineNo */
      "block_exogenous_controls", /* aName */
      "blp_webtool_entry"         /* fName */
  };
  static rtBoundsCheckInfo hb_emlrtBCI = {
      242,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      98,                         /* lineNo */
      "block_exogenous_controls", /* aName */
      "blp_webtool_entry"         /* fName */
  };
  static rtBoundsCheckInfo ib_emlrtBCI = {
      243,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      143,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo jb_emlrtBCI = {
      262,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      143,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo kb_emlrtBCI = {
      263,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      143,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo lb_emlrtBCI = {
      263,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      147,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo mb_emlrtBCI = {
      262,                /* lineNo */
      "irfmm_compare",    /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      147,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo nb_emlrtBCI = {
      269,                /* lineNo */
      "C_mean",           /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      147,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo ob_emlrtBCI = {
      269,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      147,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo pb_emlrtBCI = {
      269,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      148,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo qb_emlrtBCI = {
      270,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      148,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo rb_emlrtBCI = {
      270,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      148,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo sb_emlrtBCI = {
      271,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      149,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo tb_emlrtBCI = {
      271,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      149,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo ub_emlrtBCI = {
      252,                /* lineNo */
      "result.corr2mm",   /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      218,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo vb_emlrtBCI = {
      252,                /* lineNo */
      "result.corr2mm",   /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      218,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_webtool_entry"   /* fName */
  };
  static rtBoundsCheckInfo x_emlrtBCI = {
      223,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo y_emlrtBCI = {
      223,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      237,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      237,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      237,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      238,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      220,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo f_emlrtDCI = {
      255,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      257,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      257,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      269,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,                 /* nDims */
      97,                 /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,                 /* nDims */
      147,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,                 /* nDims */
      148,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      1,                  /* nDims */
      155,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      2,                  /* nDims */
      155,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      1,                  /* nDims */
      156,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      2,                  /* nDims */
      156,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      -1,                 /* nDims */
      223,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo j_emlrtECI = {
      -1,                 /* nDims */
      228,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo k_emlrtECI = {
      -1,                 /* nDims */
      240,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo l_emlrtECI = {
      -1,                 /* nDims */
      241,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo m_emlrtECI = {
      -1,                 /* nDims */
      242,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo n_emlrtECI = {
      -1,                 /* nDims */
      243,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo o_emlrtECI = {
      -1,                 /* nDims */
      262,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo p_emlrtECI = {
      -1,                 /* nDims */
      262,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo q_emlrtECI = {
      -1,                 /* nDims */
      269,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo r_emlrtECI = {
      -1,                 /* nDims */
      270,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo s_emlrtECI = {
      -1,                 /* nDims */
      271,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      13,              /* lineNo */
      "toLogicalCheck" /* fName */
  };
  __m128d r;
  b_struct_T expl_temp;
  emxArray_boolean_T c_sign_restr_data;
  emxArray_boolean_T *b_expl_temp;
  emxArray_boolean_T *r1;
  emxArray_real_T *B_hi;
  emxArray_real_T *B_lo;
  emxArray_real_T *B_mean;
  emxArray_real_T *B_med;
  emxArray_real_T *C_hi;
  emxArray_real_T *C_lo;
  emxArray_real_T *C_mean;
  emxArray_real_T *b_y;
  emxArray_real_T *c_expl_temp;
  emxArray_real_T *dummies1;
  emxArray_real_T *irfmm_compare;
  emxArray_real_T *irfs;
  emxArray_real_T *irfs_lower;
  emxArray_real_T *pm;
  emxArray_real_T *sc1_hi;
  emxArray_real_T *sc1_lo;
  emxArray_real_T *sc2_hi;
  emxArray_real_T *sc2_lo;
  emxArray_real_T *sc2_pe;
  emxArray_real_T *sc5_hi;
  emxArray_real_T *sc5_lo;
  emxArray_real_T *sc5_pe;
  emxArray_real_T *ses;
  emxArray_real_T *shock_series;
  emxArray_real_T *y;
  struct_T d_expl_temp;
  double rows_data[10];
  double dv[2];
  double normalize_factor_b_data[2];
  double normalize_factor_data[2];
  const double *bx_data;
  const double *shock_data;
  double avg_corr2mm;
  double avg_corrhmm;
  double avg_corrmm;
  double c_level;
  double expl_temp_tmp;
  double maxval;
  double normalize_factor;
  double *B_hi_data;
  double *B_lo_data;
  double *B_mean_data;
  double *B_med_data;
  double *C_hi_data;
  double *C_lo_data;
  double *C_mean_data;
  double *b_y_data;
  double *dummies1_data;
  double *irfs_data;
  double *irfs_lower_data;
  double *sc1_hi_data;
  double *sc1_lo_data;
  double *sc2_hi_data;
  double *sc2_lo_data;
  double *sc2_pe_data;
  double *sc5_hi_data;
  double *sc5_lo_data;
  double *sc5_pe_data;
  double *ses_data;
  double *shock_series_data;
  double *y_data;
  int b_result[2];
  int result[2];
  int N;
  int b_i;
  int b_input_sizes_idx_1;
  int b_loop_ub;
  int b_pm;
  int b_sign_restr_size;
  int c_i;
  int c_input_sizes_idx_1;
  int c_loop_ub;
  int c_pm;
  int d_loop_ub;
  int d_pm;
  int e_loop_ub;
  int e_pm;
  int i;
  int input_sizes_idx_0;
  int input_sizes_idx_1;
  int j;
  int l;
  int loop_ub;
  int opts_base;
  int opts_peak;
  int opts_sign_lag;
  int w;
  signed char d_input_sizes_idx_1;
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
  signed char o_input_sizes_idx_1;
  signed char p_input_sizes_idx_1;
  signed char q_input_sizes_idx_1;
  signed char r_input_sizes_idx_1;
  signed char sizes_idx_1;
  bool b_sign_restr_data[5];
  bool prior_only;
  bool sign_asymmetry;
  bool *expl_temp_data;
  bool *r2;
  if (!isInitialized_blp_webtool_entry) {
    blp_webtool_entry_initialize();
  }
  bx_data = bx->data;
  shock_data = shock->data;
  /* BLP_WEBTOOL_ENTRY  MATLAB Coder entry point for the BLP web tool. */
  /*  */
  /*    [R, S] = BLP_WEBTOOL_ENTRY(endog, shock, bx, sign_restr, settings) */
  /*  */
  /*    Reproduces BLP_Gibbs_linear_NZ_run.m (setup, classical LP, BLP core and
   */
  /*    post-processing) for the options exposed in the web tool, so that the */
  /*    professor's code in ../linear-blp-matlab-code stays the single source of
   */
  /*    truth for the econometrics. Fixed settings are hard-coded here exactly
   * as */
  /*    in the run script; MATLAB Coder folds them as constants. */
  /*  */
  /*    Inputs */
  /*      endog      T x N   response variables (N <= 5); column 1 is the
   * proxied */
  /*                         variable when proxy_first = 1 */
  /*      shock      T x 1   shock / proxy series */
  /*      bx         T x nbx block exogenous controls (0 <= nbx <= 5) */
  /*      sign_restr N x 1   impact sign restriction per response (+1, -1, 0) */
  /*      settings   1 x 17  see the SETTINGS table below */
  /*  */
  /*    Outputs */
  /*      R  (h_max+1) x (7*l*N + 12*N) result blocks, see RESULT LAYOUT below
   */
  /*      S  1 x 7  [avg_corrh avg_corr1 avg_corr2 l k N h_max] */
  /*  */
  /*    SETTINGS (index: name) */
  /*      1 p | 2 h_max | 3 monthly | 4 proxy_first | 5 trend | 6 ps_ld */
  /*      7 leads | 8 sign_asymmetry | 9 normalize | 10 iv | 11 smoothing */
  /*      12 impact_prior | 13 prior_only | 14 seed | 15 N0 | 16 MM */
  /*      17 progress_every */
  /*  */
  /*    RESULT LAYOUT (column blocks of R, in order; w = l*N) */
  /*      LP point, LP lower, LP upper                       3 blocks of width w
   */
  /*      BLP mean, BLP median, BLP lower, BLP upper         4 blocks of width w
   */
  /*      SC1 mean/lower/upper, SC2 ..., SC5 ...             9 blocks of width N
   */
  /*      Compare (positive vs negative shock) mean/lo/up    3 blocks of width N
   */
  /*                                                       (zeros unless l = 2)
   */
  /*  Settings */
  sign_asymmetry = (settings[7] != 0.0);
  prior_only = (settings[12] != 0.0);
  rng(settings[13]);
  /*  run script: rng(seed) before any estimation */
  N = endog->size[1];
  /*  Shock series and sign asymmetry (run script lines 67-78) */
  emxInitStruct_struct_T(&expl_temp);
  expl_temp.norm_sign.size[0] = 1;
  expl_temp.norm_sign.data[0] = 1.0;
  emxInit_real_T(&shock_series, 2);
  input_sizes_idx_1 = shock->size[0];
  loop_ub = shock_series->size[0] * shock_series->size[1];
  shock_series->size[0] = shock->size[0];
  shock_series->size[1] = 1;
  emxEnsureCapacity_real_T(shock_series, loop_ub);
  shock_series_data = shock_series->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    shock_series_data[i] = shock_data[i];
  }
  emxInit_real_T(&dummies1, 1);
  emxInit_real_T(&y, 1);
  emxInit_boolean_T(&b_expl_temp, 1);
  if (sign_asymmetry) {
    expl_temp.norm_sign.size[0] = 2;
    dv[0] = 0.0;
    dv[1] = 1.0;
    r = _mm_loadu_pd(&dv[0]);
    _mm_storeu_pd(
        &expl_temp.norm_sign.data[0],
        _mm_add_pd(_mm_mul_pd(_mm_set1_pd(-2.0), r), _mm_set1_pd(1.0)));
    loop_ub = b_expl_temp->size[0];
    b_expl_temp->size[0] = shock->size[0];
    emxEnsureCapacity_boolean_T(b_expl_temp, loop_ub);
    expl_temp_data = b_expl_temp->data;
    for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
      expl_temp_data[b_i] = (shock_data[b_i] > 0.0);
    }
    emxInit_boolean_T(&r1, 1);
    loop_ub = r1->size[0];
    r1->size[0] = shock->size[0];
    emxEnsureCapacity_boolean_T(r1, loop_ub);
    r2 = r1->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      r2[i] = (shock_data[i] < 0.0);
    }
    loop_ub = dummies1->size[0];
    dummies1->size[0] = shock->size[0];
    emxEnsureCapacity_real_T(dummies1, loop_ub);
    dummies1_data = dummies1->data;
    loop_ub = y->size[0];
    y->size[0] = shock->size[0];
    emxEnsureCapacity_real_T(y, loop_ub);
    y_data = y->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      dummies1_data[i] = shock_data[i] * (double)expl_temp_data[i];
      y_data[i] = -(shock_data[i] * (double)r2[i]);
    }
    emxFree_boolean_T(&r1);
    if (y->size[0] != dummies1->size[0]) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    loop_ub = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = shock->size[0];
    shock_series->size[1] = 2;
    emxEnsureCapacity_real_T(shock_series, loop_ub);
    shock_series_data = shock_series->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      shock_series_data[i] = dummies1_data[i];
      shock_series_data[i + shock_series->size[0]] = y_data[i];
    }
  }
  if (rtIsNaN(settings[9])) {
    rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (settings[9] != 0.0) {
    if (sign_asymmetry) {
      l = 2;
    } else {
      l = 1;
    }
  } else {
    l = shock_series->size[1];
  }
  /*  Data inputs not exposed in the web tool (run script lines 52-65) */
  b_loop_ub = endog->size[0];
  input_sizes_idx_1 = dummies1->size[0];
  dummies1->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(dummies1, input_sizes_idx_1);
  dummies1_data = dummies1->data;
  for (i = 0; i < b_loop_ub; i++) {
    dummies1_data[i] = 0.0;
  }
  /*  The code tests for block exogenous controls with `if bx ~= 0`, which is */
  /*  true only when EVERY element is nonzero. Shift any column containing an */
  /*  exact zero by a constant: the regressions include an intercept (and long
   */
  /*  differences cancel constants), so the estimates are unchanged. */
  loop_ub = expl_temp.block_exogenous_controls->size[0] *
            expl_temp.block_exogenous_controls->size[1];
  expl_temp.block_exogenous_controls->size[0] = bx->size[0];
  w = bx->size[1];
  expl_temp.block_exogenous_controls->size[1] = bx->size[1];
  emxEnsureCapacity_real_T(expl_temp.block_exogenous_controls, loop_ub);
  loop_ub = bx->size[0] * bx->size[1];
  for (b_i = 0; b_i < loop_ub; b_i++) {
    expl_temp.block_exogenous_controls->data[b_i] = bx_data[b_i];
  }
  emxInit_real_T(&c_expl_temp, 1);
  for (j = 0; j < w; j++) {
    if (j + 1 > expl_temp.block_exogenous_controls->size[1]) {
      rtDynamicBoundsError(
          j + 1, 1, expl_temp.block_exogenous_controls->size[1], &g_emlrtBCI);
    }
    b_input_sizes_idx_1 = expl_temp.block_exogenous_controls->size[0];
    c_input_sizes_idx_1 = b_expl_temp->size[0];
    b_expl_temp->size[0] = expl_temp.block_exogenous_controls->size[0];
    emxEnsureCapacity_boolean_T(b_expl_temp, c_input_sizes_idx_1);
    expl_temp_data = b_expl_temp->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      expl_temp_data[i] =
          (expl_temp.block_exogenous_controls
               ->data[i + expl_temp.block_exogenous_controls->size[0] * j] ==
           0.0);
    }
    if (any(b_expl_temp)) {
      if (j + 1 > expl_temp.block_exogenous_controls->size[1]) {
        rtDynamicBoundsError(
            j + 1, 1, expl_temp.block_exogenous_controls->size[1], &h_emlrtBCI);
      }
      rtSubAssignSizeCheck(&expl_temp.block_exogenous_controls->size[0], 1,
                           &expl_temp.block_exogenous_controls->size[0], 1,
                           &b_emlrtECI);
      if (j + 1 > expl_temp.block_exogenous_controls->size[1]) {
        rtDynamicBoundsError(
            j + 1, 1, expl_temp.block_exogenous_controls->size[1], &i_emlrtBCI);
      }
      c_input_sizes_idx_1 = c_expl_temp->size[0];
      c_expl_temp->size[0] = expl_temp.block_exogenous_controls->size[0];
      emxEnsureCapacity_real_T(c_expl_temp, c_input_sizes_idx_1);
      shock_series_data = c_expl_temp->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        shock_series_data[i] =
            expl_temp.block_exogenous_controls
                ->data[i + expl_temp.block_exogenous_controls->size[0] * j];
      }
      b_abs(c_expl_temp, y);
      maxval = maximum(y);
      maxval *= 2.0;
      loop_ub = (expl_temp.block_exogenous_controls->size[0] / 2) << 1;
      input_sizes_idx_1 = loop_ub - 2;
      for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
        r = _mm_loadu_pd(
            &expl_temp.block_exogenous_controls
                 ->data[b_i + expl_temp.block_exogenous_controls->size[0] * j]);
        _mm_storeu_pd(
            &expl_temp.block_exogenous_controls
                 ->data[b_i + expl_temp.block_exogenous_controls->size[0] * j],
            _mm_add_pd(_mm_add_pd(r, _mm_set1_pd(maxval)), _mm_set1_pd(1.0)));
      }
      for (b_i = loop_ub; b_i < b_input_sizes_idx_1; b_i++) {
        expl_temp.block_exogenous_controls
            ->data[b_i + expl_temp.block_exogenous_controls->size[0] * j] =
            (expl_temp.block_exogenous_controls
                 ->data[b_i + expl_temp.block_exogenous_controls->size[0] * j] +
             maxval) +
            1.0;
      }
    }
  }
  emxFree_boolean_T(&b_expl_temp);
  /*  Global settings (run script lines 104-137) */
  c_level = 0.68;
  if (prior_only) {
    c_level = 0.99;
  }
  /*  Priors (run script lines 140-186) */
  if (settings[2] != 0.0) {
    avg_corrhmm = 0.999;
    opts_peak = 18;
    opts_base = 20;
  } else {
    avg_corrhmm = 0.99;
    opts_peak = 6;
    opts_base = 12;
  }
  c_loop_ub = sign_restr_size[0];
  b_sign_restr_size = sign_restr_size[0];
  for (i = 0; i < c_loop_ub; i++) {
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
  /*  Classical LP (run script lines 195-216) */
  emxInit_real_T(&irfs, 2);
  emxInit_real_T(&ses, 2);
  emxInit_real_T(&irfmm_compare, 2);
  emxInitStruct_struct_T1(&d_expl_temp);
  CLP_fcn(endog, expl_temp.block_exogenous_controls, shock_series, l, dummies1,
          dummies1, expl_temp.norm_sign.data, expl_temp.norm_sign.size[0],
          settings[9], settings[1], settings[0], settings[5], settings[6],
          settings[5], settings[4], irfs, ses, d_expl_temp.irfmm,
          irfmm_compare);
  ses_data = ses->data;
  irfs_data = irfs->data;
  if (settings[8] == 1.0) {
    for (i = 0; i < l; i++) {
      if (irfs->size[0] < 1) {
        rtDynamicBoundsError(1, 1, irfs->size[0], &j_emlrtBCI);
      }
      if (i + 1 > irfs->size[1]) {
        rtDynamicBoundsError(i + 1, 1, irfs->size[1], &k_emlrtBCI);
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(2, 1, l, &l_emlrtBCI);
      }
      normalize_factor_data[i] = irfs_data[irfs->size[0] * i];
    }
    for (i = 0; i < N; i++) {
      for (j = 0; j < l; j++) {
        b_input_sizes_idx_1 = (i * l + j) + 1;
        if (b_input_sizes_idx_1 > irfs->size[1]) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, irfs->size[1],
                               &m_emlrtBCI);
        }
        if (j + 1 > expl_temp.norm_sign.size[0]) {
          rtDynamicBoundsError(j + 1, 1, expl_temp.norm_sign.size[0],
                               &n_emlrtBCI);
        }
        if (b_input_sizes_idx_1 > irfs->size[1]) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, irfs->size[1],
                               &o_emlrtBCI);
        }
        input_sizes_idx_1 = irfs->size[0];
        loop_ub = y->size[0];
        y->size[0] = irfs->size[0];
        emxEnsureCapacity_real_T(y, loop_ub);
        y_data = y->data;
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          y_data[b_i] =
              irfs_data[b_i + irfs->size[0] * (b_input_sizes_idx_1 - 1)];
        }
        maxval = expl_temp.norm_sign.data[j];
        if (j + 1 > l) {
          rtDynamicBoundsError(2, 1, l, &p_emlrtBCI);
        }
        normalize_factor = normalize_factor_data[j];
        loop_ub = (y->size[0] / 2) << 1;
        c_input_sizes_idx_1 = loop_ub - 2;
        for (b_i = 0; b_i <= c_input_sizes_idx_1; b_i += 2) {
          _mm_storeu_pd(&y_data[b_i],
                        _mm_div_pd(_mm_mul_pd(_mm_set1_pd(maxval),
                                              _mm_loadu_pd(&y_data[b_i])),
                                   _mm_set1_pd(normalize_factor)));
        }
        for (b_i = loop_ub; b_i < input_sizes_idx_1; b_i++) {
          y_data[b_i] = maxval * y_data[b_i] / normalize_factor;
        }
        rtSubAssignSizeCheck(&irfs->size[0], 1, &y->size[0], 1, &c_emlrtECI);
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          irfs_data[b_i + irfs->size[0] * (b_input_sizes_idx_1 - 1)] =
              y_data[b_i];
        }
        if (b_input_sizes_idx_1 > ses->size[1]) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, ses->size[1],
                               &q_emlrtBCI);
        }
        if (j + 1 > l) {
          rtDynamicBoundsError(2, 1, l, &r_emlrtBCI);
        }
        maxval = fabs(normalize_factor_data[j]);
        if (b_input_sizes_idx_1 > ses->size[1]) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, ses->size[1],
                               &s_emlrtBCI);
        }
        input_sizes_idx_1 = ses->size[0];
        loop_ub = dummies1->size[0];
        dummies1->size[0] = ses->size[0];
        emxEnsureCapacity_real_T(dummies1, loop_ub);
        dummies1_data = dummies1->data;
        loop_ub = (ses->size[0] / 2) << 1;
        w = loop_ub - 2;
        for (b_i = 0; b_i <= w; b_i += 2) {
          r = _mm_loadu_pd(
              &ses_data[b_i + ses->size[0] * (b_input_sizes_idx_1 - 1)]);
          _mm_storeu_pd(&dummies1_data[b_i],
                        _mm_div_pd(r, _mm_set1_pd(maxval)));
        }
        for (b_i = loop_ub; b_i < input_sizes_idx_1; b_i++) {
          dummies1_data[b_i] =
              ses_data[b_i + ses->size[0] * (b_input_sizes_idx_1 - 1)] / maxval;
        }
        rtSubAssignSizeCheck(&ses->size[0], 1, &dummies1->size[0], 1,
                             &d_emlrtECI);
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          ses_data[b_i + ses->size[0] * (b_input_sizes_idx_1 - 1)] =
              dummies1_data[b_i];
        }
        if (ses->size[0] < 1) {
          rtDynamicBoundsError(1, 1, ses->size[0], &t_emlrtBCI);
        }
        if (j + 1 > ses->size[1]) {
          rtDynamicBoundsError(j + 1, 1, ses->size[1], &u_emlrtBCI);
        }
        ses_data[ses->size[0] * j] = 0.0;
      }
    }
  }
  maxval = norminv(1.0 - (1.0 - c_level) / 2.0);
  loop_ub = ses->size[0] * ses->size[1];
  c_input_sizes_idx_1 = (loop_ub / 2) << 1;
  input_sizes_idx_1 = c_input_sizes_idx_1 - 2;
  for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
    _mm_storeu_pd(&ses_data[b_i], _mm_mul_pd(_mm_set1_pd(maxval),
                                             _mm_loadu_pd(&ses_data[b_i])));
  }
  for (b_i = c_input_sizes_idx_1; b_i < loop_ub; b_i++) {
    ses_data[b_i] *= maxval;
  }
  if ((irfs->size[0] != ses->size[0]) &&
      ((irfs->size[0] != 1) && (ses->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[0], ses->size[0], &e_emlrtECI);
  }
  if ((irfs->size[1] != ses->size[1]) &&
      ((irfs->size[1] != 1) && (ses->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[1], ses->size[1], &f_emlrtECI);
  }
  emxInit_real_T(&irfs_lower, 2);
  if ((irfs->size[0] == ses->size[0]) && (irfs->size[1] == ses->size[1])) {
    loop_ub = irfs_lower->size[0] * irfs_lower->size[1];
    irfs_lower->size[0] = irfs->size[0];
    irfs_lower->size[1] = irfs->size[1];
    emxEnsureCapacity_real_T(irfs_lower, loop_ub);
    irfs_lower_data = irfs_lower->data;
    loop_ub = irfs->size[0] * irfs->size[1];
    input_sizes_idx_1 = (loop_ub / 2) << 1;
    b_input_sizes_idx_1 = input_sizes_idx_1 - 2;
    for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
      _mm_storeu_pd(&irfs_lower_data[b_i],
                    _mm_sub_pd(_mm_loadu_pd(&irfs_data[b_i]),
                               _mm_loadu_pd(&ses_data[b_i])));
    }
    for (b_i = input_sizes_idx_1; b_i < loop_ub; b_i++) {
      irfs_lower_data[b_i] = irfs_data[b_i] - ses_data[b_i];
    }
  } else {
    minus(irfs_lower, irfs, ses);
    irfs_lower_data = irfs_lower->data;
  }
  if ((irfs->size[0] != ses->size[0]) &&
      ((irfs->size[0] != 1) && (ses->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[0], ses->size[0], &g_emlrtECI);
  }
  if ((irfs->size[1] != ses->size[1]) &&
      ((irfs->size[1] != 1) && (ses->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[1], ses->size[1], &h_emlrtECI);
  }
  if ((irfs->size[0] == ses->size[0]) && (irfs->size[1] == ses->size[1])) {
    w = irfs->size[0] * irfs->size[1];
    loop_ub = ses->size[0] * ses->size[1];
    ses->size[0] = irfs->size[0];
    ses->size[1] = irfs->size[1];
    emxEnsureCapacity_real_T(ses, loop_ub);
    ses_data = ses->data;
    loop_ub = (w / 2) << 1;
    input_sizes_idx_1 = loop_ub - 2;
    for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
      _mm_storeu_pd(&ses_data[b_i], _mm_add_pd(_mm_loadu_pd(&irfs_data[b_i]),
                                               _mm_loadu_pd(&ses_data[b_i])));
    }
    for (b_i = loop_ub; b_i < w; b_i++) {
      ses_data[b_i] += irfs_data[b_i];
    }
  } else {
    plus(ses, irfs);
    ses_data = ses->data;
  }
  /*  Bayesian LP (run script lines 223-288) */
  expl_temp.print_every = settings[16];
  expl_temp.MM = settings[15];
  expl_temp.N0 = settings[14];
  expl_temp.prior_only = prior_only;
  expl_temp.sign_restrictions.size[0] = sign_restr_size[0];
  if (c_loop_ub - 1 >= 0) {
    memcpy(&expl_temp.sign_restrictions.data[0], &sign_restr_data[0],
           (unsigned int)c_loop_ub * sizeof(double));
  }
  expl_temp.sign_lag = opts_sign_lag;
  expl_temp.impact_prior = settings[11];
  expl_temp.proxy_first = settings[3];
  expl_temp.prior_iv = settings[11];
  expl_temp.base = opts_base;
  expl_temp.peak = opts_peak;
  expl_temp.gamma_lr = avg_corrhmm;
  expl_temp.smoothing = settings[10];
  expl_temp.leads = settings[6];
  expl_temp.scc_origin[0] = 's';
  expl_temp.scc_origin[1] = 'a';
  expl_temp.scc_origin[2] = 'm';
  expl_temp.scc_origin[3] = 'e';
  expl_temp.trend = settings[4];
  expl_temp.ps = settings[5];
  expl_temp.ld = settings[5];
  expl_temp.c_level = c_level;
  expl_temp.iv = settings[9];
  expl_temp.h_max = settings[1];
  expl_temp.p = settings[0];
  input_sizes_idx_1 = expl_temp.dummies2->size[0];
  expl_temp.dummies2->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies2, input_sizes_idx_1);
  input_sizes_idx_1 = expl_temp.dummies1->size[0];
  expl_temp.dummies1->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies1, input_sizes_idx_1);
  for (i = 0; i < b_loop_ub; i++) {
    expl_temp.dummies2->data[i] = 0.0;
    expl_temp.dummies1->data[i] = 0.0;
  }
  expl_temp_tmp = l;
  expl_temp.l = l;
  BLP_gibbs_linear_core(endog, shock_series, &expl_temp, &d_expl_temp);
  /*  Normalization of BLP draws (run script lines 298-318) */
  if (settings[8] == 1.0) {
    w = d_expl_temp.irfmm->size[0];
    for (b_i = 0; b_i < l; b_i++) {
      if (b_i + 1 > d_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(b_i + 1, 1, d_expl_temp.irfmm->size[1],
                             &v_emlrtBCI);
      }
      loop_ub = c_expl_temp->size[0];
      c_expl_temp->size[0] = w;
      emxEnsureCapacity_real_T(c_expl_temp, loop_ub);
      shock_series_data = c_expl_temp->data;
      for (i = 0; i < w; i++) {
        shock_series_data[i] =
            d_expl_temp.irfmm->data[i + d_expl_temp.irfmm->size[0] * b_i];
      }
      if (b_i + 1 > l) {
        rtDynamicBoundsError(2, 1, l, &w_emlrtBCI);
      }
      normalize_factor_b_data[b_i] = mean(c_expl_temp);
    }
    b_input_sizes_idx_1 = (int)(settings[1] + 1.0);
    if (settings[1] != settings[1]) {
      rtIntegerError(settings[1], &emlrtDCI);
    }
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (j = 0; j < N; j++) {
        for (c_i = 0; c_i < l; c_i++) {
          c_input_sizes_idx_1 = ((i * N + j) * l + c_i) + 1;
          sign_asymmetry = ((c_input_sizes_idx_1 < 1) ||
                            (c_input_sizes_idx_1 > d_expl_temp.irfmm->size[1]));
          if (sign_asymmetry) {
            rtDynamicBoundsError(c_input_sizes_idx_1, 1,
                                 d_expl_temp.irfmm->size[1], &x_emlrtBCI);
          }
          if (c_i + 1 > expl_temp.norm_sign.size[0]) {
            rtDynamicBoundsError(c_i + 1, 1, expl_temp.norm_sign.size[0],
                                 &y_emlrtBCI);
          }
          loop_ub = y->size[0];
          y->size[0] = w;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (b_i = 0; b_i < w; b_i++) {
            y_data[b_i] =
                d_expl_temp.irfmm->data[b_i + d_expl_temp.irfmm->size[0] *
                                                  (c_input_sizes_idx_1 - 1)];
          }
          maxval = expl_temp.norm_sign.data[c_i];
          if (c_i + 1 > l) {
            rtDynamicBoundsError(2, 1, l, &ab_emlrtBCI);
          }
          normalize_factor = normalize_factor_b_data[c_i];
          loop_ub = (y->size[0] / 2) << 1;
          input_sizes_idx_1 = loop_ub - 2;
          for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
            _mm_storeu_pd(&y_data[b_i],
                          _mm_div_pd(_mm_mul_pd(_mm_set1_pd(maxval),
                                                _mm_loadu_pd(&y_data[b_i])),
                                     _mm_set1_pd(normalize_factor)));
          }
          for (b_i = loop_ub; b_i < w; b_i++) {
            y_data[b_i] = maxval * y_data[b_i] / normalize_factor;
          }
          rtSubAssignSizeCheck(&w, 1, &y->size[0], 1, &i_emlrtECI);
          for (b_i = 0; b_i < w; b_i++) {
            d_expl_temp.irfmm->data[b_i + d_expl_temp.irfmm->size[0] *
                                              (c_input_sizes_idx_1 - 1)] =
                y_data[b_i];
          }
        }
      }
    }
    for (i = 0; i < l; i++) {
      if (i + 1 > d_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, d_expl_temp.irfmm->size[1],
                             &bb_emlrtBCI);
      }
      if (i + 1 > expl_temp.norm_sign.size[0]) {
        rtDynamicBoundsError(i + 1, 1, expl_temp.norm_sign.size[0],
                             &cb_emlrtBCI);
      }
      rtSubAssignSizeCheck(&w, 1, &w, 1, &j_emlrtECI);
      for (b_i = 0; b_i < w; b_i++) {
        d_expl_temp.irfmm->data[b_i + d_expl_temp.irfmm->size[0] * i] =
            expl_temp.norm_sign.data[i];
      }
    }
  }
  emxFree_real_T(&c_expl_temp);
  /*  Posterior moments (run script lines 320-346); moments are per column, so
   */
  /*  only the IRF columns are needed */
  w = l * endog->size[1];
  emxInit_real_T(&pm, 2);
  moments_fcn(d_expl_temp.irfmm, c_level, pm);
  shock_series_data = pm->data;
  if (!(settings[1] + 1.0 >= 0.0)) {
    rtNonNegativeError(settings[1] + 1.0, &b_emlrtDCI);
  }
  opts_peak = (int)floor(settings[1] + 1.0);
  if (settings[1] + 1.0 != opts_peak) {
    rtIntegerError(settings[1] + 1.0, &c_emlrtDCI);
  }
  emxInit_real_T(&B_mean, 2);
  opts_sign_lag = (int)(settings[1] + 1.0);
  input_sizes_idx_1 = B_mean->size[0] * B_mean->size[1];
  B_mean->size[0] = (int)(settings[1] + 1.0);
  B_mean->size[1] = w;
  emxEnsureCapacity_real_T(B_mean, input_sizes_idx_1);
  B_mean_data = B_mean->data;
  loop_ub = (int)(settings[1] + 1.0) * w;
  for (i = 0; i < loop_ub; i++) {
    B_mean_data[i] = 0.0;
  }
  if (settings[1] + 1.0 != opts_peak) {
    rtIntegerError(settings[1] + 1.0, &d_emlrtDCI);
  }
  emxInit_real_T(&B_med, 2);
  c_input_sizes_idx_1 = B_med->size[0] * B_med->size[1];
  B_med->size[0] = opts_sign_lag;
  B_med->size[1] = w;
  emxEnsureCapacity_real_T(B_med, c_input_sizes_idx_1);
  B_med_data = B_med->data;
  for (i = 0; i < loop_ub; i++) {
    B_med_data[i] = 0.0;
  }
  emxInit_real_T(&B_lo, 2);
  c_input_sizes_idx_1 = B_lo->size[0] * B_lo->size[1];
  B_lo->size[0] = opts_sign_lag;
  B_lo->size[1] = w;
  emxEnsureCapacity_real_T(B_lo, c_input_sizes_idx_1);
  B_lo_data = B_lo->data;
  for (i = 0; i < loop_ub; i++) {
    B_lo_data[i] = 0.0;
  }
  emxInit_real_T(&B_hi, 2);
  c_input_sizes_idx_1 = B_hi->size[0] * B_hi->size[1];
  B_hi->size[0] = opts_sign_lag;
  B_hi->size[1] = w;
  emxEnsureCapacity_real_T(B_hi, c_input_sizes_idx_1);
  B_hi_data = B_hi->data;
  for (i = 0; i < loop_ub; i++) {
    B_hi_data[i] = 0.0;
  }
  if (settings[1] != settings[1]) {
    rtIntegerError(settings[1], &e_emlrtDCI);
  }
  emxInit_real_T(&b_y, 2);
  b_y_data = b_y->data;
  if ((int)(settings[1] + 1.0) - 1 >= 0) {
    if (w < 1) {
      b_y->size[0] = 1;
      b_y->size[1] = 0;
    } else {
      loop_ub = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = w;
      emxEnsureCapacity_real_T(b_y, loop_ub);
      b_y_data = b_y->data;
      loop_ub = w - 1;
      input_sizes_idx_1 = (w / 2) << 1;
      c_input_sizes_idx_1 = input_sizes_idx_1 - 2;
      for (i = 0; i <= c_input_sizes_idx_1; i += 2) {
        dv[0] = i;
        dv[1] = (double)i + 1.0;
        r = _mm_loadu_pd(&dv[0]);
        _mm_storeu_pd(&b_y_data[i], _mm_add_pd(r, _mm_set1_pd(1.0)));
      }
      for (i = input_sizes_idx_1; i <= loop_ub; i++) {
        b_y_data[i] = (double)i + 1.0;
      }
    }
    b_pm = pm->size[0];
    d_loop_ub = b_y->size[1];
  }
  for (j = 0; j < opts_sign_lag; j++) {
    int tmp_data[10];
    if ((j + 1 < 1) || (j + 1 > opts_sign_lag)) {
      rtDynamicBoundsError(j + 1, 1, opts_sign_lag, &db_emlrtBCI);
    }
    if (pm->size[1] < 1) {
      rtDynamicBoundsError(1, 1, pm->size[1], &eb_emlrtBCI);
    }
    loop_ub = w * j;
    for (b_i = 0; b_i < d_loop_ub; b_i++) {
      c_input_sizes_idx_1 = (int)b_y_data[b_i] + loop_ub;
      if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > b_pm)) {
        rtDynamicBoundsError(c_input_sizes_idx_1, 1, b_pm, &fb_emlrtBCI);
      }
      tmp_data[b_i] = c_input_sizes_idx_1;
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &k_emlrtECI);
    for (i = 0; i < w; i++) {
      B_mean_data[j + B_mean->size[0] * i] = shock_series_data[tmp_data[i] - 1];
    }
    if (pm->size[1] < 3) {
      rtDynamicBoundsError(3, 1, pm->size[1], &gb_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &l_emlrtECI);
    for (i = 0; i < w; i++) {
      B_med_data[j + B_med->size[0] * i] =
          shock_series_data[(tmp_data[i] + pm->size[0] * 2) - 1];
    }
    if (pm->size[1] < 4) {
      rtDynamicBoundsError(4, 1, pm->size[1], &hb_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &m_emlrtECI);
    for (i = 0; i < w; i++) {
      B_lo_data[j + B_lo->size[0] * i] =
          shock_series_data[(tmp_data[i] + pm->size[0] * 3) - 1];
    }
    if (pm->size[1] < 5) {
      rtDynamicBoundsError(5, 1, pm->size[1], &ib_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &n_emlrtECI);
    for (i = 0; i < w; i++) {
      B_hi_data[j + B_hi->size[0] * i] =
          shock_series_data[(tmp_data[i] + pm->size[0] * 4) - 1];
    }
  }
  /*  Serial correlation diagnostics (run script lines 348-352, 547-601) */
  emxInit_real_T(&sc1_lo, 2);
  emxInit_real_T(&sc1_hi, 2);
  sc_moments(d_expl_temp.corrmm, endog->size[1], settings[1],
             expl_temp.block_exogenous_controls, sc1_lo, sc1_hi);
  sc1_hi_data = sc1_hi->data;
  sc1_lo_data = sc1_lo->data;
  emxInit_real_T(&sc2_pe, 2);
  emxInit_real_T(&sc2_lo, 2);
  emxInit_real_T(&sc2_hi, 2);
  sc_moments(d_expl_temp.corr2mm, endog->size[1], settings[1], sc2_pe, sc2_lo,
             sc2_hi);
  sc2_hi_data = sc2_hi->data;
  sc2_lo_data = sc2_lo->data;
  sc2_pe_data = sc2_pe->data;
  emxInit_real_T(&sc5_pe, 2);
  emxInit_real_T(&sc5_lo, 2);
  emxInit_real_T(&sc5_hi, 2);
  sc_moments(d_expl_temp.corr5mm, endog->size[1], settings[1], sc5_pe, sc5_lo,
             sc5_hi);
  sc5_hi_data = sc5_hi->data;
  sc5_lo_data = sc5_lo->data;
  sc5_pe_data = sc5_pe->data;
  b_mean(d_expl_temp.corrhmm, b_y);
  avg_corrhmm = c_mean(b_y);
  b_mean(d_expl_temp.corrmm, b_y);
  avg_corrmm = c_mean(b_y);
  loop_ub = (endog->size[1] << 1) + 1;
  if (loop_ub > d_expl_temp.corr2mm->size[1]) {
    b_input_sizes_idx_1 = 0;
    input_sizes_idx_1 = 0;
  } else {
    if (loop_ub > d_expl_temp.corr2mm->size[1]) {
      rtDynamicBoundsError(loop_ub, 1, d_expl_temp.corr2mm->size[1],
                           &ub_emlrtBCI);
    }
    b_input_sizes_idx_1 = loop_ub - 1;
    if (d_expl_temp.corr2mm->size[1] < 1) {
      rtDynamicBoundsError(d_expl_temp.corr2mm->size[1], 1,
                           d_expl_temp.corr2mm->size[1], &vb_emlrtBCI);
    }
    input_sizes_idx_1 = d_expl_temp.corr2mm->size[1];
  }
  w = d_expl_temp.corr2mm->size[0];
  c_input_sizes_idx_1 = irfmm_compare->size[0] * irfmm_compare->size[1];
  irfmm_compare->size[0] = d_expl_temp.corr2mm->size[0];
  loop_ub = input_sizes_idx_1 - b_input_sizes_idx_1;
  irfmm_compare->size[1] = loop_ub;
  emxEnsureCapacity_real_T(irfmm_compare, c_input_sizes_idx_1);
  shock_series_data = irfmm_compare->data;
  for (i = 0; i < loop_ub; i++) {
    for (b_i = 0; b_i < w; b_i++) {
      shock_series_data[b_i + irfmm_compare->size[0] * i] =
          d_expl_temp.corr2mm->data[b_i + d_expl_temp.corr2mm->size[0] *
                                              (b_input_sizes_idx_1 + i)];
    }
  }
  b_mean(irfmm_compare, b_y);
  b_y_data = b_y->data;
  avg_corr2mm = c_mean(b_y);
  /*  Positive vs negative shock comparison (run script lines 690-720) */
  if (settings[1] + 1.0 != opts_peak) {
    rtIntegerError(settings[1] + 1.0, &f_emlrtDCI);
  }
  emxInit_real_T(&C_mean, 2);
  input_sizes_idx_1 = C_mean->size[0] * C_mean->size[1];
  C_mean->size[0] = opts_sign_lag;
  C_mean->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_mean, input_sizes_idx_1);
  C_mean_data = C_mean->data;
  c_input_sizes_idx_1 = (int)(settings[1] + 1.0) * endog->size[1];
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    C_mean_data[i] = 0.0;
  }
  emxInit_real_T(&C_lo, 2);
  loop_ub = C_lo->size[0] * C_lo->size[1];
  C_lo->size[0] = opts_sign_lag;
  C_lo->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_lo, loop_ub);
  C_lo_data = C_lo->data;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    C_lo_data[i] = 0.0;
  }
  emxInit_real_T(&C_hi, 2);
  loop_ub = C_hi->size[0] * C_hi->size[1];
  C_hi->size[0] = opts_sign_lag;
  C_hi->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_hi, loop_ub);
  C_hi_data = C_hi->data;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    C_hi_data[i] = 0.0;
  }
  if (l == 2) {
    unsigned int col;
    maxval = (double)endog->size[1] * (settings[1] + 1.0);
    if (!(maxval >= 0.0)) {
      rtNonNegativeError(maxval, &g_emlrtDCI);
    }
    if (maxval != (int)floor(maxval)) {
      rtIntegerError(maxval, &h_emlrtDCI);
    }
    b_input_sizes_idx_1 = d_expl_temp.irfmm->size[0];
    input_sizes_idx_1 = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = d_expl_temp.irfmm->size[0];
    irfmm_compare->size[1] = (int)maxval;
    emxEnsureCapacity_real_T(irfmm_compare, input_sizes_idx_1);
    shock_series_data = irfmm_compare->data;
    loop_ub = d_expl_temp.irfmm->size[0] * (int)maxval;
    for (i = 0; i < loop_ub; i++) {
      shock_series_data[i] = 0.0;
    }
    col = 0U;
    for (j = 0; j < opts_sign_lag; j++) {
      for (c_i = 0; c_i < N; c_i++) {
        col++;
        w = (j * N + c_i) << 1;
        if ((w + 1 < 1) || (w + 1 > d_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(w + 1, 1, d_expl_temp.irfmm->size[1],
                               &jb_emlrtBCI);
        }
        loop_ub = y->size[0];
        y->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(y, loop_ub);
        y_data = y->data;
        for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
          y_data[b_i] =
              d_expl_temp.irfmm->data[b_i + d_expl_temp.irfmm->size[0] * w];
        }
        maxval = expl_temp.norm_sign.data[0];
        c_input_sizes_idx_1 = (y->size[0] / 2) << 1;
        loop_ub = c_input_sizes_idx_1 - 2;
        for (i = 0; i <= loop_ub; i += 2) {
          _mm_storeu_pd(&y_data[i], _mm_mul_pd(_mm_set1_pd(maxval),
                                               _mm_loadu_pd(&y_data[i])));
        }
        for (i = c_input_sizes_idx_1; i < b_input_sizes_idx_1; i++) {
          y_data[i] *= maxval;
        }
        if (expl_temp.norm_sign.size[0] < 2) {
          rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0], &kb_emlrtBCI);
        }
        if ((w + 2 < 1) || (w + 2 > d_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(w + 2, 1, d_expl_temp.irfmm->size[1],
                               &lb_emlrtBCI);
        }
        input_sizes_idx_1 = dummies1->size[0];
        dummies1->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(dummies1, input_sizes_idx_1);
        dummies1_data = dummies1->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          dummies1_data[i] =
              d_expl_temp.irfmm->data[i + d_expl_temp.irfmm->size[0] * (w + 1)];
        }
        maxval = expl_temp.norm_sign.data[1];
        input_sizes_idx_1 = c_input_sizes_idx_1 - 2;
        for (i = 0; i <= input_sizes_idx_1; i += 2) {
          _mm_storeu_pd(
              &dummies1_data[i],
              _mm_mul_pd(_mm_set1_pd(maxval), _mm_loadu_pd(&dummies1_data[i])));
        }
        for (i = c_input_sizes_idx_1; i < b_input_sizes_idx_1; i++) {
          dummies1_data[i] *= maxval;
        }
        if (y->size[0] != dummies1->size[0]) {
          rtSizeEq1DError(y->size[0], dummies1->size[0], &o_emlrtECI);
        }
        if (((int)col < 1) || ((int)col > irfmm_compare->size[1])) {
          rtDynamicBoundsError((int)col, 1, irfmm_compare->size[1],
                               &mb_emlrtBCI);
        }
        loop_ub = irfmm_compare->size[0];
        rtSubAssignSizeCheck(&irfmm_compare->size[0], 1, &y->size[0], 1,
                             &p_emlrtECI);
        input_sizes_idx_1 = (irfmm_compare->size[0] / 2) << 1;
        c_input_sizes_idx_1 = input_sizes_idx_1 - 2;
        for (i = 0; i <= c_input_sizes_idx_1; i += 2) {
          _mm_storeu_pd(
              &shock_series_data[i + irfmm_compare->size[0] * ((int)col - 1)],
              _mm_sub_pd(_mm_loadu_pd(&y_data[i]),
                         _mm_loadu_pd(&dummies1_data[i])));
        }
        for (i = input_sizes_idx_1; i < loop_ub; i++) {
          shock_series_data[i + irfmm_compare->size[0] * ((int)col - 1)] =
              y_data[i] - dummies1_data[i];
        }
      }
    }
    moments_fcn(irfmm_compare, c_level, pm);
    shock_series_data = pm->data;
    if ((int)(settings[1] + 1.0) - 1 >= 0) {
      if (endog->size[1] < 1) {
        b_y->size[0] = 1;
        b_y->size[1] = 0;
      } else {
        c_input_sizes_idx_1 = b_y->size[0] * b_y->size[1];
        b_y->size[0] = 1;
        b_y->size[1] = endog->size[1];
        emxEnsureCapacity_real_T(b_y, c_input_sizes_idx_1);
        b_y_data = b_y->data;
        c_input_sizes_idx_1 = endog->size[1] - 1;
        input_sizes_idx_1 = (endog->size[1] / 2) << 1;
        loop_ub = input_sizes_idx_1 - 2;
        for (i = 0; i <= loop_ub; i += 2) {
          dv[0] = i;
          dv[1] = i + 1;
          r = _mm_loadu_pd(&dv[0]);
          _mm_storeu_pd(&b_y_data[i], _mm_add_pd(r, _mm_set1_pd(1.0)));
        }
        for (i = input_sizes_idx_1; i <= c_input_sizes_idx_1; i++) {
          b_y_data[i] = (double)i + 1.0;
        }
      }
      e_loop_ub = b_y->size[1];
      c_pm = pm->size[0];
      d_pm = pm->size[0];
      e_pm = pm->size[0];
    }
    for (j = 0; j < opts_sign_lag; j++) {
      double b_tmp_data[5];
      b_input_sizes_idx_1 = b_y->size[1];
      maxval = (double)N * (double)j;
      loop_ub = (e_loop_ub / 2) << 1;
      c_input_sizes_idx_1 = loop_ub - 2;
      for (b_i = 0; b_i <= c_input_sizes_idx_1; b_i += 2) {
        _mm_storeu_pd(
            &rows_data[b_i],
            _mm_add_pd(_mm_set1_pd(maxval), _mm_loadu_pd(&b_y_data[b_i])));
      }
      for (b_i = loop_ub; b_i < e_loop_ub; b_i++) {
        rows_data[b_i] = maxval + b_y_data[b_i];
      }
      if ((j + 1 < 1) || (j + 1 > opts_sign_lag)) {
        rtDynamicBoundsError(j + 1, 1, opts_sign_lag, &nb_emlrtBCI);
      }
      if (pm->size[1] < 1) {
        rtDynamicBoundsError(1, 1, pm->size[1], &ob_emlrtBCI);
      }
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        maxval = rows_data[i];
        if (maxval != (int)floor(maxval)) {
          rtIntegerError(maxval, &i_emlrtDCI);
        }
        maxval = trunc(maxval);
        if (rtIsNaN(maxval) || rtIsInf(maxval)) {
          maxval = 0.0;
        } else {
          maxval = fmod(maxval, 4.294967296E+9);
        }
        if (maxval < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-maxval;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)maxval;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_pm)) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, c_pm, &pb_emlrtBCI);
        }
        b_tmp_data[i] = shock_series_data[input_sizes_idx_1 - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = b_input_sizes_idx_1;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &q_emlrtECI);
      for (i = 0; i < N; i++) {
        C_mean_data[j + C_mean->size[0] * i] = b_tmp_data[i];
      }
      if (pm->size[1] < 4) {
        rtDynamicBoundsError(4, 1, pm->size[1], &qb_emlrtBCI);
      }
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        normalize_factor = trunc(rows_data[i]);
        sign_asymmetry =
            (rtIsNaN(normalize_factor) || rtIsInf(normalize_factor));
        if (sign_asymmetry) {
          maxval = 0.0;
        } else {
          maxval = fmod(normalize_factor, 4.294967296E+9);
        }
        if (maxval < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-maxval;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)maxval;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > d_pm)) {
          if (sign_asymmetry) {
            maxval = 0.0;
          } else {
            maxval = fmod(normalize_factor, 4.294967296E+9);
          }
          if (maxval < 0.0) {
            input_sizes_idx_1 = -(int)(unsigned int)-maxval;
          } else {
            input_sizes_idx_1 = (int)(unsigned int)maxval;
          }
          rtDynamicBoundsError(input_sizes_idx_1, 1, d_pm, &rb_emlrtBCI);
        }
        if (sign_asymmetry) {
          maxval = 0.0;
        } else {
          maxval = fmod(normalize_factor, 4.294967296E+9);
        }
        if (maxval < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-maxval;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)maxval;
        }
        b_tmp_data[i] =
            shock_series_data[(input_sizes_idx_1 + pm->size[0] * 3) - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = b_input_sizes_idx_1;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &r_emlrtECI);
      for (i = 0; i < N; i++) {
        C_lo_data[j + C_lo->size[0] * i] = b_tmp_data[i];
      }
      if (pm->size[1] < 5) {
        rtDynamicBoundsError(5, 1, pm->size[1], &sb_emlrtBCI);
      }
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        normalize_factor = trunc(rows_data[i]);
        sign_asymmetry =
            (rtIsNaN(normalize_factor) || rtIsInf(normalize_factor));
        if (sign_asymmetry) {
          maxval = 0.0;
        } else {
          maxval = fmod(normalize_factor, 4.294967296E+9);
        }
        if (maxval < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-maxval;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)maxval;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > e_pm)) {
          if (sign_asymmetry) {
            maxval = 0.0;
          } else {
            maxval = fmod(normalize_factor, 4.294967296E+9);
          }
          if (maxval < 0.0) {
            input_sizes_idx_1 = -(int)(unsigned int)-maxval;
          } else {
            input_sizes_idx_1 = (int)(unsigned int)maxval;
          }
          rtDynamicBoundsError(input_sizes_idx_1, 1, e_pm, &tb_emlrtBCI);
        }
        if (sign_asymmetry) {
          maxval = 0.0;
        } else {
          maxval = fmod(normalize_factor, 4.294967296E+9);
        }
        if (maxval < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-maxval;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)maxval;
        }
        b_tmp_data[i] =
            shock_series_data[(input_sizes_idx_1 + pm->size[0] * 4) - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = b_input_sizes_idx_1;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &s_emlrtECI);
      for (i = 0; i < N; i++) {
        C_hi_data[j + C_hi->size[0] * i] = b_tmp_data[i];
      }
    }
  }
  emxFreeStruct_struct_T1(&d_expl_temp);
  emxFree_real_T(&b_y);
  emxFree_real_T(&y);
  emxFree_real_T(&irfmm_compare);
  emxFree_real_T(&pm);
  emxFree_real_T(&dummies1);
  prior_only = ((irfs->size[0] != 0) && (irfs->size[1] != 0));
  if (prior_only) {
    input_sizes_idx_0 = irfs->size[0];
  } else if ((irfs_lower->size[0] != 0) && (irfs_lower->size[1] != 0)) {
    input_sizes_idx_0 = irfs_lower->size[0];
  } else if ((ses->size[0] != 0) && (ses->size[1] != 0)) {
    input_sizes_idx_0 = ses->size[0];
  } else {
    sign_asymmetry = ((B_mean->size[0] != 0) && (B_mean->size[1] != 0));
    if (sign_asymmetry) {
      input_sizes_idx_0 = opts_sign_lag;
    } else if ((expl_temp.block_exogenous_controls->size[0] != 0) &&
               (expl_temp.block_exogenous_controls->size[1] != 0)) {
      input_sizes_idx_0 = expl_temp.block_exogenous_controls->size[0];
    } else if ((sc1_lo->size[0] != 0) && (sc1_lo->size[1] != 0)) {
      input_sizes_idx_0 = sc1_lo->size[0];
    } else if ((sc1_hi->size[0] != 0) && (sc1_hi->size[1] != 0)) {
      input_sizes_idx_0 = sc1_hi->size[0];
    } else if ((sc2_pe->size[0] != 0) && (sc2_pe->size[1] != 0)) {
      input_sizes_idx_0 = sc2_pe->size[0];
    } else if ((sc2_lo->size[0] != 0) && (sc2_lo->size[1] != 0)) {
      input_sizes_idx_0 = sc2_lo->size[0];
    } else if ((sc2_hi->size[0] != 0) && (sc2_hi->size[1] != 0)) {
      input_sizes_idx_0 = sc2_hi->size[0];
    } else if ((sc5_pe->size[0] != 0) && (sc5_pe->size[1] != 0)) {
      input_sizes_idx_0 = sc5_pe->size[0];
    } else if ((sc5_lo->size[0] != 0) && (sc5_lo->size[1] != 0)) {
      input_sizes_idx_0 = sc5_lo->size[0];
    } else if ((sc5_hi->size[0] != 0) && (sc5_hi->size[1] != 0)) {
      input_sizes_idx_0 = sc5_hi->size[0];
    } else {
      sign_asymmetry = ((C_mean->size[0] != 0) && (C_mean->size[1] != 0));
      if (sign_asymmetry) {
        input_sizes_idx_0 = opts_sign_lag;
      } else {
        input_sizes_idx_0 = irfs->size[0];
        if (irfs_lower->size[0] > irfs->size[0]) {
          input_sizes_idx_0 = irfs_lower->size[0];
        }
        if (ses->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = ses->size[0];
        }
        if (B_mean->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = B_mean->size[0];
        }
        if (B_med->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = B_med->size[0];
        }
        if (B_lo->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = B_lo->size[0];
        }
        if (B_hi->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = B_hi->size[0];
        }
        if (expl_temp.block_exogenous_controls->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = expl_temp.block_exogenous_controls->size[0];
        }
        if (sc1_lo->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc1_lo->size[0];
        }
        if (sc1_hi->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc1_hi->size[0];
        }
        if (sc2_pe->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc2_pe->size[0];
        }
        if (sc2_lo->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc2_lo->size[0];
        }
        if (sc2_hi->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc2_hi->size[0];
        }
        if (sc5_pe->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc5_pe->size[0];
        }
        if (sc5_lo->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc5_lo->size[0];
        }
        if (sc5_hi->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc5_hi->size[0];
        }
        if (C_mean->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = C_mean->size[0];
        }
        if (C_lo->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = C_lo->size[0];
        }
        if (C_hi->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = opts_sign_lag;
        }
      }
    }
  }
  if ((irfs->size[0] != input_sizes_idx_0) &&
      ((irfs->size[0] != 0) && (irfs->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((irfs_lower->size[0] != input_sizes_idx_0) &&
      ((irfs_lower->size[0] != 0) && (irfs_lower->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((ses->size[0] != input_sizes_idx_0) &&
      ((ses->size[0] != 0) && (ses->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((B_mean->size[0] != input_sizes_idx_0) &&
      ((B_mean->size[0] != 0) && (B_mean->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((B_med->size[0] != input_sizes_idx_0) &&
      ((B_med->size[0] != 0) && (B_med->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((B_lo->size[0] != input_sizes_idx_0) &&
      ((B_lo->size[0] != 0) && (B_lo->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((B_hi->size[0] != input_sizes_idx_0) &&
      ((B_hi->size[0] != 0) && (B_hi->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((expl_temp.block_exogenous_controls->size[0] != input_sizes_idx_0) &&
      ((expl_temp.block_exogenous_controls->size[0] != 0) &&
       (expl_temp.block_exogenous_controls->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc1_lo->size[0] != input_sizes_idx_0) &&
      ((sc1_lo->size[0] != 0) && (sc1_lo->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc1_hi->size[0] != input_sizes_idx_0) &&
      ((sc1_hi->size[0] != 0) && (sc1_hi->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc2_pe->size[0] != input_sizes_idx_0) &&
      ((sc2_pe->size[0] != 0) && (sc2_pe->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc2_lo->size[0] != input_sizes_idx_0) &&
      ((sc2_lo->size[0] != 0) && (sc2_lo->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc2_hi->size[0] != input_sizes_idx_0) &&
      ((sc2_hi->size[0] != 0) && (sc2_hi->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc5_pe->size[0] != input_sizes_idx_0) &&
      ((sc5_pe->size[0] != 0) && (sc5_pe->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc5_lo->size[0] != input_sizes_idx_0) &&
      ((sc5_lo->size[0] != 0) && (sc5_lo->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((sc5_hi->size[0] != input_sizes_idx_0) &&
      ((sc5_hi->size[0] != 0) && (sc5_hi->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((C_mean->size[0] != input_sizes_idx_0) &&
      ((C_mean->size[0] != 0) && (C_mean->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((C_lo->size[0] != input_sizes_idx_0) &&
      ((C_lo->size[0] != 0) && (C_lo->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((C_hi->size[0] != input_sizes_idx_0) &&
      ((C_hi->size[0] != 0) && (C_hi->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  sign_asymmetry = (input_sizes_idx_0 == 0);
  if (sign_asymmetry || prior_only) {
    input_sizes_idx_1 = irfs->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry ||
      ((irfs_lower->size[0] != 0) && (irfs_lower->size[1] != 0))) {
    b_input_sizes_idx_1 = irfs_lower->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((ses->size[0] != 0) && (ses->size[1] != 0))) {
    c_input_sizes_idx_1 = ses->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((B_mean->size[0] != 0) && (B_mean->size[1] != 0))) {
    d_input_sizes_idx_1 = (signed char)B_mean->size[1];
  } else {
    d_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((B_med->size[0] != 0) && (B_med->size[1] != 0))) {
    e_input_sizes_idx_1 = (signed char)B_med->size[1];
  } else {
    e_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((B_lo->size[0] != 0) && (B_lo->size[1] != 0))) {
    f_input_sizes_idx_1 = (signed char)B_lo->size[1];
  } else {
    f_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((B_hi->size[0] != 0) && (B_hi->size[1] != 0))) {
    g_input_sizes_idx_1 = (signed char)B_hi->size[1];
  } else {
    g_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((expl_temp.block_exogenous_controls->size[0] != 0) &&
                         (expl_temp.block_exogenous_controls->size[1] != 0))) {
    h_input_sizes_idx_1 =
        (signed char)expl_temp.block_exogenous_controls->size[1];
  } else {
    h_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc1_lo->size[0] != 0) && (sc1_lo->size[1] != 0))) {
    i_input_sizes_idx_1 = (signed char)sc1_lo->size[1];
  } else {
    i_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc1_hi->size[0] != 0) && (sc1_hi->size[1] != 0))) {
    j_input_sizes_idx_1 = (signed char)sc1_hi->size[1];
  } else {
    j_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc2_pe->size[0] != 0) && (sc2_pe->size[1] != 0))) {
    k_input_sizes_idx_1 = (signed char)sc2_pe->size[1];
  } else {
    k_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc2_lo->size[0] != 0) && (sc2_lo->size[1] != 0))) {
    l_input_sizes_idx_1 = (signed char)sc2_lo->size[1];
  } else {
    l_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc2_hi->size[0] != 0) && (sc2_hi->size[1] != 0))) {
    m_input_sizes_idx_1 = (signed char)sc2_hi->size[1];
  } else {
    m_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc5_pe->size[0] != 0) && (sc5_pe->size[1] != 0))) {
    n_input_sizes_idx_1 = (signed char)sc5_pe->size[1];
  } else {
    n_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc5_lo->size[0] != 0) && (sc5_lo->size[1] != 0))) {
    o_input_sizes_idx_1 = (signed char)sc5_lo->size[1];
  } else {
    o_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((sc5_hi->size[0] != 0) && (sc5_hi->size[1] != 0))) {
    p_input_sizes_idx_1 = (signed char)sc5_hi->size[1];
  } else {
    p_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((C_mean->size[0] != 0) && (C_mean->size[1] != 0))) {
    q_input_sizes_idx_1 = (signed char)C_mean->size[1];
  } else {
    q_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((C_lo->size[0] != 0) && (C_lo->size[1] != 0))) {
    r_input_sizes_idx_1 = (signed char)C_lo->size[1];
  } else {
    r_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry || ((C_hi->size[0] != 0) && (C_hi->size[1] != 0))) {
    sizes_idx_1 = (signed char)C_hi->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  result[0] = input_sizes_idx_0;
  b_result[0] = input_sizes_idx_0;
  loop_ub = R->size[0] * R->size[1];
  R->size[0] = input_sizes_idx_0;
  w = input_sizes_idx_1 + b_input_sizes_idx_1;
  opts_peak = w + c_input_sizes_idx_1;
  opts_sign_lag = opts_peak + d_input_sizes_idx_1;
  opts_base = opts_sign_lag + e_input_sizes_idx_1;
  c_loop_ub = opts_base + f_input_sizes_idx_1;
  b_loop_ub = c_loop_ub + g_input_sizes_idx_1;
  b_pm = b_loop_ub + h_input_sizes_idx_1;
  d_loop_ub = b_pm + i_input_sizes_idx_1;
  l = d_loop_ub + j_input_sizes_idx_1;
  e_loop_ub = l + k_input_sizes_idx_1;
  c_pm = e_loop_ub + l_input_sizes_idx_1;
  d_pm = c_pm + m_input_sizes_idx_1;
  e_pm = d_pm + n_input_sizes_idx_1;
  N = e_pm + o_input_sizes_idx_1;
  R->size[1] = (((N + p_input_sizes_idx_1) + q_input_sizes_idx_1) +
                r_input_sizes_idx_1) +
               sizes_idx_1;
  emxEnsureCapacity_real_T(R, loop_ub);
  shock_series_data = R->data;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * b_i] =
          irfs_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&irfs);
  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * (b_i + input_sizes_idx_1)] =
          irfs_lower_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&irfs_lower);
  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((b_i + input_sizes_idx_1) +
                                          b_input_sizes_idx_1)] =
          ses_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&ses);
  loop_ub = d_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * (((b_i + input_sizes_idx_1) +
                                           b_input_sizes_idx_1) +
                                          c_input_sizes_idx_1)] =
          B_mean_data[i + result[0] * b_i];
    }
  }
  emxFree_real_T(&B_mean);
  loop_ub = e_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((((b_i + input_sizes_idx_1) +
                                            b_input_sizes_idx_1) +
                                           c_input_sizes_idx_1) +
                                          d_input_sizes_idx_1)] =
          B_med_data[i + b_result[0] * b_i];
    }
  }
  emxFree_real_T(&B_med);
  loop_ub = f_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((((b_i + w) + c_input_sizes_idx_1) +
                                           d_input_sizes_idx_1) +
                                          e_input_sizes_idx_1)] =
          B_lo_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&B_lo);
  loop_ub = g_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + opts_peak) + d_input_sizes_idx_1) +
                                  e_input_sizes_idx_1) +
                                 f_input_sizes_idx_1)] =
          B_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&B_hi);
  loop_ub = h_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((((b_i + opts_sign_lag) +
                                            e_input_sizes_idx_1) +
                                           f_input_sizes_idx_1) +
                                          g_input_sizes_idx_1)] =
          expl_temp.block_exogenous_controls->data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFreeStruct_struct_T(&expl_temp);
  loop_ub = i_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + opts_base) + f_input_sizes_idx_1) +
                                  g_input_sizes_idx_1) +
                                 h_input_sizes_idx_1)] =
          sc1_lo_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc1_lo);
  loop_ub = j_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + c_loop_ub) + g_input_sizes_idx_1) +
                                  h_input_sizes_idx_1) +
                                 i_input_sizes_idx_1)] =
          sc1_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc1_hi);
  loop_ub = k_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + b_loop_ub) + h_input_sizes_idx_1) +
                                       i_input_sizes_idx_1) +
                                      j_input_sizes_idx_1)] =
          sc2_pe_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc2_pe);
  c_input_sizes_idx_1 = l_input_sizes_idx_1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + b_pm) + i_input_sizes_idx_1) +
                                       j_input_sizes_idx_1) +
                                      k_input_sizes_idx_1)] =
          sc2_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc2_lo);
  loop_ub = m_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + d_loop_ub) + j_input_sizes_idx_1) +
                                  k_input_sizes_idx_1) +
                                 l_input_sizes_idx_1)] =
          sc2_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc2_hi);
  input_sizes_idx_1 = n_input_sizes_idx_1;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i + R->size[0] * ((((i + l) + k_input_sizes_idx_1) +
                                             l_input_sizes_idx_1) +
                                            m_input_sizes_idx_1)] =
          sc5_pe_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc5_pe);
  c_input_sizes_idx_1 = o_input_sizes_idx_1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + e_loop_ub) + l_input_sizes_idx_1) +
                                       m_input_sizes_idx_1) +
                                      n_input_sizes_idx_1)] =
          sc5_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc5_lo);
  input_sizes_idx_1 = p_input_sizes_idx_1;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i +
                        R->size[0] * ((((b_i + c_pm) + m_input_sizes_idx_1) +
                                       n_input_sizes_idx_1) +
                                      o_input_sizes_idx_1)] =
          sc5_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc5_hi);
  c_input_sizes_idx_1 = q_input_sizes_idx_1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + d_pm) + n_input_sizes_idx_1) +
                                       o_input_sizes_idx_1) +
                                      p_input_sizes_idx_1)] =
          C_mean_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&C_mean);
  c_input_sizes_idx_1 = r_input_sizes_idx_1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + e_pm) + o_input_sizes_idx_1) +
                                       p_input_sizes_idx_1) +
                                      q_input_sizes_idx_1)] =
          C_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&C_lo);
  c_input_sizes_idx_1 = sizes_idx_1;
  for (i = 0; i < c_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i + R->size[0] * ((((i + N) + p_input_sizes_idx_1) +
                                             q_input_sizes_idx_1) +
                                            r_input_sizes_idx_1)] =
          C_hi_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&C_hi);
  S[0] = avg_corrhmm;
  S[1] = avg_corrmm;
  S[2] = avg_corr2mm;
  S[3] = expl_temp_tmp;
  S[4] = shock_series->size[1];
  emxFree_real_T(&shock_series);
  S[5] = endog->size[1];
  S[6] = settings[1];
}

/* End of code generation (blp_webtool_entry.c) */
