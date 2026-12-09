/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * findHelper.h
 *
 * Code generation for function 'findHelper'
 *
 */

#ifndef FINDHELPER_H
#define FINDHELPER_H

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
void b_findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i);

int c_findHelper(const bool x_data[], int x_size, int i_data[]);

int findHelper(const emxArray_boolean_T *x, int i_data[]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (findHelper.h) */
