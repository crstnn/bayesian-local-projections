/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_regimes_estimate.h
 *
 * Code generation for function 'blp_regimes_estimate'
 *
 */

#ifndef BLP_REGIMES_ESTIMATE_H
#define BLP_REGIMES_ESTIMATE_H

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
void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2);

void blp_regimes_estimate(const emxArray_real_T *endogenous_variables,
                          const emxArray_real_T *shock,
                          const emxArray_real_T *transition_variable,
                          const j_struct_T *opts, d_struct_T *est);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_regimes_estimate.h) */
