/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sqrt.c
 *
 * Code generation for function 'sqrt'
 *
 */

/* Include files */
#include "sqrt.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_sqrt(double *x)
{
  if (*x < 0.0) {
    r_rtErrorWithMessageID("sqrt", j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  *x = sqrt(*x);
}

void c_sqrt(emxArray_real_T *x)
{
  double *x_data;
  int i;
  int k;
  int scalarLB;
  int vectorUB;
  bool p;
  x_data = x->data;
  p = false;
  i = x->size[0];
  for (k = 0; k < i; k++) {
    if (p || (x_data[k] < 0.0)) {
      p = true;
    }
  }
  if (p) {
    r_rtErrorWithMessageID("sqrt", j_emlrtRTEI.fName, j_emlrtRTEI.lineNo);
  }
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  scalarLB = (i / 2) << 1;
  vectorUB = scalarLB - 2;
  for (k = 0; k <= vectorUB; k += 2) {
    _mm_storeu_pd(&x_data[k], _mm_sqrt_pd(_mm_loadu_pd(&x_data[k])));
  }
  for (k = scalarLB; k < i; k++) {
    x_data[k] = sqrt(x_data[k]);
  }
}

/* End of code generation (sqrt.c) */
