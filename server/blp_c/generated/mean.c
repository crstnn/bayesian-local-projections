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
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      48,    /* lineNo */
      "mean" /* fName */
  };
  static rtRunTimeErrorInfo o_emlrtRTEI = {
      52,    /* lineNo */
      "mean" /* fName */
  };
  double *y_data;
  int i;
  int i1;
  int loop_ub;
  if (((x->size[0] != 1) || (x->size[1] != 1)) && (x->size[0] == 1)) {
    b_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 0) && (x->size[1] == 0)) {
    s_rtErrorWithMessageID(o_emlrtRTEI.fName, o_emlrtRTEI.lineNo);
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

double mean(const emxArray_real_T *x)
{
  return blockedSummation(x, x->size[0]) / (double)x->size[0];
}

/* End of code generation (mean.c) */
