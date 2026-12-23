/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_regimes_entry.h
 *
 * Code generation for function 'blp_regimes_entry'
 *
 */

#ifndef BLP_REGIMES_ENTRY_H
#define BLP_REGIMES_ENTRY_H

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
extern void
blp_regimes_entry(const emxArray_real_T *endog, const emxArray_real_T *shock,
                  const emxArray_real_T *tv, const emxArray_real_T *bx,
                  const double sign_restr_data[], const int sign_restr_size[1],
                  const double settings[24], const emxArray_real_T *dummies,
                  const double dummy_eq_data[], const int dummy_eq_size[2],
                  emxArray_real_T *R, emxArray_real_T *W, double G_data[],
                  int G_size[2], double S[18]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_regimes_entry.h) */
