/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * length.c
 *
 * Code generation for function 'length'
 *
 */

/* Include files */
#include "length.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
int intlength(int varargin_1, int varargin_2)
{
  int n;
  if ((varargin_1 == 0) || (varargin_2 == 0)) {
    n = 0;
  } else if (varargin_1 >= varargin_2) {
    n = varargin_1;
  } else {
    n = varargin_2;
  }
  return n;
}

/* End of code generation (length.c) */
