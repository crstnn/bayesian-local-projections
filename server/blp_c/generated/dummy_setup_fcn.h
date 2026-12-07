/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * dummy_setup_fcn.h
 *
 * Code generation for function 'dummy_setup_fcn'
 *
 */

#ifndef DUMMY_SETUP_FCN_H
#define DUMMY_SETUP_FCN_H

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
void dummy_setup_fcn(const emxArray_real_T *dummies,
                     const double dummy_equations_data[],
                     const int dummy_equations_size[2],
                     const emxArray_real_T *dummies1,
                     const emxArray_real_T *dummies2, double T, double N,
                     emxArray_real_T *dummies_all, bool dummy_eq_data[],
                     int dummy_eq_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (dummy_setup_fcn.h) */
