/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * bsxfun.c
 *
 * Code generation for function 'bsxfun'
 *
 */

/* Include files */
#include "bsxfun.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void lb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void lb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Non-singleton dimensions of the two input arrays must match "
                  "each other.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void bsxfun(const emxArray_real_T *a, const emxArray_real_T *b,
            emxArray_real_T *c)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      53,      /* lineNo */
      "bsxfun" /* fName */
  };
  const double *a_data;
  const double *b_data;
  double *c_data;
  int acoef;
  int b_k;
  int c_k;
  int csz_idx_0;
  int csz_idx_1;
  int i;
  int k;
  bool iscompatible;
  b_data = b->data;
  a_data = a->data;
  iscompatible = true;
  if (b->size[0] == 1) {
    csz_idx_0 = a->size[0];
  } else if (a->size[0] == 1) {
    csz_idx_0 = b->size[0];
  } else if (a->size[0] == b->size[0]) {
    csz_idx_0 = a->size[0];
  } else {
    iscompatible = false;
    acoef = b->size[0];
    csz_idx_0 = a->size[0];
    if (acoef <= csz_idx_0) {
      csz_idx_0 = acoef;
    }
  }
  if (b->size[1] == 1) {
    csz_idx_1 = a->size[1];
  } else if (a->size[1] == 1) {
    csz_idx_1 = b->size[1];
  } else if (a->size[1] == b->size[1]) {
    csz_idx_1 = a->size[1];
  } else {
    iscompatible = false;
    acoef = b->size[1];
    csz_idx_1 = a->size[1];
    if (acoef <= csz_idx_1) {
      csz_idx_1 = acoef;
    }
  }
  if (!iscompatible) {
    lb_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  acoef = c->size[0] * c->size[1] * c->size[2];
  c->size[0] = csz_idx_0;
  c->size[1] = csz_idx_1;
  i = a->size[2];
  c->size[2] = a->size[2];
  emxEnsureCapacity_real_T(c, acoef);
  c_data = c->data;
  if ((csz_idx_0 != 0) && (csz_idx_1 != 0) && (a->size[2] != 0)) {
    int b_acoef;
    int bcoef;
    acoef = (a->size[2] != 1);
    csz_idx_1 = (a->size[1] != 1);
    csz_idx_0 = (b->size[1] != 1);
    b_acoef = (a->size[0] != 1);
    bcoef = (b->size[0] != 1);
    for (k = 0; k < i; k++) {
      int i1;
      int varargin_2;
      varargin_2 = acoef * k;
      i1 = c->size[1];
      for (b_k = 0; b_k < i1; b_k++) {
        int i2;
        int varargin_3;
        int varargin_5;
        varargin_3 = csz_idx_1 * b_k;
        varargin_5 = csz_idx_0 * b_k;
        i2 = c->size[0];
        for (c_k = 0; c_k < i2; c_k++) {
          c_data[(c_k + c->size[0] * b_k) + c->size[0] * c->size[1] * k] =
              a_data[(b_acoef * c_k + a->size[0] * varargin_3) +
                     a->size[0] * a->size[1] * varargin_2] +
              b_data[bcoef * c_k + b->size[0] * varargin_5];
        }
      }
    }
  }
}

/* End of code generation (bsxfun.c) */
