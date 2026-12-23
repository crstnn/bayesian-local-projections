/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_regimes_estimate.c
 *
 * Code generation for function 'blp_regimes_estimate'
 *
 */

/* Include files */
#include "blp_regimes_estimate.h"
#include "ARp_fcn.h"
#include "BLP_gibbs_regimes_core.h"
#include "CLP_logistic_smoothing_fcn.h"
#include "all.h"
#include "allOrAny.h"
#include "any.h"
#include "assertCompatibleDims.h"
#include "assertValidSizeArg.h"
#include "blockedSummation.h"
#include "blp_defaults.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "combineVectorElements.h"
#include "dist_beta.h"
#include "div.h"
#include "dummy_setup_fcn.h"
#include "eml_mtimes_helper.h"
#include "exp.h"
#include "flipud.h"
#include "indexShapeCheck.h"
#include "linspace.h"
#include "lower.h"
#include "mean.h"
#include "minOrMax.h"
#include "moments_fcn.h"
#include "mtimes.h"
#include "norminv.h"
#include "prctile.h"
#include "prctile_interp_fcn.h"
#include "rng.h"
#include "rt_nonfinite.h"
#include "std.h"
#include "strcmp.h"
#include "sum.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static double b_mean_omitnan(const emxArray_real_T *X);

static int binary_expand_op_110(double in1_data[], const double in2_data[],
                                int in3, int in4, int in5);

static void binary_expand_op_29(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static double binary_expand_op_30(const b_struct_T *in1, const d_struct_T *in2);

static void binary_expand_op_35(d_struct_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_36(d_struct_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_37(d_struct_T *in1);

static void binary_expand_op_38(d_struct_T *in1);

static int halfwidth(const double x_data[], int x_size, double w_data[]);

static void normalize_lp(emxArray_real_T *irfs, emxArray_real_T *ses, double N);

static void times(double in1_data[], int *in1_size, const double in2_data[],
                  const int *in2_size);

/* Function Definitions */
static double b_mean_omitnan(const emxArray_real_T *X)
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      600,           /* lineNo */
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
  /* MEAN_OMITNAN  mean(mean(X)) when X has no NaN; otherwise the mean of the */
  /*    non-NaN entries. NaN if every entry is NaN or X is empty. */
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
        rtDynamicBoundsError(r1[i], 0, loop_ub - 1, &oc_emlrtBCI);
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

static int binary_expand_op_110(double in1_data[], const double in2_data[],
                                int in3, int in4, int in5)
{
  int i;
  int in1_size;
  int stride_0_0;
  int stride_1_0;
  if (in5 == 1) {
    in1_size = in4 - in3;
  } else {
    in1_size = in5;
  }
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (in5 != 1);
  for (i = 0; i < in1_size; i++) {
    in1_data[i] =
        (in2_data[in3 + i * stride_0_0] - in2_data[i * stride_1_0]) / 2.0;
  }
  return in1_size;
}

static void binary_expand_op_29(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    int in1_tmp;
    in1_tmp = i * stride_1_0;
    b_in1_data[i] =
        in1_data[i * stride_0_0] * (in2_data[in1_tmp] - in3_data[in1_tmp]);
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

static double binary_expand_op_30(const b_struct_T *in1, const d_struct_T *in2)
{
  emxArray_real_T b_in1_data;
  double in1_data[2000];
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in2->threshold_grid_p.size[0] == 1) {
    loop_ub = in1->threshold_grid_prob.size[0];
  } else {
    loop_ub = in2->threshold_grid_p.size[0];
  }
  stride_0_0 = (in1->threshold_grid_prob.size[0] != 1);
  stride_1_0 = (in2->threshold_grid_p.size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in1->threshold_grid_prob.data[i * stride_0_0] *
                  in2->threshold_grid_p.data[i * stride_1_0];
  }
  b_in1_data.data = &in1_data[0];
  b_in1_data.size = &loop_ub;
  b_in1_data.allocatedSize = 2000;
  b_in1_data.numDimensions = 1;
  b_in1_data.canFreeData = false;
  return blockedSummation(&b_in1_data, (&loop_ub)[0]);
}

static void binary_expand_op_35(d_struct_T *in1, const emxArray_real_T *in2)
{
  const double *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  if (in2->size[0] == 1) {
    loop_ub = in1->irfs_bayes_threshold->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = in1->irfs_bayes_threshold_upper->size[0] *
               in1->irfs_bayes_threshold_upper->size[1];
  in1->irfs_bayes_threshold_upper->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_bayes_threshold_upper, stride_0_0);
  if (in2->size[1] == 1) {
    b_loop_ub = in1->irfs_bayes_threshold->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  stride_0_0 = in1->irfs_bayes_threshold_upper->size[0] *
               in1->irfs_bayes_threshold_upper->size[1];
  in1->irfs_bayes_threshold_upper->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_bayes_threshold_upper, stride_0_0);
  stride_0_0 = (in1->irfs_bayes_threshold->size[0] != 1);
  stride_0_1 = (in1->irfs_bayes_threshold->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1->irfs_bayes_threshold_upper
          ->data[i1 + in1->irfs_bayes_threshold_upper->size[0] * i] =
          in1->irfs_bayes_threshold
              ->data[i1 * stride_0_0 +
                     in1->irfs_bayes_threshold->size[0] * (i * stride_0_1)] +
          in2_data[i1 * stride_1_0 + in2->size[0] * (i * stride_1_1)];
    }
  }
}

static void binary_expand_op_36(d_struct_T *in1, const emxArray_real_T *in2)
{
  const double *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  if (in2->size[0] == 1) {
    loop_ub = in1->irfs_bayes_threshold->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = in1->irfs_bayes_threshold_lower->size[0] *
               in1->irfs_bayes_threshold_lower->size[1];
  in1->irfs_bayes_threshold_lower->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_bayes_threshold_lower, stride_0_0);
  if (in2->size[1] == 1) {
    b_loop_ub = in1->irfs_bayes_threshold->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  stride_0_0 = in1->irfs_bayes_threshold_lower->size[0] *
               in1->irfs_bayes_threshold_lower->size[1];
  in1->irfs_bayes_threshold_lower->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_bayes_threshold_lower, stride_0_0);
  stride_0_0 = (in1->irfs_bayes_threshold->size[0] != 1);
  stride_0_1 = (in1->irfs_bayes_threshold->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1->irfs_bayes_threshold_lower
          ->data[i1 + in1->irfs_bayes_threshold_lower->size[0] * i] =
          in1->irfs_bayes_threshold
              ->data[i1 * stride_0_0 +
                     in1->irfs_bayes_threshold->size[0] * (i * stride_0_1)] -
          in2_data[i1 * stride_1_0 + in2->size[0] * (i * stride_1_1)];
    }
  }
}

static void binary_expand_op_37(d_struct_T *in1)
{
  emxArray_real_T *b_in1;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  emxInit_real_T(&b_in1, 2);
  if (in1->irfs_upper->size[0] == 1) {
    loop_ub = in1->irfs->size[0];
  } else {
    loop_ub = in1->irfs_upper->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in1->irfs_upper->size[1] == 1) {
    b_loop_ub = in1->irfs->size[1];
  } else {
    b_loop_ub = in1->irfs_upper->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  in1_data = b_in1->data;
  stride_0_0 = (in1->irfs->size[0] != 1);
  stride_0_1 = (in1->irfs->size[1] != 1);
  stride_1_0 = (in1->irfs_upper->size[0] != 1);
  stride_1_1 = (in1->irfs_upper->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + b_in1->size[0] * i] =
          in1->irfs
              ->data[i1 * stride_0_0 + in1->irfs->size[0] * (i * stride_0_1)] +
          in1->irfs_upper->data[i1 * stride_1_0 +
                                in1->irfs_upper->size[0] * (i * stride_1_1)];
    }
  }
  stride_0_0 = in1->irfs_upper->size[0] * in1->irfs_upper->size[1];
  in1->irfs_upper->size[0] = loop_ub;
  in1->irfs_upper->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_upper, stride_0_0);
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  for (i = 0; i < stride_0_0; i++) {
    in1->irfs_upper->data[i] = in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

static void binary_expand_op_38(d_struct_T *in1)
{
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  if (in1->irfs_upper->size[0] == 1) {
    loop_ub = in1->irfs->size[0];
  } else {
    loop_ub = in1->irfs_upper->size[0];
  }
  stride_0_0 = in1->irfs_lower->size[0] * in1->irfs_lower->size[1];
  in1->irfs_lower->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_lower, stride_0_0);
  if (in1->irfs_upper->size[1] == 1) {
    b_loop_ub = in1->irfs->size[1];
  } else {
    b_loop_ub = in1->irfs_upper->size[1];
  }
  stride_0_0 = in1->irfs_lower->size[0] * in1->irfs_lower->size[1];
  in1->irfs_lower->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1->irfs_lower, stride_0_0);
  stride_0_0 = (in1->irfs->size[0] != 1);
  stride_0_1 = (in1->irfs->size[1] != 1);
  stride_1_0 = (in1->irfs_upper->size[0] != 1);
  stride_1_1 = (in1->irfs_upper->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1->irfs_lower->data[i1 + in1->irfs_lower->size[0] * i] =
          in1->irfs
              ->data[i1 * stride_0_0 + in1->irfs->size[0] * (i * stride_0_1)] -
          in1->irfs_upper->data[i1 * stride_1_0 +
                                in1->irfs_upper->size[0] * (i * stride_1_1)];
    }
  }
}

static int halfwidth(const double x_data[], int x_size, double w_data[])
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      589,        /* lineNo */
      "x",        /* aName */
      "halfwidth" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      589,        /* lineNo */
      "w",        /* aName */
      "halfwidth" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      590,        /* lineNo */
      "x",        /* aName */
      "halfwidth" /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      -1,         /* nDims */
      589,        /* lineNo */
      "halfwidth" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      1,          /* nDims */
      589,        /* lineNo */
      "halfwidth" /* fName */
  };
  double tmp_data[2000];
  int i4;
  int w_size;
  /* HALFWIDTH  Width of the interval each point of an increasing grid stands */
  /*    for (half the distance to each neighbour) */
  w_size = x_size;
  if (x_size - 1 >= 0) {
    memset(&w_data[0], 0, (unsigned int)x_size * sizeof(double));
  }
  if (x_size < 2) {
    if (x_size - 1 >= 0) {
      w_data[0] = 1.0;
    }
  } else {
    int iv[2];
    int b_loop_ub;
    int i;
    int i1;
    int i2;
    int i3;
    int loop_ub;
    if (x_size < 3) {
      i = 0;
      loop_ub = 0;
    } else {
      i = 2;
      loop_ub = x_size;
    }
    b_loop_ub = loop_ub - i;
    iv[1] = b_loop_ub;
    indexShapeCheck(x_size, iv);
    if (x_size - 2 < 1) {
      i1 = 0;
    } else {
      if ((x_size - 2 < 1) || (x_size - 2 > x_size)) {
        rtDynamicBoundsError(x_size - 2, 1, x_size, &oc_emlrtBCI);
      }
      i1 = x_size - 2;
    }
    iv[1] = i1;
    indexShapeCheck(x_size, iv);
    if ((b_loop_ub != i1) && ((b_loop_ub != 1) && (i1 != 1))) {
      emlrtDimSizeImpxCheckR2021b(b_loop_ub, i1, &db_emlrtECI);
    }
    if (x_size - 1 < 2) {
      i2 = 0;
      i3 = 0;
    } else {
      i2 = 1;
      if (x_size - 1 > x_size) {
        rtDynamicBoundsError(x_size - 1, 1, x_size, &pc_emlrtBCI);
      }
      i3 = x_size - 1;
    }
    if (b_loop_ub == i1) {
      for (i4 = 0; i4 < b_loop_ub; i4++) {
        tmp_data[i4] = (x_data[i + i4] - x_data[i4]) / 2.0;
      }
    } else {
      b_loop_ub = binary_expand_op_110(tmp_data, x_data, i, loop_ub, i1);
    }
    loop_ub = i3 - i2;
    if (loop_ub != b_loop_ub) {
      rtSizeEq1DError(loop_ub, b_loop_ub, &cb_emlrtECI);
    }
    for (i4 = 0; i4 < loop_ub; i4++) {
      w_data[i2 + i4] = tmp_data[i4];
    }
    w_data[0] = (x_data[1] - x_data[0]) / 2.0;
    if (x_size - 1 > x_size) {
      rtDynamicBoundsError(x_size - 1, 1, x_size, &qc_emlrtBCI);
    }
    w_data[x_size - 1] = (x_data[x_size - 1] - x_data[x_size - 2]) / 2.0;
  }
  return w_size;
}

static void normalize_lp(emxArray_real_T *irfs, emxArray_real_T *ses, double N)
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      570,           /* lineNo */
      "irfs",        /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      570,           /* lineNo */
      "irfs",        /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      574,           /* lineNo */
      "irfs",        /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      575,           /* lineNo */
      "irfs",        /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      576,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      576,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      577,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      577,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      578,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      578,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      579,           /* lineNo */
      "ses",         /* aName */
      "normalize_lp" /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      -1,            /* nDims */
      574,           /* lineNo */
      "normalize_lp" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      -1,            /* nDims */
      575,           /* lineNo */
      "normalize_lp" /* fName */
  };
  static rtEqualityCheckInfo eb_emlrtECI = {
      -1,            /* nDims */
      576,           /* lineNo */
      "normalize_lp" /* fName */
  };
  static rtEqualityCheckInfo fb_emlrtECI = {
      -1,            /* nDims */
      577,           /* lineNo */
      "normalize_lp" /* fName */
  };
  emxArray_real_T *b;
  emxArray_real_T *normalize_factor;
  double *b_data;
  double *irfs_data;
  double *normalize_factor_data;
  double *ses_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int j;
  int loop_ub;
  ses_data = ses->data;
  irfs_data = irfs->data;
  /* NORMALIZE_LP  Classical LP IRFs for a unit shock in terms of the impact on
   */
  /*    the first variable in each regime (the run script's code, unchanged) */
  emxInit_real_T(&normalize_factor, 1);
  loop_ub = irfs->size[0];
  if (loop_ub < 1) {
    rtDynamicBoundsError(1, 1, loop_ub, &pc_emlrtBCI);
  }
  i = normalize_factor->size[0];
  normalize_factor->size[0] = 1;
  emxEnsureCapacity_real_T(normalize_factor, i);
  normalize_factor_data = normalize_factor->data;
  i1 = irfs->size[1];
  if (i1 < 1) {
    rtDynamicBoundsError(1, 1, i1, &oc_emlrtBCI);
  }
  normalize_factor_data[0] = irfs_data[0];
  i = normalize_factor->size[0];
  normalize_factor->size[0] = 2;
  emxEnsureCapacity_real_T(normalize_factor, i);
  normalize_factor_data = normalize_factor->data;
  if (i1 < 2) {
    rtDynamicBoundsError(2, 1, 1, &oc_emlrtBCI);
  }
  normalize_factor_data[1] = irfs_data[irfs->size[0]];
  i2 = (int)N;
  emxInit_real_T(&b, 1);
  for (j = 0; j < i2; j++) {
    double y;
    int b_j;
    int c_j;
    int i4;
    b_j = (int)(((unsigned int)j << 1) + 1U);
    if (b_j > i1) {
      rtDynamicBoundsError(b_j, 1, i1, &qc_emlrtBCI);
    }
    i = b->size[0];
    b->size[0] = loop_ub;
    emxEnsureCapacity_real_T(b, i);
    b_data = b->data;
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_data[i3] = irfs_data[i3 + irfs->size[0] * (b_j - 1)];
    }
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_data[i3] /= normalize_factor_data[0];
    }
    rtSubAssignSizeCheck(&loop_ub, 1, &b->size[0], 1, &cb_emlrtECI);
    for (i3 = 0; i3 < loop_ub; i3++) {
      irfs_data[i3 + irfs->size[0] * (b_j - 1)] = b_data[i3];
    }
    c_j = (j << 1) + 2;
    if (c_j > i1) {
      rtDynamicBoundsError(c_j, 1, i1, &rc_emlrtBCI);
    }
    i = b->size[0];
    b->size[0] = loop_ub;
    emxEnsureCapacity_real_T(b, i);
    b_data = b->data;
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_data[i3] = irfs_data[i3 + irfs->size[0] * (c_j - 1)];
    }
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_data[i3] /= normalize_factor_data[1];
    }
    rtSubAssignSizeCheck(&loop_ub, 1, &b->size[0], 1, &db_emlrtECI);
    for (i3 = 0; i3 < loop_ub; i3++) {
      irfs_data[i3 + irfs->size[0] * (c_j - 1)] = b_data[i3];
    }
    i4 = ses->size[1];
    if (b_j > i4) {
      rtDynamicBoundsError(b_j, 1, i4, &sc_emlrtBCI);
    }
    y = fabs(normalize_factor_data[0]);
    if (b_j > i4) {
      rtDynamicBoundsError(b_j, 1, i4, &tc_emlrtBCI);
    }
    b_loop_ub = ses->size[0];
    i = b->size[0];
    b->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(b, i);
    b_data = b->data;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_data[i3] = ses_data[i3 + ses->size[0] * (b_j - 1)] / y;
    }
    rtSubAssignSizeCheck(&b_loop_ub, 1, &b->size[0], 1, &eb_emlrtECI);
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      ses_data[i3 + ses->size[0] * (b_j - 1)] = b_data[i3];
    }
    if (c_j > i4) {
      rtDynamicBoundsError(c_j, 1, i4, &uc_emlrtBCI);
    }
    y = fabs(normalize_factor_data[1]);
    if (c_j > i4) {
      rtDynamicBoundsError(c_j, 1, i4, &vc_emlrtBCI);
    }
    i = b->size[0];
    b->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(b, i);
    b_data = b->data;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_data[i3] = ses_data[i3 + ses->size[0] * (c_j - 1)] / y;
    }
    rtSubAssignSizeCheck(&b_loop_ub, 1, &b->size[0], 1, &fb_emlrtECI);
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      ses_data[i3 + ses->size[0] * (c_j - 1)] = b_data[i3];
    }
    if (b_loop_ub < 1) {
      rtDynamicBoundsError(1, 1, b_loop_ub, &wc_emlrtBCI);
    }
    if (i4 < 1) {
      rtDynamicBoundsError(1, 1, i4, &xc_emlrtBCI);
    }
    ses_data[0] = 0.0;
    if (i4 < 2) {
      rtDynamicBoundsError(2, 1, 1, &yc_emlrtBCI);
    }
    ses_data[ses->size[0]] = 0.0;
  }
  emxFree_real_T(&b);
  emxFree_real_T(&normalize_factor);
}

