/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * exp.c
 *
 * Code generation for function 'exp'
 *
 */

/* Include files */
#include "exp.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_exp(emxArray_real_T *x)
{
  double *x_data;
  int k;
  int nx;
  x_data = x->data;
  nx = x->size[0];
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < nx; k++) {
    x_data[k] = exp(x_data[k]);
  }
}

void c_exp(emxArray_real_T *x)
{
  double *x_data;
  int k;
  int nx;
  x_data = x->data;
  nx = x->size[0] * x->size[1];
  if (nx > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  if (nx <= MIN_int32_T) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < nx; k++) {
    x_data[k] = exp(x_data[k]);
  }
}

/* End of code generation (exp.c) */
