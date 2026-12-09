/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * randn.c
 *
 * Code generation for function 'randn'
 *
 */

/* Include files */
#include "randn.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_rand_mt19937ar.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
double b_randn(void)
{
  return eml_rand_mt19937ar(state);
}

void randn(double varargin_1, emxArray_real_T *r)
{
  double *r_data;
  int i;
  int i1;
  int k;
  i = (int)varargin_1;
  i1 = r->size[0];
  r->size[0] = (int)varargin_1;
  emxEnsureCapacity_real_T(r, i1);
  r_data = r->data;
  for (k = 0; k < i; k++) {
    r_data[k] = eml_rand_mt19937ar(state);
  }
}

/* End of code generation (randn.c) */
