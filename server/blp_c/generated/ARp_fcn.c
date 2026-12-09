/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ARp_fcn.c
 *
 * Code generation for function 'ARp_fcn'
 *
 */

/* Include files */
#include "ARp_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "length.h"
#include "ols_fcn.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static rtBoundsCheckInfo emlrtBCI = {
    43,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtBoundsCheckInfo b_emlrtBCI = {
    43,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtBoundsCheckInfo c_emlrtBCI = {
    43,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtDoubleCheckInfo emlrtDCI = {
    46,       /* lineNo */
    "ARp_fcn" /* fName */
};

static rtBoundsCheckInfo d_emlrtBCI = {
    52,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtBoundsCheckInfo e_emlrtBCI = {
    52,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtBoundsCheckInfo f_emlrtBCI = {
    52,                     /* lineNo */
    "endogenous_variables", /* aName */
    "ARp_fcn"               /* fName */
};

static rtBoundsCheckInfo g_emlrtBCI = {
    57,            /* lineNo */
    "has_dummies", /* aName */
    "ARp_fcn"      /* fName */
};

/* Function Definitions */
void ARp_fcn(const emxArray_real_T *endogenous_variables, double p,
             emxArray_real_T *sige2, emxArray_real_T *resids)
{
  static rtDoubleCheckInfo g_emlrtDCI = {
      46,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      52,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      64,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtDoubleCheckInfo j_emlrtDCI = {
      64,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtDoubleCheckInfo k_emlrtDCI = {
      43,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  emxArray_real_T *a__2;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_x;
  emxArray_real_T *resid;
  emxArray_real_T *u;
  emxArray_real_T *x;
  const double *endogenous_variables_data;
  double j;
  double *b_endogenous_variables_data;
  double *resid_data;
  double *resids_data;
  double *sige2_data;
  double *x_data;
  int T;
  int b_i;
  int b_loop_ub;
  int i;
  int i1;
  int i3;
  int i4;
  int loop_ub;
  resids_data = resids->data;
  sige2_data = sige2->data;
  endogenous_variables_data = endogenous_variables->data;
  /*  James Morley */
  /*  Updated 25 July 2026 */
  /*  AR(p) estimation of sig_ei^2 for Minnesota priors on lagged coefficients
   */
  /*  or residuals for serially-correlated instrument */
  /*  */
  /*  INPUTS */
  /*  */
  /* endogenous_variables     Endogenous variables to project */
  /*  */
  /*  OUTPUTS */
  /* sige2                   Vector of OLS residual variances from AR(4)models
   */
  /* MATLAB Coder: arrays grown in a loop (no effect in MATLAB) */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  /* number of endogenous variables */
  /* Dummies (see dummy_setup_fcn.m): dummies_all is T x d and dummy_eq N x d */
  /* (which equations each dummy enters); 0 or all-zero dummies = none */
  sige2->size[0] = 0;
  sige2->size[1] = 0;
  resids->size[0] = 0;
  resids->size[1] = 0;
  /* indicator for LHS variable@   */
  if (endogenous_variables->size[1] >= 1) {
    if (p + 1.0 > T) {
      b_i = 0;
      i1 = 0;
    } else {
      if (p + 1.0 != (int)floor(p + 1.0)) {
        rtIntegerError(p + 1.0, &k_emlrtDCI);
      }
      if (((int)(p + 1.0) < 1) ||
          ((int)(p + 1.0) > endogenous_variables->size[0])) {
        rtDynamicBoundsError((int)(p + 1.0), 1, endogenous_variables->size[0],
                             &emlrtBCI);
      }
      b_i = (int)(p + 1.0) - 1;
      if ((T < 1) || (T > endogenous_variables->size[0])) {
        rtDynamicBoundsError(T, 1, endogenous_variables->size[0], &b_emlrtBCI);
      }
      i1 = T;
    }
    loop_ub = (int)((double)T - p);
    b_loop_ub = i1 - b_i;
  }
  i = 1;
  emxInit_real_T(&x, 2);
  emxInit_real_T(&a__2, 1);
  emxInit_real_T(&resid, 1);
  emxInit_real_T(&u, 1);
  emxInit_real_T(&b_endogenous_variables, 1);
  emxInit_real_T(&b_x, 2);
  while (i <= endogenous_variables->size[1]) {
    int c_loop_ub;
    int d_loop_ub;
    int i2;
    int input_sizes_idx_0;
    int input_sizes_idx_1;
    signed char sizes_idx_1;
    bool b;
    bool empty_non_axis_sizes;
    /* reset back to original p if changed for long differences     */
    i2 = endogenous_variables->size[1];
    if (i > endogenous_variables->size[1]) {
      rtDynamicBoundsError(2, 1, endogenous_variables->size[1], &c_emlrtBCI);
    }
    j = (double)T - p;
    if (!(j >= 0.0)) {
      rtNonNegativeError(j, &emlrtDCI);
    }
    if (j != (int)floor(j)) {
      rtIntegerError(j, &g_emlrtDCI);
    }
    c_loop_ub = x->size[0] * x->size[1];
    x->size[0] = (int)j;
    x->size[1] = 1;
    emxEnsureCapacity_real_T(x, c_loop_ub);
    x_data = x->data;
    for (i3 = 0; i3 < loop_ub; i3++) {
      x_data[i3] = 1.0;
    }
    /* constant */
    for (j = 1.0; j <= p; j++) {
      double d;
      double d1;
      int result;
      d = (p + 1.0) - j;
      d1 = (double)T - j;
      if (d > d1) {
        d_loop_ub = 0;
        c_loop_ub = 0;
      } else {
        if (d != (int)floor(d)) {
          rtIntegerError(d, &h_emlrtDCI);
        }
        if (((int)d < 1) || ((int)d > endogenous_variables->size[0])) {
          rtDynamicBoundsError((int)d, 1, endogenous_variables->size[0],
                               &d_emlrtBCI);
        }
        d_loop_ub = (int)d - 1;
        if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
          rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                               &e_emlrtBCI);
        }
        c_loop_ub = (int)d1;
      }
      if (i > i2) {
        rtDynamicBoundsError(2, 1, i2, &f_emlrtBCI);
      }
      b = ((x->size[0] != 0) && (x->size[1] != 0));
      if (b) {
        result = x->size[0];
      } else {
        result = c_loop_ub - d_loop_ub;
        if (result == 0) {
          result = x->size[0];
          if (x->size[0] < 0) {
            result = 0;
          }
        }
      }
      if ((x->size[0] != result) && ((x->size[0] != 0) && (x->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      input_sizes_idx_0 = c_loop_ub - d_loop_ub;
      if ((input_sizes_idx_0 != result) && (input_sizes_idx_0 != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (result == 0);
      if (empty_non_axis_sizes || b) {
        input_sizes_idx_1 = x->size[1];
      } else {
        input_sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes || (input_sizes_idx_0 != 0)) {
        sizes_idx_1 = 1;
      } else {
        sizes_idx_1 = 0;
      }
      c_loop_ub = b_endogenous_variables->size[0];
      b_endogenous_variables->size[0] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(b_endogenous_variables, c_loop_ub);
      b_endogenous_variables_data = b_endogenous_variables->data;
      for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
        b_endogenous_variables_data[i3] =
            endogenous_variables_data[(d_loop_ub + i3) +
                                      endogenous_variables->size[0] * (i - 1)];
      }
      c_loop_ub = b_x->size[0] * b_x->size[1];
      b_x->size[0] = result;
      input_sizes_idx_0 = input_sizes_idx_1 + sizes_idx_1;
      b_x->size[1] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(b_x, c_loop_ub);
      resid_data = b_x->data;
      for (i3 = 0; i3 < input_sizes_idx_1; i3++) {
        for (i4 = 0; i4 < result; i4++) {
          resid_data[i4 + b_x->size[0] * i3] = x_data[i4 + result * i3];
        }
      }
      c_loop_ub = sizes_idx_1;
      for (i3 = 0; i3 < c_loop_ub; i3++) {
        for (i4 = 0; i4 < result; i4++) {
          resid_data[i4 + b_x->size[0] * input_sizes_idx_1] =
              b_endogenous_variables_data[i4];
        }
      }
      c_loop_ub = x->size[0] * x->size[1];
      x->size[0] = b_x->size[0];
      x->size[1] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(x, c_loop_ub);
      x_data = x->data;
      c_loop_ub = b_x->size[0] * b_x->size[1];
      for (i3 = 0; i3 < c_loop_ub; i3++) {
        x_data[i3] = resid_data[i3];
      }
      /* lags of variable */
    }
    if (i > endogenous_variables->size[1]) {
      rtDynamicBoundsError(2, 1, endogenous_variables->size[1], &g_emlrtBCI);
    }
    c_loop_ub = b_endogenous_variables->size[0];
    b_endogenous_variables->size[0] = i1 - b_i;
    emxEnsureCapacity_real_T(b_endogenous_variables, c_loop_ub);
    b_endogenous_variables_data = b_endogenous_variables->data;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_endogenous_variables_data[i3] =
          endogenous_variables_data[(b_i + i3) +
                                    endogenous_variables->size[0] * (i - 1)];
    }
    j = ols_fcn(b_endogenous_variables, x, resid, u, a__2);
    b_endogenous_variables_data = u->data;
    if ((sige2->size[0] != 0) && (sige2->size[1] != 0)) {
      input_sizes_idx_0 = sige2->size[0];
    } else {
      input_sizes_idx_0 = 0;
    }
    c_loop_ub = resid->size[0];
    resid->size[0] = input_sizes_idx_0 + 1;
    emxEnsureCapacity_real_T(resid, c_loop_ub);
    resid_data = resid->data;
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      resid_data[i3] = sige2_data[i3];
    }
    resid_data[input_sizes_idx_0] = j;
    input_sizes_idx_0 = resid->size[0];
    c_loop_ub = sige2->size[0] * sige2->size[1];
    sige2->size[0] = resid->size[0];
    sige2->size[1] = 1;
    emxEnsureCapacity_real_T(sige2, c_loop_ub);
    sige2_data = sige2->data;
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      sige2_data[i3] = resid_data[i3];
    }
    if (!(p >= 0.0)) {
      rtNonNegativeError(p, &i_emlrtDCI);
    }
    input_sizes_idx_0 = (int)floor(p);
    if (p != input_sizes_idx_0) {
      rtIntegerError(p, &j_emlrtDCI);
    }
    d_loop_ub = (int)p;
    input_sizes_idx_1 = d_loop_ub + u->size[0];
    c_loop_ub = resid->size[0];
    resid->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(resid, c_loop_ub);
    resid_data = resid->data;
    if (d_loop_ub != input_sizes_idx_0) {
      rtIntegerError(p, &j_emlrtDCI);
    }
    for (i3 = 0; i3 < d_loop_ub; i3++) {
      resid_data[i3] = 0.0;
    }
    c_loop_ub = u->size[0];
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      if (d_loop_ub != input_sizes_idx_0) {
        rtIntegerError(p, &j_emlrtDCI);
      }
      resid_data[i3 + d_loop_ub] = b_endogenous_variables_data[i3];
    }
    b = ((resids->size[0] != 0) && (resids->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = resids->size[0];
    } else if (resid->size[0] == 0) {
      input_sizes_idx_1 = resids->size[0];
    }
    if ((resids->size[0] != input_sizes_idx_1) &&
        ((resids->size[0] != 0) && (resids->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((resid->size[0] != input_sizes_idx_1) && (resid->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      input_sizes_idx_0 = resids->size[1];
    } else {
      input_sizes_idx_0 = 0;
    }
    if (empty_non_axis_sizes || (resid->size[0] != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    c_loop_ub = x->size[0] * x->size[1];
    x->size[0] = input_sizes_idx_1;
    d_loop_ub = input_sizes_idx_0 + sizes_idx_1;
    x->size[1] = d_loop_ub;
    emxEnsureCapacity_real_T(x, c_loop_ub);
    x_data = x->data;
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      for (i4 = 0; i4 < input_sizes_idx_1; i4++) {
        x_data[i4 + x->size[0] * i3] = resids_data[i4 + input_sizes_idx_1 * i3];
      }
    }
    c_loop_ub = sizes_idx_1;
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      for (i4 = 0; i4 < input_sizes_idx_1; i4++) {
        x_data[i4 + x->size[0] * input_sizes_idx_0] = resid_data[i4];
      }
    }
    c_loop_ub = resids->size[0] * resids->size[1];
    resids->size[0] = x->size[0];
    resids->size[1] = d_loop_ub;
    emxEnsureCapacity_real_T(resids, c_loop_ub);
    resids_data = resids->data;
    c_loop_ub = x->size[0] * x->size[1];
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      resids_data[i3] = x_data[i3];
    }
    i++;
  }
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&u);
  emxFree_real_T(&resid);
  emxFree_real_T(&a__2);
  emxFree_real_T(&x);
}

void b_ARp_fcn(const emxArray_real_T *endogenous_variables,
               emxArray_real_T *dummies_all, bool dummy_eq_data[],
               int dummy_eq_size[2], double ld, emxArray_real_T *sige2,
               emxArray_real_T *resids)
{
  static rtBoundsCheckInfo ad_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo bd_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo cd_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo oc_emlrtBCI = {
      50,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      58,            /* lineNo */
      "dummies_all", /* aName */
      "ARp_fcn"      /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      58,            /* lineNo */
      "dummies_all", /* aName */
      "ARp_fcn"      /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      58,            /* lineNo */
      "dummies_all", /* aName */
      "ARp_fcn"      /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      58,         /* lineNo */
      "dummy_eq", /* aName */
      "ARp_fcn"   /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      50,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      50,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      50,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      50,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      1,        /* nDims */
      41,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      1,        /* nDims */
      50,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  emxArray_boolean_T b_dummy_eq_data;
  emxArray_boolean_T *b_dummies_all;
  emxArray_real_T *a__2;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_x;
  emxArray_real_T *resid;
  emxArray_real_T *varargin_2;
  emxArray_real_T *x;
  emxArray_real_T *y;
  const double *endogenous_variables_data;
  double *b_endogenous_variables_data;
  double *b_x_data;
  double *dummies_all_data;
  double *resids_data;
  double *sige2_data;
  double *x_data;
  double *y_data;
  int T;
  int b_i;
  int c_i;
  int i;
  int input_sizes_idx_0;
  int j;
  int loop_ub;
  int unnamed_idx_0;
  signed char tmp_data[14];
  bool guard1;
  bool *b_dummies_all_data;
  resids_data = resids->data;
  sige2_data = sige2->data;
  dummies_all_data = dummies_all->data;
  endogenous_variables_data = endogenous_variables->data;
  /*  James Morley */
  /*  Updated 25 July 2026 */
  /*  AR(p) estimation of sig_ei^2 for Minnesota priors on lagged coefficients
   */
  /*  or residuals for serially-correlated instrument */
  /*  */
  /*  INPUTS */
  /*  */
  /* endogenous_variables     Endogenous variables to project */
  /*  */
  /*  OUTPUTS */
  /* sige2                   Vector of OLS residual variances from AR(4)models
   */
  /* MATLAB Coder: arrays grown in a loop (no effect in MATLAB) */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  /* number of endogenous variables */
  /* Dummies (see dummy_setup_fcn.m): dummies_all is T x d and dummy_eq N x d */
  /* (which equations each dummy enters); 0 or all-zero dummies = none */
  loop_ub = dummies_all->size[0] * dummies_all->size[1];
  emxInit_boolean_T(&b_dummies_all, 1);
  guard1 = false;
  if (loop_ub <= 1) {
    guard1 = true;
  } else {
    input_sizes_idx_0 = b_dummies_all->size[0];
    b_dummies_all->size[0] = loop_ub;
    emxEnsureCapacity_boolean_T(b_dummies_all, input_sizes_idx_0);
    b_dummies_all_data = b_dummies_all->data;
    for (i = 0; i < loop_ub; i++) {
      b_dummies_all_data[i] = (dummies_all_data[i] != 0.0);
    }
    if (!any(b_dummies_all)) {
      guard1 = true;
    } else if ((dummy_eq_size[0] != endogenous_variables->size[1]) ||
               (dummy_eq_size[1] != dummies_all->size[1])) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if (guard1) {
    dummies_all->size[0] = T;
    dummies_all->size[1] = 0;
    dummy_eq_size[0] = endogenous_variables->size[1];
    dummy_eq_size[1] = 0;
  }
  b_dummy_eq_data.data = &dummy_eq_data[0];
  b_dummy_eq_data.size = &dummy_eq_size[0];
  b_dummy_eq_data.allocatedSize = -1;
  b_dummy_eq_data.numDimensions = 2;
  b_dummy_eq_data.canFreeData = false;
  c_any(&b_dummy_eq_data, b_dummies_all);
  b_dummies_all_data = b_dummies_all->data;
  sige2->size[0] = 0;
  sige2->size[1] = 0;
  resids->size[0] = 0;
  resids->size[1] = 0;
  /* indicator for LHS variable@   */
  if (endogenous_variables->size[1] >= 1) {
    unnamed_idx_0 = b_dummies_all->size[0];
  }
  b_i = 1;
  emxInit_real_T(&y, 1);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&a__2, 1);
  emxInit_real_T(&resid, 1);
  emxInit_real_T(&varargin_2, 2);
  emxInit_real_T(&b_endogenous_variables, 1);
  emxInit_real_T(&b_x, 2);
  while (b_i <= endogenous_variables->size[1]) {
    double reshapes_f2;
    int b_loop_ub;
    int c_loop_ub;
    int input_sizes_idx_1;
    int p;
    int sizes_idx_0;
    int sizes_idx_1;
    bool empty_non_axis_sizes;
    bool sizes_idx_0_tmp;
    p = 4;
    /* reset back to original p if changed for long differences     */
    if (ld == 1.0) {
      p = 5;
      if (T < 6) {
        b_loop_ub = 0;
        loop_ub = 0;
        input_sizes_idx_1 = 0;
        input_sizes_idx_0 = 0;
      } else {
        if (endogenous_variables->size[0] < 6) {
          rtDynamicBoundsError(6, 1, endogenous_variables->size[0],
                               &yc_emlrtBCI);
        }
        b_loop_ub = 5;
        if (T > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                               &ad_emlrtBCI);
        }
        loop_ub = T;
        if (endogenous_variables->size[0] < 5) {
          rtDynamicBoundsError(5, 1, endogenous_variables->size[0],
                               &bd_emlrtBCI);
        }
        input_sizes_idx_1 = 4;
        if (T - 1 > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T - 1, 1, endogenous_variables->size[0],
                               &cd_emlrtBCI);
        }
        input_sizes_idx_0 = T - 1;
      }
      if (b_i > endogenous_variables->size[1]) {
        rtDynamicBoundsError(b_i, 1, endogenous_variables->size[1],
                             &tc_emlrtBCI);
      }
      c_loop_ub = loop_ub - b_loop_ub;
      sizes_idx_0 = input_sizes_idx_0 - input_sizes_idx_1;
      if ((c_loop_ub != sizes_idx_0) &&
          ((c_loop_ub != 1) && (sizes_idx_0 != 1))) {
        emlrtDimSizeImpxCheckR2021b(c_loop_ub, sizes_idx_0, &cb_emlrtECI);
      }
      if (c_loop_ub == sizes_idx_0) {
        loop_ub = y->size[0];
        y->size[0] = c_loop_ub;
        emxEnsureCapacity_real_T(y, loop_ub);
        y_data = y->data;
        for (i = 0; i < c_loop_ub; i++) {
          y_data[i] = endogenous_variables_data[(b_loop_ub + i) +
                                                endogenous_variables->size[0] *
                                                    (b_i - 1)] -
                      endogenous_variables_data[(input_sizes_idx_1 + i) +
                                                endogenous_variables->size[0] *
                                                    (b_i - 1)];
        }
      } else {
        binary_expand_op_9(y, endogenous_variables, b_loop_ub, loop_ub, b_i,
                           input_sizes_idx_1, input_sizes_idx_0);
      }
    } else {
      if (T < 5) {
        sizes_idx_0 = 0;
        loop_ub = 0;
      } else {
        if (endogenous_variables->size[0] < 5) {
          rtDynamicBoundsError(5, 1, endogenous_variables->size[0], &emlrtBCI);
        }
        sizes_idx_0 = 4;
        if (T > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                               &b_emlrtBCI);
        }
        loop_ub = T;
      }
      if (b_i > endogenous_variables->size[1]) {
        rtDynamicBoundsError(b_i, 1, endogenous_variables->size[1],
                             &c_emlrtBCI);
      }
      input_sizes_idx_0 = loop_ub - sizes_idx_0;
      loop_ub = y->size[0];
      y->size[0] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(y, loop_ub);
      y_data = y->data;
      for (i = 0; i < input_sizes_idx_0; i++) {
        y_data[i] = endogenous_variables_data[(sizes_idx_0 + i) +
                                              endogenous_variables->size[0] *
                                                  (b_i - 1)];
      }
    }
    reshapes_f2 = (double)T - (double)p;
    if (!(reshapes_f2 >= 0.0)) {
      rtNonNegativeError(reshapes_f2, &emlrtDCI);
    }
    input_sizes_idx_0 = T - p;
    loop_ub = x->size[0] * x->size[1];
    x->size[0] = input_sizes_idx_0;
    x->size[1] = 1;
    emxEnsureCapacity_real_T(x, loop_ub);
    x_data = x->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      x_data[i] = 1.0;
    }
    /* constant */
    for (j = 0; j < 4; j++) {
      if (ld == 1.0) {
        loop_ub = p - j;
        reshapes_f2 = (double)T - ((double)j + 1.0);
        if (loop_ub > reshapes_f2) {
          c_loop_ub = 0;
          sizes_idx_0 = 0;
        } else {
          if (loop_ub > endogenous_variables->size[0]) {
            rtDynamicBoundsError(loop_ub, 1, endogenous_variables->size[0],
                                 &wc_emlrtBCI);
          }
          c_loop_ub = loop_ub - 1;
          sizes_idx_0 = (int)reshapes_f2;
          if (sizes_idx_0 > endogenous_variables->size[0]) {
            rtDynamicBoundsError(sizes_idx_0, 1, endogenous_variables->size[0],
                                 &xc_emlrtBCI);
          }
        }
        reshapes_f2 = ((double)T - 1.0) - ((double)j + 1.0);
        if ((double)loop_ub - 1.0 > reshapes_f2) {
          input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if ((loop_ub - 1 < 1) ||
              (loop_ub - 1 > endogenous_variables->size[0])) {
            rtDynamicBoundsError(loop_ub - 1, 1, endogenous_variables->size[0],
                                 &uc_emlrtBCI);
          }
          input_sizes_idx_1 = loop_ub - 2;
          loop_ub = (int)reshapes_f2;
          if (!(reshapes_f2 >= 1.0) ||
              (loop_ub > endogenous_variables->size[0])) {
            rtDynamicBoundsError(loop_ub, 1, endogenous_variables->size[0],
                                 &vc_emlrtBCI);
          }
          loop_ub = (int)reshapes_f2;
        }
        if (b_i > endogenous_variables->size[1]) {
          rtDynamicBoundsError(b_i, 1, endogenous_variables->size[1],
                               &oc_emlrtBCI);
        }
        b_loop_ub = sizes_idx_0 - c_loop_ub;
        input_sizes_idx_0 = loop_ub - input_sizes_idx_1;
        if ((b_loop_ub != input_sizes_idx_0) &&
            ((b_loop_ub != 1) && (input_sizes_idx_0 != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_loop_ub, input_sizes_idx_0,
                                      &db_emlrtECI);
        }
        if (b_loop_ub == input_sizes_idx_0) {
          loop_ub = resid->size[0];
          resid->size[0] = b_loop_ub;
          emxEnsureCapacity_real_T(resid, loop_ub);
          y_data = resid->data;
          for (c_i = 0; c_i < b_loop_ub; c_i++) {
            y_data[c_i] =
                endogenous_variables_data[(c_loop_ub + c_i) +
                                          endogenous_variables->size[0] *
                                              (b_i - 1)] -
                endogenous_variables_data[(input_sizes_idx_1 + c_i) +
                                          endogenous_variables->size[0] *
                                              (b_i - 1)];
          }
        } else {
          binary_expand_op_9(resid, endogenous_variables, c_loop_ub,
                             sizes_idx_0, b_i, input_sizes_idx_1, loop_ub);
          y_data = resid->data;
        }
        sizes_idx_0_tmp = ((x->size[0] != 0) && (x->size[1] != 0));
        if (sizes_idx_0_tmp) {
          input_sizes_idx_0 = x->size[0];
        } else if (resid->size[0] != 0) {
          input_sizes_idx_0 = resid->size[0];
        } else {
          input_sizes_idx_0 = x->size[0];
        }
        if ((x->size[0] != input_sizes_idx_0) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((resid->size[0] != input_sizes_idx_0) && (resid->size[0] != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (input_sizes_idx_0 == 0);
        if (empty_non_axis_sizes || sizes_idx_0_tmp) {
          sizes_idx_0 = x->size[1];
        } else {
          sizes_idx_0 = 0;
        }
        if (empty_non_axis_sizes || (resid->size[0] != 0)) {
          sizes_idx_1 = 1;
        } else {
          sizes_idx_1 = 0;
        }
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = input_sizes_idx_0;
        c_loop_ub = sizes_idx_0 + sizes_idx_1;
        b_x->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        for (c_i = 0; c_i < sizes_idx_0; c_i++) {
          for (i = 0; i < input_sizes_idx_0; i++) {
            b_x_data[i + b_x->size[0] * c_i] =
                x_data[i + input_sizes_idx_0 * c_i];
          }
        }
        for (c_i = 0; c_i < sizes_idx_1; c_i++) {
          for (i = 0; i < input_sizes_idx_0; i++) {
            b_x_data[i + b_x->size[0] * sizes_idx_0] = y_data[i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = b_x->size[0] * b_x->size[1];
        for (i = 0; i < loop_ub; i++) {
          x_data[i] = b_x_data[i];
        }
        /* lags of variable */
      } else {
        loop_ub = p - j;
        reshapes_f2 = (double)T - ((double)j + 1.0);
        if (loop_ub > reshapes_f2) {
          sizes_idx_0 = 0;
          loop_ub = 0;
        } else {
          if (loop_ub > endogenous_variables->size[0]) {
            rtDynamicBoundsError(loop_ub, 1, endogenous_variables->size[0],
                                 &d_emlrtBCI);
          }
          sizes_idx_0 = loop_ub - 1;
          loop_ub = (int)reshapes_f2;
          if (loop_ub > endogenous_variables->size[0]) {
            rtDynamicBoundsError(loop_ub, 1, endogenous_variables->size[0],
                                 &e_emlrtBCI);
          }
          loop_ub = (int)reshapes_f2;
        }
        if (b_i > endogenous_variables->size[1]) {
          rtDynamicBoundsError(b_i, 1, endogenous_variables->size[1],
                               &f_emlrtBCI);
        }
        sizes_idx_0_tmp = ((x->size[0] != 0) && (x->size[1] != 0));
        if (sizes_idx_0_tmp) {
          b_loop_ub = x->size[0];
        } else {
          b_loop_ub = loop_ub - sizes_idx_0;
          if (b_loop_ub == 0) {
            b_loop_ub = x->size[0];
            if (x->size[0] < 0) {
              b_loop_ub = 0;
            }
          }
        }
        if ((x->size[0] != b_loop_ub) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        input_sizes_idx_0 = loop_ub - sizes_idx_0;
        if ((input_sizes_idx_0 != b_loop_ub) && (input_sizes_idx_0 != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (b_loop_ub == 0);
        if (empty_non_axis_sizes || sizes_idx_0_tmp) {
          c_loop_ub = x->size[1];
        } else {
          c_loop_ub = 0;
        }
        if (empty_non_axis_sizes || (input_sizes_idx_0 != 0)) {
          sizes_idx_1 = 1;
        } else {
          sizes_idx_1 = 0;
        }
        loop_ub = b_endogenous_variables->size[0];
        b_endogenous_variables->size[0] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
        b_endogenous_variables_data = b_endogenous_variables->data;
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          b_endogenous_variables_data[c_i] =
              endogenous_variables_data[(sizes_idx_0 + c_i) +
                                        endogenous_variables->size[0] *
                                            (b_i - 1)];
        }
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = b_loop_ub;
        input_sizes_idx_0 = c_loop_ub + sizes_idx_1;
        b_x->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        for (c_i = 0; c_i < c_loop_ub; c_i++) {
          for (i = 0; i < b_loop_ub; i++) {
            b_x_data[i + b_x->size[0] * c_i] = x_data[i + b_loop_ub * c_i];
          }
        }
        for (c_i = 0; c_i < sizes_idx_1; c_i++) {
          for (i = 0; i < b_loop_ub; i++) {
            b_x_data[i + b_x->size[0] * c_loop_ub] =
                b_endogenous_variables_data[i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = b_x->size[0] * b_x->size[1];
        for (i = 0; i < loop_ub; i++) {
          x_data[i] = b_x_data[i];
        }
        /* lags of variable */
      }
    }
    if (b_i > unnamed_idx_0) {
      rtDynamicBoundsError(b_i, 1, unnamed_idx_0, &g_emlrtBCI);
    }
    if (b_dummies_all_data[b_i - 1]) {
      if (p + 1 > T) {
        input_sizes_idx_1 = 0;
        loop_ub = 0;
      } else {
        if (p + 1 > dummies_all->size[0]) {
          rtDynamicBoundsError(p + 1, 1, dummies_all->size[0], &qc_emlrtBCI);
        }
        input_sizes_idx_1 = p;
        if (T > dummies_all->size[0]) {
          rtDynamicBoundsError(T, 1, dummies_all->size[0], &pc_emlrtBCI);
        }
        loop_ub = T;
      }
      if (b_i > dummy_eq_size[0]) {
        rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &sc_emlrtBCI);
      }
      input_sizes_idx_0 = dummy_eq_size[1];
      sizes_idx_1 = 0;
      sizes_idx_0 = 0;
      for (i = 0; i < input_sizes_idx_0; i++) {
        sizes_idx_0_tmp = dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1];
        if (sizes_idx_0_tmp) {
          sizes_idx_1++;
          tmp_data[sizes_idx_0] = (signed char)i;
          sizes_idx_0++;
        }
      }
      input_sizes_idx_0 = loop_ub - input_sizes_idx_1;
      loop_ub = varargin_2->size[0] * varargin_2->size[1];
      varargin_2->size[0] = input_sizes_idx_0;
      varargin_2->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(varargin_2, loop_ub);
      y_data = varargin_2->data;
      for (i = 0; i < sizes_idx_1; i++) {
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          signed char i1;
          i1 = tmp_data[i];
          if ((i1 < 0) || (i1 > dummies_all->size[1] - 1)) {
            rtDynamicBoundsError(i1, 0, dummies_all->size[1] - 1, &rc_emlrtBCI);
          }
          y_data[c_i + varargin_2->size[0] * i] =
              dummies_all_data[(input_sizes_idx_1 + c_i) +
                               dummies_all->size[0] * i1];
        }
      }
      sizes_idx_0_tmp = ((x->size[0] != 0) && (x->size[1] != 0));
      if (sizes_idx_0_tmp) {
        sizes_idx_0 = x->size[0];
      } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
        sizes_idx_0 = input_sizes_idx_0;
      } else {
        sizes_idx_0 = x->size[0];
        if (input_sizes_idx_0 > x->size[0]) {
          sizes_idx_0 = input_sizes_idx_0;
        }
      }
      if ((x->size[0] != sizes_idx_0) &&
          ((x->size[0] != 0) && (x->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((input_sizes_idx_0 != sizes_idx_0) &&
          ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (sizes_idx_0 == 0);
      if (empty_non_axis_sizes || sizes_idx_0_tmp) {
        input_sizes_idx_1 = x->size[1];
      } else {
        input_sizes_idx_1 = 0;
      }
      if (!empty_non_axis_sizes &&
          ((input_sizes_idx_0 == 0) || (sizes_idx_1 == 0))) {
        sizes_idx_1 = 0;
      }
      loop_ub = b_x->size[0] * b_x->size[1];
      b_x->size[0] = sizes_idx_0;
      input_sizes_idx_0 = input_sizes_idx_1 + sizes_idx_1;
      b_x->size[1] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(b_x, loop_ub);
      b_x_data = b_x->data;
      for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
        for (i = 0; i < sizes_idx_0; i++) {
          b_x_data[i + b_x->size[0] * c_i] = x_data[i + sizes_idx_0 * c_i];
        }
      }
      for (c_i = 0; c_i < sizes_idx_1; c_i++) {
        for (i = 0; i < sizes_idx_0; i++) {
          b_x_data[i + b_x->size[0] * (c_i + input_sizes_idx_1)] =
              y_data[i + sizes_idx_0 * c_i];
        }
      }
      loop_ub = x->size[0] * x->size[1];
      x->size[0] = b_x->size[0];
      x->size[1] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(x, loop_ub);
      x_data = x->data;
      loop_ub = b_x->size[0] * b_x->size[1];
      for (i = 0; i < loop_ub; i++) {
        x_data[i] = b_x_data[i];
      }
    }
    reshapes_f2 = ols_fcn(y, x, resid, b_endogenous_variables, a__2);
    b_endogenous_variables_data = b_endogenous_variables->data;
    if ((sige2->size[0] != 0) && (sige2->size[1] != 0)) {
      input_sizes_idx_0 = sige2->size[0];
    } else {
      input_sizes_idx_0 = 0;
    }
    loop_ub = resid->size[0];
    resid->size[0] = input_sizes_idx_0 + 1;
    emxEnsureCapacity_real_T(resid, loop_ub);
    y_data = resid->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      y_data[i] = sige2_data[i];
    }
    y_data[input_sizes_idx_0] = reshapes_f2;
    input_sizes_idx_0 = resid->size[0];
    loop_ub = sige2->size[0] * sige2->size[1];
    sige2->size[0] = resid->size[0];
    sige2->size[1] = 1;
    emxEnsureCapacity_real_T(sige2, loop_ub);
    sige2_data = sige2->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      sige2_data[i] = y_data[i];
    }
    input_sizes_idx_0 = resid->size[0];
    resid->size[0] = p + b_endogenous_variables->size[0];
    emxEnsureCapacity_real_T(resid, input_sizes_idx_0);
    y_data = resid->data;
    for (i = 0; i < p; i++) {
      y_data[i] = 0.0;
    }
    loop_ub = b_endogenous_variables->size[0];
    for (i = 0; i < loop_ub; i++) {
      y_data[i + p] = b_endogenous_variables_data[i];
    }
    sizes_idx_0_tmp = ((resids->size[0] != 0) && (resids->size[1] != 0));
    if (sizes_idx_0_tmp) {
      sizes_idx_0 = resids->size[0];
    } else {
      sizes_idx_0 = resid->size[0];
    }
    if ((resids->size[0] != sizes_idx_0) &&
        ((resids->size[0] != 0) && (resids->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if (resid->size[0] != sizes_idx_0) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if (sizes_idx_0_tmp) {
      input_sizes_idx_0 = resids->size[1];
    } else {
      input_sizes_idx_0 = 0;
    }
    loop_ub = x->size[0] * x->size[1];
    x->size[0] = sizes_idx_0;
    x->size[1] = input_sizes_idx_0 + 1;
    emxEnsureCapacity_real_T(x, loop_ub);
    x_data = x->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      for (c_i = 0; c_i < sizes_idx_0; c_i++) {
        x_data[c_i + x->size[0] * i] = resids_data[c_i + sizes_idx_0 * i];
      }
    }
    for (i = 0; i < sizes_idx_0; i++) {
      x_data[i + x->size[0] * input_sizes_idx_0] = y_data[i];
    }
    loop_ub = resids->size[0] * resids->size[1];
    resids->size[0] = sizes_idx_0;
    resids->size[1] = x->size[1];
    emxEnsureCapacity_real_T(resids, loop_ub);
    resids_data = resids->data;
    loop_ub = x->size[0] * x->size[1];
    for (i = 0; i < loop_ub; i++) {
      resids_data[i] = x_data[i];
    }
    b_i++;
  }
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_boolean_T(&b_dummies_all);
  emxFree_real_T(&varargin_2);
  emxFree_real_T(&resid);
  emxFree_real_T(&a__2);
  emxFree_real_T(&x);
  emxFree_real_T(&y);
}

/* End of code generation (ARp_fcn.c) */
