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
    24,     /* lineNo */
    "error" /* fName */
};

rtRunTimeErrorInfo f_emlrtRTEI = {
    19,                              /* lineNo */
    "eml_int_forloop_overflow_check" /* fName */
};

rtRunTimeErrorInfo j_emlrtRTEI = {
    13,    /* lineNo */
    "sqrt" /* fName */
};

const char cv[11] = {'d', 'i', 's', 't', 'u', 'r', 'b', 'a', 'n', 'c', 'e'};

bool isInitialized_blp_webtool_entry = false;

/* End of code generation (blp_webtool_entry_data.c) */
