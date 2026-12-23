/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * permute.c
 *
 * Code generation for function 'permute'
 *
 */

/* Include files */
#include "permute.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void b_permute(const emxArray_real_T *a, emxArray_real_T *b)
{
  static const signed char iv[3] = {2, 3, 1};
  const double *a_data;
  double *b_data;
  int b_k;
  int c_k;
  int k;
  int nx;
  int plast;
  int subsa_idx_1;
  int subsa_idx_2;
  bool b_b;
  a_data = a->data;
  b_b = true;
  if ((a->size[0] != 0) && (a->size[1] != 0) && (a->size[2] != 0)) {
    bool exitg1;
    plast = 0;
    nx = 0;
    exitg1 = false;
    while (!exitg1 && (nx < 3)) {
      if (a->size[iv[nx] - 1] != 1) {
        if (plast > iv[nx]) {
          b_b = false;
          exitg1 = true;
        } else {
          plast = iv[nx];
          nx++;
        }
      } else {
        nx++;
      }
    }
  }
  if (b_b) {
    int loop_ub;
    nx = a->size[0] * a->size[1] * a->size[2];
    plast = a->size[0];
    if (a->size[1] > a->size[0]) {
      plast = a->size[1];
    }
    if (a->size[2] > plast) {
      plast = a->size[2];
    }
    if (nx >= plast) {
      plast = nx;
    }
    if (a->size[1] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[2] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[0] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    loop_ub = a->size[1] * a->size[2] * a->size[0];
    if (loop_ub != nx) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }
    plast = b->size[0] * b->size[1] * b->size[2];
    b->size[0] = a->size[1];
    b->size[1] = a->size[2];
    b->size[2] = a->size[0];
    emxEnsureCapacity_real_T(b, plast);
    b_data = b->data;
    for (k = 0; k < loop_ub; k++) {
      b_data[k] = a_data[k];
    }
  } else {
    int loop_ub;
    int n_tmp;
    nx = a->size[0] * a->size[1] * a->size[2];
    n_tmp = a->size[0];
    plast = a->size[0];
    if (a->size[1] > a->size[0]) {
      plast = a->size[1];
    }
    if (a->size[2] > plast) {
      plast = a->size[2];
    }
    if (nx >= plast) {
      plast = nx;
    }
    if (a->size[1] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[2] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[0] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[1] * a->size[2] * a->size[0] != nx) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }
    plast = a->size[1];
    nx = b->size[0] * b->size[1] * b->size[2];
    b->size[0] = a->size[1];
    loop_ub = a->size[2];
    b->size[1] = a->size[2];
    b->size[2] = a->size[0];
    emxEnsureCapacity_real_T(b, nx);
    b_data = b->data;
    if (a->size[2] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < loop_ub; k++) {
      if (a->size[1] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (b_k = 0; b_k < plast; b_k++) {
        if (a->size[0] - 1 >= 0) {
          subsa_idx_1 = b_k + 1;
          subsa_idx_2 = k + 1;
        }
        for (c_k = 0; c_k < n_tmp; c_k++) {
          b_data[((subsa_idx_1 + b->size[0] * (subsa_idx_2 - 1)) +
                  b->size[0] * b->size[1] * c_k) -
                 1] = a_data[(c_k + a->size[0] * (subsa_idx_1 - 1)) +
                             a->size[0] * a->size[1] * (subsa_idx_2 - 1)];
        }
      }
    }
  }
}

void permute(const emxArray_real_T *a, emxArray_real_T *b)
{
  static const signed char iv[3] = {1, 3, 2};
  const double *a_data;
  double *b_data;
  int b_k;
  int k;
  int n;
  int nx;
  int plast;
  int subsa_idx_1;
  bool b_b;
  a_data = a->data;
  b_b = true;
  if ((a->size[0] != 0) && (a->size[1] != 0)) {
    bool exitg1;
    plast = 0;
    nx = 0;
    exitg1 = false;
    while (!exitg1 && (nx < 3)) {
      if (iv[nx] <= 2) {
        n = a->size[iv[nx] - 1];
      } else {
        n = 1;
      }
      if (n != 1) {
        if (plast > iv[nx]) {
          b_b = false;
          exitg1 = true;
        } else {
          plast = iv[nx];
          nx++;
        }
      } else {
        nx++;
      }
    }
  }
  if (b_b) {
    nx = a->size[0] * a->size[1];
    plast = a->size[0];
    if (a->size[1] > a->size[0]) {
      plast = a->size[1];
    }
    if (nx >= plast) {
      plast = nx;
    }
    if (a->size[0] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (plast < 1) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[1] > plast) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    plast = b->size[0] * b->size[1] * b->size[2];
    b->size[0] = a->size[0];
    b->size[1] = 1;
    b->size[2] = a->size[1];
    emxEnsureCapacity_real_T(b, plast);
    b_data = b->data;
    for (k = 0; k < nx; k++) {
      b_data[k] = a_data[k];
    }
  } else {
    int n_tmp;
    plast = a->size[0] * a->size[1];
    n_tmp = a->size[0];
    n = a->size[0];
    if (a->size[1] > a->size[0]) {
      n = a->size[1];
    }
    if (plast >= n) {
      n = plast;
    }
    if (a->size[0] > n) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (n < 1) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (a->size[1] > n) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    plast = b->size[0] * b->size[1] * b->size[2];
    b->size[0] = a->size[0];
    b->size[1] = 1;
    nx = a->size[1];
    b->size[2] = a->size[1];
    emxEnsureCapacity_real_T(b, plast);
    b_data = b->data;
    if (a->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < nx; k++) {
      if (a->size[0] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      if (a->size[0] - 1 >= 0) {
        subsa_idx_1 = k + 1;
      }
      for (b_k = 0; b_k < n_tmp; b_k++) {
        b_data[b_k + b->size[0] * (subsa_idx_1 - 1)] =
            a_data[b_k + a->size[0] * (subsa_idx_1 - 1)];
      }
    }
  }
}

/* End of code generation (permute.c) */
