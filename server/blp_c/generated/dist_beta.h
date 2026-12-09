/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * dist_beta.h
 *
 * Code generation for function 'dist_beta'
 *
 */

#ifndef DIST_BETA_H
#define DIST_BETA_H

/* Include files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

/* Custom Header Code */
#include "blp_progress.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
int dist_beta(const double x_data[], int x_size, double a0, double b0,
              double val_data[]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (dist_beta.h) */
