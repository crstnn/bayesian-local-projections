/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * log.c
 *
 * Code generation for function 'log'
 *
 */

/* Include files */
#include "log.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo db_emlrtRTEI = {
    14,   /* lineNo */
    "log" /* fName */
};

/* Function Declarations */
static void ob_rtErrorWithMessageID(const char *r, const char *aFcnName,
                                    int aLineNum);

/* Function Definitions */
static void ob_rtErrorWithMessageID(const char *r, const char *aFcnName,
                                    int aLineNum)
{
  fprintf(stderr,
          "Domain error. To compute complex results from real x, use "
          "\'%.*s(complex(x))\'.",
          3, r);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_log(double *x)
{
  if (*x < 0.0) {
    ob_rtErrorWithMessageID("log", db_emlrtRTEI.fName, db_emlrtRTEI.lineNo);
  }
  *x = log(*x);
}

void c_log(emxArray_real_T *x)
{
  double *x_data;
  int i;
  int k;
  bool p;
  x_data = x->data;
  p = false;
  i = x->size[0];
  for (k = 0; k < i; k++) {
    if (p || (x_data[k] < 0.0)) {
      p = true;
    }
  }
  if (p) {
    ob_rtErrorWithMessageID("log", db_emlrtRTEI.fName, db_emlrtRTEI.lineNo);
  }
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < i; k++) {
    x_data[k] = log(x_data[k]);
  }
}

/* End of code generation (log.c) */
