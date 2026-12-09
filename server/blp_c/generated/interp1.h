/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * interp1.h
 *
 * Code generation for function 'interp1'
 *
 */

#ifndef INTERP1_H
#define INTERP1_H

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
int interp1(const emxArray_real_T *varargin_1,
            const emxArray_real_T *varargin_2, const double varargin_3_data[],
            int varargin_3_size, double Vq_data[]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (interp1.h) */
