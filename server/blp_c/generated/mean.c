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
#include <emmintrin.h>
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
  int b_x;
  int i;
  int loop_ub;
  int scalarLB;
  int vectorUB;
  if (((x->size[0] != 1) || (x->size[1] != 1)) && (x->size[0] == 1)) {
    c_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 0) && (x->size[1] == 0)) {
    t_rtErrorWithMessageID(o_emlrtRTEI.fName, o_emlrtRTEI.lineNo);
  }
  combineVectorElements(x, y);
  loop_ub = y->size[1];
  b_x = y->size[0] * y->size[1];
  y->size[0] = 1;
  emxEnsureCapacity_real_T(y, b_x);
  y_data = y->data;
  b_x = x->size[0];
  scalarLB = (y->size[1] / 2) << 1;
  vectorUB = scalarLB - 2;
  for (i = 0; i <= vectorUB; i += 2) {
    _mm_storeu_pd(&y_data[i],
                  _mm_div_pd(_mm_loadu_pd(&y_data[i]), _mm_set1_pd(b_x)));
  }
  for (i = scalarLB; i < loop_ub; i++) {
    y_data[i] /= (double)b_x;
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
