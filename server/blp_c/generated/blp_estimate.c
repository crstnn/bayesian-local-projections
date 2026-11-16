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
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "mean.h"
#include "moments_fcn.h"
#include "norminv.h"
#include "rng.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op(c_struct_T *in1, const struct_T *in2);

static void binary_expand_op_1(c_struct_T *in1, const struct_T *in2);

static void by_horizon(const emxArray_real_T *moments, double w, double h_max,
                       emxArray_real_T *pe, emxArray_real_T *sd,
                       emxArray_real_T *med, emxArray_real_T *lower,
                       emxArray_real_T *upper);

static void d_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void rtDimSizeGeqError(const int aDim2,
                              const rtEqualityCheckInfo *aInfo);

static void rtSizeEqNDCheck(const int *aDims1, const int *aDims2,
                            const rtEqualityCheckInfo *aInfo);

/* Function Definitions */
static void binary_expand_op(c_struct_T *in1, const struct_T *in2)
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

static void binary_expand_op_1(c_struct_T *in1, const struct_T *in2)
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
  static rtBoundsCheckInfo m_emlrtBCI = {
      367,         /* lineNo */
      "pe",        /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      367,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      367,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      368,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      368,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      369,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      370,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      371,         /* lineNo */
      "moments",   /* aName */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      363,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      363,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      365,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      367,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,          /* nDims */
      367,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,          /* nDims */
      368,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,          /* nDims */
      369,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      -1,          /* nDims */
      370,         /* lineNo */
      "by_horizon" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      -1,          /* nDims */
      371,         /* lineNo */
      "by_horizon" /* fName */
  };
  emxArray_int32_T *r1;
  emxArray_real_T *r;
  emxArray_real_T *rows;
  double dv[2];
  const double *moments_data;
  double *lower_data;
  double *med_data;
  double *pe_data;
  double *r3;
  double *rows_data;
  double *sd_data;
  double *upper_data;
  int iv[2];
  int iv1[2];
  int b_loop_ub;
  int h;
  int i;
  int i1;
  int loop_ub;
  int scalarLB;
  int *r4;
  moments_data = moments->data;
  /* BY_HORIZON  Rearrange moments_fcn rows (w per horizon) into (h_max+1) x w
   */
  /*    matrices of mean, std dev, median, lower and upper percentile, as the */
  /*    run script's "Store ... in same format as CLP" loops did. */
  if (!(h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(h_max + 1.0, &b_emlrtDCI);
  }
  if (h_max + 1.0 != (int)floor(h_max + 1.0)) {
    rtIntegerError(h_max + 1.0, &c_emlrtDCI);
  }
  i = (int)(h_max + 1.0);
  scalarLB = pe->size[0] * pe->size[1];
  pe->size[0] = (int)(h_max + 1.0);
  loop_ub = (int)w;
  pe->size[1] = (int)w;
  emxEnsureCapacity_real_T(pe, scalarLB);
  pe_data = pe->data;
  b_loop_ub = (int)(h_max + 1.0) * (int)w;
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    pe_data[i1] = 0.0;
  }
  scalarLB = sd->size[0] * sd->size[1];
  sd->size[0] = (int)(h_max + 1.0);
  sd->size[1] = (int)w;
  emxEnsureCapacity_real_T(sd, scalarLB);
  sd_data = sd->data;
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    sd_data[i1] = 0.0;
  }
  scalarLB = med->size[0] * med->size[1];
  med->size[0] = (int)(h_max + 1.0);
  med->size[1] = (int)w;
  emxEnsureCapacity_real_T(med, scalarLB);
  med_data = med->data;
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    med_data[i1] = 0.0;
  }
  scalarLB = lower->size[0] * lower->size[1];
  lower->size[0] = (int)(h_max + 1.0);
  lower->size[1] = (int)w;
  emxEnsureCapacity_real_T(lower, scalarLB);
  lower_data = lower->data;
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    lower_data[i1] = 0.0;
  }
  scalarLB = upper->size[0] * upper->size[1];
  upper->size[0] = (int)(h_max + 1.0);
  upper->size[1] = (int)w;
  emxEnsureCapacity_real_T(upper, scalarLB);
  upper_data = upper->data;
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    upper_data[i1] = 0.0;
  }
  if (h_max != h_max) {
    rtIntegerError(h_max, &d_emlrtDCI);
  }
  emxInit_real_T(&rows, 2);
  rows_data = rows->data;
  emxInit_real_T(&r, 2);
  emxInit_int32_T(&r1, 1);
  for (h = 0; h < i; h++) {
    double a_tmp;
    double b;
    int c_loop_ub;
    a_tmp = w * (double)h;
    b = a_tmp + w;
    if (b < a_tmp + 1.0) {
      rows->size[0] = 1;
      rows->size[1] = 0;
    } else {
      scalarLB = rows->size[0] * rows->size[1];
      rows->size[0] = 1;
      b_loop_ub = (int)(b - (a_tmp + 1.0));
      rows->size[1] = b_loop_ub + 1;
      emxEnsureCapacity_real_T(rows, scalarLB);
      rows_data = rows->data;
      scalarLB = ((b_loop_ub + 1) / 2) << 1;
      c_loop_ub = scalarLB - 2;
      for (i1 = 0; i1 <= c_loop_ub; i1 += 2) {
        __m128d r2;
        dv[0] = i1;
        dv[1] = i1 + 1;
        r2 = _mm_loadu_pd(&dv[0]);
        _mm_storeu_pd(&rows_data[i1], _mm_add_pd(_mm_set1_pd(a_tmp + 1.0), r2));
      }
      for (i1 = scalarLB; i1 <= b_loop_ub; i1++) {
        rows_data[i1] = (a_tmp + 1.0) + (double)i1;
      }
    }
    if ((h + 1 < 1) || (h + 1 > (int)(h_max + 1.0))) {
      rtDynamicBoundsError(h + 1, 1, (int)(h_max + 1.0), &m_emlrtBCI);
    }
    if (moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, moments->size[1], &n_emlrtBCI);
    }
    scalarLB = r->size[0] * r->size[1];
    r->size[0] = 1;
    c_loop_ub = rows->size[1];
    r->size[1] = rows->size[1];
    emxEnsureCapacity_real_T(r, scalarLB);
    r3 = r->data;
    for (i1 = 0; i1 < c_loop_ub; i1++) {
      if (rows_data[i1] != (int)floor(rows_data[i1])) {
        rtIntegerError(rows_data[i1], &e_emlrtDCI);
      }
      scalarLB = (int)rows_data[i1];
      if ((scalarLB < 1) || (scalarLB > moments->size[0])) {
        rtDynamicBoundsError(scalarLB, 1, moments->size[0], &o_emlrtBCI);
      }
      r3[i1] = moments_data[scalarLB - 1];
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &b_emlrtECI);
    for (i1 = 0; i1 < loop_ub; i1++) {
      pe_data[h + pe->size[0] * i1] = r3[i1];
    }
    if (moments->size[1] < 2) {
      rtDynamicBoundsError(2, 1, moments->size[1], &p_emlrtBCI);
    }
    scalarLB = r1->size[0];
    r1->size[0] = rows->size[1];
    emxEnsureCapacity_int32_T(r1, scalarLB);
    r4 = r1->data;
    for (i1 = 0; i1 < c_loop_ub; i1++) {
      scalarLB = (int)rows_data[i1];
      if ((scalarLB < 1) || (scalarLB > moments->size[0])) {
        rtDynamicBoundsError(scalarLB, 1, moments->size[0], &q_emlrtBCI);
      }
      r4[i1] = scalarLB;
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &c_emlrtECI);
    for (i1 = 0; i1 < loop_ub; i1++) {
      sd_data[h + sd->size[0] * i1] =
          moments_data[(r4[i1] + moments->size[0]) - 1];
    }
    if (moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, moments->size[1], &r_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &d_emlrtECI);
    for (i1 = 0; i1 < loop_ub; i1++) {
      med_data[h + med->size[0] * i1] =
          moments_data[(r4[i1] + moments->size[0] * 2) - 1];
    }
    if (moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, moments->size[1], &s_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &e_emlrtECI);
    for (i1 = 0; i1 < loop_ub; i1++) {
      lower_data[h + lower->size[0] * i1] =
          moments_data[(r4[i1] + moments->size[0] * 3) - 1];
    }
    if (moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, moments->size[1], &t_emlrtBCI);
    }
    iv[0] = 1;
    iv[1] = loop_ub;
    iv1[0] = 1;
    iv1[1] = rows->size[1];
    rtSubAssignSizeCheck(&iv[0], 2, &iv1[0], 2, &f_emlrtECI);
    for (i1 = 0; i1 < loop_ub; i1++) {
      upper_data[h + upper->size[0] * i1] =
          moments_data[(r4[i1] + moments->size[0] * 4) - 1];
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

static void rtSizeEqNDCheck(const int *aDims1, const int *aDims2,
                            const rtEqualityCheckInfo *aInfo)
{
  int i;
  char dims1Str[1024];
  char dims2Str[1024];
  for (i = 0; i < aInfo->nDims; i++) {
    if (aDims1[i] != aDims2[i]) {
      rtGenSizeString(aInfo->nDims, aDims1, dims1Str);
      rtGenSizeString(aInfo->nDims, aDims2, dims2Str);
      fprintf(stderr, "Sizes mismatch: %s ~= %s.", dims1Str, dims2Str);
      fprintf(stderr, "\n");
      rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
      fflush(stderr);
      abort();
    }
  }
}

void blp_estimate(const emxArray_real_T *endogenous_variables,
                  const emxArray_real_T *shock, const b_struct_T *opts,
                  c_struct_T *est)
{
  static rtBoundsCheckInfo ab_emlrtBCI = {
      284,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo bb_emlrtBCI = {
      289,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo cb_emlrtBCI = {
      289,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo db_emlrtBCI = {
      289,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo eb_emlrtBCI = {
      291,           /* lineNo */
      "irfdiffmm",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo fb_emlrtBCI = {
      291,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo gb_emlrtBCI = {
      291,                  /* lineNo */
      "normalize_factor_b", /* aName */
      "blp_estimate"        /* fName */
  };
  static rtBoundsCheckInfo hb_emlrtBCI = {
      297,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo ib_emlrtBCI = {
      297,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo jb_emlrtBCI = {
      299,           /* lineNo */
      "irfdiffmm",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo kb_emlrtBCI = {
      335,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo lb_emlrtBCI = {
      335,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      198,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo mb_emlrtBCI = {
      335,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      198,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo nb_emlrtBCI = {
      335,             /* lineNo */
      "irfmm_compare", /* aName */
      "blp_estimate"   /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      198,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo ob_emlrtBCI = {
      315,           /* lineNo */
      "corr2mm",     /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      202,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo pb_emlrtBCI = {
      315,           /* lineNo */
      "corr2mm",     /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      202,           /* lineNo */
      "norm_sign",   /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      202,           /* lineNo */
      "irfs",        /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      202,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      203,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      203,                /* lineNo */
      "normalize_factor", /* aName */
      "blp_estimate"      /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      203,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      204,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo x_emlrtBCI = {
      204,           /* lineNo */
      "ses",         /* aName */
      "blp_estimate" /* fName */
  };
  static rtBoundsCheckInfo y_emlrtBCI = {
      284,           /* lineNo */
      "irfmm",       /* aName */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      286,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      324,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
      324,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo e_emlrtDCI = {
      329,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo f_emlrtDCI = {
      329,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      331,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      2,             /* nDims */
      90,            /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      2,             /* nDims */
      91,            /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      2,             /* nDims */
      153,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      -1,            /* nDims */
      202,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      -1,            /* nDims */
      203,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      1,             /* nDims */
      210,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      2,             /* nDims */
      210,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      1,             /* nDims */
      211,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo j_emlrtECI = {
      2,             /* nDims */
      211,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo k_emlrtECI = {
      -1,            /* nDims */
      289,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo l_emlrtECI = {
      -1,            /* nDims */
      291,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo m_emlrtECI = {
      -1,            /* nDims */
      297,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo n_emlrtECI = {
      -1,            /* nDims */
      299,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo o_emlrtECI = {
      -1,            /* nDims */
      335,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtEqualityCheckInfo p_emlrtECI = {
      -1,            /* nDims */
      335,           /* lineNo */
      "blp_estimate" /* fName */
  };
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      13,              /* lineNo */
      "toLogicalCheck" /* fName */
  };
  __m128d r4;
  d_struct_T expl_temp;
  emxArray_boolean_T *r;
  emxArray_boolean_T *r2;
  emxArray_real_T *a__1;
  emxArray_real_T *a__4;
  emxArray_real_T *b;
  emxArray_real_T *b_b;
  emxArray_real_T *irfmm_compare;
  emxArray_real_T *posterior_moments_compare;
  emxArray_real_T *r5;
  emxArray_real_T *sc_lower;
  emxArray_real_T *sc_pe;
  emxArray_real_T *sc_sd;
  emxArray_real_T *sc_upper;
  emxArray_real_T *shock_series;
  struct_T b_expl_temp;
  double dv[2];
  double normalize_factor_b_data[2];
  double normalize_factor_data[2];
  const double *shock_data;
  double c_expl_temp;
  double c_level;
  double copts_gamma_lr;
  double copts_peak;
  double normalize_factor;
  double smoothing;
  double *irfmm_compare_data;
  double *sc_pe_data;
  double *sc_sd_data;
  double *shock_series_data;
  int b_shock[2];
  int N;
  int b_i;
  int b_input_sizes_idx_1;
  int b_loop_ub;
  int b_sizes_idx_1;
  int c_i;
  int copts_base;
  int d_i;
  int i;
  int j;
  int k;
  int l;
  int loop_ub;
  bool empty_non_axis_sizes;
  bool *r1;
  bool *r3;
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
  /*                            an omitted field takes the default below (the */
  /*                            values of BLP_Gibbs_linear_NZ_run.m). */
  /*  */
  /*    Settings (opts fields) and defaults -- see BLP_Gibbs_linear_NZ_run.m for
   */
  /*    what each one does */
  /*      Data:      controls 0, block_exogenous_controls 0, dummies1 / dummies2
   */
  /*                 zeros(T,1), sign_asymmetry false, monthly 0, proxy_first 1
   */
  /*      Global:    iv 0, p 4, h_max 20 (60 if monthly), normalize 0, c_level
   * 0.68 */
  /*                 (0.99 if prior_only), ld 0, ps 0, trend 1, prior_only 0 */
  /*      Serial correlation: neweywest 1, ac 1, scc_origin 'same', */
  /*                 control_truncation 1, leads 1 */
  /*      Priors:    minnesota_lr 0, lambda_irf 30, smoothing 1, lambda_smooth
   * 8, */
  /*                 gamma_lr 0.99 / peak 6 / base 12 (monthly: 0.999 / 18 /
   * 20), */
  /*                 minnesota_lags 0, lambda_lags 1, minnesota_variance 1, */
  /*                 lambda_var 50, horizon_expand 0, minnesota_controls 1, */
  /*                 lambda_controls 1/3, mean_decay 0.75, prior_iv 1, */
  /*                 iv_prior_mean 1, iv_prior_var 0.25, impact_prior 1, */
  /*                 lambda_impact 0.5, lambda_impact_others 15, sign_lag -1, */
  /*                 sign_restrictions [] (legacy restrictions in GEN_BETA.m) */
  /*      Sampler:   N0 500 burn-in, MM 1500 retained draws, seed (if given, */
  /*                 rng(seed) first), verbose true, show_progress true, */
  /*                 print_every 500 */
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
  /*      sc_pe, sc_sd, sc_lower, sc_upper     1st-order serial correlation of
   */
  /*      sc2_pe, sc2_lower, sc2_upper         residuals (95%), 2nd order and */
  /*      sc5_pe, sc5_sd, sc5_lower, sc5_upper 5th order, (h_max+1) x N */
  /*      Bayes_irfs_compare, Bayes_ses_compare, Bayes_irfs_lower_compare, */
  /*      Bayes_irfs_upper_compare             with l > 1: first side minus the
   */
  /*                                           others, (h_max+1) x ((l-1)*N); */
  /*                                           empty otherwise */
  /*      irfmm, irfdiffmm                     the IRF draws after normalization
   */
  /*      N, k, l, h_max, c_level, norm_sign, iv, prior_only, smoothing */
  /*                                           settings the plots/report need */
  emxInit_real_T(&shock_series, 2);
  loop_ub = shock->size[0];
  b_loop_ub = shock_series->size[0] * shock_series->size[1];
  shock_series->size[0] = shock->size[0];
  shock_series->size[1] = 1;
  emxEnsureCapacity_real_T(shock_series, b_loop_ub);
  shock_series_data = shock_series->data;
  for (i = 0; i < loop_ub; i++) {
    shock_series_data[i] = shock_data[i];
  }
  /* the shock/instrument series used below (split by sign under sign_asymmetry)
   */
  /* MATLAB Coder (no effect in MATLAB) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  rng(opts->seed);
  /* fix seed for replicability */
  /*  DATA */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  emxInitStruct_struct_T2(&expl_temp);
  expl_temp.norm_sign.size[0] = 1;
  expl_temp.norm_sign.data[0] = 1.0;
  /* 1 normalizes as a contractionary monetary policy shock */
  emxInit_boolean_T(&r, 2);
  b_loop_ub = r->size[0] * r->size[1];
  r->size[0] = shock->size[0];
  r->size[1] = 1;
  emxEnsureCapacity_boolean_T(r, b_loop_ub);
  r1 = r->data;
  for (i = 0; i < loop_ub; i++) {
    r1[i] = (shock_data[i] > 0.0);
  }
  b_shock[0] = shock->size[0];
  b_shock[1] = 1;
  if (shock->size[0] != r->size[0]) {
    rtSizeEqNDCheck(&b_shock[0], &r->size[0], &b_emlrtECI);
  }
  emxInit_boolean_T(&r2, 2);
  b_loop_ub = r2->size[0] * r2->size[1];
  r2->size[0] = shock->size[0];
  r2->size[1] = 1;
  emxEnsureCapacity_boolean_T(r2, b_loop_ub);
  r3 = r2->data;
  for (i = 0; i < loop_ub; i++) {
    r3[i] = (shock_data[i] < 0.0);
  }
  b_shock[0] = shock->size[0];
  b_shock[1] = 1;
  if (shock->size[0] != r2->size[0]) {
    rtSizeEqNDCheck(&b_shock[0], &r2->size[0], &c_emlrtECI);
  }
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  emxInitStruct_struct_T3(&b_expl_temp);
  if (opts->sign_asymmetry) {
    signed char input_sizes_idx_1;
    signed char sizes_idx_1;
    expl_temp.norm_sign.size[0] = 2;
    dv[0] = 0.0;
    dv[1] = 1.0;
    r4 = _mm_loadu_pd(&dv[0]);
    _mm_storeu_pd(
        &expl_temp.norm_sign.data[0],
        _mm_add_pd(_mm_mul_pd(_mm_set1_pd(-2.0), r4), _mm_set1_pd(1.0)));
    /* multiplies second shock by -1 to normalize as an expansionary shock */
    b_loop_ub = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
    b_expl_temp.irfmm->size[0] = shock->size[0];
    b_expl_temp.irfmm->size[1] = 1;
    emxEnsureCapacity_real_T(b_expl_temp.irfmm, b_loop_ub);
    b_loop_ub = b_expl_temp.irfdiffmm->size[0] * b_expl_temp.irfdiffmm->size[1];
    b_expl_temp.irfdiffmm->size[0] = shock->size[0];
    b_expl_temp.irfdiffmm->size[1] = 1;
    emxEnsureCapacity_real_T(b_expl_temp.irfdiffmm, b_loop_ub);
    for (i = 0; i < loop_ub; i++) {
      b_expl_temp.irfmm->data[i] = shock_data[i] * (double)r1[i];
      b_expl_temp.irfdiffmm->data[i] = -(shock_data[i] * (double)r3[i]);
    }
    if (b_expl_temp.irfmm->size[0] != 0) {
      loop_ub = shock->size[0];
    } else if (b_expl_temp.irfdiffmm->size[0] != 0) {
      loop_ub = shock->size[0];
    } else {
      loop_ub = 0;
    }
    if ((b_expl_temp.irfmm->size[0] != loop_ub) &&
        (b_expl_temp.irfmm->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((b_expl_temp.irfdiffmm->size[0] != loop_ub) &&
        (b_expl_temp.irfdiffmm->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (loop_ub == 0);
    if (empty_non_axis_sizes || (b_expl_temp.irfmm->size[0] != 0)) {
      input_sizes_idx_1 = 1;
    } else {
      input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes || (b_expl_temp.irfdiffmm->size[0] != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    b_loop_ub = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = loop_ub;
    shock_series->size[1] = input_sizes_idx_1 + sizes_idx_1;
    emxEnsureCapacity_real_T(shock_series, b_loop_ub);
    shock_series_data = shock_series->data;
    b_loop_ub = input_sizes_idx_1;
    for (i = 0; i < b_loop_ub; i++) {
      for (b_i = 0; b_i < loop_ub; b_i++) {
        shock_series_data[b_i] = b_expl_temp.irfmm->data[b_i];
      }
    }
    b_loop_ub = sizes_idx_1;
    for (i = 0; i < b_loop_ub; i++) {
      for (b_i = 0; b_i < loop_ub; b_i++) {
        shock_series_data[b_i + shock_series->size[0] * input_sizes_idx_1] =
            b_expl_temp.irfdiffmm->data[b_i];
      }
    }
  }
  emxFree_boolean_T(&r2);
  emxFree_boolean_T(&r);
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  N = endogenous_variables->size[1];
  /* number of endogenous variables */
  k = shock_series->size[1];
  /* number of shocks series */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (rtIsNaN(opts->iv)) {
    d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (opts->iv != 0.0) {
    if (rtIsNaN(opts->proxy_first)) {
      d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (!(opts->proxy_first != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if (opts->iv != 0.0) {
    if (opts->sign_asymmetry) {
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
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (rtIsNaN(opts->normalize)) {
    d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (opts->normalize != 0.0) {
    if (rtIsNaN(opts->proxy_first)) {
      d_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (!(opts->proxy_first != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if ((opts->ps == 1.0) && ((opts->ld != 1.0) || (opts->iv != 0.0))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (opts->prior_only) {
    c_level = 0.99;
  } else {
    c_level = 0.68;
  }
  /*  AUTOCORRELATION CORRECTION */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (opts->leads == -1.0) {
    emxInit_real_T(&a__1, 2);
    ARp_fcn(shock_series, opts->p, a__1, b_expl_temp.irfmm);
    emxFree_real_T(&a__1);
    if (b_expl_temp.irfmm->size[1] > 2) {
      rtDimSizeGeqError(b_expl_temp.irfmm->size[1], &d_emlrtECI);
    }
    b_loop_ub = shock_series->size[0] * shock_series->size[1];
    shock_series->size[0] = b_expl_temp.irfmm->size[0];
    shock_series->size[1] = b_expl_temp.irfmm->size[1];
    emxEnsureCapacity_real_T(shock_series, b_loop_ub);
    shock_series_data = shock_series->data;
    b_loop_ub = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
    for (i = 0; i < b_loop_ub; i++) {
      shock_series_data[i] = b_expl_temp.irfmm->data[i];
    }
  }
  /*  INFORMATIVE PRIORS FOR BLP ANALYSIS */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  smoothing = opts->smoothing;
  if (opts->monthly) {
    copts_gamma_lr = 0.999;
    /* GETOPT  Return opts.(field) if present, else default. */
    /*  */
    /* Small shared option-parsing helper used throughout both codebases (the */
    /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and
     */
    /* the replication driver/wrapper BLP_replication_run.m/ */
    /* run_one_replication_case.m) to read a case_opts/opts field with a */
    /* fallback default. Lives here in _func/ (on the path via each top-level */
    /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
    /* addpath for the driver and its wrapper) rather than duplicated as a */
    /* local function in multiple files, so there is exactly one copy to */
    /* maintain. */
    copts_peak = opts->peak;
    copts_base = 20;
  } else {
    copts_gamma_lr = 0.99;
    /* GETOPT  Return opts.(field) if present, else default. */
    /*  */
    /* Small shared option-parsing helper used throughout both codebases (the */
    /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and
     */
    /* the replication driver/wrapper BLP_replication_run.m/ */
    /* run_one_replication_case.m) to read a case_opts/opts field with a */
    /* fallback default. Lives here in _func/ (on the path via each top-level */
    /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
    /* addpath for the driver and its wrapper) rather than duplicated as a */
    /* local function in multiple files, so there is exactly one copy to */
    /* maintain. */
    copts_peak = opts->peak;
    copts_base = 12;
  }
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Internal/derived settings */
  /*  Classical LP using OLS or IV */
  CLP_fcn(endogenous_variables, opts->block_exogenous_controls, shock_series, l,
          opts->dummies1, opts->dummies2, expl_temp.norm_sign.data,
          expl_temp.norm_sign.size[0], opts->iv, opts->h_max, opts->p, opts->ld,
          opts->leads, opts->ps, opts->trend, est->irfs, est->ses,
          b_expl_temp.irfmm, b_expl_temp.irfdiffmm);
  emxInit_real_T(&b, 1);
  if (opts->normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on OCR */
    for (i = 0; i < l; i++) {
      if (est->irfs->size[0] < 1) {
        rtDynamicBoundsError(1, 1, est->irfs->size[0], &m_emlrtBCI);
      }
      if (i + 1 > est->irfs->size[1]) {
        rtDynamicBoundsError(i + 1, 1, est->irfs->size[1], &n_emlrtBCI);
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(i + 1, 1, l, &o_emlrtBCI);
      }
      normalize_factor_data[i] = est->irfs->data[est->irfs->size[0] * i];
    }
    for (i = 0; i < N; i++) {
      for (c_i = 0; c_i < l; c_i++) {
        j = (i * l + c_i) + 1;
        if (j > est->irfs->size[1]) {
          rtDynamicBoundsError(j, 1, est->irfs->size[1], &p_emlrtBCI);
        }
        if (c_i + 1 > expl_temp.norm_sign.size[0]) {
          rtDynamicBoundsError(c_i + 1, 1, expl_temp.norm_sign.size[0],
                               &q_emlrtBCI);
        }
        if (j > est->irfs->size[1]) {
          rtDynamicBoundsError(j, 1, est->irfs->size[1], &r_emlrtBCI);
        }
        loop_ub = est->irfs->size[0];
        b_loop_ub = b->size[0];
        b->size[0] = est->irfs->size[0];
        emxEnsureCapacity_real_T(b, b_loop_ub);
        shock_series_data = b->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          shock_series_data[b_i] =
              est->irfs->data[b_i + est->irfs->size[0] * (j - 1)];
        }
        c_expl_temp = expl_temp.norm_sign.data[c_i];
        if (c_i + 1 > l) {
          rtDynamicBoundsError(c_i + 1, 1, l, &s_emlrtBCI);
        }
        normalize_factor = normalize_factor_data[c_i];
        b_loop_ub = (b->size[0] / 2) << 1;
        b_sizes_idx_1 = b_loop_ub - 2;
        for (b_i = 0; b_i <= b_sizes_idx_1; b_i += 2) {
          _mm_storeu_pd(
              &shock_series_data[b_i],
              _mm_div_pd(_mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                    _mm_loadu_pd(&shock_series_data[b_i])),
                         _mm_set1_pd(normalize_factor)));
        }
        for (b_i = b_loop_ub; b_i < loop_ub; b_i++) {
          shock_series_data[b_i] =
              c_expl_temp * shock_series_data[b_i] / normalize_factor;
        }
        rtSubAssignSizeCheck(&est->irfs->size[0], 1, &b->size[0], 1,
                             &e_emlrtECI);
        for (b_i = 0; b_i < loop_ub; b_i++) {
          est->irfs->data[b_i + est->irfs->size[0] * (j - 1)] =
              shock_series_data[b_i];
        }
        if (j > est->ses->size[1]) {
          rtDynamicBoundsError(j, 1, est->ses->size[1], &t_emlrtBCI);
        }
        if (c_i + 1 > l) {
          rtDynamicBoundsError(c_i + 1, 1, l, &u_emlrtBCI);
        }
        c_expl_temp = fabs(normalize_factor_data[c_i]);
        if (j > est->ses->size[1]) {
          rtDynamicBoundsError(j, 1, est->ses->size[1], &v_emlrtBCI);
        }
        b_input_sizes_idx_1 = est->ses->size[0];
        b_loop_ub = b->size[0];
        b->size[0] = est->ses->size[0];
        emxEnsureCapacity_real_T(b, b_loop_ub);
        shock_series_data = b->data;
        b_loop_ub = (est->ses->size[0] / 2) << 1;
        loop_ub = b_loop_ub - 2;
        for (b_i = 0; b_i <= loop_ub; b_i += 2) {
          r4 = _mm_loadu_pd(&est->ses->data[b_i + est->ses->size[0] * (j - 1)]);
          _mm_storeu_pd(&shock_series_data[b_i],
                        _mm_div_pd(r4, _mm_set1_pd(c_expl_temp)));
        }
        for (b_i = b_loop_ub; b_i < b_input_sizes_idx_1; b_i++) {
          shock_series_data[b_i] =
              est->ses->data[b_i + est->ses->size[0] * (j - 1)] / c_expl_temp;
        }
        rtSubAssignSizeCheck(&est->ses->size[0], 1, &b->size[0], 1,
                             &f_emlrtECI);
        for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
          est->ses->data[b_i + est->ses->size[0] * (j - 1)] =
              shock_series_data[b_i];
        }
        if (est->ses->size[0] < 1) {
          rtDynamicBoundsError(1, 1, est->ses->size[0], &w_emlrtBCI);
        }
        if (c_i + 1 > est->ses->size[1]) {
          rtDynamicBoundsError(c_i + 1, 1, est->ses->size[1], &x_emlrtBCI);
        }
        est->ses->data[est->ses->size[0] * c_i] = 0.0;
      }
    }
  }
  /* Construct confidence bands */
  c_expl_temp = norminv(1.0 - (1.0 - c_level) / 2.0);
  b_loop_ub = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
  b_expl_temp.irfmm->size[0] = est->ses->size[0];
  b_expl_temp.irfmm->size[1] = est->ses->size[1];
  emxEnsureCapacity_real_T(b_expl_temp.irfmm, b_loop_ub);
  b_loop_ub = est->ses->size[0] * est->ses->size[1];
  loop_ub = (b_loop_ub / 2) << 1;
  b_sizes_idx_1 = loop_ub - 2;
  for (b_i = 0; b_i <= b_sizes_idx_1; b_i += 2) {
    r4 = _mm_loadu_pd(&est->ses->data[b_i]);
    _mm_storeu_pd(&b_expl_temp.irfmm->data[b_i],
                  _mm_mul_pd(_mm_set1_pd(c_expl_temp), r4));
  }
  for (b_i = loop_ub; b_i < b_loop_ub; b_i++) {
    b_expl_temp.irfmm->data[b_i] = c_expl_temp * est->ses->data[b_i];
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
    b_loop_ub = est->irfs_lower->size[0] * est->irfs_lower->size[1];
    est->irfs_lower->size[0] = est->irfs->size[0];
    est->irfs_lower->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_lower, b_loop_ub);
    b_loop_ub = est->irfs->size[0] * est->irfs->size[1];
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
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
    b_loop_ub = est->irfs_upper->size[0] * est->irfs_upper->size[1];
    est->irfs_upper->size[0] = est->irfs->size[0];
    est->irfs_upper->size[1] = est->irfs->size[1];
    emxEnsureCapacity_real_T(est->irfs_upper, b_loop_ub);
    b_loop_ub = est->irfs->size[0] * est->irfs->size[1];
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
      est->irfs_upper->data[b_i] =
          est->irfs->data[b_i] + b_expl_temp.irfmm->data[b_i];
    }
  } else {
    binary_expand_op(est, &b_expl_temp);
  }
  /*  Bayesian LP using Gibbs -- via BLP_gibbs_linear_core.m */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  expl_temp.print_every = opts->print_every;
  expl_temp.MM = opts->MM;
  expl_temp.N0 = opts->N0;
  expl_temp.prior_only = opts->prior_only;
  b_loop_ub = opts->sign_restrictions.size[0];
  expl_temp.sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (b_loop_ub - 1 >= 0) {
    memcpy(&expl_temp.sign_restrictions.data[0],
           &opts->sign_restrictions.data[0],
           (unsigned int)b_loop_ub * sizeof(double));
  }
  expl_temp.sign_lag = opts->sign_lag;
  expl_temp.impact_prior = opts->impact_prior;
  expl_temp.proxy_first = opts->proxy_first;
  expl_temp.prior_iv = opts->prior_iv;
  expl_temp.base = copts_base;
  expl_temp.peak = copts_peak;
  expl_temp.gamma_lr = copts_gamma_lr;
  expl_temp.smoothing = opts->smoothing;
  expl_temp.leads = opts->leads;
  expl_temp.scc_origin[0] = 's';
  expl_temp.scc_origin[1] = 'a';
  expl_temp.scc_origin[2] = 'm';
  expl_temp.scc_origin[3] = 'e';
  expl_temp.trend = opts->trend;
  expl_temp.ps = opts->ps;
  expl_temp.ld = opts->ld;
  expl_temp.c_level = c_level;
  expl_temp.iv = opts->iv;
  expl_temp.h_max = opts->h_max;
  expl_temp.p = opts->p;
  loop_ub = opts->dummies2->size[0];
  b_loop_ub = expl_temp.dummies2->size[0];
  expl_temp.dummies2->size[0] = opts->dummies2->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies2, b_loop_ub);
  for (b_i = 0; b_i < loop_ub; b_i++) {
    expl_temp.dummies2->data[b_i] = 0.0;
  }
  loop_ub = opts->dummies1->size[0];
  b_loop_ub = expl_temp.dummies1->size[0];
  expl_temp.dummies1->size[0] = opts->dummies1->size[0];
  emxEnsureCapacity_real_T(expl_temp.dummies1, b_loop_ub);
  for (b_i = 0; b_i < loop_ub; b_i++) {
    expl_temp.dummies1->data[b_i] = opts->dummies1->data[b_i];
  }
  b_loop_ub = expl_temp.block_exogenous_controls->size[0] *
              expl_temp.block_exogenous_controls->size[1];
  expl_temp.block_exogenous_controls->size[0] =
      opts->block_exogenous_controls->size[0];
  expl_temp.block_exogenous_controls->size[1] =
      opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(expl_temp.block_exogenous_controls, b_loop_ub);
  b_loop_ub = opts->block_exogenous_controls->size[0] *
              opts->block_exogenous_controls->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    expl_temp.block_exogenous_controls->data[b_i] =
        opts->block_exogenous_controls->data[b_i];
  }
  copts_gamma_lr = l;
  expl_temp.l = l;
  BLP_gibbs_linear_core(endogenous_variables, shock_series, &expl_temp,
                        &b_expl_temp);
  emxFree_real_T(&shock_series);
  if (opts->normalize == 1.0) {
    /* rescale irfs to be for unit shock in terms of impact on OCR */
    for (i = 0; i < l; i++) {
      if (i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfmm->size[1], &y_emlrtBCI);
      }
      loop_ub = b_expl_temp.irfmm->size[0];
      b_loop_ub = b->size[0];
      b->size[0] = b_expl_temp.irfmm->size[0];
      emxEnsureCapacity_real_T(b, b_loop_ub);
      shock_series_data = b->data;
      for (b_i = 0; b_i < loop_ub; b_i++) {
        shock_series_data[b_i] =
            b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] * i];
      }
      if (i + 1 > l) {
        rtDynamicBoundsError(i + 1, 1, l, &ab_emlrtBCI);
      }
      normalize_factor_b_data[i] = mean(b);
      /* normalize with posterior mean to get identical results to OLS given
       * diffuse/improper priors */
    }
    b_sizes_idx_1 = (int)(opts->h_max + 1.0);
    if (opts->h_max != opts->h_max) {
      rtIntegerError(opts->h_max, &b_emlrtDCI);
    }
    for (i = 0; i < b_sizes_idx_1; i++) {
      for (c_i = 0; c_i < N; c_i++) {
        for (d_i = 0; d_i < l; d_i++) {
          j = ((i * N + c_i) * l + d_i) + 1;
          empty_non_axis_sizes = ((j < 1) || (j > b_expl_temp.irfmm->size[1]));
          if (empty_non_axis_sizes) {
            rtDynamicBoundsError(j, 1, b_expl_temp.irfmm->size[1],
                                 &bb_emlrtBCI);
          }
          if (d_i + 1 > expl_temp.norm_sign.size[0]) {
            rtDynamicBoundsError(d_i + 1, 1, expl_temp.norm_sign.size[0],
                                 &cb_emlrtBCI);
          }
          b_input_sizes_idx_1 = b_expl_temp.irfmm->size[0];
          b_loop_ub = b->size[0];
          b->size[0] = b_expl_temp.irfmm->size[0];
          emxEnsureCapacity_real_T(b, b_loop_ub);
          shock_series_data = b->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            shock_series_data[b_i] =
                b_expl_temp.irfmm
                    ->data[b_i + b_expl_temp.irfmm->size[0] * (j - 1)];
          }
          c_expl_temp = expl_temp.norm_sign.data[d_i];
          if (d_i + 1 > l) {
            rtDynamicBoundsError(d_i + 1, 1, l, &db_emlrtBCI);
          }
          normalize_factor = normalize_factor_b_data[d_i];
          b_loop_ub = (b->size[0] / 2) << 1;
          loop_ub = b_loop_ub - 2;
          for (b_i = 0; b_i <= loop_ub; b_i += 2) {
            _mm_storeu_pd(
                &shock_series_data[b_i],
                _mm_div_pd(_mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                      _mm_loadu_pd(&shock_series_data[b_i])),
                           _mm_set1_pd(normalize_factor)));
          }
          for (b_i = b_loop_ub; b_i < b_input_sizes_idx_1; b_i++) {
            shock_series_data[b_i] =
                c_expl_temp * shock_series_data[b_i] / normalize_factor;
          }
          rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1, &b->size[0], 1,
                               &k_emlrtECI);
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            b_expl_temp.irfmm
                ->data[b_i + b_expl_temp.irfmm->size[0] * (j - 1)] =
                shock_series_data[b_i];
          }
          if (smoothing == 1.0) {
            empty_non_axis_sizes =
                ((j < 1) || (j > b_expl_temp.irfdiffmm->size[1]));
            if (empty_non_axis_sizes) {
              rtDynamicBoundsError(j, 1, b_expl_temp.irfdiffmm->size[1],
                                   &eb_emlrtBCI);
            }
            if (d_i + 1 > expl_temp.norm_sign.size[0]) {
              rtDynamicBoundsError(d_i + 1, 1, expl_temp.norm_sign.size[0],
                                   &fb_emlrtBCI);
            }
            b_input_sizes_idx_1 = b_expl_temp.irfdiffmm->size[0];
            b_loop_ub = b->size[0];
            b->size[0] = b_expl_temp.irfdiffmm->size[0];
            emxEnsureCapacity_real_T(b, b_loop_ub);
            shock_series_data = b->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              shock_series_data[b_i] =
                  b_expl_temp.irfdiffmm
                      ->data[b_i + b_expl_temp.irfdiffmm->size[0] * (j - 1)];
            }
            c_expl_temp = expl_temp.norm_sign.data[d_i];
            if (d_i + 1 > l) {
              rtDynamicBoundsError(d_i + 1, 1, l, &gb_emlrtBCI);
            }
            b_loop_ub = (b->size[0] / 2) << 1;
            loop_ub = b_loop_ub - 2;
            for (b_i = 0; b_i <= loop_ub; b_i += 2) {
              _mm_storeu_pd(
                  &shock_series_data[b_i],
                  _mm_div_pd(_mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                        _mm_loadu_pd(&shock_series_data[b_i])),
                             _mm_set1_pd(normalize_factor)));
            }
            for (b_i = b_loop_ub; b_i < b_input_sizes_idx_1; b_i++) {
              shock_series_data[b_i] =
                  c_expl_temp * shock_series_data[b_i] / normalize_factor;
            }
            rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                                 &b->size[0], 1, &l_emlrtECI);
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              b_expl_temp.irfdiffmm
                  ->data[b_i + b_expl_temp.irfdiffmm->size[0] * (j - 1)] =
                  shock_series_data[b_i];
            }
          }
        }
      }
    }
    for (i = 0; i < l; i++) {
      if (i + 1 > b_expl_temp.irfmm->size[1]) {
        rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfmm->size[1],
                             &hb_emlrtBCI);
      }
      if (i + 1 > expl_temp.norm_sign.size[0]) {
        rtDynamicBoundsError(i + 1, 1, expl_temp.norm_sign.size[0],
                             &ib_emlrtBCI);
      }
      b_loop_ub = b_expl_temp.irfmm->size[0];
      rtSubAssignSizeCheck(&b_expl_temp.irfmm->size[0], 1,
                           &b_expl_temp.irfmm->size[0], 1, &m_emlrtECI);
      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        b_expl_temp.irfmm->data[b_i + b_expl_temp.irfmm->size[0] * i] =
            expl_temp.norm_sign.data[i];
      }
      if (smoothing == 1.0) {
        if (i + 1 > b_expl_temp.irfdiffmm->size[1]) {
          rtDynamicBoundsError(i + 1, 1, b_expl_temp.irfdiffmm->size[1],
                               &jb_emlrtBCI);
        }
        b_loop_ub = b_expl_temp.irfdiffmm->size[0];
        rtSubAssignSizeCheck(&b_expl_temp.irfdiffmm->size[0], 1,
                             &b_expl_temp.irfmm->size[0], 1, &n_emlrtECI);
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          b_expl_temp.irfdiffmm
              ->data[b_i + b_expl_temp.irfdiffmm->size[0] * i] =
              expl_temp.norm_sign.data[i];
        }
      }
    }
  }
  emxInit_real_T(&irfmm_compare, 2);
  if (opts->smoothing == 1.0) {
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
      b_input_sizes_idx_1 = b_expl_temp.irfmm->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }
    if (b_empty_non_axis_sizes || ((b_expl_temp.irfdiffmm->size[0] != 0) &&
                                   (b_expl_temp.irfdiffmm->size[1] != 0))) {
      b_sizes_idx_1 = b_expl_temp.irfdiffmm->size[1];
    } else {
      b_sizes_idx_1 = 0;
    }
    b_loop_ub = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = loop_ub;
    irfmm_compare->size[1] = b_input_sizes_idx_1 + b_sizes_idx_1;
    emxEnsureCapacity_real_T(irfmm_compare, b_loop_ub);
    irfmm_compare_data = irfmm_compare->data;
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      for (i = 0; i < loop_ub; i++) {
        irfmm_compare_data[i + irfmm_compare->size[0] * b_i] =
            b_expl_temp.irfmm->data[i + loop_ub * b_i];
      }
    }
    for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
      for (i = 0; i < loop_ub; i++) {
        irfmm_compare_data[i + irfmm_compare->size[0] *
                                   (b_i + b_input_sizes_idx_1)] =
            b_expl_temp.irfdiffmm->data[i + loop_ub * b_i];
      }
    }
    moments_fcn(irfmm_compare, c_level, est->posterior_moments);
  } else {
    moments_fcn(b_expl_temp.irfmm, c_level, est->posterior_moments);
  }
  /* Store BLP results in same format as CLP */
  by_horizon(est->posterior_moments, l * endogenous_variables->size[1],
             opts->h_max, est->Bayes_irfs, est->Bayes_ses,
             est->Bayes_irfs_median, est->Bayes_irfs_lower,
             est->Bayes_irfs_upper);
  emxInit_real_T(&r5, 2);
  b_mean(b_expl_temp.corrhmm, r5);
  est->avg_corrhmm = c_mean(r5);
  /* average absolute value of sample correlations of errors across variables
   * for each horizon */
  b_mean(b_expl_temp.corrmm, r5);
  est->avg_corrmm = c_mean(r5);
  /* average first-order serial correlation across all variables and horizon */
  b_loop_ub = (endogenous_variables->size[1] << 1) + 1;
  if (b_loop_ub > b_expl_temp.corr2mm->size[1]) {
    b_sizes_idx_1 = 0;
    b_loop_ub = 0;
  } else {
    if (b_loop_ub > b_expl_temp.corr2mm->size[1]) {
      rtDynamicBoundsError(b_loop_ub, 1, b_expl_temp.corr2mm->size[1],
                           &ob_emlrtBCI);
    }
    b_sizes_idx_1 = b_loop_ub - 1;
    if (b_expl_temp.corr2mm->size[1] < 1) {
      rtDynamicBoundsError(b_expl_temp.corr2mm->size[1], 1,
                           b_expl_temp.corr2mm->size[1], &pb_emlrtBCI);
    }
    b_loop_ub = b_expl_temp.corr2mm->size[1];
  }
  b_input_sizes_idx_1 = b_expl_temp.corr2mm->size[0];
  loop_ub = irfmm_compare->size[0] * irfmm_compare->size[1];
  irfmm_compare->size[0] = b_expl_temp.corr2mm->size[0];
  b_loop_ub -= b_sizes_idx_1;
  irfmm_compare->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(irfmm_compare, loop_ub);
  irfmm_compare_data = irfmm_compare->data;
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      irfmm_compare_data[i + irfmm_compare->size[0] * b_i] =
          b_expl_temp.corr2mm
              ->data[i + b_expl_temp.corr2mm->size[0] * (b_sizes_idx_1 + b_i)];
    }
  }
  b_mean(irfmm_compare, r5);
  est->avg_corr2mm = c_mean(r5);
  emxFree_real_T(&r5);
  /* second-order serial correlation averaged over all variables and horizons
   * h>=2 */
  /* Serial correlation of residuals (95% bands) */
  emxInit_real_T(&posterior_moments_compare, 2);
  b_moments_fcn(b_expl_temp.corrmm, posterior_moments_compare);
  emxInit_real_T(&sc_pe, 2);
  emxInit_real_T(&sc_sd, 2);
  emxInit_real_T(&a__4, 2);
  emxInit_real_T(&sc_lower, 2);
  emxInit_real_T(&sc_upper, 2);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             opts->h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_sd_data = sc_sd->data;
  sc_pe_data = sc_pe->data;
  b_loop_ub = est->sc_pe->size[0] * est->sc_pe->size[1];
  est->sc_pe->size[0] = sc_pe->size[0];
  est->sc_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc_pe, b_loop_ub);
  b_loop_ub = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc_pe->data[b_i] = sc_pe_data[b_i];
  }
  b_loop_ub = est->sc_sd->size[0] * est->sc_sd->size[1];
  est->sc_sd->size[0] = sc_sd->size[0];
  est->sc_sd->size[1] = sc_sd->size[1];
  emxEnsureCapacity_real_T(est->sc_sd, b_loop_ub);
  b_loop_ub = sc_sd->size[0] * sc_sd->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc_sd->data[b_i] = sc_sd_data[b_i];
  }
  b_loop_ub = est->sc_lower->size[0] * est->sc_lower->size[1];
  est->sc_lower->size[0] = sc_lower->size[0];
  est->sc_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc_lower, b_loop_ub);
  b_loop_ub = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  b_loop_ub = est->sc_upper->size[0] * est->sc_upper->size[1];
  est->sc_upper->size[0] = sc_upper->size[0];
  est->sc_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc_upper, b_loop_ub);
  b_loop_ub = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc_upper->data[b_i] = shock_series_data[b_i];
  }
  b_moments_fcn(b_expl_temp.corr2mm, posterior_moments_compare);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             opts->h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_pe_data = sc_pe->data;
  b_loop_ub = est->sc2_pe->size[0] * est->sc2_pe->size[1];
  est->sc2_pe->size[0] = sc_pe->size[0];
  est->sc2_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc2_pe, b_loop_ub);
  b_loop_ub = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc2_pe->data[b_i] = sc_pe_data[b_i];
  }
  b_loop_ub = est->sc2_lower->size[0] * est->sc2_lower->size[1];
  est->sc2_lower->size[0] = sc_lower->size[0];
  est->sc2_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc2_lower, b_loop_ub);
  b_loop_ub = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc2_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  b_loop_ub = est->sc2_upper->size[0] * est->sc2_upper->size[1];
  est->sc2_upper->size[0] = sc_upper->size[0];
  est->sc2_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc2_upper, b_loop_ub);
  b_loop_ub = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc2_upper->data[b_i] = shock_series_data[b_i];
  }
  b_moments_fcn(b_expl_temp.corr5mm, posterior_moments_compare);
  by_horizon(posterior_moments_compare, endogenous_variables->size[1],
             opts->h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
  shock_series_data = sc_upper->data;
  irfmm_compare_data = sc_lower->data;
  sc_sd_data = sc_sd->data;
  sc_pe_data = sc_pe->data;
  b_loop_ub = est->sc5_pe->size[0] * est->sc5_pe->size[1];
  est->sc5_pe->size[0] = sc_pe->size[0];
  est->sc5_pe->size[1] = sc_pe->size[1];
  emxEnsureCapacity_real_T(est->sc5_pe, b_loop_ub);
  b_loop_ub = sc_pe->size[0] * sc_pe->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc5_pe->data[b_i] = sc_pe_data[b_i];
  }
  b_loop_ub = est->sc5_sd->size[0] * est->sc5_sd->size[1];
  est->sc5_sd->size[0] = sc_sd->size[0];
  est->sc5_sd->size[1] = sc_sd->size[1];
  emxEnsureCapacity_real_T(est->sc5_sd, b_loop_ub);
  b_loop_ub = sc_sd->size[0] * sc_sd->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc5_sd->data[b_i] = sc_sd_data[b_i];
  }
  b_loop_ub = est->sc5_lower->size[0] * est->sc5_lower->size[1];
  est->sc5_lower->size[0] = sc_lower->size[0];
  est->sc5_lower->size[1] = sc_lower->size[1];
  emxEnsureCapacity_real_T(est->sc5_lower, b_loop_ub);
  b_loop_ub = sc_lower->size[0] * sc_lower->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc5_lower->data[b_i] = irfmm_compare_data[b_i];
  }
  b_loop_ub = est->sc5_upper->size[0] * est->sc5_upper->size[1];
  est->sc5_upper->size[0] = sc_upper->size[0];
  est->sc5_upper->size[1] = sc_upper->size[1];
  emxEnsureCapacity_real_T(est->sc5_upper, b_loop_ub);
  b_loop_ub = sc_upper->size[0] * sc_upper->size[1];
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    est->sc5_upper->data[b_i] = shock_series_data[b_i];
  }
  /*  For multiple shocks, calculate difference in IRFs for same unit shock */
  /* normalized to be positive and comparison to first shock */
  if (!(opts->h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(opts->h_max + 1.0, &c_emlrtDCI);
  }
  if (opts->h_max + 1.0 != (int)floor(opts->h_max + 1.0)) {
    rtIntegerError(opts->h_max + 1.0, &d_emlrtDCI);
  }
  copts_base = (int)(opts->h_max + 1.0);
  est->Bayes_irfs_compare->size[0] = (int)(opts->h_max + 1.0);
  est->Bayes_irfs_compare->size[1] = 0;
  est->Bayes_ses_compare->size[0] = (int)(opts->h_max + 1.0);
  est->Bayes_ses_compare->size[1] = 0;
  est->Bayes_irfs_lower_compare->size[0] = (int)(opts->h_max + 1.0);
  est->Bayes_irfs_lower_compare->size[1] = 0;
  est->Bayes_irfs_upper_compare->size[0] = (int)(opts->h_max + 1.0);
  est->Bayes_irfs_upper_compare->size[1] = 0;
  if (l > 1) {
    unsigned int col;
    c_expl_temp = (double)endogenous_variables->size[1] * (opts->h_max + 1.0);
    if (!(c_expl_temp >= 0.0)) {
      rtNonNegativeError(c_expl_temp, &e_emlrtDCI);
    }
    if (c_expl_temp != (int)floor(c_expl_temp)) {
      rtIntegerError(c_expl_temp, &f_emlrtDCI);
    }
    j = b_expl_temp.irfmm->size[0];
    b_loop_ub = irfmm_compare->size[0] * irfmm_compare->size[1];
    irfmm_compare->size[0] = b_expl_temp.irfmm->size[0];
    irfmm_compare->size[1] = (int)c_expl_temp;
    emxEnsureCapacity_real_T(irfmm_compare, b_loop_ub);
    irfmm_compare_data = irfmm_compare->data;
    b_loop_ub = b_expl_temp.irfmm->size[0] * (int)c_expl_temp;
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
      irfmm_compare_data[b_i] = 0.0;
    }
    col = 0U;
    if (opts->h_max != opts->h_max) {
      rtIntegerError(opts->h_max, &g_emlrtDCI);
    }
    emxInit_real_T(&b_b, 1);
    for (i = 0; i < copts_base; i++) {
      for (c_i = 0; c_i < N; c_i++) {
        col++;
        loop_ub = (i * N + c_i) << 1;
        if ((loop_ub + 1 < 1) || (loop_ub + 1 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 1, 1, b_expl_temp.irfmm->size[1],
                               &kb_emlrtBCI);
        }
        b_loop_ub = b->size[0];
        b->size[0] = j;
        emxEnsureCapacity_real_T(b, b_loop_ub);
        shock_series_data = b->data;
        for (b_i = 0; b_i < j; b_i++) {
          shock_series_data[b_i] =
              b_expl_temp.irfmm
                  ->data[b_i + b_expl_temp.irfmm->size[0] * loop_ub];
        }
        c_expl_temp = expl_temp.norm_sign.data[0];
        b_input_sizes_idx_1 = (b->size[0] / 2) << 1;
        b_loop_ub = b_input_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= b_loop_ub; b_i += 2) {
          _mm_storeu_pd(&shock_series_data[b_i],
                        _mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                   _mm_loadu_pd(&shock_series_data[b_i])));
        }
        for (b_i = b_input_sizes_idx_1; b_i < j; b_i++) {
          shock_series_data[b_i] *= c_expl_temp;
        }
        if (expl_temp.norm_sign.size[0] < 2) {
          rtDynamicBoundsError(2, 1, expl_temp.norm_sign.size[0], &lb_emlrtBCI);
        }
        if ((loop_ub + 2 < 1) || (loop_ub + 2 > b_expl_temp.irfmm->size[1])) {
          rtDynamicBoundsError(loop_ub + 2, 1, b_expl_temp.irfmm->size[1],
                               &mb_emlrtBCI);
        }
        b_loop_ub = b_b->size[0];
        b_b->size[0] = j;
        emxEnsureCapacity_real_T(b_b, b_loop_ub);
        sc_sd_data = b_b->data;
        for (b_i = 0; b_i < j; b_i++) {
          sc_sd_data[b_i] =
              b_expl_temp.irfmm
                  ->data[b_i + b_expl_temp.irfmm->size[0] * (loop_ub + 1)];
        }
        c_expl_temp = expl_temp.norm_sign.data[1];
        b_loop_ub = b_input_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= b_loop_ub; b_i += 2) {
          _mm_storeu_pd(&sc_sd_data[b_i],
                        _mm_mul_pd(_mm_set1_pd(c_expl_temp),
                                   _mm_loadu_pd(&sc_sd_data[b_i])));
        }
        for (b_i = b_input_sizes_idx_1; b_i < j; b_i++) {
          sc_sd_data[b_i] *= c_expl_temp;
        }
        if (b->size[0] != b_b->size[0]) {
          rtSizeEq1DError(b->size[0], b_b->size[0], &o_emlrtECI);
        }
        if (((int)col < 1) || ((int)col > irfmm_compare->size[1])) {
          rtDynamicBoundsError((int)col, 1, irfmm_compare->size[1],
                               &nb_emlrtBCI);
        }
        b_loop_ub = irfmm_compare->size[0];
        rtSubAssignSizeCheck(&irfmm_compare->size[0], 1, &b->size[0], 1,
                             &p_emlrtECI);
        b_sizes_idx_1 = (irfmm_compare->size[0] / 2) << 1;
        loop_ub = b_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= loop_ub; b_i += 2) {
          _mm_storeu_pd(&irfmm_compare_data[b_i + irfmm_compare->size[0] *
                                                      ((int)col - 1)],
                        _mm_sub_pd(_mm_loadu_pd(&shock_series_data[b_i]),
                                   _mm_loadu_pd(&sc_sd_data[b_i])));
        }
        for (b_i = b_sizes_idx_1; b_i < b_loop_ub; b_i++) {
          irfmm_compare_data[b_i + irfmm_compare->size[0] * ((int)col - 1)] =
              shock_series_data[b_i] - sc_sd_data[b_i];
        }
      }
    }
    emxFree_real_T(&b_b);
    moments_fcn(irfmm_compare, c_level, posterior_moments_compare);
    by_horizon(posterior_moments_compare, endogenous_variables->size[1],
               opts->h_max, sc_pe, sc_sd, a__4, sc_lower, sc_upper);
    shock_series_data = sc_upper->data;
    irfmm_compare_data = sc_lower->data;
    sc_sd_data = sc_sd->data;
    sc_pe_data = sc_pe->data;
    b_loop_ub =
        est->Bayes_irfs_compare->size[0] * est->Bayes_irfs_compare->size[1];
    est->Bayes_irfs_compare->size[0] = sc_pe->size[0];
    est->Bayes_irfs_compare->size[1] = sc_pe->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_compare, b_loop_ub);
    b_loop_ub = sc_pe->size[0] * sc_pe->size[1];
    for (i = 0; i < b_loop_ub; i++) {
      est->Bayes_irfs_compare->data[i] = sc_pe_data[i];
    }
    b_loop_ub =
        est->Bayes_ses_compare->size[0] * est->Bayes_ses_compare->size[1];
    est->Bayes_ses_compare->size[0] = sc_sd->size[0];
    est->Bayes_ses_compare->size[1] = sc_sd->size[1];
    emxEnsureCapacity_real_T(est->Bayes_ses_compare, b_loop_ub);
    b_loop_ub = sc_sd->size[0] * sc_sd->size[1];
    for (i = 0; i < b_loop_ub; i++) {
      est->Bayes_ses_compare->data[i] = sc_sd_data[i];
    }
    b_loop_ub = est->Bayes_irfs_lower_compare->size[0] *
                est->Bayes_irfs_lower_compare->size[1];
    est->Bayes_irfs_lower_compare->size[0] = sc_lower->size[0];
    est->Bayes_irfs_lower_compare->size[1] = sc_lower->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_lower_compare, b_loop_ub);
    b_loop_ub = sc_lower->size[0] * sc_lower->size[1];
    for (i = 0; i < b_loop_ub; i++) {
      est->Bayes_irfs_lower_compare->data[i] = irfmm_compare_data[i];
    }
    b_loop_ub = est->Bayes_irfs_upper_compare->size[0] *
                est->Bayes_irfs_upper_compare->size[1];
    est->Bayes_irfs_upper_compare->size[0] = sc_upper->size[0];
    est->Bayes_irfs_upper_compare->size[1] = sc_upper->size[1];
    emxEnsureCapacity_real_T(est->Bayes_irfs_upper_compare, b_loop_ub);
    b_loop_ub = sc_upper->size[0] * sc_upper->size[1];
    for (i = 0; i < b_loop_ub; i++) {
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
  b_loop_ub = est->irfmm->size[0] * est->irfmm->size[1];
  est->irfmm->size[0] = b_expl_temp.irfmm->size[0];
  est->irfmm->size[1] = b_expl_temp.irfmm->size[1];
  emxEnsureCapacity_real_T(est->irfmm, b_loop_ub);
  b_loop_ub = b_expl_temp.irfmm->size[0] * b_expl_temp.irfmm->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    est->irfmm->data[i] = b_expl_temp.irfmm->data[i];
  }
  b_loop_ub = est->irfdiffmm->size[0] * est->irfdiffmm->size[1];
  est->irfdiffmm->size[0] = b_expl_temp.irfdiffmm->size[0];
  est->irfdiffmm->size[1] = b_expl_temp.irfdiffmm->size[1];
  emxEnsureCapacity_real_T(est->irfdiffmm, b_loop_ub);
  b_loop_ub = b_expl_temp.irfdiffmm->size[0] * b_expl_temp.irfdiffmm->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    est->irfdiffmm->data[i] = b_expl_temp.irfdiffmm->data[i];
  }
  emxFreeStruct_struct_T3(&b_expl_temp);
  est->k = k;
  est->l = copts_gamma_lr;
  b_loop_ub = expl_temp.norm_sign.size[0];
  est->norm_sign.size[0] = expl_temp.norm_sign.size[0];
  if (b_loop_ub - 1 >= 0) {
    memcpy(&est->norm_sign.data[0], &expl_temp.norm_sign.data[0],
           (unsigned int)b_loop_ub * sizeof(double));
  }
  emxFreeStruct_struct_T2(&expl_temp);
}

/* End of code generation (blp_estimate.c) */
