/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * accumarray.c
 *
 * Code generation for function 'accumarray'
 *
 */

/* Include files */
#include "accumarray.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void computeSizeFromSubs(const emxArray_real_T *subs, int sz[2]);

static void fb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void computeSizeFromSubs(const emxArray_real_T *subs, int sz[2])
{
  const double *subs_data;
  int k;
  int nsubs;
  subs_data = subs->data;
  nsubs = subs->size[0];
  sz[0] = 0;
  sz[1] = 1;
  if (subs->size[0] >= 1) {
    sz[0] = (int)subs_data[0];
    if (subs->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 2; k <= nsubs; k++) {
      double d;
      d = subs_data[k - 1];
      if (d > sz[0]) {
        sz[0] = (int)d;
      }
    }
  }
}

static void fb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Second input must be a vector with one element for each row "
                  "in the first input, or a scalar.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void accumarray(const emxArray_real_T *subs, const emxArray_real_T *val,
                emxArray_real_T *A)
{
  static rtRunTimeErrorInfo fb_emlrtRTEI = {
      321,                 /* lineNo */
      "assertValidSubsVal" /* fName */
  };
  emxArray_boolean_T *filled;
  emxArray_int32_T *counts;
  const double *subs_data;
  const double *val_data;
  double *A_data;
  int SZ[2];
  int i;
  int k;
  int *counts_data;
  bool *filled_data;
  val_data = val->data;
  subs_data = subs->data;
  i = subs->size[0];
  if ((val->size[0] != 1) && (val->size[0] != subs->size[0])) {
    fb_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  computeSizeFromSubs(subs, SZ);
  if (val->size[0] == 1) {
    int loop_ub;
    emxInit_int32_T(&counts, 2);
    loop_ub = counts->size[0] * counts->size[1];
    counts->size[0] = SZ[0];
    counts->size[1] = 1;
    emxEnsureCapacity_int32_T(counts, loop_ub);
    counts_data = counts->data;
    loop_ub = SZ[0];
    for (k = 0; k < loop_ub; k++) {
      counts_data[k] = 0;
    }
    if (subs->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < i; k++) {
      loop_ub = (int)subs_data[k] - 1;
      counts_data[loop_ub]++;
    }
    loop_ub = A->size[0] * A->size[1];
    A->size[0] = SZ[0];
    A->size[1] = 1;
    emxEnsureCapacity_real_T(A, loop_ub);
    A_data = A->data;
    loop_ub = SZ[0];
    for (k = 0; k < loop_ub; k++) {
      int b_loop_ub;
      b_loop_ub = counts_data[k];
      if (b_loop_ub == 0) {
        A_data[k] = 0.0;
      } else {
        A_data[k] = (double)b_loop_ub * val_data[0];
      }
    }
    emxFree_int32_T(&counts);
  } else {
    int b_loop_ub;
    int loop_ub;
    emxInit_boolean_T(&filled, 2);
    loop_ub = filled->size[0] * filled->size[1];
    filled->size[0] = SZ[0];
    filled->size[1] = 1;
    emxEnsureCapacity_boolean_T(filled, loop_ub);
    filled_data = filled->data;
    b_loop_ub = SZ[0];
    loop_ub = A->size[0] * A->size[1];
    A->size[0] = SZ[0];
    A->size[1] = 1;
    emxEnsureCapacity_real_T(A, loop_ub);
    A_data = A->data;
    for (k = 0; k < b_loop_ub; k++) {
      filled_data[k] = true;
      A_data[k] = 0.0;
    }
    if (subs->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 0; k < i; k++) {
      loop_ub = (int)subs_data[k] - 1;
      if (filled_data[loop_ub]) {
        filled_data[loop_ub] = false;
        A_data[loop_ub] = val_data[k];
      } else {
        A_data[loop_ub] += val_data[k];
      }
    }
    emxFree_boolean_T(&filled);
  }
}

void b_accumarray(const emxArray_real_T *subs, emxArray_real_T *A)
{
  emxArray_int32_T *counts;
  const double *subs_data;
  double *A_data;
  int SZ[2];
  int i;
  int k;
  int loop_ub;
  int *counts_data;
  subs_data = subs->data;
  i = subs->size[0];
  computeSizeFromSubs(subs, SZ);
  emxInit_int32_T(&counts, 2);
  loop_ub = counts->size[0] * counts->size[1];
  counts->size[0] = SZ[0];
  counts->size[1] = 1;
  emxEnsureCapacity_int32_T(counts, loop_ub);
  counts_data = counts->data;
  loop_ub = SZ[0];
  for (k = 0; k < loop_ub; k++) {
    counts_data[k] = 0;
  }
  if (subs->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < i; k++) {
    loop_ub = (int)subs_data[k] - 1;
    counts_data[loop_ub]++;
  }
  loop_ub = A->size[0] * A->size[1];
  A->size[0] = SZ[0];
  A->size[1] = 1;
  emxEnsureCapacity_real_T(A, loop_ub);
  A_data = A->data;
  loop_ub = SZ[0];
  for (k = 0; k < loop_ub; k++) {
    if (counts_data[k] == 0) {
      A_data[k] = 0.0;
    } else {
      A_data[k] = counts_data[k];
    }
  }
  emxFree_int32_T(&counts);
}

/* End of code generation (accumarray.c) */
