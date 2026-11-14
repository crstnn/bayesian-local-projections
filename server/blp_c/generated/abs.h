/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * abs.h
 *
 * Code generation for function 'abs'
 *
 */

#ifndef ABS_H
#define ABS_H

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
void b_abs(const emxArray_real_T *x, emxArray_real_T *y);

void c_abs(const double x_data[], const int x_size[2], double y_data[],
           int y_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (abs.h) */
