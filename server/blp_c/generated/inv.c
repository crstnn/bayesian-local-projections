/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * inv.c
 *
 * Code generation for function 'inv'
 *
 */

/* Include files */
#include "inv.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "xtrsm.h"
#include "xzgetrf.h"
#include <string.h>

/* Function Definitions */
void inv(const emxArray_real_T *x, emxArray_real_T *y)
{
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      14,   /* lineNo */
      "inv" /* fName */
  };
  emxArray_int32_T *ipiv;
  emxArray_int32_T *p;
  emxArray_real_T *b_x;
  const double *x_data;
  double *b_x_data;
  double *y_data;
  int i;
  int j;
  int k;
  int *ipiv_data;
  int *p_data;
  x_data = x->data;
  if (x->size[0] != x->size[1]) {
    g_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    int loop_ub;
    loop_ub = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, loop_ub);
    y_data = y->data;
    loop_ub = x->size[0] * x->size[1];
    for (k = 0; k < loop_ub; k++) {
      y_data[k] = x_data[k];
    }
  } else {
    int b_loop_ub;
    int loop_ub;
    int n;
    n = x->size[0];
    loop_ub = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, loop_ub);
    y_data = y->data;
    b_loop_ub = x->size[0] * x->size[1];
    for (k = 0; k < b_loop_ub; k++) {
      y_data[k] = 0.0;
    }
    emxInit_real_T(&b_x, 2);
    loop_ub = b_x->size[0] * b_x->size[1];
    b_x->size[0] = x->size[0];
    b_x->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_x, loop_ub);
    b_x_data = b_x->data;
    for (k = 0; k < b_loop_ub; k++) {
      b_x_data[k] = x_data[k];
    }
    emxInit_int32_T(&ipiv, 2);
    xzgetrf(x->size[0], x->size[0], b_x, x->size[0], ipiv);
    ipiv_data = ipiv->data;
    b_x_data = b_x->data;
    emxInit_int32_T(&p, 2);
    eml_integer_colon_dispatcher(x->size[0], p);
    p_data = p->data;
    loop_ub = ipiv->size[1];
    for (k = 0; k < loop_ub; k++) {
      b_loop_ub = ipiv_data[k];
      if (b_loop_ub > k + 1) {
        int pipk;
        pipk = p_data[b_loop_ub - 1];
        p_data[b_loop_ub - 1] = p_data[k];
        p_data[k] = pipk;
      }
    }
    emxFree_int32_T(&ipiv);
    if (x->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < n; k++) {
      loop_ub = p_data[k];
      y_data[k + y->size[0] * (loop_ub - 1)] = 1.0;
      if ((k + 1 <= n) && (n > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (j = k + 1; j <= n; j++) {
        if (y_data[(j + y->size[0] * (loop_ub - 1)) - 1] != 0.0) {
          for (i = j + 1; i <= n; i++) {
            y_data[(i + y->size[0] * (loop_ub - 1)) - 1] -=
                y_data[(j + y->size[0] * (loop_ub - 1)) - 1] *
                b_x_data[(i + b_x->size[0] * (j - 1)) - 1];
          }
        }
      }
    }
    emxFree_int32_T(&p);
    xtrsm(x->size[0], x->size[0], b_x, x->size[0], y, x->size[0]);
    emxFree_real_T(&b_x);
  }
}

/* End of code generation (inv.c) */
