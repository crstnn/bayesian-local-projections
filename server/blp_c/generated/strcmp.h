/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * strcmp.h
 *
 * Code generation for function 'strcmp'
 *
 */

#ifndef STRCMP_H
#define STRCMP_H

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
void b_strcmp(bool b_bool[2]);

bool c_strcmp(const char a[4]);

void d_strcmp(const char a[11], bool b_bool[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (strcmp.h) */
