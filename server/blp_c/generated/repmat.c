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
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void e_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void f_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void e_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Maximum variable size allowed by the program is exceeded.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void f_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Size argument must be an integer in the range: %d to %d.",
          MIN_int32_T, MAX_int32_T);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void repmat(const emxArray_real_T *a, double varargin_2, emxArray_real_T *b)
{
  static rtDoubleCheckInfo emlrtDCI = {
      37,      /* lineNo */
      "repmat" /* fName */
  };
  static rtRunTimeErrorInfo m_emlrtRTEI = {
      58,                  /* lineNo */
      "assertValidSizeArg" /* fName */
  };
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      64,                  /* lineNo */
      "assertValidSizeArg" /* fName */
  };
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
    f_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  if (varargin_2 <= 0.0) {
    d = 0.0;
  } else {
    d = varargin_2;
  }
  if (!(d <= 2.147483647E+9)) {
    e_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  if (!(varargin_2 >= 0.0)) {
    rtNonNegativeError(varargin_2, &emlrtDCI);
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
