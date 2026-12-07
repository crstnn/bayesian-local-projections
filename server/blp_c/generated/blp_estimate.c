/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_estimate.c
 *
 * Code generation for function 'blp_estimate'
 *
 */

/* Include files */
#include "blp_estimate.h"
#include "ARp_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "CLP_fcn.h"
#include "all.h"
#include "any.h"
#include "blp_defaults.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_internal_types.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "dummy_setup_fcn.h"
#include "length.h"
#include "mean.h"
#include "moments_fcn.h"
#include "norminv.h"
#include "rng.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op(d_struct_T *in1, const struct_T *in2);

static void binary_expand_op_1(d_struct_T *in1, const struct_T *in2);

static void by_horizon(const emxArray_real_T *moments, double w, double h_max,
                       emxArray_real_T *pe, emxArray_real_T *sd,
                       emxArray_real_T *med, emxArray_real_T *lower,
                       emxArray_real_T *upper);

static void d_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static double mean_omitnan(const emxArray_real_T *X);

static void rtDimSizeGeqError(const int aDim2,
                              const rtEqualityCheckInfo *aInfo);

/* Function Definitions */
static void binary_expand_op(d_struct_T *in1, const struct_T *in2)
{
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  if (in2->irfmm->size[0] == 1) {
    loop_ub = in1->irfs->size[0];
  } else {
    loop_ub = in2->irfmm->size[0];
  }
  stride_0_0 = in1->irfs_upper->size[0] * in1->irfs_upper->size[1];
  in1->irfs_upper->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_upper, stride_0_0);
  if (in2->irfmm->size[1] == 1) {
    b_loop_ub = in1->irfs->size[1];
  } else {
    b_loop_ub = in2->irfmm->size[1];
  }
  stride_0_0 = in1->irfs_upper->size[0] * in1->irfs_upper->size[1];
  in1->irfs_upper->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_upper, stride_0_0);
  stride_0_0 = (in1->irfs->size[0] != 1);
  stride_0_1 = (in1->irfs->size[1] != 1);
  stride_1_0 = (in2->irfmm->size[0] != 1);
  stride_1_1 = (in2->irfmm->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1->irfs_upper->data[i1 + in1->irfs_upper->size[0] * i] =
          in1->irfs
              ->data[i1 * stride_0_0 + in1->irfs->size[0] * (i * stride_0_1)] +
          in2->irfmm
              ->data[i1 * stride_1_0 + in2->irfmm->size[0] * (i * stride_1_1)];
    }
  }
}

static void binary_expand_op_1(d_struct_T *in1, const struct_T *in2)
{
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  if (in2->irfmm->size[0] == 1) {
    loop_ub = in1->irfs->size[0];
  } else {
    loop_ub = in2->irfmm->size[0];
  }
  stride_0_0 = in1->irfs_lower->size[0] * in1->irfs_lower->size[1];
  in1->irfs_lower->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_lower, stride_0_0);
  if (in2->irfmm->size[1] == 1) {
    b_loop_ub = in1->irfs->size[1];
  } else {
    b_loop_ub = in2->irfmm->size[1];
  }
  stride_0_0 = in1->irfs_lower->size[0] * in1->irfs_lower->size[1];
  in1->irfs_lower->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_lower, stride_0_0);
  stride_0_0 = (in1->irfs->size[0] != 1);
  stride_0_1 = (in1->irfs->size[1] != 1);
  stride_1_0 = (in2->irfmm->size[0] != 1);
  stride_1_1 = (in2->irfmm->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1->irfs_lower->data[i1 + in1->irfs_lower->size[0] * i] =
          in1->irfs
              ->data[i1 * stride_0_0 + in1->irfs->size[0] * (i * stride_0_1)] -
          in2->irfmm
              ->data[i1 * stride_1_0 + in2->irfmm->size[0] * (i * stride_1_1)];
    }
  }
}

static void by_horizon(const emxArray_real_T *moments, double w, double h_max,
                       emxArray_real_T *pe, emxArray_real_T *sd,
                       emxArray_real_T *med, emxArray_real_T *lower,
                       emxArray_real_T *upper)
{
  static rtBoundsCheckInfo n_emlrtBCI = {
      289,         /* lineNo */
      "pe",        /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      289,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      289,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      290,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      290,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      291,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      292,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      293,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      285,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      285,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo f_emlrtDCI = {
      287,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      289,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,          /* nDims */
      289,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,          /* nDims */
      290,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,          /* nDims */
      291,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      -1,          /* nDims */
      292,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      -1,          /* nDims */
      293,         /* lineNo */
      "by_horizon" /* fName */
  };
  emxArray_int32_T *r1;
  emxArray_real_T *r;
  emxArray_real_T *rows;
  const double *moments_data;
  double *lower_data;
  double *med_data;
  double *pe_data;
  double *r2;
  double *rows_data;
  double *sd_data;
  double *upper_data;
  int iv[2];
  int iv1[2];
  int b_loop_ub;
  int h;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int *r3;
  moments_data = moments->data;
  /* BY_HORIZON  Rearrange moments_fcn rows (w per horizon) into (h_max+1) x w
   */
  /*    matrices of mean, std dev, median, lower and upper percentile, as the */
  /*    run script's "Store ... in same format as CLP" loops did. */
  if (!(h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(h_max + 1.0, &d_emlrtDCI);
  }
  if (h_max + 1.0 != (int)floor(h_max + 1.0)) {
    rtIntegerError(h_max + 1.0, &e_emlrtDCI);
  }
  i = (int)(h_max + 1.0);
  i1 = pe->size[0] * pe->size[1];
  pe->size[0] = (int)(h_max + 1.0);
  loop_ub = (int)w;
  pe->size[1] = (int)w;
  emxEnsureCapacity_real_T(pe, i1);
  pe_data = pe->data;
  b_loop_ub = (int)(h_max + 1.0) * (int)w;
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    pe_data[i2] = 0.0;
  }
  i1 = sd->size[0] * sd->size[1];
  sd->size[0] = (int)(h_max + 1.0);
  sd->size[1] = (int)w;
  emxEnsureCapacity_real_T(sd, i1);
  sd_data = sd->data;
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    sd_data[i2] = 0.0;
  }
  i1 = med->size[0] * med->size[1];
  med->size[0] = (int)(h_max + 1.0);
  med->size[1] = (int)w;
  emxEnsureCapacity_real_T(med, i1);
  med_data = med->data;
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    med_data[i2] = 0.0;
  }
  i1 = lower->size[0] * lower->size[1];
  lower->size[0] = (int)(h_max + 1.0);
  lower->size[1] = (int)w;
  emxEnsureCapacity_real_T(lower, i1);
  lower_data = lower->data;
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    lower_data[i2] = 0.0;
  }
  i1 = upper->size[0] * upper->size[1];
  upper->size[0] = (int)(h_max + 1.0);
  upper->size[1] = (int)w;
  emxEnsureCapacity_real_T(upper, i1);
  upper_data = upper->data;
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    upper_data[i2] = 0.0;
  }
  if (h_max != h_max) {
    rtIntegerError(h_max, &f_emlrtDCI);
  }
  emxInit_real_T(&rows, 2);
  rows_data = rows->data;
  emxInit_real_T(&r, 2);
  emxInit_int32_T(&r1, 1);
  for (h = 0; h < i; h++) {
    double a_tmp;
    double b;
    a_tmp = w * (double)h;
    b = a_tmp + w;
    if (b < a_tmp + 1.0) {
      rows->size[0] = 1;
      rows->size[1] = 0;
    } else {
      i1 = rows->size[0] * rows->size[1];
      rows->size[0] = 1;
      b_loop_ub = (int)(b - (a_tmp + 1.0));
      rows->size[1] = b_loop_ub + 1;
      emxEnsureCapacity_real_T(rows, i1);
      rows_data = rows->data;
      for (i2 = 0; i2 <= b_loop_ub; i2++) {
        rows_data[i2] = (a_tmp + 1.0) + (double)i2;
      }
    }
    if ((h + 1 < 1) || (h + 1 > (int)(h_max + 1.0))) {
      rtDynamicBoundsError(h + 1, 1, (int)(h_max + 1.0), &n_emlrtBCI);
    }
    if (moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, moments->size[1], &o_emlrtBCI);
    }
    i1 = r->size[0] * r->size[1];
    r->size[0] = 1;
    b_loop_ub = rows->size[1];
    r->size[1] = rows->size[1];
    emxEnsureCapacity_real_T(r, i1);
    r2 = r->data;
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      if (rows_data[i2] != (int)floor(rows_data[i2])) {
        rtIntegerError(rows_data[i2], &g_emlrtDCI);
      }
      i1 = (int)rows_data[i2];
      if ((i1 < 1) || (i1 > moments->size[0])) {
        rtDynamicBoundsError(i1, 1, moments->size[0], &p_emlrtBCI);
      }
      r2[i2] = moments_data[i1 - 1];
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &b_emlrtECI);
    for (i2 = 0; i2 < loop_ub; i2++) {
      pe_data[h + pe->size[0] * i2] = r2[i2];
    }
    if (moments->size[1] < 2) {
      rtDynamicBoundsError(2, 1, moments->size[1], &q_emlrtBCI);
    }
    i1 = r1->size[0];
    r1->size[0] = rows->size[1];
    emxEnsureCapacity_int32_T(r1, i1);
    r3 = r1->data;
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      i1 = (int)rows_data[i2];
      if ((i1 < 1) || (i1 > moments->size[0])) {
        rtDynamicBoundsError(i1, 1, moments->size[0], &r_emlrtBCI);
      }
      r3[i2] = i1;
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &c_emlrtECI);
    for (i2 = 0; i2 < loop_ub; i2++) {
      sd_data[h + sd->size[0] * i2] =
          moments_data[(r3[i2] + moments->size[0]) - 1];
    }
    if (moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, moments->size[1], &s_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &d_emlrtECI);
    for (i2 = 0; i2 < loop_ub; i2++) {
      med_data[h + med->size[0] * i2] =
          moments_data[(r3[i2] + moments->size[0] * 2) - 1];
    }
    if (moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, moments->size[1], &t_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &e_emlrtECI);
    for (i2 = 0; i2 < loop_ub; i2++) {
      lower_data[h + lower->size[0] * i2] =
          moments_data[(r3[i2] + moments->size[0] * 3) - 1];
    }
    if (moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, moments->size[1], &u_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &f_emlrtECI);
    for (i2 = 0; i2 < loop_ub; i2++) {
      upper_data[h + upper->size[0] * i2] =
          moments_data[(r3[i2] + moments->size[0] * 4) - 1];
    }
  }
  emxFree_int32_T(&r1);
  emxFree_real_T(&r);
  emxFree_real_T(&rows);
}

