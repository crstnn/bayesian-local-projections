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

#ifndef struct_emxArray_real_T_1x1
#define struct_emxArray_real_T_1x1
struct emxArray_real_T_1x1 {
  double data[1];
  int size[2];
};
#endif /* struct_emxArray_real_T_1x1 */
#ifndef typedef_emxArray_real_T_1x1
#define typedef_emxArray_real_T_1x1
typedef struct emxArray_real_T_1x1 emxArray_real_T_1x1;
#endif /* typedef_emxArray_real_T_1x1 */

#ifndef struct_emxArray_char_T_1x11
#define struct_emxArray_char_T_1x11
struct emxArray_char_T_1x11 {
  char data[11];
  int size[2];
};
#endif /* struct_emxArray_char_T_1x11 */
#ifndef typedef_emxArray_char_T_1x11
#define typedef_emxArray_char_T_1x11
typedef struct emxArray_char_T_1x11 emxArray_char_T_1x11;
#endif /* typedef_emxArray_char_T_1x11 */

#ifndef struct_emxArray_real_T_2000
#define struct_emxArray_real_T_2000
struct emxArray_real_T_2000 {
  double data[2000];
  int size[1];
};
#endif /* struct_emxArray_real_T_2000 */
#ifndef typedef_emxArray_real_T_2000
#define typedef_emxArray_real_T_2000
typedef struct emxArray_real_T_2000 emxArray_real_T_2000;
#endif /* typedef_emxArray_real_T_2000 */

#ifndef struct_emxArray_real_T_400
#define struct_emxArray_real_T_400
struct emxArray_real_T_400 {
  double data[400];
  int size[1];
};
#endif /* struct_emxArray_real_T_400 */
#ifndef typedef_emxArray_real_T_400
#define typedef_emxArray_real_T_400
typedef struct emxArray_real_T_400 emxArray_real_T_400;
#endif /* typedef_emxArray_real_T_400 */

#ifndef struct_emxArray_real_T_2000x1
#define struct_emxArray_real_T_2000x1
struct emxArray_real_T_2000x1 {
  double data[2000];
  int size[2];
};
#endif /* struct_emxArray_real_T_2000x1 */
#ifndef typedef_emxArray_real_T_2000x1
#define typedef_emxArray_real_T_2000x1
typedef struct emxArray_real_T_2000x1 emxArray_real_T_2000x1;
#endif /* typedef_emxArray_real_T_2000x1 */

#ifndef struct_emxArray_real_T_1
#define struct_emxArray_real_T_1
struct emxArray_real_T_1 {
  double data[1];
  int size[1];
};
#endif /* struct_emxArray_real_T_1 */
#ifndef typedef_emxArray_real_T_1
#define typedef_emxArray_real_T_1
typedef struct emxArray_real_T_1 emxArray_real_T_1;
#endif /* typedef_emxArray_real_T_1 */

#ifndef typedef_b_struct_T
#define typedef_b_struct_T
typedef struct {
  emxArray_real_T *irfmm;
  emxArray_real_T *irfdiffmm;
  double sc_orders[3];
  emxArray_real_T *corrmm;
  emxArray_real_T *corr5mm;
  emxArray_real_T *corr2mm;
  emxArray_real_T *corrhmm;
  emxArray_real_T *thresholdmm;
  emxArray_real_T *thresholdmm_all;
  double accept;
  emxArray_real_T_2000 threshold_grid;
  emxArray_real_T_2000 threshold_grid_prob;
  emxArray_real_T_2000 threshold_grid_width;
  emxArray_real_T_2000 threshold_grid_p;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_irfs_median;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_upper;
} b_struct_T;
#endif /* typedef_b_struct_T */

#ifndef typedef_cell_wrap_0
#define typedef_cell_wrap_0
typedef struct {
  emxArray_real_T *f1;
} cell_wrap_0;
#endif /* typedef_cell_wrap_0 */

#ifndef typedef_emxArray_cell_wrap_0
#define typedef_emxArray_cell_wrap_0
typedef struct {
  cell_wrap_0 *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
} emxArray_cell_wrap_0;
#endif /* typedef_emxArray_cell_wrap_0 */

#ifndef typedef_cell_wrap_21
#define typedef_cell_wrap_21
typedef struct {
  emxArray_real_T *f1;
} cell_wrap_21;
#endif /* typedef_cell_wrap_21 */

#ifndef typedef_emxArray_cell_wrap_21
#define typedef_emxArray_cell_wrap_21
typedef struct {
  cell_wrap_21 *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
} emxArray_cell_wrap_21;
#endif /* typedef_emxArray_cell_wrap_21 */

