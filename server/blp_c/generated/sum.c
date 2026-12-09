/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sum.c
 *
 * Code generation for function 'sum'
 *
 */

/* Include files */
#include "sum.h"
#include "blockedSummation.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "combineVectorElements.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void b_sum(const double x_data[], const int x_size[2], double y_data[],
           int y_size[2])
{
  static rtRunTimeErrorInfo fb_emlrtRTEI = {
      76,       /* lineNo */
      "sumprod" /* fName */
  };
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      46,       /* lineNo */
      "sumprod" /* fName */
  };
  emxArray_real_T b_x_data;
  emxArray_real_T *r;
  double *r1;
  int i;
  int loop_ub;
  if (((x_size[0] != 1) || (x_size[1] != 1)) && (x_size[0] == 1)) {
    b_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  if ((x_size[0] == 0) && (x_size[1] == 0)) {
    w_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  b_x_data.data = (double *)&x_data[0];
  b_x_data.size = (int *)&x_size[0];
  b_x_data.allocatedSize = -1;
  b_x_data.numDimensions = 2;
  b_x_data.canFreeData = false;
  emxInit_real_T(&r, 2);
  combineVectorElements(&b_x_data, r);
  r1 = r->data;
  y_size[0] = 1;
  loop_ub = r->size[1];
  y_size[1] = r->size[1];
  for (i = 0; i < loop_ub; i++) {
    y_data[i] = r1[i];
  }
  emxFree_real_T(&r);
}

double c_sum(const emxArray_real_T *x)
{
  return b_combineVectorElements(x);
}

void d_sum(const emxArray_real_T *x, double y_data[], int y_size[2])
{
  const double *x_data;
  int b_k;
  int k;
  int xi;
  x_data = x->data;
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    int xblockoffset;
    y_size[0] = 1;
    y_size[1] = x->size[1];
    xblockoffset = x->size[1];
    if (xblockoffset - 1 >= 0) {
      memset(&y_data[0], 0, (unsigned int)xblockoffset * sizeof(double));
    }
  } else {
    int firstBlockLength;
    int i;
    int lastBlockLength;
    int nblocks;
    i = x->size[1];
    y_size[0] = 1;
    y_size[1] = x->size[1];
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
    for (xi = 0; xi < i; xi++) {
      int xpageoffset;
      xpageoffset = xi * x->size[0];
      y_data[xi] = x_data[xpageoffset];
      for (k = 2; k <= firstBlockLength; k++) {
        y_data[xi] += x_data[(xpageoffset + k) - 1];
      }
      for (k = 2; k <= nblocks; k++) {
        double bsum;
        int hi;
        int xblockoffset;
        xblockoffset = xpageoffset + ((k - 1) << 10);
        bsum = x_data[xblockoffset];
        if (k == nblocks) {
          hi = lastBlockLength;
        } else {
          hi = 1024;
        }
        for (b_k = 2; b_k <= hi; b_k++) {
          bsum += x_data[(xblockoffset + b_k) - 1];
        }
        y_data[xi] += bsum;
      }
    }
  }
}

double sum(const emxArray_real_T *x)
{
  return blockedSummation(x, x->size[0]);
}

/* End of code generation (sum.c) */
