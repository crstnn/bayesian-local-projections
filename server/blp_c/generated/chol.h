/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * chol.h
 *
 * Code generation for function 'chol'
 *
 */

#ifndef CHOL_H
#define CHOL_H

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
void b_chol(emxArray_real_T *A);

void c_chol(double *A);

int chol(emxArray_real_T *A, int *jmax);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (chol.h) */
