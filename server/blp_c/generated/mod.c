/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mod.c
 *
 * Code generation for function 'mod'
 *
 */

/* Include files */
#include "mod.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
double b_mod(double x, double y)
{
  double r;
  if (y == 0.0) {
    r = x;
  } else if (rtIsNaN(y) || rtIsInf(x)) {
    r = rtNaN;
  } else if (rtIsInf(y)) {
    if (y > 0.0) {
      r = x;
    } else {
      r = y;
    }
  } else {
    if (y > floor(y)) {
      r = fabs(x / y);
      if (fabs(r - floor(r + 0.5)) > 2.220446049250313E-16 * r) {
        r = fmod(x, y);
      } else {
        r = 0.0;
      }
    } else {
      r = fmod(x, y);
    }
    if (r == 0.0) {
      r = y * 0.0;
    } else if ((r > 0.0) && (y < 0.0)) {
      r += y;
    }
  }
  return r;
}

/* End of code generation (mod.c) */
