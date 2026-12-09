/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * dist_beta.c
 *
 * Code generation for function 'dist_beta'
 *
 */

/* Include files */
#include "dist_beta.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "exp.h"
#include "gammaln.h"
#include "log.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
int dist_beta(const double x_data[], int x_size, double a0, double b0,
              double val_data[])
{
  static rtEqualityCheckInfo cb_emlrtECI = {
      -1,         /* nDims */
      18,         /* lineNo */
      "dist_beta" /* fName */
  };
  emxArray_real_T *b;
  emxArray_real_T *b_b;
  double d;
  double d1;
  double logbeta_p;
  double *b_b_data;
  double *b_data;
  int i;
  int loop_ub;
  int val_size;
  /*  James Morley */
  /*  31 July 2026 */
  /*  Evaluates Beta ordinate */
  /*  */
  /*  INPUTS */
  /*  */
  /* x        realized value */
  /* a0       alpha */
  /* b0       beta */
  /*  */
  /*  OUTPUTS */
  /* x        ordinate for x based on Beta */
  logbeta_p = a0;
  gammaln(&logbeta_p);
  d = b0;
  gammaln(&d);
  d1 = a0 + b0;
  gammaln(&d1);
  logbeta_p = (logbeta_p + d) - d1;
  emxInit_real_T(&b, 1);
  loop_ub = b->size[0];
  b->size[0] = x_size;
  emxEnsureCapacity_real_T(b, loop_ub);
  b_data = b->data;
  for (i = 0; i < x_size; i++) {
    b_data[i] = x_data[i];
  }
  c_log(b);
  b_data = b->data;
  emxInit_real_T(&b_b, 1);
  loop_ub = b_b->size[0];
  b_b->size[0] = x_size;
  emxEnsureCapacity_real_T(b_b, loop_ub);
  b_b_data = b_b->data;
  for (i = 0; i < x_size; i++) {
    b_b_data[i] = 1.0 - x_data[i];
  }
  c_log(b_b);
  b_b_data = b_b->data;
  loop_ub = b->size[0];
  if (b->size[0] != b_b->size[0]) {
    rtSizeEq1DError(b->size[0], b_b->size[0], &cb_emlrtECI);
  }
  for (i = 0; i < loop_ub; i++) {
    b_data[i] =
        (-logbeta_p + (a0 - 1.0) * b_data[i]) + (b0 - 1.0) * b_b_data[i];
  }
  emxFree_real_T(&b_b);
  b_exp(b);
  b_data = b->data;
  loop_ub = b->size[0];
  val_size = b->size[0];
  for (i = 0; i < loop_ub; i++) {
    val_data[i] = b_data[i];
  }
  emxFree_real_T(&b);
  return val_size;
}

/* End of code generation (dist_beta.c) */
