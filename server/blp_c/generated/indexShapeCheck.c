/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * indexShapeCheck.c
 *
 * Code generation for function 'indexShapeCheck'
 *
 */

/* Include files */
#include "indexShapeCheck.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtRunTimeErrorInfo l_emlrtRTEI = {
    122,          /* lineNo */
    "errOrWarnIf" /* fName */
};

/* Function Declarations */
static void p_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

static void t_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void p_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "The sizes of the inputs supplied at run time are incompatible with "
          "the variable-size inputs that were specified at code generati"
          "on time. To perform this indexing operation, do not attempt to "
          "index a scalar by a vector at run-time. Alternatively, regenerate"
          " the code and specify variable-size input vectors that have the "
          "same orientation.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void t_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(
      stderr,
      "The orientations of the vectors supplied at run time are incompatible "
      "with the variable-size inputs that were specified at code "
      "generation time. To perform this indexing operation, either force the "
      "run-time input vectors to have the same orientation or reg"
      "enerate the code specifying fixed-sized inputs.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void b_indexShapeCheck(const int matrixSize[2], const int indexSize[2])
{
  bool nonSingletonDimFound;
  nonSingletonDimFound = (matrixSize[0] != 1);
  if (matrixSize[1] != 1) {
    if (nonSingletonDimFound) {
      nonSingletonDimFound = false;
    } else {
      nonSingletonDimFound = true;
    }
  }
  if (nonSingletonDimFound && (indexSize[1] != 1)) {
    nonSingletonDimFound = (matrixSize[0] != 1);
    if (nonSingletonDimFound || ((matrixSize[1] == 1) != (indexSize[1] == 1))) {
      nonSingletonDimFound = true;
    }
    if (nonSingletonDimFound) {
      t_rtErrorWithMessageID(l_emlrtRTEI.fName, l_emlrtRTEI.lineNo);
    }
  }
}

void c_indexShapeCheck(const int matrixSize[2], int indexSize)
{
  bool nonSingletonDimFound;
  nonSingletonDimFound = (matrixSize[0] != 1);
  if (matrixSize[1] != 1) {
    if (nonSingletonDimFound) {
      nonSingletonDimFound = false;
    } else {
      nonSingletonDimFound = true;
    }
  }
  if (nonSingletonDimFound && (indexSize != 1) &&
      (((matrixSize[0] == 1) != (indexSize == 1)) || (matrixSize[1] != 1))) {
    t_rtErrorWithMessageID(l_emlrtRTEI.fName, l_emlrtRTEI.lineNo);
  }
}

void indexShapeCheck(int matrixSize, const int indexSize[2])
{
  if ((matrixSize == 1) && (indexSize[1] != 1)) {
    p_rtErrorWithMessageID(l_emlrtRTEI.fName, l_emlrtRTEI.lineNo);
  }
}

/* End of code generation (indexShapeCheck.c) */
