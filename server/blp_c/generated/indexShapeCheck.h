/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * indexShapeCheck.h
 *
 * Code generation for function 'indexShapeCheck'
 *
 */

#ifndef INDEXSHAPECHECK_H
#define INDEXSHAPECHECK_H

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
void b_indexShapeCheck(const int matrixSize[2], const int indexSize[2]);

void c_indexShapeCheck(const int matrixSize[2], int indexSize);

void indexShapeCheck(int matrixSize, const int indexSize[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (indexShapeCheck.h) */
