/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sub2ind.h
 *
 * Code generation for function 'sub2ind'
 *
 */

#ifndef SUB2IND_H
#define SUB2IND_H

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
void sub2ind(const int siz[2], const emxArray_real_T *varargin_1,
             const emxArray_real_T *varargin_2, emxArray_int32_T *idx);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (sub2ind.h) */
