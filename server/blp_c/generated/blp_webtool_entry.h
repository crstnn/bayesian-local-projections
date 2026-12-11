/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry.h
 *
 * Code generation for function 'blp_webtool_entry'
 *
 */

#ifndef BLP_WEBTOOL_ENTRY_H
#define BLP_WEBTOOL_ENTRY_H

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
blp_webtool_entry(const emxArray_real_T *endog, const emxArray_real_T *shock,
                  const emxArray_real_T *bx, const double sign_restr_data[],
                  const int sign_restr_size[1], const double settings[20],
                  const emxArray_real_T *dummies, const double dummy_eq_data[],
                  const int dummy_eq_size[2], emxArray_real_T *R, double S[10]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_webtool_entry.h) */
