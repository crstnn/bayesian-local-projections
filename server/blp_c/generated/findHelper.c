/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * findHelper.c
 *
 * Code generation for function 'findHelper'
 *
 */

/* Include files */
#include "findHelper.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo ab_emlrtRTEI = {
    53,          /* lineNo */
    "findHelper" /* fName */
};

static rtRunTimeErrorInfo bb_emlrtRTEI = {
    187,          /* lineNo */
    "copyOutputs" /* fName */
};

/* Function Declarations */
static void hb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void hb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Unable to find %d non-zero elements in this array, because the "
          "array has only %d elements.",
          1, 0);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i)
{
  int idx;
  int ii;
  int nx;
  int *i_data;
  const bool *x_data;
  bool exitg1;
  x_data = x->data;
  nx = x->size[0];
  idx = 0;
  ii = i->size[0];
  i->size[0] = x->size[0];
  emxEnsureCapacity_int32_T(i, ii);
  i_data = i->data;
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii <= nx - 1)) {
    if (x_data[ii]) {
      idx++;
      i_data[idx - 1] = ii + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  if (idx > x->size[0]) {
    eb_rtErrorWithMessageID(bb_emlrtRTEI.fName, bb_emlrtRTEI.lineNo);
  }
  if ((x->size[0] == 1) && (idx == 0)) {
    i->size[0] = 0;
  } else {
    int iv[2];
    if (idx < 1) {
      idx = 0;
    }
    iv[1] = idx;
    indexShapeCheck(i->size[0], iv);
    ii = i->size[0];
    i->size[0] = idx;
    emxEnsureCapacity_int32_T(i, ii);
  }
}

int c_findHelper(const bool x_data[], int x_size, int i_data[])
{
  emxArray_int16_T *i;
  int b_i;
  int i_size;
  int idx;
  int k;
  int loop_ub;
  short *b_i_data;
  bool exitg1;
  k = (x_size >= 1);
  if (k > x_size) {
    hb_rtErrorWithMessageID(ab_emlrtRTEI.fName, ab_emlrtRTEI.lineNo);
  }
  idx = 0;
  emxInit_int16_T(&i);
  loop_ub = i->size[0];
  i->size[0] = k;
  emxEnsureCapacity_int16_T(i, loop_ub);
  b_i_data = i->data;
  i_size = 0;
  exitg1 = false;
  while (!exitg1 && (i_size <= x_size - 1)) {
    if (x_data[i_size]) {
      idx++;
      b_i_data[idx - 1] = (short)(i_size + 1);
      if (idx >= k) {
        exitg1 = true;
      } else {
        i_size++;
      }
    } else {
      i_size++;
    }
  }
  if (idx > k) {
    eb_rtErrorWithMessageID(bb_emlrtRTEI.fName, bb_emlrtRTEI.lineNo);
  }
  if ((k == 1) && (idx == 0)) {
    i->size[0] = 0;
  } else {
    int iv[2];
    loop_ub = (idx >= 1);
    iv[1] = loop_ub;
    indexShapeCheck(i->size[0], iv);
    i_size = i->size[0];
    i->size[0] = loop_ub;
    emxEnsureCapacity_int16_T(i, i_size);
    b_i_data = i->data;
  }
  loop_ub = i->size[0];
  i_size = i->size[0];
  for (b_i = 0; b_i < loop_ub; b_i++) {
    i_data[0] = b_i_data[0];
  }
  emxFree_int16_T(&i);
  return i_size;
}

int findHelper(const emxArray_boolean_T *x, int i_data[])
{
  emxArray_int32_T *i;
  int b_i;
  int i_size;
  int ii;
  int k;
  int *b_i_data;
  const bool *x_data;
  bool exitg1;
  x_data = x->data;
  k = (x->size[0] >= 1);
  if (k > x->size[0]) {
    hb_rtErrorWithMessageID(ab_emlrtRTEI.fName, ab_emlrtRTEI.lineNo);
  }
  ii = x->size[0];
  i_size = 0;
  exitg1 = false;
  while (!exitg1 && (ii > 0)) {
    if (x_data[ii - 1]) {
      i_size = 1;
      i_data[0] = ii;
      exitg1 = true;
    } else {
      ii--;
    }
  }
  emxInit_int32_T(&i, 1);
  ii = i->size[0];
  i->size[0] = k;
  emxEnsureCapacity_int32_T(i, ii);
  b_i_data = i->data;
  for (b_i = 0; b_i < k; b_i++) {
    b_i_data[0] = i_data[0];
  }
  if (i_size > k) {
    eb_rtErrorWithMessageID(bb_emlrtRTEI.fName, bb_emlrtRTEI.lineNo);
  }
  if ((k == 1) && (i_size == 0)) {
    i->size[0] = 0;
  } else {
    int iv[2];
    i_size = (i_size >= 1);
    iv[1] = i_size;
    indexShapeCheck(k, iv);
    ii = i->size[0];
    i->size[0] = i_size;
    emxEnsureCapacity_int32_T(i, ii);
    b_i_data = i->data;
  }
  ii = i->size[0];
  i_size = i->size[0];
  for (b_i = 0; b_i < ii; b_i++) {
    i_data[0] = b_i_data[0];
  }
  emxFree_int32_T(&i);
  return i_size;
}

/* End of code generation (findHelper.c) */
