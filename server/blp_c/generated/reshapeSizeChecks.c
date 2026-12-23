/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * reshapeSizeChecks.c
 *
 * Code generation for function 'reshapeSizeChecks'
 *
 */

/* Include files */
#include "reshapeSizeChecks.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_computeDimsData(double varargin_1, double varargin_2, double varargin_3)
{
  double d;
  if ((varargin_1 != floor(varargin_1)) || rtIsInf(varargin_1) ||
      (varargin_1 < -2.147483648E+9) || (varargin_1 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (varargin_1 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_1;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(k_emlrtRTEI.fName, k_emlrtRTEI.lineNo);
  }
  if ((varargin_2 != floor(varargin_2)) || rtIsInf(varargin_2) ||
      (varargin_2 < -2.147483648E+9) || (varargin_2 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (varargin_2 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_2;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(k_emlrtRTEI.fName, k_emlrtRTEI.lineNo);
  }
  if ((varargin_3 != floor(varargin_3)) || rtIsInf(varargin_3) ||
      (varargin_3 < -2.147483648E+9) || (varargin_3 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (varargin_3 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_3;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(k_emlrtRTEI.fName, k_emlrtRTEI.lineNo);
  }
}

int computeDimsData(int nx, double varargin_1)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      121,              /* lineNo */
      "computeDimsData" /* fName */
  };
  double d;
  int calclen;
  if ((varargin_1 != floor(varargin_1)) || rtIsInf(varargin_1) ||
      (varargin_1 < -2.147483648E+9) || (varargin_1 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (varargin_1 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_1;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(k_emlrtRTEI.fName, k_emlrtRTEI.lineNo);
  }
  if ((int)varargin_1 > 0) {
    calclen = nx / (int)varargin_1;
    if (calclen > nx) {
      eb_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    }
  } else {
    calclen = 0;
  }
  return calclen;
}

/* End of code generation (reshapeSizeChecks.c) */
