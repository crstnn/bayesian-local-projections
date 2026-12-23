/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * assertCompatibleDims.c
 *
 * Code generation for function 'assertCompatibleDims'
 *
 */

/* Include files */
#include "assertCompatibleDims.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo y_emlrtRTEI = {
    13,                    /* lineNo */
    "assertCompatibleDims" /* fName */
};

/* Function Declarations */
static void gb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void gb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Arrays have incompatible sizes for this operation.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void assertCompatibleDims(const emxArray_real_T *x, const emxArray_real_T *y)
{
  if ((x->size[0] != 1) && (y->size[0] != 1) && (x->size[0] != y->size[0])) {
    gb_rtErrorWithMessageID(y_emlrtRTEI.fName, y_emlrtRTEI.lineNo);
  }
}

void b_assertCompatibleDims(int x_size, int y_size)
{
  if ((x_size != 1) && (y_size != 1) && (x_size != y_size)) {
    gb_rtErrorWithMessageID(y_emlrtRTEI.fName, y_emlrtRTEI.lineNo);
  }
}

/* End of code generation (assertCompatibleDims.c) */
