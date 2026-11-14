/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rng.c
 *
 * Code generation for function 'rng'
 *
 */

/* Include files */
#include "rng.h"
#include "blp_webtool_entry_data.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void rng(double varargin_1)
{
  int mti;
  unsigned int seed;
  if (varargin_1 < 4.294967296E+9) {
    if (varargin_1 >= 0.0) {
      seed = (unsigned int)varargin_1;
    } else {
      seed = 0U;
    }
  } else if (varargin_1 >= 4.294967296E+9) {
    seed = MAX_uint32_T;
  } else {
    seed = 0U;
  }
  if (seed == 0U) {
    seed = 5489U;
  }
  state[0] = seed;
  for (mti = 0; mti < 623; mti++) {
    seed = ((seed ^ seed >> 30U) * 1812433253U + (unsigned int)mti) + 1U;
    state[mti + 1] = seed;
  }
  state[624] = 624U;
}

/* End of code generation (rng.c) */
