/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_data.c
 *
 * Code generation for function 'blp_webtool_entry_data'
 *
 */

/* Include files */
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Variable Definitions */
unsigned int state[625];

rtRunTimeErrorInfo emlrtRTEI = {
    225,                  /* lineNo */
    "check_non_axis_size" /* fName */
};

rtRunTimeErrorInfo c_emlrtRTEI = {
    19,                              /* lineNo */
    "eml_int_forloop_overflow_check" /* fName */
};

rtRunTimeErrorInfo i_emlrtRTEI = {
    13,    /* lineNo */
    "sqrt" /* fName */
};

rtBoundsCheckInfo emlrtBCI = {
    22,           /* lineNo */
    "fnl_mat",    /* aName */
    "moments_fcn" /* fName */
};

rtBoundsCheckInfo b_emlrtBCI = {
    33,           /* lineNo */
    "tmpm2",      /* aName */
    "moments_fcn" /* fName */
};

rtBoundsCheckInfo c_emlrtBCI = {
    34,           /* lineNo */
    "tmpm2",      /* aName */
    "moments_fcn" /* fName */
};

rtBoundsCheckInfo d_emlrtBCI = {
    22,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

rtBoundsCheckInfo e_emlrtBCI = {
    22,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

rtBoundsCheckInfo f_emlrtBCI = {
    23,                      /* lineNo */
    "tmpm1",                 /* aName */
    "serial_correlation_fcn" /* fName */
};

bool isInitialized_blp_webtool_entry = false;

/* End of code generation (blp_webtool_entry_data.c) */
