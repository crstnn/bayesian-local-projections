/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * lower.h
 *
 * Code generation for function 'lower'
 *
 */

#ifndef LOWER_H
#define LOWER_H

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
void lower(const char x_data[], const int x_size[2], char y_data[],
           int y_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (lower.h) */
