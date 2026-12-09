/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * repmat.h
 *
 * Code generation for function 'repmat'
 *
 */

#ifndef REPMAT_H
#define REPMAT_H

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
void b_repmat(double varargin_1, double varargin_2, emxArray_cell_wrap_0 *b);

void c_repmat(double varargin_1, double varargin_2, emxArray_cell_wrap_21 *b);

void repmat(const emxArray_real_T *a, double varargin_2, emxArray_real_T *b);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (repmat.h) */
