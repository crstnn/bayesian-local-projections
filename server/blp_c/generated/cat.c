/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * cat.c
 *
 * Code generation for function 'cat'
 *
 */

/* Include files */
#include "cat.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void kb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void kb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "CAT arguments dimensions are not consistent.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void cat(const emxArray_real_T *varargin_1, const emxArray_real_T *varargin_2,
         emxArray_real_T *y)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      93,   /* lineNo */
      "cat" /* fName */
  };
  cell_wrap_33 r;
  cell_wrap_33 r1;
  const double *varargin_1_data;
  const double *varargin_2_data;
  double *y_data;
  int ysize[3];
  int b;
  int b_b;
  int b_k;
  int b_ysize_tmp;
  int c_k;
  int j;
  int k;
  int ysize_tmp;
  bool exitg1;
  varargin_2_data = varargin_2->data;
  varargin_1_data = varargin_1->data;
  ysize[0] = varargin_1->size[0] + varargin_2->size[0];
  ysize_tmp = varargin_1->size[1];
  ysize[1] = varargin_1->size[1];
  b_ysize_tmp = varargin_1->size[2];
  ysize[2] = varargin_1->size[2];
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 3)) {
    if ((k != 0) && (ysize[k] != varargin_1->size[k])) {
      kb_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    } else {
      k++;
    }
  }
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 3)) {
    if ((k != 0) && (ysize[k] != varargin_2->size[k])) {
      kb_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
    } else {
      k++;
    }
  }
  k = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = ysize[0];
  y->size[1] = varargin_1->size[1];
  y->size[2] = varargin_1->size[2];
  emxEnsureCapacity_real_T(y, k);
  y_data = y->data;
  b = varargin_1->size[0];
  emxInitStruct_cell_wrap_33(&r);
  k = r.f1->size[0] * r.f1->size[1] * r.f1->size[2];
  r.f1->size[0] = varargin_1->size[0];
  r.f1->size[1] = varargin_1->size[1];
  r.f1->size[2] = varargin_1->size[2];
  emxEnsureCapacity_real_T(r.f1, k);
  k = varargin_1->size[0] * varargin_1->size[1] * varargin_1->size[2];
  for (j = 0; j < k; j++) {
    r.f1->data[j] = varargin_1_data[j];
  }
  b_b = varargin_2->size[0];
  emxInitStruct_cell_wrap_33(&r1);
  k = r1.f1->size[0] * r1.f1->size[1] * r1.f1->size[2];
  r1.f1->size[0] = varargin_2->size[0];
  r1.f1->size[1] = varargin_2->size[1];
  r1.f1->size[2] = varargin_2->size[2];
  emxEnsureCapacity_real_T(r1.f1, k);
  k = varargin_2->size[0] * varargin_2->size[1] * varargin_2->size[2];
  for (j = 0; j < k; j++) {
    r1.f1->data[j] = varargin_2_data[j];
  }
  for (b_k = 0; b_k < b_ysize_tmp; b_k++) {
    if (y->size[1] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (c_k = 0; c_k < ysize_tmp; c_k++) {
      if (r.f1->size[0] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      if (r.f1->size[0] - 1 >= 0) {
        ysize[1] = c_k + 1;
        ysize[2] = b_k + 1;
      }
      for (j = 0; j < b; j++) {
        y_data[(j + y->size[0] * c_k) + y->size[0] * y->size[1] * b_k] =
            r.f1->data[(j + r.f1->size[0] * (ysize[1] - 1)) +
                       r.f1->size[0] * r.f1->size[1] * (ysize[2] - 1)];
      }
      if (r.f1->size[0] - 1 < 0) {
        k = 0;
      } else {
        k = r.f1->size[0];
      }
      if (r1.f1->size[0] > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      ysize[1] = c_k + 1;
      ysize[2] = b_k + 1;
      for (j = 0; j < b_b; j++) {
        y_data[((k + j) + y->size[0] * c_k) + y->size[0] * y->size[1] * b_k] =
            r1.f1->data[(j + r1.f1->size[0] * c_k) +
                        r1.f1->size[0] * r1.f1->size[1] * b_k];
      }
    }
  }
  emxFreeStruct_cell_wrap_33(&r1);
  emxFreeStruct_cell_wrap_33(&r);
}

/* End of code generation (cat.c) */
