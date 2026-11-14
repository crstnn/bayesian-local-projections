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
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <emmintrin.h>
#include <string.h>

/* Function Definitions */
void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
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
  static rtEqualityCheckInfo b_emlrtECI = {
      1,        /* nDims */
      19,       /* lineNo */
      "ols_fcn" /* fName */
  };
  emxArray_real_T *b_y;
  const double *x_data;
  const double *y_data;
  double b_u;
  double sigu2;
  double *b_data;
  double *u_data;
  int i;
  int i1;
  int i2;
  int i3;
  int loop_ub;
  int scalarLB;
  int vectorUB;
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
  loop_ub = x->size[1];
  i = x->size[0];
  scalarLB = b_y->size[0] * b_y->size[1];
  b_y->size[0] = x->size[1];
  b_y->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_y, scalarLB);
  b_data = b_y->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_u = 0.0;
      for (i3 = 0; i3 < i; i3++) {
        b_u += x_data[i3 + x->size[0] * i2] * x_data[i3 + x->size[0] * i1];
      }
      b_data[i2 + b_y->size[0] * i1] = b_u;
    }
  }
  b_dynamic_size_checks(x, y, x->size[0], y->size[0]);
  scalarLB = b->size[0];
  b->size[0] = x->size[1];
  emxEnsureCapacity_real_T(b, scalarLB);
  b_data = b->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_u = 0.0;
    for (i2 = 0; i2 < i; i2++) {
      b_u += x_data[i2 + x->size[0] * i1] * y_data[i2];
    }
    b_data[i1] = b_u;
  }
  b_mldivide(b_y, b);
  b_data = b->data;
  b_dynamic_size_checks(x, b, x->size[1], b->size[0]);
  scalarLB = u->size[0];
  u->size[0] = x->size[0];
  emxEnsureCapacity_real_T(u, scalarLB);
  u_data = u->data;
  for (i1 = 0; i1 < i; i1++) {
    u_data[i1] = 0.0;
  }
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_u = b_data[i1];
    scalarLB = (i / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i2 = 0; i2 <= vectorUB; i2 += 2) {
      _mm_storeu_pd(
          &u_data[i2],
          _mm_add_pd(_mm_loadu_pd(&u_data[i2]),
                     _mm_mul_pd(_mm_loadu_pd(&x_data[i2 + x->size[0] * i1]),
                                _mm_set1_pd(b_u))));
    }
    for (i2 = scalarLB; i2 < i; i2++) {
      u_data[i2] += x_data[i2 + x->size[0] * i1] * b_u;
    }
  }
  loop_ub = y->size[0];
  if ((y->size[0] != u->size[0]) && ((y->size[0] != 1) && (u->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], u->size[0], &b_emlrtECI);
  }
  if (y->size[0] == u->size[0]) {
    scalarLB = u->size[0];
    u->size[0] = y->size[0];
    emxEnsureCapacity_real_T(u, scalarLB);
    u_data = u->data;
    scalarLB = (y->size[0] / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i1 = 0; i1 <= vectorUB; i1 += 2) {
      _mm_storeu_pd(&u_data[i1], _mm_sub_pd(_mm_loadu_pd(&y_data[i1]),
                                            _mm_loadu_pd(&u_data[i1])));
    }
    for (i1 = scalarLB; i1 < loop_ub; i1++) {
      u_data[i1] = y_data[i1] - u_data[i1];
    }
  } else {
    b_minus(u, y);
    u_data = u->data;
  }
  c_dynamic_size_checks(u, u, u->size[0], u->size[0]);
  scalarLB = u->size[0];
  b_u = 0.0;
  for (i1 = 0; i1 < scalarLB; i1++) {
    b_u += u_data[i1] * u_data[i1];
  }
  sigu2 = b_u / (double)(u->size[0] - b->size[0]);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  emxInit_real_T(&b, 2);
  inv(b_y, b);
  emxFree_real_T(&b_y);
  diag(b, se);
  emxFree_real_T(&b);
  c_sqrt(se);
  b_data = se->data;
  b_u = sigu2;
  b_sqrt(&b_u);
  scalarLB = se->size[0];
  vectorUB = (se->size[0] / 2) << 1;
  loop_ub = vectorUB - 2;
  for (i1 = 0; i1 <= loop_ub; i1 += 2) {
    _mm_storeu_pd(&b_data[i1],
                  _mm_mul_pd(_mm_set1_pd(b_u), _mm_loadu_pd(&b_data[i1])));
  }
  for (i1 = vectorUB; i1 < scalarLB; i1++) {
    b_data[i1] *= b_u;
  }
  return sigu2;
}

/* End of code generation (ols_fcn.c) */
