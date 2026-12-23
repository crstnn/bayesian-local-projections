/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * infocheck.c
 *
 * Code generation for function 'infocheck'
 *
 */

/* Include files */
#include "infocheck.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "lapacke.h"
#include <string.h>

/* Function Definitions */
bool infocheck(int info)
{
  static const char fname[14] = {'L', 'A', 'P', 'A', 'C', 'K', 'E',
                                 '_', 'd', 'o', 'r', 'm', 'q', 'r'};
  bool p;
  if (info != 0) {
    bool b_p;
    p = true;
    b_p = false;
    if (info == -7) {
      b_p = true;
    } else if (info == -9) {
      b_p = true;
    } else if (info == -10) {
      b_p = true;
    }
    if (!b_p) {
      if (info == (int)LAPACK_WORK_MEMORY_ERROR) {
        h_rtErrorWithMessageID(h_emlrtRTEI.fName, h_emlrtRTEI.lineNo);
      } else {
        j_rtErrorWithMessageID(fname, info, i_emlrtRTEI.fName,
                               i_emlrtRTEI.lineNo);
      }
    }
  } else {
    p = false;
  }
  return p;
}

/* End of code generation (infocheck.c) */
