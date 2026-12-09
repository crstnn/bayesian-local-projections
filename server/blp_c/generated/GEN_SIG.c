/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * GEN_SIG.c
 *
 * Code generation for function 'GEN_SIG'
 *
 */

/* Include files */
#include "GEN_SIG.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_mtimes_helper.h"
#include "length.h"
#include "mrdivide_helper.h"
#include "mtimes.h"
#include "ols_fcn.h"
#include "rg2.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Variable Definitions */
static rtEqualityCheckInfo v_emlrtECI = {
    1,        /* nDims */
    32,       /* lineNo */
    "GEN_SIG" /* fName */
};

/* Function Declarations */
static void binary_expand_op_132(emxArray_real_T *in1,
                                 const emxArray_real_T *in2,
                                 const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_132(emxArray_real_T *in1,
                                 const emxArray_real_T *in2,
                                 const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in2_idx_0 = in2->size[0];
  if (in3->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  b_loop_ub = in3->size[1];
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2_idx_0 != 1);
  in2_idx_0 = (in3->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in2_data[i1 * stride_0_0] -
          in3_data[i1 * in2_idx_0 + in3->size[0] * i];
    }
  }
}

double GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
               const emxArray_real_T *betagl, double d0, bool prior_only)
{
  static rtRunTimeErrorInfo fb_emlrtRTEI = {
      16,               /* lineNo */
      "mrdivide_helper" /* fName */
  };
  emxArray_real_T *b_betagl;
  emxArray_real_T *b_x;
  emxArray_real_T *b_y;
  emxArray_real_T *e_mat;
  double d1_data[4];
  double t2_data[2];
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double var_draw;
  double *b_x_data;
  double *e_mat_data;
  int d1_size[2];
  int t2_size[2];
  int i;
  int i1;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  if (prior_only) {
    var_draw = 50.0;
    d1_size[0] = 1;
    d1_size[1] = 1;
    d1_data[0] = d0;
  } else {
    int b_loop_ub;
    int loop_ub;
    emxInit_real_T(&b_y, 2);
    dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
    emxInit_real_T(&b_x, 2);
    loop_ub = b_x->size[0] * b_x->size[1];
    b_x->size[0] = x->size[0];
    b_x->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_x, loop_ub);
    b_x_data = b_x->data;
    loop_ub = x->size[0] * x->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = x_data[i];
    }
    emxInit_real_T(&b_betagl, 2);
    loop_ub = b_betagl->size[0] * b_betagl->size[1];
    b_betagl->size[0] = betagl->size[0];
    b_betagl->size[1] = betagl->size[1];
    emxEnsureCapacity_real_T(b_betagl, loop_ub);
    b_x_data = b_betagl->data;
    loop_ub = betagl->size[0] * betagl->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = betagl_data[i];
    }
    f_mtimes(b_x, b_betagl, b_y);
    b_x_data = b_y->data;
    b_loop_ub = y->size[0];
    if ((y->size[0] != b_y->size[0]) &&
        ((y->size[0] != 1) && (b_y->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(y->size[0], b_y->size[0], &v_emlrtECI);
    }
    emxInit_real_T(&e_mat, 2);
    if (y->size[0] == b_y->size[0]) {
      int c_loop_ub;
      loop_ub = e_mat->size[0] * e_mat->size[1];
      e_mat->size[0] = y->size[0];
      c_loop_ub = b_y->size[1];
      e_mat->size[1] = b_y->size[1];
      emxEnsureCapacity_real_T(e_mat, loop_ub);
      e_mat_data = e_mat->data;
      for (i = 0; i < c_loop_ub; i++) {
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          e_mat_data[i1 + e_mat->size[0] * i] =
              y_data[i1] - b_x_data[i1 + b_y->size[0] * i];
        }
      }
    } else {
      binary_expand_op_132(e_mat, y, b_y);
      e_mat_data = e_mat->data;
    }
    var_draw = (double)intlength(e_mat->size[0], e_mat->size[1]) + 50.0;
    dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
    loop_ub = b_x->size[0] * b_x->size[1];
    b_x->size[0] = e_mat->size[0];
    b_x->size[1] = e_mat->size[1];
    emxEnsureCapacity_real_T(b_x, loop_ub);
    b_x_data = b_x->data;
    loop_ub = e_mat->size[0] * e_mat->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = e_mat_data[i];
    }
    loop_ub = b_betagl->size[0] * b_betagl->size[1];
    b_betagl->size[0] = e_mat->size[0];
    b_betagl->size[1] = e_mat->size[1];
    emxEnsureCapacity_real_T(b_betagl, loop_ub);
    b_x_data = b_betagl->data;
    loop_ub = e_mat->size[0] * e_mat->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = e_mat_data[i];
    }
    emxFree_real_T(&e_mat);
    mtimes(b_x, b_betagl, b_y);
    b_x_data = b_y->data;
    emxFree_real_T(&b_betagl);
    emxFree_real_T(&b_x);
    d1_size[0] = b_y->size[0];
    d1_size[1] = b_y->size[1];
    loop_ub = b_y->size[0] * b_y->size[1];
    for (i = 0; i < loop_ub; i++) {
      d1_data[i] = d0 + b_x_data[i];
    }
    emxFree_real_T(&b_y);
  }
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  var_draw /= 2.0;
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(var_draw);
  if (d1_size[1] != 1) {
    g_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  mrdiv(var_draw * 2.0, d1_data, d1_size, t2_data, t2_size);
  if (t2_size[1] != 1) {
    g_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  return 1.0 / t2_data[0];
}

double b_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0, bool prior_only)
{
  emxArray_real_T *b_betagl;
  emxArray_real_T *b_x;
  emxArray_real_T *e_mat;
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double d1;
  double var_draw;
  double *b_x_data;
  double *e_mat_data;
  int i;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  if (prior_only) {
    var_draw = 50.0;
    d1 = d0;
  } else {
    int b_loop_ub;
    int loop_ub;
    b_dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
    emxInit_real_T(&b_x, 2);
    loop_ub = b_x->size[0] * b_x->size[1];
    b_x->size[0] = x->size[0];
    b_x->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_x, loop_ub);
    b_x_data = b_x->data;
    loop_ub = x->size[0] * x->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = x_data[i];
    }
    emxInit_real_T(&b_betagl, 1);
    loop_ub = b_betagl->size[0];
    b_betagl->size[0] = betagl->size[0];
    emxEnsureCapacity_real_T(b_betagl, loop_ub);
    b_x_data = b_betagl->data;
    loop_ub = betagl->size[0] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = betagl_data[i];
    }
    emxInit_real_T(&e_mat, 1);
    c_mtimes(b_x, b_betagl, e_mat);
    emxFree_real_T(&b_x);
    b_loop_ub = y->size[0];
    if ((y->size[0] != e_mat->size[0]) &&
        ((y->size[0] != 1) && (e_mat->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(y->size[0], e_mat->size[0], &v_emlrtECI);
    }
    if (y->size[0] == e_mat->size[0]) {
      loop_ub = e_mat->size[0];
      e_mat->size[0] = y->size[0];
      emxEnsureCapacity_real_T(e_mat, loop_ub);
      e_mat_data = e_mat->data;
      for (i = 0; i < b_loop_ub; i++) {
        e_mat_data[i] = y_data[i] - e_mat_data[i];
      }
    } else {
      minus(e_mat, y);
      e_mat_data = e_mat->data;
    }
    var_draw = (double)e_mat->size[0] + 50.0;
    c_dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
    loop_ub = b_betagl->size[0];
    b_betagl->size[0] = e_mat->size[0];
    emxEnsureCapacity_real_T(b_betagl, loop_ub);
    b_x_data = b_betagl->data;
    loop_ub = e_mat->size[0] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b_x_data[i] = e_mat_data[i];
    }
    d1 = d0 + d_mtimes(b_betagl, e_mat);
    emxFree_real_T(&b_betagl);
    emxFree_real_T(&e_mat);
  }
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  var_draw /= 2.0;
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(var_draw);
  return 1.0 / (var_draw * 2.0 / d1);
}

