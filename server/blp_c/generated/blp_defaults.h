/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_defaults.h
 *
 * Code generation for function 'blp_defaults'
 *
 */

#ifndef BLP_DEFAULTS_H
#define BLP_DEFAULTS_H

/* Include files */
#include "blp_webtool_entry_internal_types.h"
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
void b_blp_defaults(const e_struct_T *opts, double T, const h_struct_T internal,
                    i_struct_T *o);

void blp_defaults(const e_struct_T *opts, double T, f_struct_T *o);

void c_blp_defaults(const i_struct_T *opts, f_struct_T *o);

void d_blp_defaults(const j_struct_T *opts, double T, k_struct_T *o);

void e_blp_defaults(const j_struct_T *opts, double T, c_struct_T *o);

void f_blp_defaults(const c_struct_T *opts, k_struct_T *o);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_defaults.h) */
