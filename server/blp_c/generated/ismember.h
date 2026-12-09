/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ismember.h
 *
 * Code generation for function 'ismember'
 *
 */

#ifndef ISMEMBER_H
#define ISMEMBER_H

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
bool b_isMember(double a);

void c_isMember(const emxArray_real_T *a, emxArray_boolean_T *tf);

int isMember(const double a_data[], int a_size, bool tf_data[]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ismember.h) */
