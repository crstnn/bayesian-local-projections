/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * tslscf_fcn.h
 *
 * Code generation for function 'tslscf_fcn'
 *
 */

#ifndef TSLSCF_FCN_H
#define TSLSCF_FCN_H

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
double tslscf_fcn(const emxArray_real_T *y, const emxArray_real_T *x,
                  const emxArray_real_T *z, double i, double h,
                  emxArray_real_T *b1, emxArray_real_T *z11, double l, double k,
                  emxArray_real_T *b, emxArray_real_T *u, emxArray_real_T *se,
                  emxArray_real_T *x_hat);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (tslscf_fcn.h) */
