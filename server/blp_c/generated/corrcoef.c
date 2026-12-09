/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * corrcoef.c
 *
 * Code generation for function 'corrcoef'
 *
 */

/* Include files */
#include "corrcoef.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void u_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void u_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Row-vector input is only supported when the first two "
                  "inputs are vectors and non-scalar.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void corrcoef(const emxArray_real_T *x, double r_data[], int r_size[2])
{
  static rtRunTimeErrorInfo fb_emlrtRTEI = {
      50,        /* lineNo */
      "corrcoef" /* fName */
  };
  emxArray_real_T *b_x;
  double d_data[5];
  const double *x_data;
  double absrij;
  double s;
  double *b_x_data;
  int b_j;
  int fm;
  int i;
  int j;
  int k;
  int loop_ub;
  int n;
  x_data = x->data;
  if ((x->size[0] == 1) && (x->size[1] != 1)) {
    u_rtErrorWithMessageID(fb_emlrtRTEI.fName, fb_emlrtRTEI.lineNo);
  }
  emxInit_real_T(&b_x, 2);
  n = x->size[0];
  loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  i = x->size[1];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, loop_ub);
  b_x_data = b_x->data;
  loop_ub = x->size[0] * x->size[1];
  for (k = 0; k < loop_ub; k++) {
    b_x_data[k] = x_data[k];
  }
  r_size[0] = x->size[1];
  r_size[1] = x->size[1];
  loop_ub = x->size[1] * x->size[1];
  if (loop_ub - 1 >= 0) {
    memset(&r_data[0], 0, (unsigned int)loop_ub * sizeof(double));
  }
  if (x->size[0] < 2) {
    r_size[0] = x->size[1];
    r_size[1] = x->size[1];
    for (k = 0; k < loop_ub; k++) {
      r_data[k] = rtNaN;
    }
  } else {
    for (j = 0; j < i; j++) {
      s = 0.0;
      if (n > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (k = 0; k < n; k++) {
        s += b_x_data[k + b_x->size[0] * j];
      }
      s /= (double)x->size[0];
      for (k = 0; k < n; k++) {
        b_x_data[k + b_x->size[0] * j] -= s;
      }
    }
    fm = x->size[0] - 1;
    for (b_j = 0; b_j < i; b_j++) {
      s = 0.0;
      if (n > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      for (k = 0; k < n; k++) {
        absrij = b_x_data[k + b_x->size[0] * b_j];
        s += absrij * absrij;
      }
      loop_ub = r_size[0] * b_j;
      r_data[b_j + loop_ub] = s / (double)fm;
      for (k = b_j + 2; k <= i; k++) {
        s = 0.0;
        for (j = 0; j < n; j++) {
          s += b_x_data[j + b_x->size[0] * (k - 1)] *
               b_x_data[j + b_x->size[0] * b_j];
        }
        r_data[(k + loop_ub) - 1] = s / (double)fm;
      }
    }
  }
  emxFree_real_T(&b_x);
  for (k = 0; k < i; k++) {
    s = r_data[k + r_size[0] * k];
    if (s < 0.0) {
      v_rtErrorWithMessageID("sqrt", n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    d_data[k] = sqrt(s);
  }
  for (j = 0; j < i; j++) {
    fm = j + 2;
    for (k = fm; k <= i; k++) {
      loop_ub = (k + r_size[0] * j) - 1;
      r_data[loop_ub] = r_data[loop_ub] / d_data[k - 1] / d_data[j];
    }
    for (k = fm; k <= i; k++) {
      loop_ub = (k + r_size[0] * j) - 1;
      s = r_data[loop_ub];
      absrij = fabs(s);
      if (absrij > 1.0) {
        s /= absrij;
        r_data[loop_ub] = s;
      }
      r_data[j + r_size[0] * (k - 1)] = r_data[loop_ub];
    }
    loop_ub = j + r_size[0] * j;
    s = r_data[loop_ub];
    if (s > 0.0) {
      if (rtIsNaN(s)) {
        r_data[loop_ub] = rtNaN;
      } else if (s < 0.0) {
        r_data[loop_ub] = -1.0;
      } else {
        r_data[loop_ub] = (s > 0.0);
      }
    } else {
      r_data[loop_ub] = rtNaN;
    }
  }
}

/* End of code generation (corrcoef.c) */
