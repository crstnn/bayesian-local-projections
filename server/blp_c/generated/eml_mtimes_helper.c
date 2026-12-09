/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * eml_mtimes_helper.c
 *
 * Code generation for function 'eml_mtimes_helper'
 *
 */

/* Include files */
#include "eml_mtimes_helper.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo d_emlrtRTEI = {
    137,                  /* lineNo */
    "dynamic_size_checks" /* fName */
};

static rtRunTimeErrorInfo e_emlrtRTEI = {
    132,                  /* lineNo */
    "dynamic_size_checks" /* fName */
};

/* Function Declarations */
static void e_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void f_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void e_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Incorrect dimensions for matrix multiplication. Check that the "
          "number of columns in the first matrix matches the number of rows "
          "in the second matrix. To operate on each element of the matrix "
          "individually, use TIMES (.*) for elementwise multiplication.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void f_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Unable to multiply scalar by non-scalar because inner dimensions "
          "are not the same. To use scalar expansion, specify the scalar a"
          "s fixed size at code generation time.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB)
{
  if (innerDimA != innerDimB) {
    if (((a->size[0] == 1) && (a->size[1] == 1)) || (b->size[0] == 1)) {
      f_rtErrorWithMessageID(e_emlrtRTEI.fName, e_emlrtRTEI.lineNo);
    } else {
      e_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
    }
  }
}

void c_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB)
{
  if (innerDimA != innerDimB) {
    if ((a->size[0] == 1) || (b->size[0] == 1)) {
      f_rtErrorWithMessageID(e_emlrtRTEI.fName, e_emlrtRTEI.lineNo);
    } else {
      e_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
    }
  }
}

void d_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB)
{
  if (innerDimA != innerDimB) {
    if (((a->size[0] == 1) && (a->size[1] == 1)) || (b->size[1] == 1)) {
      f_rtErrorWithMessageID(e_emlrtRTEI.fName, e_emlrtRTEI.lineNo);
    } else {
      e_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
    }
  }
}

void dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                         int innerDimA, int innerDimB)
{
  if (innerDimA != innerDimB) {
    if (((a->size[0] == 1) && (a->size[1] == 1)) ||
        ((b->size[0] == 1) && (b->size[1] == 1))) {
      f_rtErrorWithMessageID(e_emlrtRTEI.fName, e_emlrtRTEI.lineNo);
    } else {
      e_rtErrorWithMessageID(d_emlrtRTEI.fName, d_emlrtRTEI.lineNo);
    }
  }
}

/* End of code generation (eml_mtimes_helper.c) */
