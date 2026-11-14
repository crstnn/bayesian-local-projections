/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzgetrf.c
 *
 * Code generation for function 'xzgetrf'
 *
 */

/* Include files */
#include "xzgetrf.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
int xzgetrf(int m, int n, emxArray_real_T *A, int lda, emxArray_int32_T *ipiv)
{
  double *A_data;
  int ijA;
  int info;
  int j;
  int k;
  int y;
  int *ipiv_data;
  A_data = A->data;
  if (m <= n) {
    y = m;
  } else {
    y = n;
  }
  eml_integer_colon_dispatcher(y, ipiv);
  ipiv_data = ipiv->data;
  info = 0;
  if ((m >= 1) && (n >= 1)) {
    int u0;
    u0 = m - 1;
    if (u0 > n) {
      u0 = n;
    }
    for (j = 0; j < u0; j++) {
      double temp;
      int b;
      int jA;
      int jy;
      int mmj;
      mmj = m - j;
      b = j * (lda + 1);
      if (mmj - 1 < 0) {
        y = -1;
      } else {
        y = 0;
        if (mmj - 1 > 0) {
          temp = fabs(A_data[b]);
          if (mmj > 2147483646) {
            eml_int_forloop_overflow_error();
          }
          for (k = 2; k <= mmj; k++) {
            double s;
            s = fabs(A_data[(b + k) - 1]);
            if (s > temp) {
              y = k - 1;
              temp = s;
            }
          }
        }
      }
      if (A_data[b + y] != 0.0) {
        if (y != 0) {
          jy = j + y;
          ipiv_data[j] = jy + 1;
          if (n > 2147483646) {
            eml_int_forloop_overflow_error();
          }
          for (k = 0; k < n; k++) {
            y = k * lda;
            jA = j + y;
            temp = A_data[jA];
            y += jy;
            A_data[jA] = A_data[y];
            A_data[y] = temp;
          }
        }
        y = b + mmj;
        if ((b + 2 <= y) && (y > 2147483646)) {
          eml_int_forloop_overflow_error();
        }
        for (k = b + 2; k <= y; k++) {
          A_data[k - 1] /= A_data[b];
        }
      } else {
        info = j + 1;
      }
      y = n - j;
      jy = b + lda;
      jA = jy + 2;
      for (k = 0; k <= y - 2; k++) {
        temp = A_data[jy + k * lda];
        if (temp != 0.0) {
          int b_b;
          b_b = (mmj + jA) - 2;
          if ((jA <= b_b) && (b_b > 2147483646)) {
            eml_int_forloop_overflow_error();
          }
          for (ijA = jA; ijA <= b_b; ijA++) {
            A_data[ijA - 1] += A_data[((b + ijA) - jA) + 1] * -temp;
          }
        }
        jA += lda;
      }
    }
    if ((info == 0) && (m <= n) &&
        !(A_data[(m + A->size[0] * (m - 1)) - 1] != 0.0)) {
      info = m;
    }
  }
  return info;
}

/* End of code generation (xzgetrf.c) */
