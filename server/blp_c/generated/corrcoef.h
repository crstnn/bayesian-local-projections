/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * corrcoef.h
 *
 * Code generation for function 'corrcoef'
 *
 */

#ifndef CORRCOEF_H
#define CORRCOEF_H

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
void corrcoef(const emxArray_real_T *x, double r_data[], int r_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (corrcoef.h) */
