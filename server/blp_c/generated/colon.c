/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * colon.c
 *
 * Code generation for function 'colon'
 *
 */

/* Include files */
#include "colon.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void eml_float_colon(double a, double b, emxArray_real_T *y)
{
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      420,              /* lineNo */
      "assert_pmaxsize" /* fName */
  };
  double apnd;
  double cdiff;
  double ndbl;
  double *y_data;
  int k;
  int n;
  int nm1d2;
  ndbl = floor((b - a) + 0.5);
  apnd = a + ndbl;
  cdiff = apnd - b;
  if (fabs(cdiff) < 4.440892098500626E-16 * fmax(fabs(a), b)) {
    ndbl++;
    apnd = b;
  } else if (cdiff > 0.0) {
    apnd = a + (ndbl - 1.0);
  } else {
    ndbl++;
  }
  if (ndbl >= 0.0) {
    n = (int)ndbl;
  } else {
    n = 0;
  }
  if (ndbl > 2.147483647E+9) {
    i_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  nm1d2 = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = n;
  emxEnsureCapacity_real_T(y, nm1d2);
  y_data = y->data;
  if (n > 0) {
    y_data[0] = a;
    if (n > 1) {
      y_data[n - 1] = apnd;
      nm1d2 = (int)((unsigned int)(n - 1) >> 1);
      for (k = 0; k <= nm1d2 - 2; k++) {
        y_data[k + 1] = a + ((double)k + 1.0);
        y_data[(n - k) - 2] = apnd - ((double)k + 1.0);
      }
      if (nm1d2 << 1 == n - 1) {
        y_data[nm1d2] = (a + apnd) / 2.0;
      } else {
        y_data[nm1d2] = a + (double)nm1d2;
        y_data[nm1d2 + 1] = apnd - (double)nm1d2;
      }
    }
  }
}

void eml_integer_colon_dispatcher(int b, emxArray_int32_T *y)
{
  int k;
  int yk;
  int *y_data;
  yk = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = b;
  emxEnsureCapacity_int32_T(y, yk);
  y_data = y->data;
  if (b > 0) {
    y_data[0] = 1;
    yk = 1;
    if (b > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    for (k = 2; k <= b; k++) {
      yk++;
      y_data[k - 1] = yk;
    }
  }
}

/* End of code generation (colon.c) */
