/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rndc.c
 *
 * Code generation for function 'rndc'
 *
 */

/* Include files */
#include "rndc.h"
#include "blp_webtool_entry_rtwutil.h"
#include "log.h"
#include "rand.h"
#include "rg2.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
double rndc(double a)
{
  double x;
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  a /= 2.0;
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  if (a > 1.0) {
    x = rg2(a);
  } else if (a < 1.0) {
    a++;
    x = b_rand();
    x = rg2(a) * rt_powd_snf(x, 1.0 / a);
  } else {
    x = b_rand();
    b_log(&x);
    x = -x;
  }
  x *= 2.0;
  return x;
}

/* End of code generation (rndc.c) */
