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

rtRunTimeErrorInfo d_emlrtRTEI = {
    13,              /* lineNo */
    "toLogicalCheck" /* fName */
};

rtRunTimeErrorInfo h_emlrtRTEI = {
    45,         /* lineNo */
    "infocheck" /* fName */
};

rtRunTimeErrorInfo i_emlrtRTEI = {
    48,         /* lineNo */
    "infocheck" /* fName */
};

rtRunTimeErrorInfo j_emlrtRTEI = {
    58,                  /* lineNo */
    "assertValidSizeArg" /* fName */
};

rtRunTimeErrorInfo k_emlrtRTEI = {
    64,                  /* lineNo */
    "assertValidSizeArg" /* fName */
};

rtRunTimeErrorInfo m_emlrtRTEI = {
    88,                 /* lineNo */
    "reshapeSizeChecks" /* fName */
};

rtRunTimeErrorInfo n_emlrtRTEI = {
    81,                 /* lineNo */
    "reshapeSizeChecks" /* fName */
};

rtRunTimeErrorInfo o_emlrtRTEI = {
    13,    /* lineNo */
    "sqrt" /* fName */
};

rtRunTimeErrorInfo r_emlrtRTEI = {
    86,                 /* lineNo */
    "reshapeSizeChecks" /* fName */
};

rtRunTimeErrorInfo s_emlrtRTEI = {
    15,                    /* lineNo */
    "assertCompatibleDims" /* fName */
};

rtRunTimeErrorInfo cb_emlrtRTEI = {
    16,    /* lineNo */
    "chol" /* fName */
};

const char cv[11] = {'d', 'i', 's', 't', 'u', 'r', 'b', 'a', 'n', 'c', 'e'};

const char cv1[19] = {'L', 'A', 'P', 'A', 'C', 'K', 'E', '_', 'd', 'g',
                      'e', 't', 'r', 'f', '_', 'w', 'o', 'r', 'k'};

const char cv2[11] = {'i', 'n', 'f', 'o', 'r', 'm', 'a', 't', 'i', 'v', 'e'};

const char cv3[10] = {'p', 'e', 'r', 'c', 'e', 'n', 't', 'i', 'l', 'e'};

const char cv4[9] = {'c', 'o', 'l', 'l', 'a', 'p', 's', 'e', 'd'};

bool isInitialized_blp_webtool_entry = false;

/* End of code generation (blp_webtool_entry_data.c) */
