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
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_initialize.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "mean.h"
#include "median.h"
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
      285,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      285,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      285,         /* lineNo */
      "pe",        /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      286,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      286,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      287,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      287,         /* lineNo */
      "pms",       /* aName */
      "sc_moments" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      282,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      282,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,          /* nDims */
      285,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,          /* nDims */
      286,         /* lineNo */
      "sc_moments" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,          /* nDims */
      287,         /* lineNo */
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
                       const int sign_restr_size[1], const double settings[18],
                       emxArray_real_T *R, double S[7])
{
  static rtBoundsCheckInfo ab_emlrtBCI = {
      237,                /* lineNo */
      "B_mean",           /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo bb_emlrtBCI = {
      237,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo cb_emlrtBCI = {
      237,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo db_emlrtBCI = {
      238,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo eb_emlrtBCI = {
      239,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo fb_emlrtBCI = {
      240,                /* lineNo */
      "pm",               /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo g_emlrtBCI = {
      140,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo gb_emlrtBCI = {
      259,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      140,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo hb_emlrtBCI = {
      260,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      140,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo ib_emlrtBCI = {
      260,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      144,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo jb_emlrtBCI = {
      259,                /* lineNo */
      "irfmm_compare",    /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      144,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo kb_emlrtBCI = {
      266,                /* lineNo */
      "C_mean",           /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      144,                /* lineNo */
      "irfs",             /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo lb_emlrtBCI = {
      266,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      144,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo mb_emlrtBCI = {
      266,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      145,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo nb_emlrtBCI = {
      267,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      145,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo ob_emlrtBCI = {
      267,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      145,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo pb_emlrtBCI = {
      268,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      146,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo qb_emlrtBCI = {
      268,                /* lineNo */
      "pmc",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      146,                /* lineNo */
      "ses",              /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo rb_emlrtBCI = {
      249,                /* lineNo */
      "result.corr2mm",   /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      215,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo sb_emlrtBCI = {
      249,                /* lineNo */
      "result.corr2mm",   /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      215,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_webtool_entry"   /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      220,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      220,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      220,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_webtool_entry"   /* fName */
  };
  static rtBoundsCheckInfo x_emlrtBCI = {
      225,                /* lineNo */
      "irfmm",            /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtBoundsCheckInfo y_emlrtBCI = {
      225,                /* lineNo */
      "norm_sign",        /* aName */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      234,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      234,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      234,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      235,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      217,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo f_emlrtDCI = {
      252,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      254,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      254,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      266,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,                 /* nDims */
      144,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,                 /* nDims */
      145,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      1,                  /* nDims */
      152,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      2,                  /* nDims */
      152,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      1,                  /* nDims */
      153,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      2,                  /* nDims */
      153,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      -1,                 /* nDims */
      220,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      -1,                 /* nDims */
      225,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo j_emlrtECI = {
      -1,                 /* nDims */
      237,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo k_emlrtECI = {
      -1,                 /* nDims */
      238,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo l_emlrtECI = {
      -1,                 /* nDims */
      239,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo m_emlrtECI = {
      -1,                 /* nDims */
      240,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo n_emlrtECI = {
      -1,                 /* nDims */
      259,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo o_emlrtECI = {
      -1,                 /* nDims */
      259,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo p_emlrtECI = {
      -1,                 /* nDims */
      266,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo q_emlrtECI = {
      -1,                 /* nDims */
      267,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtEqualityCheckInfo r_emlrtECI = {
      -1,                 /* nDims */
      268,                /* lineNo */
      "blp_webtool_entry" /* fName */
  };
  static rtRunTimeErrorInfo m_emlrtRTEI = {
      13,              /* lineNo */
      "toLogicalCheck" /* fName */
  };
  __m128d r;
  b_struct_T expl_temp;
  emxArray_boolean_T *r1;
  emxArray_boolean_T *r3;
  emxArray_real_T *B_hi;
  emxArray_real_T *B_lo;
  emxArray_real_T *B_mean;
  emxArray_real_T *B_med;
  emxArray_real_T *C_hi;
  emxArray_real_T *C_lo;
  emxArray_real_T *C_mean;
  emxArray_real_T *b_y;
  emxArray_real_T *dummies1;
  emxArray_real_T *irfmm_compare;
  emxArray_real_T *irfs;
  emxArray_real_T *irfs_lower;
  emxArray_real_T *pm;
  emxArray_real_T *sc1_hi;
  emxArray_real_T *sc1_lo;
  emxArray_real_T *sc1_pe;
  emxArray_real_T *sc2_hi;
  emxArray_real_T *sc2_lo;
  emxArray_real_T *sc2_pe;
  emxArray_real_T *sc5_hi;
  emxArray_real_T *sc5_lo;
  emxArray_real_T *sc5_pe;
  emxArray_real_T *ses;
  emxArray_real_T *shock_series;
  emxArray_real_T *y;
  struct_T b_expl_temp;
  double rows_data[10];
  double dv[2];
  double normalize_factor_b_data[2];
  double normalize_factor_data[2];
  const double *bx_data;
  const double *shock_data;
  double avg_corr2mm;
  double avg_corrhmm;
  double avg_corrmm;
  double c_expl_temp;
  double c_level;
  double expl_temp_tmp;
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
  double *sc1_pe_data;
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
  int c_i;
  int c_input_sizes_idx_1;
  int c_loop_ub;
  int c_pm;
  int d_i;
  int d_loop_ub;
  int d_pm;
  int e_i;
  int e_loop_ub;
  int e_pm;
  int i;
  int input_sizes_idx_0;
  int input_sizes_idx_1;
  int l;
  int loop_ub;
  int opts_base;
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
  bool *r2;
  bool *r4;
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
  /*    original code in ../linear-blp-matlab-code stays the single source of */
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
  /*      settings   1 x 18  see the SETTINGS table below */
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
  /*      17 progress_every | 18 peak (shape-prior peak horizon; 0 = the run */
  /*      script's default for the frequency: 6 quarters or 18 months) */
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
  loop_ub = shock->size[0];
  input_sizes_idx_1 = shock_series->size[0] * shock_series->size[1];
  shock_series->size[0] = shock->size[0];
  shock_series->size[1] = 1;
  emxEnsureCapacity_real_T(shock_series, input_sizes_idx_1);
  shock_series_data = shock_series->data;
  for (i = 0; i < loop_ub; i++) {
    shock_series_data[i] = shock_data[i];
  }
  emxInit_real_T(&dummies1, 1);
  emxInit_real_T(&y, 1);
  if (sign_asymmetry) {
    expl_temp.norm_sign.size[0] = 2;
    dv[0] = 0.0;
    dv[1] = 1.0;
    r = _mm_loadu_pd(&dv[0]);
    _mm_storeu_pd(
        &expl_temp.norm_sign.data[0],
        _mm_add_pd(_mm_mul_pd(_mm_set1_pd(-2.0), r), _mm_set1_pd(1.0)));
    emxInit_boolean_T(&r1, 1);
    input_sizes_idx_1 = r1->size[0];
    r1->size[0] = shock->size[0];
    emxEnsureCapacity_boolean_T(r1, input_sizes_idx_1);
    r2 = r1->data;
    for (b_i = 0; b_i < loop_ub; b_i++) {
      r2[b_i] = (shock_data[b_i] > 0.0);
    }
    emxInit_boolean_T(&r3, 1);
    input_sizes_idx_1 = r3->size[0];
    r3->size[0] = shock->size[0];
    emxEnsureCapacity_boolean_T(r3, input_sizes_idx_1);
    r4 = r3->data;
    for (i = 0; i < loop_ub; i++) {
      r4[i] = (shock_data[i] < 0.0);
    }
    input_sizes_idx_1 = dummies1->size[0];
    dummies1->size[0] = shock->size[0];
    emxEnsureCapacity_real_T(dummies1, input_sizes_idx_1);
    dummies1_data = dummies1->data;
    input_sizes_idx_1 = y->size[0];
    y->size[0] = shock->size[0];
    emxEnsureCapacity_real_T(y, input_sizes_idx_1);
    y_data = y->data;
    for (i = 0; i < loop_ub; i++) {
      dummies1_data[i] = shock_data[i] * (double)r2[i];
      y_data[i] = -(shock_data[i] * (double)r4[i]);
    }
    emxFree_boolean_T(&r3);
    emxFree_boolean_T(&r1);
    if (y->size[0] != dummies1->size[0]) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    input_sizes_idx_1 = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = shock->size[0];
    shock_series->size[1] = 2;
    emxEnsureCapacity_real_T(shock_series, input_sizes_idx_1);
    shock_series_data = shock_series->data;
    for (i = 0; i < loop_ub; i++) {
      shock_series_data[i] = dummies1_data[i];
      shock_series_data[i + shock_series->size[0]] = y_data[i];
    }
  }
  if (rtIsNaN(settings[9])) {
    rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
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
  loop_ub = dummies1->size[0];
  dummies1->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(dummies1, loop_ub);
  dummies1_data = dummies1->data;
  for (i = 0; i < b_loop_ub; i++) {
    dummies1_data[i] = 0.0;
  }
  /*  No controls arrive as a T x 0 matrix: the code's `~isequal(bx, 0)` test */
  /*  then adds zero columns, the same as the run script's `= 0`. */
  /*  Global settings (run script lines 104-137) */
  c_level = 0.68;
  if (prior_only) {
    c_level = 0.99;
  }
  /*  Priors (run script lines 140-186) */
  if (settings[2] != 0.0) {
    avg_corrhmm = 0.999;
    avg_corrmm = 18.0;
    opts_base = 20;
  } else {
    avg_corrhmm = 0.99;
    avg_corrmm = 6.0;
    opts_base = 12;
  }
  if (settings[17] > 0.0) {
    avg_corrmm = settings[17];
    /*  user-chosen peak horizon (web tool option) */
  }
  c_loop_ub = sign_restr_size[0];
  for (b_i = 0; b_i < c_loop_ub; b_i++) {
    b_sign_restr_data[b_i] = (sign_restr_data[b_i] != 0.0);
  }
  if (any(b_sign_restr_data, sign_restr_size[0])) {
    opts_sign_lag = 0;
    /*  impact-only restrictions in the web tool */
  } else {
    opts_sign_lag = -1;
  }
  /*  Classical LP (run script lines 195-216) */
  emxInit_real_T(&irfs, 2);
  emxInit_real_T(&ses, 2);
  emxInit_real_T(&irfmm_compare, 2);
  emxInitStruct_struct_T1(&b_expl_temp);
  CLP_fcn(endog, bx, shock_series, l, dummies1, dummies1,
          expl_temp.norm_sign.data, expl_temp.norm_sign.size[0], settings[9],
          settings[1], settings[0], settings[5], settings[6], settings[5],
          settings[4], irfs, ses, b_expl_temp.irfmm, irfmm_compare);
  ses_data = ses->data;
  irfs_data = irfs->data;
  if (settings[8] == 1.0) {
    for (i = 0; i < l; i++) {
      if (irfs->size[0] < 1) {
        rtDynamicBoundsError(1, 1, irfs->size[0], &g_emlrtBCI);
      }
      if (i + 1 > irfs->size[1]) {
        rtDynamicBoundsError(i + 1, 1, irfs->size[1], &h_emlrtBCI);
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(2, 1, l, &i_emlrtBCI);
      }
      normalize_factor_data[i] = irfs_data[irfs->size[0] * i];
    }
    for (i = 0; i < N; i++) {
      for (c_i = 0; c_i < l; c_i++) {
        c_input_sizes_idx_1 = (i * l + c_i) + 1;
        if (c_input_sizes_idx_1 > irfs->size[1]) {
          rtDynamicBoundsError(c_input_sizes_idx_1, 1, irfs->size[1],
                               &j_emlrtBCI);
        }
        if (c_i + 1 > expl_temp.norm_sign.size[0]) {
          rtDynamicBoundsError(c_i + 1, 1, expl_temp.norm_sign.size[0],
                               &k_emlrtBCI);
        }
        if (c_input_sizes_idx_1 > irfs->size[1]) {
          rtDynamicBoundsError(c_input_sizes_idx_1, 1, irfs->size[1],
                               &l_emlrtBCI);
        }
        w = irfs->size[0];
        loop_ub = dummies1->size[0];
        dummies1->size[0] = irfs->size[0];
        emxEnsureCapacity_real_T(dummies1, loop_ub);
        dummies1_data = dummies1->data;
        for (b_i = 0; b_i < w; b_i++) {
          dummies1_data[b_i] =
              irfs_data[b_i + irfs->size[0] * (c_input_sizes_idx_1 - 1)];
        }
        c_expl_temp = expl_temp.norm_sign.data[c_i];
        if (c_i + 1 > l) {
          rtDynamicBoundsError(2, 1, l, &m_emlrtBCI);
        }
        normalize_factor = normalize_factor_data[c_i];
        b_input_sizes_idx_1 = (dummies1->size[0] / 2) << 1;
        input_sizes_idx_1 = b_input_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
          _mm_storeu_pd(
              &dummies1_data[b_i],
              _mm_div_pd(_mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                    _mm_loadu_pd(&dummies1_data[b_i])),
                         _mm_set1_pd(normalize_factor)));
        }
        for (b_i = b_input_sizes_idx_1; b_i < w; b_i++) {
          dummies1_data[b_i] =
              c_expl_temp * dummies1_data[b_i] / normalize_factor;
        }
        rtSubAssignSizeCheck(&irfs->size[0], 1, &dummies1->size[0], 1,
                             &b_emlrtECI);
        for (b_i = 0; b_i < w; b_i++) {
          irfs_data[b_i + irfs->size[0] * (c_input_sizes_idx_1 - 1)] =
              dummies1_data[b_i];
        }
        if (c_input_sizes_idx_1 > ses->size[1]) {
          rtDynamicBoundsError(c_input_sizes_idx_1, 1, ses->size[1],
                               &n_emlrtBCI);
        }
        if (c_i + 1 > l) {
          rtDynamicBoundsError(2, 1, l, &o_emlrtBCI);
        }
        c_expl_temp = fabs(normalize_factor_data[c_i]);
        if (c_input_sizes_idx_1 > ses->size[1]) {
          rtDynamicBoundsError(c_input_sizes_idx_1, 1, ses->size[1],
                               &p_emlrtBCI);
        }
        b_input_sizes_idx_1 = ses->size[0];
        loop_ub = dummies1->size[0];
        dummies1->size[0] = ses->size[0];
        emxEnsureCapacity_real_T(dummies1, loop_ub);
        dummies1_data = dummies1->data;
        w = (ses->size[0] / 2) << 1;
        loop_ub = w - 2;
        for (b_i = 0; b_i <= loop_ub; b_i += 2) {
          r = _mm_loadu_pd(
              &ses_data[b_i + ses->size[0] * (c_input_sizes_idx_1 - 1)]);
          _mm_storeu_pd(&dummies1_data[b_i],
                        _mm_div_pd(r, _mm_set1_pd(c_expl_temp)));
        }
        for (b_i = w; b_i < b_input_sizes_idx_1; b_i++) {
          dummies1_data[b_i] =
              ses_data[b_i + ses->size[0] * (c_input_sizes_idx_1 - 1)] /
              c_expl_temp;
        }
        rtSubAssignSizeCheck(&ses->size[0], 1, &dummies1->size[0], 1,
                             &c_emlrtECI);
        for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
          ses_data[b_i + ses->size[0] * (c_input_sizes_idx_1 - 1)] =
              dummies1_data[b_i];
        }
        if (ses->size[0] < 1) {
          rtDynamicBoundsError(1, 1, ses->size[0], &q_emlrtBCI);
        }
        if (c_i + 1 > ses->size[1]) {
          rtDynamicBoundsError(c_i + 1, 1, ses->size[1], &r_emlrtBCI);
        }
        ses_data[ses->size[0] * c_i] = 0.0;
      }
    }
  }
  c_expl_temp = norminv(1.0 - (1.0 - c_level) / 2.0);
  loop_ub = ses->size[0] * ses->size[1];
  b_input_sizes_idx_1 = (loop_ub / 2) << 1;
  input_sizes_idx_1 = b_input_sizes_idx_1 - 2;
  for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
    _mm_storeu_pd(&ses_data[b_i], _mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                             _mm_loadu_pd(&ses_data[b_i])));
  }
  for (b_i = b_input_sizes_idx_1; b_i < loop_ub; b_i++) {
    ses_data[b_i] *= c_expl_temp;
  }
  if ((irfs->size[0] != ses->size[0]) &&
      ((irfs->size[0] != 1) && (ses->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[0], ses->size[0], &d_emlrtECI);
  }
  if ((irfs->size[1] != ses->size[1]) &&
      ((irfs->size[1] != 1) && (ses->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[1], ses->size[1], &e_emlrtECI);
  }
  emxInit_real_T(&irfs_lower, 2);
  if ((irfs->size[0] == ses->size[0]) && (irfs->size[1] == ses->size[1])) {
    input_sizes_idx_1 = irfs_lower->size[0] * irfs_lower->size[1];
    irfs_lower->size[0] = irfs->size[0];
    irfs_lower->size[1] = irfs->size[1];
    emxEnsureCapacity_real_T(irfs_lower, input_sizes_idx_1);
    irfs_lower_data = irfs_lower->data;
    w = irfs->size[0] * irfs->size[1];
    loop_ub = (w / 2) << 1;
    b_input_sizes_idx_1 = loop_ub - 2;
    for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
      _mm_storeu_pd(&irfs_lower_data[b_i],
                    _mm_sub_pd(_mm_loadu_pd(&irfs_data[b_i]),
                               _mm_loadu_pd(&ses_data[b_i])));
    }
    for (b_i = loop_ub; b_i < w; b_i++) {
      irfs_lower_data[b_i] = irfs_data[b_i] - ses_data[b_i];
    }
  } else {
    minus(irfs_lower, irfs, ses);
    irfs_lower_data = irfs_lower->data;
  }
  if ((irfs->size[0] != ses->size[0]) &&
      ((irfs->size[0] != 1) && (ses->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[0], ses->size[0], &f_emlrtECI);
  }
  if ((irfs->size[1] != ses->size[1]) &&
      ((irfs->size[1] != 1) && (ses->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(irfs->size[1], ses->size[1], &g_emlrtECI);
  }
  if ((irfs->size[0] == ses->size[0]) && (irfs->size[1] == ses->size[1])) {
    w = irfs->size[0] * irfs->size[1];
    input_sizes_idx_1 = ses->size[0] * ses->size[1];
    ses->size[0] = irfs->size[0];
    ses->size[1] = irfs->size[1];
    emxEnsureCapacity_real_T(ses, input_sizes_idx_1);
    ses_data = ses->data;
    loop_ub = (w / 2) << 1;
    b_input_sizes_idx_1 = loop_ub - 2;
    for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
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
  expl_temp.peak = avg_corrmm;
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
  loop_ub = expl_temp.dummies2->size[0];
  expl_temp.dummies2->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies2, loop_ub);
  loop_ub = expl_temp.dummies1->size[0];
  expl_temp.dummies1->size[0] = endog->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    expl_temp.dummies2->data[i] = 0.0;
    expl_temp.dummies1->data[i] = 0.0;
  }
  input_sizes_idx_1 = expl_temp.block_exogenous_controls->size[0] *
                      expl_temp.block_exogenous_controls->size[1];
  expl_temp.block_exogenous_controls->size[0] = bx->size[0];
  expl_temp.block_exogenous_controls->size[1] = bx->size[1];
  emxEnsureCapacity_real_T(expl_temp.block_exogenous_controls,
                           input_sizes_idx_1);
  loop_ub = bx->size[0] * bx->size[1];
  for (i = 0; i < loop_ub; i++) {
    expl_temp.block_exogenous_controls->data[i] = bx_data[i];
  }
  expl_temp_tmp = l;
  expl_temp.l = l;
  BLP_gibbs_linear_core(endog, shock_series, &expl_temp, &b_expl_temp);
  /*  Normalization of BLP draws (run script lines 298-318) */
  if (settings[8] == 1.0) {
    c_input_sizes_idx_1 = b_expl_temp.irfmm->size[0];
    for (b_i = 0; b_i < l; b_i++) {
      if (b_i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(b_i + 1, 1, b_expl_temp.irfmm->size[1],
                             &s_emlrtBCI);
      }
      input_sizes_idx_1 = dummies1->size[0];
      dummies1->size[0] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(dummies1, input_sizes_idx_1);
      dummies1_data = dummies1->data;
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        dummies1_data[i] =
            b_expl_temp.irfmm->data[i + b_expl_temp.irfmm->size[0] * b_i];
      }
      if (b_i + 1 > l) {
        rtDynamicBoundsError(2, 1, l, &t_emlrtBCI);
      }
      normalize_factor_b_data[b_i] = mean(dummies1);
    }
    input_sizes_idx_1 = (int)(settings[1] + 1.0);
    if (settings[1] != settings[1]) {
      rtIntegerError(settings[1], &emlrtDCI);
    }
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < N; c_i++) {
        for (d_i = 0; d_i < l; d_i++) {
          w = ((i * N + c_i) * l + d_i) + 1;
          sign_asymmetry = ((w < 1) || (w > b_expl_temp.irfmm->size[1]));
          if (sign_asymmetry) {
            rtDynamicBoundsError(w, 1, b_expl_temp.irfmm->size[1], &u_emlrtBCI);
          }
          if (d_i + 1 > expl_temp.norm_sign.size[0]) {
            rtDynamicBoundsError(d_i + 1, 1, expl_temp.norm_sign.size[0],
                                 &v_emlrtBCI);
          }
          loop_ub = dummies1->size[0];
          dummies1->size[0] = c_input_sizes_idx_1;
          emxEnsureCapacity_real_T(dummies1, loop_ub);
          dummies1_data = dummies1->data;
          for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
            dummies1_data[b_i] =
                b_expl_temp.irfmm
                    ->data[b_i + b_expl_temp.irfmm->size[0] * (w - 1)];
          }
          c_expl_temp = expl_temp.norm_sign.data[d_i];
          if (d_i + 1 > l) {
            rtDynamicBoundsError(2, 1, l, &w_emlrtBCI);
          }
          normalize_factor = normalize_factor_b_data[d_i];
          loop_ub = (dummies1->size[0] / 2) << 1;
          b_input_sizes_idx_1 = loop_ub - 2;
          for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
            _mm_storeu_pd(
                &dummies1_data[b_i],
                _mm_div_pd(_mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                      _mm_loadu_pd(&dummies1_data[b_i])),
                           _mm_set1_pd(normalize_factor)));
          }
          for (b_i = loop_ub; b_i < c_input_sizes_idx_1; b_i++) {
            dummies1_data[b_i] =
                c_expl_temp * dummies1_data[b_i] / normalize_factor;
          }
          rtSubAssignSizeCheck(&c_input_sizes_idx_1, 1, &dummies1->size[0], 1,
                               &h_emlrtECI);
          for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
            b_expl_temp.irfmm
                ->data[b_i + b_expl_temp.irfmm->size[0] * (w - 1)] =
                dummies1_data[b_i];
          }
        }
      }
    }
    for (i = 0; i < l; i++) {
      if (i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfmm->size[1], &x_emlrtBCI);
      }
      if (i + 1 > expl_temp.norm_sign.size[0]) {
        rtDynamicBoundsError(i + 1, 1, expl_temp.norm_sign.size[0],
                             &y_emlrtBCI);
      }
      rtSubAssignSizeCheck(&c_input_sizes_idx_1, 1, &c_input_sizes_idx_1, 1,
                           &i_emlrtECI);
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] * i] =
            expl_temp.norm_sign.data[i];
      }
    }
  }
  /*  Posterior moments (run script lines 320-346); moments are per column, so
   */
  /*  only the IRF columns are needed */
  w = l * endog->size[1];
  emxInit_real_T(&pm, 2);
  moments_fcn(b_expl_temp.irfmm, c_level, pm);
  shock_series_data = pm->data;
  if (!(settings[1] + 1.0 >= 0.0)) {
    rtNonNegativeError(settings[1] + 1.0, &b_emlrtDCI);
  }
  c_input_sizes_idx_1 = (int)floor(settings[1] + 1.0);
  if (settings[1] + 1.0 != c_input_sizes_idx_1) {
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
  for (b_i = 0; b_i < loop_ub; b_i++) {
    B_mean_data[b_i] = 0.0;
  }
  if (settings[1] + 1.0 != c_input_sizes_idx_1) {
    rtIntegerError(settings[1] + 1.0, &d_emlrtDCI);
  }
  emxInit_real_T(&B_med, 2);
  input_sizes_idx_1 = B_med->size[0] * B_med->size[1];
  B_med->size[0] = opts_sign_lag;
  B_med->size[1] = w;
  emxEnsureCapacity_real_T(B_med, input_sizes_idx_1);
  B_med_data = B_med->data;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    B_med_data[b_i] = 0.0;
  }
  emxInit_real_T(&B_lo, 2);
  input_sizes_idx_1 = B_lo->size[0] * B_lo->size[1];
  B_lo->size[0] = opts_sign_lag;
  B_lo->size[1] = w;
  emxEnsureCapacity_real_T(B_lo, input_sizes_idx_1);
  B_lo_data = B_lo->data;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    B_lo_data[b_i] = 0.0;
  }
  emxInit_real_T(&B_hi, 2);
  input_sizes_idx_1 = B_hi->size[0] * B_hi->size[1];
  B_hi->size[0] = opts_sign_lag;
  B_hi->size[1] = w;
  emxEnsureCapacity_real_T(B_hi, input_sizes_idx_1);
  B_hi_data = B_hi->data;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    B_hi_data[b_i] = 0.0;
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
      input_sizes_idx_1 = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = w;
      emxEnsureCapacity_real_T(b_y, input_sizes_idx_1);
      b_y_data = b_y->data;
      input_sizes_idx_1 = w - 1;
      loop_ub = (w / 2) << 1;
      b_input_sizes_idx_1 = loop_ub - 2;
      for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
        dv[0] = b_i;
        dv[1] = (double)b_i + 1.0;
        r = _mm_loadu_pd(&dv[0]);
        _mm_storeu_pd(&b_y_data[b_i], _mm_add_pd(r, _mm_set1_pd(1.0)));
      }
      for (b_i = loop_ub; b_i <= input_sizes_idx_1; b_i++) {
        b_y_data[b_i] = (double)b_i + 1.0;
      }
    }
    b_pm = pm->size[0];
    d_loop_ub = b_y->size[1];
  }
  for (i = 0; i < opts_sign_lag; i++) {
    int tmp_data[10];
    if ((i + 1 < 1) || (i + 1 > opts_sign_lag)) {
      rtDynamicBoundsError(i + 1, 1, opts_sign_lag, &ab_emlrtBCI);
    }
    if (pm->size[1] < 1) {
      rtDynamicBoundsError(1, 1, pm->size[1], &bb_emlrtBCI);
    }
    loop_ub = w * i;
    for (b_i = 0; b_i < d_loop_ub; b_i++) {
      b_input_sizes_idx_1 = (int)b_y_data[b_i] + loop_ub;
      if ((b_input_sizes_idx_1 < 1) || (b_input_sizes_idx_1 > b_pm)) {
        rtDynamicBoundsError(b_input_sizes_idx_1, 1, b_pm, &cb_emlrtBCI);
      }
      tmp_data[b_i] = b_input_sizes_idx_1;
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &j_emlrtECI);
    for (b_i = 0; b_i < w; b_i++) {
      B_mean_data[i + B_mean->size[0] * b_i] =
          shock_series_data[tmp_data[b_i] - 1];
    }
    if (pm->size[1] < 3) {
      rtDynamicBoundsError(3, 1, pm->size[1], &db_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &k_emlrtECI);
    for (b_i = 0; b_i < w; b_i++) {
      B_med_data[i + B_med->size[0] * b_i] =
          shock_series_data[(tmp_data[b_i] + pm->size[0] * 2) - 1];
    }
    if (pm->size[1] < 4) {
      rtDynamicBoundsError(4, 1, pm->size[1], &eb_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &l_emlrtECI);
    for (b_i = 0; b_i < w; b_i++) {
      B_lo_data[i + B_lo->size[0] * b_i] =
          shock_series_data[(tmp_data[b_i] + pm->size[0] * 3) - 1];
    }
    if (pm->size[1] < 5) {
      rtDynamicBoundsError(5, 1, pm->size[1], &fb_emlrtBCI);
    }
    result[0] = 1;
    result[1] = w;
    b_result[0] = 1;
    b_result[1] = b_y->size[1];
    rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &m_emlrtECI);
    for (b_i = 0; b_i < w; b_i++) {
      B_hi_data[i + B_hi->size[0] * b_i] =
          shock_series_data[(tmp_data[b_i] + pm->size[0] * 4) - 1];
    }
  }
  /*  Serial correlation diagnostics (run script lines 348-352, 547-601) */
  emxInit_real_T(&sc1_pe, 2);
  emxInit_real_T(&sc1_lo, 2);
  emxInit_real_T(&sc1_hi, 2);
  sc_moments(b_expl_temp.corrmm, endog->size[1], settings[1], sc1_pe, sc1_lo,
             sc1_hi);
  sc1_hi_data = sc1_hi->data;
  sc1_lo_data = sc1_lo->data;
  sc1_pe_data = sc1_pe->data;
  emxInit_real_T(&sc2_pe, 2);
  emxInit_real_T(&sc2_lo, 2);
  emxInit_real_T(&sc2_hi, 2);
  sc_moments(b_expl_temp.corr2mm, endog->size[1], settings[1], sc2_pe, sc2_lo,
             sc2_hi);
  sc2_hi_data = sc2_hi->data;
  sc2_lo_data = sc2_lo->data;
  sc2_pe_data = sc2_pe->data;
  emxInit_real_T(&sc5_pe, 2);
  emxInit_real_T(&sc5_lo, 2);
  emxInit_real_T(&sc5_hi, 2);
  sc_moments(b_expl_temp.corr5mm, endog->size[1], settings[1], sc5_pe, sc5_lo,
             sc5_hi);
  sc5_hi_data = sc5_hi->data;
  sc5_lo_data = sc5_lo->data;
  sc5_pe_data = sc5_pe->data;
  b_mean(b_expl_temp.corrhmm, b_y);
  avg_corrhmm = c_mean(b_y);
  b_mean(b_expl_temp.corrmm, b_y);
  avg_corrmm = c_mean(b_y);
  input_sizes_idx_1 = (endog->size[1] << 1) + 1;
  if (input_sizes_idx_1 > b_expl_temp.corr2mm->size[1]) {
    b_input_sizes_idx_1 = 0;
    input_sizes_idx_1 = 0;
  } else {
    if (input_sizes_idx_1 > b_expl_temp.corr2mm->size[1]) {
      rtDynamicBoundsError(input_sizes_idx_1, 1, b_expl_temp.corr2mm->size[1],
                           &rb_emlrtBCI);
    }
    b_input_sizes_idx_1 = input_sizes_idx_1 - 1;
    if (b_expl_temp.corr2mm->size[1] < 1) {
      rtDynamicBoundsError(b_expl_temp.corr2mm->size[1], 1,
                           b_expl_temp.corr2mm->size[1], &sb_emlrtBCI);
    }
    input_sizes_idx_1 = b_expl_temp.corr2mm->size[1];
  }
  w = b_expl_temp.corr2mm->size[0];
  loop_ub = irfmm_compare->size[0] * irfmm_compare->size[1];
  irfmm_compare->size[0] = b_expl_temp.corr2mm->size[0];
  input_sizes_idx_1 -= b_input_sizes_idx_1;
  irfmm_compare->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(irfmm_compare, loop_ub);
  shock_series_data = irfmm_compare->data;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < w; i++) {
      shock_series_data[i + irfmm_compare->size[0] * b_i] =
          b_expl_temp.corr2mm->data[i + b_expl_temp.corr2mm->size[0] *
                                            (b_input_sizes_idx_1 + b_i)];
    }
  }
  b_mean(irfmm_compare, b_y);
  b_y_data = b_y->data;
  avg_corr2mm = c_mean(b_y);
  /*  Positive vs negative shock comparison (run script lines 690-720) */
  if (settings[1] + 1.0 != c_input_sizes_idx_1) {
    rtIntegerError(settings[1] + 1.0, &f_emlrtDCI);
  }
  emxInit_real_T(&C_mean, 2);
  loop_ub = C_mean->size[0] * C_mean->size[1];
  C_mean->size[0] = opts_sign_lag;
  C_mean->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_mean, loop_ub);
  C_mean_data = C_mean->data;
  loop_ub = (int)(settings[1] + 1.0) * endog->size[1];
  for (i = 0; i < loop_ub; i++) {
    C_mean_data[i] = 0.0;
  }
  emxInit_real_T(&C_lo, 2);
  input_sizes_idx_1 = C_lo->size[0] * C_lo->size[1];
  C_lo->size[0] = opts_sign_lag;
  C_lo->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_lo, input_sizes_idx_1);
  C_lo_data = C_lo->data;
  for (i = 0; i < loop_ub; i++) {
    C_lo_data[i] = 0.0;
  }
  emxInit_real_T(&C_hi, 2);
  input_sizes_idx_1 = C_hi->size[0] * C_hi->size[1];
  C_hi->size[0] = opts_sign_lag;
  C_hi->size[1] = endog->size[1];
  emxEnsureCapacity_real_T(C_hi, input_sizes_idx_1);
  C_hi_data = C_hi->data;
  for (i = 0; i < loop_ub; i++) {
    C_hi_data[i] = 0.0;
  }
  if (l == 2) {
    unsigned int col;
    c_expl_temp = (double)endog->size[1] * (settings[1] + 1.0);
    if (!(c_expl_temp >= 0.0)) {
      rtNonNegativeError(c_expl_temp, &g_emlrtDCI);
    }
    if (c_expl_temp != (int)floor(c_expl_temp)) {
      rtIntegerError(c_expl_temp, &h_emlrtDCI);
    }
    w = b_expl_temp.irfmm->size[0];
    loop_ub = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = b_expl_temp.irfmm->size[0];
    irfmm_compare->size[1] = (int)c_expl_temp;
    emxEnsureCapacity_real_T(irfmm_compare, loop_ub);
    shock_series_data = irfmm_compare->data;
    input_sizes_idx_1 = b_expl_temp.irfmm->size[0] * (int)c_expl_temp;
    for (i = 0; i < input_sizes_idx_1; i++) {
      shock_series_data[i] = 0.0;
    }
    col = 0U;
    for (c_i = 0; c_i < opts_sign_lag; c_i++) {
      for (d_i = 0; d_i < N; d_i++) {
        col++;
        loop_ub = (c_i * N + d_i) << 1;
        if ((loop_ub + 1 < 1) || (loop_ub + 1 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 1, 1, b_expl_temp.irfmm->size[1],
                               &gb_emlrtBCI);
        }
        input_sizes_idx_1 = dummies1->size[0];
        dummies1->size[0] = w;
        emxEnsureCapacity_real_T(dummies1, input_sizes_idx_1);
        dummies1_data = dummies1->data;
        for (b_i = 0; b_i < w; b_i++) {
          dummies1_data[b_i] =
              b_expl_temp.irfmm
                  ->data[b_i + b_expl_temp.irfmm->size[0] * loop_ub];
        }
        c_expl_temp = expl_temp.norm_sign.data[0];
        b_input_sizes_idx_1 = (dummies1->size[0] / 2) << 1;
        input_sizes_idx_1 = b_input_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
          _mm_storeu_pd(&dummies1_data[b_i],
                        _mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                   _mm_loadu_pd(&dummies1_data[b_i])));
        }
        for (b_i = b_input_sizes_idx_1; b_i < w; b_i++) {
          dummies1_data[b_i] *= c_expl_temp;
        }
        if (expl_temp.norm_sign.size[0] < 2) {
          rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0], &hb_emlrtBCI);
        }
        if ((loop_ub + 2 < 1) || (loop_ub + 2 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 2, 1, b_expl_temp.irfmm->size[1],
                               &ib_emlrtBCI);
        }
        input_sizes_idx_1 = y->size[0];
        y->size[0] = w;
        emxEnsureCapacity_real_T(y, input_sizes_idx_1);
        y_data = y->data;
        for (i = 0; i < w; i++) {
          y_data[i] =
              b_expl_temp.irfmm
                  ->data[i + b_expl_temp.irfmm->size[0] * (loop_ub + 1)];
        }
        c_expl_temp = expl_temp.norm_sign.data[1];
        input_sizes_idx_1 = b_input_sizes_idx_1 - 2;
        for (i = 0; i <= input_sizes_idx_1; i += 2) {
          _mm_storeu_pd(&y_data[i], _mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                               _mm_loadu_pd(&y_data[i])));
        }
        for (i = b_input_sizes_idx_1; i < w; i++) {
          y_data[i] *= c_expl_temp;
        }
        if (dummies1->size[0] != y->size[0]) {
          rtSizeEq1DError(dummies1->size[0], y->size[0], &n_emlrtECI);
        }
        if (((int)col < 1) || ((int)col > irfmm_compare->size[1])) {
          rtDynamicBoundsError((int)col, 1, irfmm_compare->size[1],
                               &jb_emlrtBCI);
        }
        input_sizes_idx_1 = irfmm_compare->size[0];
        rtSubAssignSizeCheck(&irfmm_compare->size[0], 1, &dummies1->size[0], 1,
                             &o_emlrtECI);
        loop_ub = (irfmm_compare->size[0] / 2) << 1;
        b_input_sizes_idx_1 = loop_ub - 2;
        for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
          _mm_storeu_pd(
              &shock_series_data[b_i + irfmm_compare->size[0] * ((int)col - 1)],
              _mm_sub_pd(_mm_loadu_pd(&dummies1_data[b_i]),
                         _mm_loadu_pd(&y_data[b_i])));
        }
        for (b_i = loop_ub; b_i < input_sizes_idx_1; b_i++) {
          shock_series_data[b_i + irfmm_compare->size[0] * ((int)col - 1)] =
              dummies1_data[b_i] - y_data[b_i];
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
        b_input_sizes_idx_1 = b_y->size[0] * b_y->size[1];
        b_y->size[0] = 1;
        b_y->size[1] = endog->size[1];
        emxEnsureCapacity_real_T(b_y, b_input_sizes_idx_1);
        b_y_data = b_y->data;
        b_input_sizes_idx_1 = endog->size[1] - 1;
        loop_ub = (endog->size[1] / 2) << 1;
        input_sizes_idx_1 = loop_ub - 2;
        for (i = 0; i <= input_sizes_idx_1; i += 2) {
          dv[0] = i;
          dv[1] = i + 1;
          r = _mm_loadu_pd(&dv[0]);
          _mm_storeu_pd(&b_y_data[i], _mm_add_pd(r, _mm_set1_pd(1.0)));
        }
        for (i = loop_ub; i <= b_input_sizes_idx_1; i++) {
          b_y_data[i] = (double)i + 1.0;
        }
      }
      e_loop_ub = b_y->size[1];
      c_pm = pm->size[0];
      d_pm = pm->size[0];
      e_pm = pm->size[0];
    }
    for (c_i = 0; c_i < opts_sign_lag; c_i++) {
      double b_tmp_data[5];
      loop_ub = b_y->size[1];
      c_expl_temp = (double)N * (double)c_i;
      input_sizes_idx_1 = (e_loop_ub / 2) << 1;
      b_input_sizes_idx_1 = input_sizes_idx_1 - 2;
      for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
        _mm_storeu_pd(
            &rows_data[b_i],
            _mm_add_pd(_mm_set1_pd(c_expl_temp), _mm_loadu_pd(&b_y_data[b_i])));
      }
      for (b_i = input_sizes_idx_1; b_i < e_loop_ub; b_i++) {
        rows_data[b_i] = c_expl_temp + b_y_data[b_i];
      }
      if ((c_i + 1 < 1) || (c_i + 1 > opts_sign_lag)) {
        rtDynamicBoundsError(c_i + 1, 1, opts_sign_lag, &kb_emlrtBCI);
      }
      if (pm->size[1] < 1) {
        rtDynamicBoundsError(1, 1, pm->size[1], &lb_emlrtBCI);
      }
      for (i = 0; i < loop_ub; i++) {
        c_expl_temp = rows_data[i];
        if (c_expl_temp != (int)floor(c_expl_temp)) {
          rtIntegerError(c_expl_temp, &i_emlrtDCI);
        }
        c_expl_temp = trunc(c_expl_temp);
        if (rtIsNaN(c_expl_temp) || rtIsInf(c_expl_temp)) {
          c_expl_temp = 0.0;
        } else {
          c_expl_temp = fmod(c_expl_temp, 4.294967296E+9);
        }
        if (c_expl_temp < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_pm)) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, c_pm, &mb_emlrtBCI);
        }
        b_tmp_data[i] = shock_series_data[input_sizes_idx_1 - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &p_emlrtECI);
      for (i = 0; i < N; i++) {
        C_mean_data[c_i + C_mean->size[0] * i] = b_tmp_data[i];
      }
      if (pm->size[1] < 4) {
        rtDynamicBoundsError(4, 1, pm->size[1], &nb_emlrtBCI);
      }
      for (i = 0; i < loop_ub; i++) {
        normalize_factor = trunc(rows_data[i]);
        sign_asymmetry =
            (rtIsNaN(normalize_factor) || rtIsInf(normalize_factor));
        if (sign_asymmetry) {
          c_expl_temp = 0.0;
        } else {
          c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
        }
        if (c_expl_temp < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > d_pm)) {
          if (sign_asymmetry) {
            c_expl_temp = 0.0;
          } else {
            c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
          }
          if (c_expl_temp < 0.0) {
            input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
          } else {
            input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
          }
          rtDynamicBoundsError(input_sizes_idx_1, 1, d_pm, &ob_emlrtBCI);
        }
        if (sign_asymmetry) {
          c_expl_temp = 0.0;
        } else {
          c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
        }
        if (c_expl_temp < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
        }
        b_tmp_data[i] =
            shock_series_data[(input_sizes_idx_1 + pm->size[0] * 3) - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &q_emlrtECI);
      for (i = 0; i < N; i++) {
        C_lo_data[c_i + C_lo->size[0] * i] = b_tmp_data[i];
      }
      if (pm->size[1] < 5) {
        rtDynamicBoundsError(5, 1, pm->size[1], &pb_emlrtBCI);
      }
      for (i = 0; i < loop_ub; i++) {
        normalize_factor = trunc(rows_data[i]);
        sign_asymmetry =
            (rtIsNaN(normalize_factor) || rtIsInf(normalize_factor));
        if (sign_asymmetry) {
          c_expl_temp = 0.0;
        } else {
          c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
        }
        if (c_expl_temp < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
        }
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > e_pm)) {
          if (sign_asymmetry) {
            c_expl_temp = 0.0;
          } else {
            c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
          }
          if (c_expl_temp < 0.0) {
            input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
          } else {
            input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
          }
          rtDynamicBoundsError(input_sizes_idx_1, 1, e_pm, &qb_emlrtBCI);
        }
        if (sign_asymmetry) {
          c_expl_temp = 0.0;
        } else {
          c_expl_temp = fmod(normalize_factor, 4.294967296E+9);
        }
        if (c_expl_temp < 0.0) {
          input_sizes_idx_1 = -(int)(unsigned int)-c_expl_temp;
        } else {
          input_sizes_idx_1 = (int)(unsigned int)c_expl_temp;
        }
        b_tmp_data[i] =
            shock_series_data[(input_sizes_idx_1 + pm->size[0] * 4) - 1];
      }
      result[0] = 1;
      result[1] = N;
      b_result[0] = 1;
      b_result[1] = loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &b_result[0], 2, &r_emlrtECI);
      for (i = 0; i < N; i++) {
        C_hi_data[c_i + C_hi->size[0] * i] = b_tmp_data[i];
      }
    }
  }
  emxFreeStruct_struct_T1(&b_expl_temp);
  emxFreeStruct_struct_T(&expl_temp);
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
    } else if ((sc1_pe->size[0] != 0) && (sc1_pe->size[1] != 0)) {
      input_sizes_idx_0 = sc1_pe->size[0];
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
        if (sc1_pe->size[0] > input_sizes_idx_0) {
          input_sizes_idx_0 = sc1_pe->size[0];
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
  if ((sc1_pe->size[0] != input_sizes_idx_0) &&
      ((sc1_pe->size[0] != 0) && (sc1_pe->size[1] != 0))) {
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
    b_input_sizes_idx_1 = irfs->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (sign_asymmetry ||
      ((irfs_lower->size[0] != 0) && (irfs_lower->size[1] != 0))) {
    input_sizes_idx_1 = irfs_lower->size[1];
  } else {
    input_sizes_idx_1 = 0;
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
  if (sign_asymmetry || ((sc1_pe->size[0] != 0) && (sc1_pe->size[1] != 0))) {
    h_input_sizes_idx_1 = (signed char)sc1_pe->size[1];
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
  w = b_input_sizes_idx_1 + input_sizes_idx_1;
  opts_sign_lag = w + c_input_sizes_idx_1;
  opts_base = opts_sign_lag + d_input_sizes_idx_1;
  c_loop_ub = opts_base + e_input_sizes_idx_1;
  b_loop_ub = c_loop_ub + f_input_sizes_idx_1;
  b_pm = b_loop_ub + g_input_sizes_idx_1;
  d_loop_ub = b_pm + h_input_sizes_idx_1;
  l = d_loop_ub + i_input_sizes_idx_1;
  e_loop_ub = l + j_input_sizes_idx_1;
  c_pm = e_loop_ub + k_input_sizes_idx_1;
  d_pm = c_pm + l_input_sizes_idx_1;
  e_pm = d_pm + m_input_sizes_idx_1;
  N = e_pm + n_input_sizes_idx_1;
  e_i = N + o_input_sizes_idx_1;
  R->size[1] = (((e_i + p_input_sizes_idx_1) + q_input_sizes_idx_1) +
                r_input_sizes_idx_1) +
               sizes_idx_1;
  emxEnsureCapacity_real_T(R, loop_ub);
  shock_series_data = R->data;
  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * b_i] =
          irfs_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&irfs);
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * (b_i + b_input_sizes_idx_1)] =
          irfs_lower_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&irfs_lower);
  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((b_i + b_input_sizes_idx_1) +
                                          input_sizes_idx_1)] =
          ses_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&ses);
  loop_ub = d_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * (((b_i + b_input_sizes_idx_1) +
                                           input_sizes_idx_1) +
                                          c_input_sizes_idx_1)] =
          B_mean_data[i + result[0] * b_i];
    }
  }
  emxFree_real_T(&B_mean);
  loop_ub = e_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((((b_i + b_input_sizes_idx_1) +
                                            input_sizes_idx_1) +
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
      shock_series_data[i + R->size[0] * ((((b_i + opts_sign_lag) +
                                            d_input_sizes_idx_1) +
                                           e_input_sizes_idx_1) +
                                          f_input_sizes_idx_1)] =
          B_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&B_hi);
  loop_ub = h_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + opts_base) + e_input_sizes_idx_1) +
                                  f_input_sizes_idx_1) +
                                 g_input_sizes_idx_1)] =
          sc1_pe_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc1_pe);
  loop_ub = i_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] *
                                ((((b_i + c_loop_ub) + f_input_sizes_idx_1) +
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
                                ((((b_i + b_loop_ub) + g_input_sizes_idx_1) +
                                  h_input_sizes_idx_1) +
                                 i_input_sizes_idx_1)] =
          sc1_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc1_hi);
  input_sizes_idx_1 = k_input_sizes_idx_1;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i +
                        R->size[0] * ((((b_i + b_pm) + h_input_sizes_idx_1) +
                                       i_input_sizes_idx_1) +
                                      j_input_sizes_idx_1)] =
          sc2_pe_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc2_pe);
  input_sizes_idx_1 = l_input_sizes_idx_1;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + d_loop_ub) + i_input_sizes_idx_1) +
                                       j_input_sizes_idx_1) +
                                      k_input_sizes_idx_1)] =
          sc2_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc2_lo);
  input_sizes_idx_1 = m_input_sizes_idx_1;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i + R->size[0] * ((((b_i + l) + j_input_sizes_idx_1) +
                                           k_input_sizes_idx_1) +
                                          l_input_sizes_idx_1)] =
          sc2_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc2_hi);
  input_sizes_idx_1 = n_input_sizes_idx_1;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + e_loop_ub) + k_input_sizes_idx_1) +
                                       l_input_sizes_idx_1) +
                                      m_input_sizes_idx_1)] =
          sc5_pe_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc5_pe);
  b_input_sizes_idx_1 = o_input_sizes_idx_1;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + c_pm) + l_input_sizes_idx_1) +
                                       m_input_sizes_idx_1) +
                                      n_input_sizes_idx_1)] =
          sc5_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&sc5_lo);
  loop_ub = p_input_sizes_idx_1;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      shock_series_data[i +
                        R->size[0] * ((((b_i + d_pm) + m_input_sizes_idx_1) +
                                       n_input_sizes_idx_1) +
                                      o_input_sizes_idx_1)] =
          sc5_hi_data[i + input_sizes_idx_0 * b_i];
    }
  }
  emxFree_real_T(&sc5_hi);
  b_input_sizes_idx_1 = q_input_sizes_idx_1;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i +
                        R->size[0] * ((((i + e_pm) + n_input_sizes_idx_1) +
                                       o_input_sizes_idx_1) +
                                      p_input_sizes_idx_1)] =
          C_mean_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&C_mean);
  b_input_sizes_idx_1 = r_input_sizes_idx_1;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i + R->size[0] * ((((i + N) + o_input_sizes_idx_1) +
                                             p_input_sizes_idx_1) +
                                            q_input_sizes_idx_1)] =
          C_lo_data[b_i + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&C_lo);
  b_input_sizes_idx_1 = sizes_idx_1;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      shock_series_data[b_i + R->size[0] * ((((i + e_i) + p_input_sizes_idx_1) +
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
