/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * diag.c
 *
 * Code generation for function 'diag'
 *
 */

/* Include files */
#include "diag.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void l_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void l_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Vector input to DIAG can only have one variable-length dimension. "
          "All other dimensions must have a fixed length of 1.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_diag(const emxArray_real_T *v, emxArray_real_T *d)
{
  const double *v_data;
  double *d_data;
  int j;
  int loop_ub;
  int nv;
  v_data = v->data;
  nv = v->size[0];
  loop_ub = d->size[0] * d->size[1];
  d->size[0] = v->size[0];
  d->size[1] = v->size[0];
  emxEnsureCapacity_real_T(d, loop_ub);
  d_data = d->data;
  loop_ub = v->size[0] * v->size[0];
  for (j = 0; j < loop_ub; j++) {
    d_data[j] = 0.0;
  }
  if (v->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (j = 0; j < nv; j++) {
    d_data[j + d->size[0] * j] = v_data[j];
  }
}

void diag(const emxArray_real_T *v, emxArray_real_T *d)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      103,   /* lineNo */
      "diag" /* fName */
  };
  const double *v_data;
  double *d_data;
  int k;
  v_data = v->data;
  if ((v->size[0] == 1) && (v->size[1] == 1)) {
    int u0;
    u0 = d->size[0];
    d->size[0] = 1;
    emxEnsureCapacity_real_T(d, u0);
    d_data = d->data;
    d_data[0] = v_data[0];
  } else {
    int u0;
    int u1;
    if ((v->size[0] == 1) || (v->size[1] == 1)) {
      l_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    }
    u0 = v->size[0];
    u1 = v->size[1];
    if (u0 <= u1) {
      u1 = u0;
    }
    if (v->size[1] <= 0) {
      u1 = 0;
    }
    u0 = d->size[0];
    d->size[0] = u1;
    emxEnsureCapacity_real_T(d, u0);
    d_data = d->data;
    for (k = 0; k < u1; k++) {
      d_data[k] = v_data[k + v->size[0] * k];
    }
  }
}

/* End of code generation (diag.c) */
