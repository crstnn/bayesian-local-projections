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
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "xzlarf.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Definitions */
void xgeqp3(emxArray_real_T *A, emxArray_real_T *tau, emxArray_int32_T *jpvt)
{
  static const int b_offsets[4] = {0, 1, 2, 3};
  static const int offsets[4] = {0, 1, 2, 3};
  emxArray_real_T *vn1;
  emxArray_real_T *vn2;
  double *A_data;
  double *tau_data;
  double *vn1_data;
  double *vn2_data;
  double *work_data;
  int i;
  int j;
  int knt;
  int minmana;
  int n;
  int *jpvt_data;
  bool guard1;
  A_data = A->data;
  n = A->size[1];
  knt = A->size[0];
  minmana = A->size[1];
  if (knt <= minmana) {
    minmana = knt;
  }
  knt = tau->size[0];
  tau->size[0] = minmana;
  emxEnsureCapacity_real_T(tau, knt);
  tau_data = tau->data;
  for (j = 0; j < minmana; j++) {
    tau_data[j] = 0.0;
  }
  emxInit_real_T(&tau, 1);
  emxInit_real_T(&vn1, 1);
  emxInit_real_T(&vn2, 1);
  guard1 = false;
  if ((A->size[0] == 0) || (A->size[1] == 0)) {
    guard1 = true;
  } else {
    knt = A->size[0];
    minmana = A->size[1];
    if (knt <= minmana) {
      minmana = knt;
    }
    if (minmana < 1) {
      guard1 = true;
    } else {
      double temp;
      int m;
      int minmn;
      knt = jpvt->size[0] * jpvt->size[1];
      jpvt->size[0] = 1;
      jpvt->size[1] = n;
      emxEnsureCapacity_int32_T(jpvt, knt);
      jpvt_data = jpvt->data;
      for (j = 0; j < n; j++) {
        jpvt_data[j] = 0;
      }
      if (A->size[1] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      m = A->size[0];
      knt = A->size[0];
      minmn = A->size[1];
      if (knt <= minmn) {
        minmn = knt;
      }
      knt = tau->size[0];
      tau->size[0] = n;
      emxEnsureCapacity_real_T(tau, knt);
      work_data = tau->data;
      knt = vn1->size[0];
      vn1->size[0] = n;
      emxEnsureCapacity_real_T(vn1, knt);
      vn1_data = vn1->data;
      knt = vn2->size[0];
      vn2->size[0] = n;
      emxEnsureCapacity_real_T(vn2, knt);
      vn2_data = vn2->data;
      knt = (n / 4) << 2;
      minmana = knt - 4;
      for (j = 0; j <= minmana; j += 4) {
        __m128d r;
        _mm_storeu_si128(
            (__m128i *)&jpvt_data[j],
            _mm_add_epi32(
                _mm_add_epi32(_mm_set1_epi32(j),
                              _mm_loadu_si128((const __m128i *)&b_offsets[0])),
                _mm_set1_epi32(1)));
        r = _mm_set1_pd(0.0);
        _mm_storeu_pd(&work_data[j], r);
        _mm_storeu_pd(&work_data[j + 2], r);
        _mm_storeu_pd(&vn1_data[j], r);
        _mm_storeu_pd(&vn1_data[j + 2], r);
        _mm_storeu_pd(&vn2_data[j], r);
        _mm_storeu_pd(&vn2_data[j + 2], r);
      }
      for (j = knt; j < n; j++) {
        jpvt_data[j] = j + 1;
        work_data[j] = 0.0;
        vn1_data[j] = 0.0;
        vn2_data[j] = 0.0;
      }
      if (A->size[1] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (j = 0; j < n; j++) {
        temp = xnrm2(m, A, j * m + 1);
        vn1_data[j] = temp;
        vn2_data[j] = temp;
      }
      if (minmn > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (i = 0; i < minmn; i++) {
        double beta1;
        double temp2;
        int ii;
        int ii_tmp;
        int ix0;
        int mmi;
        int nmi;
        int pvt;
        ii_tmp = i * m;
        ii = ii_tmp + i;
        nmi = n - i;
        mmi = m - i;
        if (nmi - 1 < 0) {
          minmana = -1;
        } else {
          minmana = 0;
          if (nmi - 1 > 0) {
            temp = vn1_data[i];
            if (nmi > 2147483646) {
              eml_int_forloop_overflow_error();
            }
            for (j = 2; j <= nmi; j++) {
              beta1 = vn1_data[(i + j) - 1];
              if (beta1 > temp) {
                minmana = j - 1;
                temp = beta1;
              }
            }
          }
        }
        pvt = i + minmana;
        if (pvt + 1 != i + 1) {
          minmana = pvt * m;
          if (m > 2147483646) {
            eml_int_forloop_overflow_error();
          }
          for (j = 0; j < m; j++) {
            knt = minmana + j;
            temp = A_data[knt];
            ix0 = ii_tmp + j;
            A_data[knt] = A_data[ix0];
            A_data[ix0] = temp;
          }
          minmana = jpvt_data[pvt];
          jpvt_data[pvt] = jpvt_data[i];
          jpvt_data[i] = minmana;
          vn1_data[pvt] = vn1_data[i];
          vn2_data[pvt] = vn2_data[i];
        }
        if (i + 1 < m) {
          temp2 = A_data[ii];
          ix0 = ii + 2;
          tau_data[i] = 0.0;
          if (mmi > 0) {
            temp = xnrm2(mmi - 1, A, ii + 2);
            if (temp != 0.0) {
              beta1 = fabs(A_data[ii]);
              if (beta1 < temp) {
                beta1 /= temp;
                beta1 = temp * sqrt(beta1 * beta1 + 1.0);
              } else if (beta1 > temp) {
                temp /= beta1;
                beta1 *= sqrt(temp * temp + 1.0);
              } else if (rtIsNaN(temp)) {
                beta1 = rtNaN;
              } else {
                beta1 *= 1.4142135623730951;
              }
              if (A_data[ii] >= 0.0) {
                beta1 = -beta1;
              }
              if (fabs(beta1) < 1.0020841800044864E-292) {
                bool overflow;
                knt = 0;
                minmana = ii + mmi;
                overflow = ((ii + 2 <= minmana) && (minmana > 2147483646));
                do {
                  knt++;
                  if (overflow) {
                    eml_int_forloop_overflow_error();
                  }
                  for (j = ix0; j <= minmana; j++) {
                    A_data[j - 1] *= 9.9792015476736E+291;
                  }
                  beta1 *= 9.9792015476736E+291;
                  temp2 *= 9.9792015476736E+291;
                } while ((fabs(beta1) < 1.0020841800044864E-292) && (knt < 20));
                temp = xnrm2(mmi - 1, A, ii + 2);
                beta1 = fabs(temp2);
                if (beta1 < temp) {
                  beta1 /= temp;
                  beta1 = temp * sqrt(beta1 * beta1 + 1.0);
                } else if (beta1 > temp) {
                  temp /= beta1;
                  beta1 *= sqrt(temp * temp + 1.0);
                } else if (rtIsNaN(temp)) {
                  beta1 = rtNaN;
                } else {
                  beta1 *= 1.4142135623730951;
                }
                if (temp2 >= 0.0) {
                  beta1 = -beta1;
                }
                tau_data[i] = (beta1 - temp2) / beta1;
                temp = 1.0 / (temp2 - beta1);
                for (j = ix0; j <= minmana; j++) {
                  A_data[j - 1] *= temp;
                }
                for (j = 0; j < knt; j++) {
                  beta1 *= 1.0020841800044864E-292;
                }
                temp2 = beta1;
              } else {
                tau_data[i] = (beta1 - A_data[ii]) / beta1;
                temp = 1.0 / (A_data[ii] - beta1);
                minmana = ii + mmi;
                if ((ii + 2 <= minmana) && (minmana > 2147483646)) {
                  eml_int_forloop_overflow_error();
                }
                for (j = ix0; j <= minmana; j++) {
                  A_data[j - 1] *= temp;
                }
                temp2 = beta1;
              }
            }
          }
          A_data[ii] = temp2;
        } else {
          tau_data[i] = 0.0;
        }
        if (i + 1 < n) {
          temp = A_data[ii];
          A_data[ii] = 1.0;
          xzlarf(mmi, nmi - 1, ii + 1, tau_data[i], A, (ii + m) + 1, m, tau);
          A_data = A->data;
          A_data[ii] = temp;
        }
        if ((i + 2 <= n) && (n > 2147483646)) {
          eml_int_forloop_overflow_error();
        }
        for (j = i + 2; j <= n; j++) {
          knt = i + (j - 1) * m;
          temp = vn1_data[j - 1];
          if (temp != 0.0) {
            beta1 = fabs(A_data[knt]) / temp;
            beta1 = 1.0 - beta1 * beta1;
            if (beta1 < 0.0) {
              beta1 = 0.0;
            }
            temp2 = temp / vn2_data[j - 1];
            temp2 = beta1 * (temp2 * temp2);
            if (temp2 <= 1.4901161193847656E-8) {
              if (i + 1 < m) {
                temp = xnrm2(mmi - 1, A, knt + 2);
                vn1_data[j - 1] = temp;
                vn2_data[j - 1] = temp;
              } else {
                vn1_data[j - 1] = 0.0;
                vn2_data[j - 1] = 0.0;
              }
            } else {
              vn1_data[j - 1] = temp * sqrt(beta1);
            }
          }
        }
      }
    }
  }
  if (guard1) {
    knt = jpvt->size[0] * jpvt->size[1];
    jpvt->size[0] = 1;
    jpvt->size[1] = n;
    emxEnsureCapacity_int32_T(jpvt, knt);
    jpvt_data = jpvt->data;
    for (j = 0; j < n; j++) {
      jpvt_data[j] = 0;
    }
    if (A->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    knt = (n / 4) << 2;
    minmana = knt - 4;
    for (j = 0; j <= minmana; j += 4) {
      _mm_storeu_si128(
          (__m128i *)&jpvt_data[j],
          _mm_add_epi32(
              _mm_add_epi32(_mm_set1_epi32(j),
                            _mm_loadu_si128((const __m128i *)&offsets[0])),
              _mm_set1_epi32(1)));
    }
    for (j = knt; j < n; j++) {
      jpvt_data[j] = j + 1;
    }
  }
  emxFree_real_T(&vn2);
  emxFree_real_T(&vn1);
  emxFree_real_T(&tau);
}

/* End of code generation (xgeqp3.c) */
