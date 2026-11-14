/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ols_fcn.h
 *
 * Code generation for function 'ols_fcn'
 *
 */

#ifndef OLS_FCN_H
#define OLS_FCN_H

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
void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2);

double ols_fcn(const emxArray_real_T *y, const emxArray_real_T *x,
               emxArray_real_T *b, emxArray_real_T *u, emxArray_real_T *se);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ols_fcn.h) */