double c_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0)
{
  emxArray_real_T *b_betagl;
  emxArray_real_T *b_x;
  emxArray_real_T *e_mat;
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double var_draw;
  double *b_x_data;
  double *e_mat_data;
  int b_loop_ub;
  int i;
  int loop_ub;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  b_dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
  emxInit_real_T(&b_x, 2);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  b_x_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = x_data[i];
  }
  emxInit_real_T(&b_betagl, 1);
  loop_ub = b_betagl->size[0];
  b_betagl->size[0] = betagl->size[0];
  emxEnsureCapacity_real_T(b_betagl, loop_ub);
  b_x_data = b_betagl->data;
  loop_ub = betagl->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = betagl_data[i];
  }
  emxInit_real_T(&e_mat, 1);
  c_mtimes(b_x, b_betagl, e_mat);
  emxFree_real_T(&b_x);
  b_loop_ub = y->size[0];
  if ((y->size[0] != e_mat->size[0]) &&
      ((y->size[0] != 1) && (e_mat->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], e_mat->size[0], &v_emlrtECI);
  }
  if (y->size[0] == e_mat->size[0]) {
    loop_ub = e_mat->size[0];
    e_mat->size[0] = y->size[0];
    emxEnsureCapacity_real_T(e_mat, loop_ub);
    e_mat_data = e_mat->data;
    for (i = 0; i < b_loop_ub; i++) {
      e_mat_data[i] = y_data[i] - e_mat_data[i];
    }
  } else {
    minus(e_mat, y);
    e_mat_data = e_mat->data;
  }
  c_dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(((double)e_mat->size[0] + 50.0) / 2.0);
  loop_ub = b_betagl->size[0];
  b_betagl->size[0] = e_mat->size[0];
  emxEnsureCapacity_real_T(b_betagl, loop_ub);
  b_x_data = b_betagl->data;
  loop_ub = e_mat->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = e_mat_data[i];
  }
  var_draw = 1.0 / (var_draw * 2.0 / (d0 + d_mtimes(b_betagl, e_mat)));
  emxFree_real_T(&b_betagl);
  emxFree_real_T(&e_mat);
  return var_draw;
}

