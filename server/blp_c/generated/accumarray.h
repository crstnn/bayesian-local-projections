/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * accumarray.h
 *
 * Code generation for function 'accumarray'
 *
 */

#ifndef ACCUMARRAY_H
#define ACCUMARRAY_H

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
void accumarray(const emxArray_real_T *subs, const emxArray_real_T *val,
                emxArray_real_T *A);

void b_accumarray(const emxArray_real_T *subs, emxArray_real_T *A);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (accumarray.h) */
