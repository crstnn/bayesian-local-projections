/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * unique.c
 *
 * Code generation for function 'unique'
 *
 */

/* Include files */
#include "unique.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo x_emlrtRTEI = {
    245,            /* lineNo */
    "unique_vector" /* fName */
};

/* Function Declarations */
static int count_nonfinites(const emxArray_real_T *b, int nb, int *nFinite,
                            int *nPInf, int *nNaN);

/* Function Definitions */
static int count_nonfinites(const emxArray_real_T *b, int nb, int *nFinite,
                            int *nPInf, int *nNaN)
{
  const double *b_data;
  int k;
  int nMInf;
  bool exitg1;
  b_data = b->data;
  k = 0;
  while ((k + 1 <= nb) && rtIsInf(b_data[k]) && (b_data[k] < 0.0)) {
    k++;
  }
  nMInf = k;
  k = nb;
  while ((k >= 1) && rtIsNaN(b_data[k - 1])) {
    k--;
  }
  *nNaN = nb - k;
  exitg1 = false;
  while (!exitg1 && (k >= 1)) {
    double d;
    d = b_data[k - 1];
    if (rtIsInf(d) && (d > 0.0)) {
      k--;
    } else {
      exitg1 = true;
    }
  }
  *nPInf = (nb - k) - *nNaN;
  *nFinite = k - nMInf;
  return nMInf;
}

void b_unique_vector(const emxArray_real_T *a, emxArray_real_T *b,
                     emxArray_int32_T *ndx, emxArray_int32_T *pos)
{
  const double *a_data;
  double *b_data;
  int iv[2];
  int k;
  int khi;
  int nInf;
  int nMInf;
  int nNaN;
  int na;
  int nb;
  int *idx_data;
  int *pos_data;
  a_data = a->data;
  na = a->size[0];
  khi = pos->size[0];
  pos->size[0] = a->size[0];
  emxEnsureCapacity_int32_T(pos, khi);
  pos_data = pos->data;
  emxInit_int32_T(&pos, 1);
  sortIdx(a, pos);
  idx_data = pos->data;
  khi = b->size[0];
  b->size[0] = a->size[0];
  emxEnsureCapacity_real_T(b, khi);
  b_data = b->data;
  if (a->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < na; k++) {
    b_data[k] = a_data[idx_data[k] - 1];
  }
  nMInf = count_nonfinites(b, a->size[0], &khi, &nInf, &nNaN);
  nb = 0;
  if (nMInf > 0) {
    nb = 1;
    if (nMInf > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < nMInf; k++) {
      pos_data[idx_data[k] - 1] = 1;
    }
  }
  khi += nMInf;
  while (nMInf + 1 <= khi) {
    double x;
    x = b_data[nMInf];
    na = nMInf;
    do {
      nMInf++;
    } while (!((nMInf + 1 > khi) || (b_data[nMInf] != x)));
    nb++;
    b_data[nb - 1] = x;
    if ((na + 1 <= nMInf) && (nMInf > 2147483646)) {
      eml_int_forloop_overflow_error();
    }
    for (k = na + 1; k <= nMInf; k++) {
      pos_data[idx_data[k - 1] - 1] = nb;
    }
    idx_data[nb - 1] = idx_data[na];
  }
  if (nInf > 0) {
    nb++;
    b_data[nb - 1] = b_data[khi];
    if (nInf > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < nInf; k++) {
      pos_data[idx_data[khi + k] - 1] = nb;
    }
    idx_data[nb - 1] = idx_data[khi];
  }
  nMInf = khi + nInf;
  for (k = 0; k < nNaN; k++) {
    na = nMInf + k;
    khi = nb + k;
    b_data[khi] = b_data[na];
    pos_data[idx_data[na] - 1] = khi + 1;
    idx_data[khi] = idx_data[na];
  }
  if (nNaN - 1 >= 0) {
    nb += nNaN;
  }
  if (nb > a->size[0]) {
    eb_rtErrorWithMessageID(x_emlrtRTEI.fName, x_emlrtRTEI.lineNo);
  }
  if (nb < 1) {
    khi = 0;
  } else {
    khi = nb;
  }
  iv[1] = khi;
  indexShapeCheck(b->size[0], iv);
  na = b->size[0];
  b->size[0] = khi;
  emxEnsureCapacity_real_T(b, na);
  khi = ndx->size[0];
  ndx->size[0] = nb;
  emxEnsureCapacity_int32_T(ndx, khi);
  pos_data = ndx->data;
  if (nb <= MIN_int32_T) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < nb; k++) {
    pos_data[k] = idx_data[k];
  }
  emxFree_int32_T(&pos);
}

int unique_vector(const double a_data[], int a_size, double b_data[],
                  int ndx_data[], int *ndx_size)
{
  emxArray_int32_T *r;
  emxArray_real_T b_a_data;
  int iv[2];
  int b_size;
  int k;
  int k0;
  int nInf;
  int nMInf;
  int nNaN;
  int na;
  int nb;
  int *r1;
  na = a_size;
  b_a_data.data = (double *)&a_data[0];
  b_a_data.size = &a_size;
  b_a_data.allocatedSize = -1;
  b_a_data.numDimensions = 1;
  b_a_data.canFreeData = false;
  emxInit_int32_T(&r, 1);
  sortIdx(&b_a_data, r);
  r1 = r->data;
  b_size = a_size;
  for (k = 0; k < na; k++) {
    b_data[k] = a_data[r1[k] - 1];
  }
  b_a_data.data = &b_data[0];
  b_a_data.size = &b_size;
  b_a_data.allocatedSize = -1;
  b_a_data.numDimensions = 1;
  b_a_data.canFreeData = false;
  nMInf = count_nonfinites(&b_a_data, a_size, &na, &nInf, &nNaN);
  nb = 0;
  if (nMInf > 0) {
    nb = 1;
  }
  na += nMInf;
  while (nMInf + 1 <= na) {
    double x;
    x = b_data[nMInf];
    k0 = nMInf;
    do {
      nMInf++;
    } while (!((nMInf + 1 > na) || (b_data[nMInf] != x)));
    nb++;
    b_data[nb - 1] = x;
    r1[nb - 1] = r1[k0];
  }
  if (nInf > 0) {
    nb++;
    b_data[nb - 1] = b_data[na];
    r1[nb - 1] = r1[na];
  }
  nMInf = na + nInf;
  for (k = 0; k < nNaN; k++) {
    na = nMInf + k;
    k0 = nb + k;
    b_data[k0] = b_data[na];
    r1[k0] = r1[na];
  }
  if (nNaN - 1 >= 0) {
    nb += nNaN;
  }
  if (nb > a_size) {
    eb_rtErrorWithMessageID(x_emlrtRTEI.fName, x_emlrtRTEI.lineNo);
  }
  if (nb < 1) {
    na = 0;
  } else {
    na = nb;
  }
  iv[1] = na;
  indexShapeCheck(b_size, iv);
  b_size = na;
  *ndx_size = nb;
  if (nb <= MIN_int32_T) {
    eml_int_forloop_overflow_error();
  }
  na = (unsigned short)nb;
  for (k = 0; k < na; k++) {
    ndx_data[k] = r1[k];
  }
  emxFree_int32_T(&r);
  return b_size;
}

/* End of code generation (unique.c) */
