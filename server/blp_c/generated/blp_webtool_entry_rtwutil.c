/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_rtwutil.c
 *
 * Code generation for function 'blp_webtool_entry_rtwutil'
 *
 */

/* Include files */
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Function Definitions */
void b_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Generated code expects a variable-size matrix but receives a "
          "variable-length vector. Specify the operating dimension explicitly "
          "or specify a variable-length vector at code generation time.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void c_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Detected a run-time error from a call to the function ASSERT or "
          "ERROR, but unable to report the details in standalone code. To s"
          "ee the error message, generate and execute a MEX function.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void d_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "NaN values cannot be converted to logicals.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void eb_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Assertion failed.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void emlrtDimSizeImpxCheckR2021b(const int aDim1, const int aDim2,
                                 const rtEqualityCheckInfo *aInfo)
{
  fprintf(stderr,
          "Size mismatch error on dimension %d: expected %d or a singleton, "
          "but actual size is %d.",
          aInfo->nDims, aDim1, aDim2);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

void g_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Matrix dimensions must agree.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void h_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Out of memory.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void i_rtErrorWithMessageID(const char *r, const int i, const char *aFcnName,
                            int aLineNum)
{
  fprintf(stderr,
          "The LAPACK call to \'%.*s\' failed with info %d. Please contact "
          "MathWorks Technical Support if you can reproduce this error.",
          19, r, i);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void j_rtErrorWithMessageID(const char *r, const int i, const char *aFcnName,
                            int aLineNum)
{
  fprintf(stderr,
          "The LAPACK call to \'%.*s\' failed with info %d. Please contact "
          "MathWorks Technical Support if you can reproduce this error.",
          14, r, i);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void k_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Matrix must be square.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void n_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Maximum variable size allowed by the program is exceeded.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void o_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Size argument must be an integer in the range: %d to %d.",
          MIN_int32_T, MAX_int32_T);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void q_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "To RESHAPE the number of elements must not change.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void r_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "To RESHAPE the number of elements must not change, and if the input "
          "is empty, the maximum dimension length cannot be increased u"
          "nless the output size is fixed.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void rtAddSizeString(char *aBuf, const int aDim)
{
  char dimStr[1024];
  snprintf(&dimStr[0], 1024U, "[%d]", aDim);
  if (strlen(&aBuf[0]) + strlen(&dimStr[0]) < 1024) {
    strcat(aBuf, dimStr);
  }
}

void rtDimSizeGeqError(const int aDim2, const rtEqualityCheckInfo *aInfo)
{
  fprintf(stderr,
          "Size overflow error on dimension %d: upper bound is %d, but actual "
          "size is %d.",
          aInfo->nDims, 2, aDim2);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

void rtDynamicBoundsError(int aIndexValue, int aLoBound, int aHiBound,
                          const rtBoundsCheckInfo *aInfo)
{
  if (aLoBound == 0) {
    aIndexValue++;
    aHiBound++;
  }
  if (rtIsNullOrEmptyString(aInfo->aName)) {
    fprintf(stderr,
            "Index exceeds array dimensions. Index value %d exceeds valid "
            "range [%d-%d].",
            aIndexValue, 1, aHiBound);
    fprintf(stderr, "\n");
    rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
    fflush(stderr);
    abort();
  } else {
    fprintf(stderr,
            "Index exceeds array dimensions. Index value %d exceeds valid "
            "range [%d-%d] for array \'%s\'.",
            aIndexValue, 1, aHiBound, aInfo->aName);
    fprintf(stderr, "\n");
    rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
    fflush(stderr);
    abort();
  }
}

void rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Dimensions of arrays being concatenated are not consistent.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void rtGenSizeString(const int aNDims, const int *aDims, char *aBuf)
{
  int i;
  aBuf[0] = '\x00';
  for (i = 0; i < aNDims; i++) {
    rtAddSizeString(aBuf, aDims[i]);
  }
}

void rtIntegerError(const double aInteger, const rtDoubleCheckInfo *aInfo)
{
  fprintf(
      stderr,
      "Expected a value representable in the C type \'int\'. Found %g instead.",
      aInteger);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

bool rtIsNullOrEmptyString(const char *aString)
{
  return (aString == NULL) || (*aString == '\x00');
}

void rtNonNegativeError(const double aPositive, const rtDoubleCheckInfo *aInfo)
{
  fprintf(stderr,
          "Value %g is not greater than or equal to zero.\nExiting to prevent "
          "memory corruption.",
          aPositive);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

void rtReportErrorLocation(const char *aFcnName, int aLineNo)
{
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNo);
  fprintf(stderr, "\n");
}

void rtSizeEq1DError(const int aDim1, const int aDim2,
                     const rtEqualityCheckInfo *aInfo)
{
  fprintf(stderr, "Sizes mismatch: %d ~= %d.", aDim1, aDim2);
  fprintf(stderr, "\n");
  rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
  fflush(stderr);
  abort();
}

void rtSizeEqNDCheck(const int *aDims1, const int *aDims2,
                     const rtEqualityCheckInfo *aInfo)
{
  int i;
  char dims1Str[1024];
  char dims2Str[1024];
  for (i = 0; i < aInfo->nDims; i++) {
    if (aDims1[i] != aDims2[i]) {
      rtGenSizeString(aInfo->nDims, aDims1, dims1Str);
      rtGenSizeString(aInfo->nDims, aDims2, dims2Str);
      fprintf(stderr, "Sizes mismatch: %s ~= %s.", dims1Str, dims2Str);
      fprintf(stderr, "\n");
      rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
      fflush(stderr);
      abort();
    }
  }
}

void rtSubAssignSizeCheck(const int *aDims1, const int aNDims1,
                          const int *aDims2, const int aNDims2,
                          const rtEqualityCheckInfo *aInfo)
{
  int i;
  int j;
  char dims1Str[1024];
  char dims2Str[1024];
  i = 0;
  j = 0;
  while ((i < aNDims1) && (j < aNDims2)) {
    while ((i < aNDims1) && (aDims1[i] == 1)) {
      i++;
    }
    while ((j < aNDims2) && (aDims2[j] == 1)) {
      j++;
    }
    if (((i < aNDims1) || (j < aNDims2)) &&
        ((i == aNDims1) || ((j == aNDims2) || ((aDims1[i] != -1) &&
                                               ((aDims2[j] != -1) &&
                                                (aDims1[i] != aDims2[j])))))) {
      rtGenSizeString(aNDims1, aDims1, dims1Str);
      rtGenSizeString(aNDims1, aDims2, dims2Str);
      fprintf(stderr, "Subscripted assignment dimension mismatch: %s ~= %s.",
              dims1Str, dims2Str);
      fprintf(stderr, "\n");
      rtReportErrorLocation(aInfo->fName, aInfo->lineNo);
      fflush(stderr);
      abort();
    }
    i++;
    j++;
  }
}

double rt_powd_snf(double u0, double u1)
{
  double y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = rtNaN;
  } else {
    double d;
    y = fabs(u0);
    d = fabs(u1);
    if (rtIsInf(u1)) {
      if (y == 1.0) {
        y = 1.0;
      } else if (y > 1.0) {
        if (u1 > 0.0) {
          y = rtInf;
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = rtInf;
      }
    } else if (d == 0.0) {
      y = 1.0;
    } else if (d == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = rtNaN;
    } else {
      y = pow(u0, u1);
    }
  }
  return y;
}

double rt_roundd_snf(double u)
{
  double y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }
  return y;
}

void v_rtErrorWithMessageID(const char *r, const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "Domain error. To compute complex results from real x, use "
          "\'%.*s(complex(x))\'.",
          4, r);
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void w_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "If the input is a variable-size array, it cannot be 0-by-0 "
                  "at run time.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void x_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Size vector elements should be nonnegative.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

/* End of code generation (blp_webtool_entry_rtwutil.c) */
