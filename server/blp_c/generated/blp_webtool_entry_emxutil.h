/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_emxutil.h
 *
 * Code generation for function 'blp_webtool_entry_emxutil'
 *
 */

#ifndef BLP_WEBTOOL_ENTRY_EMXUTIL_H
#define BLP_WEBTOOL_ENTRY_EMXUTIL_H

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
extern void emxEnsureCapacity_boolean_T(emxArray_boolean_T *emxArray,
                                        int oldNumel);

extern void emxEnsureCapacity_int32_T(emxArray_int32_T *emxArray, int oldNumel);

extern void emxEnsureCapacity_lapack_int(emxArray_lapack_int *emxArray,
                                         int oldNumel);

extern void emxEnsureCapacity_real_T(emxArray_real_T *emxArray, int oldNumel);

extern void emxFreeStruct_struct_T(b_struct_T *pStruct);

extern void emxFreeStruct_struct_T1(d_struct_T *pStruct);

extern void emxFreeStruct_struct_T2(c_struct_T *pStruct);

extern void emxFreeStruct_struct_T3(f_struct_T *pStruct);

extern void emxFreeStruct_struct_T4(struct_T *pStruct);

extern void emxFree_boolean_T(emxArray_boolean_T **pEmxArray);

extern void emxFree_int32_T(emxArray_int32_T **pEmxArray);

extern void emxFree_lapack_int(emxArray_lapack_int **pEmxArray);

extern void emxFree_real_T(emxArray_real_T **pEmxArray);

extern void emxInitStruct_struct_T(b_struct_T *pStruct);

extern void emxInitStruct_struct_T1(d_struct_T *pStruct);

extern void emxInitStruct_struct_T2(c_struct_T *pStruct);

extern void emxInitStruct_struct_T3(f_struct_T *pStruct);

extern void emxInitStruct_struct_T4(struct_T *pStruct);

extern void emxInit_boolean_T(emxArray_boolean_T **pEmxArray,
                              int numDimensions);

extern void emxInit_int32_T(emxArray_int32_T **pEmxArray, int numDimensions);

extern void emxInit_lapack_int(emxArray_lapack_int **pEmxArray);

extern void emxInit_real_T(emxArray_real_T **pEmxArray, int numDimensions);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_webtool_entry_emxutil.h) */
