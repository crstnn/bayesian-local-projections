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
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "cblas.h"
#include "lapacke.h"
#include <string.h>

/* Function Definitions */
void inv(emxArray_real_T *x, emxArray_real_T *y)
{
  static rtRunTimeErrorInfo fb_emlrtRTEI = {
      14,   /* lineNo */
      "inv" /* fName */
  };
  lapack_int *ipiv_t_data;
  emxArray_int32_T *ipiv;
  emxArray_int32_T *p;
  emxArray_lapack_int *ipiv_t;
  emxArray_real_T *b_x;
  double *b_x_data;
  double *x_data;
  double *y_data;
  int b_i;
  int j;
  int k;
  int *ipiv_data;
  int *p_data;
  x_data = x->data;
  if (x->size[0] != x->size[1]) {
    k_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    int yk;
    yk = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, yk);
    y_data = y->data;
    yk = x->size[0] * x->size[1];
    for (k = 0; k < yk; k++) {
      y_data[k] = x_data[k];
    }
  } else {
    lapack_int info_t;
    int i;
    int n;
    int pipk;
    int yk;
    n = x->size[0];
    yk = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, yk);
    y_data = y->data;
    pipk = x->size[0] * x->size[1];
    for (k = 0; k < pipk; k++) {
      y_data[k] = 0.0;
    }
    emxInit_real_T(&b_x, 2);
    yk = b_x->size[0] * b_x->size[1];
    b_x->size[0] = x->size[0];
    b_x->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_x, yk);
    b_x_data = b_x->data;
    for (k = 0; k < pipk; k++) {
      b_x_data[k] = x_data[k];
    }
    emxInit_lapack_int(&ipiv_t);
    yk = ipiv_t->size[0];
    ipiv_t->size[0] = x->size[0];
    emxEnsureCapacity_lapack_int(ipiv_t, yk);
    ipiv_t_data = ipiv_t->data;
    info_t = LAPACKE_dgetrf_work(LAPACK_COL_MAJOR, (lapack_int)x->size[0],
                                 (lapack_int)x->size[0], &b_x_data[0],
                                 (lapack_int)x->size[0], &ipiv_t_data[0]);
    emxInit_int32_T(&ipiv, 2);
    yk = ipiv->size[0] * ipiv->size[1];
    ipiv->size[0] = 1;
    i = ipiv_t->size[0];
    ipiv->size[1] = ipiv_t->size[0];
    emxEnsureCapacity_int32_T(ipiv, yk);
    ipiv_data = ipiv->data;
    if ((int)info_t < 0) {
      if ((int)info_t == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
      } else {
        i_rtErrorWithMessageID(cv1, (int)info_t, h_emlrtRTEI.fName,
                               h_emlrtRTEI.lineNo);
      }
    }
    for (k = 0; k < i; k++) {
      ipiv_data[k] = (int)ipiv_t_data[k];
    }
    emxFree_lapack_int(&ipiv_t);
    emxInit_int32_T(&p, 2);
    yk = p->size[0] * p->size[1];
    p->size[0] = 1;
    p->size[1] = n;
    emxEnsureCapacity_int32_T(p, yk);
    p_data = p->data;
    p_data[0] = 1;
    yk = 1;
    if (x->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 2; k <= n; k++) {
      yk++;
      p_data[k - 1] = yk;
    }
    for (k = 0; k < i; k++) {
      yk = ipiv_data[k];
      if (yk > k + 1) {
        pipk = p_data[yk - 1];
        p_data[yk - 1] = p_data[k];
        p_data[k] = pipk;
      }
    }
    emxFree_int32_T(&ipiv);
    for (k = 0; k < n; k++) {
      yk = p_data[k];
      y_data[k + y->size[0] * (yk - 1)] = 1.0;
      if ((k + 1 <= n) && (n > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (j = k + 1; j <= n; j++) {
        if (y_data[(j + y->size[0] * (yk - 1)) - 1] != 0.0) {
          for (b_i = j + 1; b_i <= n; b_i++) {
            y_data[(b_i + y->size[0] * (yk - 1)) - 1] -=
                y_data[(j + y->size[0] * (yk - 1)) - 1] *
                b_x_data[(b_i + b_x->size[0] * (j - 1)) - 1];
          }
        }
      }
    }
    emxFree_int32_T(&p);
    cblas_dtrsm(CblasColMajor, CblasLeft, CblasUpper, CblasNoTrans,
                CblasNonUnit, (int)x->size[0], (int)x->size[0], 1.0,
                &b_x_data[0], (int)x->size[0], &y_data[0], (int)x->size[0]);
    emxFree_real_T(&b_x);
  }
}

/* End of code generation (inv.c) */
