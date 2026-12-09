/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mrdivide_helper.h
 *
 * Code generation for function 'mrdivide_helper'
 *
 */

#ifndef MRDIVIDE_HELPER_H
#define MRDIVIDE_HELPER_H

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
void b_mrdiv(const double A_data[], int A_size, const double B_data[],
             int B_size, double Y_data[], int Y_size[2]);

void mrdiv(double A, const double B_data[], const int B_size[2],
           double Y_data[], int Y_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (mrdivide_helper.h) */
