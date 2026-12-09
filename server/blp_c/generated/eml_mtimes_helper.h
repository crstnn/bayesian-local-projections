/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * eml_mtimes_helper.h
 *
 * Code generation for function 'eml_mtimes_helper'
 *
 */

#ifndef EML_MTIMES_HELPER_H
#define EML_MTIMES_HELPER_H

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
void b_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB);

void c_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB);

void d_dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                           int innerDimA, int innerDimB);

void dynamic_size_checks(const emxArray_real_T *a, const emxArray_real_T *b,
                         int innerDimA, int innerDimB);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (eml_mtimes_helper.h) */
