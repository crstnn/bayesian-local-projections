/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mldivide.c
 *
 * Code generation for function 'mldivide'
 *
 */

/* Include files */
#include "mldivide.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xgeqp3.h"
#include "xtrsm.h"
#include "xzgetrf.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo g_emlrtRTEI = {
    12,       /* lineNo */
    "xzgetrs" /* fName */
};

static rtRunTimeErrorInfo h_emlrtRTEI = {
    16,        /* lineNo */
    "mldivide" /* fName */
};

/* Function Declarations */
static void l_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void l_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "The call site of the LAPACK routine xGETRS requires unimplemented "
          "functionality of the reference implementation. It currently on"
          "ly supports ia0=1, lda=size(A,1), ib0=1, and ldb=size(B,1).");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_mldivide(const emxArray_real_T *A, emxArray_real_T *B)
{
  emxArray_int32_T *jpvt;
  emxArray_real_T *b_A;
  emxArray_real_T *b_B;
  emxArray_real_T *tau;
  const double *A_data;
  double *B_data;
  double *b_A_data;
  double *b_B_data;
  double *tau_data;
  int b_i;
  int i;
  int *jpvt_data;
  B_data = B->data;
  A_data = A->data;
  if (B->size[0] != A->size[0]) {
    m_rtErrorWithMessageID(h_emlrtRTEI.fName, h_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_real_T(&b_B, 1);
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0)) {
    int b_kAcol;
    int kAcol;
    kAcol = A->size[1];
    b_kAcol = B->size[0];
    B->size[0] = A->size[1];
    emxEnsureCapacity_real_T(B, b_kAcol);
    B_data = B->data;
    for (i = 0; i < kAcol; i++) {
      B_data[i] = 0.0;
    }
  } else if (A->size[0] == A->size[1]) {
    double temp;
    int LDA;
    int b_kAcol;
    int n;
    b_kAcol = A->size[0];
    n = A->size[1];
    if (b_kAcol <= n) {
      n = b_kAcol;
    }
    b_kAcol = B->size[0];
    if (b_kAcol <= n) {
      n = b_kAcol;
    }
    b_kAcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, b_kAcol);
    b_A_data = b_A->data;
    b_kAcol = A->size[0] * A->size[1];
    for (i = 0; i < b_kAcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xzgetrf(n, n, b_A, A->size[0], jpvt);
    jpvt_data = jpvt->data;
    b_A_data = b_A->data;
    if (A->size[0] != b_A->size[0]) {
      l_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
    }
    LDA = b_A->size[0];
    for (i = 0; i <= n - 2; i++) {
      b_kAcol = jpvt_data[i];
      if (b_kAcol != i + 1) {
        temp = B_data[i];
        B_data[i] = B_data[b_kAcol - 1];
        B_data[b_kAcol - 1] = temp;
      }
    }
    if (n > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (i = 0; i < n; i++) {
      b_kAcol = LDA * i;
      if (B_data[i] != 0.0) {
        for (b_i = i + 2; b_i <= n; b_i++) {
          B_data[b_i - 1] -= B_data[i] * b_A_data[(b_i + b_kAcol) - 1];
        }
      }
    }
    for (i = n; i >= 1; i--) {
      int kAcol;
      kAcol = LDA * (i - 1);
      temp = B_data[i - 1];
      if (temp != 0.0) {
        temp /= b_A_data[(i + kAcol) - 1];
        B_data[i - 1] = temp;
        for (b_i = 0; b_i <= i - 2; b_i++) {
          B_data[b_i] -= B_data[i - 1] * b_A_data[b_i + kAcol];
        }
      }
    }
  } else {
    int LDA;
    int b_kAcol;
    int kAcol;
    b_kAcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, b_kAcol);
    b_A_data = b_A->data;
    b_kAcol = A->size[0] * A->size[1];
    for (i = 0; i < b_kAcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    tau_data = tau->data;
    b_A_data = b_A->data;
    LDA = rankFromQR(b_A);
    kAcol = B->size[0];
    b_kAcol = b_B->size[0];
    b_B->size[0] = kAcol;
    emxEnsureCapacity_real_T(b_B, b_kAcol);
    b_B_data = b_B->data;
    for (i = 0; i < kAcol; i++) {
      b_B_data[i] = B_data[i];
    }
    kAcol = b_A->size[1];
    b_kAcol = B->size[0];
    B->size[0] = b_A->size[1];
    emxEnsureCapacity_real_T(B, b_kAcol);
    B_data = B->data;
    for (i = 0; i < kAcol; i++) {
      B_data[i] = 0.0;
    }
    b_kAcol = b_A->size[0];
    kAcol = b_A->size[1];
    if (b_kAcol <= kAcol) {
      kAcol = b_kAcol;
    }
    if (kAcol > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (b_i = 0; b_i < kAcol; b_i++) {
      b_kAcol = b_A->size[0];
      if (tau_data[b_i] != 0.0) {
        double temp;
        temp = b_B_data[b_i];
        if ((b_i + 2 <= b_A->size[0]) && (b_A->size[0] > 2147483646)) {
          eml_int_forloop_overflow_error();
        }
        for (i = b_i + 2; i <= b_kAcol; i++) {
          temp += b_A_data[(i + b_A->size[0] * b_i) - 1] * b_B_data[i - 1];
        }
        temp *= tau_data[b_i];
        if (temp != 0.0) {
          b_B_data[b_i] -= temp;
          for (i = b_i + 2; i <= b_kAcol; i++) {
            b_B_data[i - 1] -= b_A_data[(i + b_A->size[0] * b_i) - 1] * temp;
          }
        }
      }
    }
    if (LDA > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (i = 0; i < LDA; i++) {
      B_data[jpvt_data[i] - 1] = b_B_data[i];
    }
    for (i = LDA; i >= 1; i--) {
      b_kAcol = jpvt_data[i - 1];
      B_data[b_kAcol - 1] /= b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
      for (b_i = 0; b_i <= i - 2; b_i++) {
        B_data[jpvt_data[b_i] - 1] -=
            B_data[b_kAcol - 1] * b_A_data[b_i + b_A->size[0] * (i - 1)];
      }
    }
  }
  emxFree_real_T(&b_B);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

void mldivide(const emxArray_real_T *A, const emxArray_real_T *B,
              emxArray_real_T *Y)
{
  emxArray_int32_T *jpvt;
  emxArray_real_T *b_A;
  emxArray_real_T *b_B;
  emxArray_real_T *tau;
  const double *A_data;
  const double *B_data;
  double *Y_data;
  double *b_A_data;
  double *b_B_data;
  double *tau_data;
  int c_i;
  int i;
  int j;
  int *jpvt_data;
  B_data = B->data;
  A_data = A->data;
  if (B->size[0] != A->size[0]) {
    m_rtErrorWithMessageID(h_emlrtRTEI.fName, h_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_real_T(&b_B, 2);
  if ((A->size[0] == 0) || (A->size[1] == 0) ||
      ((B->size[0] == 0) || (B->size[1] == 0))) {
    int jBcol;
    jBcol = Y->size[0] * Y->size[1];
    Y->size[0] = A->size[1];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, jBcol);
    Y_data = Y->data;
    jBcol = A->size[1] * B->size[1];
    for (i = 0; i < jBcol; i++) {
      Y_data[i] = 0.0;
    }
  } else if (A->size[0] == A->size[1]) {
    int jBcol;
    int n;
    int nrhs;
    bool overflow;
    jBcol = Y->size[0] * Y->size[1];
    Y->size[0] = B->size[0];
    nrhs = B->size[1];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, jBcol);
    Y_data = Y->data;
    jBcol = B->size[0] * B->size[1];
    for (i = 0; i < jBcol; i++) {
      Y_data[i] = B_data[i];
    }
    jBcol = A->size[0];
    n = A->size[1];
    if (jBcol <= n) {
      n = jBcol;
    }
    jBcol = B->size[0];
    if (jBcol <= n) {
      n = jBcol;
    }
    jBcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, jBcol);
    b_A_data = b_A->data;
    jBcol = A->size[0] * A->size[1];
    for (i = 0; i < jBcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xzgetrf(n, n, b_A, A->size[0], jpvt);
    jpvt_data = jpvt->data;
    b_A_data = b_A->data;
    if (A->size[0] != b_A->size[0]) {
      l_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
    }
    for (i = 0; i <= n - 2; i++) {
      jBcol = jpvt_data[i];
      if (jBcol != i + 1) {
        if (nrhs > 2147483646) {
          eml_int_forloop_overflow_error();
        }
        for (j = 0; j < nrhs; j++) {
          double temp;
          temp = Y_data[i + Y->size[0] * j];
          Y_data[i + Y->size[0] * j] = Y_data[(jBcol + Y->size[0] * j) - 1];
          Y_data[(jBcol + Y->size[0] * j) - 1] = temp;
        }
      }
    }
    if (B->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    overflow = (n > 2147483646);
    for (i = 0; i < nrhs; i++) {
      jBcol = B->size[0] * i;
      if (overflow) {
        eml_int_forloop_overflow_error();
      }
      for (j = 0; j < n; j++) {
        int kAcol;
        int rankA;
        kAcol = b_A->size[0] * j;
        rankA = j + jBcol;
        if (Y_data[rankA] != 0.0) {
          if ((j + 2 <= n) && (n > 2147483646)) {
            eml_int_forloop_overflow_error();
          }
          for (c_i = j + 2; c_i <= n; c_i++) {
            int b_i;
            b_i = (c_i + jBcol) - 1;
            Y_data[b_i] -= Y_data[rankA] * b_A_data[(c_i + kAcol) - 1];
          }
        }
      }
    }
    xtrsm(n, B->size[1], b_A, b_A->size[0], Y, B->size[0]);
  } else {
    int b_i;
    int jBcol;
    int kAcol;
    int rankA;
    bool overflow;
    jBcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, jBcol);
    b_A_data = b_A->data;
    jBcol = A->size[0] * A->size[1];
    for (i = 0; i < jBcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    tau_data = tau->data;
    b_A_data = b_A->data;
    rankA = rankFromQR(b_A);
    jBcol = b_B->size[0] * b_B->size[1];
    b_B->size[0] = B->size[0];
    b_i = B->size[1];
    b_B->size[1] = B->size[1];
    emxEnsureCapacity_real_T(b_B, jBcol);
    b_B_data = b_B->data;
    jBcol = B->size[0] * B->size[1];
    for (i = 0; i < jBcol; i++) {
      b_B_data[i] = B_data[i];
    }
    jBcol = Y->size[0] * Y->size[1];
    Y->size[0] = b_A->size[1];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, jBcol);
    Y_data = Y->data;
    jBcol = b_A->size[1] * B->size[1];
    for (i = 0; i < jBcol; i++) {
      Y_data[i] = 0.0;
    }
    jBcol = b_A->size[0];
    kAcol = b_A->size[1];
    if (jBcol <= kAcol) {
      kAcol = jBcol;
    }
    if (kAcol > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (j = 0; j < kAcol; j++) {
      jBcol = b_A->size[0];
      if (tau_data[j] != 0.0) {
        if (b_B->size[1] > 2147483646) {
          eml_int_forloop_overflow_error();
        }
        overflow = ((j + 2 <= b_A->size[0]) && (b_A->size[0] > 2147483646));
        for (c_i = 0; c_i < b_i; c_i++) {
          double temp;
          temp = b_B_data[j + b_B->size[0] * c_i];
          if (overflow) {
            eml_int_forloop_overflow_error();
          }
          for (i = j + 2; i <= jBcol; i++) {
            temp += b_A_data[(i + b_A->size[0] * j) - 1] *
                    b_B_data[(i + b_B->size[0] * c_i) - 1];
          }
          temp *= tau_data[j];
          if (temp != 0.0) {
            b_B_data[j + b_B->size[0] * c_i] -= temp;
            for (i = j + 2; i <= jBcol; i++) {
              b_B_data[(i + b_B->size[0] * c_i) - 1] -=
                  b_A_data[(i + b_A->size[0] * j) - 1] * temp;
            }
          }
        }
      }
    }
    if (B->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    overflow = (rankA > 2147483646);
    for (c_i = 0; c_i < b_i; c_i++) {
      if (overflow) {
        eml_int_forloop_overflow_error();
      }
      for (i = 0; i < rankA; i++) {
        Y_data[(jpvt_data[i] + Y->size[0] * c_i) - 1] =
            b_B_data[i + b_B->size[0] * c_i];
      }
      for (i = rankA; i >= 1; i--) {
        jBcol = jpvt_data[i - 1];
        Y_data[(jBcol + Y->size[0] * c_i) - 1] /=
            b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
        for (j = 0; j <= i - 2; j++) {
          Y_data[(jpvt_data[j] + Y->size[0] * c_i) - 1] -=
              Y_data[(jBcol + Y->size[0] * c_i) - 1] *
              b_A_data[j + b_A->size[0] * (i - 1)];
        }
      }
    }
  }
  emxFree_real_T(&b_B);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

/* End of code generation (mldivide.c) */
