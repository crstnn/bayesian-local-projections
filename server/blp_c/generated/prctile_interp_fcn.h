/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * prctile_interp_fcn.h
 *
 * Code generation for function 'prctile_interp_fcn'
 *
 */

#ifndef PRCTILE_INTERP_FCN_H
#define PRCTILE_INTERP_FCN_H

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
double b_prctile_interp_fcn(const emxArray_real_T *z, double tau, double *dpdz);

int prctile_interp_fcn(const emxArray_real_T *z, const double tau_data[],
                       int tau_size, double p_data[]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (prctile_interp_fcn.h) */
