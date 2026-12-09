/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mean.h
 *
 * Code generation for function 'mean'
 *
 */

#ifndef MEAN_H
#define MEAN_H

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
void b_mean(const emxArray_real_T *x, emxArray_real_T *y);

double c_mean(const emxArray_real_T *x);

double d_mean(const emxArray_boolean_T *x);

double mean(const emxArray_real_T *x);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (mean.h) */
