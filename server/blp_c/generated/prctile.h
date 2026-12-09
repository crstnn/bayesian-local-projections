/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * prctile.h
 *
 * Code generation for function 'prctile'
 *
 */

#ifndef PRCTILE_H
#define PRCTILE_H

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
double b_prctile(const emxArray_real_T *x);

double prctile(const emxArray_real_T *x, double p);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (prctile.h) */
