/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * eye.c
 *
 * Code generation for function 'eye'
 *
 */

/* Include files */
#include "eye.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void eye(double varargin_1, emxArray_real_T *b_I)
{
  double d;
  double *I_data;
  int k;
  int loop_ub;
  int m;
  if ((varargin_1 != floor(varargin_1)) || rtIsInf(varargin_1) ||
      (varargin_1 < -2.147483648E+9) || (varargin_1 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(i_emlrtRTEI.fName, i_emlrtRTEI.lineNo);
  }
  if (varargin_1 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_1;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  m = (int)varargin_1;
  loop_ub = b_I->size[0] * b_I->size[1];
  b_I->size[0] = (int)varargin_1;
  b_I->size[1] = (int)varargin_1;
  emxEnsureCapacity_real_T(b_I, loop_ub);
  I_data = b_I->data;
  loop_ub = (int)varargin_1 * (int)varargin_1;
  for (k = 0; k < loop_ub; k++) {
    I_data[k] = 0.0;
  }
  if ((int)varargin_1 > 0) {
    if ((int)varargin_1 > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < m; k++) {
      I_data[k + b_I->size[0] * k] = 1.0;
    }
  }
}

/* End of code generation (eye.c) */
