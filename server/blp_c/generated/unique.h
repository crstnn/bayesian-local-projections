/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * unique.h
 *
 * Code generation for function 'unique'
 *
 */

#ifndef UNIQUE_H
#define UNIQUE_H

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
void b_unique_vector(const emxArray_real_T *a, emxArray_real_T *b,
                     emxArray_int32_T *ndx, emxArray_int32_T *pos);

int unique_vector(const double a_data[], int a_size, double b_data[],
                  int ndx_data[], int *ndx_size);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (unique.h) */
