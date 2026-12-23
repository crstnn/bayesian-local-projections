/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * prctile.c
 *
 * Code generation for function 'prctile'
 *
 */

/* Include files */
#include "prctile.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void ab_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void ab_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Second argument must be a scalar or non-empty vector of "
                  "real values in the interval [0,100].");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

double b_prctile(const emxArray_real_T *x)
{
  emxArray_int32_T *idx;
  const double *x_data;
  double y;
  int *idx_data;
  x_data = x->data;
  if (x->size[0] == 0) {
    y = rtNaN;
  } else {
    int nj;
    emxInit_int32_T(&idx, 1);
    sortIdx(x, idx);
    idx_data = idx->data;
    nj = x->size[0];
    while ((nj > 0) && rtIsNaN(x_data[idx_data[nj - 1] - 1])) {
      nj--;
    }
    if (nj < 1) {
      y = rtNaN;
    } else if (nj == 1) {
      y = x_data[idx_data[0] - 1];
    } else {
      int i;
      y = 0.5 * (double)nj;
      i = (int)floor(y + 0.5);
      if (i >= nj) {
        y = x_data[idx_data[nj - 1] - 1];
      } else {
        y -= (double)i;
        y = (0.5 - y) * x_data[idx_data[i - 1] - 1] +
            (y + 0.5) * x_data[idx_data[i] - 1];
      }
    }
    emxFree_int32_T(&idx);
  }
  return y;
}

double prctile(const emxArray_real_T *x, double p)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      21,       /* lineNo */
      "prctile" /* fName */
  };
  emxArray_int32_T *idx;
  const double *x_data;
  double y;
  int *idx_data;
  x_data = x->data;
  if (!(p >= 0.0) || !(p <= 100.0)) {
    ab_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  if (x->size[0] == 0) {
    y = rtNaN;
  } else {
    int nj;
    emxInit_int32_T(&idx, 1);
    sortIdx(x, idx);
    idx_data = idx->data;
    nj = x->size[0];
    while ((nj > 0) && rtIsNaN(x_data[idx_data[nj - 1] - 1])) {
      nj--;
    }
    if (nj < 1) {
      y = rtNaN;
    } else if (nj == 1) {
      y = x_data[idx_data[0] - 1];
    } else {
      double i;
      y = p / 100.0 * (double)nj;
      if (y >= 0.5) {
        i = floor(y + 0.5);
      } else {
        i = y * 0.0;
      }
      if (i < 1.0) {
        y = x_data[idx_data[0] - 1];
      } else if (i >= nj) {
        y = x_data[idx_data[nj - 1] - 1];
      } else {
        y -= i;
        y = (0.5 - y) * x_data[idx_data[(int)i - 1] - 1] +
            (y + 0.5) * x_data[idx_data[(int)(i + 1.0) - 1] - 1];
      }
    }
    emxFree_int32_T(&idx);
  }
  return y;
}

/* End of code generation (prctile.c) */
