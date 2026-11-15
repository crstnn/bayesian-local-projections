/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzlarf.c
 *
 * Code generation for function 'xzlarf'
 *
 */

/* Include files */
#include "xzlarf.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void xzlarf(int m, int n, int iv0, double tau, emxArray_real_T *C, int ic0,
            int ldc, emxArray_real_T *work)
{
  double *C_data;
  double *work_data;
  int colbottom;
  int i;
  int ia;
  int iy;
  int lastc;
  int lastv;
  work_data = work->data;
  C_data = C->data;
  if (tau != 0.0) {
    bool exitg2;
    lastv = m;
    i = iv0 + m;
    while ((lastv > 0) && (C_data[i - 2] == 0.0)) {
      lastv--;
      i--;
    }
    lastc = n - 1;
    exitg2 = false;
    while (!exitg2 && (lastc + 1 > 0)) {
      int exitg1;
      i = ic0 + lastc * ldc;
      colbottom = (i + lastv) - 1;
      if ((i <= colbottom) && (colbottom > 2147483646)) {
        eml_int_forloop_overflow_error();
      }
      do {
        exitg1 = 0;
        if (i <= colbottom) {
          if (C_data[i - 1] != 0.0) {
            exitg1 = 1;
          } else {
            i++;
          }
        } else {
          lastc--;
          exitg1 = 2;
        }
      } while (exitg1 == 0);
      if (exitg1 == 1) {
        exitg2 = true;
      }
    }
  } else {
    lastv = 0;
    lastc = -1;
  }
  if (lastv > 0) {
    double c;
    if (lastc + 1 != 0) {
      bool overflow;
      for (iy = 0; iy <= lastc; iy++) {
        work_data[iy] = 0.0;
      }
      i = 0;
      colbottom = ic0 + ldc * lastc;
      if ((ldc == 0) || (ic0 > colbottom)) {
        overflow = false;
      } else {
        overflow = (colbottom > MAX_int32_T - ldc);
      }
      if (ldc == 0) {
        d_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
      if (overflow) {
        eml_int_forloop_overflow_error();
      }
      for (iy = ic0; ldc < 0 ? iy >= colbottom : iy <= colbottom; iy += ldc) {
        int b;
        c = 0.0;
        b = iy + lastv;
        if ((iy <= b - 1) && (b - 1 > 2147483646)) {
          eml_int_forloop_overflow_error();
        }
        for (ia = iy; ia < b; ia++) {
          c += C_data[ia - 1] * C_data[((iv0 + ia) - iy) - 1];
        }
        work_data[i] += c;
        i++;
      }
    }
    if (!(-tau == 0.0)) {
      i = ic0;
      for (iy = 0; iy <= lastc; iy++) {
        c = work_data[iy];
        if (c != 0.0) {
          c *= -tau;
          colbottom = lastv + i;
          if ((i <= colbottom - 1) && (colbottom - 1 > 2147483646)) {
            eml_int_forloop_overflow_error();
          }
          for (ia = i; ia < colbottom; ia++) {
            C_data[ia - 1] += C_data[((iv0 + ia) - i) - 1] * c;
          }
        }
        i += ldc;
      }
    }
  }
}

/* End of code generation (xzlarf.c) */
