/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mrdivide_helper.c
 *
 * Code generation for function 'mrdivide_helper'
 *
 */

/* Include files */
#include "mrdivide_helper.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xgeqp3.h"
#include <string.h>

/* Function Definitions */
void mrdiv(double A, const double B_data[], const int B_size[2],
           double Y_data[], int Y_size[2])
{
  emxArray_int32_T *jpvt;
  emxArray_real_T *b_A;
  emxArray_real_T *tau;
  double b_Y_data[11];
  double *A_data;
  int j;
  int *jpvt_data;
  if (B_size[0] == 0) {
    Y_size[0] = 1;
    Y_size[1] = 0;
  } else if (B_size[0] == 1) {
    Y_size[0] = 1;
    Y_size[1] = 1;
    Y_data[0] = A / B_data[0];
  } else {
    int loop_ub;
    int rankA;
    emxInit_real_T(&b_A, 2);
    rankA = b_A->size[0] * b_A->size[1];
    b_A->size[0] = 1;
    b_A->size[1] = 2;
    emxEnsureCapacity_real_T(b_A, rankA);
    A_data = b_A->data;
    for (j = 0; j < 2; j++) {
      A_data[b_A->size[0] * j] = B_data[j];
    }
    emxInit_real_T(&tau, 1);
    emxInit_int32_T(&jpvt, 2);
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    A_data = b_A->data;
    emxFree_real_T(&tau);
    rankA = rankFromQR(b_A);
    loop_ub = b_A->size[1];
    if (loop_ub - 1 >= 0) {
      memset(&b_Y_data[0], 0, (unsigned int)loop_ub * sizeof(double));
    }
    if (rankA - 1 >= 0) {
      b_Y_data[jpvt_data[0] - 1] = A;
    }
    for (j = rankA; j >= 1; j--) {
      int i;
      i = jpvt_data[0];
      b_Y_data[i - 1] /= A_data[0];
    }
    emxFree_int32_T(&jpvt);
    Y_size[0] = 1;
    Y_size[1] = b_A->size[1];
    emxFree_real_T(&b_A);
    if (loop_ub - 1 >= 0) {
      memcpy(&Y_data[0], &b_Y_data[0], (unsigned int)loop_ub * sizeof(double));
    }
  }
}

/* End of code generation (mrdivide_helper.c) */
