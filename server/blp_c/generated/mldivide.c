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
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "infocheck.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xgeqp3.h"
#include "lapacke.h"
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo f_emlrtRTEI = {
    16,        /* lineNo */
    "mldivide" /* fName */
};

/* Function Definitions */
void b_mldivide(const emxArray_real_T *A, emxArray_real_T *B,
                emxArray_real_T *Y)
{
  lapack_int LDA;
  lapack_int N;
  lapack_int nrc_t;
  lapack_int *IPIV_data;
  emxArray_int32_T *jpvt;
  emxArray_lapack_int *IPIV;
  emxArray_real_T *b_A;
  emxArray_real_T *tau;
  const double *A_data;
  double *B_data;
  double *Y_data;
  double *b_A_data;
  double *tau_data;
  int c_i;
  int i;
  int j;
  int k;
  int *jpvt_data;
  B_data = B->data;
  A_data = A->data;
  if (B->size[0] != A->size[0]) {
    g_rtErrorWithMessageID(f_emlrtRTEI.fName, f_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_lapack_int(&IPIV);
  if ((A->size[0] == 0) || (A->size[1] == 0) ||
      ((B->size[0] == 0) || (B->size[1] == 0))) {
    int m;
    m = Y->size[0] * Y->size[1];
    Y->size[0] = A->size[1];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, m);
    Y_data = Y->data;
    m = A->size[1] * B->size[1];
    for (i = 0; i < m; i++) {
      Y_data[i] = 0.0;
    }
  } else if (A->size[0] == A->size[1]) {
    lapack_int INFO;
    int m;
    int mn;
    m = Y->size[0] * Y->size[1];
    Y->size[0] = B->size[0];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, m);
    Y_data = Y->data;
    m = B->size[0] * B->size[1];
    for (i = 0; i < m; i++) {
      Y_data[i] = B_data[i];
    }
    m = A->size[0];
    mn = A->size[1];
    if (m <= mn) {
      mn = m;
    }
    m = B->size[0];
    if (m <= mn) {
      mn = m;
    }
    m = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, m);
    b_A_data = b_A->data;
    m = A->size[0] * A->size[1];
    for (i = 0; i < m; i++) {
      b_A_data[i] = A_data[i];
    }
    m = IPIV->size[0];
    IPIV->size[0] = mn;
    emxEnsureCapacity_lapack_int(IPIV, m);
    IPIV_data = IPIV->data;
    N = (lapack_int)mn;
    LDA = (lapack_int)b_A->size[0];
    INFO = LAPACKE_dgetrf_work(LAPACK_COL_MAJOR, N, N, &b_A_data[0], LDA,
                               &IPIV_data[0]);
    if ((int)INFO < 0) {
      if ((int)INFO == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
      } else {
        i_rtErrorWithMessageID(cv1, (int)INFO, h_emlrtRTEI.fName,
                               h_emlrtRTEI.lineNo);
      }
    }
    LAPACKE_dgetrs_work(LAPACK_COL_MAJOR, 'N', N, (lapack_int)B->size[1],
                        &b_A_data[0], LDA, &IPIV_data[0], &Y_data[0],
                        (lapack_int)B->size[0]);
  } else {
    int m;
    int nb;
    int rankA;
    bool overflow;
    m = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, m);
    b_A_data = b_A->data;
    m = A->size[0] * A->size[1];
    for (i = 0; i < m; i++) {
      b_A_data[i] = A_data[i];
    }
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    tau_data = tau->data;
    b_A_data = b_A->data;
    rankA = rankFromQR(b_A);
    nb = B->size[1];
    m = Y->size[0] * Y->size[1];
    Y->size[0] = b_A->size[1];
    Y->size[1] = B->size[1];
    emxEnsureCapacity_real_T(Y, m);
    Y_data = Y->data;
    m = b_A->size[1] * B->size[1];
    for (i = 0; i < m; i++) {
      Y_data[i] = 0.0;
    }
    if ((b_A->size[0] != 0) && (b_A->size[1] != 0)) {
      lapack_int info_t;
      int mn;
      nrc_t = (lapack_int)B->size[0];
      m = b_A->size[0];
      mn = b_A->size[1];
      if (m <= mn) {
        mn = m;
      }
      info_t = LAPACKE_dormqr(LAPACK_COL_MAJOR, 'L', 'T', nrc_t,
                              (lapack_int)B->size[1], (lapack_int)mn,
                              &b_A_data[0], (lapack_int)b_A->size[0],
                              &tau_data[0], &B_data[0], nrc_t);
      if (infocheck((int)info_t)) {
        if (((int)info_t == -10) && (B->size[1] > 1)) {
          m = b_A->size[0];
          mn = b_A->size[1];
          if (m <= mn) {
            mn = m;
          }
          if (mn > 2147483646) {
            eml_int_forloop_overflow_error();
          }
          m = b_A->size[0];
          for (j = 0; j < mn; j++) {
            int b_i;
            b_i = B->size[1];
            if (tau_data[j] != 0.0) {
              if (B->size[1] > 2147483646) {
                eml_int_forloop_overflow_error();
              }
              overflow = ((j + 2 <= m) && (m > 2147483646));
              for (k = 0; k < b_i; k++) {
                double wj;
                wj = B_data[j + B->size[0] * k];
                if (overflow) {
                  eml_int_forloop_overflow_error();
                }
                for (i = j + 2; i <= m; i++) {
                  wj += b_A_data[(i + b_A->size[0] * j) - 1] *
                        B_data[(i + B->size[0] * k) - 1];
                }
                wj *= tau_data[j];
                if (wj != 0.0) {
                  B_data[j + B->size[0] * k] -= wj;
                  for (c_i = j + 2; c_i <= m; c_i++) {
                    B_data[(c_i + B->size[0] * k) - 1] -=
                        b_A_data[(c_i + b_A->size[0] * j) - 1] * wj;
                  }
                }
              }
            }
          }
        } else {
          int b_i;
          m = B->size[0];
          mn = B->size[1];
          b_i = B->size[0] * B->size[1];
          B->size[0] = m;
          B->size[1] = mn;
          emxEnsureCapacity_real_T(B, b_i);
          B_data = B->data;
          m *= mn;
          for (i = 0; i < m; i++) {
            B_data[i] = rtNaN;
          }
        }
      }
    }
    if (nb > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    overflow = (rankA > 2147483646);
    for (j = 0; j < nb; j++) {
      if (overflow) {
        eml_int_forloop_overflow_error();
      }
      for (i = 0; i < rankA; i++) {
        Y_data[(jpvt_data[i] + Y->size[0] * j) - 1] =
            B_data[i + B->size[0] * j];
      }
      for (i = rankA; i >= 1; i--) {
        m = jpvt_data[i - 1];
        Y_data[(m + Y->size[0] * j) - 1] /=
            b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
        for (c_i = 0; c_i <= i - 2; c_i++) {
          Y_data[(jpvt_data[c_i] + Y->size[0] * j) - 1] -=
              Y_data[(m + Y->size[0] * j) - 1] *
              b_A_data[c_i + b_A->size[0] * (i - 1)];
        }
      }
    }
  }
  emxFree_lapack_int(&IPIV);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

