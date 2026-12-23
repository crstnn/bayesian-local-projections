/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * GEN_BETA.h
 *
 * Code generation for function 'GEN_BETA'
 *
 */

#ifndef GEN_BETA_H
#define GEN_BETA_H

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
void GEN_BETA(const emxArray_real_T *y, const emxArray_real_T *x, double sig2g,
              const emxArray_real_T *b0_m, const emxArray_real_T *b0_v,
              double i, double h, double k, double n_x, double sign_lag,
              bool prior_only, const emxArray_real_T *fus,
              const double sign_restr_data[], const int sign_restr_size[2],
              emxArray_real_T *beta_draw);

void GEN_BETA_init(void);

void b_GEN_BETA(const emxArray_real_T *y, const emxArray_real_T *x,
                double sig2g, const emxArray_real_T *b0_m,
                const emxArray_real_T *b0_v, double i, double h, double k,
                const double norm_sign_data[], int norm_sign_size,
                double sign_lag, bool prior_only,
                const double sign_restr_data[], const int sign_restr_size[2],
                emxArray_real_T *beta_draw);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (GEN_BETA.h) */
