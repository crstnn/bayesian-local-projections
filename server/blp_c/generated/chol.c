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
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "xpotrf.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo m_emlrtRTEI = {
    56,    /* lineNo */
    "chol" /* fName */
};

/* Function Declarations */
static void x_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void x_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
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
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      109,   /* lineNo */
      "chol" /* fName */
  };
  double *A_data;
  int i;
  int j;
  int n;
  int u0;
  if (A->size[0] != A->size[1]) {
    g_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  u0 = A->size[0];
  n = A->size[1];
  if (u0 <= n) {
    n = u0;
  }
  if (n != 0) {
    u0 = xpotrf(n, A, A->size[0]);
    A_data = A->data;
    if (u0 != 0) {
      n = u0 - 1;
    }
    for (j = 0; j <= n - 2; j++) {
      if ((j + 2 <= n) && (n > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (i = j + 2; i <= n; i++) {
        A_data[(i + A->size[0] * j) - 1] = 0.0;
      }
    }
    if (u0 != 0) {
      x_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
  }
}

int chol(emxArray_real_T *A, int *jmax)
{
  double *A_data;
  int flag;
  int i;
  int j;
  int n;
  if (A->size[0] != A->size[1]) {
    g_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  flag = A->size[0];
  n = A->size[1];
  if (flag <= n) {
    n = flag;
  }
  *jmax = 0;
  flag = 0;
  if (n != 0) {
    flag = xpotrf(n, A, A->size[0]);
    A_data = A->data;
    if (flag == 0) {
      *jmax = n;
    } else {
      *jmax = flag - 1;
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