void mldivide(const emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *Y)
{
  lapack_int LDA;
  lapack_int N;
  lapack_int nrc_t;
  lapack_int *IPIV_data;
  emxArray_int32_T *jpvt;
  emxArray_lapack_int *IPIV;
  emxArray_real_T *b_A;
  emxArray_real_T *tau;
  const double *A_data;
  double *B_data;
  double *Y_data;
  double *b_A_data;
  double *tau_data;
  int b_i;
  int i;
  int *jpvt_data;
  B_data = B->data;
  A_data = A->data;
  if (B->size[0] != A->size[0]) {
    g_rtErrorWithMessageID(f_emlrtRTEI.fName, f_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_lapack_int(&IPIV);
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0)) {
    int loop_ub;
    int u0;
    loop_ub = A->size[1];
    u0 = Y->size[0];
    Y->size[0] = A->size[1];
    emxEnsureCapacity_real_T(Y, u0);
    Y_data = Y->data;
    for (i = 0; i < loop_ub; i++) {
      Y_data[i] = 0.0;
    }
  } else if (A->size[0] == A->size[1]) {
    lapack_int INFO;
    int loop_ub;
    int u0;
    loop_ub = B->size[0];
    u0 = Y->size[0];
    Y->size[0] = B->size[0];
    emxEnsureCapacity_real_T(Y, u0);
    Y_data = Y->data;
    for (i = 0; i < loop_ub; i++) {
      Y_data[i] = B_data[i];
    }
    u0 = A->size[0];
    loop_ub = A->size[1];
    if (u0 <= loop_ub) {
      loop_ub = u0;
    }
    u0 = B->size[0];
    if (u0 <= loop_ub) {
      loop_ub = u0;
    }
    u0 = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, u0);
    b_A_data = b_A->data;
    u0 = A->size[0] * A->size[1];
    for (i = 0; i < u0; i++) {
      b_A_data[i] = A_data[i];
    }
    u0 = IPIV->size[0];
    IPIV->size[0] = loop_ub;
    emxEnsureCapacity_lapack_int(IPIV, u0);
    IPIV_data = IPIV->data;
    N = (lapack_int)loop_ub;
    LDA = (lapack_int)b_A->size[0];
    INFO = LAPACKE_dgetrf_work(LAPACK_COL_MAJOR, N, N, &b_A_data[0], LDA,
                               &IPIV_data[0]);
    if ((int)INFO < 0) {
      if ((int)INFO == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(g_emlrtRTEI.fName, g_emlrtRTEI.lineNo);
      } else {
        i_rtErrorWithMessageID(cv1, (int)INFO, h_emlrtRTEI.fName,
                               h_emlrtRTEI.lineNo);
      }
    }
    LAPACKE_dgetrs_work(LAPACK_COL_MAJOR, 'N', N, (lapack_int)1, &b_A_data[0],
                        LDA, &IPIV_data[0], &Y_data[0], (lapack_int)B->size[0]);
  } else {
    int loop_ub;
    int rankA;
    int u0;
    u0 = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, u0);
    b_A_data = b_A->data;
    u0 = A->size[0] * A->size[1];
    for (i = 0; i < u0; i++) {
      b_A_data[i] = A_data[i];
    }
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    tau_data = tau->data;
    b_A_data = b_A->data;
    rankA = rankFromQR(b_A);
    loop_ub = b_A->size[1];
    u0 = Y->size[0];
    Y->size[0] = b_A->size[1];
    emxEnsureCapacity_real_T(Y, u0);
    Y_data = Y->data;
    for (i = 0; i < loop_ub; i++) {
      Y_data[i] = 0.0;
    }
    if ((b_A->size[0] != 0) && (b_A->size[1] != 0)) {
      lapack_int info_t;
      nrc_t = (lapack_int)B->size[0];
      u0 = b_A->size[0];
      loop_ub = b_A->size[1];
      if (u0 <= loop_ub) {
        loop_ub = u0;
      }
      info_t = LAPACKE_dormqr(LAPACK_COL_MAJOR, 'L', 'T', nrc_t, (lapack_int)1,
                              (lapack_int)loop_ub, &b_A_data[0],
                              (lapack_int)b_A->size[0], &tau_data[0],
                              &B_data[0], nrc_t);
      if (infocheck((int)info_t)) {
        loop_ub = B->size[0];
        u0 = B->size[0];
        B->size[0] = loop_ub;
        emxEnsureCapacity_real_T(B, u0);
        B_data = B->data;
        for (i = 0; i < loop_ub; i++) {
          B_data[i] = rtNaN;
        }
      }
    }
    if (rankA > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (i = 0; i < rankA; i++) {
      Y_data[jpvt_data[i] - 1] = B_data[i];
    }
    for (i = rankA; i >= 1; i--) {
      u0 = jpvt_data[i - 1];
      Y_data[u0 - 1] /= b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
      for (b_i = 0; b_i <= i - 2; b_i++) {
        Y_data[jpvt_data[b_i] - 1] -=
            Y_data[u0 - 1] * b_A_data[b_i + b_A->size[0] * (i - 1)];
      }
    }
  }
  emxFree_lapack_int(&IPIV);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

/* End of code generation (mldivide.c) */
