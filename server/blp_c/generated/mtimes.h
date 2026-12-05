/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mtimes.h
 *
 * Code generation for function 'mtimes'
 *
 */

#ifndef MTIMES_H
#define MTIMES_H

/* Include files */
#include "blp_webtool_entry_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

/* Custom Header Code */
#include "blp_progress.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C);

void c_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C);

double d_mtimes(emxArray_real_T *A, const emxArray_real_T *B);

void e_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C);

void f_mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C);

void g_mtimes(emxArray_real_T *A, const double B_data[], const int B_size[2],
              emxArray_real_T *C);

void mtimes(emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *C);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (mtimes.h) */
