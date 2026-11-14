/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * abs.c
 *
 * Code generation for function 'abs'
 *
 */

/* Include files */
#include "abs.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_abs(const emxArray_real_T *x, emxArray_real_T *y)
{
  const double *x_data;
  double *y_data;
  int i;
  int k;
  int nx;
  x_data = x->data;
  nx = x->size[0];
  i = y->size[0];
  y->size[0] = x->size[0];
  emxEnsureCapacity_real_T(y, i);
  y_data = y->data;
  if (x->size[0] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (k = 0; k < nx; k++) {
    y_data[k] = fabs(x_data[k]);
  }
}

void c_abs(const double x_data[], const int x_size[2], double y_data[],
           int y_size[2])
{
  int i;
  int k;
  i = x_size[0] * x_size[1];
  y_size[0] = (signed char)x_size[0];
  y_size[1] = (signed char)x_size[1];
  for (k = 0; k < i; k++) {
    y_data[k] = fabs(x_data[k]);
  }
}

/* End of code generation (abs.c) */
