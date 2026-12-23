/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * interp1.c
 *
 * Code generation for function 'interp1'
 *
 */

/* Include files */
#include "interp1.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void bb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void cb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void db_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void bb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "The data abscissae must be distinct and strictly monotonic.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void cb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "A minimum of two data points is required.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void db_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Y must have length(X) rows.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

int interp1(const emxArray_real_T *varargin_1,
            const emxArray_real_T *varargin_2, const double varargin_3_data[],
            int varargin_3_size, double Vq_data[])
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      139,           /* lineNo */
      "interp1_work" /* fName */
  };
  static rtRunTimeErrorInfo hb_emlrtRTEI = {
      155,           /* lineNo */
      "interp1_work" /* fName */
  };
  static rtRunTimeErrorInfo ib_emlrtRTEI = {
      214,           /* lineNo */
      "interp1_work" /* fName */
  };
  emxArray_real_T *x;
  emxArray_real_T *y;
  const double *varargin_1_data;
  const double *varargin_2_data;
  double xtmp;
  double *x_data;
  double *y_data;
  int Vq_size;
  int b_j1;
  int loop_ub;
  int low_ip1;
  int n;
  int nd2;
  int nx;
  varargin_2_data = varargin_2->data;
  varargin_1_data = varargin_1->data;
  emxInit_real_T(&y, 1);
  nd2 = varargin_2->size[0];
  n = y->size[0];
  y->size[0] = varargin_2->size[0];
  emxEnsureCapacity_real_T(y, n);
  y_data = y->data;
  for (b_j1 = 0; b_j1 < nd2; b_j1++) {
    y_data[b_j1] = varargin_2_data[b_j1];
  }
  emxInit_real_T(&x, 1);
  loop_ub = varargin_1->size[0];
  n = x->size[0];
  x->size[0] = varargin_1->size[0];
  emxEnsureCapacity_real_T(x, n);
  x_data = x->data;
  for (b_j1 = 0; b_j1 < loop_ub; b_j1++) {
    x_data[b_j1] = varargin_1_data[b_j1];
  }
  nx = varargin_1->size[0] - 1;
  if (varargin_1->size[0] != varargin_2->size[0]) {
    db_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  if (varargin_1->size[0] <= 1) {
    cb_rtErrorWithMessageID(hb_emlrtRTEI.fName, hb_emlrtRTEI.lineNo);
  }
  Vq_size = varargin_3_size;
  for (b_j1 = 0; b_j1 < varargin_3_size; b_j1++) {
    Vq_data[b_j1] = rtNaN;
  }
  if (varargin_1->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  if (varargin_1_data[1] < varargin_1_data[0]) {
    n = varargin_1->size[0] >> 1;
    for (b_j1 = 0; b_j1 < n; b_j1++) {
      xtmp = x_data[b_j1];
      nd2 = nx - b_j1;
      x_data[b_j1] = x_data[nd2];
      x_data[nd2] = xtmp;
    }
    if (varargin_2->size[0] > 1) {
      n = varargin_2->size[0] - 1;
      nd2 = varargin_2->size[0] >> 1;
      for (b_j1 = 0; b_j1 < nd2; b_j1++) {
        xtmp = y_data[b_j1];
        low_ip1 = n - b_j1;
        y_data[b_j1] = y_data[low_ip1];
        y_data[low_ip1] = xtmp;
      }
    }
  }
  for (b_j1 = 2; b_j1 <= nx + 1; b_j1++) {
    if (x_data[b_j1 - 1] <= x_data[b_j1 - 2]) {
      bb_rtErrorWithMessageID(ib_emlrtRTEI.fName, ib_emlrtRTEI.lineNo);
    }
  }
  for (b_j1 = 0; b_j1 < varargin_3_size; b_j1++) {
    xtmp = varargin_3_data[b_j1];
    if (rtIsNaN(xtmp)) {
      Vq_data[b_j1] = rtNaN;
    } else if (!(xtmp > x_data[nx]) && !(xtmp < x_data[0])) {
      n = loop_ub;
      nd2 = 1;
      low_ip1 = 2;
      while (n > low_ip1) {
        int mid_i;
        mid_i = (nd2 >> 1) + (n >> 1);
        if ((((unsigned int)nd2 & 1U) == 1U) &&
            (((unsigned int)n & 1U) == 1U)) {
          mid_i++;
        }
        if (varargin_3_data[b_j1] >= x_data[mid_i - 1]) {
          nd2 = mid_i;
          low_ip1 = mid_i + 1;
        } else {
          n = mid_i;
        }
      }
      xtmp = x_data[nd2 - 1];
      xtmp = (varargin_3_data[b_j1] - xtmp) / (x_data[nd2] - xtmp);
      if (xtmp == 0.0) {
        Vq_data[b_j1] = y_data[nd2 - 1];
      } else if (xtmp == 1.0) {
        Vq_data[b_j1] = y_data[nd2];
      } else {
        double Vq_tmp;
        Vq_tmp = y_data[nd2 - 1];
        if (Vq_tmp == y_data[nd2]) {
          Vq_data[b_j1] = Vq_tmp;
        } else {
          Vq_data[b_j1] = (1.0 - xtmp) * Vq_tmp + xtmp * y_data[nd2];
        }
      }
    }
  }
  emxFree_real_T(&x);
  emxFree_real_T(&y);
  return Vq_size;
}

/* End of code generation (interp1.c) */
