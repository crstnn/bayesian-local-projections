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
#include "rand.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
double rg2(double a)
{
  double c;
  double x;
  double y;
  c = 3.0 * a - 0.75;
  /* MATLAB Coder: define x before the loop (always overwritten below) */
  double u;
  do {
    double v;
    double w;
    do {
      u = b_rand();
      v = b_rand();
      w = u * (1.0 - u);
      y = c / w;
      b_sqrt(&y);
      y *= u - 0.5;
      x = (a - 1.0) + y;
    } while (!(x >= 0.0));
    u = 64.0 * rt_powd_snf(w, 3.0) * (v * v);
  } while (!((u <= 1.0 - 2.0 * (y * y) / x) ||
             (log(u) <= 2.0 * ((a - 1.0) * log(x / (a - 1.0)) - y))));
  return x;
}

/* End of code generation (rg2.c) */
