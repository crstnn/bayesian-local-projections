/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sortIdx.c
 *
 * Code generation for function 'sortIdx'
 *
 */

/* Include files */
#include "sortIdx.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Declarations */
static void merge(emxArray_int32_T *idx, emxArray_real_T *x, int offset, int np,
                  int nq, emxArray_int32_T *iwork, emxArray_real_T *xwork);

/* Function Definitions */
static void merge(emxArray_int32_T *idx, emxArray_real_T *x, int offset, int np,
                  int nq, emxArray_int32_T *iwork, emxArray_real_T *xwork)
{
  double *x_data;
  double *xwork_data;
  int j;
  int *idx_data;
  int *iwork_data;
  xwork_data = xwork->data;
  iwork_data = iwork->data;
  x_data = x->data;
  idx_data = idx->data;
  if (nq != 0) {
    int iout;
    int n;
    int p;
    int q;
    n = np + nq;
    if (n > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    if (n <= MIN_int32_T) {
      eml_int_forloop_overflow_error();
    }
    for (j = 0; j < n; j++) {
      q = offset + j;
      iwork_data[j] = idx_data[q];
      xwork_data[j] = x_data[q];
    }
    p = 0;
    q = np;
    iout = offset - 1;
    int exitg1;
    do {
      exitg1 = 0;
      iout++;
      if (xwork_data[p] <= xwork_data[q]) {
        idx_data[iout] = iwork_data[p];
        x_data[iout] = xwork_data[p];
        if (p + 1 < np) {
          p++;
        } else {
          exitg1 = 1;
        }
      } else {
        idx_data[iout] = iwork_data[q];
        x_data[iout] = xwork_data[q];
        if (q + 1 < n) {
          q++;
        } else {
          q = iout - p;
          if ((p + 1 <= np) && (np > 2147483646)) {
            eml_int_forloop_overflow_error();
          }
          for (j = p + 1; j <= np; j++) {
            iout = q + j;
            idx_data[iout] = iwork_data[j - 1];
            x_data[iout] = xwork_data[j - 1];
          }
          exitg1 = 1;
        }
      }
    } while (exitg1 == 0);
  }
}

void merge_block(emxArray_int32_T *idx, emxArray_real_T *x, int offset, int n,
                 int preSortLevel, emxArray_int32_T *iwork,
                 emxArray_real_T *xwork)
{
  int bLen;
  int k;
  int nPairs;
  nPairs = n >> preSortLevel;
  bLen = 1 << preSortLevel;
  while (nPairs > 1) {
    int tailOffset;
    if (((unsigned int)nPairs & 1U) != 0U) {
      int nTail;
      nPairs--;
      tailOffset = bLen * nPairs;
      nTail = n - tailOffset;
      if (nTail > bLen) {
        merge(idx, x, offset + tailOffset, bLen, nTail - bLen, iwork, xwork);
      }
    }
    tailOffset = bLen << 1;
    nPairs >>= 1;
    for (k = 0; k < nPairs; k++) {
      merge(idx, x, offset + k * tailOffset, bLen, bLen, iwork, xwork);
    }
    bLen = tailOffset;
  }
  if (n > bLen) {
    merge(idx, x, offset, bLen, n - bLen, iwork, xwork);
  }
}

void sortIdx(const emxArray_real_T *x, emxArray_int32_T *idx)
{
  const double *x_data;
  int k;
  int n;
  int p;
  int pEnd;
  int qEnd;
  int *idx_data;
  int *iwork_data;
  x_data = x->data;
  n = x->size[0] + 1;
  p = x->size[0];
  pEnd = idx->size[0];
  idx->size[0] = x->size[0];
  emxEnsureCapacity_int32_T(idx, pEnd);
  idx_data = idx->data;
  for (k = 0; k < p; k++) {
    idx_data[k] = 0;
  }
  if (x->size[0] != 0) {
    int i;
    emxInit_int32_T(&idx, 1);
    pEnd = idx->size[0];
    idx->size[0] = x->size[0];
    emxEnsureCapacity_int32_T(idx, pEnd);
    iwork_data = idx->data;
    pEnd = x->size[0] - 1;
    if (x->size[0] - 1 > 2147483645) {
      eml_int_forloop_overflow_error();
    }
    for (k = 1; k <= pEnd; k += 2) {
      if ((x_data[k - 1] <= x_data[k]) || rtIsNaN(x_data[k])) {
        idx_data[k - 1] = k;
        idx_data[k] = k + 1;
      } else {
        idx_data[k - 1] = k + 1;
        idx_data[k] = k;
      }
    }
    if (((unsigned int)x->size[0] & 1U) != 0U) {
      idx_data[x->size[0] - 1] = x->size[0];
    }
    i = 2;
    while (i < n - 1) {
      int i2;
      int j;
      i2 = i << 1;
      j = 1;
      for (pEnd = i + 1; pEnd < n; pEnd = qEnd + i) {
        int b_k;
        int kEnd;
        int q;
        p = j;
        q = pEnd - 1;
        qEnd = j + i2;
        if (qEnd > n) {
          qEnd = n;
        }
        b_k = 0;
        kEnd = qEnd - j;
        while (b_k < kEnd) {
          double d;
          int b_i;
          d = x_data[idx_data[q] - 1];
          b_i = idx_data[p - 1];
          if ((x_data[b_i - 1] <= d) || rtIsNaN(d)) {
            iwork_data[b_k] = b_i;
            p++;
            if (p == pEnd) {
              while (q + 1 < qEnd) {
                b_k++;
                iwork_data[b_k] = idx_data[q];
                q++;
              }
            }
          } else {
            iwork_data[b_k] = idx_data[q];
            q++;
            if (q + 1 == qEnd) {
              while (p < pEnd) {
                b_k++;
                iwork_data[b_k] = idx_data[p - 1];
                p++;
              }
            }
          }
          b_k++;
        }
        if (kEnd <= MIN_int32_T) {
          eml_int_forloop_overflow_error();
        }
        for (k = 0; k < kEnd; k++) {
          idx_data[(j + k) - 1] = iwork_data[k];
        }
        j = qEnd;
      }
      i = i2;
    }
    emxFree_int32_T(&idx);
  }
}

/* End of code generation (sortIdx.c) */
