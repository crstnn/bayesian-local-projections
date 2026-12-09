/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * moments_fcn.c
 *
 * Code generation for function 'moments_fcn'
 *
 */

/* Include files */
#include "moments_fcn.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "mean.h"
#include "median.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "std.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static rtBoundsCheckInfo h_emlrtBCI = {
    22,           /* lineNo */
    "fnl_mat",    /* aName */
    "moments_fcn" /* fName */
};

static rtBoundsCheckInfo i_emlrtBCI = {
    33,           /* lineNo */
    "tmpm2",      /* aName */
    "moments_fcn" /* fName */
};

static rtBoundsCheckInfo j_emlrtBCI = {
    34,           /* lineNo */
    "tmpm2",      /* aName */
    "moments_fcn" /* fName */
};

static rtBoundsCheckInfo k_emlrtBCI = {
    22,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

static rtBoundsCheckInfo l_emlrtBCI = {
    22,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

static rtBoundsCheckInfo m_emlrtBCI = {
    23,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

/* Function Definitions */
void b_moments_fcn(const emxArray_real_T *fnl_mat, emxArray_real_T *sort_out)
{
  emxArray_real_T *b_sort_out;
  emxArray_real_T *b_tmpm1;
  emxArray_real_T *tmpm1;
  const double *fnl_mat_data;
  double *b_tmpm1_data;
  double *sort_out_data;
  double *tmpm1_data;
  int i = 0;
  int i1 = 0;
  int i2;
  int i3;
  unsigned int i_ndx;
  unsigned int jjj;
  int loop_ub;
  sort_out_data = sort_out->data;
  fnl_mat_data = fnl_mat->data;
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
  sort_out->size[0] = 0;
  sort_out->size[1] = 0;
  if (fnl_mat->size[1] >= 1) {
    loop_ub = fnl_mat->size[0];
    i = (int)ceil(0.025000000000000022 * (double)fnl_mat->size[0]);
    i1 = (int)ceil(0.975 * (double)fnl_mat->size[0]);
  }
  i_ndx = 1U;
  emxInit_real_T(&tmpm1, 1);
  emxInit_real_T(&b_sort_out, 2);
  emxInit_real_T(&b_tmpm1, 1);
  while (i_ndx <= (unsigned int)fnl_mat->size[1]) {
    double b_cov_out;
    double b_var_out;
    double c_cov_out;
    double c_var_out;
    double cov_out;
    double d_cov_out;
    double d_var_out;
    double med_out;
    double mn_out;
    double std_out;
    double var_out;
    int b_loop_ub;
    int input_sizes_idx_0_tmp;
    if ((int)i_ndx > fnl_mat->size[1]) {
      rtDynamicBoundsError((int)i_ndx, 1, fnl_mat->size[1], &h_emlrtBCI);
    }
    input_sizes_idx_0_tmp = fnl_mat->size[0];
    b_loop_ub = tmpm1->size[0];
    tmpm1->size[0] = fnl_mat->size[0];
    emxEnsureCapacity_real_T(tmpm1, b_loop_ub);
    tmpm1_data = tmpm1->data;
    for (i2 = 0; i2 < loop_ub; i2++) {
      tmpm1_data[i2] = fnl_mat_data[i2 + fnl_mat->size[0] * ((int)i_ndx - 1)];
    }
    mn_out = mean(tmpm1);
    b_loop_ub = b_tmpm1->size[0];
    b_tmpm1->size[0] = tmpm1->size[0];
    emxEnsureCapacity_real_T(b_tmpm1, b_loop_ub);
    b_tmpm1_data = b_tmpm1->data;
    b_loop_ub = tmpm1->size[0] - 1;
    for (i2 = 0; i2 <= b_loop_ub; i2++) {
      b_tmpm1_data[i2] = tmpm1_data[i2];
    }
    std_out = b_std(b_tmpm1);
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
    for (jjj = 2U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 1 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 1, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 2] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 6U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 5 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 5, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      b_cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 6] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 11U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 10 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 10, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      c_cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 11] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 21U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      double cov_out_tmp;
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 20 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 20, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      d_cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 21] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      b_var_out += cov_out_tmp * cov_out_tmp;
    }
    /* calculates nth order serial correlation */
    sort(tmpm1);
    tmpm1_data = tmpm1->data;
    b_loop_ub = (int)ceil(0.975 * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &i_emlrtBCI);
    }
    b_loop_ub = (int)ceil(0.025000000000000022 * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &j_emlrtBCI);
    }
    if ((sort_out->size[1] != 9) &&
        ((sort_out->size[0] != 0) && (sort_out->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((sort_out->size[0] != 0) && (sort_out->size[1] != 0)) {
      input_sizes_idx_0_tmp = sort_out->size[0];
    } else {
      input_sizes_idx_0_tmp = 0;
    }
    b_loop_ub = b_sort_out->size[0] * b_sort_out->size[1];
    b_sort_out->size[0] = input_sizes_idx_0_tmp + 1;
    b_sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(b_sort_out, b_loop_ub);
    b_tmpm1_data = b_sort_out->data;
    for (i2 = 0; i2 < 9; i2++) {
      for (i3 = 0; i3 < input_sizes_idx_0_tmp; i3++) {
        b_tmpm1_data[i3 + b_sort_out->size[0] * i2] =
            sort_out_data[i3 + input_sizes_idx_0_tmp * i2];
      }
    }
    b_tmpm1_data[input_sizes_idx_0_tmp] = mn_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0]] = std_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 2] = med_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 3] =
        tmpm1_data[i - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 4] =
        tmpm1_data[i1 - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 5] =
        cov_out / var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 6] =
        b_cov_out / c_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 7] =
        c_cov_out / d_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 8] =
        d_cov_out / b_var_out;
    b_loop_ub = sort_out->size[0] * sort_out->size[1];
    sort_out->size[0] = b_sort_out->size[0];
    sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(sort_out, b_loop_ub);
    sort_out_data = sort_out->data;
    b_loop_ub = b_sort_out->size[0] * 9;
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      sort_out_data[i2] = b_tmpm1_data[i2];
    }
    i_ndx++;
  }
  emxFree_real_T(&b_tmpm1);
  emxFree_real_T(&b_sort_out);
  emxFree_real_T(&tmpm1);
}