static void d_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "NaN values cannot be converted to logicals.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static double mean_omitnan(const emxArray_real_T *X)
{
  static rtBoundsCheckInfo n_emlrtBCI = {
      272,           /* lineNo */
      "x",           /* aName */
      "mean_omitnan" /* fName */
  };
  emxArray_boolean_T *b;
  emxArray_int32_T *r;
  emxArray_real_T *b_X;
  const double *X_data;
  double m;
  double *b_X_data;
  int i;
  int loop_ub;
  int partialTrueCount;
  int *r1;
  bool *b_data;
  X_data = X->data;
  /* MEAN_OMITNAN  mean(mean(X)) as before when X has no NaN; otherwise the mean
   */
  /*    of the non-NaN entries (e.g., LP-IV, where the h = 0 entry for the */
  /*    instrumented variable is NaN). NaN if every entry is NaN or X is empty.
   */
  emxInit_boolean_T(&b, 1);
  loop_ub = X->size[0] * X->size[1];
  partialTrueCount = b->size[0];
  b->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(b, partialTrueCount);
  b_data = b->data;
  for (i = 0; i < loop_ub; i++) {
    b_data[i] = rtIsNaN(X_data[i]);
  }
  if (!any(b)) {
    emxInit_real_T(&b_X, 2);
    b_mean(X, b_X);
    m = c_mean(b_X);
    emxFree_real_T(&b_X);
  } else {
    int trueCount;
    trueCount = 0;
    for (i = 0; i < loop_ub; i++) {
      if (!b_data[i]) {
        trueCount++;
      }
    }
    emxInit_int32_T(&r, 1);
    partialTrueCount = r->size[0];
    r->size[0] = trueCount;
    emxEnsureCapacity_int32_T(r, partialTrueCount);
    r1 = r->data;
    partialTrueCount = 0;
    for (i = 0; i < loop_ub; i++) {
      if (!b_data[i]) {
        r1[partialTrueCount] = i;
        partialTrueCount++;
      }
    }
    trueCount = r->size[0];
    for (i = 0; i < trueCount; i++) {
      if (r1[i] > loop_ub - 1) {
        rtDynamicBoundsError(r1[i], 0, loop_ub - 1, &n_emlrtBCI);
      }
    }
    if (r->size[0] == 0) {
      m = rtNaN;
    } else {
      emxInit_real_T(&b_X, 1);
      partialTrueCount = b_X->size[0];
      b_X->size[0] = r->size[0];
      emxEnsureCapacity_real_T(b_X, partialTrueCount);
      b_X_data = b_X->data;
      for (i = 0; i < trueCount; i++) {
        b_X_data[i] = X_data[r1[i]];
      }
      m = mean(b_X);
      emxFree_real_T(&b_X);
    }
    emxFree_int32_T(&r);
  }
  emxFree_boolean_T(&b);
  return m;
}

