/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * linspace.c
 *
 * Code generation for function 'linspace'
 *
 */

/* Include files */
#include "linspace.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_linspace(double N, emxArray_real_T *y)
{
  double *y_data;
  int k;
  if (N < 1.0) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    int i;
    int i1;
    i = y->size[0] * y->size[1];
    y->size[0] = 1;
    i1 = (int)N;
    y->size[1] = (int)N;
    emxEnsureCapacity_real_T(y, i);
    y_data = y->data;
    y_data[(int)N - 1] = 1.0;
    if (y->size[1] >= 2) {
      y_data[0] = 0.0;
      if (y->size[1] >= 3) {
        double delta1;
        delta1 = 1.0 / ((double)y->size[1] - 1.0);
        for (k = 0; k <= i1 - 3; k++) {
          y_data[k + 1] = (double)(k + 1) * delta1;
        }
      }
    }
  }
}

void c_linspace(double d1, double d2, double y[400])
{
  int k;
  y[399] = d2;
  y[0] = d1;
  if (d1 == -d2) {
    double d2scaled;
    d2scaled = d2 / 399.0;
    for (k = 0; k < 398; k++) {
      y[k + 1] = (2.0 * ((double)k + 2.0) - 401.0) * d2scaled;
    }
  } else if (((d1 < 0.0) != (d2 < 0.0)) &&
             ((fabs(d1) > 8.988465674311579E+307) ||
              (fabs(d2) > 8.988465674311579E+307))) {
    double d2scaled;
    double delta2;
    d2scaled = d1 / 399.0;
    delta2 = d2 / 399.0;
    for (k = 0; k < 398; k++) {
      y[k + 1] =
          (d1 + delta2 * ((double)k + 1.0)) - d2scaled * ((double)k + 1.0);
    }
  } else {
    double d2scaled;
    d2scaled = (d2 - d1) / 399.0;
    for (k = 0; k < 398; k++) {
      y[k + 1] = d1 + ((double)k + 1.0) * d2scaled;
    }
  }
}

void linspace(double d1, double d2, double N, double y_data[], int y_size[2])
{
  int i;
  int k;
  y_size[0] = 1;
  i = (int)N;
  y_size[1] = (int)N;
  y_data[(int)N - 1] = d2;
  y_data[0] = d1;
  if (d1 == -d2) {
    double d2scaled;
    d2scaled = d2 / ((double)(int)N - 1.0);
    for (k = 2; k < i; k++) {
      y_data[k - 1] = ((double)((k << 1) - (int)N) - 1.0) * d2scaled;
    }
    if (((unsigned int)(int)N & 1U) == 1U) {
      y_data[(int)N >> 1] = 0.0;
    }
  } else {
    double d2scaled;
    d2scaled = (d2 - d1) / ((double)(int)N - 1.0);
    for (k = 0; k <= i - 3; k++) {
      y_data[k + 1] = d1 + (double)(k + 1) * d2scaled;
    }
  }
}

/* End of code generation (linspace.c) */