void c_moments_fcn(const emxArray_real_T *fnl_mat, emxArray_real_T *sort_out)
{
  emxArray_real_T *b_sort_out;
  emxArray_real_T *b_tmpm1;
  emxArray_real_T *tmpm1;
  const double *fnl_mat_data;
  double *b_tmpm1_data;
  double *sort_out_data;
  double *tmpm1_data;
  int i = 0;
  int i1 = 0;
  int i2;
  int i3;
  unsigned int i_ndx;
  unsigned int jjj;
  int loop_ub;
  sort_out_data = sort_out->data;
  fnl_mat_data = fnl_mat->data;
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
  sort_out->size[0] = 0;
  sort_out->size[1] = 0;
  if (fnl_mat->size[1] >= 1) {
    loop_ub = fnl_mat->size[0];
    i = (int)ceil(0.15999999999999998 * (double)fnl_mat->size[0]);
    i1 = (int)ceil(0.8400000000000001 * (double)fnl_mat->size[0]);
  }
  i_ndx = 1U;
  emxInit_real_T(&tmpm1, 1);
  emxInit_real_T(&b_sort_out, 2);
  emxInit_real_T(&b_tmpm1, 1);
  while (i_ndx <= (unsigned int)fnl_mat->size[1]) {
    double b_cov_out;
    double b_var_out;
    double c_cov_out;
    double c_var_out;
    double cov_out;
    double d_cov_out;
    double d_var_out;
    double med_out;
    double mn_out;
    double std_out;
    double var_out;
    int b_loop_ub;
    int input_sizes_idx_0_tmp;
    if ((int)i_ndx > fnl_mat->size[1]) {
      rtDynamicBoundsError((int)i_ndx, 1, fnl_mat->size[1], &h_emlrtBCI);
    }
    input_sizes_idx_0_tmp = fnl_mat->size[0];
    b_loop_ub = tmpm1->size[0];
    tmpm1->size[0] = fnl_mat->size[0];
    emxEnsureCapacity_real_T(tmpm1, b_loop_ub);
    tmpm1_data = tmpm1->data;
    for (i2 = 0; i2 < loop_ub; i2++) {
      tmpm1_data[i2] = fnl_mat_data[i2 + fnl_mat->size[0] * ((int)i_ndx - 1)];
    }
    mn_out = mean(tmpm1);
    b_loop_ub = b_tmpm1->size[0];
    b_tmpm1->size[0] = tmpm1->size[0];
    emxEnsureCapacity_real_T(b_tmpm1, b_loop_ub);
    b_tmpm1_data = b_tmpm1->data;
    b_loop_ub = tmpm1->size[0] - 1;
    for (i2 = 0; i2 <= b_loop_ub; i2++) {
      b_tmpm1_data[i2] = tmpm1_data[i2];
    }
    std_out = b_std(b_tmpm1);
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
    for (jjj = 2U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 1 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 1, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 2] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 6U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 5 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 5, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      b_cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 6] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 11U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 10 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 10, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      b_var_out =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      c_cov_out +=
          b_var_out *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 11] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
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
    for (jjj = 21U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      double cov_out_tmp;
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 20 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 20, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      d_cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 21] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      b_var_out += cov_out_tmp * cov_out_tmp;
    }
    /* calculates nth order serial correlation */
    sort(tmpm1);
    tmpm1_data = tmpm1->data;
    b_loop_ub = (int)ceil(0.8400000000000001 * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &i_emlrtBCI);
    }
    b_loop_ub = (int)ceil(0.15999999999999998 * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &j_emlrtBCI);
    }
    if ((sort_out->size[1] != 9) &&
        ((sort_out->size[0] != 0) && (sort_out->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((sort_out->size[0] != 0) && (sort_out->size[1] != 0)) {
      input_sizes_idx_0_tmp = sort_out->size[0];
    } else {
      input_sizes_idx_0_tmp = 0;
    }
    b_loop_ub = b_sort_out->size[0] * b_sort_out->size[1];
    b_sort_out->size[0] = input_sizes_idx_0_tmp + 1;
    b_sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(b_sort_out, b_loop_ub);
    b_tmpm1_data = b_sort_out->data;
    for (i2 = 0; i2 < 9; i2++) {
      for (i3 = 0; i3 < input_sizes_idx_0_tmp; i3++) {
        b_tmpm1_data[i3 + b_sort_out->size[0] * i2] =
            sort_out_data[i3 + input_sizes_idx_0_tmp * i2];
      }
    }
    b_tmpm1_data[input_sizes_idx_0_tmp] = mn_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0]] = std_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 2] = med_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 3] =
        tmpm1_data[i - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 4] =
        tmpm1_data[i1 - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 5] =
        cov_out / var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 6] =
        b_cov_out / c_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 7] =
        c_cov_out / d_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 8] =
        d_cov_out / b_var_out;
    b_loop_ub = sort_out->size[0] * sort_out->size[1];
    sort_out->size[0] = b_sort_out->size[0];
    sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(sort_out, b_loop_ub);
    sort_out_data = sort_out->data;
    b_loop_ub = b_sort_out->size[0] * 9;
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      sort_out_data[i2] = b_tmpm1_data[i2];
    }
    i_ndx++;
  }
  emxFree_real_T(&b_tmpm1);
  emxFree_real_T(&b_sort_out);
  emxFree_real_T(&tmpm1);
}