double d_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0)
{
  emxArray_real_T *b_betagl;
  emxArray_real_T *b_x;
  emxArray_real_T *b_y;
  emxArray_real_T *e_mat;
  double d0_data[2];
  double t2_data[2];
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double var_draw;
  double *b_x_data;
  double *e_mat_data;
  int d0_size[2];
  int b_loop_ub;
  int i;
  int loop_ub;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  emxInit_real_T(&b_y, 2);
  dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
  emxInit_real_T(&b_x, 2);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  b_x_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = x_data[i];
  }
  emxInit_real_T(&b_betagl, 2);
  loop_ub = b_betagl->size[0] * b_betagl->size[1];
  b_betagl->size[0] = betagl->size[0];
  b_betagl->size[1] = 1;
  emxEnsureCapacity_real_T(b_betagl, loop_ub);
  b_x_data = b_betagl->data;
  loop_ub = betagl->size[0] * betagl->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = betagl_data[i];
  }
  f_mtimes(b_x, b_betagl, b_y);
  b_x_data = b_y->data;
  b_loop_ub = y->size[0];
  if ((y->size[0] != b_y->size[0]) &&
      ((y->size[0] != 1) && (b_y->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], b_y->size[0], &v_emlrtECI);
  }
  emxInit_real_T(&e_mat, 2);
  if (y->size[0] == b_y->size[0]) {
    loop_ub = e_mat->size[0] * e_mat->size[1];
    e_mat->size[0] = y->size[0];
    e_mat->size[1] = 1;
    emxEnsureCapacity_real_T(e_mat, loop_ub);
    e_mat_data = e_mat->data;
    for (i = 0; i < b_loop_ub; i++) {
      e_mat_data[i] = y_data[i] - b_x_data[i];
    }
  } else {
    binary_expand_op_132(e_mat, y, b_y);
    e_mat_data = e_mat->data;
  }
  dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = e_mat->size[0];
  b_x->size[1] = e_mat->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  b_x_data = b_x->data;
  loop_ub = e_mat->size[0] * e_mat->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = e_mat_data[i];
  }
  loop_ub = b_betagl->size[0] * b_betagl->size[1];
  b_betagl->size[0] = e_mat->size[0];
  b_betagl->size[1] = e_mat->size[1];
  emxEnsureCapacity_real_T(b_betagl, loop_ub);
  b_x_data = b_betagl->data;
  loop_ub = e_mat->size[0] * e_mat->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_x_data[i] = e_mat_data[i];
  }
  mtimes(b_x, b_betagl, b_y);
  b_x_data = b_y->data;
  emxFree_real_T(&b_betagl);
  emxFree_real_T(&b_x);
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(((double)intlength(e_mat->size[0], 1) + 50.0) / 2.0);
  emxFree_real_T(&e_mat);
  d0_size[0] = b_y->size[0];
  loop_ub = b_y->size[0] * b_y->size[1];
  for (i = 0; i < loop_ub; i++) {
    d0_data[i] = d0 + b_x_data[i];
  }
  int t2_size[2];
  emxFree_real_T(&b_y);
  mrdiv(var_draw * 2.0, d0_data, d0_size, t2_data, t2_size);
  return 1.0 / t2_data[0];
}

/* End of code generation (GEN_SIG.c) */
