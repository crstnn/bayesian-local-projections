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
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
double b_std(const emxArray_real_T *x)
{
  emxArray_real_T *absdiff;
  const double *x_data;
  double y;
  double *absdiff_data;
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
    double scale;
    double xbar;
    int k;
    bool b;
    xbar = blockedSummation(x, x->size[0]) / (double)x->size[0];
    emxInit_real_T(&absdiff, 1);
    k = absdiff->size[0];
    absdiff->size[0] = x->size[0];
    emxEnsureCapacity_real_T(absdiff, k);
    absdiff_data = absdiff->data;
    if (x->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    y = 0.0;
    scale = 3.312168642111238E-170;
    for (b_k = 0; b_k < n; b_k++) {
      double d;
      d = fabs(x_data[b_k] - xbar);
      absdiff_data[b_k] = d;
      if (d > scale) {
        double t;
        t = scale / d;
        y = y * t * t + 1.0;
        scale = d;
      } else {
        double t;
        t = d / scale;
        y += t * t;
      }
    }
    y = scale * sqrt(y);
    b = rtIsNaN(y);
    if (b) {
      if (n > 2147483646) {
        eml_int_forloop_overflow_error();
      }
      k = 0;
      int exitg1;
      do {
        exitg1 = 0;
        if (k <= x->size[0] - 1) {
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
