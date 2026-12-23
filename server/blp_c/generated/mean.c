/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mean.c
 *
 * Code generation for function 'mean'
 *
 */

/* Include files */
#include "mean.h"
#include "blockedSummation.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "combineVectorElements.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void b_mean(const emxArray_real_T *x, emxArray_real_T *y)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      48,    /* lineNo */
      "mean" /* fName */
  };
  static rtRunTimeErrorInfo hb_emlrtRTEI = {
      52,    /* lineNo */
      "mean" /* fName */
  };
  double *y_data;
  int i;
  int i1;
  int loop_ub;
  if (((x->size[0] != 1) || (x->size[1] != 1)) && (x->size[0] == 1)) {
    b_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 0) && (x->size[1] == 0)) {
    w_rtErrorWithMessageID(hb_emlrtRTEI.fName, hb_emlrtRTEI.lineNo);
  }
  combineVectorElements(x, y);
  loop_ub = y->size[1];
  i = y->size[0] * y->size[1];
  y->size[0] = 1;
  emxEnsureCapacity_real_T(y, i);
  y_data = y->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    y_data[i1] /= (double)x->size[0];
  }
}

double c_mean(const emxArray_real_T *x)
{
  return b_combineVectorElements(x) / (double)x->size[1];
}

double d_mean(const emxArray_boolean_T *x)
{
  double y;
  int b_k;
  int k;
  const bool *x_data;
  x_data = x->data;
  if (x->size[0] == 0) {
    y = 0.0;
  } else {
    int firstBlockLength;
    int lastBlockLength;
    int nblocks;
    if (x->size[0] <= 1024) {
      firstBlockLength = x->size[0];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      firstBlockLength = 1024;
      nblocks = (int)((unsigned int)x->size[0] >> 10);
      lastBlockLength = x->size[0] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    y = x_data[0];
    for (k = 2; k <= firstBlockLength; k++) {
      y += (double)x_data[k - 1];
    }
    for (k = 2; k <= nblocks; k++) {
      double bsum;
      int hi;
      firstBlockLength = (k - 1) << 10;
      bsum = x_data[firstBlockLength];
      if (k == nblocks) {
        hi = lastBlockLength;
      } else {
        hi = 1024;
      }
      for (b_k = 2; b_k <= hi; b_k++) {
        bsum += (double)x_data[(firstBlockLength + b_k) - 1];
      }
      y += bsum;
    }
  }
  y /= (double)x->size[0];
  return y;
}

double mean(const emxArray_real_T *x)
{
  return blockedSummation(x, x->size[0]) / (double)x->size[0];
}

/* End of code generation (mean.c) */
