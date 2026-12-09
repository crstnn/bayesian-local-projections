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
                           const i_struct_T *opts, struct_T *out);

void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2);

void binary_expand_op_10(emxArray_real_T *in1, const emxArray_real_T *in2,
                         int in3, int in4, int in5, int in6);

int binary_expand_op_11(double in1_data[], const double in2_data[],
                        const int in2_size[2], const emxArray_real_T *in3,
                        int in4);

void binary_expand_op_6(emxArray_real_T *in1, const emxArray_boolean_T *in2);

void binary_expand_op_9(emxArray_real_T *in1, const emxArray_real_T *in2,
                        int in3, int in4, int in5, int in6, int in7);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (BLP_gibbs_linear_core.h) */
