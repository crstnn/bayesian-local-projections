/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sub2ind.c
 *
 * Code generation for function 'sub2ind'
 *
 */

/* Include files */
#include "sub2ind.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void ib_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void jb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void ib_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Out of range subscript.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void jb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Subscript arguments must be scalars or arrays of the same size.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void sub2ind(const int siz[2], const emxArray_real_T *varargin_1,
             const emxArray_real_T *varargin_2, emxArray_int32_T *idx)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      28,       /* lineNo */
      "sub2ind" /* fName */
  };
  static rtRunTimeErrorInfo hb_emlrtRTEI = {
      18,       /* lineNo */
      "sub2ind" /* fName */
  };
  const double *varargin_1_data;
  const double *varargin_2_data;
  unsigned int b_varargin_1[2];
  unsigned int b_varargin_2[2];
  int i;
  int k;
  int loop_ub;
  int *idx_data;
  bool exitg1;
  bool p;
  varargin_2_data = varargin_2->data;
  varargin_1_data = varargin_1->data;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k <= varargin_1->size[0] - 1)) {
    if (!(varargin_1_data[k] <= siz[0])) {
      ib_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    } else {
      k++;
    }
  }
  b_varargin_1[0] = (unsigned int)varargin_1->size[0];
  b_varargin_1[1] = 1U;
  b_varargin_2[0] = (unsigned int)varargin_2->size[0];
  b_varargin_2[1] = 1U;
  p = true;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 2)) {
    if (b_varargin_1[k] != b_varargin_2[k]) {
      p = false;
      exitg1 = true;
    } else {
      k++;
    }
  }
  if (!p) {
    jb_rtErrorWithMessageID(hb_emlrtRTEI.fName, hb_emlrtRTEI.lineNo);
  }
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k <= varargin_2->size[0] - 1)) {
    if (!(varargin_2_data[k] <= siz[1])) {
      ib_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    } else {
      k++;
    }
  }
  loop_ub = varargin_1->size[0];
  k = idx->size[0];
  idx->size[0] = varargin_1->size[0];
  emxEnsureCapacity_int32_T(idx, k);
  idx_data = idx->data;
  for (i = 0; i < loop_ub; i++) {
    idx_data[i] =
        (int)varargin_1_data[i] + siz[0] * ((int)varargin_2_data[i] - 1);
  }
}

/* End of code generation (sub2ind.c) */