#ifndef struct_emxArray_uint32_T
#define struct_emxArray_uint32_T
struct emxArray_uint32_T {
  unsigned int *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_uint32_T */
#ifndef typedef_emxArray_uint32_T
#define typedef_emxArray_uint32_T
typedef struct emxArray_uint32_T emxArray_uint32_T;
#endif /* typedef_emxArray_uint32_T */

#ifndef typedef_cell_wrap_33
#define typedef_cell_wrap_33
typedef struct {
  emxArray_real_T *f1;
} cell_wrap_33;
#endif /* typedef_cell_wrap_33 */

#ifndef struct_emxArray_int16_T
#define struct_emxArray_int16_T
struct emxArray_int16_T {
  short *data;
  int *size;
  int allocatedSize;
  int numDimensions;
  bool canFreeData;
};
#endif /* struct_emxArray_int16_T */
#ifndef typedef_emxArray_int16_T
#define typedef_emxArray_int16_T
typedef struct emxArray_int16_T emxArray_int16_T;
#endif /* typedef_emxArray_int16_T */

#ifndef typedef_c_struct_T
#define typedef_c_struct_T
typedef struct {
  double controls;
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
  double neweywest;
  double ac;
  double scc_lags;
  double minnesota_controls;
  double lambda_controls;
  double mean_decay;
  double scc_offset;
  double smoothing;
  double lambda_smooth;
  double gamma_lr;
  double peak;
  double base;
  double minnesota_variance;
  double lambda_var;
  double prior_iv;
  double iv_prior_mean;
  double iv_prior_var;
  double impact_prior;
  double lambda_impact;
  double lambda_impact_others;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double uninformative;
  double N0;
  double MM;
  double seed;
  bool verbose;
  bool show_progress;
  double print_every;
  char scc_origin[4];
  char scc_control[11];
  double minnesota_lr;
  double lambda_irf;
  double minnesota_lags;
  double lambda_lags;
  double horizon_expand;
  bool estimate_threshold;
  double logistic_gamma;
  emxArray_real_T_1x1 threshold_level;
  emxArray_real_T_1x1 threshold_level_pct;
  emxArray_char_T_1x11 threshold_prior;
  emxArray_real_T_1x1 threshold_prior_center_pct;
  emxArray_real_T_1x1 threshold_prior_center_value;
  double threshold_trim;
  bool threshold_flat_fallback;
  double a0_beta;
  double b0_beta;
  double beta_center_zero;
  char threshold_sampler[9];
  double collapsed_ngrid;
  double griddy_ngrid;
  char grid_spacing[10];
  char threshold_prior_space[10];
  double threshold_loglik_horizons;
  double threshold_loglik_weight;
  emxArray_real_T_1x1 threshold_lower;
  emxArray_real_T_1x1 threshold_upper;
  double lambda_regime_diff;
  bool regime_diff_intercept;
  double proposal_scale;
  double t_nu;
  emxArray_real_T_1 norm_sign;
  double l;
  double n_x;
  double orthogonalize;
} c_struct_T;
#endif /* typedef_c_struct_T */

#ifndef typedef_d_struct_T
#define typedef_d_struct_T
typedef struct {
  emxArray_real_T *irfs;
  emxArray_real_T *ses;
  emxArray_real_T *irfs_lower;
  emxArray_real_T *irfs_upper;
  emxArray_real_T *irfs_bayes_threshold;
  emxArray_real_T *irfs_bayes_threshold_lower;
  emxArray_real_T *irfs_bayes_threshold_upper;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_ses;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *posterior_moments;
  emxArray_real_T *irfmm;
  emxArray_real_T *irfdiffmm;
  emxArray_real_T *thresholdmm;
  emxArray_real_T *thresholdmm_all;
  double threshold_level_bayes;
  double threshold_sd;
  double threshold_prctile;
  double threshold_original_units;
  double threshold_level_fixed;
  double logistic_gamma_fixed;
  double logistic_gamma_bayes;
  double threshold_lower;
  double threshold_upper;
  double zero_prctile;
  double sigma_indicator;
  double a0_beta;
  double b0_beta;
  emxArray_char_T_1x11 threshold_prior;
  emxArray_real_T_1x1 threshold_prior_center;
  double threshold_trim;
  emxArray_real_T_2000 threshold_grid;
  emxArray_real_T_2000 threshold_grid_prctile;
  char threshold_prior_space[10];
  emxArray_real_T_2000 threshold_grid_p;
  emxArray_real_T_2000 threshold_post_density_p;
  emxArray_real_T_2000 threshold_prior_density_p;
  emxArray_real_T_400 threshold_prior_p;
  emxArray_real_T_400 threshold_prior_p_density;
  emxArray_real_T_2000 threshold_post_density;
  emxArray_real_T_2000 threshold_prior_density;
  double threshold_bound_mass[2];
  bool threshold_at_bound;
  bool threshold_few_obs;
  emxArray_real_T *irfs_diff_regimes;
  emxArray_real_T *irfs_diff_regimes_ses;
  emxArray_real_T *irfs_diff_regimes_lower;
  emxArray_real_T *irfs_diff_regimes_upper;
  emxArray_real_T *regime_weights;
  emxArray_real_T *regime_weights_bayes;
  double threshold_level_fixed_original;
  double threshold_sd_original;
  emxArray_real_T_2000x1 threshold_grid_prob;
  bool threshold_fallback;
  emxArray_real_T *regime_indicator;
  emxArray_real_T *counterfact_mean;
  emxArray_real_T *counterfact_lower;
  emxArray_real_T *counterfact_upper;
  emxArray_real_T *corrmm;
  emxArray_real_T *corr2mm;
  emxArray_real_T *corr5mm;
  emxArray_real_T *corrhmm;
  double sc_orders[3];
  double avg_corrhmm;
  double avg_corrmm;
  double avg_corr2mm;
  emxArray_real_T *endogenous_variables;
  emxArray_real_T *shock_series;
  double N;
  double k;
  double T;
  double h_max;
  double c_level;
  emxArray_real_T_1 norm_sign;
  bool estimate_threshold;
  bool prior_only;
  double smoothing;
  double sign_lag;
  double accept;
  c_struct_T opts;
} d_struct_T;
#endif /* typedef_d_struct_T */

#ifndef typedef_e_struct_T
#define typedef_e_struct_T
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
  double uninformative;
  double smoothing;
  double impact_prior;
  double lambda_impact;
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
} e_struct_T;
#endif /* typedef_e_struct_T */

