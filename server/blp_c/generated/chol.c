/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * chol.c
 *
 * Code generation for function 'chol'
 *
 */

/* Include files */
#include "chol.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "lapacke.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo db_emlrtRTEI = {
    56,    /* lineNo */
    "chol" /* fName */
};

static rtRunTimeErrorInfo eb_emlrtRTEI = {
    109,   /* lineNo */
    "chol" /* fName */
};

static const char cv5[19] = {'L', 'A', 'P', 'A', 'C', 'K', 'E', '_', 'd', 'p',
                             'o', 't', 'r', 'f', '_', 'w', 'o', 'r', 'k'};

/* Function Declarations */
static void qb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void qb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Matrix must be positive definite.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_chol(emxArray_real_T *A)
{
  double *A_data;
  int i;
  int j;
  int n;
  int u0;
  A_data = A->data;
  if (A->size[0] != A->size[1]) {
    k_rtErrorWithMessageID(db_emlrtRTEI.fName, db_emlrtRTEI.lineNo);
  }
  u0 = A->size[0];
  n = A->size[1];
  if (u0 <= n) {
    n = u0;
  }
  if (n != 0) {
    lapack_int info_t;
    info_t = LAPACKE_dpotrf_work(LAPACK_COL_MAJOR, 'U', (lapack_int)n,
                                 &A_data[0], (lapack_int)A->size[0]);
    if ((int)info_t < 0) {
      if ((int)info_t == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
      } else {
        i_rtErrorWithMessageID(cv5, (int)info_t, h_emlrtRTEI.fName,
                               h_emlrtRTEI.lineNo);
      }
    }
    if ((int)info_t != 0) {
      n = (int)info_t - 1;
    }
    for (j = 0; j <= n - 2; j++) {
      if ((j + 2 <= n) && (n > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (i = j + 2; i <= n; i++) {
        A_data[(i + A->size[0] * j) - 1] = 0.0;
      }
    }
    if ((int)info_t != 0) {
      qb_rtErrorWithMessageID(eb_emlrtRTEI.fName, eb_emlrtRTEI.lineNo);
    }
  }
}

void c_chol(double *A)
{
  double b_A;
  int info;
  b_A = *A;
  info = 0;
  if (*A > 0.0) {
    b_A = sqrt(*A);
  } else {
    info = 1;
  }
  *A = b_A;
  if (info != 0) {
    qb_rtErrorWithMessageID(eb_emlrtRTEI.fName, eb_emlrtRTEI.lineNo);
  }
}

int chol(emxArray_real_T *A, int *jmax)
{
  double *A_data;
  int flag;
  int i;
  int j;
  int n;
  A_data = A->data;
  if (A->size[0] != A->size[1]) {
    k_rtErrorWithMessageID(db_emlrtRTEI.fName, db_emlrtRTEI.lineNo);
  }
  flag = A->size[0];
  n = A->size[1];
  if (flag <= n) {
    n = flag;
  }
  *jmax = 0;
  flag = 0;
  if (n != 0) {
    lapack_int info_t;
    info_t = LAPACKE_dpotrf_work(LAPACK_COL_MAJOR, 'U', (lapack_int)n,
                                 &A_data[0], (lapack_int)A->size[0]);
    if ((int)info_t < 0) {
      if ((int)info_t == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
      } else {
        i_rtErrorWithMessageID(cv5, (int)info_t, h_emlrtRTEI.fName,
                               h_emlrtRTEI.lineNo);
      }
    }
    flag = (int)info_t;
    if ((int)info_t == 0) {
      *jmax = n;
    } else {
      *jmax = (int)info_t - 1;
    }
    for (j = 0; j <= *jmax - 2; j++) {
      if ((j + 2 <= *jmax) && (*jmax > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (i = j + 2; i <= *jmax; i++) {
        A_data[(i + A->size[0] * j) - 1] = 0.0;
      }
    }
  }
  return flag;
}

/* End of code generation (chol.c) */
