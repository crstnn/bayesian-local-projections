/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzgetrf.h
 *
 * Code generation for function 'xzgetrf'
 *
 */

#ifndef XZGETRF_H
#define XZGETRF_H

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
int xzgetrf(int m, int n, emxArray_real_T *A, int lda, emxArray_int32_T *ipiv);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (xzgetrf.h) */
