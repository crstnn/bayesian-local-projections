/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xgeqp3.c
 *
 * Code generation for function 'xgeqp3'
 *
 */

/* Include files */
#include "xgeqp3.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "lapacke.h"
#include <string.h>

/* Function Definitions */
void xgeqp3(emxArray_real_T *A, emxArray_real_T *tau, emxArray_int32_T *jpvt)
{
  static const char fname[14] = {'L', 'A', 'P', 'A', 'C', 'K', 'E',
                                 '_', 'd', 'g', 'e', 'q', 'p', '3'};
  lapack_int *jpvt_t_data;
  emxArray_lapack_int *jpvt_t;
  double *A_data;
  double *tau_data;
  int i;
  int k;
  int minmana;
  int minmn;
  int na;
  int u0;
  int *jpvt_data;
  A_data = A->data;
  minmn = A->size[0];
  na = A->size[1];
  u0 = jpvt->size[0] * jpvt->size[1];
  jpvt->size[0] = 1;
  jpvt->size[1] = na;
  emxEnsureCapacity_int32_T(jpvt, u0);
  jpvt_data = jpvt->data;
  for (k = 0; k < na; k++) {
    jpvt_data[k] = 0;
  }
  u0 = A->size[0];
  minmana = A->size[1];
  if (u0 <= minmana) {
    minmana = u0;
  }
  u0 = tau->size[0];
  tau->size[0] = minmana;
  emxEnsureCapacity_real_T(tau, u0);
  tau_data = tau->data;
  emxInit_lapack_int(&jpvt_t);
  if ((A->size[0] == 0) || (A->size[1] == 0) || (A->size[0] < 1) ||
      (A->size[1] < 1)) {
    u0 = tau->size[0];
    tau->size[0] = minmana;
    emxEnsureCapacity_real_T(tau, u0);
    tau_data = tau->data;
    for (k = 0; k < minmana; k++) {
      tau_data[k] = 0.0;
    }
    if (A->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < na; k++) {
      jpvt_data[k] = k + 1;
    }
  } else {
    lapack_int info_t;
    bool guard1;
    u0 = jpvt_t->size[0];
    jpvt_t->size[0] = na;
    emxEnsureCapacity_lapack_int(jpvt_t, u0);
    jpvt_t_data = jpvt_t->data;
    for (k = 0; k < na; k++) {
      jpvt_t_data[k] = (lapack_int)0;
    }
    info_t = LAPACKE_dgeqp3(
        LAPACK_COL_MAJOR, (lapack_int)A->size[0], (lapack_int)A->size[1],
        &A_data[0], (lapack_int)A->size[0], &jpvt_t_data[0], &tau_data[0]);
    guard1 = false;
    if ((int)info_t != 0) {
      if ((int)info_t != -4) {
        if ((int)info_t == (int)LAPACK_WORK_MEMORY_ERROR) {
          h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
        } else {
          j_rtErrorWithMessageID(fname, (int)info_t, h_emlrtRTEI.fName,
                                 h_emlrtRTEI.lineNo);
        }
      } else {
        if (A->size[1] > 2147483646) {
          eml_int_forloop_overflow_error();
        }
        for (k = 0; k < na; k++) {
          if (minmn > 2147483646) {
            eml_int_forloop_overflow_error();
          }
          for (i = 0; i < minmn; i++) {
            A_data[k * minmn + i] = rtNaN;
          }
        }
        u0 = A->size[0];
        minmn = A->size[1];
        if (u0 <= minmn) {
          minmn = u0;
        }
        if (minmn > 2147483646) {
          eml_int_forloop_overflow_error();
        }
        for (k = 0; k < minmn; k++) {
          tau_data[k] = rtNaN;
        }
        if ((minmn + 1 <= minmana) && (minmana > 2147483646)) {
          eml_int_forloop_overflow_error();
        }
        for (k = minmn + 1; k <= minmana; k++) {
          tau_data[k - 1] = 0.0;
        }
        if (A->size[1] > 2147483646) {
          eml_int_forloop_overflow_error();
        }
        for (k = 0; k < na; k++) {
          jpvt_data[k] = k + 1;
        }
      }
    } else {
      guard1 = true;
    }
    if (guard1) {
      if (A->size[1] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (k = 0; k < na; k++) {
        jpvt_data[k] = (int)jpvt_t_data[k];
      }
    }
  }
  emxFree_lapack_int(&jpvt_t);
}

/* End of code generation (xgeqp3.c) */