static void times(double in1_data[], int *in1_size, const double in2_data[],
                  const int *in2_size)
{
  double b_in1_data[2000];
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in2_size == 1) {
    loop_ub = *in1_size;
  } else {
    loop_ub = *in2_size;
  }
  stride_0_0 = (*in1_size != 1);
  stride_1_0 = (*in2_size != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] * in2_data[i * stride_1_0];
  }
  *in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    memcpy(&in1_data[0], &b_in1_data[0],
           (unsigned int)loop_ub * sizeof(double));
  }
}

void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] + in2_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

void blp_regimes_estimate(const emxArray_real_T *endogenous_variables,
                          const emxArray_real_T *shock,
                          const emxArray_real_T *transition_variable,
                          const j_struct_T *opts, d_struct_T *est)
{
  static b_struct_T b_expl_temp;
  static rtBoundsCheckInfo ad_emlrtBCI = {
      308,                    /* lineNo */
      "endogenous_variables", /* aName */
      "blp_regimes_estimate"  /* fName */
  };
  static rtBoundsCheckInfo ae_emlrtBCI = {
      344,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo af_emlrtBCI = {
      475,                   /* lineNo */
      "irfmm_regdiff",       /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo bd_emlrtBCI = {
      308,                    /* lineNo */
      "endogenous_variables", /* aName */
      "blp_regimes_estimate"  /* fName */
  };
  static rtBoundsCheckInfo be_emlrtBCI = {
      346,                   /* lineNo */
      "irfdiffmm",           /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo bf_emlrtBCI = {
      480,                   /* lineNo */
      "pm_regdiff",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo cd_emlrtBCI = {
      308,                   /* lineNo */
      "shock_series",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ce_emlrtBCI = {
      347,                   /* lineNo */
      "irfdiffmm",           /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo cf_emlrtBCI = {
      481,                   /* lineNo */
      "pm_regdiff",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo dd_emlrtBCI = {
      308,                   /* lineNo */
      "shock_series",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo de_emlrtBCI = {
      363,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo df_emlrtBCI = {
      482,                   /* lineNo */
      "pm_regdiff",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ed_emlrtBCI = {
      308,                   /* lineNo */
      "F_0",                 /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ee_emlrtBCI = {
      363,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ef_emlrtBCI = {
      483,                   /* lineNo */
      "pm_regdiff",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo fd_emlrtBCI = {
      308,                   /* lineNo */
      "F_0",                 /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo fe_emlrtBCI = {
      364,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ff_emlrtBCI = {
      491,                   /* lineNo */
      "corr2mm",             /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo gd_emlrtBCI = {
      313,                   /* lineNo */
      "counterfact_draws",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ge_emlrtBCI = {
      386,                   /* lineNo */
      "Bayes_irfs",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo gf_emlrtBCI = {
      491,                   /* lineNo */
      "corr2mm",             /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo hd_emlrtBCI = {
      313,                   /* lineNo */
      "counterfact_draws",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo he_emlrtBCI = {
      386,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo hf_emlrtBCI = {
      224,                   /* lineNo */
      "dummies_all",         /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo id_emlrtBCI = {
      318,                   /* lineNo */
      "counterfact_draws",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ie_emlrtBCI = {
      386,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo if_emlrtBCI = {
      224,                   /* lineNo */
      "dummies_all",         /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo jd_emlrtBCI = {
      319,                   /* lineNo */
      "counterfact_mean",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo je_emlrtBCI = {
      387,                   /* lineNo */
      "Bayes_ses",           /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo kd_emlrtBCI = {
      319,                   /* lineNo */
      "pm_cf",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ke_emlrtBCI = {
      387,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ld_emlrtBCI = {
      320,                   /* lineNo */
      "counterfact_lower",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo le_emlrtBCI = {
      387,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo md_emlrtBCI = {
      320,                   /* lineNo */
      "pm_cf",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo me_emlrtBCI = {
      388,                   /* lineNo */
      "Bayes_irfs_lower",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo nd_emlrtBCI = {
      321,                   /* lineNo */
      "counterfact_upper",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ne_emlrtBCI = {
      388,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo oc_emlrtBCI = {
      287,                   /* lineNo */
      "pm_threshold",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo od_emlrtBCI = {
      321,                   /* lineNo */
      "pm_cf",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo oe_emlrtBCI = {
      388,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      287,                   /* lineNo */
      "pm_threshold",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo pd_emlrtBCI = {
      328,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo pe_emlrtBCI = {
      389,                   /* lineNo */
      "Bayes_irfs_upper",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      301,                   /* lineNo */
      "Bayes_irfs_g",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo qd_emlrtBCI = {
      333,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo qe_emlrtBCI = {
      389,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      301,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo rd_emlrtBCI = {
      333,                   /* lineNo */
      "normalize_factor",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo re_emlrtBCI = {
      389,                   /* lineNo */
      "posterior_moments",   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      301,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo sd_emlrtBCI = {
      334,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo se_emlrtBCI = {
      413,                   /* lineNo */
      "g",                   /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      301,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo td_emlrtBCI = {
      334,                   /* lineNo */
      "normalize_factor",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo te_emlrtBCI = {
      413,                      /* lineNo */
      "threshold_grid_prctile", /* aName */
      "blp_regimes_estimate"    /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      305,                    /* lineNo */
      "endogenous_variables", /* aName */
      "blp_regimes_estimate"  /* fName */
  };
  static rtBoundsCheckInfo ud_emlrtBCI = {
      336,                   /* lineNo */
      "irfdiffmm",           /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ue_emlrtBCI = {
      426,                   /* lineNo */
      "prior_mass",          /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      308,                   /* lineNo */
      "Bayes_irfs_g",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo vd_emlrtBCI = {
      336,                   /* lineNo */
      "normalize_factor",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ve_emlrtBCI = {
      444,                   /* lineNo */
      "prob",                /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      308,                   /* lineNo */
      "Bayes_irfs_g",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo wd_emlrtBCI = {
      337,                   /* lineNo */
      "irfdiffmm",           /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo we_emlrtBCI = {
      444,                   /* lineNo */
      "prob",                /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      308,                   /* lineNo */
      "Bayes_irfs_g",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo xd_emlrtBCI = {
      337,                   /* lineNo */
      "normalize_factor",    /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo xe_emlrtBCI = {
      475,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      308,                   /* lineNo */
      "shock_series",        /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo yd_emlrtBCI = {
      343,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtBoundsCheckInfo ye_emlrtBCI = {
      475,                   /* lineNo */
      "irfmm",               /* aName */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      491,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      299,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      299,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo j_emlrtDCI = {
      300,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo k_emlrtDCI = {
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo l_emlrtDCI = {
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo m_emlrtDCI = {
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo n_emlrtDCI = {
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo o_emlrtDCI = {
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo p_emlrtDCI = {
      330,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo q_emlrtDCI = {
      382,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo r_emlrtDCI = {
      382,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo s_emlrtDCI = {
      384,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo t_emlrtDCI = {
      386,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo u_emlrtDCI = {
      469,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo v_emlrtDCI = {
      469,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtDoubleCheckInfo w_emlrtDCI = {
      224,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo ac_emlrtECI = {
      2,                     /* nDims */
      377,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo bc_emlrtECI = {
      -1,                    /* nDims */
      386,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      2,                     /* nDims */
      250,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo cc_emlrtECI = {
      -1,                    /* nDims */
      387,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      2,                     /* nDims */
      258,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo dc_emlrtECI = {
      -1,                    /* nDims */
      388,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo eb_emlrtECI = {
      1,                     /* nDims */
      259,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo ec_emlrtECI = {
      -1,                    /* nDims */
      389,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo fb_emlrtECI = {
      2,                     /* nDims */
      259,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo fc_emlrtECI = {
      1,                     /* nDims */
      422,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo gb_emlrtECI = {
      1,                     /* nDims */
      258,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo gc_emlrtECI = {
      1,                     /* nDims */
      445,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo hb_emlrtECI = {
      -1,                    /* nDims */
      301,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo hc_emlrtECI = {
      -1,                    /* nDims */
      475,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo ib_emlrtECI = {
      1,                     /* nDims */
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo jb_emlrtECI = {
      1,                     /* nDims */
      308,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo kb_emlrtECI = {
      -1,                    /* nDims */
      313,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo lb_emlrtECI = {
      -1,                    /* nDims */
      319,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo mb_emlrtECI = {
      -1,                    /* nDims */
      320,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo nb_emlrtECI = {
      -1,                    /* nDims */
      321,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo ob_emlrtECI = {
      -1,                    /* nDims */
      333,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo pb_emlrtECI = {
      -1,                    /* nDims */
      334,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo qb_emlrtECI = {
      -1,                    /* nDims */
      336,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo rb_emlrtECI = {
      -1,                    /* nDims */
      337,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo sb_emlrtECI = {
      -1,                    /* nDims */
      343,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo tb_emlrtECI = {
      -1,                    /* nDims */
      344,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo ub_emlrtECI = {
      -1,                    /* nDims */
      346,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo vb_emlrtECI = {
      -1,                    /* nDims */
      347,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo wb_emlrtECI = {
      1,                     /* nDims */
      376,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo xb_emlrtECI = {
      2,                     /* nDims */
      376,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static rtEqualityCheckInfo yb_emlrtECI = {
      1,                     /* nDims */
      377,                   /* lineNo */
      "blp_regimes_estimate" /* fName */
  };
  static const int iv[2] = {1, 2};
  emxArray_boolean_T *b_dummies_all;
  emxArray_boolean_T *x;
  emxArray_real_T c_shock;
  emxArray_real_T *Bayes_irfs_g;
  emxArray_real_T *F_0;
  emxArray_real_T *a__1;
  emxArray_real_T *b;
  emxArray_real_T *b_Bayes_irfs_g;
  emxArray_real_T *c_dummies_all;
  emxArray_real_T *counterfact_draws;
  emxArray_real_T *dummies_all;
  emxArray_real_T *normalize_factor;
  emxArray_real_T *pm_regdiff;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *r4;
  emxArray_real_T *y;
  emxArray_real_T *y_counterfact;
  k_struct_T expl_temp;
  double prior_mass_data[2000];
  double pw_data[2000];
  double wdt_orig_data[2000];
  double b_pdp_data[400];
  double pdp_data[400];
  const double *endogenous_variables_data;
  const double *shock_data;
  const double *transition_variable_data;
  double a0_beta;
  double b0_beta;
  double o_logistic_gamma;
  double p_hi;
  double p_lo;
  double p_mean;
  double sigma_indicator;
  double threshold_level;
  double threshold_level_bayes;
  double threshold_lower;
  double threshold_prctile;
  double threshold_sd;
  double threshold_upper;
  double tol_z;
  double *Bayes_irfs_g_data;
  double *F_0_data;
  double *counterfact_draws_data;
  double *pm_regdiff_data;
  double *r2;
  double *r3;
  double *y_counterfact_data;
  double *y_data;
  int b_shock[2];
  int d_shock[2];
  int dummy_eq_size[2];
  int size_tmp[2];
  int N;
  int T;
  int b_est;
  int b_i = 0;
  int b_input_sizes_idx_1;
  int b_loop_ub = 0;
  int b_nz;
  int c_loop_ub;
  unsigned int col;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int g;
  int g_loop_ub;
  int h;
  int h_loop_ub;
  int i;
  int i1;
  int i_loop_ub;
  int input_sizes_idx_1;
  int j_loop_ub;
  int loop_ub;
  int nz;
  int pdp_size;
  int prior_mass_size;
  int pw_size;
  int sizes_idx_1;
  int t;
  int wdt_orig_size;
  short b_tmp_data[2000];
  short c_tmp_data[2000];
  bool b_dummy_eq_data[70];
  bool dummy_eq_data[70];
  bool tmp_data[14];
  bool bv[2];
  bool b_b;
  bool empty_non_axis_sizes;
  bool *x_data;
  transition_variable_data = transition_variable->data;
  shock_data = shock->data;
  endogenous_variables_data = endogenous_variables->data;
  /* BLP_REGIMES_ESTIMATE  Smooth-transition regime-switching Bayesian Local */
  /*    Projections (BLP), with classical state-dependent LP for comparison. */
  /*  */
  /*    est = BLP_REGIMES_ESTIMATE(endogenous_variables, shock,
   * transition_variable, opts) */
  /*  */
  /*    Everything BLP_Gibbs_regimes_NZ_run.m computes, as one function: the */
  /*    classical LP by regime (at the calibrated threshold and, once estimated,
   */
  /*    at the estimated one), the BLP Gibbs sampler with the threshold
   * estimated */
  /*    by the partially collapsed Griddy Gibbs step (BLP_gibbs_regimes_core.m),
   */
  /*    the optional normalization, posterior moments, the threshold estimate,
   */
  /*    counterfactual paths without the shocks, and the serial-correlation */
  /*    diagnostics. It draws nothing and writes no files (see */
  /*    blp_regimes_plot.m and blp_regimes_report.m). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary
   */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections
   * Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper
   * (forthcoming). */
  /*  */
  /*    Inputs */
  /*      endogenous_variables  T x N response variables; the first is the */
  /*                            variable the shock proxies for (e.g., the OCR)
   */
  /*      shock                 T x 1 shock series (split into positive and */
  /*                            negative parts here when opts.sign_asymmetry) */
  /*      transition_variable   T x 1 transition variable z_t in its original */
  /*                            units (e.g., cyclical debt); standardized here.
   */
  /*                            Regime 0 ("fiscal contraction" in the paper) is
   */
  /*                            low z_t, below the threshold */
  /*      opts                  struct of settings. Every field is optional; an
   */
  /*                            omitted field takes its default. All settings */
  /*                            and defaults are listed in blp_defaults.m (model
   */
  /*                            'regimes'); see BLP_Gibbs_regimes_NZ_run.m for
   */
  /*                            what each one does. A misspelled option name */
  /*                            stops with an error. */
  /*  */
  /*    Output (struct est), among others */
  /*      irfs, irfs_lower, irfs_upper        classical LP by regime at the */
  /*                                          calibrated threshold, */
  /*                                          (h_max+1) x (2*k*N): for each */
  /*                                          variable, k regime-0 columns then
   */
  /*                                          k regime-1 columns */
  /*      irfs_bayes_threshold(_lower/_upper) the same at the estimated
   * threshold */
  /*      Bayes_irfs, Bayes_ses, Bayes_irfs_lower, Bayes_irfs_upper   BLP */
  /*      irfmm, irfdiffmm, thresholdmm       draws */
  /*      posterior_moments                   moments_fcn of the IRF (and */
  /*                                          change-in-IRF) draws, with the */
  /*                                          threshold draws last, as in */
  /*                                          results.txt */
  /*      threshold_level_bayes, threshold_sd, threshold_prctile, */
  /*      threshold_original_units            threshold estimate */
  /*      threshold_grid, threshold_grid_prctile, threshold_post_density, */
  /*      threshold_prior_density             posterior and prior of the */
  /*                                          threshold on the grid of */
  /*                                          candidates (original units) */
  /*      threshold_at_bound, threshold_bound_mass   pile-up check: posterior */
  /*                                          probability within 2.5 */
  /*                                          percentile points of each end */
  /*                                          of the threshold's range */
  /*      irfs_diff_regimes(_lower/_upper/_ses)  BLP IRF differences across */
  /*                                          regimes (regime 0 minus regime */
  /*                                          1), (h_max+1) x (k*N) */
  /*      regime_weights_bayes, regime_weights   weight on regime 0 over time */
  /*                                          at the estimated (or imposed) */
  /*                                          and at the imposed threshold */
  /*      threshold_sd_original, threshold_level_fixed_original   in the */
  /*                                          transition variable's units */
  /*      threshold_few_obs                   true if the estimate leaves */
  /*                                          fewer than 10% of observations */
  /*                                          in one regime */
  /*      threshold_fallback, flat            true if the flat prior piled up */
  /*                                          at an end of its range and the */
  /*                                          results are from the informative
   */
  /*                                          prior instead */
  /*                                          (threshold_flat_fallback); flat */
  /*                                          then holds the flat-prior */
  /*                                          threshold results */
  /*      counterfact_mean/_lower/_upper      T x N paths without the shocks */
  /*      corrmm, corr2mm, corr5mm, corrhmm, sc_orders, avg_corrhmm, */
  /*      avg_corrmm, avg_corr2mm             serial-correlation diagnostics */
  /*      opts                                every setting used */
  /* as given, for the informative-prior fallback */
  T = endogenous_variables->size[0];
  emxInitStruct_struct_T8(&expl_temp);
  d_blp_defaults(opts, endogenous_variables->size[0], &expl_temp);
  p_lo = expl_temp.h_max;
  o_logistic_gamma = expl_temp.logistic_gamma;
  /* every setting, with the defaults for any not given (see blp_defaults.m) */
  rng(expl_temp.seed);
  /* fix seed for replicability */
  /*  DATA */
  nz = shock->size[0];
  b_nz = est->shock_series->size[0] * est->shock_series->size[1];
  est->shock_series->size[0] = shock->size[0];
  est->shock_series->size[1] = 1;
  emxEnsureCapacity_real_T(est->shock_series, b_nz);
  for (i = 0; i < nz; i++) {
    est->shock_series->data[i] = shock_data[i];
  }
  /* 1 normalizes as a contractionary monetary policy shock */
  N = endogenous_variables->size[1];
  /* number of endogenous variables */
  emxInit_real_T(&dummies_all, 2);
  dummy_setup_fcn(expl_temp.dummies, expl_temp.dummy_equations.data,
                  expl_temp.dummy_equations.size, expl_temp.dummies1,
                  expl_temp.dummies2, endogenous_variables->size[0],
                  endogenous_variables->size[1], dummies_all, dummy_eq_data,
                  dummy_eq_size);
  y_counterfact_data = dummies_all->data;
  /* dummies and the equations they enter (see dummy_setup_fcn.m) */
  /* number of shocks series */
  /*  TRANSITION VARIABLE AND THRESHOLD */
  emxInit_real_T(&F_0, 1);
  b_nz = F_0->size[0];
  F_0->size[0] = transition_variable->size[0];
  emxEnsureCapacity_real_T(F_0, b_nz);
  F_0_data = F_0->data;
  b_nz = transition_variable->size[0] - 1;
  for (i = 0; i <= b_nz; i++) {
    F_0_data[i] = transition_variable_data[i];
  }
  sigma_indicator = b_std(F_0);
  input_sizes_idx_1 = transition_variable->size[0];
  b_nz = est->regime_indicator->size[0];
  est->regime_indicator->size[0] = transition_variable->size[0];
  emxEnsureCapacity_real_T(est->regime_indicator, b_nz);
  for (i = 0; i < input_sizes_idx_1; i++) {
    est->regime_indicator->data[i] =
        transition_variable_data[i] / sigma_indicator;
  }
  /* standardized */
  emxInit_boolean_T(&x, 1);
  b_input_sizes_idx_1 = est->regime_indicator->size[0];
  nz = x->size[0];
  x->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_boolean_T(x, nz);
  x_data = x->data;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    x_data[i] = (est->regime_indicator->data[i] < 0.0);
  }
  b_nz = c_combineVectorElements(x);
  est->zero_prctile = (double)b_nz / (double)est->regime_indicator->size[0];
  /* Threshold settings. Values (threshold_level, threshold_prior_center_value,
   */
  /* threshold_lower, threshold_upper) are in the transition variable's */
  /* original units; percentiles (threshold_level_pct, */
  /* threshold_prior_center_pct, threshold_trim) are in percent. The sampler */
  /* works with the standardized transition variable (divided by its standard */
  /* deviation, not demeaned), so values are converted here. */
  tol_z = 1.0 / (double)est->regime_indicator->size[0];
  /* tolerance for checking a value's percentile (share of observations below
   * it) against 10%-90% */
  lower(expl_temp.threshold_prior.data, expl_temp.threshold_prior.size,
        est->threshold_prior.data, est->threshold_prior.size);
  e_strcmp(est->threshold_prior.data, est->threshold_prior.size, bv);
  if (!vectorAny(bv, iv)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }
  /* percent trimmed at each end of the threshold's range */
  if (expl_temp.threshold_trim == 0.0) {
    threshold_lower = minimum(est->regime_indicator);
    threshold_upper = maximum(est->regime_indicator);
  } else {
    threshold_lower = prctile(est->regime_indicator, expl_temp.threshold_trim);
    threshold_upper =
        prctile(est->regime_indicator, 100.0 - expl_temp.threshold_trim);
  }
  /* Prior on the threshold (when estimated): 'informative' (Beta prior on its
   */
  /* percentile, concentration a0_beta+b0_beta = 200, centred at */
  /* threshold_prior_center_value or threshold_prior_center_pct, or else at the
   */
  /* percentile of zero if beta_center_zero = 1, or else at */
  /* a0_beta/(a0_beta+b0_beta), i.e., the median by default) or 'flat' (between
   */
  /* trimming bounds, 10% at each end by default) */
  est->threshold_prior_center.size[0] = 0;
  est->threshold_prior_center.size[1] = 0;
  /* percentile (share) at which the informative prior is centred */
  if (f_strcmp(est->threshold_prior.data, est->threshold_prior.size)) {
    a0_beta = 1.0;
    b0_beta = 1.0;
    /* flat between threshold_lower and threshold_upper */
  } else {
    if (expl_temp.threshold_prior_center_pct.size[0] != 0) {
      if (expl_temp.threshold_prior_center_value.size[0] != 0) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
      if ((expl_temp.threshold_prior_center_pct.data[0] < 10.0) ||
          (expl_temp.threshold_prior_center_pct.data[0] > 90.0)) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
      est->threshold_prior_center.size[0] = 1;
      est->threshold_prior_center.size[1] = 1;
      est->threshold_prior_center.data[0] =
          expl_temp.threshold_prior_center_pct.data[0] / 100.0;
    } else if (expl_temp.threshold_prior_center_value.size[0] != 0) {
      p_mean = expl_temp.threshold_prior_center_value.data[0];
      nz = x->size[0];
      x->size[0] = transition_variable->size[0];
      emxEnsureCapacity_boolean_T(x, nz);
      x_data = x->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        x_data[i] = (transition_variable_data[i] < p_mean);
      }
      b_nz = c_combineVectorElements(x);
      est->threshold_prior_center.size[0] = 1;
      est->threshold_prior_center.size[1] = 1;
      est->threshold_prior_center.data[0] =
          (double)b_nz / (double)est->regime_indicator->size[0];
      /* percentile of this value (original units) */
      p_mean = (double)b_nz / (double)est->regime_indicator->size[0];
      if ((p_mean < 0.1 - tol_z) || (p_mean > tol_z + 0.9)) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
    } else {
      est->threshold_prior_center.size[0] = 1;
      est->threshold_prior_center.size[1] = 1;
      est->threshold_prior_center.data[0] = 0.5;
      /* the median with the default a0_beta = b0_beta = 100 */
    }
    if (expl_temp.estimate_threshold &&
        ((est->threshold_prior_center.data[0] < 0.1 - tol_z) ||
         (est->threshold_prior_center.data[0] > tol_z + 0.9))) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
    a0_beta = est->threshold_prior_center.data[0] * 200.0;
    b0_beta = 200.0 - a0_beta;
    /* Imposed (calibrated) threshold: used as the threshold when it is not */
    /* estimated, for the classical LP comparison, and as the starting value
     * when */
    /* it is estimated. A value (original units) or a percentile (percent); if
     */
    /* neither is set, the prior's centre (estimated) or the median (imposed) */
  }
  if ((expl_temp.threshold_level.size[0] != 0) &&
      (expl_temp.threshold_level_pct.size[0] != 0)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }
  if (expl_temp.threshold_level_pct.size[0] != 0) {
    if (!expl_temp.estimate_threshold &&
        ((expl_temp.threshold_level_pct.data[0] < 10.0) ||
         (expl_temp.threshold_level_pct.data[0] > 90.0))) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
    threshold_level =
        prctile(est->regime_indicator, expl_temp.threshold_level_pct.data[0]);
    /* e.g., 20 for the business cycle */
  } else if (expl_temp.threshold_level.size[0] != 0) {
    threshold_level = expl_temp.threshold_level.data[0] / sigma_indicator;
    /* original units -> standardized (0 stays 0) */
    b_input_sizes_idx_1 = est->regime_indicator->size[0];
    nz = x->size[0];
    x->size[0] = est->regime_indicator->size[0];
    emxEnsureCapacity_boolean_T(x, nz);
    x_data = x->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      x_data[i] = (est->regime_indicator->data[i] < threshold_level);
    }
    b_nz = c_combineVectorElements(x);
    p_mean = (double)b_nz / (double)est->regime_indicator->size[0];
    if (!expl_temp.estimate_threshold &&
        ((p_mean < 0.1 - tol_z) || (p_mean > tol_z + 0.9))) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  } else if (expl_temp.estimate_threshold &&
             ((est->threshold_prior_center.size[0] != 0) &&
              (est->threshold_prior_center.size[1] != 0))) {
    threshold_level = prctile(est->regime_indicator,
                              100.0 * est->threshold_prior_center.data[0]);
    /* start at the prior's centre */
  } else {
    threshold_level = b_prctile(est->regime_indicator);
    /* median */
  }
  /*  GLOBAL SETTINGS */
  /* Each dummy must be nonzero in the sample of every horizon's regression */
  /* (observations p+1+h to T); otherwise its column is all zeros there */
  if ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0) &&
      (endogenous_variables->size[0] >=
       (expl_temp.p + 1.0) + expl_temp.h_max)) {
    p_mean = (expl_temp.p + 1.0) + expl_temp.h_max;
    if (p_mean > endogenous_variables->size[0]) {
      b_nz = 0;
      nz = 0;
    } else {
      if (p_mean != (int)floor(p_mean)) {
        rtIntegerError(p_mean, &w_emlrtDCI);
      }
      if (((int)p_mean < 1) || ((int)p_mean > dummies_all->size[0])) {
        rtDynamicBoundsError((int)p_mean, 1, dummies_all->size[0],
                             &hf_emlrtBCI);
      }
      b_nz = (int)p_mean - 1;
      if ((endogenous_variables->size[0] < 1) ||
          (endogenous_variables->size[0] > dummies_all->size[0])) {
        rtDynamicBoundsError(endogenous_variables->size[0], 1,
                             dummies_all->size[0], &if_emlrtBCI);
      }
      nz = endogenous_variables->size[0];
    }
    emxInit_boolean_T(&b_dummies_all, 2);
    b_input_sizes_idx_1 = nz - b_nz;
    nz = b_dummies_all->size[0] * b_dummies_all->size[1];
    b_dummies_all->size[0] = b_input_sizes_idx_1;
    input_sizes_idx_1 = dummies_all->size[1];
    b_dummies_all->size[1] = dummies_all->size[1];
    emxEnsureCapacity_boolean_T(b_dummies_all, nz);
    x_data = b_dummies_all->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (h = 0; h < b_input_sizes_idx_1; h++) {
        x_data[h + b_dummies_all->size[0] * i] =
            (y_counterfact_data[(b_nz + h) + dummies_all->size[0] * i] != 0.0);
      }
    }
    b_any(b_dummies_all, tmp_data, size_tmp);
    emxFree_boolean_T(&b_dummies_all);
    if (!all(tmp_data, size_tmp)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if (rtIsNaN(expl_temp.normalize)) {
    d_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
  }
  if (expl_temp.normalize != 0.0) {
    if (rtIsNaN(expl_temp.proxy_first)) {
      d_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
    }
    if (!(expl_temp.proxy_first != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if ((expl_temp.ps == 1.0) && (expl_temp.ld != 1.0)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }
  est->prior_only = expl_temp.prior_only;
  /*  AUTOCORRELATION CORRECTION */
  emxInit_real_T(&Bayes_irfs_g, 2);
  if (expl_temp.leads == -1.0) {
    b_shock[0] = shock->size[0];
    c_shock = *shock;
    d_shock[0] = b_shock[0];
    d_shock[1] = 1;
    c_shock.size = &d_shock[0];
    c_shock.numDimensions = 2;
    emxInit_real_T(&a__1, 2);
    ARp_fcn(&c_shock, expl_temp.p, a__1, Bayes_irfs_g);
    Bayes_irfs_g_data = Bayes_irfs_g->data;
    emxFree_real_T(&a__1);
    /* no dummies (empty arrays rather than 0, 0 so MATLAB Coder sees consistent
     * types) */
    if (Bayes_irfs_g->size[1] > 2) {
      rtDimSizeGeqError(Bayes_irfs_g->size[1], &cb_emlrtECI);
    }
    b_nz = est->shock_series->size[0] * est->shock_series->size[1];
    est->shock_series->size[0] = Bayes_irfs_g->size[0];
    est->shock_series->size[1] = Bayes_irfs_g->size[1];
    emxEnsureCapacity_real_T(est->shock_series, b_nz);
    nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
    for (i = 0; i < nz; i++) {
      est->shock_series->data[i] = Bayes_irfs_g_data[i];
    }
  }
  /*  Classical LP using OLS, at the calibrated threshold */
  emxInit_real_T(&c_dummies_all, 2);
  b_nz = c_dummies_all->size[0] * c_dummies_all->size[1];
  c_dummies_all->size[0] = dummies_all->size[0];
  c_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(c_dummies_all, b_nz);
  pm_regdiff_data = c_dummies_all->data;
  nz = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= nz; i++) {
    pm_regdiff_data[i] = y_counterfact_data[i];
  }
  size_tmp[0] = dummy_eq_size[0];
  size_tmp[1] = dummy_eq_size[1];
  b_nz = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (b_nz >= 0) {
    memcpy(&b_dummy_eq_data[0], &dummy_eq_data[0],
           (unsigned int)(b_nz + 1) * sizeof(bool));
  }
  CLP_logistic_smoothing_fcn(
      endogenous_variables, expl_temp.block_exogenous_controls,
      est->shock_series, c_dummies_all, b_dummy_eq_data, size_tmp,
      est->regime_indicator, expl_temp.logistic_gamma, threshold_level,
      expl_temp.h_max, expl_temp.p, expl_temp.ld, expl_temp.leads, expl_temp.ps,
      expl_temp.trend, est->irfs, est->ses, Bayes_irfs_g);
  emxFree_real_T(&c_dummies_all);
  if (expl_temp.normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on the first
     * (proxied) variable, noting SE for its contemporaneous impact is zero */
    normalize_lp(est->irfs, est->ses, endogenous_variables->size[1]);
  }
  p_hi = norminv(1.0 - (1.0 - expl_temp.c_level) / 2.0);
  b_nz = est->irfs_upper->size[0] * est->irfs_upper->size[1];
  est->irfs_upper->size[0] = est->ses->size[0];
  est->irfs_upper->size[1] = est->ses->size[1];
  emxEnsureCapacity_real_T(est->irfs_upper, b_nz);
  nz = est->ses->size[0] * est->ses->size[1];
  for (i = 0; i < nz; i++) {
    est->irfs_upper->data[i] = p_hi * est->ses->data[i];
  }
  if ((est->irfs->size[0] != est->irfs_upper->size[0]) &&
      ((est->irfs->size[0] != 1) && (est->irfs_upper->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[0], est->irfs_upper->size[0],
                                &gb_emlrtECI);
  }
  if ((est->irfs->size[1] != est->irfs_upper->size[1]) &&
      ((est->irfs->size[1] != 1) && (est->irfs_upper->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[1], est->irfs_upper->size[1],
                                &db_emlrtECI);
  }
  if ((est->irfs->size[0] == est->irfs_upper->size[0]) &&
      (est->irfs->size[1] == est->irfs_upper->size[1])) {
    b_nz = est->irfs_lower->size[0] * est->irfs_lower->size[1];
    est->irfs_lower->size[0] = est->irfs->size[0];
    est->irfs_lower->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_lower, b_nz);
    nz = est->irfs->size[0] * est->irfs->size[1];
    for (i = 0; i < nz; i++) {
      est->irfs_lower->data[i] = est->irfs->data[i] - est->irfs_upper->data[i];
    }
  } else {
    binary_expand_op_38(est);
  }
  if ((est->irfs->size[0] != est->irfs_upper->size[0]) &&
      ((est->irfs->size[0] != 1) && (est->irfs_upper->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[0], est->irfs_upper->size[0],
                                &eb_emlrtECI);
  }
  if ((est->irfs->size[1] != est->irfs_upper->size[1]) &&
      ((est->irfs->size[1] != 1) && (est->irfs_upper->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(est->irfs->size[1], est->irfs_upper->size[1],
                                &fb_emlrtECI);
  }
  if ((est->irfs->size[0] == est->irfs_upper->size[0]) &&
      (est->irfs->size[1] == est->irfs_upper->size[1])) {
    b_input_sizes_idx_1 = est->irfs->size[0] * est->irfs->size[1];
    nz = est->irfs_upper->size[0] * est->irfs_upper->size[1];
    est->irfs_upper->size[0] = est->irfs->size[0];
    est->irfs_upper->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_upper, nz);
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      est->irfs_upper->data[i] += est->irfs->data[i];
    }
  } else {
    binary_expand_op_37(est);
  }
  /*  Bayesian LP using Gibbs -- via BLP_gibbs_regimes_core.m */
  e_blp_defaults(opts, endogenous_variables->size[0], &est->opts);
  est->opts.threshold_level.size[0] = 1;
  est->opts.threshold_level.size[1] = 1;
  est->opts.threshold_level.data[0] = threshold_level;
  /* calibrated threshold: for the classical-LP initial values and as the
   * starting value */
  if (expl_temp.estimate_threshold) {
    est->opts.threshold_level.size[0] = 1;
    est->opts.threshold_level.size[1] = 1;
    est->opts.threshold_level.data[0] =
        fmin(fmax(threshold_level, threshold_lower), threshold_upper);
    /* starting value inside the threshold's range */
  }
  est->opts.threshold_lower.size[0] = 1;
  est->opts.threshold_lower.size[1] = 1;
  est->opts.threshold_lower.data[0] = threshold_lower;
  est->opts.threshold_upper.size[0] = 1;
  est->opts.threshold_upper.size[1] = 1;
  est->opts.threshold_upper.data[0] = threshold_upper;
  est->opts.a0_beta = a0_beta;
  est->opts.b0_beta = b0_beta;
  emxInitStruct_struct_T9(&b_expl_temp);
  BLP_gibbs_regimes_core(endogenous_variables, est->shock_series,
                         est->regime_indicator, &est->opts, &b_expl_temp);
  b_nz = est->corr5mm->size[0] * est->corr5mm->size[1];
  est->corr5mm->size[0] = b_expl_temp.corr5mm->size[0];
  est->corr5mm->size[1] = b_expl_temp.corr5mm->size[1];
  emxEnsureCapacity_real_T(est->corr5mm, b_nz);
  nz = b_expl_temp.corr5mm->size[0] * b_expl_temp.corr5mm->size[1];
  for (i = 0; i < nz; i++) {
    est->corr5mm->data[i] = b_expl_temp.corr5mm->data[i];
  }
  if (expl_temp.estimate_threshold) {
    moments_fcn(b_expl_temp.thresholdmm, expl_temp.c_level,
                est->posterior_moments);
    if (est->posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, est->posterior_moments->size[1], &oc_emlrtBCI);
    }
    if (est->posterior_moments->size[0] < 1) {
      rtDynamicBoundsError(est->posterior_moments->size[0], 1,
                           est->posterior_moments->size[0], &pc_emlrtBCI);
    }
    threshold_level_bayes =
        est->posterior_moments->data[est->posterior_moments->size[0] - 1];
    /* just threshold estimation, with fixed smoothing parameter */
  } else {
    threshold_level_bayes = threshold_level;
    /* threshold is fixed, not estimated */
  }
  /*  Counterfactual paths without the shocks (unnormalized draws), for every
   * variable */
  /* Handles k==1 or k==2 (the k==2 case subtracts both shock contributions) */
  b_input_sizes_idx_1 = est->regime_indicator->size[0];
  nz = F_0->size[0];
  F_0->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_real_T(F_0, nz);
  F_0_data = F_0->data;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    F_0_data[i] = -o_logistic_gamma *
                  (est->regime_indicator->data[i] - threshold_level_bayes);
  }
  b_exp(F_0);
  F_0_data = F_0->data;
  emxInit_real_T(&y, 1);
  sizes_idx_1 = F_0->size[0];
  nz = y->size[0];
  y->size[0] = F_0->size[0];
  emxEnsureCapacity_real_T(y, nz);
  y_data = y->data;
  for (i = 0; i < sizes_idx_1; i++) {
    y_data[i] = F_0_data[i] + 1.0;
  }
  if (F_0->size[0] != y->size[0]) {
    g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
  }
  for (i = 0; i < sizes_idx_1; i++) {
    F_0_data[i] /= y_data[i];
  }
  emxInit_real_T(&counterfact_draws, 3);
  nz = counterfact_draws->size[0] * counterfact_draws->size[1] *
       counterfact_draws->size[2];
  counterfact_draws->size[0] = endogenous_variables->size[0];
  loop_ub = b_expl_temp.irfmm->size[0];
  counterfact_draws->size[1] = b_expl_temp.irfmm->size[0];
  counterfact_draws->size[2] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(counterfact_draws, nz);
  counterfact_draws_data = counterfact_draws->data;
  emxInit_real_T(&y_counterfact, 1);
  emxInit_real_T(&r, 1);
  emxInit_real_T(&r1, 1);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&b_Bayes_irfs_g, 2);
  if (loop_ub - 1 >= 0) {
    b_loop_ub = N << 1;
    c_loop_ub = (int)(p_lo + 1.0);
    d_loop_ub = b_loop_ub * (int)(p_lo + 1.0);
    if (N - 1 >= 0) {
      e_loop_ub = T;
      b_i = (int)((double)T + (1.0 - (p_lo + 1.0)));
      if (b_i - 1 >= 0) {
        f_loop_ub = (int)(p_lo + 1.0);
        g_loop_ub = (int)(p_lo + 1.0);
        h_loop_ub = (int)(p_lo + 1.0);
      }
    }
  }
  for (g = 0; g < loop_ub; g++) {
    if (!(p_lo + 1.0 >= 0.0)) {
      rtNonNegativeError(p_lo + 1.0, &h_emlrtDCI);
    }
    if (p_lo + 1.0 != (int)floor(p_lo + 1.0)) {
      rtIntegerError(p_lo + 1.0, &i_emlrtDCI);
    }
    nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
    Bayes_irfs_g->size[0] = b_loop_ub;
    Bayes_irfs_g->size[1] = (int)(p_lo + 1.0);
    emxEnsureCapacity_real_T(Bayes_irfs_g, nz);
    Bayes_irfs_g_data = Bayes_irfs_g->data;
    for (i = 0; i < d_loop_ub; i++) {
      Bayes_irfs_g_data[i] = 0.0;
    }
    if (p_lo != p_lo) {
      rtIntegerError(p_lo, &j_emlrtDCI);
    }
    for (h = 0; h < c_loop_ub; h++) {
      p_mean = 2.0 * (double)N;
      tol_z = p_mean * (double)h;
      p_mean += tol_z;
      if (tol_z + 1.0 > p_mean) {
        input_sizes_idx_1 = 0;
        nz = 0;
      } else {
        if (((int)(tol_z + 1.0) < 1) ||
            ((int)(tol_z + 1.0) > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError((int)(tol_z + 1.0), 1,
                               b_expl_temp.irfmm->size[1], &sc_emlrtBCI);
        }
        input_sizes_idx_1 = (int)(tol_z + 1.0) - 1;
        if (((int)p_mean < 1) || ((int)p_mean > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError((int)p_mean, 1, b_expl_temp.irfmm->size[1],
                               &tc_emlrtBCI);
        }
        nz = (int)p_mean;
      }
      if ((h + 1 < 1) || (h + 1 > (int)(p_lo + 1.0))) {
        rtDynamicBoundsError(h + 1, 1, (int)(p_lo + 1.0), &qc_emlrtBCI);
      }
      if (g + 1 > loop_ub) {
        rtDynamicBoundsError(g + 1, 1, loop_ub, &rc_emlrtBCI);
      }
      b_input_sizes_idx_1 = nz - input_sizes_idx_1;
      nz = b->size[0];
      b->size[0] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b, nz);
      pm_regdiff_data = b->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        pm_regdiff_data[i] =
            b_expl_temp.irfmm->data[g + b_expl_temp.irfmm->size[0] *
                                            (input_sizes_idx_1 + i)];
      }
      rtSubAssignSizeCheck(&b_loop_ub, 1, &b->size[0], 1, &hb_emlrtECI);
      for (i = 0; i < b_loop_ub; i++) {
        Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * h] = pm_regdiff_data[i];
      }
    }
    nz = b_Bayes_irfs_g->size[0] * b_Bayes_irfs_g->size[1];
    b_Bayes_irfs_g->size[0] = (int)(p_lo + 1.0);
    b_Bayes_irfs_g->size[1] = b_loop_ub;
    emxEnsureCapacity_real_T(b_Bayes_irfs_g, nz);
    pm_regdiff_data = b_Bayes_irfs_g->data;
    for (i = 0; i < b_loop_ub; i++) {
      for (h = 0; h < c_loop_ub; h++) {
        pm_regdiff_data[h + b_Bayes_irfs_g->size[0] * i] =
            Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * h];
      }
    }
    nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
    Bayes_irfs_g->size[0] = (int)(p_lo + 1.0);
    Bayes_irfs_g->size[1] = b_loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_g, nz);
    Bayes_irfs_g_data = Bayes_irfs_g->data;
    for (i = 0; i < d_loop_ub; i++) {
      Bayes_irfs_g_data[i] = pm_regdiff_data[i];
    }
    for (h = 0; h < N; h++) {
      if (h + 1 > N) {
        rtDynamicBoundsError(h + 1, 1, N, &uc_emlrtBCI);
      }
      nz = y_counterfact->size[0];
      y_counterfact->size[0] = T;
      emxEnsureCapacity_real_T(y_counterfact, nz);
      y_counterfact_data = y_counterfact->data;
      for (i = 0; i < e_loop_ub; i++) {
        y_counterfact_data[i] =
            endogenous_variables_data[i + endogenous_variables->size[0] * h];
      }
      for (t = 0; t < b_i; t++) {
        p_mean = (p_lo + 1.0) + (double)t;
        tol_z = p_mean - p_lo;
        if (tol_z > p_mean) {
          input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (tol_z != (int)floor(tol_z)) {
            rtIntegerError(tol_z, &n_emlrtDCI);
          }
          if (((int)tol_z < 1) || ((int)tol_z > sizes_idx_1)) {
            rtDynamicBoundsError((int)tol_z, 1, sizes_idx_1, &ed_emlrtBCI);
          }
          input_sizes_idx_1 = (int)tol_z - 1;
          if (p_mean != (int)floor(p_mean)) {
            rtIntegerError(p_mean, &o_emlrtDCI);
          }
          if (((int)p_mean < 1) || ((int)p_mean > sizes_idx_1)) {
            rtDynamicBoundsError((int)p_mean, 1, sizes_idx_1, &fd_emlrtBCI);
          }
          nz = (int)p_mean;
        }
        b_input_sizes_idx_1 = nz - input_sizes_idx_1;
        b_shock[1] = b_input_sizes_idx_1;
        indexShapeCheck(F_0->size[0], b_shock);
        b_nz = h << 1;
        if (b_nz + 1 > b_loop_ub) {
          rtDynamicBoundsError(b_nz + 1, 1, b_loop_ub, &vc_emlrtBCI);
        }
        nz = b->size[0];
        b->size[0] = (int)(p_lo + 1.0);
        emxEnsureCapacity_real_T(b, nz);
        pm_regdiff_data = b->data;
        for (i = 0; i < f_loop_ub; i++) {
          pm_regdiff_data[i] =
              Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * b_nz];
        }
        if (b_nz + 2 > b_loop_ub) {
          rtDynamicBoundsError(b_nz + 2, 1, b_loop_ub, &wc_emlrtBCI);
        }
        nz = y->size[0];
        y->size[0] = (int)(p_lo + 1.0);
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < g_loop_ub; i++) {
          y_data[i] = Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * (b_nz + 1)];
        }
        nz = r->size[0];
        r->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(r, nz);
        r2 = r->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          r2[i] = F_0_data[input_sizes_idx_1 + i];
        }
        flipud(r);
        r2 = r->data;
        b_input_sizes_idx_1 = r->size[0];
        if ((r->size[0] != (int)(p_lo + 1.0)) &&
            ((r->size[0] != 1) && ((int)(p_lo + 1.0) != 1))) {
          emlrtDimSizeImpxCheckR2021b(r->size[0], (int)(p_lo + 1.0),
                                      &ib_emlrtECI);
        }
        if (b_nz + 2 > b_loop_ub) {
          rtDynamicBoundsError(b_nz + 2, 1, b_loop_ub, &xc_emlrtBCI);
        }
        nz = r1->size[0];
        r1->size[0] = (int)(p_lo + 1.0);
        emxEnsureCapacity_real_T(r1, nz);
        r3 = r1->data;
        for (i = 0; i < h_loop_ub; i++) {
          r3[i] = Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * (b_nz + 1)];
        }
        if (r->size[0] == b->size[0]) {
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            r2[i] *= pm_regdiff_data[i] - y_data[i];
          }
        } else {
          binary_expand_op_29(r, b, y);
          r2 = r->data;
        }
        if (((int)(p_lo + 1.0) != r->size[0]) &&
            (((int)(p_lo + 1.0) != 1) && (r->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b((int)(p_lo + 1.0), r->size[0],
                                      &jb_emlrtECI);
        }
        if (tol_z > p_mean) {
          input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (tol_z != (int)floor(tol_z)) {
            rtIntegerError(tol_z, &l_emlrtDCI);
          }
          if (((int)tol_z < 1) || ((int)tol_z > est->shock_series->size[0])) {
            rtDynamicBoundsError((int)tol_z, 1, est->shock_series->size[0],
                                 &cd_emlrtBCI);
          }
          input_sizes_idx_1 = (int)tol_z - 1;
          if (p_mean != (int)floor(p_mean)) {
            rtIntegerError(p_mean, &m_emlrtDCI);
          }
          if (((int)p_mean < 1) || ((int)p_mean > est->shock_series->size[0])) {
            rtDynamicBoundsError((int)p_mean, 1, est->shock_series->size[0],
                                 &dd_emlrtBCI);
          }
          nz = (int)p_mean;
        }
        if (r1->size[0] == r->size[0]) {
          for (i = 0; i < c_loop_ub; i++) {
            r3[i] += r2[i];
          }
        } else {
          b_plus(r1, r);
        }
        if (est->shock_series->size[1] < 1) {
          rtDynamicBoundsError(1, 1, est->shock_series->size[1], &yc_emlrtBCI);
        }
        b_input_sizes_idx_1 = nz - input_sizes_idx_1;
        nz = y->size[0];
        y->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          y_data[i] = est->shock_series->data[input_sizes_idx_1 + i];
        }
        flipud(y);
        c_dynamic_size_checks(r1, y, r1->size[0], y->size[0]);
        if (((int)p_mean < 1) || ((int)p_mean > T)) {
          rtDynamicBoundsError((int)p_mean, 1, T, &ad_emlrtBCI);
        }
        if (h + 1 > N) {
          rtDynamicBoundsError(h + 1, 1, N, &bd_emlrtBCI);
        }
        if (p_mean != (int)floor(p_mean)) {
          rtIntegerError(p_mean, &k_emlrtDCI);
        }
        y_counterfact_data[(int)p_mean - 1] =
            endogenous_variables_data[((int)p_mean +
                                       endogenous_variables->size[0] * h) -
                                      1] -
            d_mtimes(r1, y);
      }
      if (g + 1 > loop_ub) {
        rtDynamicBoundsError(g + 1, 1, loop_ub, &gd_emlrtBCI);
      }
      if (h + 1 > N) {
        rtDynamicBoundsError(h + 1, 1, N, &hd_emlrtBCI);
      }
      rtSubAssignSizeCheck(&T, 1, &y_counterfact->size[0], 1, &kb_emlrtECI);
      for (i = 0; i < T; i++) {
        counterfact_draws_data[(i + counterfact_draws->size[0] * g) +
                               counterfact_draws->size[0] *
                                   counterfact_draws->size[1] * h] =
            y_counterfact_data[i];
      }
    }
  }
  emxFree_real_T(&r1);
  emxFree_real_T(&r);
  emxFree_real_T(&y_counterfact);
  nz = est->counterfact_mean->size[0] * est->counterfact_mean->size[1];
  est->counterfact_mean->size[0] = endogenous_variables->size[0];
  est->counterfact_mean->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->counterfact_mean, nz);
  nz = est->counterfact_lower->size[0] * est->counterfact_lower->size[1];
  est->counterfact_lower->size[0] = endogenous_variables->size[0];
  est->counterfact_lower->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->counterfact_lower, nz);
  nz = est->counterfact_upper->size[0] * est->counterfact_upper->size[1];
  est->counterfact_upper->size[0] = endogenous_variables->size[0];
  est->counterfact_upper->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->counterfact_upper, nz);
  for (t = 0; t < N; t++) {
    if (t + 1 > N) {
      rtDynamicBoundsError(t + 1, 1, N, &id_emlrtBCI);
    }
    nz = b_Bayes_irfs_g->size[0] * b_Bayes_irfs_g->size[1];
    b_Bayes_irfs_g->size[0] = loop_ub;
    b_Bayes_irfs_g->size[1] = T;
    emxEnsureCapacity_real_T(b_Bayes_irfs_g, nz);
    pm_regdiff_data = b_Bayes_irfs_g->data;
    for (h = 0; h < T; h++) {
      for (i = 0; i < loop_ub; i++) {
        pm_regdiff_data[i + b_Bayes_irfs_g->size[0] * h] =
            counterfact_draws_data[(h + counterfact_draws->size[0] * i) +
                                   counterfact_draws->size[0] *
                                       counterfact_draws->size[1] * t];
      }
    }
    moments_fcn(b_Bayes_irfs_g, expl_temp.c_level, est->posterior_moments);
    if (t + 1 > est->counterfact_mean->size[1]) {
      rtDynamicBoundsError(t + 1, 1, est->counterfact_mean->size[1],
                           &jd_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, est->posterior_moments->size[1], &kd_emlrtBCI);
    }
    nz = est->counterfact_mean->size[0];
    rtSubAssignSizeCheck(&est->counterfact_mean->size[0], 1,
                         &est->posterior_moments->size[0], 1, &lb_emlrtECI);
    for (h = 0; h < nz; h++) {
      est->counterfact_mean->data[h + est->counterfact_mean->size[0] * t] =
          est->posterior_moments->data[h];
    }
    if (t + 1 > est->counterfact_lower->size[1]) {
      rtDynamicBoundsError(t + 1, 1, est->counterfact_lower->size[1],
                           &ld_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, est->posterior_moments->size[1], &md_emlrtBCI);
    }
    nz = est->counterfact_lower->size[0];
    rtSubAssignSizeCheck(&est->counterfact_lower->size[0], 1,
                         &est->posterior_moments->size[0], 1, &mb_emlrtECI);
    for (h = 0; h < nz; h++) {
      est->counterfact_lower->data[h + est->counterfact_lower->size[0] * t] =
          est->posterior_moments->data[h + est->posterior_moments->size[0] * 3];
    }
    if (t + 1 > est->counterfact_upper->size[1]) {
      rtDynamicBoundsError(t + 1, 1, est->counterfact_upper->size[1],
                           &nd_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, est->posterior_moments->size[1], &od_emlrtBCI);
    }
    nz = est->counterfact_upper->size[0];
    b_est = est->posterior_moments->size[0];
    rtSubAssignSizeCheck(&est->counterfact_upper->size[0], 1,
                         &est->posterior_moments->size[0], 1, &nb_emlrtECI);
    for (h = 0; h < nz; h++) {
      est->counterfact_upper->data[h + est->counterfact_upper->size[0] * t] =
          est->posterior_moments->data[h + est->posterior_moments->size[0] * 4];
    }
  }
  emxFree_real_T(&counterfact_draws);
  /*  Normalization of the draws */
  emxInit_real_T(&normalize_factor, 2);
  y_counterfact_data = normalize_factor->data;
  if (expl_temp.normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on the first
     * variable */
    normalize_factor->size[0] = 1;
    normalize_factor->size[1] = 0;
    for (h = 0; h < 2; h++) {
      if (h + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(h + 1, 1, b_expl_temp.irfmm->size[1],
                             &pd_emlrtBCI);
      }
      b_nz = F_0->size[0];
      F_0->size[0] = loop_ub;
      emxEnsureCapacity_real_T(F_0, b_nz);
      F_0_data = F_0->data;
      for (i = 0; i < loop_ub; i++) {
        F_0_data[i] =
            b_expl_temp.irfmm->data[i + b_expl_temp.irfmm->size[0] * h];
      }
      p_mean = mean(F_0);
      nz = normalize_factor->size[1];
      b_nz = normalize_factor->size[0] * normalize_factor->size[1];
      normalize_factor->size[0] = 1;
      normalize_factor->size[1]++;
      emxEnsureCapacity_real_T(normalize_factor, b_nz);
      y_counterfact_data = normalize_factor->data;
      y_counterfact_data[nz] = p_mean;
      /* normalize with posterior mean to get identical results to OLS given
       * diffuse/improper priors */
    }
    b_input_sizes_idx_1 = (int)(expl_temp.h_max + 1.0);
    if (expl_temp.h_max != expl_temp.h_max) {
      rtIntegerError(expl_temp.h_max, &p_emlrtDCI);
    }
    for (t = 0; t < b_input_sizes_idx_1; t++) {
      for (h = 0; h < N; h++) {
        input_sizes_idx_1 = (t * N + h) << 1;
        b_b = ((input_sizes_idx_1 + 1 < 1) ||
               (input_sizes_idx_1 + 1 > b_expl_temp.irfmm->size[1]));
        if (b_b) {
          rtDynamicBoundsError(input_sizes_idx_1 + 1, 1,
                               b_expl_temp.irfmm->size[1], &qd_emlrtBCI);
        }
        if (normalize_factor->size[1] < 1) {
          rtDynamicBoundsError(1, 1, normalize_factor->size[1], &rd_emlrtBCI);
        }
        b_nz = b_expl_temp.irfmm->size[0];
        nz = y->size[0];
        y->size[0] = b_expl_temp.irfmm->size[0];
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < b_nz; i++) {
          y_data[i] =
              b_expl_temp.irfmm
                  ->data[i + b_expl_temp.irfmm->size[0] * input_sizes_idx_1];
        }
        p_mean = y_counterfact_data[0];
        for (i = 0; i < b_nz; i++) {
          y_data[i] /= p_mean;
        }
        rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1, &y->size[0], 1,
                             &ob_emlrtECI);
        for (i = 0; i < b_nz; i++) {
          b_expl_temp.irfmm
              ->data[i + b_expl_temp.irfmm->size[0] * input_sizes_idx_1] =
              y_data[i];
        }
        b_b = ((input_sizes_idx_1 + 2 < 1) ||
               (input_sizes_idx_1 + 2 > b_expl_temp.irfmm->size[1]));
        if (b_b) {
          rtDynamicBoundsError(input_sizes_idx_1 + 2, 1,
                               b_expl_temp.irfmm->size[1], &sd_emlrtBCI);
        }
        if (normalize_factor->size[1] < 2) {
          rtDynamicBoundsError(2, 1, normalize_factor->size[1], &td_emlrtBCI);
        }
        b_nz = b_expl_temp.irfmm->size[0];
        nz = y->size[0];
        y->size[0] = b_expl_temp.irfmm->size[0];
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < b_nz; i++) {
          y_data[i] = b_expl_temp.irfmm->data[i + b_expl_temp.irfmm->size[0] *
                                                      (input_sizes_idx_1 + 1)];
        }
        p_mean = y_counterfact_data[1];
        for (i = 0; i < b_nz; i++) {
          y_data[i] /= p_mean;
        }
        rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1, &y->size[0], 1,
                             &pb_emlrtECI);
        for (i = 0; i < b_nz; i++) {
          b_expl_temp.irfmm
              ->data[i + b_expl_temp.irfmm->size[0] * (input_sizes_idx_1 + 1)] =
              y_data[i];
        }
        b_b = ((input_sizes_idx_1 + 1 < 1) ||
               (input_sizes_idx_1 + 1 > b_expl_temp.irfdiffmm->size[1]));
        if (b_b) {
          rtDynamicBoundsError(input_sizes_idx_1 + 1, 1,
                               b_expl_temp.irfdiffmm->size[1], &ud_emlrtBCI);
        }
        if (normalize_factor->size[1] < 1) {
          rtDynamicBoundsError(1, 1, normalize_factor->size[1], &vd_emlrtBCI);
        }
        b_nz = b_expl_temp.irfdiffmm->size[0];
        nz = y->size[0];
        y->size[0] = b_expl_temp.irfdiffmm->size[0];
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < b_nz; i++) {
          y_data[i] =
              b_expl_temp.irfdiffmm->data[i + b_expl_temp.irfdiffmm->size[0] *
                                                  input_sizes_idx_1];
        }
        p_mean = y_counterfact_data[0];
        for (i = 0; i < b_nz; i++) {
          y_data[i] /= p_mean;
        }
        rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1, &y->size[0], 1,
                             &qb_emlrtECI);
        for (i = 0; i < b_nz; i++) {
          b_expl_temp.irfdiffmm
              ->data[i + b_expl_temp.irfdiffmm->size[0] * input_sizes_idx_1] =
              y_data[i];
        }
        b_b = ((input_sizes_idx_1 + 2 < 1) ||
               (input_sizes_idx_1 + 2 > b_expl_temp.irfdiffmm->size[1]));
        if (b_b) {
          rtDynamicBoundsError(input_sizes_idx_1 + 2, 1,
                               b_expl_temp.irfdiffmm->size[1], &wd_emlrtBCI);
        }
        if (normalize_factor->size[1] < 2) {
          rtDynamicBoundsError(2, 1, normalize_factor->size[1], &xd_emlrtBCI);
        }
        b_nz = b_expl_temp.irfdiffmm->size[0];
        nz = y->size[0];
        y->size[0] = b_expl_temp.irfdiffmm->size[0];
        emxEnsureCapacity_real_T(y, nz);
        y_data = y->data;
        for (i = 0; i < b_nz; i++) {
          y_data[i] =
              b_expl_temp.irfdiffmm->data[i + b_expl_temp.irfdiffmm->size[0] *
                                                  (input_sizes_idx_1 + 1)];
        }
        p_mean = y_counterfact_data[1];
        for (i = 0; i < b_nz; i++) {
          y_data[i] /= p_mean;
        }
        rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1, &y->size[0], 1,
                             &rb_emlrtECI);
        for (i = 0; i < b_nz; i++) {
          b_expl_temp.irfdiffmm->data[i + b_expl_temp.irfdiffmm->size[0] *
                                              (input_sizes_idx_1 + 1)] =
              y_data[i];
        }
      }
    }
    if (b_expl_temp.irfmm->size[1] < 1) {
      rtDynamicBoundsError(1, 1, b_expl_temp.irfmm->size[1], &yd_emlrtBCI);
    }
    b_nz = b_expl_temp.irfmm->size[0];
    rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1,
                         &b_expl_temp.irfmm->size[0], 1, &sb_emlrtECI);
    for (i = 0; i < b_nz; i++) {
      b_expl_temp.irfmm->data[i] = 1.0;
    }
    if (b_expl_temp.irfmm->size[1] < 2) {
      rtDynamicBoundsError(2, 1, b_expl_temp.irfmm->size[1], &ae_emlrtBCI);
    }
    b_nz = b_expl_temp.irfmm->size[0];
    rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1,
                         &b_expl_temp.irfmm->size[0], 1, &tb_emlrtECI);
    for (h = 0; h < b_nz; h++) {
      b_expl_temp.irfmm->data[h + b_expl_temp.irfmm->size[0]] = 1.0;
    }
    if (b_expl_temp.irfdiffmm->size[1] < 1) {
      rtDynamicBoundsError(1, 1, b_expl_temp.irfdiffmm->size[1], &be_emlrtBCI);
    }
    b_nz = b_expl_temp.irfdiffmm->size[0];
    rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                         &b_expl_temp.irfmm->size[0], 1, &ub_emlrtECI);
    for (i = 0; i < b_nz; i++) {
      b_expl_temp.irfdiffmm->data[i] = 1.0;
    }
    if (b_expl_temp.irfdiffmm->size[1] < 2) {
      rtDynamicBoundsError(2, 1, b_expl_temp.irfdiffmm->size[1], &ce_emlrtBCI);
    }
    b_nz = b_expl_temp.irfdiffmm->size[0];
    b_est = b_expl_temp.irfdiffmm->size[0];
    rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                         &b_expl_temp.irfmm->size[0], 1, &vb_emlrtECI);
    for (h = 0; h < b_nz; h++) {
      b_expl_temp.irfdiffmm->data[h + b_expl_temp.irfdiffmm->size[0]] = 1.0;
    }
  }
  /*  Posterior moments: IRFs, changes in IRFs (with smoothing), then the
   * threshold */
  b_b =
      ((b_expl_temp.irfmm->size[0] != 0) && (b_expl_temp.irfmm->size[1] != 0));
  if (b_b) {
    b_nz = b_expl_temp.irfmm->size[0];
  } else if ((b_expl_temp.irfdiffmm->size[0] != 0) &&
             (b_expl_temp.irfdiffmm->size[1] != 0)) {
    b_nz = b_expl_temp.irfdiffmm->size[0];
  } else {
    b_nz = b_expl_temp.irfmm->size[0];
    if (b_expl_temp.irfdiffmm->size[0] > b_expl_temp.irfmm->size[0]) {
      b_nz = b_expl_temp.irfdiffmm->size[0];
    }
  }
  if ((b_expl_temp.irfmm->size[0] != b_nz) &&
      ((b_expl_temp.irfmm->size[0] != 0) &&
       (b_expl_temp.irfmm->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.irfdiffmm->size[0] != b_nz) &&
      ((b_expl_temp.irfdiffmm->size[0] != 0) &&
       (b_expl_temp.irfdiffmm->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (b_nz == 0);
  if (empty_non_axis_sizes || b_b) {
    b_input_sizes_idx_1 = b_expl_temp.irfmm->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_expl_temp.irfdiffmm->size[0] != 0) &&
                               (b_expl_temp.irfdiffmm->size[1] != 0))) {
    sizes_idx_1 = b_expl_temp.irfdiffmm->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
  Bayes_irfs_g->size[0] = b_nz;
  Bayes_irfs_g->size[1] = b_input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(Bayes_irfs_g, nz);
  Bayes_irfs_g_data = Bayes_irfs_g->data;
  for (i = 0; i < b_input_sizes_idx_1; i++) {
    for (h = 0; h < b_nz; h++) {
      Bayes_irfs_g_data[h + Bayes_irfs_g->size[0] * i] =
          b_expl_temp.irfmm->data[h + b_nz * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (h = 0; h < b_nz; h++) {
      Bayes_irfs_g_data[h + Bayes_irfs_g->size[0] * (i + b_input_sizes_idx_1)] =
          b_expl_temp.irfdiffmm->data[h + b_nz * i];
    }
  }
  b_b = ((Bayes_irfs_g->size[0] != 0) && (Bayes_irfs_g->size[1] != 0));
  if (b_b) {
    b_nz = Bayes_irfs_g->size[0];
  } else if (b_expl_temp.thresholdmm->size[0] != 0) {
    b_nz = b_expl_temp.thresholdmm->size[0];
  } else {
    b_nz = Bayes_irfs_g->size[0];
  }
  if ((Bayes_irfs_g->size[0] != b_nz) &&
      ((Bayes_irfs_g->size[0] != 0) && (Bayes_irfs_g->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((b_expl_temp.thresholdmm->size[0] != b_nz) &&
      (b_expl_temp.thresholdmm->size[0] != 0)) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (b_nz == 0);
  if (empty_non_axis_sizes || b_b) {
    input_sizes_idx_1 = Bayes_irfs_g->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (b_expl_temp.thresholdmm->size[0] != 0)) {
    sizes_idx_1 = 1;
  } else {
    sizes_idx_1 = 0;
  }
  /* thresholdmm is empty when the threshold is fixed */
  nz = b_Bayes_irfs_g->size[0] * b_Bayes_irfs_g->size[1];
  b_Bayes_irfs_g->size[0] = b_nz;
  b_Bayes_irfs_g->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(b_Bayes_irfs_g, nz);
  pm_regdiff_data = b_Bayes_irfs_g->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (h = 0; h < b_nz; h++) {
      pm_regdiff_data[h + b_Bayes_irfs_g->size[0] * i] =
          Bayes_irfs_g_data[h + b_nz * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (h = 0; h < b_nz; h++) {
      pm_regdiff_data[h + b_Bayes_irfs_g->size[0] * input_sizes_idx_1] =
          b_expl_temp.thresholdmm->data[h];
    }
  }
  moments_fcn(b_Bayes_irfs_g, expl_temp.c_level, est->posterior_moments);
  threshold_sd = rtNaN;
  input_sizes_idx_1 = est->regime_indicator->size[0];
  b_nz = x->size[0];
  x->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_boolean_T(x, b_nz);
  x_data = x->data;
  for (h = 0; h < input_sizes_idx_1; h++) {
    x_data[h] = (est->regime_indicator->data[h] < threshold_level_bayes);
  }
  b_nz = c_combineVectorElements(x);
  threshold_prctile = (double)b_nz / (double)est->regime_indicator->size[0];
  if (expl_temp.estimate_threshold) {
    if (est->posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, est->posterior_moments->size[1], &de_emlrtBCI);
    }
    b_b = (est->posterior_moments->size[0] < 1);
    if (b_b) {
      rtDynamicBoundsError(est->posterior_moments->size[0], 1,
                           est->posterior_moments->size[0], &ee_emlrtBCI);
    }
    threshold_level_bayes =
        est->posterior_moments->data[est->posterior_moments->size[0] - 1];
    if (est->posterior_moments->size[1] < 2) {
      rtDynamicBoundsError(2, 1, est->posterior_moments->size[1], &fe_emlrtBCI);
    }
    threshold_sd =
        est->posterior_moments->data[(est->posterior_moments->size[0] +
                                      est->posterior_moments->size[0]) -
                                     1];
    nz = x->size[0];
    x->size[0] = est->regime_indicator->size[0];
    emxEnsureCapacity_boolean_T(x, nz);
    x_data = x->data;
    for (h = 0; h < input_sizes_idx_1; h++) {
      x_data[h] = (est->regime_indicator->data[h] < threshold_level_bayes);
    }
    b_nz = c_combineVectorElements(x);
    threshold_prctile = (double)b_nz / (double)est->regime_indicator->size[0];
  }
  est->threshold_original_units = threshold_level_bayes * sigma_indicator;
  /* threshold for the original (pre-standardized) transition variable */
  /*  Classical LP at the estimated (posterior-mean) threshold */
  nz = est->irfs_bayes_threshold->size[0] * est->irfs_bayes_threshold->size[1];
  est->irfs_bayes_threshold->size[0] = est->irfs->size[0];
  est->irfs_bayes_threshold->size[1] = est->irfs->size[1];
  emxEnsureCapacity_real_T(est->irfs_bayes_threshold, nz);
  nz = est->irfs->size[0] * est->irfs->size[1];
  for (h = 0; h < nz; h++) {
    est->irfs_bayes_threshold->data[h] = est->irfs->data[h];
  }
  nz = est->irfs_bayes_threshold_lower->size[0] *
       est->irfs_bayes_threshold_lower->size[1];
  est->irfs_bayes_threshold_lower->size[0] = est->irfs_lower->size[0];
  est->irfs_bayes_threshold_lower->size[1] = est->irfs_lower->size[1];
  emxEnsureCapacity_real_T(est->irfs_bayes_threshold_lower, nz);
  nz = est->irfs_lower->size[0] * est->irfs_lower->size[1];
  for (h = 0; h < nz; h++) {
    est->irfs_bayes_threshold_lower->data[h] = est->irfs_lower->data[h];
  }
  nz = est->irfs_bayes_threshold_upper->size[0] *
       est->irfs_bayes_threshold_upper->size[1];
  est->irfs_bayes_threshold_upper->size[0] = est->irfs_upper->size[0];
  est->irfs_bayes_threshold_upper->size[1] = est->irfs_upper->size[1];
  emxEnsureCapacity_real_T(est->irfs_bayes_threshold_upper, nz);
  nz = est->irfs_upper->size[0] * est->irfs_upper->size[1];
  for (h = 0; h < nz; h++) {
    est->irfs_bayes_threshold_upper->data[h] = est->irfs_upper->data[h];
  }
  if (expl_temp.estimate_threshold) {
    CLP_logistic_smoothing_fcn(
        endogenous_variables, expl_temp.block_exogenous_controls,
        est->shock_series, dummies_all, dummy_eq_data, dummy_eq_size,
        est->regime_indicator, expl_temp.logistic_gamma, threshold_level_bayes,
        expl_temp.h_max, expl_temp.p, expl_temp.ld, expl_temp.leads,
        expl_temp.ps, expl_temp.trend, est->irfs_bayes_threshold, Bayes_irfs_g,
        b_Bayes_irfs_g);
    Bayes_irfs_g_data = Bayes_irfs_g->data;
    if (expl_temp.normalize == 1.0) {
      normalize_lp(est->irfs_bayes_threshold, Bayes_irfs_g,
                   endogenous_variables->size[1]);
      Bayes_irfs_g_data = Bayes_irfs_g->data;
    }
    nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
    for (h = 0; h < nz; h++) {
      Bayes_irfs_g_data[h] *= p_hi;
    }
    if ((est->irfs_bayes_threshold->size[0] != Bayes_irfs_g->size[0]) &&
        ((est->irfs_bayes_threshold->size[0] != 1) &&
         (Bayes_irfs_g->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(est->irfs_bayes_threshold->size[0],
                                  Bayes_irfs_g->size[0], &wb_emlrtECI);
    }
    if ((est->irfs_bayes_threshold->size[1] != Bayes_irfs_g->size[1]) &&
        ((est->irfs_bayes_threshold->size[1] != 1) &&
         (Bayes_irfs_g->size[1] != 1))) {
      emlrtDimSizeImpxCheckR2021b(est->irfs_bayes_threshold->size[1],
                                  Bayes_irfs_g->size[1], &xb_emlrtECI);
    }
    if ((est->irfs_bayes_threshold->size[0] == Bayes_irfs_g->size[0]) &&
        (est->irfs_bayes_threshold->size[1] == Bayes_irfs_g->size[1])) {
      nz = est->irfs_bayes_threshold_lower->size[0] *
           est->irfs_bayes_threshold_lower->size[1];
      est->irfs_bayes_threshold_lower->size[0] =
          est->irfs_bayes_threshold->size[0];
      est->irfs_bayes_threshold_lower->size[1] =
          est->irfs_bayes_threshold->size[1];
      emxEnsureCapacity_real_T(est->irfs_bayes_threshold_lower, nz);
      nz = est->irfs_bayes_threshold->size[0] *
           est->irfs_bayes_threshold->size[1];
      for (h = 0; h < nz; h++) {
        est->irfs_bayes_threshold_lower->data[h] =
            est->irfs_bayes_threshold->data[h] - Bayes_irfs_g_data[h];
      }
    } else {
      binary_expand_op_36(est, Bayes_irfs_g);
    }
    if ((est->irfs_bayes_threshold->size[0] != Bayes_irfs_g->size[0]) &&
        ((est->irfs_bayes_threshold->size[0] != 1) &&
         (Bayes_irfs_g->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(est->irfs_bayes_threshold->size[0],
                                  Bayes_irfs_g->size[0], &yb_emlrtECI);
    }
    if ((est->irfs_bayes_threshold->size[1] != Bayes_irfs_g->size[1]) &&
        ((est->irfs_bayes_threshold->size[1] != 1) &&
         (Bayes_irfs_g->size[1] != 1))) {
      emlrtDimSizeImpxCheckR2021b(est->irfs_bayes_threshold->size[1],
                                  Bayes_irfs_g->size[1], &ac_emlrtECI);
    }
    if ((est->irfs_bayes_threshold->size[0] == Bayes_irfs_g->size[0]) &&
        (est->irfs_bayes_threshold->size[1] == Bayes_irfs_g->size[1])) {
      nz = est->irfs_bayes_threshold_upper->size[0] *
           est->irfs_bayes_threshold_upper->size[1];
      est->irfs_bayes_threshold_upper->size[0] =
          est->irfs_bayes_threshold->size[0];
      est->irfs_bayes_threshold_upper->size[1] =
          est->irfs_bayes_threshold->size[1];
      emxEnsureCapacity_real_T(est->irfs_bayes_threshold_upper, nz);
      nz = est->irfs_bayes_threshold->size[0] *
           est->irfs_bayes_threshold->size[1];
      for (h = 0; h < nz; h++) {
        est->irfs_bayes_threshold_upper->data[h] =
            est->irfs_bayes_threshold->data[h] + Bayes_irfs_g_data[h];
      }
    } else {
      binary_expand_op_35(est, Bayes_irfs_g);
    }
  }
  emxFree_real_T(&dummies_all);
  /*  BLP results in the same format as classical LP: (h_max+1) x (2*k*N) */
  input_sizes_idx_1 = endogenous_variables->size[1] << 1;
  if (!(expl_temp.h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(expl_temp.h_max + 1.0, &q_emlrtDCI);
  }
  if (expl_temp.h_max + 1.0 != (int)floor(expl_temp.h_max + 1.0)) {
    rtIntegerError(expl_temp.h_max + 1.0, &r_emlrtDCI);
  }
  sizes_idx_1 = (int)(expl_temp.h_max + 1.0);
  nz = est->Bayes_irfs->size[0] * est->Bayes_irfs->size[1];
  est->Bayes_irfs->size[0] = (int)(expl_temp.h_max + 1.0);
  est->Bayes_irfs->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(est->Bayes_irfs, nz);
  b_nz = (int)(expl_temp.h_max + 1.0) * input_sizes_idx_1;
  for (h = 0; h < b_nz; h++) {
    est->Bayes_irfs->data[h] = 0.0;
  }
  nz = est->Bayes_ses->size[0] * est->Bayes_ses->size[1];
  est->Bayes_ses->size[0] = (int)(expl_temp.h_max + 1.0);
  est->Bayes_ses->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(est->Bayes_ses, nz);
  for (h = 0; h < b_nz; h++) {
    est->Bayes_ses->data[h] = 0.0;
  }
  nz = est->Bayes_irfs_lower->size[0] * est->Bayes_irfs_lower->size[1];
  est->Bayes_irfs_lower->size[0] = (int)(expl_temp.h_max + 1.0);
  est->Bayes_irfs_lower->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(est->Bayes_irfs_lower, nz);
  for (h = 0; h < b_nz; h++) {
    est->Bayes_irfs_lower->data[h] = 0.0;
  }
  nz = est->Bayes_irfs_upper->size[0] * est->Bayes_irfs_upper->size[1];
  est->Bayes_irfs_upper->size[0] = (int)(expl_temp.h_max + 1.0);
  est->Bayes_irfs_upper->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(est->Bayes_irfs_upper, nz);
  for (h = 0; h < b_nz; h++) {
    est->Bayes_irfs_upper->data[h] = 0.0;
  }
  if (expl_temp.h_max != expl_temp.h_max) {
    rtIntegerError(expl_temp.h_max, &s_emlrtDCI);
  }
  emxInit_real_T(&r4, 2);
  for (t = 0; t < sizes_idx_1; t++) {
    p_mean = (double)input_sizes_idx_1 * (double)t;
    tol_z = p_mean + (double)input_sizes_idx_1;
    if (tol_z < p_mean + 1.0) {
      normalize_factor->size[0] = 1;
      normalize_factor->size[1] = 0;
    } else {
      nz = normalize_factor->size[0] * normalize_factor->size[1];
      normalize_factor->size[0] = 1;
      b_nz = (int)(tol_z - (p_mean + 1.0));
      normalize_factor->size[1] = b_nz + 1;
      emxEnsureCapacity_real_T(normalize_factor, nz);
      y_counterfact_data = normalize_factor->data;
      for (i = 0; i <= b_nz; i++) {
        y_counterfact_data[i] = (p_mean + 1.0) + (double)i;
      }
    }
    if ((t + 1 < 1) || (t + 1 > est->Bayes_irfs->size[0])) {
      rtDynamicBoundsError(t + 1, 1, est->Bayes_irfs->size[0], &ge_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, est->posterior_moments->size[1], &he_emlrtBCI);
    }
    nz = r4->size[0] * r4->size[1];
    r4->size[0] = 1;
    b_input_sizes_idx_1 = normalize_factor->size[1];
    r4->size[1] = normalize_factor->size[1];
    emxEnsureCapacity_real_T(r4, nz);
    pm_regdiff_data = r4->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      b_nz = (int)y_counterfact_data[i];
      if (y_counterfact_data[i] != b_nz) {
        rtIntegerError(y_counterfact_data[i], &t_emlrtDCI);
      }
      if ((b_nz < 1) || (b_nz > est->posterior_moments->size[0])) {
        rtDynamicBoundsError(b_nz, 1, est->posterior_moments->size[0],
                             &ie_emlrtBCI);
      }
      pm_regdiff_data[i] = est->posterior_moments->data[b_nz - 1];
    }
    b_shock[0] = 1;
    b_nz = est->Bayes_irfs->size[1];
    b_shock[1] = est->Bayes_irfs->size[1];
    size_tmp[0] = 1;
    size_tmp[1] = normalize_factor->size[1];
    rtSubAssignSizeCheck(&b_shock[0], 2, &size_tmp[0], 2, &bc_emlrtECI);
    for (i = 0; i < b_nz; i++) {
      est->Bayes_irfs->data[t + est->Bayes_irfs->size[0] * i] =
          pm_regdiff_data[i];
    }
    if ((t + 1 < 1) || (t + 1 > est->Bayes_ses->size[0])) {
      rtDynamicBoundsError(t + 1, 1, est->Bayes_ses->size[0], &je_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 2) {
      rtDynamicBoundsError(2, 1, est->posterior_moments->size[1], &ke_emlrtBCI);
    }
    nz = r4->size[0] * r4->size[1];
    r4->size[0] = 1;
    r4->size[1] = normalize_factor->size[1];
    emxEnsureCapacity_real_T(r4, nz);
    pm_regdiff_data = r4->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      b_nz = (int)y_counterfact_data[i];
      if ((b_nz < 1) || (b_nz > est->posterior_moments->size[0])) {
        rtDynamicBoundsError(b_nz, 1, est->posterior_moments->size[0],
                             &le_emlrtBCI);
      }
      pm_regdiff_data[i] =
          est->posterior_moments
              ->data[(b_nz + est->posterior_moments->size[0]) - 1];
    }
    b_shock[0] = 1;
    b_nz = est->Bayes_ses->size[1];
    b_shock[1] = est->Bayes_ses->size[1];
    size_tmp[0] = 1;
    size_tmp[1] = normalize_factor->size[1];
    rtSubAssignSizeCheck(&b_shock[0], 2, &size_tmp[0], 2, &cc_emlrtECI);
    for (i = 0; i < b_nz; i++) {
      est->Bayes_ses->data[t + est->Bayes_ses->size[0] * i] =
          pm_regdiff_data[i];
    }
    if ((t + 1 < 1) || (t + 1 > est->Bayes_irfs_lower->size[0])) {
      rtDynamicBoundsError(t + 1, 1, est->Bayes_irfs_lower->size[0],
                           &me_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, est->posterior_moments->size[1], &ne_emlrtBCI);
    }
    nz = r4->size[0] * r4->size[1];
    r4->size[0] = 1;
    r4->size[1] = normalize_factor->size[1];
    emxEnsureCapacity_real_T(r4, nz);
    pm_regdiff_data = r4->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      b_nz = (int)y_counterfact_data[i];
      if ((b_nz < 1) || (b_nz > est->posterior_moments->size[0])) {
        rtDynamicBoundsError(b_nz, 1, est->posterior_moments->size[0],
                             &oe_emlrtBCI);
      }
      pm_regdiff_data[i] =
          est->posterior_moments
              ->data[(b_nz + est->posterior_moments->size[0] * 3) - 1];
    }
    b_shock[0] = 1;
    b_nz = est->Bayes_irfs_lower->size[1];
    b_shock[1] = est->Bayes_irfs_lower->size[1];
    size_tmp[0] = 1;
    size_tmp[1] = normalize_factor->size[1];
    rtSubAssignSizeCheck(&b_shock[0], 2, &size_tmp[0], 2, &dc_emlrtECI);
    for (i = 0; i < b_nz; i++) {
      est->Bayes_irfs_lower->data[t + est->Bayes_irfs_lower->size[0] * i] =
          pm_regdiff_data[i];
    }
    if ((t + 1 < 1) || (t + 1 > est->Bayes_irfs_upper->size[0])) {
      rtDynamicBoundsError(t + 1, 1, est->Bayes_irfs_upper->size[0],
                           &pe_emlrtBCI);
    }
    if (est->posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, est->posterior_moments->size[1], &qe_emlrtBCI);
    }
    nz = r4->size[0] * r4->size[1];
    r4->size[0] = 1;
    r4->size[1] = normalize_factor->size[1];
    emxEnsureCapacity_real_T(r4, nz);
    pm_regdiff_data = r4->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      b_nz = (int)y_counterfact_data[i];
      if ((b_nz < 1) || (b_nz > est->posterior_moments->size[0])) {
        rtDynamicBoundsError(b_nz, 1, est->posterior_moments->size[0],
                             &re_emlrtBCI);
      }
      pm_regdiff_data[i] =
          est->posterior_moments
              ->data[(b_nz + est->posterior_moments->size[0] * 4) - 1];
    }
    b_shock[0] = 1;
    nz = est->Bayes_irfs_upper->size[1];
    b_shock[1] = est->Bayes_irfs_upper->size[1];
    size_tmp[0] = 1;
    size_tmp[1] = normalize_factor->size[1];
    rtSubAssignSizeCheck(&b_shock[0], 2, &size_tmp[0], 2, &ec_emlrtECI);
    for (i = 0; i < nz; i++) {
      est->Bayes_irfs_upper->data[t + est->Bayes_irfs_upper->size[0] * i] =
          pm_regdiff_data[i];
    }
  }
  emxFree_real_T(&r4);
  emxFree_real_T(&normalize_factor);
  /*  Threshold posterior and prior on the grid of candidate thresholds, and a
   * check for pile-up at the bounds */
  /* Densities over the threshold's percentile in the transition variable */
  /* (interpolated between the sorted data, 0 to 1): the posterior from the grid
   */
  /* probabilities averaged over draws (Rao-Blackwellized); the prior is the */
  /* Beta density (uniform for threshold_prior = 'flat') on the percentile, */
  /* truncated to the threshold's range, or, for threshold_prior_space = */
  /* 'level', the prior as used in that case. Also in the transition variable's
   */
  /* original units (threshold_grid, threshold_post_density, */
  /* threshold_prior_density). */
  est->threshold_grid.size[0] = 0;
  est->threshold_grid_p.size[0] = 0;
  est->threshold_grid_prctile.size[0] = 0;
  est->threshold_post_density.size[0] = 0;
  est->threshold_prior_density.size[0] = 0;
  est->threshold_post_density_p.size[0] = 0;
  est->threshold_prior_density_p.size[0] = 0;
  est->threshold_prior_p.size[0] = 0;
  est->threshold_prior_p_density.size[0] = 0;
  /* MATLAB Coder: columns */
  est->threshold_bound_mass[0] = rtNaN;
  est->threshold_bound_mass[1] = rtNaN;
  est->threshold_at_bound = false;
  if (expl_temp.estimate_threshold &&
      (b_expl_temp.threshold_grid.size[0] != 0)) {
    short i2;
    bool est_data[3];
    b_input_sizes_idx_1 = b_expl_temp.threshold_grid.size[0];
    est->threshold_grid.size[0] = b_expl_temp.threshold_grid.size[0];
    /* original units */
    est->threshold_grid_prctile.size[0] = b_expl_temp.threshold_grid.size[0];
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      est->threshold_grid.data[i] =
          b_expl_temp.threshold_grid.data[i] * sigma_indicator;
      est->threshold_grid_prctile.data[i] = 0.0;
    }
    /* empirical percentile (share of observations below), as for
     * threshold_prctile */
    b_nz = est->regime_indicator->size[0];
    for (h = 0; h < b_input_sizes_idx_1; h++) {
      if (h + 1 > b_input_sizes_idx_1) {
        rtDynamicBoundsError(h + 1, 1, b_input_sizes_idx_1, &se_emlrtBCI);
      }
      nz = x->size[0];
      x->size[0] = est->regime_indicator->size[0];
      emxEnsureCapacity_boolean_T(x, nz);
      x_data = x->data;
      for (i = 0; i < b_nz; i++) {
        x_data[i] = (est->regime_indicator->data[i] <
                     b_expl_temp.threshold_grid.data[h]);
      }
      nz = c_combineVectorElements(x);
      if (h + 1 > est->threshold_grid_prctile.size[0]) {
        rtDynamicBoundsError(h + 1, 1, est->threshold_grid_prctile.size[0],
                             &te_emlrtBCI);
      }
      est->threshold_grid_prctile.data[h] =
          (double)nz / (double)est->regime_indicator->size[0];
    }
    nz = b_expl_temp.threshold_grid_p.size[0];
    est->threshold_grid_p.size[0] = b_expl_temp.threshold_grid_p.size[0];
    for (i = 0; i < nz; i++) {
      est->threshold_grid_p.data[i] = b_expl_temp.threshold_grid_p.data[i];
    }
    if (b_expl_temp.threshold_grid_p.size[0] == 0) {
      est->threshold_grid_p.size[0] = prctile_interp_fcn(
          est->regime_indicator, b_expl_temp.threshold_grid.data,
          b_expl_temp.threshold_grid.size[0], est->threshold_grid_p.data);
    }
    pw_size = halfwidth(est->threshold_grid_p.data,
                        est->threshold_grid_p.size[0], pw_data);
    nz = b_expl_temp.threshold_grid_width.size[0];
    wdt_orig_size = b_expl_temp.threshold_grid_width.size[0];
    for (i = 0; i < nz; i++) {
      wdt_orig_data[i] =
          b_expl_temp.threshold_grid_width.data[i] * sigma_indicator;
    }
    prior_mass_size =
        dist_beta(est->threshold_grid_p.data, est->threshold_grid_p.size[0],
                  a0_beta, b0_beta, prior_mass_data);
    nz = prior_mass_size;
    if ((prior_mass_size != pw_size) &&
        ((prior_mass_size != 1) && (pw_size != 1))) {
      emlrtDimSizeImpxCheckR2021b(prior_mass_size, pw_size, &fc_emlrtECI);
    }
    if (prior_mass_size == pw_size) {
      for (i = 0; i < nz; i++) {
        prior_mass_data[i] *= pw_data[i];
      }
    } else {
      times(prior_mass_data, &prior_mass_size, pw_data, &pw_size);
    }
    b_nz = prior_mass_size;
    for (i = 0; i < b_nz; i++) {
      if (rtIsInf(prior_mass_data[i]) || rtIsNaN(prior_mass_data[i])) {
        if (i > prior_mass_size - 1) {
          rtDynamicBoundsError(i, 0, prior_mass_size - 1, &ue_emlrtBCI);
        }
        prior_mass_data[i] = 0.0;
      }
    }
    c_shock.data = &prior_mass_data[0];
    c_shock.size = &prior_mass_size;
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_mean = sum(&c_shock);
    for (h = 0; h < b_nz; h++) {
      prior_mass_data[h] /= p_mean;
    }
    b_assertCompatibleDims(b_expl_temp.threshold_grid_prob.size[0], pw_size);
    if (b_expl_temp.threshold_grid_prob.size[0] == pw_size) {
      nz = b_expl_temp.threshold_grid_prob.size[0];
      est->threshold_post_density_p.size[0] =
          b_expl_temp.threshold_grid_prob.size[0];
      for (h = 0; h < nz; h++) {
        est->threshold_post_density_p.data[h] =
            b_expl_temp.threshold_grid_prob.data[h] / pw_data[h];
      }
    } else {
      binary_expand_op_34(est, &b_expl_temp, pw_data, &pw_size);
    }
    b_assertCompatibleDims(prior_mass_size, pw_size);
    if (prior_mass_size == pw_size) {
      est->threshold_prior_density_p.size[0] = prior_mass_size;
      for (h = 0; h < b_nz; h++) {
        est->threshold_prior_density_p.data[h] =
            prior_mass_data[h] / pw_data[h];
      }
    } else {
      binary_expand_op_33(est, prior_mass_data, &prior_mass_size, pw_data,
                          &pw_size);
    }
    b_assertCompatibleDims(b_expl_temp.threshold_grid_prob.size[0],
                           wdt_orig_size);
    if (b_expl_temp.threshold_grid_prob.size[0] == wdt_orig_size) {
      nz = b_expl_temp.threshold_grid_prob.size[0];
      est->threshold_post_density.size[0] =
          b_expl_temp.threshold_grid_prob.size[0];
      for (h = 0; h < nz; h++) {
        est->threshold_post_density.data[h] =
            b_expl_temp.threshold_grid_prob.data[h] / wdt_orig_data[h];
      }
    } else {
      binary_expand_op_32(est, &b_expl_temp, wdt_orig_data, &wdt_orig_size);
    }
    b_assertCompatibleDims(prior_mass_size, wdt_orig_size);
    if (prior_mass_size == wdt_orig_size) {
      nz = prior_mass_size;
      est->threshold_prior_density.size[0] = prior_mass_size;
      for (h = 0; h < nz; h++) {
        est->threshold_prior_density.data[h] =
            prior_mass_data[h] / wdt_orig_data[h];
      }
    } else {
      binary_expand_op_31(est, prior_mass_data, &prior_mass_size, wdt_orig_data,
                          &wdt_orig_size);
    }
    /* smooth prior on the percentile for the figure (as on the grid for
     * 'level') */
    c_shock.data = &est->threshold_grid_p.data[0];
    c_shock.size = &est->threshold_grid_p.size[0];
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_mean = minimum(&c_shock);
    c_shock.data = &est->threshold_grid_p.data[0];
    c_shock.size = &est->threshold_grid_p.size[0];
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    tol_z = maximum(&c_shock);
    c_linspace(p_mean, tol_z, pdp_data);
    est->threshold_prior_p.size[0] = 400;
    for (h = 0; h < 400; h++) {
      est->threshold_prior_p.data[h] = pdp_data[h];
    }
    pw_size =
        dist_beta(est->threshold_prior_p.data, est->threshold_prior_p.size[0],
                  a0_beta, b0_beta, pw_data);
    if (pw_size - 1 >= 0) {
      memcpy(&pdp_data[0], &pw_data[0], (unsigned int)pw_size * sizeof(double));
    }
    for (h = 0; h < 400; h++) {
      p_mean = pdp_data[h];
      if (rtIsInf(p_mean) || rtIsNaN(p_mean)) {
        pdp_data[h] = 0.0;
      }
    }
    pw_size = halfwidth(est->threshold_prior_p.data,
                        est->threshold_prior_p.size[0], pw_data);
    pdp_size = 400;
    for (i = 0; i < 400; i++) {
      b_pdp_data[i] = pdp_data[i] * pw_data[i];
    }
    c_shock.data = &b_pdp_data[0];
    c_shock.size = &pdp_size;
    c_shock.allocatedSize = 400;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_mean = sum(&c_shock);
    est->threshold_prior_p_density.size[0] = 400;
    for (i = 0; i < 400; i++) {
      est->threshold_prior_p_density.data[i] = pdp_data[i] / p_mean;
    }
    /* truncated to the threshold's range */
    /* Pile-up check: posterior probability within 2.5 percentile points of */
    /* either end of the threshold's range, flagged above 25% (or if the */
    /* posterior mean is that close to an end) */
    c_shock.data = &est->threshold_grid_p.data[0];
    c_shock.size = &est->threshold_grid_p.size[0];
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_lo = minimum(&c_shock);
    c_shock.data = &est->threshold_grid_p.data[0];
    c_shock.size = &est->threshold_grid_p.size[0];
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_hi = maximum(&c_shock);
    nz = est->threshold_grid_p.size[0];
    b_input_sizes_idx_1 = 0;
    for (h = 0; h < nz; h++) {
      if (est->threshold_grid_p.data[h] <= p_lo + 0.025) {
        b_input_sizes_idx_1++;
      }
    }
    b_nz = 0;
    input_sizes_idx_1 = 0;
    for (i = 0; i < nz; i++) {
      if (est->threshold_grid_p.data[i] <= p_lo + 0.025) {
        b_tmp_data[b_nz] = (short)i;
        b_nz++;
      }
      if (est->threshold_grid_p.data[i] >= p_hi - 0.025) {
        input_sizes_idx_1++;
      }
    }
    b_nz = 0;
    for (i = 0; i < nz; i++) {
      if (est->threshold_grid_p.data[i] >= p_hi - 0.025) {
        c_tmp_data[b_nz] = (short)i;
        b_nz++;
      }
    }
    pw_size = b_input_sizes_idx_1;
    for (h = 0; h < b_input_sizes_idx_1; h++) {
      i2 = b_tmp_data[h];
      if (i2 > b_expl_temp.threshold_grid_prob.size[0] - 1) {
        rtDynamicBoundsError(i2, 0, b_expl_temp.threshold_grid_prob.size[0] - 1,
                             &ve_emlrtBCI);
      }
      pw_data[h] = b_expl_temp.threshold_grid_prob.data[i2];
    }
    wdt_orig_size = input_sizes_idx_1;
    for (h = 0; h < input_sizes_idx_1; h++) {
      i2 = c_tmp_data[h];
      if (i2 > b_expl_temp.threshold_grid_prob.size[0] - 1) {
        rtDynamicBoundsError(i2, 0, b_expl_temp.threshold_grid_prob.size[0] - 1,
                             &we_emlrtBCI);
      }
      wdt_orig_data[h] = b_expl_temp.threshold_grid_prob.data[i2];
    }
    c_shock.data = &pw_data[0];
    c_shock.size = &pw_size;
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    tol_z = sum(&c_shock);
    c_shock.data = &wdt_orig_data[0];
    c_shock.size = &wdt_orig_size;
    c_shock.allocatedSize = 2000;
    c_shock.numDimensions = 1;
    c_shock.canFreeData = false;
    p_mean = sum(&c_shock);
    est->threshold_bound_mass[0] = tol_z;
    est->threshold_bound_mass[1] = p_mean;
    nz = b_expl_temp.threshold_grid_prob.size[0];
    if ((b_expl_temp.threshold_grid_prob.size[0] !=
         est->threshold_grid_p.size[0]) &&
        ((b_expl_temp.threshold_grid_prob.size[0] != 1) &&
         (est->threshold_grid_p.size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(b_expl_temp.threshold_grid_prob.size[0],
                                  est->threshold_grid_p.size[0], &gc_emlrtECI);
    }
    if (b_expl_temp.threshold_grid_prob.size[0] ==
        est->threshold_grid_p.size[0]) {
      pw_size = b_expl_temp.threshold_grid_prob.size[0];
      for (h = 0; h < nz; h++) {
        pw_data[h] = b_expl_temp.threshold_grid_prob.data[h] *
                     est->threshold_grid_p.data[h];
      }
      c_shock.data = &pw_data[0];
      c_shock.size = &pw_size;
      c_shock.allocatedSize = 2000;
      c_shock.numDimensions = 1;
      c_shock.canFreeData = false;
      p_mean = sum(&c_shock);
    } else {
      p_mean = binary_expand_op_30(&b_expl_temp, est);
    }
    size_tmp[1] = 2;
    est_data[0] = (est->threshold_bound_mass[0] > 0.25);
    est_data[1] = (est->threshold_bound_mass[1] > 0.25);
    if (vectorAny(est_data, size_tmp) || (p_mean <= p_lo + 0.025) ||
        (p_mean >= p_hi - 0.025)) {
      est->threshold_at_bound = true;
    } else {
      est->threshold_at_bound = false;
    }
  }
  emxFree_boolean_T(&x);
  if (expl_temp.estimate_threshold &&
      ((threshold_prctile < 0.1) || (threshold_prctile > 0.9))) {
    est->threshold_few_obs = true;
  } else {
    est->threshold_few_obs = false;
  }
  /*  Differences in IRFs across regimes (regime 0 minus regime 1) and regime
   * weights */
  /* Regime-difference IRFs for each shock, from the (normalized) draws, as in
   */
  /* the figures: irfs_diff_regimes (h_max+1) x (k*N), for each variable the k
   */
  /* shocks' differences; with _lower/_upper (equal-tailed bands at c_level) and
   */
  /* _ses. Regime weights over time: weight on regime 0 (low transition */
  /* variable) at the estimated threshold (regime_weights_bayes; equal to the */
  /* imposed threshold's weights when the threshold is fixed) and at the */
  /* imposed/calibrated threshold (regime_weights). */
  p_mean = (expl_temp.h_max + 1.0) * (double)endogenous_variables->size[1];
  if (!(p_mean >= 0.0)) {
    rtNonNegativeError(p_mean, &u_emlrtDCI);
  }
  if (p_mean != (int)floor(p_mean)) {
    rtIntegerError(p_mean, &v_emlrtDCI);
  }
  b_input_sizes_idx_1 = b_expl_temp.irfmm->size[0];
  nz = Bayes_irfs_g->size[0] * Bayes_irfs_g->size[1];
  Bayes_irfs_g->size[0] = b_expl_temp.irfmm->size[0];
  Bayes_irfs_g->size[1] = (int)p_mean;
  emxEnsureCapacity_real_T(Bayes_irfs_g, nz);
  Bayes_irfs_g_data = Bayes_irfs_g->data;
  nz = b_expl_temp.irfmm->size[0] * (int)p_mean;
  for (h = 0; h < nz; h++) {
    Bayes_irfs_g_data[h] = 0.0;
  }
  col = 0U;
  if ((int)(expl_temp.h_max + 1.0) - 1 >= 0) {
    i1 = endogenous_variables->size[1];
    if (endogenous_variables->size[1] - 1 >= 0) {
      i_loop_ub = b_expl_temp.irfmm->size[0];
      j_loop_ub = b_expl_temp.irfmm->size[0];
      b_est = b_expl_temp.irfmm->size[0];
    }
  }
  for (h = 0; h < sizes_idx_1; h++) {
    for (t = 0; t < i1; t++) {
      col++;
      nz = (h * N + t) << 1;
      if ((nz + 1 < 1) || (nz + 1 > b_expl_temp.irfmm->size[1])) {
        rtDynamicBoundsError(nz + 1, 1, b_expl_temp.irfmm->size[1],
                             &xe_emlrtBCI);
      }
      b_nz = y->size[0];
      y->size[0] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(y, b_nz);
      y_data = y->data;
      for (i = 0; i < i_loop_ub; i++) {
        y_data[i] =
            b_expl_temp.irfmm->data[i + b_expl_temp.irfmm->size[0] * nz];
      }
      if ((nz + 2 < 1) || (nz + 2 > b_expl_temp.irfmm->size[1])) {
        rtDynamicBoundsError(nz + 2, 1, b_expl_temp.irfmm->size[1],
                             &ye_emlrtBCI);
      }
      b_nz = b->size[0];
      b->size[0] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b, b_nz);
      pm_regdiff_data = b->data;
      for (i = 0; i < j_loop_ub; i++) {
        pm_regdiff_data[i] =
            b_expl_temp.irfmm->data[i + b_expl_temp.irfmm->size[0] * (nz + 1)];
      }
      if (((int)col < 1) || ((int)col > (int)p_mean)) {
        rtDynamicBoundsError((int)col, 1, (int)p_mean, &af_emlrtBCI);
      }
      rtSubAssignSizeCheck(&b_input_sizes_idx_1, 1, &b_est, 1, &hc_emlrtECI);
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        Bayes_irfs_g_data[i + Bayes_irfs_g->size[0] * ((int)col - 1)] =
            y_data[i] - pm_regdiff_data[i];
      }
    }
  }
  emxInit_real_T(&pm_regdiff, 2);
  moments_fcn(Bayes_irfs_g, expl_temp.c_level, pm_regdiff);
  pm_regdiff_data = pm_regdiff->data;
  emxFree_real_T(&Bayes_irfs_g);
  if (pm_regdiff->size[1] < 1) {
    rtDynamicBoundsError(1, 1, pm_regdiff->size[1], &bf_emlrtBCI);
  }
  assertValidSizeArg(endogenous_variables->size[1]);
  assertValidSizeArg(expl_temp.h_max + 1.0);
  input_sizes_idx_1 = pm_regdiff->size[0];
  b_nz = pm_regdiff->size[0];
  if (pm_regdiff->size[0] < 1) {
    b_nz = 1;
  }
  nz = pm_regdiff->size[0];
  if (nz >= b_nz) {
    b_nz = nz;
  }
  if (endogenous_variables->size[1] > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)(expl_temp.h_max + 1.0) > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (sizes_idx_1 < 0) {
    x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
  }
  b_input_sizes_idx_1 =
      endogenous_variables->size[1] * (int)(expl_temp.h_max + 1.0);
  if (b_input_sizes_idx_1 != pm_regdiff->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  b_nz = F_0->size[0];
  F_0->size[0] = pm_regdiff->size[0];
  emxEnsureCapacity_real_T(F_0, b_nz);
  F_0_data = F_0->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    F_0_data[i] = pm_regdiff_data[i];
  }
  size_tmp[0] = endogenous_variables->size[1];
  b_nz = est->irfs_diff_regimes->size[0] * est->irfs_diff_regimes->size[1];
  est->irfs_diff_regimes->size[0] = sizes_idx_1;
  est->irfs_diff_regimes->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->irfs_diff_regimes, b_nz);
  for (i = 0; i < N; i++) {
    for (h = 0; h < sizes_idx_1; h++) {
      est->irfs_diff_regimes->data[h + est->irfs_diff_regimes->size[0] * i] =
          F_0_data[i + size_tmp[0] * h];
    }
  }
  if (pm_regdiff->size[1] < 2) {
    rtDynamicBoundsError(2, 1, pm_regdiff->size[1], &cf_emlrtBCI);
  }
  assertValidSizeArg(endogenous_variables->size[1]);
  assertValidSizeArg(expl_temp.h_max + 1.0);
  nz = pm_regdiff->size[0];
  if (pm_regdiff->size[0] < 1) {
    nz = 1;
  }
  b_nz = pm_regdiff->size[0];
  if (b_nz >= nz) {
    nz = b_nz;
  }
  if (endogenous_variables->size[1] > nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)(expl_temp.h_max + 1.0) > nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (b_input_sizes_idx_1 != pm_regdiff->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  b_nz = F_0->size[0];
  F_0->size[0] = pm_regdiff->size[0];
  emxEnsureCapacity_real_T(F_0, b_nz);
  F_0_data = F_0->data;
  for (h = 0; h < input_sizes_idx_1; h++) {
    F_0_data[h] = pm_regdiff_data[h + pm_regdiff->size[0]];
  }
  size_tmp[0] = endogenous_variables->size[1];
  b_nz =
      est->irfs_diff_regimes_ses->size[0] * est->irfs_diff_regimes_ses->size[1];
  est->irfs_diff_regimes_ses->size[0] = sizes_idx_1;
  est->irfs_diff_regimes_ses->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->irfs_diff_regimes_ses, b_nz);
  for (i = 0; i < N; i++) {
    for (h = 0; h < sizes_idx_1; h++) {
      est->irfs_diff_regimes_ses
          ->data[h + est->irfs_diff_regimes_ses->size[0] * i] =
          F_0_data[i + size_tmp[0] * h];
    }
  }
  if (pm_regdiff->size[1] < 4) {
    rtDynamicBoundsError(4, 1, pm_regdiff->size[1], &df_emlrtBCI);
  }
  assertValidSizeArg(endogenous_variables->size[1]);
  assertValidSizeArg(expl_temp.h_max + 1.0);
  b_nz = pm_regdiff->size[0];
  if (pm_regdiff->size[0] < 1) {
    b_nz = 1;
  }
  nz = pm_regdiff->size[0];
  if (nz >= b_nz) {
    b_nz = nz;
  }
  if (endogenous_variables->size[1] > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)(expl_temp.h_max + 1.0) > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (b_input_sizes_idx_1 != pm_regdiff->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  b_nz = F_0->size[0];
  F_0->size[0] = pm_regdiff->size[0];
  emxEnsureCapacity_real_T(F_0, b_nz);
  F_0_data = F_0->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    F_0_data[i] = pm_regdiff_data[i + pm_regdiff->size[0] * 3];
  }
  size_tmp[0] = endogenous_variables->size[1];
  b_nz = est->irfs_diff_regimes_lower->size[0] *
         est->irfs_diff_regimes_lower->size[1];
  est->irfs_diff_regimes_lower->size[0] = sizes_idx_1;
  est->irfs_diff_regimes_lower->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->irfs_diff_regimes_lower, b_nz);
  for (i = 0; i < N; i++) {
    for (h = 0; h < sizes_idx_1; h++) {
      est->irfs_diff_regimes_lower
          ->data[h + est->irfs_diff_regimes_lower->size[0] * i] =
          F_0_data[i + size_tmp[0] * h];
    }
  }
  if (pm_regdiff->size[1] < 5) {
    rtDynamicBoundsError(5, 1, pm_regdiff->size[1], &ef_emlrtBCI);
  }
  assertValidSizeArg(endogenous_variables->size[1]);
  assertValidSizeArg(expl_temp.h_max + 1.0);
  b_nz = pm_regdiff->size[0];
  if (pm_regdiff->size[0] < 1) {
    b_nz = 1;
  }
  nz = pm_regdiff->size[0];
  if (nz >= b_nz) {
    b_nz = nz;
  }
  if (endogenous_variables->size[1] > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((int)(expl_temp.h_max + 1.0) > b_nz) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (b_input_sizes_idx_1 != pm_regdiff->size[0]) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  b_nz = F_0->size[0];
  F_0->size[0] = pm_regdiff->size[0];
  emxEnsureCapacity_real_T(F_0, b_nz);
  F_0_data = F_0->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    F_0_data[i] = pm_regdiff_data[i + pm_regdiff->size[0] * 4];
  }
  emxFree_real_T(&pm_regdiff);
  size_tmp[0] = endogenous_variables->size[1];
  b_nz = est->irfs_diff_regimes_upper->size[0] *
         est->irfs_diff_regimes_upper->size[1];
  est->irfs_diff_regimes_upper->size[0] = sizes_idx_1;
  est->irfs_diff_regimes_upper->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->irfs_diff_regimes_upper, b_nz);
  for (i = 0; i < N; i++) {
    for (h = 0; h < sizes_idx_1; h++) {
      est->irfs_diff_regimes_upper
          ->data[h + est->irfs_diff_regimes_upper->size[0] * i] =
          F_0_data[i + size_tmp[0] * h];
    }
  }
  emxFree_real_T(&F_0);
  nz = est->regime_indicator->size[0];
  b_nz = y->size[0];
  y->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_real_T(y, b_nz);
  y_data = y->data;
  for (i = 0; i < nz; i++) {
    y_data[i] =
        -o_logistic_gamma * (est->regime_indicator->data[i] - threshold_level);
  }
  b_nz = b->size[0];
  b->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_real_T(b, b_nz);
  pm_regdiff_data = b->data;
  for (i = 0; i < nz; i++) {
    pm_regdiff_data[i] = y_data[i];
  }
  b_exp(b);
  pm_regdiff_data = b->data;
  b_exp(y);
  y_data = y->data;
  b_nz = y->size[0];
  for (i = 0; i < b_nz; i++) {
    y_data[i]++;
  }
  if (b->size[0] != y->size[0]) {
    g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
  }
  nz = b->size[0];
  b_nz = est->regime_weights->size[0];
  est->regime_weights->size[0] = b->size[0];
  emxEnsureCapacity_real_T(est->regime_weights, b_nz);
  for (i = 0; i < nz; i++) {
    est->regime_weights->data[i] = pm_regdiff_data[i] / y_data[i];
  }
  nz = est->regime_indicator->size[0];
  b_nz = y->size[0];
  y->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_real_T(y, b_nz);
  y_data = y->data;
  for (i = 0; i < nz; i++) {
    y_data[i] = -o_logistic_gamma *
                (est->regime_indicator->data[i] - threshold_level_bayes);
  }
  b_nz = b->size[0];
  b->size[0] = est->regime_indicator->size[0];
  emxEnsureCapacity_real_T(b, b_nz);
  pm_regdiff_data = b->data;
  for (i = 0; i < nz; i++) {
    pm_regdiff_data[i] = y_data[i];
  }
  b_exp(b);
  pm_regdiff_data = b->data;
  b_exp(y);
  y_data = y->data;
  b_nz = y->size[0];
  for (i = 0; i < b_nz; i++) {
    y_data[i]++;
  }
  if (b->size[0] != y->size[0]) {
    g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
  }
  nz = b->size[0];
  b_nz = est->regime_weights_bayes->size[0];
  est->regime_weights_bayes->size[0] = b->size[0];
  emxEnsureCapacity_real_T(est->regime_weights_bayes, b_nz);
  for (i = 0; i < nz; i++) {
    est->regime_weights_bayes->data[i] = pm_regdiff_data[i] / y_data[i];
  }
  emxFree_real_T(&b);
  emxFree_real_T(&y);
  /*  Serial-correlation summaries */
  /* number of lagged previous-horizon disturbances used */
  est->avg_corrhmm = b_mean_omitnan(b_expl_temp.corrhmm);
  /* average absolute value of sample correlations of errors across variables
   * for each horizon */
  est->avg_corrmm = b_mean_omitnan(b_expl_temp.corrmm);
  /* average first-order serial correlation across all variables and horizons */
  p_mean = ((b_expl_temp.sc_orders[1] - 1.0) + 1.0) *
               (double)endogenous_variables->size[1] +
           1.0;
  if (p_mean > b_expl_temp.corr2mm->size[1]) {
    input_sizes_idx_1 = 0;
    b_nz = 0;
  } else {
    if (p_mean != (int)floor(p_mean)) {
      rtIntegerError(p_mean, &g_emlrtDCI);
    }
    if (((int)p_mean < 1) || ((int)p_mean > b_expl_temp.corr2mm->size[1])) {
      rtDynamicBoundsError((int)p_mean, 1, b_expl_temp.corr2mm->size[1],
                           &ff_emlrtBCI);
    }
    input_sizes_idx_1 = (int)p_mean - 1;
    if (b_expl_temp.corr2mm->size[1] < 1) {
      rtDynamicBoundsError(b_expl_temp.corr2mm->size[1], 1,
                           b_expl_temp.corr2mm->size[1], &gf_emlrtBCI);
    }
    b_nz = b_expl_temp.corr2mm->size[1];
  }
  b_input_sizes_idx_1 = b_expl_temp.corr2mm->size[0];
  nz = b_Bayes_irfs_g->size[0] * b_Bayes_irfs_g->size[1];
  b_Bayes_irfs_g->size[0] = b_expl_temp.corr2mm->size[0];
  b_nz -= input_sizes_idx_1;
  b_Bayes_irfs_g->size[1] = b_nz;
  emxEnsureCapacity_real_T(b_Bayes_irfs_g, nz);
  pm_regdiff_data = b_Bayes_irfs_g->data;
  for (i = 0; i < b_nz; i++) {
    for (h = 0; h < b_input_sizes_idx_1; h++) {
      pm_regdiff_data[h + b_Bayes_irfs_g->size[0] * i] =
          b_expl_temp.corr2mm->data[h + b_expl_temp.corr2mm->size[0] *
                                            (input_sizes_idx_1 + i)];
    }
  }
  est->avg_corr2mm = b_mean_omitnan(b_Bayes_irfs_g);
  emxFree_real_T(&b_Bayes_irfs_g);
  /* order-(L+1) serial correlation averaged over all variables and horizons
   * h>=L+1 (second order, h>=2, in the baseline) */
  b_nz = est->irfmm->size[0] * est->irfmm->size[1];
  est->irfmm->size[0] = b_expl_temp.irfmm->size[0];
  est->irfmm->size[1] = b_expl_temp.irfmm->size[1];
  emxEnsureCapacity_real_T(est->irfmm, b_nz);
  b_nz = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
  for (i = 0; i < b_nz; i++) {
    est->irfmm->data[i] = b_expl_temp.irfmm->data[i];
  }
  b_nz = est->irfdiffmm->size[0] * est->irfdiffmm->size[1];
  est->irfdiffmm->size[0] = b_expl_temp.irfdiffmm->size[0];
  est->irfdiffmm->size[1] = b_expl_temp.irfdiffmm->size[1];
  emxEnsureCapacity_real_T(est->irfdiffmm, b_nz);
  b_nz = b_expl_temp.irfdiffmm->size[0] * b_expl_temp.irfdiffmm->size[1];
  for (i = 0; i < b_nz; i++) {
    est->irfdiffmm->data[i] = b_expl_temp.irfdiffmm->data[i];
  }
  nz = b_expl_temp.thresholdmm->size[0];
  b_nz = est->thresholdmm->size[0] * est->thresholdmm->size[1];
  est->thresholdmm->size[0] = b_expl_temp.thresholdmm->size[0];
  est->thresholdmm->size[1] = 1;
  emxEnsureCapacity_real_T(est->thresholdmm, b_nz);
  for (i = 0; i < nz; i++) {
    est->thresholdmm->data[i] = b_expl_temp.thresholdmm->data[i];
  }
  nz = b_expl_temp.thresholdmm_all->size[0];
  b_nz = est->thresholdmm_all->size[0] * est->thresholdmm_all->size[1];
  est->thresholdmm_all->size[0] = b_expl_temp.thresholdmm_all->size[0];
  est->thresholdmm_all->size[1] = 1;
  emxEnsureCapacity_real_T(est->thresholdmm_all, b_nz);
  for (i = 0; i < nz; i++) {
    est->thresholdmm_all->data[i] = b_expl_temp.thresholdmm_all->data[i];
  }
  est->threshold_level_bayes = threshold_level_bayes;
  est->threshold_sd = threshold_sd;
  est->threshold_prctile = threshold_prctile;
  est->threshold_level_fixed = threshold_level;
  est->logistic_gamma_fixed = expl_temp.logistic_gamma;
  est->logistic_gamma_bayes = expl_temp.logistic_gamma;
  est->threshold_lower = threshold_lower;
  est->threshold_upper = threshold_upper;
  est->sigma_indicator = sigma_indicator;
  est->a0_beta = a0_beta;
  est->b0_beta = b0_beta;
  est->threshold_trim = expl_temp.threshold_trim;
  for (i = 0; i < 10; i++) {
    est->threshold_prior_space[i] = cv3[i];
  }
  p_mean = threshold_level * sigma_indicator;
  est->threshold_level_fixed_original = p_mean;
  est->threshold_sd_original = threshold_sd * sigma_indicator;
  if (expl_temp.estimate_threshold &&
      (b_expl_temp.threshold_grid.size[0] != 0)) {
    b_nz = b_expl_temp.threshold_grid_prob.size[0];
    est->threshold_grid_prob.size[0] = b_expl_temp.threshold_grid_prob.size[0];
    est->threshold_grid_prob.size[1] = 1;
    for (i = 0; i < b_nz; i++) {
      est->threshold_grid_prob.data[i] =
          b_expl_temp.threshold_grid_prob.data[i];
    }
  } else {
    est->threshold_grid_prob.size[0] = 0;
    est->threshold_grid_prob.size[1] = 0;
  }
  est->threshold_fallback = false;
  /* standardized */
  b_nz = est->corrmm->size[0] * est->corrmm->size[1];
  est->corrmm->size[0] = b_expl_temp.corrmm->size[0];
  est->corrmm->size[1] = b_expl_temp.corrmm->size[1];
  emxEnsureCapacity_real_T(est->corrmm, b_nz);
  b_nz = b_expl_temp.corrmm->size[0] * b_expl_temp.corrmm->size[1];
  for (i = 0; i < b_nz; i++) {
    est->corrmm->data[i] = b_expl_temp.corrmm->data[i];
  }
  b_nz = est->corr2mm->size[0] * est->corr2mm->size[1];
  est->corr2mm->size[0] = b_expl_temp.corr2mm->size[0];
  est->corr2mm->size[1] = b_expl_temp.corr2mm->size[1];
  emxEnsureCapacity_real_T(est->corr2mm, b_nz);
  b_nz = b_expl_temp.corr2mm->size[0] * b_expl_temp.corr2mm->size[1];
  for (i = 0; i < b_nz; i++) {
    est->corr2mm->data[i] = b_expl_temp.corr2mm->data[i];
  }
  b_nz = est->corrhmm->size[0] * est->corrhmm->size[1];
  est->corrhmm->size[0] = b_expl_temp.corrhmm->size[0];
  est->corrhmm->size[1] = b_expl_temp.corrhmm->size[1];
  emxEnsureCapacity_real_T(est->corrhmm, b_nz);
  b_nz = b_expl_temp.corrhmm->size[0] * b_expl_temp.corrhmm->size[1];
  for (i = 0; i < b_nz; i++) {
    est->corrhmm->data[i] = b_expl_temp.corrhmm->data[i];
  }
  est->sc_orders[0] = b_expl_temp.sc_orders[0];
  est->sc_orders[1] = b_expl_temp.sc_orders[1];
  est->sc_orders[2] = b_expl_temp.sc_orders[2];
  b_nz =
      est->endogenous_variables->size[0] * est->endogenous_variables->size[1];
  est->endogenous_variables->size[0] = endogenous_variables->size[0];
  est->endogenous_variables->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(est->endogenous_variables, b_nz);
  b_nz = endogenous_variables->size[0] * endogenous_variables->size[1];
  for (i = 0; i < b_nz; i++) {
    est->endogenous_variables->data[i] = endogenous_variables_data[i];
  }
  est->N = endogenous_variables->size[1];
  est->k = 1.0;
  est->T = endogenous_variables->size[0];
  est->h_max = expl_temp.h_max;
  est->c_level = expl_temp.c_level;
  est->norm_sign.size[0] = 1;
  est->norm_sign.data[0] = 1.0;
  est->estimate_threshold = expl_temp.estimate_threshold;
  est->smoothing = 1.0;
  est->sign_lag = expl_temp.sign_lag;
  emxFreeStruct_struct_T8(&expl_temp);
  est->accept = b_expl_temp.accept;
  emxFreeStruct_struct_T9(&b_expl_temp);
  est->opts.threshold_level.size[0] = 1;
  est->opts.threshold_level.size[1] = 1;
  est->opts.threshold_level.data[0] = p_mean;
  /* settings as used, in original units */
  est->opts.threshold_lower.size[0] = 1;
  est->opts.threshold_lower.size[1] = 1;
  est->opts.threshold_lower.data[0] = threshold_lower * sigma_indicator;
  est->opts.threshold_upper.size[0] = 1;
  est->opts.threshold_upper.size[1] = 1;
  est->opts.threshold_upper.data[0] = threshold_upper * sigma_indicator;
  /* Flat prior piled up at an end of its range: re-estimate with the
   * informative */
  /* prior (same seed and settings otherwise), keeping the flat-prior threshold
   */
  /* results in est.flat */
}

/* End of code generation (blp_regimes_estimate.c) */
