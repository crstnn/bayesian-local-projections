/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * colon.h
 *
 * Code generation for function 'colon'
 *
 */

#ifndef COLON_H
#define COLON_H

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
void eml_float_colon(double a, double b, emxArray_real_T *y);

void eml_integer_colon_dispatcher(int b, emxArray_int32_T *y);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (colon.h) */
