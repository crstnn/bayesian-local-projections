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
#include "lapacke.h"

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

#ifndef struct_emxArray_real_T_5x12
#define struct_emxArray_real_T_5x12
struct emxArray_real_T_5x12 {
  double data[60];
  int size[2];
};
#endif /* struct_emxArray_real_T_5x12 */
#ifndef typedef_emxArray_real_T_5x12
#define typedef_emxArray_real_T_5x12
typedef struct emxArray_real_T_5x12 emxArray_real_T_5x12;
#endif /* typedef_emxArray_real_T_5x12 */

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
  double sc_orders[3];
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

#ifndef struct_emxArray_lapack_int
#define struct_emxArray_lapack_int
struct emxArray_lapack_int {
  lapack_int *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_lapack_int */
#ifndef typedef_emxArray_lapack_int
#define typedef_emxArray_lapack_int
typedef struct emxArray_lapack_int emxArray_lapack_int;
#endif /* typedef_emxArray_lapack_int */

#ifndef typedef_b_struct_T
#define typedef_b_struct_T
typedef struct {
  double p;
  double h_max;
  bool monthly;
  double proxy_first;
  double trend;
  double ld;
  double ps;
  double leads;
  bool sign_asymmetry;
  double normalize;
  double iv;
  double smoothing;
  double impact_prior;
  double prior_iv;
  bool prior_only;
  double seed;
  double N0;
  double MM;
  double print_every;
  double scc_lags;
  double lambda_smooth;
  double peak;
  emxArray_real_T *dummies;
  emxArray_real_T_5x12 dummy_equations;
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T_5 sign_restrictions;
  double sign_lag;
} b_struct_T;
#endif /* typedef_b_struct_T */

#ifndef typedef_c_struct_T
#define typedef_c_struct_T
typedef struct {
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T *dummies;
  emxArray_real_T_5x12 dummy_equations;
  emxArray_real_T *dummies1;
  emxArray_real_T *dummies2;
  bool sign_asymmetry;
  double proxy_first;
  double iv;
  double p;
  double h_max;
  double normalize;
  double c_level;
  double ld;
  double ps;
  double trend;
  bool prior_only;
  double leads;
  double scc_lags;
  double mean_decay;
  double scc_offset;
  double smoothing;
  double lambda_smooth;
  double gamma_lr;
  double peak;
  double base;
  double prior_iv;
  double impact_prior;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double N0;
  double MM;
  double seed;
  double print_every;
  char scc_origin[4];
  char scc_control[11];
} c_struct_T;
#endif /* typedef_c_struct_T */

#ifndef typedef_d_struct_T
#define typedef_d_struct_T
typedef struct {
  emxArray_real_T *irfs;
  emxArray_real_T *ses;
  emxArray_real_T *irfs_lower;
  emxArray_real_T *irfs_upper;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_ses;
  emxArray_real_T *Bayes_irfs_median;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *posterior_moments;
  double avg_corrhmm;
  double avg_corrmm;
  double avg_corr2mm;
  emxArray_real_T *sc_pe;
  emxArray_real_T *sc_sd;
  emxArray_real_T *sc_lower;
  emxArray_real_T *sc_upper;
  emxArray_real_T *sc2_pe;
  emxArray_real_T *sc2_lower;
  emxArray_real_T *sc2_upper;
  emxArray_real_T *sc5_pe;
  emxArray_real_T *sc5_sd;
  emxArray_real_T *sc5_lower;
  emxArray_real_T *sc5_upper;
  emxArray_real_T *Bayes_irfs_compare;
  emxArray_real_T *Bayes_ses_compare;
  emxArray_real_T *Bayes_irfs_lower_compare;
  emxArray_real_T *Bayes_irfs_upper_compare;
  emxArray_real_T *irfmm;
  emxArray_real_T *irfdiffmm;
  double k;
  double l;
  emxArray_real_T_2 norm_sign;
  double sc_orders[3];
  c_struct_T opts;
} d_struct_T;
#endif /* typedef_d_struct_T */

#ifndef typedef_rtDoubleCheckInfo
#define typedef_rtDoubleCheckInfo
typedef struct {
  int lineNo;
  const char *fName;
} rtDoubleCheckInfo;
#endif /* typedef_rtDoubleCheckInfo */

#ifndef typedef_rtRunTimeErrorInfo
#define typedef_rtRunTimeErrorInfo
typedef struct {
  int lineNo;
  const char *fName;
} rtRunTimeErrorInfo;
#endif /* typedef_rtRunTimeErrorInfo */

#ifndef typedef_rtEqualityCheckInfo
#define typedef_rtEqualityCheckInfo
typedef struct {
  int nDims;
  int lineNo;
  const char *fName;
} rtEqualityCheckInfo;
#endif /* typedef_rtEqualityCheckInfo */

#ifndef typedef_rtBoundsCheckInfo
#define typedef_rtBoundsCheckInfo
typedef struct {
  int lineNo;
  const char *aName;
  const char *fName;
} rtBoundsCheckInfo;
#endif /* typedef_rtBoundsCheckInfo */

#ifndef typedef_f_struct_T
#define typedef_f_struct_T
typedef struct {
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T *dummies;
  emxArray_real_T_5x12 dummy_equations;
  emxArray_real_T *dummies1;
  emxArray_real_T *dummies2;
  bool sign_asymmetry;
  bool monthly;
  double proxy_first;
  double iv;
  double p;
  double h_max;
  double normalize;
  double c_level;
  double ld;
  double ps;
  double trend;
  bool prior_only;
  double leads;
  double scc_lags;
  double mean_decay;
  double scc_offset;
  double smoothing;
  double lambda_smooth;
  double gamma_lr;
  double peak;
  double base;
  double prior_iv;
  double impact_prior;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double N0;
  double MM;
  double seed;
  double print_every;
  char scc_control[11];
  emxArray_real_T_2 norm_sign;
  double l;
} f_struct_T;
#endif /* typedef_f_struct_T */

#endif
/* End of code generation (blp_webtool_entry_types.h) */
