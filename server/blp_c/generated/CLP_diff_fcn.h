/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * CLP_diff_fcn.h
 *
 * Code generation for function 'CLP_diff_fcn'
 *
 */

#ifndef CLP_DIFF_FCN_H
#define CLP_DIFF_FCN_H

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
void CLP_diff_fcn(const emxArray_real_T *endogenous_variables,
                  const emxArray_real_T *block_exogenous_controls,
                  const emxArray_real_T *shock_series, double l,
                  const emxArray_real_T *dummies1,
                  const emxArray_real_T *dummies2,
                  const double norm_sign_data[], int norm_sign_size, double iv,
                  double h_max, double p, double ld, double leads, double ps,
                  double trend, emxArray_real_T *irf_diff_store,
                  emxArray_real_T *se_store, emxArray_real_T *prmtr_point_store,
                  emxArray_real_T *b1);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (CLP_diff_fcn.h) */
