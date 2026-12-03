/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * serial_correlation_pair_fcn.h
 *
 * Code generation for function 'serial_correlation_pair_fcn'
 *
 */

#ifndef SERIAL_CORRELATION_PAIR_FCN_H
#define SERIAL_CORRELATION_PAIR_FCN_H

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
void serial_correlation_pair_fcn(const emxArray_real_T *tmpm1,
                                 const double orders[3], double corr_out[3]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (serial_correlation_pair_fcn.h) */
