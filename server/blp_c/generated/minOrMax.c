/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * minOrMax.c
 *
 * Code generation for function 'minOrMax'
 *
 */

/* Include files */
#include "minOrMax.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo t_emlrtRTEI = {
    197,            /* lineNo */
    "unaryMinOrMax" /* fName */
};

/* Function Declarations */
static void y_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void y_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "If the working dimension of MAX or MIN is variable in "
                  "length, it must not have zero length at run-time.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

double maximum(const emxArray_real_T *x)
{
  const double *x_data;
  double ex;
  int b_k;
  int last;
  x_data = x->data;
  if (x->size[0] < 1) {
    y_rtErrorWithMessageID(t_emlrtRTEI.fName, t_emlrtRTEI.lineNo);
  }
  last = x->size[0];
  if (x->size[0] <= 2) {
    if (x->size[0] == 1) {
      ex = x_data[0];
    } else if ((x_data[0] < x_data[1]) ||
               (rtIsNaN(x_data[0]) && !rtIsNaN(x_data[1]))) {
      ex = x_data[1];
    } else {
      ex = x_data[0];
    }
  } else {
    int idx;
    if (!rtIsNaN(x_data[0])) {
      idx = 1;
    } else {
      int k;
      bool exitg1;
      idx = 0;
      if (x->size[0] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      k = 2;
      exitg1 = false;
      while (!exitg1 && (k <= last)) {
        if (!rtIsNaN(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
    } else {
      ex = x_data[idx - 1];
      if ((idx + 1 <= x->size[0]) && (x->size[0] > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (b_k = idx + 1; b_k <= last; b_k++) {
        double d;
        d = x_data[b_k - 1];
        if (ex < d) {
          ex = d;
        }
      }
    }
  }
  return ex;
}

double minimum(const emxArray_real_T *x)
{
  const double *x_data;
  double ex;
  int b_k;
  int last;
  x_data = x->data;
  if (x->size[0] < 1) {
    y_rtErrorWithMessageID(t_emlrtRTEI.fName, t_emlrtRTEI.lineNo);
  }
  last = x->size[0];
  if (x->size[0] <= 2) {
    if (x->size[0] == 1) {
      ex = x_data[0];
    } else if ((x_data[0] > x_data[1]) ||
               (rtIsNaN(x_data[0]) && !rtIsNaN(x_data[1]))) {
      ex = x_data[1];
    } else {
      ex = x_data[0];
    }
  } else {
    int idx;
    if (!rtIsNaN(x_data[0])) {
      idx = 1;
    } else {
      int k;
      bool exitg1;
      idx = 0;
      if (x->size[0] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      k = 2;
      exitg1 = false;
      while (!exitg1 && (k <= last)) {
        if (!rtIsNaN(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
    } else {
      ex = x_data[idx - 1];
      if ((idx + 1 <= x->size[0]) && (x->size[0] > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      for (b_k = idx + 1; b_k <= last; b_k++) {
        double d;
        d = x_data[b_k - 1];
        if (ex > d) {
          ex = d;
        }
      }
    }
  }
  return ex;
}

/* End of code generation (minOrMax.c) */
