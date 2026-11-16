/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_estimate.h
 *
 * Code generation for function 'blp_estimate'
 *
 */

#ifndef BLP_ESTIMATE_H
#define BLP_ESTIMATE_H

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
void blp_estimate(const emxArray_real_T *endogenous_variables,
                  const emxArray_real_T *shock, const b_struct_T *opts,
                  c_struct_T *est);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_estimate.h) */