void moments_fcn(const emxArray_real_T *fnl_mat, double c_level,
                 emxArray_real_T *sort_out)
{
  emxArray_real_T *b_sort_out;
  emxArray_real_T *b_tmpm1;
  emxArray_real_T *tmpm1;
  const double *fnl_mat_data;
  double cov_out_tmp;
  double d = 0.0;
  double d1 = 0.0;
  double *b_tmpm1_data;
  double *sort_out_data;
  double *tmpm1_data;
  int i;
  int i1;
  unsigned int i_ndx;
  unsigned int jjj;
  int loop_ub;
  sort_out_data = sort_out->data;
  fnl_mat_data = fnl_mat->data;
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
  sort_out->size[0] = 0;
  sort_out->size[1] = 0;
  if (fnl_mat->size[1] >= 1) {
    loop_ub = fnl_mat->size[0];
    cov_out_tmp = (1.0 - c_level) / 2.0;
    d = ceil(cov_out_tmp * (double)fnl_mat->size[0]);
    d1 = ceil((1.0 - cov_out_tmp) * (double)fnl_mat->size[0]);
  }
  i_ndx = 1U;
  emxInit_real_T(&tmpm1, 1);
  emxInit_real_T(&b_sort_out, 2);
  emxInit_real_T(&b_tmpm1, 1);
  while (i_ndx <= (unsigned int)fnl_mat->size[1]) {
    double b_cov_out;
    double b_var_out;
    double c_cov_out;
    double c_var_out;
    double cov_out;
    double d_cov_out;
    double d_var_out;
    double med_out;
    double mn_out;
    double std_out;
    double var_out;
    int b_loop_ub;
    int input_sizes_idx_0_tmp;
    if ((int)i_ndx > fnl_mat->size[1]) {
      rtDynamicBoundsError((int)i_ndx, 1, fnl_mat->size[1], &h_emlrtBCI);
    }
    input_sizes_idx_0_tmp = fnl_mat->size[0];
    b_loop_ub = tmpm1->size[0];
    tmpm1->size[0] = fnl_mat->size[0];
    emxEnsureCapacity_real_T(tmpm1, b_loop_ub);
    tmpm1_data = tmpm1->data;
    for (i = 0; i < loop_ub; i++) {
      tmpm1_data[i] = fnl_mat_data[i + fnl_mat->size[0] * ((int)i_ndx - 1)];
    }
    mn_out = mean(tmpm1);
    b_loop_ub = b_tmpm1->size[0];
    b_tmpm1->size[0] = tmpm1->size[0];
    emxEnsureCapacity_real_T(b_tmpm1, b_loop_ub);
    b_tmpm1_data = b_tmpm1->data;
    b_loop_ub = tmpm1->size[0] - 1;
    for (i = 0; i <= b_loop_ub; i++) {
      b_tmpm1_data[i] = tmpm1_data[i];
    }
    std_out = b_std(b_tmpm1);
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
    for (jjj = 2U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 1 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 1, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 2] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      var_out += cov_out_tmp * cov_out_tmp;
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
    b_cov_out = 0.0;
    for (jjj = 6U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 5 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 5, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      b_cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 6] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      b_var_out += cov_out_tmp * cov_out_tmp;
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
    c_cov_out = 0.0;
    for (jjj = 11U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 10 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 10, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      c_cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 11] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      c_var_out += cov_out_tmp * cov_out_tmp;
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
    d_cov_out = 0.0;
    for (jjj = 21U; jjj <= (unsigned int)fnl_mat->size[0]; jjj++) {
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &k_emlrtBCI);
      }
      if ((int)jjj - 20 > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj - 20, 1, input_sizes_idx_0_tmp,
                             &l_emlrtBCI);
      }
      cov_out_tmp =
          fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 1] -
          mn_out;
      d_cov_out +=
          cov_out_tmp *
          (fnl_mat_data[((int)jjj + fnl_mat->size[0] * ((int)i_ndx - 1)) - 21] -
           mn_out);
      if ((int)jjj > input_sizes_idx_0_tmp) {
        rtDynamicBoundsError((int)jjj, 1, input_sizes_idx_0_tmp, &m_emlrtBCI);
      }
      d_var_out += cov_out_tmp * cov_out_tmp;
    }
    /* calculates nth order serial correlation */
    sort(tmpm1);
    tmpm1_data = tmpm1->data;
    cov_out_tmp = (1.0 - c_level) / 2.0;
    b_loop_ub = (int)ceil((1.0 - cov_out_tmp) * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &i_emlrtBCI);
    }
    b_loop_ub = (int)ceil(cov_out_tmp * (double)fnl_mat->size[0]);
    if ((b_loop_ub < 1) || (b_loop_ub > tmpm1->size[0])) {
      rtDynamicBoundsError(b_loop_ub, 1, tmpm1->size[0], &j_emlrtBCI);
    }
    if ((sort_out->size[1] != 9) &&
        ((sort_out->size[0] != 0) && (sort_out->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((sort_out->size[0] != 0) && (sort_out->size[1] != 0)) {
      input_sizes_idx_0_tmp = sort_out->size[0];
    } else {
      input_sizes_idx_0_tmp = 0;
    }
    b_loop_ub = b_sort_out->size[0] * b_sort_out->size[1];
    b_sort_out->size[0] = input_sizes_idx_0_tmp + 1;
    b_sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(b_sort_out, b_loop_ub);
    b_tmpm1_data = b_sort_out->data;
    for (i = 0; i < 9; i++) {
      for (i1 = 0; i1 < input_sizes_idx_0_tmp; i1++) {
        b_tmpm1_data[i1 + b_sort_out->size[0] * i] =
            sort_out_data[i1 + input_sizes_idx_0_tmp * i];
      }
    }
    b_tmpm1_data[input_sizes_idx_0_tmp] = mn_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0]] = std_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 2] = med_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 3] =
        tmpm1_data[(int)d - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 4] =
        tmpm1_data[(int)d1 - 1];
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 5] =
        cov_out / var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 6] =
        b_cov_out / b_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 7] =
        c_cov_out / c_var_out;
    b_tmpm1_data[input_sizes_idx_0_tmp + b_sort_out->size[0] * 8] =
        d_cov_out / d_var_out;
    b_loop_ub = sort_out->size[0] * sort_out->size[1];
    sort_out->size[0] = b_sort_out->size[0];
    sort_out->size[1] = 9;
    emxEnsureCapacity_real_T(sort_out, b_loop_ub);
    sort_out_data = sort_out->data;
    b_loop_ub = b_sort_out->size[0] * 9;
    for (i = 0; i < b_loop_ub; i++) {
      sort_out_data[i] = b_tmpm1_data[i];
    }
    i_ndx++;
  }
  emxFree_real_T(&b_tmpm1);
  emxFree_real_T(&b_sort_out);
  emxFree_real_T(&tmpm1);
}

/* End of code generation (moments_fcn.c) */
