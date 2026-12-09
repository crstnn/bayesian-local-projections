/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rg2.c
 *
 * Code generation for function 'rg2'
 *
 */

/* Include files */
#include "rg2.h"
#include "blp_webtool_entry_rtwutil.h"
#include "log.h"
#include "rand.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <string.h>

/* Function Definitions */
double rg2(double a)
{
  double c;
  double d;
  double u;
  double x;
  c = 3.0 * a - 0.75;
  /* MATLAB Coder: define x before the loop (always overwritten below) */
  int exitg1;
  do {
    double v;
    double w;
    double y;
    exitg1 = 0;
    do {
      u = b_rand();
      v = b_rand();
      w = u * (1.0 - u);
      d = c / w;
      b_sqrt(&d);
      y = d * (u - 0.5);
      x = (a - 1.0) + y;
    } while (!(x >= 0.0));
    u = 64.0 * rt_powd_snf(w, 3.0) * (v * v);
    if (u <= 1.0 - 2.0 * (y * y) / x) {
      exitg1 = 1;
    } else {
      b_log(&u);
      d = x / (a - 1.0);
      b_log(&d);
      if (u <= 2.0 * ((a - 1.0) * d - y)) {
        exitg1 = 1;
      }
    }
  } while (exitg1 == 0);
  return x;
}

/* End of code generation (rg2.c) */
