/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ifWhileCond.c
 *
 * Code generation for function 'ifWhileCond'
 *
 */

/* Include files */
#include "ifWhileCond.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
bool ifWhileCond(const emxArray_boolean_T *x)
{
  const bool *x_data;
  bool y;
  x_data = x->data;
  y = ((x->size[0] != 0) && (x->size[1] != 0));
  if (y) {
    int b;
    int k;
    bool exitg1;
    b = x->size[0] * x->size[1];
    if (b > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    if (b <= MIN_int32_T) {
      eml_int_forloop_overflow_error();
    }
    k = 0;
    exitg1 = false;
    while (!exitg1 && (k <= b - 1)) {
      if (!x_data[k]) {
        y = false;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  return y;
}

/* End of code generation (ifWhileCond.c) */