static void rtDimSizeGeqError(const int aDim2, const rtEqualityCheckInfo *aInfo)
{
  fprintf(stderr,
          "Size overflow error on dimension %d: upper bound is %d, but actual "
          "size is %d.",
          aInfo->nDims, 2, aDim2);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

void blp_estimate(const emxArray_real_T *endogenous_variables,
                  const emxArray_real_T *shock, const b_struct_T *opts,
                  d_struct_T *est)
{
  static rtBoundsCheckInfo ab_emlrtBCI = {
      187,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo bb_emlrtBCI = {
      187,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo cb_emlrtBCI = {
      192,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo db_emlrtBCI = {
      192,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo eb_emlrtBCI = {
      192,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo fb_emlrtBCI = {
      194,           /* lineNo */
      "irfdiffmm",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo gb_emlrtBCI = {
      194,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo hb_emlrtBCI = {
      194,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo ib_emlrtBCI = {
      200,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo jb_emlrtBCI = {
      200,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo kb_emlrtBCI = {
      202,           /* lineNo */
      "irfdiffmm",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo lb_emlrtBCI = {
      240,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo mb_emlrtBCI = {
      240,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      155,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo nb_emlrtBCI = {
      240,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      155,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo ob_emlrtBCI = {
      240,             /* lineNo */
      "irfmm_compare", /* aName */
      "blp_estimate"   /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      155,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo pb_emlrtBCI = {
      220,           /* lineNo */
      "corr2mm",     /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      159,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo qb_emlrtBCI = {
      220,           /* lineNo */
      "corr2mm",     /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      159,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo rb_emlrtBCI = {
      116,           /* lineNo */
      "dummies_all", /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      159,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo sb_emlrtBCI = {
      116,           /* lineNo */
      "dummies_all", /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      159,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      160,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      160,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      160,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo x_emlrtBCI = {
      161,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo y_emlrtBCI = {
      161,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      189,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      229,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo f_emlrtDCI = {
      229,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      234,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      234,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      236,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo j_emlrtDCI = {
      220,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo k_emlrtDCI = {
      116,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      2,             /* nDims */
      81,            /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      2,             /* nDims */
      82,            /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      2,             /* nDims */
      138,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      -1,            /* nDims */
      159,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      -1,            /* nDims */
      160,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      1,             /* nDims */
      167,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      2,             /* nDims */
      167,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      1,             /* nDims */
      168,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo j_emlrtECI = {
      2,             /* nDims */
      168,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo k_emlrtECI = {
      -1,            /* nDims */
      192,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo l_emlrtECI = {
      -1,            /* nDims */
      194,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo m_emlrtECI = {
      -1,            /* nDims */
      200,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo n_emlrtECI = {
      -1,            /* nDims */
      202,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo o_emlrtECI = {
      -1,            /* nDims */
      240,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      13,              /* lineNo */
      "toLogicalCheck" /* fName */
  };
  e_struct_T expl_temp;
  emxArray_boolean_T *b_dummies_all;
  emxArray_boolean_T *r;
  emxArray_boolean_T *r1;
  emxArray_real_T *a__1;
  emxArray_real_T *a__4;
  emxArray_real_T *b;
  emxArray_real_T *b_b;
  emxArray_real_T *dummies_all;
  emxArray_real_T *irfmm_compare;
  emxArray_real_T *posterior_moments_compare;
  emxArray_real_T *sc_lower;
  emxArray_real_T *sc_pe;
  emxArray_real_T *sc_sd;
  emxArray_real_T *sc_upper;
  emxArray_real_T *shock_series;
  f_struct_T copts;
  struct_T b_expl_temp;
  double normalize_factor_b_data[2];
  double normalize_factor_data[2];
  const double *shock_data;
  double expl_temp_tmp;
  double smoothing;
  double y;
  double *irfmm_compare_data;
  double *sc_pe_data;
  double *sc_sd_data;
  double *shock_series_data;
  int b_shock[2];
  int dummy_eq_size[2];
  int N;
  int T;
  int b_i;
  int b_sizes_idx_1;
  int c_i;
  int d_i;
  int i;
  int input_sizes_idx_1;
  int k;
  int l;
  int loop_ub;
  bool dummy_eq_data[70];
  bool tmp_data[14];
  bool empty_non_axis_sizes;
  bool *dummies_all_data;
  bool *r2;
  shock_data = shock->data;
  /* BLP_ESTIMATE  Bayesian Local Projections (BLP) with classical LP for
   * comparison. */
  /*  */
  /*    est = BLP_ESTIMATE(endogenous_variables, shock, opts) */
  /*  */
  /*    Everything BLP_Gibbs_linear_NZ_run.m computes, as one function: the */
  /*    classical LP, the BLP Gibbs sampler (BLP_gibbs_linear_core.m), the */
  /*    optional normalization, the posterior moments, the serial-correlation */
  /*    diagnostics and, with two shock sides, the contractionary vs */
  /*    expansionary comparison. It draws nothing and writes no files (see */
  /*    blp_plot.m and blp_report.m), so it can also be compiled with MATLAB */
  /*    Coder (the BLP web tool does this). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary
   */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections
   * Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper
   * (forthcoming). */
  /*  */
  /*    Inputs */
  /*      endogenous_variables  T x N response variables; with proxy_first = 1
   */
  /*                            the first is the variable the shock proxies for
   */
  /*      shock                 T x k shock/instrument series (raw: positive and
   */
  /*                            negative parts are split here when */
  /*                            opts.sign_asymmetry is true) */
  /*      opts                  struct of settings. Every field is optional; */
  /*                            an omitted field takes its default. All */
  /*                            settings and defaults are listed in */
  /*                            blp_defaults.m; see BLP_Gibbs_linear_NZ_run.m */
  /*                            for what each one does. A misspelled option */
  /*                            name stops with an error. */
  /*  */
  /*    Output (struct est) */
  /*      irfs, ses, irfs_lower, irfs_upper    classical LP, (h_max+1) x (l*N)
   */
  /*      Bayes_irfs, Bayes_ses, Bayes_irfs_median, Bayes_irfs_lower, */
  /*      Bayes_irfs_upper                     BLP, (h_max+1) x (l*N) */
  /*      posterior_moments                    moments_fcn of the IRF draws (and
   */
  /*                                           of the change-in-IRF draws with
   */
  /*                                           smoothing), as in results.txt */
  /*      avg_corrhmm, avg_corrmm, avg_corr2mm summary serial correlations */
  /*      sc_pe, sc_sd, sc_lower, sc_upper     serial correlation of residuals
   */
  /*      sc2_pe, sc2_lower, sc2_upper         (95%) of orders sc_orders(1), */
  /*      sc5_pe, sc5_sd, sc5_lower, sc5_upper sc_orders(2) and sc_orders(3), */
  /*                                           (h_max+1) x N; NaN where
   * undefined */
  /*      sc_orders                            [1, L+1, L+4] for L lagged */
  /*                                           previous-horizon disturbances */
  /*                                           ([1 2 5] in the baseline; the */
  /*                                           field names keep the baseline */
  /*                                           orders) */
  /*      Bayes_irfs_compare, Bayes_ses_compare, Bayes_irfs_lower_compare, */
  /*      Bayes_irfs_upper_compare             with l > 1: first side minus the
   */
  /*                                           others, (h_max+1) x ((l-1)*N); */
  /*                                           empty otherwise */
  /*      irfmm, irfdiffmm                     the IRF draws after normalization
   */
  /*      N, k, l, h_max, c_level, norm_sign, iv, prior_only, smoothing */
  /*                                           settings the plots/report need */
  /*      opts                                 every setting used, including */
  /*                                           defaults (from blp_defaults.m) */
  emxInit_real_T(&shock_series, 2);
  input_sizes_idx_1 = shock->size[0];
  T = shock_series->size[0] * shock_series->size[1];
  shock_series->size[0] = shock->size[0];
  shock_series->size[1] = 1;
  emxEnsureCapacity_real_T(shock_series, T);
  shock_series_data = shock_series->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    shock_series_data[i] = shock_data[i];
  }
  /* the shock/instrument series used below (split by sign under sign_asymmetry)
   */
  /* MATLAB Coder (no effect in MATLAB) */
  blp_defaults(opts, endogenous_variables->size[0], &est->opts);
  /* every setting, with the defaults for any not given (see blp_defaults.m) */
  rng(est->opts.seed);
  /* fix seed for replicability */
  /*  DATA */
  expl_temp.norm_sign.size[0] = 1;
  expl_temp.norm_sign.data[0] = 1.0;
  /* 1 normalizes as a contractionary monetary policy shock */
  emxInit_boolean_T(&r, 2);
  T = r->size[0] * r->size[1];
  r->size[0] = shock->size[0];
  r->size[1] = 1;
  emxEnsureCapacity_boolean_T(r, T);
  dummies_all_data = r->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    dummies_all_data[i] = (shock_data[i] > 0.0);
  }
  b_shock[0] = shock->size[0];
  b_shock[1] = 1;
  if (shock->size[0] != r->size[0]) {
    rtSizeEqNDCheck(&b_shock[0], &r->size[0], &b_emlrtECI);
  }
  emxInit_boolean_T(&r1, 2);
  T = r1->size[0] * r1->size[1];
  r1->size[0] = shock->size[0];
  r1->size[1] = 1;
  emxEnsureCapacity_boolean_T(r1, T);
  r2 = r1->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    r2[i] = (shock_data[i] < 0.0);
  }
  b_shock[0] = shock->size[0];
  b_shock[1] = 1;
  if (shock->size[0] != r1->size[0]) {
    rtSizeEqNDCheck(&b_shock[0], &r1->size[0], &c_emlrtECI);
  }
  emxInitStruct_struct_T4(&b_expl_temp);
  if (est->opts.sign_asymmetry) {
    signed char b_input_sizes_idx_1;
    signed char sizes_idx_1;
    expl_temp.norm_sign.size[0] = 2;
    expl_temp.norm_sign.data[0] = 1.0;
    expl_temp.norm_sign.data[1] = -1.0;
    /* multiplies second shock by -1 to normalize as an expansionary shock */
    T = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
    b_expl_temp.irfmm->size[0] = shock->size[0];
    b_expl_temp.irfmm->size[1] = 1;
    emxEnsureCapacity_real_T(b_expl_temp.irfmm, T);
    T = b_expl_temp.irfdiffmm->size[0] * b_expl_temp.irfdiffmm->size[1];
    b_expl_temp.irfdiffmm->size[0] = shock->size[0];
    b_expl_temp.irfdiffmm->size[1] = 1;
    emxEnsureCapacity_real_T(b_expl_temp.irfdiffmm, T);
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_expl_temp.irfmm->data[i] = shock_data[i] * (double)dummies_all_data[i];
      b_expl_temp.irfdiffmm->data[i] = -(shock_data[i] * (double)r2[i]);
    }
    if (b_expl_temp.irfmm->size[0] != 0) {
      input_sizes_idx_1 = b_expl_temp.irfmm->size[0];
    } else if (b_expl_temp.irfdiffmm->size[0] != 0) {
      input_sizes_idx_1 = b_expl_temp.irfdiffmm->size[0];
    } else {
      input_sizes_idx_1 = 0;
    }
    if ((b_expl_temp.irfmm->size[0] != input_sizes_idx_1) &&
        (b_expl_temp.irfmm->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((b_expl_temp.irfdiffmm->size[0] != input_sizes_idx_1) &&
        (b_expl_temp.irfdiffmm->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || (b_expl_temp.irfmm->size[0] != 0)) {
      b_input_sizes_idx_1 = 1;
    } else {
      b_input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes || (b_expl_temp.irfdiffmm->size[0] != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    T = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = input_sizes_idx_1;
    shock_series->size[1] = b_input_sizes_idx_1 + sizes_idx_1;
    emxEnsureCapacity_real_T(shock_series, T);
    shock_series_data = shock_series->data;
    T = b_input_sizes_idx_1;
    for (i = 0; i < T; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        shock_series_data[b_i] = b_expl_temp.irfmm->data[b_i];
      }
    }
    T = sizes_idx_1;
    for (i = 0; i < T; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        shock_series_data[b_i + shock_series->size[0] * b_input_sizes_idx_1] =
            b_expl_temp.irfdiffmm->data[b_i];
      }
    }
  }
  emxFree_boolean_T(&r1);
  emxFree_boolean_T(&r);
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];
  /* number of endogenous variables */
  emxInit_real_T(&dummies_all, 2);
  dummy_setup_fcn(est->opts.dummies, est->opts.dummy_equations.data,
                  est->opts.dummy_equations.size, est->opts.dummies1,
                  est->opts.dummies2, T, endogenous_variables->size[1],
                  dummies_all, dummy_eq_data, dummy_eq_size);
  shock_series_data = dummies_all->data;
  /* dummies and the equations they enter (see dummy_setup_fcn.m) */
  k = shock_series->size[1];
  /* number of shocks series */
  if (rtIsNaN(est->opts.iv)) {
    d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (est->opts.iv != 0.0) {
    if (rtIsNaN(est->opts.proxy_first)) {
      d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (!(est->opts.proxy_first != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if (est->opts.iv != 0.0) {
    if (est->opts.sign_asymmetry) {
      l = 2;
    } else {
      l = 1;
    }
  } else {
    l = shock_series->size[1];
    /* number of shocks/instrumented variables (one shock per instrumented
     * variable in the non-IV case) */
  }
  /*  GLOBAL SETTINGS */
  /* default 20 quarters, or 60 months when monthly=1 */
  /* Each dummy must be nonzero in the sample of every horizon's regression */
  /* (observations p+1+h to T); otherwise its column is all zeros there */
  emxInit_boolean_T(&b_dummies_all, 2);
  if ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0)) {
    y = (est->opts.p + 1.0) + est->opts.h_max;
    if (T >= y) {
      if (y > T) {
        b_sizes_idx_1 = 0;
        T = 0;
      } else {
        if (y != (int)floor(y)) {
          rtIntegerError(y, &k_emlrtDCI);
        }
        if (((int)y < 1) || ((int)y > dummies_all->size[0])) {
          rtDynamicBoundsError((int)y, 1, dummies_all->size[0], &rb_emlrtBCI);
        }
        b_sizes_idx_1 = (int)y - 1;
        if ((T < 1) || (T > dummies_all->size[0])) {
          rtDynamicBoundsError(T, 1, dummies_all->size[0], &sb_emlrtBCI);
        }
      }
      input_sizes_idx_1 = T - b_sizes_idx_1;
      T = b_dummies_all->size[0] * b_dummies_all->size[1];
      b_dummies_all->size[0] = input_sizes_idx_1;
      loop_ub = dummies_all->size[1];
      b_dummies_all->size[1] = dummies_all->size[1];
      emxEnsureCapacity_boolean_T(b_dummies_all, T);
      dummies_all_data = b_dummies_all->data;
      for (b_i = 0; b_i < loop_ub; b_i++) {
        for (i = 0; i < input_sizes_idx_1; i++) {
          dummies_all_data[i + b_dummies_all->size[0] * b_i] =
              (shock_series_data[(b_sizes_idx_1 + i) +
                                 dummies_all->size[0] * b_i] != 0.0);
        }
      }
      b_any(b_dummies_all, tmp_data, b_shock);
      if (!all(tmp_data, b_shock)) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
    }
  }
  emxFree_boolean_T(&b_dummies_all);
  if (rtIsNaN(est->opts.normalize)) {
    d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (est->opts.normalize != 0.0) {
    if (rtIsNaN(est->opts.proxy_first)) {
      d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (!(est->opts.proxy_first != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if ((est->opts.ps == 1.0) &&
      ((est->opts.ld != 1.0) || (est->opts.iv != 0.0))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }
  /* default 0.68, or 0.99 when prior_only=1 */
  /*  AUTOCORRELATION CORRECTION */
  if (est->opts.leads == -1.0) {
    emxInit_real_T(&a__1, 2);
    ARp_fcn(shock_series, est->opts.p, a__1, b_expl_temp.irfmm);
    emxFree_real_T(&a__1);
    /* no dummies (empty arrays rather than 0, 0 so MATLAB Coder sees consistent
     * types) */
    if (b_expl_temp.irfmm->size[1] > 2) {
      rtDimSizeGeqError(b_expl_temp.irfmm->size[1], &d_emlrtECI);
    }
    T = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = b_expl_temp.irfmm->size[0];
    shock_series->size[1] = b_expl_temp.irfmm->size[1];
    emxEnsureCapacity_real_T(shock_series, T);
    shock_series_data = shock_series->data;
    T = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
    for (b_i = 0; b_i < T; b_i++) {
      shock_series_data[b_i] = b_expl_temp.irfmm->data[b_i];
    }
  }
  /*  PRIORS (only the smoothing switch is needed here; the core reads the rest)
   */
  smoothing = est->opts.smoothing;
  /*  Internal/derived settings */
  /*  Classical LP using OLS or IV */
  CLP_fcn(endogenous_variables, est->opts.block_exogenous_controls,
          shock_series, l, dummies_all, dummy_eq_data, dummy_eq_size,
          expl_temp.norm_sign.data, expl_temp.norm_sign.size[0], est->opts.iv,
          est->opts.h_max, est->opts.p, est->opts.ld, est->opts.leads,
          est->opts.ps, est->opts.trend, est->irfs, est->ses, b_expl_temp.irfmm,
          b_expl_temp.irfdiffmm);
  emxFree_real_T(&dummies_all);
  emxInit_real_T(&b, 1);
  if (est->opts.normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on OCR */
    for (i = 0; i < l; i++) {
      if (est->irfs->size[0] < 1) {
        rtDynamicBoundsError(1, 1, est->irfs->size[0], &n_emlrtBCI);
      }
      if (i + 1 > est->irfs->size[1]) {
        rtDynamicBoundsError(i + 1, 1, est->irfs->size[1], &o_emlrtBCI);
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(i + 1, 1, l, &p_emlrtBCI);
      }
      normalize_factor_data[i] = est->irfs->data[est->irfs->size[0] * i];
    }
    for (i = 0; i < N; i++) {
      for (c_i = 0; c_i < l; c_i++) {
        input_sizes_idx_1 = (i * l + c_i) + 1;
        if (input_sizes_idx_1 > est->irfs->size[1]) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, est->irfs->size[1],
                               &q_emlrtBCI);
        }
        if (c_i + 1 > expl_temp.norm_sign.size[0]) {
          rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0], &r_emlrtBCI);
        }
        if (input_sizes_idx_1 > est->irfs->size[1]) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, est->irfs->size[1],
                               &s_emlrtBCI);
        }
        loop_ub = est->irfs->size[0];
        T = b->size[0];
        b->size[0] = est->irfs->size[0];
        emxEnsureCapacity_real_T(b, T);
        shock_series_data = b->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          shock_series_data[b_i] =
              est->irfs
                  ->data[b_i + est->irfs->size[0] * (input_sizes_idx_1 - 1)];
        }
        if (c_i + 1 > l) {
          rtDynamicBoundsError(c_i + 1, 1, l, &t_emlrtBCI);
        }
        for (b_i = 0; b_i < loop_ub; b_i++) {
          shock_series_data[b_i] = expl_temp.norm_sign.data[c_i] *
                                   shock_series_data[b_i] /
                                   normalize_factor_data[c_i];
        }
        rtSubAssignSizeCheck(&est->irfs->size[0], 1, &b->size[0], 1,
                             &e_emlrtECI);
        for (b_i = 0; b_i < loop_ub; b_i++) {
          est->irfs->data[b_i + est->irfs->size[0] * (input_sizes_idx_1 - 1)] =
              shock_series_data[b_i];
        }
        if (input_sizes_idx_1 > est->ses->size[1]) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, est->ses->size[1],
                               &u_emlrtBCI);
        }
        if (c_i + 1 > l) {
          rtDynamicBoundsError(c_i + 1, 1, l, &v_emlrtBCI);
        }
        y = fabs(normalize_factor_data[c_i]);
        if (input_sizes_idx_1 > est->ses->size[1]) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, est->ses->size[1],
                               &w_emlrtBCI);
        }
        loop_ub = est->ses->size[0];
        T = b->size[0];
        b->size[0] = est->ses->size[0];
        emxEnsureCapacity_real_T(b, T);
        shock_series_data = b->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          shock_series_data[b_i] =
              est->ses
                  ->data[b_i + est->ses->size[0] * (input_sizes_idx_1 - 1)] /
              y;
        }
        rtSubAssignSizeCheck(&est->ses->size[0], 1, &b->size[0], 1,
                             &f_emlrtECI);
        for (b_i = 0; b_i < loop_ub; b_i++) {
          est->ses->data[b_i + est->ses->size[0] * (input_sizes_idx_1 - 1)] =
              shock_series_data[b_i];
        }
        if (est->ses->size[0] < 1) {
          rtDynamicBoundsError(1, 1, est->ses->size[0], &x_emlrtBCI);
        }
        if (c_i + 1 > est->ses->size[1]) {
          rtDynamicBoundsError(c_i + 1, 1, est->ses->size[1], &y_emlrtBCI);
        }
        est->ses->data[est->ses->size[0] * c_i] = 0.0;
      }
    }
  }
  /* Construct confidence bands */
  y = norminv(1.0 - (1.0 - est->opts.c_level) / 2.0);
  T = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
  b_expl_temp.irfmm->size[0] = est->ses->size[0];
  b_expl_temp.irfmm->size[1] = est->ses->size[1];
  emxEnsureCapacity_real_T(b_expl_temp.irfmm, T);
  T = est->ses->size[0] * est->ses->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    b_expl_temp.irfmm->data[b_i] = y * est->ses->data[b_i];
  }
  if ((est->irfs->size[0] != b_expl_temp.irfmm->size[0]) &&
      ((est->irfs->size[0] != 1) && (b_expl_temp.irfmm->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[0], b_expl_temp.irfmm->size[0],
                                &g_emlrtECI);
  }
  if ((est->irfs->size[1] != b_expl_temp.irfmm->size[1]) &&
      ((est->irfs->size[1] != 1) && (b_expl_temp.irfmm->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[1], b_expl_temp.irfmm->size[1],
                                &h_emlrtECI);
  }
  if ((est->irfs->size[0] == b_expl_temp.irfmm->size[0]) &&
      (est->irfs->size[1] == b_expl_temp.irfmm->size[1])) {
    T = est->irfs_lower->size[0] * est->irfs_lower->size[1];
    est->irfs_lower->size[0] = est->irfs->size[0];
    est->irfs_lower->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_lower, T);
    T = est->irfs->size[0] * est->irfs->size[1];
    for (b_i = 0; b_i < T; b_i++) {
      est->irfs_lower->data[b_i] =
          est->irfs->data[b_i] - b_expl_temp.irfmm->data[b_i];
    }
  } else {
    binary_expand_op_1(est, &b_expl_temp);
  }
  if ((est->irfs->size[0] != b_expl_temp.irfmm->size[0]) &&
      ((est->irfs->size[0] != 1) && (b_expl_temp.irfmm->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[0], b_expl_temp.irfmm->size[0],
                                &i_emlrtECI);
  }
  if ((est->irfs->size[1] != b_expl_temp.irfmm->size[1]) &&
      ((est->irfs->size[1] != 1) && (b_expl_temp.irfmm->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[1], b_expl_temp.irfmm->size[1],
                                &j_emlrtECI);
  }
  if ((est->irfs->size[0] == b_expl_temp.irfmm->size[0]) &&
      (est->irfs->size[1] == b_expl_temp.irfmm->size[1])) {
    T = est->irfs_upper->size[0] * est->irfs_upper->size[1];
    est->irfs_upper->size[0] = est->irfs->size[0];
    est->irfs_upper->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_upper, T);
    T = est->irfs->size[0] * est->irfs->size[1];
    for (b_i = 0; b_i < T; b_i++) {
      est->irfs_upper->data[b_i] =
          est->irfs->data[b_i] + b_expl_temp.irfmm->data[b_i];
    }
  } else {
    binary_expand_op(est, &b_expl_temp);
  }
  /*  Bayesian LP using Gibbs -- via BLP_gibbs_linear_core.m */
  /* Every setting goes to the core, plus the internal ones derived above */
  expl_temp_tmp = l;
  expl_temp.l = l;
  emxInitStruct_struct_T3(&copts);
  b_blp_defaults(opts, endogenous_variables->size[0], expl_temp, &copts);
  BLP_gibbs_linear_core(endogenous_variables, shock_series, &copts,
                        &b_expl_temp);
  emxFreeStruct_struct_T3(&copts);
  emxFree_real_T(&shock_series);
  if (est->opts.normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on OCR */
    for (i = 0; i < l; i++) {
      if (i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfmm->size[1],
                             &ab_emlrtBCI);
      }
      input_sizes_idx_1 = b_expl_temp.irfmm->size[0];
      T = b->size[0];
      b->size[0] = b_expl_temp.irfmm->size[0];
      emxEnsureCapacity_real_T(b, T);
      shock_series_data = b->data;
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        shock_series_data[b_i] =
            b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] * i];
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(i + 1, 1, l, &bb_emlrtBCI);
      }
      normalize_factor_b_data[i] = mean(b);
      /* normalize with posterior mean to get identical results to OLS given
       * diffuse/improper priors */
    }
    input_sizes_idx_1 = (int)(est->opts.h_max + 1.0);
    if (est->opts.h_max != est->opts.h_max) {
      rtIntegerError(est->opts.h_max, &d_emlrtDCI);
    }
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < N; c_i++) {
        for (d_i = 0; d_i < l; d_i++) {
          b_sizes_idx_1 = ((i * N + c_i) * l + d_i) + 1;
          empty_non_axis_sizes = ((b_sizes_idx_1 < 1) ||
                                  (b_sizes_idx_1 > b_expl_temp.irfmm->size[1]));
          if (empty_non_axis_sizes) {
            rtDynamicBoundsError(b_sizes_idx_1, 1, b_expl_temp.irfmm->size[1],
                                 &cb_emlrtBCI);
          }
          if (d_i + 1 > expl_temp.norm_sign.size[0]) {
            rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0],
                                 &db_emlrtBCI);
          }
          loop_ub = b_expl_temp.irfmm->size[0];
          T = b->size[0];
          b->size[0] = b_expl_temp.irfmm->size[0];
          emxEnsureCapacity_real_T(b, T);
          shock_series_data = b->data;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            shock_series_data[b_i] =
                b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] *
                                                  (b_sizes_idx_1 - 1)];
          }
          if (d_i + 1 > l) {
            rtDynamicBoundsError(d_i + 1, 1, l, &eb_emlrtBCI);
          }
          y = normalize_factor_b_data[d_i];
          for (b_i = 0; b_i < loop_ub; b_i++) {
            shock_series_data[b_i] =
                expl_temp.norm_sign.data[d_i] * shock_series_data[b_i] / y;
          }
          rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1, &b->size[0], 1,
                               &k_emlrtECI);
          for (b_i = 0; b_i < loop_ub; b_i++) {
            b_expl_temp.irfmm
                ->data[b_i + b_expl_temp.irfmm->size[0] * (b_sizes_idx_1 - 1)] =
                shock_series_data[b_i];
          }
          if (smoothing == 1.0) {
            empty_non_axis_sizes =
                ((b_sizes_idx_1 < 1) ||
                 (b_sizes_idx_1 > b_expl_temp.irfdiffmm->size[1]));
            if (empty_non_axis_sizes) {
              rtDynamicBoundsError(b_sizes_idx_1, 1,
                                   b_expl_temp.irfdiffmm->size[1],
                                   &fb_emlrtBCI);
            }
            if (d_i + 1 > expl_temp.norm_sign.size[0]) {
              rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0],
                                   &gb_emlrtBCI);
            }
            loop_ub = b_expl_temp.irfdiffmm->size[0];
            T = b->size[0];
            b->size[0] = b_expl_temp.irfdiffmm->size[0];
            emxEnsureCapacity_real_T(b, T);
            shock_series_data = b->data;
            for (b_i = 0; b_i < loop_ub; b_i++) {
              shock_series_data[b_i] =
                  b_expl_temp.irfdiffmm
                      ->data[b_i + b_expl_temp.irfdiffmm->size[0] *
                                       (b_sizes_idx_1 - 1)];
            }
            if (d_i + 1 > l) {
              rtDynamicBoundsError(d_i + 1, 1, l, &hb_emlrtBCI);
            }
            for (b_i = 0; b_i < loop_ub; b_i++) {
              shock_series_data[b_i] =
                  expl_temp.norm_sign.data[d_i] * shock_series_data[b_i] / y;
            }
            rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                                 &b->size[0], 1, &l_emlrtECI);
            for (b_i = 0; b_i < loop_ub; b_i++) {
              b_expl_temp.irfdiffmm->data[b_i + b_expl_temp.irfdiffmm->size[0] *
                                                    (b_sizes_idx_1 - 1)] =
                  shock_series_data[b_i];
            }
          }
        }
      }
    }
    for (i = 0; i < l; i++) {
      if (i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfmm->size[1],
                             &ib_emlrtBCI);
      }
      if (i + 1 > expl_temp.norm_sign.size[0]) {
        rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0], &jb_emlrtBCI);
      }
      T = b_expl_temp.irfmm->size[0];
      rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1,
                           &b_expl_temp.irfmm->size[0], 1, &m_emlrtECI);
      for (b_i = 0; b_i < T; b_i++) {
        b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] * i] =
            expl_temp.norm_sign.data[i];
      }
      if (smoothing == 1.0) {
        if (i + 1 > b_expl_temp.irfdiffmm->size[1]) {
          rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfdiffmm->size[1],
                               &kb_emlrtBCI);
        }
        T = b_expl_temp.irfdiffmm->size[0];
        rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                             &b_expl_temp.irfmm->size[0], 1, &n_emlrtECI);
        for (b_i = 0; b_i < T; b_i++) {
          b_expl_temp.irfdiffmm
              ->data[b_i + b_expl_temp.irfdiffmm->size[0] * i] =
              expl_temp.norm_sign.data[i];
        }
      }
    }
  }
  emxInit_real_T(&irfmm_compare, 2);
  if (est->opts.smoothing == 1.0) {
    bool b_empty_non_axis_sizes;
    empty_non_axis_sizes = ((b_expl_temp.irfmm->size[0] != 0) &&
                            (b_expl_temp.irfmm->size[1] != 0));
    if (empty_non_axis_sizes) {
      loop_ub = b_expl_temp.irfmm->size[0];
    } else if ((b_expl_temp.irfdiffmm->size[0] != 0) &&
               (b_expl_temp.irfdiffmm->size[1] != 0)) {
      loop_ub = b_expl_temp.irfdiffmm->size[0];
    } else {
      loop_ub = b_expl_temp.irfmm->size[0];
      if (b_expl_temp.irfdiffmm->size[0] > b_expl_temp.irfmm->size[0]) {
        loop_ub = b_expl_temp.irfdiffmm->size[0];
      }
    }
    if ((b_expl_temp.irfmm->size[0] != loop_ub) &&
        ((b_expl_temp.irfmm->size[0] != 0) &&
         (b_expl_temp.irfmm->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((b_expl_temp.irfdiffmm->size[0] != loop_ub) &&
        ((b_expl_temp.irfdiffmm->size[0] != 0) &&
         (b_expl_temp.irfdiffmm->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    b_empty_non_axis_sizes = (loop_ub == 0);
    if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
      input_sizes_idx_1 = b_expl_temp.irfmm->size[1];
    } else {
      input_sizes_idx_1 = 0;
    }
    if (b_empty_non_axis_sizes || ((b_expl_temp.irfdiffmm->size[0] != 0) &&
                                   (b_expl_temp.irfdiffmm->size[1] != 0))) {
      b_sizes_idx_1 = b_expl_temp.irfdiffmm->size[1];
    } else {
      b_sizes_idx_1 = 0;
    }
    T = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = loop_ub;
    irfmm_compare->size[1] = input_sizes_idx_1 + b_sizes_idx_1;
    emxEnsureCapacity_real_T(irfmm_compare, T);
    irfmm_compare_data = irfmm_compare->data;
    for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
      for (i = 0; i < loop_ub; i++) {
        irfmm_compare_data[i + irfmm_compare->size[0] * b_i] =
            b_expl_temp.irfmm->data[i + loop_ub * b_i];
      }
    }
    for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
      for (i = 0; i < loop_ub; i++) {
        irfmm_compare_data[i +
                           irfmm_compare->size[0] * (b_i + input_sizes_idx_1)] =
            b_expl_temp.irfdiffmm->data[i + loop_ub * b_i];
      }
    }
    moments_fcn(irfmm_compare, est->opts.c_level, est->posterior_moments);
  } else {
    moments_fcn(b_expl_temp.irfmm, est->opts.c_level, est->posterior_moments);
  }
  /* Store BLP results in same format as CLP */
  by_horizon(est->posterior_moments, l * endogenous_variables->size[1],
             est->opts.h_max, est->Bayes_irfs, est->Bayes_ses,
             est->Bayes_irfs_median, est->Bayes_irfs_lower,
             est->Bayes_irfs_upper);
  /* number of lagged previous-horizon disturbances used */
  est->avg_corrhmm = mean_omitnan(b_expl_temp.corrhmm);
  /* average absolute value of sample correlations of errors across variables
   * for each horizon */
  est->avg_corrmm = mean_omitnan(b_expl_temp.corrmm);
  /* average first-order serial correlation across all variables and horizon */
  y = ((b_expl_temp.sc_orders[1] - 1.0) + 1.0) *
          (double)endogenous_variables->size[1] +
      1.0;
  if (y > b_expl_temp.corr2mm->size[1]) {
    loop_ub = 0;
    T = 0;
  } else {
    if (y != (int)floor(y)) {
      rtIntegerError(y, &j_emlrtDCI);
    }
    if (((int)y < 1) || ((int)y > b_expl_temp.corr2mm->size[1])) {
      rtDynamicBoundsError((int)y, 1, b_expl_temp.corr2mm->size[1],
                           &pb_emlrtBCI);
    }
    loop_ub = (int)y - 1;
    if (b_expl_temp.corr2mm->size[1] < 1) {
      rtDynamicBoundsError(b_expl_temp.corr2mm->size[1], 1,
                           b_expl_temp.corr2mm->size[1], &qb_emlrtBCI);
    }
    T = b_expl_temp.corr2mm->size[1];
  }
  b_sizes_idx_1 = b_expl_temp.corr2mm->size[0];
  input_sizes_idx_1 = irfmm_compare->size[0] * irfmm_compare->size[1];
  irfmm_compare->size[0] = b_expl_temp.corr2mm->size[0];
  T -= loop_ub;
  irfmm_compare->size[1] = T;
  emxEnsureCapacity_real_T(irfmm_compare, input_sizes_idx_1);
  irfmm_compare_data = irfmm_compare->data;
  for (b_i = 0; b_i < T; b_i++) {
    for (i = 0; i < b_sizes_idx_1; i++) {
      irfmm_compare_data[i + irfmm_compare->size[0] * b_i] =
          b_expl_temp.corr2mm
              ->data[i + b_expl_temp.corr2mm->size[0] * (loop_ub + b_i)];
    }
  }
  est->avg_corr2mm = mean_omitnan(irfmm_compare);
  /* order-(L+1) serial correlation averaged over all variables and horizons
   * h>=L+1 (second order, h>=2, in the baseline) */
  /* Serial correlation of residuals (95% bands) */
  emxInit_real_T(&posterior_moments_compare, 2);
  b_moments_fcn(b_expl_temp.corrmm, posterior_moments_compare);
  emxInit_real_T(&sc_pe, 2);
  emxInit_real_T(&sc_sd, 2);
  emxInit_real_T(&a__4, 2);
  emxInit_real_T(&sc_lower, 2);
  emxInit_real_T(&sc_upper, 2);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             est->opts.h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_sd_data = sc_sd->data;
  sc_pe_data = sc_pe->data;
  T = est->sc_pe->size[0] * est->sc_pe->size[1];
  est->sc_pe->size[0] = sc_pe->size[0];
  est->sc_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc_pe, T);
  T = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc_pe->data[b_i] = sc_pe_data[b_i];
  }
  T = est->sc_sd->size[0] * est->sc_sd->size[1];
  est->sc_sd->size[0] = sc_sd->size[0];
  est->sc_sd->size[1] = sc_sd->size[1];
  emxEnsureCapacity_real_T(est->sc_sd, T);
  T = sc_sd->size[0] * sc_sd->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc_sd->data[b_i] = sc_sd_data[b_i];
  }
  T = est->sc_lower->size[0] * est->sc_lower->size[1];
  est->sc_lower->size[0] = sc_lower->size[0];
  est->sc_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc_lower, T);
  T = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  T = est->sc_upper->size[0] * est->sc_upper->size[1];
  est->sc_upper->size[0] = sc_upper->size[0];
  est->sc_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc_upper, T);
  T = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc_upper->data[b_i] = shock_series_data[b_i];
  }
  b_moments_fcn(b_expl_temp.corr2mm, posterior_moments_compare);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             est->opts.h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_pe_data = sc_pe->data;
  T = est->sc2_pe->size[0] * est->sc2_pe->size[1];
  est->sc2_pe->size[0] = sc_pe->size[0];
  est->sc2_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc2_pe, T);
  T = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc2_pe->data[b_i] = sc_pe_data[b_i];
  }
  T = est->sc2_lower->size[0] * est->sc2_lower->size[1];
  est->sc2_lower->size[0] = sc_lower->size[0];
  est->sc2_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc2_lower, T);
  T = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc2_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  T = est->sc2_upper->size[0] * est->sc2_upper->size[1];
  est->sc2_upper->size[0] = sc_upper->size[0];
  est->sc2_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc2_upper, T);
  T = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc2_upper->data[b_i] = shock_series_data[b_i];
  }
  b_moments_fcn(b_expl_temp.corr5mm, posterior_moments_compare);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             est->opts.h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_sd_data = sc_sd->data;
  sc_pe_data = sc_pe->data;
  T = est->sc5_pe->size[0] * est->sc5_pe->size[1];
  est->sc5_pe->size[0] = sc_pe->size[0];
  est->sc5_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc5_pe, T);
  T = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc5_pe->data[b_i] = sc_pe_data[b_i];
  }
  T = est->sc5_sd->size[0] * est->sc5_sd->size[1];
  est->sc5_sd->size[0] = sc_sd->size[0];
  est->sc5_sd->size[1] = sc_sd->size[1];
  emxEnsureCapacity_real_T(est->sc5_sd, T);
  T = sc_sd->size[0] * sc_sd->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc5_sd->data[b_i] = sc_sd_data[b_i];
  }
  T = est->sc5_lower->size[0] * est->sc5_lower->size[1];
  est->sc5_lower->size[0] = sc_lower->size[0];
  est->sc5_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc5_lower, T);
  T = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc5_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  T = est->sc5_upper->size[0] * est->sc5_upper->size[1];
  est->sc5_upper->size[0] = sc_upper->size[0];
  est->sc5_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc5_upper, T);
  T = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < T; b_i++) {
    est->sc5_upper->data[b_i] = shock_series_data[b_i];
  }
  /*  For multiple shocks, calculate difference in IRFs for same unit shock */
  /* normalized to be positive and comparison to first shock */
  if (!(est->opts.h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(est->opts.h_max + 1.0, &e_emlrtDCI);
  }
  if (est->opts.h_max + 1.0 != (int)floor(est->opts.h_max + 1.0)) {
    rtIntegerError(est->opts.h_max + 1.0, &f_emlrtDCI);
  }
  est->Bayes_irfs_compare->size[0] = (int)(est->opts.h_max + 1.0);
  est->Bayes_irfs_compare->size[1] = 0;
  est->Bayes_ses_compare->size[0] = (int)(est->opts.h_max + 1.0);
  est->Bayes_ses_compare->size[1] = 0;
  est->Bayes_irfs_lower_compare->size[0] = (int)(est->opts.h_max + 1.0);
  est->Bayes_irfs_lower_compare->size[1] = 0;
  est->Bayes_irfs_upper_compare->size[0] = (int)(est->opts.h_max + 1.0);
  est->Bayes_irfs_upper_compare->size[1] = 0;
  if (l > 1) {
    unsigned int col;
    y = (double)endogenous_variables->size[1] * (est->opts.h_max + 1.0);
    if (!(y >= 0.0)) {
      rtNonNegativeError(y, &g_emlrtDCI);
    }
    if (y != (int)floor(y)) {
      rtIntegerError(y, &h_emlrtDCI);
    }
    b_sizes_idx_1 = b_expl_temp.irfmm->size[0];
    T = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = b_expl_temp.irfmm->size[0];
    irfmm_compare->size[1] = (int)y;
    emxEnsureCapacity_real_T(irfmm_compare, T);
    irfmm_compare_data = irfmm_compare->data;
    T = b_expl_temp.irfmm->size[0] * (int)y;
    for (b_i = 0; b_i < T; b_i++) {
      irfmm_compare_data[b_i] = 0.0;
    }
    col = 0U;
    input_sizes_idx_1 = (int)(est->opts.h_max + 1.0);
    if (est->opts.h_max != est->opts.h_max) {
      rtIntegerError(est->opts.h_max, &i_emlrtDCI);
    }
    emxInit_real_T(&b_b, 1);
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < N; c_i++) {
        col++;
        loop_ub = (i * N + c_i) << 1;
        if ((loop_ub + 1 < 1) || (loop_ub + 1 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 1, 1, b_expl_temp.irfmm->size[1],
                               &lb_emlrtBCI);
        }
        T = b->size[0];
        b->size[0] = b_sizes_idx_1;
        emxEnsureCapacity_real_T(b, T);
        shock_series_data = b->data;
        for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
          shock_series_data[b_i] =
              b_expl_temp.irfmm
                  ->data[b_i + b_expl_temp.irfmm->size[0] * loop_ub];
        }
        if (expl_temp.norm_sign.size[0] < 2) {
          rtDynamicBoundsError(2, 1, 1, &mb_emlrtBCI);
        }
        if ((loop_ub + 2 < 1) || (loop_ub + 2 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 2, 1, b_expl_temp.irfmm->size[1],
                               &nb_emlrtBCI);
        }
        T = b_b->size[0];
        b_b->size[0] = b_sizes_idx_1;
        emxEnsureCapacity_real_T(b_b, T);
        sc_sd_data = b_b->data;
        for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
          sc_sd_data[b_i] =
              b_expl_temp.irfmm
                  ->data[b_i + b_expl_temp.irfmm->size[0] * (loop_ub + 1)];
        }
        for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
          sc_sd_data[b_i] = -sc_sd_data[b_i];
        }
        if (((int)col < 1) || ((int)col > (int)y)) {
          rtDynamicBoundsError((int)col, 1, (int)y, &ob_emlrtBCI);
        }
        rtSubAssignSizeCheck(&b_sizes_idx_1, 1, &b->size[0], 1, &o_emlrtECI);
        for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
          irfmm_compare_data[b_i + irfmm_compare->size[0] * ((int)col - 1)] =
              shock_series_data[b_i] - sc_sd_data[b_i];
        }
      }
    }
    emxFree_real_T(&b_b);
    moments_fcn(irfmm_compare, est->opts.c_level, posterior_moments_compare);
    by_horizon(posterior_moments_compare, endogenous_variables->size[1],
               est->opts.h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
    shock_series_data = sc_upper->data;
    irfmm_compare_data = sc_lower->data;
    sc_sd_data = sc_sd->data;
    sc_pe_data = sc_pe->data;
    T = est->Bayes_irfs_compare->size[0] * est->Bayes_irfs_compare->size[1];
    est->Bayes_irfs_compare->size[0] = sc_pe->size[0];
    est->Bayes_irfs_compare->size[1] = sc_pe->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_compare, T);
    T = sc_pe->size[0] * sc_pe->size[1];
    for (i = 0; i < T; i++) {
      est->Bayes_irfs_compare->data[i] = sc_pe_data[i];
    }
    T = est->Bayes_ses_compare->size[0] * est->Bayes_ses_compare->size[1];
    est->Bayes_ses_compare->size[0] = sc_sd->size[0];
    est->Bayes_ses_compare->size[1] = sc_sd->size[1];
    emxEnsureCapacity_real_T(est->Bayes_ses_compare, T);
    T = sc_sd->size[0] * sc_sd->size[1];
    for (i = 0; i < T; i++) {
      est->Bayes_ses_compare->data[i] = sc_sd_data[i];
    }
    T = est->Bayes_irfs_lower_compare->size[0] *
        est->Bayes_irfs_lower_compare->size[1];
    est->Bayes_irfs_lower_compare->size[0] = sc_lower->size[0];
    est->Bayes_irfs_lower_compare->size[1] = sc_lower->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_lower_compare, T);
    T = sc_lower->size[0] * sc_lower->size[1];
    for (i = 0; i < T; i++) {
      est->Bayes_irfs_lower_compare->data[i] = irfmm_compare_data[i];
    }
    T = est->Bayes_irfs_upper_compare->size[0] *
        est->Bayes_irfs_upper_compare->size[1];
    est->Bayes_irfs_upper_compare->size[0] = sc_upper->size[0];
    est->Bayes_irfs_upper_compare->size[1] = sc_upper->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_upper_compare, T);
    T = sc_upper->size[0] * sc_upper->size[1];
    for (i = 0; i < T; i++) {
      est->Bayes_irfs_upper_compare->data[i] = shock_series_data[i];
    }
  }
  emxFree_real_T(&b);
  emxFree_real_T(&sc_upper);
  emxFree_real_T(&sc_lower);
  emxFree_real_T(&a__4);
  emxFree_real_T(&sc_sd);
  emxFree_real_T(&sc_pe);
  emxFree_real_T(&posterior_moments_compare);
  emxFree_real_T(&irfmm_compare);
  T = est->irfmm->size[0] * est->irfmm->size[1];
  est->irfmm->size[0] = b_expl_temp.irfmm->size[0];
  est->irfmm->size[1] = b_expl_temp.irfmm->size[1];
  emxEnsureCapacity_real_T(est->irfmm, T);
  T = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
  for (i = 0; i < T; i++) {
    est->irfmm->data[i] = b_expl_temp.irfmm->data[i];
  }
  T = est->irfdiffmm->size[0] * est->irfdiffmm->size[1];
  est->irfdiffmm->size[0] = b_expl_temp.irfdiffmm->size[0];
  est->irfdiffmm->size[1] = b_expl_temp.irfdiffmm->size[1];
  emxEnsureCapacity_real_T(est->irfdiffmm, T);
  T = b_expl_temp.irfdiffmm->size[0] * b_expl_temp.irfdiffmm->size[1];
  for (i = 0; i < T; i++) {
    est->irfdiffmm->data[i] = b_expl_temp.irfdiffmm->data[i];
  }
  est->k = k;
  est->l = expl_temp_tmp;
  T = expl_temp.norm_sign.size[0];
  est->norm_sign.size[0] = expl_temp.norm_sign.size[0];
  memcpy(&est->norm_sign.data[0], &expl_temp.norm_sign.data[0],
         (unsigned int)T * sizeof(double));
  est->sc_orders[0] = 1.0;
  est->sc_orders[1] = b_expl_temp.sc_orders[1];
  est->sc_orders[2] = b_expl_temp.sc_orders[2];
  emxFreeStruct_struct_T4(&b_expl_temp);
}

/* End of code generation (blp_estimate.c) */
