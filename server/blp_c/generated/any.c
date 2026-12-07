/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * any.c
 *
 * Code generation for function 'any'
 *
 */

/* Include files */
#include "any.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void m_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void m_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Vector expression with zero stride is not supported.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

bool any(const emxArray_boolean_T *x)
{
  int ix;
  const bool *x_data;
  bool exitg1;
  bool y;
  x_data = x->data;
  y = false;
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  ix = 1;
  exitg1 = false;
  while (!exitg1 && (ix <= x->size[0])) {
    if (x_data[ix - 1]) {
      y = true;
      exitg1 = true;
    } else {
      ix++;
    }
  }
  return y;
}

void b_any(const emxArray_boolean_T *x, bool y_data[], int y_size[2])
{
  int i;
  int i2;
  int loop_ub;
  const bool *x_data;
  x_data = x->data;
  y_size[0] = 1;
  y_size[1] = x->size[1];
  loop_ub = x->size[1];
  memset(&y_data[0], 0, (unsigned int)loop_ub * sizeof(bool));
  loop_ub = x->size[1];
  i2 = 0;
  for (i = 0; i < loop_ub; i++) {
    int a;
    int i1;
    bool exitg1;
    a = i2 + x->size[0];
    i1 = i2 + 1;
    i2 = a;
    if ((i1 <= a) && (a > 2147483646)) {
      eml_int_forloop_overflow_error();
    }
    exitg1 = false;
    while (!exitg1 && (i1 <= a)) {
      if (x_data[i1 - 1]) {
        y_data[i] = true;
        exitg1 = true;
      } else {
        i1++;
      }
    }
  }
}

void c_any(const emxArray_boolean_T *x, emxArray_boolean_T *y)
{
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      19,                              /* lineNo */
      "eml_int_forloop_overflow_check" /* fName */
  };
  int i1;
  int i2;
  int j;
  int vstride;
  const bool *x_data;
  bool *y_data;
  x_data = x->data;
  vstride = y->size[0];
  y->size[0] = x->size[0];
  emxEnsureCapacity_boolean_T(y, vstride);
  y_data = y->data;
  vstride = x->size[0];
  for (j = 0; j < vstride; j++) {
    y_data[j] = false;
  }
  vstride = x->size[0];
  i2 = (x->size[1] - 1) * x->size[0];
  i1 = 1;
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (j = 0; j < vstride; j++) {
    int i1_tmp;
    int ix;
    bool exitg1;
    bool overflow;
    i1_tmp = i1;
    i1++;
    i2++;
    if ((vstride == 0) || (i1_tmp > i2)) {
      overflow = false;
    } else {
      overflow = (i2 > MAX_int32_T - vstride);
    }
    if (vstride == 0) {
      m_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (overflow) {
      eml_int_forloop_overflow_error();
    }
    ix = i1_tmp;
    exitg1 = false;
    while (!exitg1 && (ix <= i2)) {
      if (x_data[ix - 1]) {
        y_data[i1_tmp - 1] = true;
        exitg1 = true;
      } else {
        ix += vstride;
      }
    }
  }
}

bool d_any(const bool x[2])
{
  int k;
  bool exitg1;
  bool y;
  y = false;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 2)) {
    if (x[k]) {
      y = true;
      exitg1 = true;
    } else {
      k++;
    }
  }
  return y;
}

/* End of code generation (any.c) */
