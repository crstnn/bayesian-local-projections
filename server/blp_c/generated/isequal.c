/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * isequal.c
 *
 * Code generation for function 'isequal'
 *
 */

/* Include files */
#include "isequal.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
bool isequal(const emxArray_real_T *varargin_1)
{
  const double *varargin_1_data;
  bool p;
  varargin_1_data = varargin_1->data;
  p = false;
  if ((varargin_1->size[0] == 1) && (varargin_1->size[1] == 1)) {
    p = true;
  }
  if (p && ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0)) &&
      !(varargin_1_data[0] == 0.0)) {
    p = false;
  }
  return p;
}

/* End of code generation (isequal.c) */
