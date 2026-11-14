/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BLP_gibbs_linear_core.h
 *
 * Code generation for function 'BLP_gibbs_linear_core'
 *
 */

#ifndef BLP_GIBBS_LINEAR_CORE_H
#define BLP_GIBBS_LINEAR_CORE_H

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
void BLP_gibbs_linear_core(const emxArray_real_T *endogenous_variables,
                           const emxArray_real_T *shock_series,
                           const b_struct_T *opts, struct_T *out);

void d_minus(emxArray_real_T *in1, const emxArray_real_T *in2);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (BLP_gibbs_linear_core.h) */
