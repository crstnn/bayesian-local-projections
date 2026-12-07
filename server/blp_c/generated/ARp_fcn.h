/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ARp_fcn.h
 *
 * Code generation for function 'ARp_fcn'
 *
 */

#ifndef ARP_FCN_H
#define ARP_FCN_H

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
void ARp_fcn(const emxArray_real_T *endogenous_variables, double p,
             emxArray_real_T *sige2, emxArray_real_T *resids);

void b_ARp_fcn(const emxArray_real_T *endogenous_variables,
               emxArray_real_T *dummies_all, bool dummy_eq_data[],
               int dummy_eq_size[2], double ld, emxArray_real_T *sige2,
               emxArray_real_T *resids);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ARp_fcn.h) */
