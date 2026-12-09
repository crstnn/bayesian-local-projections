/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * exp.h
 *
 * Code generation for function 'exp'
 *
 */

#ifndef EXP_H
#define EXP_H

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
void b_exp(emxArray_real_T *x);

void c_exp(emxArray_real_T *x);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (exp.h) */
