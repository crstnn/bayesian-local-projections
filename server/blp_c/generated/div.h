/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.h
 *
 * Code generation for function 'div'
 *
 */

#ifndef DIV_H
#define DIV_H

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
void binary_expand_op_31(d_struct_T *in1, const double in2_data[],
                         const int *in2_size, const double in3_data[],
                         const int *in3_size);

void binary_expand_op_32(d_struct_T *in1, const b_struct_T *in2,
                         const double in3_data[], const int *in3_size);

void binary_expand_op_33(d_struct_T *in1, const double in2_data[],
                         const int *in2_size, const double in3_data[],
                         const int *in3_size);

void binary_expand_op_34(d_struct_T *in1, const b_struct_T *in2,
                         const double in3_data[], const int *in3_size);

void rdivide(emxArray_real_T *in1, const emxArray_real_T *in2);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (div.h) */
