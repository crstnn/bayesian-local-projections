/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xpotrf.c
 *
 * Code generation for function 'xpotrf'
 *
 */

/* Include files */
#include "xpotrf.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
int xpotrf(int n, emxArray_real_T *A, int lda)
{
  double *A_data;
  int ia;
  int info;
  int j;
  int k;
  bool exitg1;
  A_data = A->data;
  info = 0;
  if (n > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  j = 0;
  exitg1 = false;
  while (!exitg1 && (j <= n - 1)) {
    double c;
    double ssq;
    int idxA1j;
    int idxAjj;
    idxA1j = j * lda;
    idxAjj = idxA1j + j;
    ssq = 0.0;
    if (j >= 1) {
      for (k = 0; k < j; k++) {
        c = A_data[idxA1j + k];
        ssq += c * c;
      }
    }
    ssq = A_data[idxAjj] - ssq;
    if (ssq > 0.0) {
      ssq = sqrt(ssq);
      A_data[idxAjj] = ssq;
      if (j + 1 < n) {
        int ia0;
        int idxAjjp1;
        int nmj;
        nmj = (n - j) - 2;
        ia0 = (idxA1j + lda) + 1;
        idxAjjp1 = (idxAjj + lda) + 1;
        if (j > 0) {
          if ((idxA1j + 1 <= idxAjj) && (idxAjj > 2147483646)) {
            eml_int_forloop_overflow_error();
          }
          if (nmj + 1 != 0) {
            int b;
            int iy;
            bool overflow;
            iy = idxAjjp1 - 1;
            b = ia0 + lda * nmj;
            if ((lda == 0) || (ia0 > b)) {
              overflow = false;
            } else {
              overflow = (b > MAX_int32_T - lda);
            }
            if (lda == 0) {
              d_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
            }
            if (overflow) {
              eml_int_forloop_overflow_error();
            }
            for (k = ia0; lda < 0 ? k >= b : k <= b; k += lda) {
              int b_b;
              c = 0.0;
              b_b = k + j;
              if ((k <= b_b - 1) && (b_b - 1 > 2147483646)) {
                eml_int_forloop_overflow_error();
              }
              for (ia = k; ia < b_b; ia++) {
                c += A_data[ia - 1] * A_data[(idxA1j + ia) - k];
              }
              A_data[iy] -= c;
              iy += lda;
            }
          }
        }
        if ((j > 0) && ((idxA1j + 1 <= idxAjj) && (idxAjj > 2147483646))) {
          eml_int_forloop_overflow_error();
        }
        ssq = 1.0 / ssq;
        if (lda >= 1) {
          nmj = idxAjjp1 + lda * nmj;
          if ((idxAjjp1 <= nmj) && (nmj > MAX_int32_T - lda)) {
            eml_int_forloop_overflow_error();
          }
          for (k = idxAjjp1; lda < 0 ? k >= nmj : k <= nmj; k += lda) {
            A_data[k - 1] *= ssq;
          }
        }
      }
      j++;
    } else {
      A_data[idxAjj] = ssq;
      info = j + 1;
      exitg1 = true;
    }
  }
  return info;
}

/* End of code generation (xpotrf.c) */
