/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ols_fcn.c
 *
 * Code generation for function 'ols_fcn'
 *
 */

/* Include files */
#include "ols_fcn.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "inv.h"
#include "mldivide.h"
#include "mtimes.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <string.h>

/* Function Definitions */
void minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 1);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[i * stride_0_0] - in1_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }
  emxFree_real_T(&b_in2);
}

double ols_fcn(const emxArray_real_T *y, const emxArray_real_T *x,
               emxArray_real_T *b, emxArray_real_T *u, emxArray_real_T *se)
{
  static rtEqualityCheckInfo cb_emlrtECI = {
      1,        /* nDims */
      19,       /* lineNo */
      "ols_fcn" /* fName */
  };
  emxArray_real_T *b_x;
  emxArray_real_T *b_y;
  emxArray_real_T *c_x;
  emxArray_real_T *c_y;
  emxArray_real_T *d_y;
  const double *x_data;
  const double *y_data;
  double e_y;
  double sigu2;
  double *b_data;
  double *b_y_data;
  double *u_data;
  int b_loop_ub;
  int i;
  int loop_ub;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Calculates OLS estimates, residuals, and standard errors */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /*  */
  /*  OUTPUTS */
  /* b        OLS point estimates */
  /* u        OLS residuals */
  /* sigu2    residual variance */
  /* se       OLS SEs */
  emxInit_real_T(&b_y, 2);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  emxInit_real_T(&b_x, 2);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  u_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  emxInit_real_T(&c_x, 2);
  loop_ub = c_x->size[0] * c_x->size[1];
  c_x->size[0] = x->size[0];
  c_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(c_x, loop_ub);
  u_data = c_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  mtimes(b_x, c_x, b_y);
  emxInit_real_T(&c_y, 1);
  b_dynamic_size_checks(x, y, x->size[0], y->size[0]);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  u_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  emxInit_real_T(&d_y, 1);
  loop_ub = d_y->size[0];
  d_y->size[0] = y->size[0];
  emxEnsureCapacity_real_T(d_y, loop_ub);
  b_y_data = d_y->data;
  loop_ub = y->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_y_data[i] = y_data[i];
  }
  b_mtimes(b_x, d_y, c_y);
  mldivide(b_y, c_y, b);
  b_data = b->data;
  emxFree_real_T(&c_y);
  b_dynamic_size_checks(x, b, x->size[1], b->size[0]);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  u_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  loop_ub = d_y->size[0];
  d_y->size[0] = b->size[0];
  emxEnsureCapacity_real_T(d_y, loop_ub);
  b_y_data = d_y->data;
  loop_ub = b->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_y_data[i] = b_data[i];
  }
  c_mtimes(b_x, d_y, u);
  b_loop_ub = y->size[0];
  if ((y->size[0] != u->size[0]) && ((y->size[0] != 1) && (u->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], u->size[0], &cb_emlrtECI);
  }
  if (y->size[0] == u->size[0]) {
    loop_ub = u->size[0];
    u->size[0] = y->size[0];
    emxEnsureCapacity_real_T(u, loop_ub);
    u_data = u->data;
    for (i = 0; i < b_loop_ub; i++) {
      u_data[i] = y_data[i] - u_data[i];
    }
  } else {
    minus(u, y);
    u_data = u->data;
  }
  c_dynamic_size_checks(u, u, u->size[0], u->size[0]);
  loop_ub = d_y->size[0];
  d_y->size[0] = u->size[0];
  emxEnsureCapacity_real_T(d_y, loop_ub);
  b_y_data = d_y->data;
  loop_ub = u->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_y_data[i] = u_data[i];
  }
  sigu2 = d_mtimes(d_y, u) / (double)(u->size[0] - b->size[0]);
  emxFree_real_T(&d_y);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  u_data = b_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  loop_ub = c_x->size[0] * c_x->size[1];
  c_x->size[0] = x->size[0];
  c_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(c_x, loop_ub);
  u_data = c_x->data;
  loop_ub = x->size[0] * x->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    u_data[i] = x_data[i];
  }
  mtimes(b_x, c_x, b_y);
  emxFree_real_T(&c_x);
  inv(b_y, b_x);
  emxFree_real_T(&b_y);
  diag(b_x, se);
  emxFree_real_T(&b_x);
  c_sqrt(se);
  u_data = se->data;
  e_y = sigu2;
  b_sqrt(&e_y);
  loop_ub = se->size[0];
  for (i = 0; i < loop_ub; i++) {
    u_data[i] *= e_y;
  }
  return sigu2;
}

/* End of code generation (ols_fcn.c) */
