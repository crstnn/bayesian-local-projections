/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * std.c
 *
 * Code generation for function 'std'
 *
 */

/* Include files */
#include "std.h"
#include "blockedSummation.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include "cblas.h"
#include "lapacke.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
double b_std(emxArray_real_T *x)
{
  emxArray_real_T *absdiff;
  double y;
  double *absdiff_data;
  double *x_data;
  int b_k;
  int n;
  x_data = x->data;
  n = x->size[0];
  if (x->size[0] == 0) {
    y = rtNaN;
  } else if (x->size[0] == 1) {
    if (!rtIsInf(x_data[0]) && !rtIsNaN(x_data[0])) {
      y = 0.0;
    } else {
      y = rtNaN;
    }
  } else {
    int k;
    bool b;
    y = blockedSummation(x, x->size[0]) / (double)x->size[0];
    emxInit_real_T(&absdiff, 1);
    k = absdiff->size[0];
    absdiff->size[0] = x->size[0];
    emxEnsureCapacity_real_T(absdiff, k);
    absdiff_data = absdiff->data;
    if (x->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (b_k = 0; b_k < n; b_k++) {
      absdiff_data[b_k] = fabs(x_data[b_k] - y);
    }
    y = cblas_dnrm2((int)x->size[0], &absdiff_data[0], (int)1);
    b = rtIsNaN(y);
    if (b) {
      if (n > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      k = 0;
      int exitg1;
      do {
        exitg1 = 0;
        if (k <= n - 1) {
          if (rtIsNaN(absdiff_data[k])) {
            exitg1 = 1;
          } else {
            k++;
          }
        } else {
          y = rtInf;
          exitg1 = 1;
        }
      } while (exitg1 == 0);
    }
    emxFree_real_T(&absdiff);
    y /= sqrt((double)x->size[0] - 1.0);
  }
  return y;
}

/* End of code generation (std.c) */
