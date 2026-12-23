/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_rtwutil.h
 *
 * Code generation for function 'blp_webtool_entry_rtwutil'
 *
 */

#ifndef BLP_WEBTOOL_ENTRY_RTWUTIL_H
#define BLP_WEBTOOL_ENTRY_RTWUTIL_H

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
extern void b_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void c_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void d_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void eb_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void emlrtDimSizeImpxCheckR2021b(const int aDim1, const int aDim2,
                                        const rtEqualityCheckInfo *aInfo);

extern void g_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void h_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void i_rtErrorWithMessageID(const char *r, const int i,
                                   const char *aFcnName, int aLineNum);

extern void j_rtErrorWithMessageID(const char *r, const int i,
                                   const char *aFcnName, int aLineNum);

extern void k_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void n_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void o_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void q_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void r_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void rtAddSizeString(char *aBuf, const int aDim);

extern void rtDimSizeGeqError(const int aDim2,
                              const rtEqualityCheckInfo *aInfo);

extern void rtDynamicBoundsError(int aIndexValue, int aLoBound, int aHiBound,
                                 const rtBoundsCheckInfo *aInfo);

extern void rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void rtGenSizeString(const int aNDims, const int *aDims, char *aBuf);

extern void rtIntegerError(const double aInteger,
                           const rtDoubleCheckInfo *aInfo);

extern bool rtIsNullOrEmptyString(const char *aString);

extern void rtNonNegativeError(const double aPositive,
                               const rtDoubleCheckInfo *aInfo);

extern void rtReportErrorLocation(const char *aFcnName, int aLineNo);

extern void rtSizeEq1DError(const int aDim1, const int aDim2,
                            const rtEqualityCheckInfo *aInfo);

extern void rtSizeEqNDCheck(const int *aDims1, const int *aDims2,
                            const rtEqualityCheckInfo *aInfo);

extern void rtSubAssignSizeCheck(const int *aDims1, const int aNDims1,
                                 const int *aDims2, const int aNDims2,
                                 const rtEqualityCheckInfo *aInfo);

extern double rt_powd_snf(double u0, double u1);

extern double rt_roundd_snf(double u);

extern void v_rtErrorWithMessageID(const char *r, const char *aFcnName,
                                   int aLineNum);

extern void w_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

extern void x_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (blp_webtool_entry_rtwutil.h) */