#ifndef typedef_f_struct_T
#define typedef_f_struct_T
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
  double lambda_impact;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double N0;
  double MM;
  double seed;
  double print_every;
  char scc_origin[4];
  char scc_control[11];
} f_struct_T;
#endif /* typedef_f_struct_T */

#ifndef typedef_g_struct_T
#define typedef_g_struct_T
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
  f_struct_T opts;
} g_struct_T;
#endif /* typedef_g_struct_T */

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

#ifndef typedef_i_struct_T
#define typedef_i_struct_T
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
  double lambda_impact;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double uninformative;
  double N0;
  double MM;
  double seed;
  double print_every;
  char scc_control[11];
  emxArray_real_T_2 norm_sign;
  double l;
} i_struct_T;
#endif /* typedef_i_struct_T */

#ifndef typedef_j_struct_T
#define typedef_j_struct_T
typedef struct {
  double p;
  double h_max;
  bool monthly;
  double trend;
  double ld;
  double ps;
  double leads;
  double normalize;
  double proxy_first;
  double lambda_impact;
  double seed;
  double N0;
  double MM;
  double print_every;
  double scc_lags;
  double lambda_smooth;
  bool prior_only;
  bool estimate_threshold;
  emxArray_real_T_1x1 threshold_level;
  emxArray_real_T_1x1 threshold_level_pct;
  emxArray_char_T_1x11 threshold_prior;
  emxArray_real_T_1x1 threshold_prior_center_value;
  emxArray_real_T_1x1 threshold_prior_center_pct;
  double logistic_gamma;
  double threshold_trim;
  char grid_spacing[10];
  double peak;
  emxArray_real_T *dummies;
  emxArray_real_T_5x12 dummy_equations;
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T_5 sign_restrictions;
  double sign_lag;
} j_struct_T;
#endif /* typedef_j_struct_T */

#ifndef typedef_k_struct_T
#define typedef_k_struct_T
typedef struct {
  emxArray_real_T *block_exogenous_controls;
  emxArray_real_T *dummies;
  emxArray_real_T_5x12 dummy_equations;
  emxArray_real_T *dummies1;
  emxArray_real_T *dummies2;
  double proxy_first;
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
  double lambda_smooth;
  double gamma_lr;
  double peak;
  double base;
  double lambda_impact;
  double sign_lag;
  emxArray_real_T_5 sign_restrictions;
  double N0;
  double MM;
  double seed;
  double print_every;
  char scc_origin[4];
  bool estimate_threshold;
  double logistic_gamma;
  emxArray_real_T_1x1 threshold_level;
  emxArray_real_T_1x1 threshold_level_pct;
  emxArray_char_T_1x11 threshold_prior;
  emxArray_real_T_1x1 threshold_prior_center_pct;
  emxArray_real_T_1x1 threshold_prior_center_value;
  double threshold_trim;
  double a0_beta;
  double b0_beta;
  char threshold_sampler[9];
  char grid_spacing[10];
  char threshold_prior_space[10];
  emxArray_real_T_1x1 threshold_lower;
  emxArray_real_T_1x1 threshold_upper;
} k_struct_T;
#endif /* typedef_k_struct_T */

#endif
/* End of code generation (blp_webtool_entry_types.h) */
