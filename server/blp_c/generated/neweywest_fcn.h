/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * neweywest_fcn.h
 *
 * Code generation for function 'neweywest_fcn'
 *
 */

#ifndef NEWEYWEST_FCN_H
#define NEWEYWEST_FCN_H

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
void neweywest_fcn(const emxArray_real_T *x, const emxArray_real_T *b,
                   const emxArray_real_T *u, double h, emxArray_real_T *se_nw);

void plus(emxArray_real_T *in1, const emxArray_real_T *in2);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (neweywest_fcn.h) */
