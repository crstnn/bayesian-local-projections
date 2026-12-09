/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mtimes.c
 *
 * Code generation for function 'mtimes'
 *
 */

/* Include files */
#include "mtimes.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "cblas.h"
#include "lapacke.h"
#include <string.h>

/* Function Definitions */
void b_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C)
{
  double *A_data;
  double *B_data;
  double *C_data;
  int i1;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0)) {
    int i;
    int loop_ub;
    loop_ub = A->size[1];
    i = C->size[0];
    C->size[0] = A->size[1];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      C_data[i1] = 0.0;
    }
  } else {
    int i;
    i = C->size[0];
    C->size[0] = A->size[1];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasTrans, CblasNoTrans, (int)A->size[1],
                (int)1, (int)A->size[0], 1.0, &A_data[0], (int)A->size[0],
                &B_data[0], (int)B->size[0], 0.0, &C_data[0], (int)A->size[1]);
  }
}

void c_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C)
{
  double *A_data;
  double *B_data;
  double *C_data;
  int i1;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0)) {
    int i;
    int loop_ub;
    loop_ub = A->size[0];
    i = C->size[0];
    C->size[0] = A->size[0];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      C_data[i1] = 0.0;
    }
  } else {
    int i;
    i = C->size[0];
    C->size[0] = A->size[0];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasNoTrans, CblasNoTrans, (int)A->size[0],
                (int)1, (int)A->size[1], 1.0, &A_data[0], (int)A->size[0],
                &B_data[0], (int)B->size[0], 0.0, &C_data[0], (int)A->size[0]);
  }
}

double d_mtimes(emxArray_real_T *A, const emxArray_real_T *B)
{
  const double *B_data;
  double C;
  double *A_data;
  B_data = B->data;
  A_data = A->data;
  if (A->size[0] < 1) {
    C = 0.0;
  } else {
    C = cblas_ddot((int)A->size[0], &A_data[0], (int)1, &B_data[0], (int)1);
  }
  return C;
}

void e_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C)
{
  double *A_data;
  double *B_data;
  double *C_data;
  int i;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0) ||
      (B->size[1] == 0)) {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[0];
    C->size[1] = B->size[0];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    loop_ub = A->size[0] * B->size[0];
    for (i = 0; i < loop_ub; i++) {
      C_data[i] = 0.0;
    }
  } else {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[0];
    C->size[1] = B->size[0];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasNoTrans, CblasTrans, (int)A->size[0],
                (int)B->size[0], (int)A->size[1], 1.0, &A_data[0],
                (int)A->size[0], &B_data[0], (int)B->size[0], 0.0, &C_data[0],
                (int)A->size[0]);
  }
}

void f_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C)
{
  double *A_data;
  double *B_data;
  double *C_data;
  int i;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0) ||
      (B->size[1] == 0)) {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[0];
    C->size[1] = B->size[1];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    loop_ub = A->size[0] * B->size[1];
    for (i = 0; i < loop_ub; i++) {
      C_data[i] = 0.0;
    }
  } else {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[0];
    C->size[1] = B->size[1];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasNoTrans, CblasNoTrans, (int)A->size[0],
                (int)B->size[1], (int)A->size[1], 1.0, &A_data[0],
                (int)A->size[0], &B_data[0], (int)B->size[0], 0.0, &C_data[0],
                (int)A->size[0]);
  }
}

void g_mtimes(emxArray_real_T *A, const emxArray_real_T *B, emxArray_real_T *C)
{
  const double *B_data;
  double *A_data;
  double *C_data;
  int i1;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[1] == 0)) {
    int i;
    int loop_ub;
    loop_ub = A->size[0];
    i = C->size[0];
    C->size[0] = A->size[0];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      C_data[i1] = 0.0;
    }
  } else {
    int i;
    i = C->size[0];
    C->size[0] = A->size[0];
    emxEnsureCapacity_real_T(C, i);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasNoTrans, CblasTrans, (int)A->size[0],
                (int)1, (int)A->size[1], 1.0, &A_data[0], (int)A->size[0],
                &B_data[0], (int)1, 0.0, &C_data[0], (int)A->size[0]);
  }
}

void mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C)
{
  double *A_data;
  double *B_data;
  double *C_data;
  int i;
  B_data = B->data;
  A_data = A->data;
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0) ||
      (B->size[1] == 0)) {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[1];
    C->size[1] = B->size[1];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    loop_ub = A->size[1] * B->size[1];
    for (i = 0; i < loop_ub; i++) {
      C_data[i] = 0.0;
    }
  } else {
    int loop_ub;
    loop_ub = C->size[0] * C->size[1];
    C->size[0] = A->size[1];
    C->size[1] = B->size[1];
    emxEnsureCapacity_real_T(C, loop_ub);
    C_data = C->data;
    cblas_dgemm(CblasColMajor, CblasTrans, CblasNoTrans, (int)A->size[1],
                (int)B->size[1], (int)A->size[0], 1.0, &A_data[0],
                (int)A->size[0], &B_data[0], (int)B->size[0], 0.0, &C_data[0],
                (int)A->size[1]);
  }
}

/* End of code generation (mtimes.c) */
