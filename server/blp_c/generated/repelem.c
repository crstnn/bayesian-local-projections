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
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void s_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void s_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Replication factors must be nonnegative integer-valued "
                  "scalars or vectors.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void repelem(const double x_data[], double varargin_1, emxArray_real_T *y)
{
  static rtRunTimeErrorInfo gb_emlrtRTEI = {
      19,       /* lineNo */
      "repelem" /* fName */
  };
  double *y_data;
  int i;
  int k;
  int rowreps;
  int sz_idx_0;
  if (!(floor(varargin_1) == varargin_1)) {
    s_rtErrorWithMessageID(gb_emlrtRTEI.fName, gb_emlrtRTEI.lineNo);
  }
  sz_idx_0 = (int)varargin_1 << 1;
  rowreps = y->size[0];
  y->size[0] = sz_idx_0;
  emxEnsureCapacity_real_T(y, rowreps);
  y_data = y->data;
  if (sz_idx_0 != 0) {
    bool overflow;
    sz_idx_0 = -1;
    rowreps = (int)varargin_1;
    overflow = ((int)varargin_1 > 2147483646);
    for (i = 0; i < 2; i++) {
      if (overflow) {
        eml_int_forloop_overflow_error();
      }
      if ((int)varargin_1 <= MIN_int32_T) {
        eml_int_forloop_overflow_error();
      }
      for (k = 0; k < rowreps; k++) {
        y_data[(sz_idx_0 + k) + 1] = x_data[i];
      }
      if ((int)varargin_1 - 1 >= 0) {
        sz_idx_0 += (int)varargin_1;
      }
    }
  }
}

/* End of code generation (repelem.c) */
