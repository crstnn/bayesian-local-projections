/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rand.c
 *
 * Code generation for function 'rand'
 *
 */

/* Include files */
#include "rand.h"
#include "blp_webtool_entry_data.h"
#include "eml_rand_mt19937ar.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
double b_rand(void)
{
  return genrandu(state);
}

/* End of code generation (rand.c) */
