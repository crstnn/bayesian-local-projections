/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BLP_gibbs_regimes_core.h
 *
 * Code generation for function 'BLP_gibbs_regimes_core'
 *
 */

#ifndef BLP_GIBBS_REGIMES_CORE_H
#define BLP_GIBBS_REGIMES_CORE_H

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
void BLP_gibbs_regimes_core(const emxArray_real_T *endogenous_variables,
                            const emxArray_real_T *shock_series,
                            const emxArray_real_T *regime_indicator,
                            const c_struct_T *opts, b_struct_T *out);

void binary_expand_op_44(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (BLP_gibbs_regimes_core.h) */
