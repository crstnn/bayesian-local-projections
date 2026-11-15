/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * repelem.c
 *
 * Code generation for function 'repelem'
 *
 */

/* Include files */
#include "repelem.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void o_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void o_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Replication factors must be nonnegative integer-valued "
                  "scalars or vectors.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

int repelem(const double x_data[], double varargin_1, double y_data[])
{
  static rtRunTimeErrorInfo m_emlrtRTEI = {
      19,       /* lineNo */
      "repelem" /* fName */
  };
  int b_i;
  int k;
  int y_size;
  if (!(floor(varargin_1) == varargin_1)) {
    o_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }
  y_size = (int)varargin_1 << 1;
  if (y_size != 0) {
    int i;
    int rowIdx;
    rowIdx = -1;
    i = (int)varargin_1;
    for (b_i = 0; b_i < 2; b_i++) {
      for (k = 0; k < i; k++) {
        y_data[(rowIdx + k) + 1] = x_data[b_i];
      }
      if ((int)varargin_1 - 1 >= 0) {
        rowIdx += (int)varargin_1;
      }
    }
  }
  return y_size;
}

/* End of code generation (repelem.c) */
