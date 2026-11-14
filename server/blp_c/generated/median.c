/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * median.c
 *
 * Code generation for function 'median'
 *
 */

/* Include files */
#include "median.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "quickselect.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
double median(const emxArray_real_T *x)
{
  emxArray_real_T *a__4;
  const double *x_data;
  double y;
  double *a__4_data;
  int i;
  int j2;
  int j3;
  int k;
  int vlen;
  x_data = x->data;
  vlen = x->size[0];
  if (x->size[0] == 0) {
    y = rtNaN;
  } else {
    if (x->size[0] > 2147483646) {
      eml_int_forloop_overflow_error();
    }
    k = 0;
    emxInit_real_T(&a__4, 1);
    int exitg1;
    do {
      exitg1 = 0;
      if (k <= vlen - 1) {
        if (rtIsNaN(x_data[k])) {
          y = rtNaN;
          exitg1 = 1;
        } else {
          k++;
        }
      } else {
        if (vlen <= 4) {
          if (vlen == 0) {
            y = rtNaN;
          } else if (vlen == 1) {
            y = x_data[0];
          } else if (vlen == 2) {
            if (((x_data[0] < 0.0) != (x_data[1] < 0.0)) ||
                rtIsInf(x_data[0])) {
              y = (x_data[0] + x_data[1]) / 2.0;
            } else {
              y = x_data[0] + (x_data[1] - x_data[0]) / 2.0;
            }
          } else if (vlen == 3) {
            if (x_data[0] < x_data[1]) {
              if (x_data[1] < x_data[2]) {
                k = 1;
              } else if (x_data[0] < x_data[2]) {
                k = 2;
              } else {
                k = 0;
              }
            } else if (x_data[0] < x_data[2]) {
              k = 0;
            } else if (x_data[1] < x_data[2]) {
              k = 2;
            } else {
              k = 1;
            }
            y = x_data[k];
          } else {
            if (x_data[0] < x_data[1]) {
              if (x_data[1] < x_data[2]) {
                k = 0;
                j2 = 1;
                j3 = 2;
              } else if (x_data[0] < x_data[2]) {
                k = 0;
                j2 = 2;
                j3 = 1;
              } else {
                k = 2;
                j2 = 0;
                j3 = 1;
              }
            } else if (x_data[0] < x_data[2]) {
              k = 1;
              j2 = 0;
              j3 = 2;
            } else if (x_data[1] < x_data[2]) {
              k = 1;
              j2 = 2;
              j3 = 0;
            } else {
              k = 2;
              j2 = 1;
              j3 = 0;
            }
            if (x_data[k] < x_data[3]) {
              if (x_data[3] < x_data[j3]) {
                if (((x_data[j2] < 0.0) != (x_data[3] < 0.0)) ||
                    rtIsInf(x_data[j2])) {
                  y = (x_data[j2] + x_data[3]) / 2.0;
                } else {
                  y = x_data[j2] + (x_data[3] - x_data[j2]) / 2.0;
                }
              } else if (((x_data[j2] < 0.0) != (x_data[j3] < 0.0)) ||
                         rtIsInf(x_data[j2])) {
                y = (x_data[j2] + x_data[j3]) / 2.0;
              } else {
                y = x_data[j2] + (x_data[j3] - x_data[j2]) / 2.0;
              }
            } else if (((x_data[k] < 0.0) != (x_data[j2] < 0.0)) ||
                       rtIsInf(x_data[k])) {
              y = (x_data[k] + x_data[j2]) / 2.0;
            } else {
              y = x_data[k] + (x_data[j2] - x_data[k]) / 2.0;
            }
          }
        } else {
          int midm1;
          midm1 = vlen >> 1;
          if (((unsigned int)vlen & 1U) == 0U) {
            k = a__4->size[0];
            a__4->size[0] = vlen;
            emxEnsureCapacity_real_T(a__4, k);
            a__4_data = a__4->data;
            for (i = 0; i < vlen; i++) {
              a__4_data[i] = x_data[i];
            }
            y = quickselect(a__4, midm1 + 1, vlen, &k, &j3);
            if (midm1 < k) {
              double b;
              b = quickselect(a__4, midm1, j3 - 1, &k, &j2);
              if (((y < 0.0) != (b < 0.0)) || rtIsInf(y)) {
                y = (y + b) / 2.0;
              } else {
                y += (b - y) / 2.0;
              }
            }
          } else {
            k = a__4->size[0];
            a__4->size[0] = vlen;
            emxEnsureCapacity_real_T(a__4, k);
            a__4_data = a__4->data;
            for (i = 0; i < vlen; i++) {
              a__4_data[i] = x_data[i];
            }
            y = quickselect(a__4, midm1 + 1, vlen, &k, &j2);
          }
        }
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    emxFree_real_T(&a__4);
  }
  return y;
}

/* End of code generation (median.c) */
