/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * linspace.h
 *
 * Code generation for function 'linspace'
 *
 */

#ifndef LINSPACE_H
#define LINSPACE_H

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
void b_linspace(double N, emxArray_real_T *y);

void c_linspace(double d1, double d2, double y[400]);

void linspace(double d1, double d2, double N, double y_data[], int y_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (linspace.h) */
