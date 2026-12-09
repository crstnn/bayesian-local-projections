/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * moments_fcn.h
 *
 * Code generation for function 'moments_fcn'
 *
 */

#ifndef MOMENTS_FCN_H
#define MOMENTS_FCN_H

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
void b_moments_fcn(const emxArray_real_T *fnl_mat, emxArray_real_T *sort_out);

void c_moments_fcn(const emxArray_real_T *fnl_mat, emxArray_real_T *sort_out);

void moments_fcn(const emxArray_real_T *fnl_mat, double c_level,
                 emxArray_real_T *sort_out);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (moments_fcn.h) */
