/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * repmat.c
 *
 * Code generation for function 'repmat'
 *
 */

/* Include files */
#include "repmat.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static rtDoubleCheckInfo b_emlrtDCI = {
    37,      /* lineNo */
    "repmat" /* fName */
};

/* Function Definitions */
void b_repmat(double varargin_1, double varargin_2, emxArray_cell_wrap_0 *b)
{
  cell_wrap_0 *b_data;
  double d;
  int i;
  int i1;
  int ibtile;
  int itilerow;
  int jtilecol;
  if ((varargin_1 != floor(varargin_1)) || rtIsInf(varargin_1) ||
      (varargin_1 < -2.147483648E+9) || (varargin_1 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(i_emlrtRTEI.fName, i_emlrtRTEI.lineNo);
  }
  if (varargin_1 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_1;
  }
  if (varargin_2 <= 0.0) {
    d = 0.0;
  } else {
    d *= varargin_2;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (!(varargin_1 >= 0.0)) {
    rtNonNegativeError(varargin_1, &b_emlrtDCI);
  }
  i = (int)varargin_1;
  ibtile = b->size[0] * b->size[1];
  b->size[0] = (int)varargin_1;
  i1 = (int)varargin_2;
  b->size[1] = (int)varargin_2;
  emxEnsureCapacity_cell_wrap_0(b, ibtile);
  b_data = b->data;
  if (((int)varargin_1 != 0) && !(varargin_2 == 0.0)) {
    for (jtilecol = 0; jtilecol < i1; jtilecol++) {
      ibtile = jtilecol * (int)varargin_1;
      if ((int)varargin_1 > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (itilerow = 0; itilerow < i; itilerow++) {
        int i2;
        i2 = ibtile + itilerow;
        b_data[i2].f1->size[0] = 0;
        b_data[i2].f1->size[1] = 0;
      }
    }
  }
}

void c_repmat(double varargin_1, double varargin_2, emxArray_cell_wrap_21 *b)
{
  cell_wrap_21 *b_data;
  double d;
  int i;
  int i1;
  int ibtile;
  int itilerow;
  int jtilecol;
  if ((varargin_1 != floor(varargin_1)) || rtIsInf(varargin_1) ||
      (varargin_1 < -2.147483648E+9) || (varargin_1 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(i_emlrtRTEI.fName, i_emlrtRTEI.lineNo);
  }
  if (varargin_1 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_1;
  }
  if (varargin_2 <= 0.0) {
    d = 0.0;
  } else {
    d *= varargin_2;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (!(varargin_1 >= 0.0)) {
    rtNonNegativeError(varargin_1, &b_emlrtDCI);
  }
  i = (int)varargin_1;
  ibtile = b->size[0] * b->size[1];
  b->size[0] = (int)varargin_1;
  i1 = (int)varargin_2;
  b->size[1] = (int)varargin_2;
  emxEnsureCapacity_cell_wrap_21(b, ibtile);
  b_data = b->data;
  if (((int)varargin_1 != 0) && !(varargin_2 == 0.0)) {
    for (jtilecol = 0; jtilecol < i1; jtilecol++) {
      ibtile = jtilecol * (int)varargin_1;
      if ((int)varargin_1 > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (itilerow = 0; itilerow < i; itilerow++) {
        b_data[ibtile + itilerow].f1->size[0] = 0;
      }
    }
  }
}

void repmat(const emxArray_real_T *a, double varargin_2, emxArray_real_T *b)
{
  const double *a_data;
  double d;
  double *b_data;
  int i;
  int i1;
  int ibtile;
  int jtilecol;
  int k;
  a_data = a->data;
  if ((varargin_2 != floor(varargin_2)) || rtIsInf(varargin_2) ||
      (varargin_2 < -2.147483648E+9) || (varargin_2 > 2.147483647E+9)) {
    o_rtErrorWithMessageID(i_emlrtRTEI.fName, i_emlrtRTEI.lineNo);
  }
  if (varargin_2 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_2;
  }
  if (!(d <= 2.147483647E+9)) {
    n_rtErrorWithMessageID(j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (!(varargin_2 >= 0.0)) {
    rtNonNegativeError(varargin_2, &b_emlrtDCI);
  }
  i = a->size[0];
  ibtile = b->size[0] * b->size[1];
  b->size[0] = a->size[0];
  i1 = (int)varargin_2;
  b->size[1] = (int)varargin_2;
  emxEnsureCapacity_real_T(b, ibtile);
  b_data = b->data;
  if ((int)varargin_2 > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (jtilecol = 0; jtilecol < i1; jtilecol++) {
    ibtile = jtilecol * i;
    if (i > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < i; k++) {
      b_data[ibtile + k] = a_data[k];
    }
  }
}

/* End of code generation (repmat.c) */
