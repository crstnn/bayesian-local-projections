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
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      46,       /* lineNo */
      "sumprod" /* fName */
  };
  static rtRunTimeErrorInfo o_emlrtRTEI = {
      76,       /* lineNo */
      "sumprod" /* fName */
  };
  emxArray_real_T b_x_data;
  emxArray_real_T *r;
  double *r1;
  int i;
  int loop_ub;
  if (((x_size[0] != 1) || (x_size[1] != 1)) && (x_size[0] == 1)) {
    c_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if ((x_size[0] == 0) && (x_size[1] == 0)) {
    t_rtErrorWithMessageID(o_emlrtRTEI.fName, o_emlrtRTEI.lineNo);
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

double c_sum(const double x_data[], const int x_size[2])
{
  emxArray_real_T b_x_data;
  b_x_data.data = (double *)&x_data[0];
  b_x_data.size = (int *)&x_size[0];
  b_x_data.allocatedSize = -1;
  b_x_data.numDimensions = 2;
  b_x_data.canFreeData = false;
  return b_combineVectorElements(&b_x_data);
}

double sum(const emxArray_real_T *x)
{
  return blockedSummation(x, x->size[0]);
}

/* End of code generation (sum.c) */
