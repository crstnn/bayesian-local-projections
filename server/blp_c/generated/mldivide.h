/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mldivide.h
 *
 * Code generation for function 'mldivide'
 *
 */

#ifndef MLDIVIDE_H
#define MLDIVIDE_H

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
void b_mldivide(const emxArray_real_T *A, emxArray_real_T *B,
                emxArray_real_T *Y);

void mldivide(const emxArray_real_T *A, emxArray_real_T *B, emxArray_real_T *Y);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (mldivide.h) */
