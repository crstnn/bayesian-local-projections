/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * GEN_SIG.h
 *
 * Code generation for function 'GEN_SIG'
 *
 */

#ifndef GEN_SIG_H
#define GEN_SIG_H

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
double GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
               const emxArray_real_T *betagl, double d0, bool prior_only);

double b_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0, bool prior_only);

double c_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0);

double d_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (GEN_SIG.h) */
