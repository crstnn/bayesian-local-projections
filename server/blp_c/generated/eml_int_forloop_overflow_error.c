/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * eml_int_forloop_overflow_error.c
 *
 * Code generation for function 'eml_int_forloop_overflow_error'
 *
 */

/* Include files */
#include "eml_int_forloop_overflow_error.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void nb_rtErrorWithMessageID(const char *r, const char *aFcnName,
                                    int aLineNum);

/* Function Definitions */
static void nb_rtErrorWithMessageID(const char *r, const char *aFcnName,
                                    int aLineNum)
{
  fprintf(stderr,
          "The loop variable of class %.*s might overflow on the last "
          "iteration of the for loop. This could lead to an infinite loop.",
          5, r);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void eml_int_forloop_overflow_error(void)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      11,                              /* lineNo */
      "eml_int_forloop_overflow_error" /* fName */
  };
  nb_rtErrorWithMessageID("int32", gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
}

/* End of code generation (eml_int_forloop_overflow_error.c) */
