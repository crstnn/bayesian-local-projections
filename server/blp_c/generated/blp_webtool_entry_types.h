/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_types.h
 *
 * Code generation for function 'blp_webtool_entry'
 *
 */

#ifndef BLP_WEBTOOL_ENTRY_TYPES_H
#define BLP_WEBTOOL_ENTRY_TYPES_H

/* Include files */
#include "rtwtypes.h"

/* Custom Header Code */
#include "blp_progress.h"
/* Type Definitions */
#ifndef struct_emxArray_real_T
#define struct_emxArray_real_T
struct emxArray_real_T {
  double *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_real_T */
#ifndef typedef_emxArray_real_T
#define typedef_emxArray_real_T
typedef struct emxArray_real_T emxArray_real_T;
#endif /* typedef_emxArray_real_T */

#ifndef struct_emxArray_real_T_5
#define struct_emxArray_real_T_5
struct emxArray_real_T_5 {
  double data[5];
  int size[1];
};
#endif /* struct_emxArray_real_T_5 */
#ifndef typedef_emxArray_real_T_5
#define typedef_emxArray_real_T_5
typedef struct emxArray_real_T_5 emxArray_real_T_5;
#endif /* typedef_emxArray_real_T_5 */

#ifndef struct_emxArray_real_T_2
#define struct_emxArray_real_T_2
struct emxArray_real_T_2 {
  double data[2];
  int size[1];
};
#endif /* struct_emxArray_real_T_2 */
#ifndef typedef_emxArray_real_T_2
#define typedef_emxArray_real_T_2
typedef struct emxArray_real_T_2 emxArray_real_T_2;
#endif /* typedef_emxArray_real_T_2 */

#ifndef struct_emxArray_boolean_T
#define struct_emxArray_boolean_T
struct emxArray_boolean_T {
  bool *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_boolean_T */
#ifndef typedef_emxArray_boolean_T
#define typedef_emxArray_boolean_T
typedef struct emxArray_boolean_T emxArray_boolean_T;
#endif /* typedef_emxArray_boolean_T */

#ifndef typedef_struct_T
#define typedef_struct_T
typedef struct {
  emxArray_real_T *irfmm;
  emxArray_real_T *irfdiffmm;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_irfs_median;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *corrmm;
  emxArray_real_T *corr5mm;
  emxArray_real_T *corr2mm;
  emxArray_real_T *corrhmm;
  emxArray_real_T *thetamm;
} struct_T;
#endif /* typedef_struct_T */

#ifndef struct_emxArray_int32_T
#define struct_emxArray_int32_T
struct emxArray_int32_T {
  int *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_int32_T */
#ifndef typedef_emxArray_int32_T
#define typedef_emxArray_int32_T
typedef struct emxArray_int32_T emxArray_int32_T;
#endif /* typedef_emxArray_int32_T */

#ifndef typedef_b_struct_T
#define typedef_b_struct_T
typedef struct {
  emxArray_real_T_2 norm_sign;
  double l;
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T *dummies1;
  emxArray_real_T *dummies2;
  double p;
  double h_max;
  double iv;
  double c_level;
  double ld;
  double ps;
  double trend;
  char scc_origin[4];
  double leads;
  double smoothing;
  double gamma_lr;
  double peak;
  double base;
  double prior_iv;
  double proxy_first;
  double impact_prior;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  bool prior_only;
  double N0;
  double MM;
  double print_every;
} b_struct_T;
#endif /* typedef_b_struct_T */

#ifndef typedef_rtRunTimeErrorInfo
#define typedef_rtRunTimeErrorInfo
typedef struct {
  int lineNo;
  const char *fName;
} rtRunTimeErrorInfo;
#endif /* typedef_rtRunTimeErrorInfo */

#ifndef typedef_rtBoundsCheckInfo
#define typedef_rtBoundsCheckInfo
typedef struct {
  int lineNo;
  const char *aName;
  const char *fName;
} rtBoundsCheckInfo;
#endif /* typedef_rtBoundsCheckInfo */

#ifndef typedef_rtEqualityCheckInfo
#define typedef_rtEqualityCheckInfo
typedef struct {
  int nDims;
  int lineNo;
  const char *fName;
} rtEqualityCheckInfo;
#endif /* typedef_rtEqualityCheckInfo */

#ifndef typedef_rtDoubleCheckInfo
#define typedef_rtDoubleCheckInfo
typedef struct {
  int lineNo;
  const char *fName;
} rtDoubleCheckInfo;
#endif /* typedef_rtDoubleCheckInfo */

#endif
/* End of code generation (blp_webtool_entry_types.h) */
