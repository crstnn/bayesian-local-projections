/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * assertCompatibleDims.h
 *
 * Code generation for function 'assertCompatibleDims'
 *
 */

#ifndef ASSERTCOMPATIBLEDIMS_H
#define ASSERTCOMPATIBLEDIMS_H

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
void assertCompatibleDims(const emxArray_real_T *x, const emxArray_real_T *y);

void b_assertCompatibleDims(int x_size, int y_size);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (assertCompatibleDims.h) */
