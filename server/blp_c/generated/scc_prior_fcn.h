/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * scc_prior_fcn.h
 *
 * Code generation for function 'scc_prior_fcn'
 *
 */

#ifndef SCC_PRIOR_FCN_H
#define SCC_PRIOR_FCN_H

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
void scc_prior_fcn(double h, double scc_lags, double mean_decay,
                   double scc_offset, emxArray_real_T *m, emxArray_real_T *sd);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (scc_prior_fcn.h) */
