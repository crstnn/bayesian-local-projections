/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BLP_gibbs_regimes_core.c
 *
 * Code generation for function 'BLP_gibbs_regimes_core'
 *
 */

/* Include files */
#include "BLP_gibbs_regimes_core.h"
#include "ARp_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "CLP_logistic_smoothing_diff_fcn.h"
#include "CLP_logistic_smoothing_fcn.h"
#include "GEN_BETA.h"
#include "GEN_SIG.h"
#include "abs.h"
#include "allOrAny.h"
#include "any.h"
#include "assertValidSizeArg.h"
#include "blp_defaults.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "bsxfun.h"
#include "cat.h"
#include "chol.h"
#include "combineVectorElements.h"
#include "corrcoef.h"
#include "diag.h"
#include "dist_beta.h"
#include "dummy_setup_fcn.h"
#include "eml_mtimes_helper.h"
#include "exp.h"
#include "eye.h"
#include "findHelper.h"
#include "floor.h"
#include "gammaln.h"
#include "indexShapeCheck.h"
#include "interp1.h"
#include "isequal.h"
#include "ismember.h"
#include "length.h"
#include "linspace.h"
#include "log.h"
#include "mean.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "mod.h"
#include "moments_fcn.h"
#include "mtimes.h"
#include "neweywest_fcn.h"
#include "nnz.h"
#include "nonSingletonDim.h"
#include "ols_fcn.h"
#include "permute.h"
#include "prctile_interp_fcn.h"
#include "rand.h"
#include "randn.h"
#include "repmat.h"
#include "reshapeSizeChecks.h"
#include "rndc.h"
#include "rt_nonfinite.h"
#include "scc_prior_fcn.h"
#include "serial_correlation_pair_fcn.h"
#include "sort.h"
#include "sqrt.h"
#include "strcmp.h"
#include "sum.h"
#include "unique.h"
#include "useConstantDim.h"
#include "var.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static rtBoundsCheckInfo n_emlrtBCI = { 568,/* lineNo */
  "y_base",                            /* aName */
  "BLP_gibbs_regimes_core"             /* fName */
};

static rtBoundsCheckInfo lb_emlrtBCI = { 1256,/* lineNo */
  "zW",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo mb_emlrtBCI = { 1256,/* lineNo */
  "zW",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo h_emlrtECI = { 1,/* nDims */
  1255,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo nb_emlrtBCI = { 1255,/* lineNo */
  "zW",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo ob_emlrtBCI = { 1255,/* lineNo */
  "r_V",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo i_emlrtECI = { 2,/* nDims */
  1250,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo j_emlrtECI = { 1,/* nDims */
  1250,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo k_emlrtECI = { 2,/* nDims */
  1249,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
  1249,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo pb_emlrtBCI = { 1249,/* lineNo */
  "A_VV",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo qb_emlrtBCI = { 1248,/* lineNo */
  "C",                                 /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo m_emlrtECI = { -1,/* nDims */
  1242,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo rb_emlrtBCI = { 1242,/* lineNo */
  "A_WV",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo sb_emlrtBCI = { 1242,/* lineNo */
  "A_WV",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo tb_emlrtBCI = { 1242,/* lineNo */
  "A_WV",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo ub_emlrtBCI = { 1242,/* lineNo */
  "A_WV",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo n_emlrtECI = { 1,/* nDims */
  1238,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo o_emlrtECI = { 1,/* nDims */
  1234,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo p_emlrtECI = { 1,/* nDims */
  1229,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo q_emlrtECI = { 1,/* nDims */
  1229,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo r_emlrtECI = { 1,/* nDims */
  1229,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo vb_emlrtBCI = { 1229,/* lineNo */
  "b0_m",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo wb_emlrtBCI = { 1229,/* lineNo */
  "b0_m",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo xb_emlrtBCI = { 1229,/* lineNo */
  "b0_m",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo yb_emlrtBCI = { 1229,/* lineNo */
  "b0_m",                              /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo ac_emlrtBCI = { 1229,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo bc_emlrtBCI = { 1229,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo s_emlrtECI = { 2,/* nDims */
  1229,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo t_emlrtECI = { 1,/* nDims */
  1229,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo u_emlrtECI = { 1,/* nDims */
  1228,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo cc_emlrtBCI = { 1228,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo v_emlrtECI = { 1,/* nDims */
  1228,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo dc_emlrtBCI = { 1228,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo ec_emlrtBCI = { 1228,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo fc_emlrtBCI = { 1228,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo gc_emlrtBCI = { 1228,/* lineNo */
  "lm",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo w_emlrtECI = { 2,/* nDims */
  1220,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo x_emlrtECI = { 1,/* nDims */
  1220,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo y_emlrtECI = { 1,/* nDims */
  1220,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo hc_emlrtBCI = { 1217,/* lineNo */
  "lam",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo ic_emlrtBCI = { 1216,/* lineNo */
  "lam",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo jc_emlrtBCI = { 1216,/* lineNo */
  "lam",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo kc_emlrtBCI = { 1215,/* lineNo */
  "lam",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo lc_emlrtBCI = { 1215,/* lineNo */
  "lam",                               /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtEqualityCheckInfo ab_emlrtECI = { 1,/* nDims */
  1214,                                /* lineNo */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo mc_emlrtBCI = { 1256,/* lineNo */
  "yy",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

static rtBoundsCheckInfo nc_emlrtBCI = { 1256,/* lineNo */
  "ll",                                /* aName */
  "collapsed_loglik_grid"              /* fName */
};

/* Function Declarations */
static int b_collapsed_loglik_grid(const emxArray_real_T *xb, const
  emxArray_real_T *Z, const emxArray_real_T *U_xb, const emxArray_real_T *F0g,
  const emxArray_real_T *b_y0, const emxArray_real_T *b0_m, const
  emxArray_real_T *b0_v, double n_x, double s2, const emxArray_real_T *fus,
  double ll_data[]);
static void binary_expand_op_39(emxArray_real_T *in1, const k_struct_T *in2, int
  in3, int in4, int in5, int in6);
static void binary_expand_op_41(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7);
static void binary_expand_op_43(emxArray_real_T *in1, const emxArray_real_T *in2);
static void binary_expand_op_45(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3);
static void binary_expand_op_47(emxArray_cell_wrap_21 *in1, int in2, int in3,
  const emxArray_real_T *in4, int in5, int in6, int in7, int in8);
static void binary_expand_op_48(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, int in4, int in5);
static void binary_expand_op_50(double in1_data[], int *in1_size, double in2,
  const double in3_data[], const int in3_size[2]);
static void binary_expand_op_51(double in1_data[], const emxArray_real_T *in3,
  const emxArray_real_T *in4, int in1_size[2]);
static void binary_expand_op_52(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3);
static void binary_expand_op_53(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4);
static void binary_expand_op_55(emxArray_real_T *in1, const emxArray_real_T *in2);
static void binary_expand_op_58(double in1_data[], int *in1_size, const
  emxArray_real_T *in2);
static void binary_expand_op_60(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4, const emxArray_real_T *in5,
  int in6, int in7, int in8);
static void binary_expand_op_61(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4);
static void binary_expand_op_63(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, int in4, int in5, int in6);
static void binary_expand_op_66(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_cell_wrap_0 *in3, double in4, int in5);
static void binary_expand_op_74(double in1_data[], int *in1_size, const
  emxArray_real_T *in2);
static void binary_expand_op_75(emxArray_real_T *in1, const b_struct_T *in2, int
  in3, int in4, int in5);
static void binary_expand_op_76(emxArray_real_T *in1, const b_struct_T *in2, int
  in3, int in4, int in5);
static void binary_expand_op_82(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, const emxArray_real_T *in5, int in6, const emxArray_real_T
  *in7);
static void binary_expand_op_83(emxArray_real_T *in1);
static void binary_expand_op_84(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3);
static void binary_expand_op_86(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, const emxArray_real_T *in4);
static void binary_expand_op_87(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, const emxArray_real_T *in4);
static void binary_expand_op_89(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3);
static void binary_expand_op_90(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5);
static void binary_expand_op_91(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3);
static void binary_expand_op_92(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7);
static void binary_expand_op_93(emxArray_real_T *in1, const emxArray_real_T *in2);
static void binary_expand_op_94(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3);
static void binary_expand_op_95(emxArray_real_T *in1, const emxArray_real_T *in2);
static void binary_expand_op_97(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7);
static void c_minus(emxArray_real_T *in1, const emxArray_real_T *in2);
static void c_plus(double in1_data[], int *in1_size, const double in2_data[],
                   const int *in2_size);
static void c_times(emxArray_real_T *in1, const emxArray_real_T *in2);
static int collapsed_loglik_grid(const emxArray_real_T *xb, const
  emxArray_real_T *Z, const emxArray_real_T *U_xb, const emxArray_real_T *F0g,
  const emxArray_real_T *b_y0, const emxArray_real_T *d0, const emxArray_real_T *
  d1, const emxArray_real_T *b0_m, const emxArray_real_T *b0_v, double n_x,
  double s2, const emxArray_real_T *fus, double ll_data[]);
static int d_plus(double in1_data[], const double in2_data[], const int
                  *in2_size, const double in3_data[], const int *in3_size);
static void d_times(emxArray_real_T *in1, const emxArray_real_T *in2, const
                    emxArray_real_T *in3);

/* Function Definitions */
static int b_collapsed_loglik_grid(const emxArray_real_T *xb, const
  emxArray_real_T *Z, const emxArray_real_T *U_xb, const emxArray_real_T *F0g,
  const emxArray_real_T *b_y0, const emxArray_real_T *b0_m, const
  emxArray_real_T *b0_v, double n_x, double s2, const emxArray_real_T *fus,
  double ll_data[])
{
  emxArray_real_T d_W;
  emxArray_real_T *A_VV;
  emxArray_real_T *A_WV;
  emxArray_real_T *A_WW;
  emxArray_real_T *DV;
  emxArray_real_T *W;
  emxArray_real_T *b_A_VV;
  emxArray_real_T *b_A_WV;
  emxArray_real_T *b_W;
  emxArray_real_T *b_lam;
  emxArray_real_T *b_r_V;
  emxArray_real_T *c_W;
  emxArray_real_T *lam;
  emxArray_real_T *lm;
  emxArray_real_T *r;
  emxArray_real_T *r2;
  emxArray_real_T *r3;
  emxArray_real_T *r4;
  emxArray_real_T *r5;
  emxArray_real_T *r_V;
  emxArray_real_T *zW;
  double yy_data[2000];
  const double *F0g_data;
  const double *U_xb_data;
  const double *Z_data;
  const double *b0_m_data;
  const double *fus_data;
  const double *xb_data;
  double nw;
  double varargin_1;
  double *A_VV_data;
  double *A_WW_data;
  double *DV_data;
  double *W_data;
  double *b_W_data;
  double *b_r_V_data;
  double *lam_data;
  double *lm_data;
  double *r1;
  double *r_V_data;
  double *zW_data;
  int b_F0g[3];
  int c_F0g[3];
  int d_F0g[3];
  int e_F0g[3];
  int b_result[2];
  int c_result[2];
  int d_result[2];
  int result[2];
  int F0g_tmp;
  int b_loop_ub;
  int b_result_tmp;
  int c_loop_ub;
  int c_result_tmp;
  int i;
  int i1;
  int input_sizes_idx_1;
  int j;
  int ll_size;
  int loop_ub;
  int n;
  int nx;
  int result_tmp;
  int sizes_idx_1;
  bool b;
  bool empty_non_axis_sizes;
  fus_data = fus->data;
  b0_m_data = b0_m->data;
  F0g_data = F0g->data;
  U_xb_data = U_xb->data;
  Z_data = Z->data;
  xb_data = xb->data;

  /* COLLAPSED_LOGLIK_GRID  Log marginal likelihood (coefficients integrated */
  /*    out) of one (h,i) regression, for every threshold grid candidate, up to */
  /*    an additive constant that is the same for every candidate. */
  /*  */
  /*    Model for candidate tau: y(tau) = [F0.*xb, F1.*xb, Z]*beta + e, */
  /*    e ~ N(0, s2*I), beta ~ N(b0_m, b0_v) with b0_v diagonal, F1 = 1-F0. */
  /*    Reparameterized as (beta1, gamma, beta_d = beta0-beta1), so that */
  /*    x*beta = W*[beta1; gamma] + V(tau)*beta_d with W = [xb, Z] fixed and */
  /*    V(tau) = F0(tau).*xb. The prior precision in the new coordinates is */
  /*    T'*inv(b0_v)*T (T the linear map back to the old ones), which keeps the */
  /*    W block diagonal; the marginal likelihood is invariant to the change of */
  /*    coordinates. The posterior precision A(tau) is then factored blockwise: */
  /*    chol of the fixed W block once, and only the n_x-by-n_x Schur */
  /*    complement per candidate. */
  /*  */
  /*    Inputs: xb (n x n_x) unweighted regressors; Z (n x nz) threshold- */
  /*    invariant extra columns (AC controls, leads, dummies); U_xb per-obs */
  /*    outer products of xb (n x n_x^2); F0g (n x G) regime-0 weights for each */
  /*    candidate; y0 (n x 1) LHS before any smoothing adjustment; d0, d1 */
  /*    (n x 1, or [] for no adjustment) so that y(tau) = y0 - F0.*d0 - F1.*d1; */
  /*    b0_m, b0_v prior; n_x; s2 residual variance; fus (n_x x 1) extra prior */
  /*    precision on each regime difference beta0_j-beta1_j (see GEN_BETA) -- */
  /*    in the reparameterized coordinates that is simply extra precision on */
  /*    beta_d, so it only adds to the beta_d diagonal of A and to r_V. */
  /*    Output: ll (G x 1). */
  nw = n_x + (double)Z->size[1];
  emxInit_real_T(&lam, 1);
  diag(b0_v, lam);
  lam_data = lam->data;
  n = lam->size[0];
  for (i = 0; i < n; i++) {
    lam_data[i] = 1.0 / lam_data[i];
  }

  if ((lam->size[0] != b0_m->size[0]) && ((lam->size[0] != 1) && (b0_m->size[0]
        != 1))) {
    emlrtDimSizeImpxCheckR2021b(lam->size[0], b0_m->size[0], &ab_emlrtECI);
  }

  emxInit_real_T(&lm, 1);
  if (lam->size[0] == b0_m->size[0]) {
    nx = lm->size[0];
    lm->size[0] = lam->size[0];
    emxEnsureCapacity_real_T(lm, nx);
    lm_data = lm->data;
    for (i = 0; i < n; i++) {
      lm_data[i] = lam_data[i] * b0_m_data[i];
    }
  } else {
    d_times(lm, lam, b0_m);
    lm_data = lm->data;
  }

  if (n_x < 1.0) {
    loop_ub = 0;
  } else {
    if (lam->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lam->size[0], &lc_emlrtBCI);
    }

    if ((int)n_x > lam->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lam->size[0], &kc_emlrtBCI);
    }

    loop_ub = (int)n_x;
  }

  result[1] = loop_ub;
  indexShapeCheck(lam->size[0], result);
  varargin_1 = 2.0 * n_x;
  if (n_x + 1.0 > varargin_1) {
    result_tmp = 0;
    ll_size = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > lam->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, lam->size[0], &jc_emlrtBCI);
    }

    result_tmp = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > lam->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, lam->size[0], &ic_emlrtBCI);
    }

    ll_size = (int)varargin_1;
  }

  b_result_tmp = ll_size - result_tmp;
  result[1] = b_result_tmp;
  indexShapeCheck(lam->size[0], result);
  if (varargin_1 + 1.0 > lam->size[0]) {
    b_loop_ub = 0;
    F0g_tmp = 0;
  } else {
    if ((int)(varargin_1 + 1.0) > lam->size[0]) {
      rtDynamicBoundsError((int)(varargin_1 + 1.0), 1, lam->size[0],
                           &hc_emlrtBCI);
    }

    b_loop_ub = (int)(varargin_1 + 1.0) - 1;
    F0g_tmp = lam->size[0];
  }

  c_result_tmp = F0g_tmp - b_loop_ub;
  result[1] = c_result_tmp;
  indexShapeCheck(lam->size[0], result);
  b = ((xb->size[0] != 0) && (xb->size[1] != 0));
  if (b) {
    nx = xb->size[0];
  } else if ((Z->size[0] != 0) && (Z->size[1] != 0)) {
    nx = Z->size[0];
  } else {
    nx = xb->size[0];
    if (Z->size[0] > xb->size[0]) {
      nx = Z->size[0];
    }
  }

  if ((xb->size[0] != nx) && ((xb->size[0] != 0) && (xb->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  if ((Z->size[0] != nx) && ((Z->size[0] != 0) && (Z->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  empty_non_axis_sizes = (nx == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = xb->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }

  if (empty_non_axis_sizes || ((Z->size[0] != 0) && (Z->size[1] != 0))) {
    sizes_idx_1 = Z->size[1];
  } else {
    sizes_idx_1 = 0;
  }

  result[0] = nx;
  emxInit_real_T(&W, 2);
  n = W->size[0] * W->size[1];
  W->size[0] = nx;
  W->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(W, n);
  W_data = W->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < nx; i1++) {
      W_data[i1 + W->size[0] * i] = xb_data[i1 + nx * i];
    }
  }

  for (i = 0; i < sizes_idx_1; i++) {
    for (j = 0; j < nx; j++) {
      W_data[j + W->size[0] * (i + input_sizes_idx_1)] = Z_data[j + result[0] *
        i];
    }
  }

  if ((loop_ub != b_result_tmp) && ((loop_ub != 1) && (b_result_tmp != 1))) {
    emlrtDimSizeImpxCheckR2021b(loop_ub, b_result_tmp, &y_emlrtECI);
  }

  emxInit_real_T(&A_WW, 2);
  dynamic_size_checks(W, W, W->size[0], W->size[0]);
  emxInit_real_T(&b_W, 2);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = W->size[0];
  b_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = W_data[i];
  }

  emxInit_real_T(&c_W, 2);
  n = c_W->size[0] * c_W->size[1];
  c_W->size[0] = W->size[0];
  c_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(c_W, n);
  b_W_data = c_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = W_data[i];
  }

  mtimes(b_W, c_W, A_WW);
  A_WW_data = A_WW->data;
  nx = A_WW->size[0] * A_WW->size[1];
  for (i = 0; i < nx; i++) {
    A_WW_data[i] /= s2;
  }

  emxInit_real_T(&r, 2);
  emxInit_real_T(&b_lam, 1);
  if (loop_ub == b_result_tmp) {
    n = b_lam->size[0];
    b_lam->size[0] = (loop_ub + F0g_tmp) - b_loop_ub;
    emxEnsureCapacity_real_T(b_lam, n);
    b_W_data = b_lam->data;
    for (i = 0; i < loop_ub; i++) {
      b_W_data[i] = lam_data[i] + lam_data[result_tmp + i];
    }

    for (i = 0; i < c_result_tmp; i++) {
      b_W_data[i + loop_ub] = lam_data[b_loop_ub + i];
    }

    b_diag(b_lam, r);
    r1 = r->data;
  } else {
    binary_expand_op_97(r, lam, loop_ub, result_tmp, ll_size, b_loop_ub, F0g_tmp);
    r1 = r->data;
  }

  if ((A_WW->size[0] != r->size[0]) && ((A_WW->size[0] != 1) && (r->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(A_WW->size[0], r->size[0], &x_emlrtECI);
  }

  if ((A_WW->size[1] != r->size[1]) && ((A_WW->size[1] != 1) && (r->size[1] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(A_WW->size[1], r->size[1], &w_emlrtECI);
  }

  if ((A_WW->size[0] == r->size[0]) && (A_WW->size[1] == r->size[1])) {
    for (i = 0; i < nx; i++) {
      A_WW_data[i] += r1[i];
    }
  } else {
    plus(A_WW, r);
  }

  b_chol(A_WW);
  A_WW_data = A_WW->data;

  /*  upper triangular, L'*L = A_WW; its log-determinant is the same for every candidate, so it's left out of ll */
  repmat(b_y0, F0g->size[1], r);
  r1 = r->data;
  if (n_x < 1.0) {
    b_result_tmp = 0;
  } else {
    if (lm->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lm->size[0], &gc_emlrtBCI);
    }

    if ((int)n_x > lm->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lm->size[0], &fc_emlrtBCI);
    }

    b_result_tmp = (int)n_x;
  }

  result[1] = b_result_tmp;
  indexShapeCheck(lm->size[0], result);
  if (n_x + 1.0 > varargin_1) {
    ll_size = 0;
    nx = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > lm->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, lm->size[0], &ec_emlrtBCI);
    }

    ll_size = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > lm->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, lm->size[0], &dc_emlrtBCI);
    }

    nx = (int)varargin_1;
  }

  input_sizes_idx_1 = nx - ll_size;
  result[1] = input_sizes_idx_1;
  indexShapeCheck(lm->size[0], result);
  if ((b_result_tmp != input_sizes_idx_1) && ((b_result_tmp != 1) &&
       (input_sizes_idx_1 != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_result_tmp, input_sizes_idx_1, &v_emlrtECI);
  }

  if (varargin_1 + 1.0 > lm->size[0]) {
    F0g_tmp = 0;
    sizes_idx_1 = 0;
  } else {
    if ((int)(varargin_1 + 1.0) > lm->size[0]) {
      rtDynamicBoundsError((int)(varargin_1 + 1.0), 1, lm->size[0], &cc_emlrtBCI);
    }

    F0g_tmp = (int)(varargin_1 + 1.0) - 1;
    sizes_idx_1 = lm->size[0];
  }

  result_tmp = sizes_idx_1 - F0g_tmp;
  result[1] = result_tmp;
  indexShapeCheck(lm->size[0], result);
  emxInit_real_T(&DV, 2);
  dynamic_size_checks(W, r, W->size[0], r->size[0]);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = W->size[0];
  b_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = W_data[i];
  }

  n = c_W->size[0] * c_W->size[1];
  c_W->size[0] = r->size[0];
  c_W->size[1] = r->size[1];
  emxEnsureCapacity_real_T(c_W, n);
  b_W_data = c_W->data;
  n = r->size[0] * r->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = r1[i];
  }

  mtimes(b_W, c_W, DV);
  DV_data = DV->data;
  n = DV->size[0] * DV->size[1];
  for (i = 0; i < n; i++) {
    DV_data[i] /= s2;
  }

  emxInit_real_T(&r_V, 1);
  if (b_result_tmp == input_sizes_idx_1) {
    n = r_V->size[0];
    r_V->size[0] = (b_result_tmp + sizes_idx_1) - F0g_tmp;
    emxEnsureCapacity_real_T(r_V, n);
    r_V_data = r_V->data;
    for (i = 0; i < b_result_tmp; i++) {
      r_V_data[i] = lm_data[i] + lm_data[ll_size + i];
    }

    for (i = 0; i < result_tmp; i++) {
      r_V_data[i + b_result_tmp] = lm_data[F0g_tmp + i];
    }
  } else {
    binary_expand_op_92(r_V, lm, b_result_tmp, ll_size, nx, F0g_tmp, sizes_idx_1);
    r_V_data = r_V->data;
  }

  result_tmp = DV->size[0];
  if ((DV->size[0] != r_V->size[0]) && ((DV->size[0] != 1) && (r_V->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(DV->size[0], r_V->size[0], &u_emlrtECI);
  }

  /*  nw x G */
  if ((F0g->size[0] != r->size[0]) && ((F0g->size[0] != 1) && (r->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(F0g->size[0], r->size[0], &t_emlrtECI);
  }

  c_result_tmp = F0g->size[1];
  if ((F0g->size[1] != r->size[1]) && ((F0g->size[1] != 1) && (r->size[1] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(F0g->size[1], r->size[1], &s_emlrtECI);
  }

  if (n_x < 1.0) {
    b_result_tmp = 0;
  } else {
    if (lm->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lm->size[0], &bc_emlrtBCI);
    }

    if ((int)n_x > lm->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lm->size[0], &ac_emlrtBCI);
    }

    b_result_tmp = (int)n_x;
  }

  result[1] = b_result_tmp;
  indexShapeCheck(lm->size[0], result);
  emxInit_real_T(&b_r_V, 2);
  if ((F0g->size[0] == r->size[0]) && (F0g->size[1] == r->size[1])) {
    nx = W->size[0] * W->size[1];
    W->size[0] = F0g->size[0];
    W->size[1] = F0g->size[1];
    emxEnsureCapacity_real_T(W, nx);
    W_data = W->data;
    n = F0g->size[0] * F0g->size[1];
    for (i = 0; i < n; i++) {
      W_data[i] = F0g_data[i] * r1[i];
    }
  } else {
    binary_expand_op_91(W, F0g, r);
  }

  dynamic_size_checks(xb, W, xb->size[0], W->size[0]);
  nx = c_W->size[0] * c_W->size[1];
  c_W->size[0] = xb->size[0];
  c_W->size[1] = xb->size[1];
  emxEnsureCapacity_real_T(c_W, nx);
  b_W_data = c_W->data;
  n = xb->size[0] * xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = xb_data[i];
  }

  mtimes(c_W, W, b_r_V);
  b_r_V_data = b_r_V->data;
  n = b_r_V->size[0] * b_r_V->size[1];
  for (i = 0; i < n; i++) {
    b_r_V_data[i] /= s2;
  }

  ll_size = b_r_V->size[0];
  if ((b_r_V->size[0] != b_result_tmp) && ((b_r_V->size[0] != 1) &&
       (b_result_tmp != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], b_result_tmp, &p_emlrtECI);
  }

  if (n_x < 1.0) {
    input_sizes_idx_1 = 0;
  } else {
    if (b0_m->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b0_m->size[0], &yb_emlrtBCI);
    }

    if ((int)n_x > b0_m->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, b0_m->size[0], &xb_emlrtBCI);
    }

    input_sizes_idx_1 = (int)n_x;
  }

  result[1] = input_sizes_idx_1;
  indexShapeCheck(b0_m->size[0], result);
  if (n_x + 1.0 > varargin_1) {
    sizes_idx_1 = 0;
    n = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > b0_m->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, b0_m->size[0], &wb_emlrtBCI);
    }

    sizes_idx_1 = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > b0_m->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, b0_m->size[0], &vb_emlrtBCI);
    }

    n = (int)varargin_1;
  }

  nx = n - sizes_idx_1;
  result[1] = nx;
  indexShapeCheck(b0_m->size[0], result);
  if ((input_sizes_idx_1 != nx) && ((input_sizes_idx_1 != 1) && (nx != 1))) {
    emlrtDimSizeImpxCheckR2021b(input_sizes_idx_1, nx, &r_emlrtECI);
  }

  emxInit_real_T(&r2, 1);
  if (input_sizes_idx_1 == nx) {
    n = r2->size[0];
    r2->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(r2, n);
    b_W_data = r2->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_W_data[i] = b0_m_data[i] - b0_m_data[sizes_idx_1 + i];
    }
  } else {
    binary_expand_op_90(r2, b0_m, input_sizes_idx_1, sizes_idx_1, n);
  }

  sizes_idx_1 = fus->size[0];
  if ((fus->size[0] != r2->size[0]) && ((fus->size[0] != 1) && (r2->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(fus->size[0], r2->size[0], &q_emlrtECI);
  }

  if (b_r_V->size[0] == b_result_tmp) {
    n = b_r_V->size[1];
    for (i = 0; i < n; i++) {
      for (i1 = 0; i1 < ll_size; i1++) {
        b_r_V_data[i1 + b_r_V->size[0] * i] += lm_data[i1];
      }
    }
  } else {
    binary_expand_op_89(b_r_V, lm, b_result_tmp);
    b_r_V_data = b_r_V->data;
  }

  if (fus->size[0] == r2->size[0]) {
    nx = r2->size[0];
    r2->size[0] = fus->size[0];
    emxEnsureCapacity_real_T(r2, nx);
    b_W_data = r2->data;
    for (i = 0; i < sizes_idx_1; i++) {
      b_W_data[i] *= fus_data[i];
    }
  } else {
    c_times(r2, fus);
    b_W_data = r2->data;
  }

  n = b_r_V->size[0];
  if ((b_r_V->size[0] != r2->size[0]) && ((b_r_V->size[0] != 1) && (r2->size[0]
        != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], r2->size[0], &p_emlrtECI);
  }

  if (b_r_V->size[0] == r2->size[0]) {
    nx = b_r_V->size[1];
    for (i = 0; i < nx; i++) {
      for (i1 = 0; i1 < n; i1++) {
        b_r_V_data[i1 + b_r_V->size[0] * i] += b_W_data[i1];
      }
    }
  } else {
    binary_expand_op_55(b_r_V, r2);
    b_r_V_data = b_r_V->data;
  }

  /*  n_x x G */
  emxInit_real_T(&r3, 2);
  nx = r3->size[0] * r3->size[1];
  r3->size[0] = r->size[0];
  r3->size[1] = r->size[1];
  emxEnsureCapacity_real_T(r3, nx);
  b_W_data = r3->data;
  nx = r->size[0] * r->size[1];
  for (i = 0; i < nx; i++) {
    varargin_1 = r1[i];
    b_W_data[i] = varargin_1 * varargin_1;
  }

  d_sum(r3, yy_data, result);
  emxFree_real_T(&r3);
  b_loop_ub = result[1];
  for (i = 0; i < b_loop_ub; i++) {
    yy_data[i] /= s2;
  }

  /*  1 x G */
  emxInit_real_T(&zW, 2);
  if (DV->size[0] == r_V->size[0]) {
    nx = A_WW->size[1];
    n = W->size[0] * W->size[1];
    W->size[0] = A_WW->size[1];
    input_sizes_idx_1 = A_WW->size[0];
    W->size[1] = A_WW->size[0];
    emxEnsureCapacity_real_T(W, n);
    W_data = W->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (i1 = 0; i1 < nx; i1++) {
        W_data[i1 + W->size[0] * i] = A_WW_data[i + A_WW->size[0] * i1];
      }
    }

    n = c_W->size[0] * c_W->size[1];
    c_W->size[0] = DV->size[0];
    nx = DV->size[1];
    c_W->size[1] = DV->size[1];
    emxEnsureCapacity_real_T(c_W, n);
    b_W_data = c_W->data;
    for (i = 0; i < nx; i++) {
      for (i1 = 0; i1 < result_tmp; i1++) {
        b_W_data[i1 + c_W->size[0] * i] = DV_data[i1 + DV->size[0] * i] +
          r_V_data[i1];
      }
    }

    b_mldivide(W, c_W, zW);
    zW_data = zW->data;
  } else {
    binary_expand_op_87(zW, A_WW, DV, r_V);
    zW_data = zW->data;
  }

  /*  nw x G */
  nx = b_lam->size[0];
  b_lam->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_lam, nx);
  b_W_data = b_lam->data;
  for (i = 0; i < loop_ub; i++) {
    b_W_data[i] = lam_data[i];
  }

  b_diag(b_lam, W);
  if ((loop_ub != fus->size[0]) && ((loop_ub != 1) && (fus->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(loop_ub, fus->size[0], &o_emlrtECI);
  }

  if (loop_ub == fus->size[0]) {
    for (i = 0; i < loop_ub; i++) {
      lam_data[i] += fus_data[i];
    }

    nx = lam->size[0];
    lam->size[0] = loop_ub;
    emxEnsureCapacity_real_T(lam, nx);
    b_diag(lam, DV);
  } else {
    binary_expand_op_86(DV, lam, loop_ub, fus);
  }

  /*  beta_d's own prior precision: the diagonal prior's plus the regime-difference prior's */
  dynamic_size_checks(F0g, U_xb, F0g->size[0], U_xb->size[0]);
  nx = c_W->size[0] * c_W->size[1];
  c_W->size[0] = F0g->size[0];
  c_W->size[1] = F0g->size[1];
  emxEnsureCapacity_real_T(c_W, nx);
  b_W_data = c_W->data;
  nx = F0g->size[0] * F0g->size[1] - 1;
  for (i = 0; i <= nx; i++) {
    b_W_data[i] = F0g_data[i];
  }

  nx = b_W->size[0] * b_W->size[1];
  b_W->size[0] = U_xb->size[0];
  b_W->size[1] = U_xb->size[1];
  emxEnsureCapacity_real_T(b_W, nx);
  DV_data = b_W->data;
  n = U_xb->size[0] * U_xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = U_xb_data[i];
  }

  mtimes(c_W, b_W, r);
  nx = r->size[0] * r->size[1];
  b_computeDimsData(F0g->size[1], n_x, n_x);
  n = r->size[0];
  if (r->size[1] > r->size[0]) {
    n = r->size[1];
  }

  if (nx >= n) {
    n = nx;
  }

  if (F0g->size[1] > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  input_sizes_idx_1 = F0g->size[1] * (int)n_x * (int)n_x;
  if (input_sizes_idx_1 != nx) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  b_F0g[0] = F0g->size[1];
  F0g_tmp = (int)n_x;
  d_W = *r;
  c_F0g[0] = b_F0g[0];
  c_F0g[1] = (int)n_x;
  c_F0g[2] = (int)n_x;
  d_W.size = &c_F0g[0];
  d_W.numDimensions = 3;
  emxInit_real_T(&A_WV, 3);
  b_permute(&d_W, A_WV);
  W_data = A_WV->data;

  /*  xb'*diag(F0)*xb, n_x x n_x x G */
  n = r->size[0] * r->size[1];
  r->size[0] = F0g->size[0];
  r->size[1] = F0g->size[1];
  emxEnsureCapacity_real_T(r, n);
  r1 = r->data;
  n = F0g->size[0] * F0g->size[1];
  for (i = 0; i < n; i++) {
    varargin_1 = F0g_data[i];
    r1[i] = varargin_1 * varargin_1;
  }

  dynamic_size_checks(r, U_xb, F0g->size[0], U_xb->size[0]);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = U_xb->size[0];
  b_W->size[1] = U_xb->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = U_xb->size[0] * U_xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = U_xb_data[i];
  }

  mtimes(r, b_W, c_W);
  n = c_W->size[0] * c_W->size[1];
  b_computeDimsData(F0g->size[1], n_x, n_x);
  nx = c_W->size[0];
  if (c_W->size[1] > c_W->size[0]) {
    nx = c_W->size[1];
  }

  if (n >= nx) {
    nx = n;
  }

  if (F0g->size[1] > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if (input_sizes_idx_1 != n) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  b_F0g[0] = F0g->size[1];
  d_W = *c_W;
  d_F0g[0] = b_F0g[0];
  d_F0g[1] = F0g_tmp;
  d_F0g[2] = F0g_tmp;
  d_W.size = &d_F0g[0];
  d_W.numDimensions = 3;
  emxInit_real_T(&A_VV, 3);
  b_permute(&d_W, A_VV);
  A_VV_data = A_VV->data;

  /*  xb'*diag(F0.^2)*xb */
  emxInit_real_T(&b_A_VV, 3);
  emxInit_real_T(&b_A_WV, 3);
  if (Z->size[1] > 0) {
    emxInit_real_T(&r4, 3);
    permute(xb, r4);
    b_W_data = r4->data;
    nx = Z->size[0];
    if ((Z->size[0] != r4->size[0]) && ((Z->size[0] != 1) && (r4->size[0] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(Z->size[0], r4->size[0], &n_emlrtECI);
    }

    emxInit_real_T(&r5, 3);
    if (Z->size[0] == r4->size[0]) {
      b_F0g[0] = Z->size[0];
      input_sizes_idx_1 = Z->size[1];
      n = r5->size[0] * r5->size[1] * r5->size[2];
      r5->size[0] = Z->size[0];
      r5->size[1] = Z->size[1];
      sizes_idx_1 = r4->size[2];
      r5->size[2] = r4->size[2];
      emxEnsureCapacity_real_T(r5, n);
      DV_data = r5->data;
      for (i = 0; i < sizes_idx_1; i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          for (j = 0; j < nx; j++) {
            DV_data[(j + r5->size[0] * i1) + r5->size[0] * r5->size[1] * i] =
              Z_data[j + b_F0g[0] * i1] * b_W_data[j + r4->size[0] * i];
          }
        }
      }
    } else {
      binary_expand_op_45(r5, Z, r4);
    }

    emxFree_real_T(&r4);
    varargin_1 = (double)Z->size[1] * n_x;
    n = r5->size[0] * r5->size[1] * r5->size[2];
    assertValidSizeArg(F0g->size[0]);
    assertValidSizeArg(varargin_1);
    nx = r5->size[0];
    if (r5->size[1] > r5->size[0]) {
      nx = r5->size[1];
    }

    if (r5->size[2] > nx) {
      nx = r5->size[2];
    }

    if (n >= nx) {
      nx = n;
    }

    if (F0g->size[0] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)varargin_1 > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)varargin_1 < 0) {
      x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
    }

    if (F0g->size[0] * (int)varargin_1 != n) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }

    /*  per-obs Z_t*xb_t' */
    result[0] = F0g->size[0];
    d_W = *r5;
    b_result[0] = result[0];
    b_result[1] = (int)varargin_1;
    d_W.size = &b_result[0];
    d_W.numDimensions = 2;
    dynamic_size_checks(F0g, &d_W, F0g->size[0], F0g->size[0]);
    result[0] = F0g->size[0];
    nx = c_W->size[0] * c_W->size[1];
    c_W->size[0] = F0g->size[0];
    c_W->size[1] = F0g->size[1];
    emxEnsureCapacity_real_T(c_W, nx);
    b_W_data = c_W->data;
    n = F0g->size[0] * F0g->size[1] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = F0g_data[i];
    }

    d_W = *r5;
    c_result[0] = result[0];
    c_result[1] = (int)varargin_1;
    d_W.size = &c_result[0];
    d_W.numDimensions = 2;
    mtimes(c_W, &d_W, r);
    r5->data = d_W.data;
    emxFree_real_T(&r5);
    n = r->size[0] * r->size[1];
    b_computeDimsData(F0g->size[1], Z->size[1], n_x);
    nx = r->size[0];
    if (r->size[1] > r->size[0]) {
      nx = r->size[1];
    }

    if (n >= nx) {
      nx = n;
    }

    if (F0g->size[1] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if (Z->size[1] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)n_x > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if (F0g->size[1] * Z->size[1] * (int)n_x != n) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }

    b_F0g[0] = F0g->size[1];
    b_F0g[1] = Z->size[1];
    d_W = *r;
    e_F0g[0] = b_F0g[0];
    e_F0g[1] = b_F0g[1];
    e_F0g[2] = F0g_tmp;
    d_W.size = &e_F0g[0];
    d_W.numDimensions = 3;
    b_permute(&d_W, b_A_VV);
    nx = b_A_WV->size[0] * b_A_WV->size[1] * b_A_WV->size[2];
    b_A_WV->size[0] = A_WV->size[0];
    b_A_WV->size[1] = A_WV->size[1];
    b_A_WV->size[2] = A_WV->size[2];
    emxEnsureCapacity_real_T(b_A_WV, nx);
    b_W_data = b_A_WV->data;
    n = A_WV->size[0] * A_WV->size[1] * A_WV->size[2] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = W_data[i];
    }

    cat(b_A_WV, b_A_VV, A_WV);
    W_data = A_WV->data;

    /*  [xb; Z]'*diag(F0)*xb, nw x n_x x G */
  }

  b_result_tmp = A_WV->size[0] * A_WV->size[1] * A_WV->size[2];
  for (i = 0; i < b_result_tmp; i++) {
    W_data[i] /= s2;
  }

  if (n_x < 1.0) {
    nx = 0;
    input_sizes_idx_1 = 0;
  } else {
    if (A_WV->size[0] < 1) {
      rtDynamicBoundsError(1, 1, A_WV->size[0], &ub_emlrtBCI);
    }

    if ((int)n_x > A_WV->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, A_WV->size[0], &tb_emlrtBCI);
    }

    nx = F0g_tmp;
    if (A_WV->size[0] < 1) {
      rtDynamicBoundsError(1, 1, A_WV->size[0], &sb_emlrtBCI);
    }

    if ((int)n_x > A_WV->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, A_WV->size[0], &rb_emlrtBCI);
    }

    input_sizes_idx_1 = F0g_tmp;
  }

  n = b_A_WV->size[0] * b_A_WV->size[1] * b_A_WV->size[2];
  b_A_WV->size[0] = nx;
  sizes_idx_1 = A_WV->size[1];
  b_A_WV->size[1] = A_WV->size[1];
  ll_size = A_WV->size[2];
  b_A_WV->size[2] = A_WV->size[2];
  emxEnsureCapacity_real_T(b_A_WV, n);
  b_W_data = b_A_WV->data;
  for (i = 0; i < ll_size; i++) {
    for (i1 = 0; i1 < sizes_idx_1; i1++) {
      for (j = 0; j < nx; j++) {
        b_W_data[(j + b_A_WV->size[0] * i1) + b_A_WV->size[0] * b_A_WV->size[1] *
          i] = W_data[(j + A_WV->size[0] * i1) + A_WV->size[0] * A_WV->size[1] *
          i];
      }
    }
  }

  bsxfun(b_A_WV, W, b_A_VV);
  b_W_data = b_A_VV->data;
  emxFree_real_T(&b_A_WV);
  b_F0g[0] = input_sizes_idx_1;
  b_F0g[1] = A_WV->size[1];
  b_F0g[2] = A_WV->size[2];
  rtSubAssignSizeCheck(&b_F0g[0], 3, &b_A_VV->size[0], 3, &m_emlrtECI);
  b_F0g[0] = input_sizes_idx_1;
  b_F0g[1] = A_WV->size[1];
  for (i = 0; i < ll_size; i++) {
    for (i1 = 0; i1 < sizes_idx_1; i1++) {
      for (j = 0; j < input_sizes_idx_1; j++) {
        W_data[(j + A_WV->size[0] * i1) + A_WV->size[0] * A_WV->size[1] * i] =
          b_W_data[(j + input_sizes_idx_1 * i1) + input_sizes_idx_1 * b_F0g[1] *
          i];
      }
    }
  }

  /*  prior cross-precision between beta1 and beta_d (bsxfun rather than implicit expansion so this also runs in Octave) */
  n = b_A_VV->size[0] * b_A_VV->size[1] * b_A_VV->size[2];
  b_A_VV->size[0] = A_VV->size[0];
  b_A_VV->size[1] = A_VV->size[1];
  b_A_VV->size[2] = A_VV->size[2];
  emxEnsureCapacity_real_T(b_A_VV, n);
  b_W_data = b_A_VV->data;
  n = A_VV->size[0] * A_VV->size[1] * A_VV->size[2];
  for (i = 0; i < n; i++) {
    b_W_data[i] = A_VV_data[i] / s2;
  }

  bsxfun(b_A_VV, DV, A_VV);
  A_VV_data = A_VV->data;
  emxFree_real_T(&b_A_VV);
  varargin_1 = n_x * (double)F0g->size[1];
  assertValidSizeArg(nw);
  assertValidSizeArg(varargin_1);
  n = A_WV->size[0];
  if (A_WV->size[1] > A_WV->size[0]) {
    n = A_WV->size[1];
  }

  if (A_WV->size[2] > n) {
    n = A_WV->size[2];
  }

  if (b_result_tmp >= n) {
    n = b_result_tmp;
  }

  if ((int)nw > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)varargin_1 > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)varargin_1 < 0) {
    x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
  }

  if ((int)nw * (int)varargin_1 != b_result_tmp) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  result_tmp = (int)nw;
  result[0] = (int)nw;
  result[1] = (int)varargin_1;
  nx = A_WW->size[1];
  n = W->size[0] * W->size[1];
  W->size[0] = A_WW->size[1];
  input_sizes_idx_1 = A_WW->size[0];
  W->size[1] = A_WW->size[0];
  emxEnsureCapacity_real_T(W, n);
  W_data = W->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < nx; i1++) {
      W_data[i1 + W->size[0] * i] = A_WW_data[i + A_WW->size[0] * i1];
    }
  }

  emxFree_real_T(&A_WW);
  d_W = *A_WV;
  d_result[0] = result[0];
  d_result[1] = result[1];
  d_W.size = &d_result[0];
  d_W.numDimensions = 2;
  b_mldivide(W, &d_W, r);
  r1 = r->data;
  A_WV->data = d_W.data;
  emxFree_real_T(&A_WV);
  n = r->size[0] * r->size[1];
  b_computeDimsData(nw, n_x, F0g->size[1]);
  nx = r->size[0];
  if (r->size[1] > r->size[0]) {
    nx = r->size[1];
  }

  if (n >= nx) {
    nx = n;
  }

  if ((int)nw > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if (F0g->size[1] > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)nw * (int)n_x * F0g->size[1] != n) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  /*  L'\A_WV for every candidate in one solve */
  ll_size = F0g->size[1];
  for (i = 0; i < c_result_tmp; i++) {
    ll_data[i] = rtMinusInf;
  }

  if (F0g->size[1] - 1 >= 0) {
    b_F0g[0] = result_tmp;
    b_F0g[1] = F0g_tmp;
    c_loop_ub = F0g_tmp;
  }

  for (j = 0; j < c_result_tmp; j++) {
    if (j + 1 > c_result_tmp) {
      rtDynamicBoundsError(j + 1, 1, c_result_tmp, &qb_emlrtBCI);
    }

    n = W->size[0] * W->size[1];
    W->size[0] = result_tmp;
    W->size[1] = F0g_tmp;
    emxEnsureCapacity_real_T(W, n);
    W_data = W->data;
    for (i = 0; i < c_loop_ub; i++) {
      for (i1 = 0; i1 < result_tmp; i1++) {
        W_data[i1 + W->size[0] * i] = r1[(i1 + b_F0g[0] * i) + b_F0g[0] * b_F0g
          [1] * j];
      }
    }

    if (j + 1 > A_VV->size[2]) {
      rtDynamicBoundsError(j + 1, 1, A_VV->size[2], &pb_emlrtBCI);
    }

    dynamic_size_checks(W, W, (int)nw, (int)nw);
    n = b_W->size[0] * b_W->size[1];
    b_W->size[0] = W->size[0];
    b_W->size[1] = W->size[1];
    emxEnsureCapacity_real_T(b_W, n);
    DV_data = b_W->data;
    n = W->size[0] * W->size[1] - 1;
    for (i = 0; i <= n; i++) {
      DV_data[i] = W_data[i];
    }

    n = c_W->size[0] * c_W->size[1];
    c_W->size[0] = W->size[0];
    c_W->size[1] = W->size[1];
    emxEnsureCapacity_real_T(c_W, n);
    b_W_data = c_W->data;
    n = W->size[0] * W->size[1] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = W_data[i];
    }

    mtimes(b_W, c_W, DV);
    nx = A_VV->size[0];
    if ((A_VV->size[0] != DV->size[0]) && ((A_VV->size[0] != 1) && (DV->size[0]
          != 1))) {
      emlrtDimSizeImpxCheckR2021b(A_VV->size[0], DV->size[0], &l_emlrtECI);
    }

    input_sizes_idx_1 = A_VV->size[1];
    if ((A_VV->size[1] != DV->size[1]) && ((A_VV->size[1] != 1) && (DV->size[1]
          != 1))) {
      emlrtDimSizeImpxCheckR2021b(A_VV->size[1], DV->size[1], &k_emlrtECI);
    }

    if ((A_VV->size[0] == DV->size[0]) && (A_VV->size[1] == DV->size[1])) {
      n = DV->size[0] * DV->size[1];
      DV->size[0] = A_VV->size[0];
      DV->size[1] = A_VV->size[1];
      emxEnsureCapacity_real_T(DV, n);
      DV_data = DV->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        for (i1 = 0; i1 < nx; i1++) {
          DV_data[i1 + DV->size[0] * i] = A_VV_data[(i1 + A_VV->size[0] * i) +
            A_VV->size[0] * A_VV->size[1] * j] - DV_data[i1 + DV->size[0] * i];
        }
      }
    } else {
      binary_expand_op_84(DV, A_VV, j);
      DV_data = DV->data;
    }

    nx = DV->size[0];
    input_sizes_idx_1 = DV->size[1];
    if ((DV->size[0] != DV->size[1]) && ((DV->size[0] != 1) && (DV->size[1] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(DV->size[0], DV->size[1], &j_emlrtECI);
    }

    if ((DV->size[0] != DV->size[1]) && ((DV->size[1] != 1) && (DV->size[0] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(DV->size[1], DV->size[0], &i_emlrtECI);
    }

    if (DV->size[0] == DV->size[1]) {
      n = c_W->size[0] * c_W->size[1];
      c_W->size[0] = DV->size[0];
      c_W->size[1] = DV->size[1];
      emxEnsureCapacity_real_T(c_W, n);
      b_W_data = c_W->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        for (i1 = 0; i1 < nx; i1++) {
          b_W_data[i1 + c_W->size[0] * i] = (DV_data[i1 + DV->size[0] * i] +
            DV_data[i + DV->size[0] * i1]) / 2.0;
        }
      }

      n = DV->size[0] * DV->size[1];
      DV->size[0] = nx;
      DV->size[1] = input_sizes_idx_1;
      emxEnsureCapacity_real_T(DV, n);
      DV_data = DV->data;
      n = c_W->size[0] * c_W->size[1];
      for (i = 0; i < n; i++) {
        DV_data[i] = b_W_data[i];
      }
    } else {
      binary_expand_op_83(DV);
    }

    n = chol(DV, &sizes_idx_1);
    DV_data = DV->data;
    if ((sizes_idx_1 > DV->size[0]) || (sizes_idx_1 > DV->size[1])) {
      eb_rtErrorWithMessageID(cb_emlrtRTEI.fName, cb_emlrtRTEI.lineNo);
    }

    if (sizes_idx_1 < 1) {
      sizes_idx_1 = 0;
    }

    if (n <= 0) {
      if (j + 1 > b_r_V->size[1]) {
        rtDynamicBoundsError(j + 1, 1, b_r_V->size[1], &ob_emlrtBCI);
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &nb_emlrtBCI);
      }

      input_sizes_idx_1 = zW->size[0];
      n = lam->size[0];
      lam->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(lam, n);
      lam_data = lam->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        lam_data[i] = zW_data[i + zW->size[0] * j];
      }

      b_dynamic_size_checks(W, lam, (int)nw, zW->size[0]);
      b_mtimes(W, lam, r_V);
      nx = b_r_V->size[0];
      if ((b_r_V->size[0] != r_V->size[0]) && ((b_r_V->size[0] != 1) &&
           (r_V->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], r_V->size[0], &h_emlrtECI);
      }

      if (b_r_V->size[0] == r_V->size[0]) {
        n = c_W->size[0] * c_W->size[1];
        c_W->size[0] = sizes_idx_1;
        c_W->size[1] = sizes_idx_1;
        emxEnsureCapacity_real_T(c_W, n);
        b_W_data = c_W->data;
        for (i = 0; i < sizes_idx_1; i++) {
          for (i1 = 0; i1 < sizes_idx_1; i1++) {
            b_W_data[i1 + c_W->size[0] * i] = DV_data[i + DV->size[0] * i1];
          }
        }

        n = r_V->size[0];
        r_V->size[0] = b_r_V->size[0];
        emxEnsureCapacity_real_T(r_V, n);
        r_V_data = r_V->data;
        for (i = 0; i < nx; i++) {
          r_V_data[i] = b_r_V_data[i + b_r_V->size[0] * j] - r_V_data[i];
        }

        mldivide(c_W, r_V, lm);
        lm_data = lm->data;
      } else {
        binary_expand_op_82(lm, DV, sizes_idx_1 - 1, sizes_idx_1 - 1, b_r_V, j,
                            r_V);
        lm_data = lm->data;
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &mb_emlrtBCI);
      }

      n = r_V->size[0];
      r_V->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(r_V, n);
      r_V_data = r_V->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        r_V_data[i] = zW_data[i + zW->size[0] * j];
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &lb_emlrtBCI);
      }

      n = lam->size[0];
      lam->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(lam, n);
      lam_data = lam->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        lam_data[i] = zW_data[i + zW->size[0] * j];
      }

      c_dynamic_size_checks(r_V, lam, zW->size[0], zW->size[0]);
      c_dynamic_size_checks(lm, lm, lm->size[0], lm->size[0]);
      for (i = 0; i < sizes_idx_1; i++) {
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          DV_data[i1 + sizes_idx_1 * i] = DV_data[i1 + DV->size[0] * i];
        }
      }

      n = DV->size[0] * DV->size[1];
      DV->size[0] = sizes_idx_1;
      DV->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(DV, n);
      diag(DV, r2);
      c_log(r2);
      if (j + 1 > b_loop_ub) {
        rtDynamicBoundsError(j + 1, 1, b_loop_ub, &mc_emlrtBCI);
      }

      if (j + 1 > c_result_tmp) {
        rtDynamicBoundsError(j + 1, 1, c_result_tmp, &nc_emlrtBCI);
      }

      n = b_lam->size[0];
      b_lam->size[0] = lm->size[0];
      emxEnsureCapacity_real_T(b_lam, n);
      b_W_data = b_lam->data;
      n = lm->size[0] - 1;
      for (i = 0; i <= n; i++) {
        b_W_data[i] = lm_data[i];
      }

      ll_data[j] = (-sum(r2) - 0.5 * yy_data[j]) + 0.5 * (d_mtimes(r_V, lam) +
        d_mtimes(b_lam, lm));
    }
  }

  emxFree_real_T(&c_W);
  emxFree_real_T(&b_W);
  emxFree_real_T(&r_V);
  emxFree_real_T(&b_lam);
  emxFree_real_T(&r2);
  emxFree_real_T(&r);
  emxFree_real_T(&A_VV);
  emxFree_real_T(&DV);
  emxFree_real_T(&zW);
  emxFree_real_T(&b_r_V);
  emxFree_real_T(&W);
  emxFree_real_T(&lm);
  emxFree_real_T(&lam);
  return ll_size;
}

static void binary_expand_op_39(emxArray_real_T *in1, const k_struct_T *in2, int
  in3, int in4, int in5, int in6)
{
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  i = in6 - in5;
  if (i == 1) {
    loop_ub = in4 - in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  b_loop_ub = in2->block_exogenous_controls->size[1];
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2->block_exogenous_controls->data
        [(in3 + i2 * stride_0_0) + in2->block_exogenous_controls->size[0] * i1]
        - in2->block_exogenous_controls->data[(in5 + i2 * stride_1_0) +
        in2->block_exogenous_controls->size[0] * i1];
    }
  }
}

static void binary_expand_op_41(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7)
{
  const double *in2_data;
  double *in1_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  i = in7 - in6;
  if (i == 1) {
    loop_ub = in4 - in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    in1_data[i1] = in2_data[(in3 + i1 * stride_0_0) + in2->size[0] * in5] -
      in2_data[(in6 + i1 * stride_1_0) + in2->size[0] * in5];
  }
}

static void binary_expand_op_43(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  in2_idx_0 = in2->size[0];
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in1->size[0];
  }

  stride_1_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  in2_idx_0 = (in2_idx_0 != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[i1 * in2_idx_0] *
        in1_data[i1 * stride_1_0 + in1->size[0] * i];
    }
  }

  in2_idx_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, in2_idx_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_45(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int in2_idx_0;
  int in2_idx_1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in2_idx_0 = in2->size[0];
  in2_idx_1 = in2->size[1];
  if (in3->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in3->size[0];
  }

  stride_0_0 = in1->size[0] * in1->size[1] * in1->size[2];
  in1->size[0] = loop_ub;
  in1->size[1] = in2_idx_1;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  b_loop_ub = in3->size[2];
  stride_0_0 = in1->size[0] * in1->size[1] * in1->size[2];
  in1->size[2] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2_idx_0 != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < in2_idx_1; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        in1_data[(i2 + in1->size[0] * i1) + in1->size[0] * in1->size[1] * i] =
          in2_data[i2 * stride_0_0 + in2_idx_0 * i1] * in3_data[i2 * stride_1_0
          + in3->size[0] * i];
      }
    }
  }
}

static void binary_expand_op_47(emxArray_cell_wrap_21 *in1, int in2, int in3,
  const emxArray_real_T *in4, int in5, int in6, int in7, int in8)
{
  cell_wrap_21 *in1_data;
  const double *in4_data;
  int i;
  int i1;
  int i2;
  int i3;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in4_data = in4->data;
  in1_data = in1->data;
  i = in1->size[0] - 1;
  if (in2 > i) {
    rtDynamicBoundsError(in2, 0, i, &n_emlrtBCI);
  }

  i1 = in1->size[1] - 1;
  if (in3 > i1) {
    rtDynamicBoundsError(in3, 0, i1, &n_emlrtBCI);
  }

  i2 = in8 - in7;
  if (i2 == 1) {
    loop_ub = in6 - in5;
  } else {
    loop_ub = i2;
  }

  stride_1_0 = in1_data[in2 + in1->size[0] * in3].f1->size[0];
  in1_data[in2 + in1->size[0] * in3].f1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1_data[in2 + in1->size[0] * in3].f1, stride_1_0);
  stride_0_0 = (in6 - in5 != 1);
  stride_1_0 = (i2 != 1);
  for (i3 = 0; i3 < loop_ub; i3++) {
    if (in2 > i) {
      rtDynamicBoundsError(in2, 0, i, &n_emlrtBCI);
    }

    if (in3 > i1) {
      rtDynamicBoundsError(in3, 0, i1, &n_emlrtBCI);
    }

    in1_data[in2 + in1->size[0] * in3].f1->data[i3] = in4_data[(in5 + i3 *
      stride_0_0) + in4->size[0] * in3] - in4_data[(in7 + i3 * stride_1_0) +
      in4->size[0] * in3];
  }
}

static void binary_expand_op_48(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, int in4, int in5)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  i = in5 - in4;
  if (i == 1) {
    loop_ub = in2->size[1];
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[1] != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    in1_data[i1] = in2_data[i1 * stride_0_0] + in3_data[in4 + i1 * stride_1_0];
  }
}

static void binary_expand_op_50(double in1_data[], int *in1_size, double in2,
  const double in3_data[], const int in3_size[2])
{
  double b_in1_data[2000];
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in3_size[1] == 1) {
    loop_ub = *in1_size;
  } else {
    loop_ub = in3_size[1];
  }

  stride_0_0 = (*in1_size != 1);
  stride_1_0 = (in3_size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] + (-in2 - in3_data[i * stride_1_0]);
  }

  *in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    memcpy(&in1_data[0], &b_in1_data[0], (unsigned int)loop_ub * sizeof(double));
  }
}

static void binary_expand_op_51(double in1_data[], const emxArray_real_T *in3,
  const emxArray_real_T *in4, int in1_size[2])
{
  emxArray_real_T *b_in3;
  emxArray_real_T *r;
  const double *in3_data;
  const double *in4_data;
  double *b_in3_data;
  double *r1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in4_data = in4->data;
  in3_data = in3->data;
  emxInit_real_T(&b_in3, 2);
  if (in4->size[0] == 1) {
    loop_ub = in3->size[0];
  } else {
    loop_ub = in4->size[0];
  }

  stride_0_0 = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    b_loop_ub = in3->size[1];
  } else {
    b_loop_ub = in4->size[1];
  }

  b_in3->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in3, stride_0_0);
  b_in3_data = b_in3->data;
  stride_0_0 = (in3->size[0] != 1);
  stride_0_1 = (in3->size[1] != 1);
  stride_1_0 = (in4->size[0] != 1);
  stride_1_1 = (in4->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in3_data[i1 + b_in3->size[0] * i] = in3_data[i1 * stride_0_0 + in3->
        size[0] * (i * stride_0_1)] - in4_data[i1 * stride_1_0 + in4->size[0] *
        (i * stride_1_1)];
    }
  }

  emxInit_real_T(&r, 2);
  stride_0_0 = r->size[0] * r->size[1];
  r->size[0] = loop_ub;
  r->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(r, stride_0_0);
  r1 = r->data;
  stride_0_0 = b_in3->size[0] * b_in3->size[1];
  for (i = 0; i < stride_0_0; i++) {
    double varargin_1;
    varargin_1 = b_in3_data[i];
    r1[i] = varargin_1 * varargin_1;
  }

  emxFree_real_T(&b_in3);
  d_sum(r, in1_data, in1_size);
  emxFree_real_T(&r);
}

static void binary_expand_op_52(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in3_idx_0;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in3_idx_0 = in3->size[0];
  if (in3_idx_0 == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3_idx_0;
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  b_loop_ub = in2->size[1];
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3_idx_0 != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = in2_data[i1 * stride_0_0 + in2->size[0] *
        i] * in3_data[i1 * stride_1_0];
    }
  }
}

static void binary_expand_op_53(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4)
{
  const cell_wrap_21 *in2_data;
  emxArray_real_T *b_in2;
  double *b_in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  in2_idx_0 = in2_data[((int)(in3 + 1.0) + in2->size[0] * in4) - 1].f1->size[0];
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in1->size[0];
  }

  stride_1_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  in2_idx_0 = (in2_idx_0 != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[((int)(in3 + 1.0) +
        in2->size[0] * in4) - 1].f1->data[i1 * in2_idx_0] - in1_data[i1 *
        stride_1_0 + in1->size[0] * i];
    }
  }

  in2_idx_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, in2_idx_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_55(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  in2_idx_0 = in2->size[0];
  emxInit_real_T(&b_in1, 2);
  if (in2_idx_0 == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2_idx_0;
  }

  stride_1_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_1_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2_idx_0 != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] = in1_data[i1 * stride_0_0 + in1->
        size[0] * i] + in2_data[i1 * stride_1_0];
    }
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }

  emxFree_real_T(&b_in1);
}

static void binary_expand_op_58(double in1_data[], int *in1_size, const
  emxArray_real_T *in2)
{
  double b_in1_data[2000];
  const double *in2_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  if (in2->size[0] == 1) {
    loop_ub = *in1_size;
  } else {
    loop_ub = in2->size[0];
  }

  stride_0_0 = (*in1_size != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] + in2_data[i * stride_1_0];
  }

  *in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    memcpy(&in1_data[0], &b_in1_data[0], (unsigned int)loop_ub * sizeof(double));
  }
}

static void binary_expand_op_60(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4, const emxArray_real_T *in5,
  int in6, int in7, int in8)
{
  const cell_wrap_21 *in2_data;
  const double *in5_data;
  double *in1_data;
  int i;
  int i1;
  int i2;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  in5_data = in5->data;
  in2_data = in2->data;
  in2_idx_0 = in2_data[((int)(in3 + 1.0) + in2->size[0] * in4) - 1].f1->size[0];
  i = in7 - in6;
  if (i == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = i;
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = in8 + 1;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2_idx_0 != 1);
  in2_idx_0 = (i != 1);
  for (i1 = 0; i1 <= in8; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2_data[((int)(in3 + 1.0) + in2->size
        [0] * in4) - 1].f1->data[i2 * stride_0_0] * in5_data[(in6 + i2 *
        in2_idx_0) + in5->size[0] * i1];
    }
  }
}

static void binary_expand_op_61(emxArray_real_T *in1, const
  emxArray_cell_wrap_21 *in2, double in3, int in4)
{
  const cell_wrap_21 *in2_data;
  emxArray_real_T *b_in2;
  double *b_in2_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 1);
  if (in1->size[0] == 1) {
    loop_ub = in2_data[((int)(in3 + 1.0) + in2->size[0] * in4) - 1].f1->size[0];
  } else {
    loop_ub = in1->size[0];
  }

  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2_data[((int)(in3 + 1.0) + in2->size[0] * in4) - 1].f1->size[0]
                != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[((int)(in3 + 1.0) + in2->size[0] * in4) - 1]
      .f1->data[i * stride_0_0] - in1_data[i * stride_1_0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_63(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, int in4, int in5, int in6)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int i;
  int i1;
  int i2;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in2_idx_0 = in2->size[0];
  i = in5 - in4;
  if (i == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = i;
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = in6 + 1;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2_idx_0 != 1);
  in2_idx_0 = (i != 1);
  for (i1 = 0; i1 <= in6; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2_data[i2 * stride_0_0] * in3_data
        [(in4 + i2 * in2_idx_0) + in3->size[0] * i1];
    }
  }
}

static void binary_expand_op_66(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_cell_wrap_0 *in3, double in4, int in5)
{
  const cell_wrap_0 *in3_data;
  const double *in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int in2_idx_0;
  int loop_ub;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in2_idx_0 = in2->size[0];
  i = in3_data[((int)(in4 + 1.0) + in3->size[0] * in5) - 1].f1->size[0];
  if (i == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  b_loop_ub = in3_data[((int)(in4 + 1.0) + in3->size[0] * in5) - 1].f1->size[1];
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  in2_idx_0 = (in2_idx_0 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2_data[i2 * in2_idx_0] * in3_data
        [((int)(in4 + 1.0) + in3->size[0] * in5) - 1].f1->data[i2 * stride_1_0 +
        in3_data[((int)(in4 + 1.0) + in3->size[0] * in5) - 1].f1->size[0] * i1];
    }
  }
}

static void binary_expand_op_74(double in1_data[], int *in1_size, const
  emxArray_real_T *in2)
{
  double b_in1_data[2000];
  const double *in2_data;
  int i;
  int loop_ub;
  int stride_0_0;
  in2_data = in2->data;
  loop_ub = in2->size[0];
  stride_0_0 = (*in1_size != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] + in2_data[i];
  }

  *in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    memcpy(&in1_data[0], &b_in1_data[0], (unsigned int)loop_ub * sizeof(double));
  }
}

static void binary_expand_op_75(emxArray_real_T *in1, const b_struct_T *in2, int
  in3, int in4, int in5)
{
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in5 == 1) {
    loop_ub = in4 - in3;
  } else {
    loop_ub = in5;
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (in5 != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = (in2->threshold_grid_p.data[in3 + i * stride_0_0] -
                   in2->threshold_grid_p.data[i * stride_1_0]) / 2.0;
  }
}

static void binary_expand_op_76(emxArray_real_T *in1, const b_struct_T *in2, int
  in3, int in4, int in5)
{
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in5 == 1) {
    loop_ub = in4 - in3;
  } else {
    loop_ub = in5;
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (in5 != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = (in2->threshold_grid.data[in3 + i * stride_0_0] -
                   in2->threshold_grid.data[i * stride_1_0]) / 2.0;
  }
}

static void binary_expand_op_82(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, const emxArray_real_T *in5, int in6, const emxArray_real_T
  *in7)
{
  emxArray_real_T *b_in2;
  emxArray_real_T *b_in5;
  const double *in2_data;
  const double *in5_data;
  const double *in7_data;
  double *b_in2_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in7_data = in7->data;
  in5_data = in5->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 2);
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = in3 + 1;
  b_in2->size[1] = in4 + 1;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  for (i = 0; i <= in4; i++) {
    for (i1 = 0; i1 <= in3; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[i + in2->size[0] * i1];
    }
  }

  emxInit_real_T(&b_in5, 1);
  if (in7->size[0] == 1) {
    loop_ub = in5->size[0];
  } else {
    loop_ub = in7->size[0];
  }

  stride_0_0 = b_in5->size[0];
  b_in5->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in5, stride_0_0);
  b_in2_data = b_in5->data;
  stride_0_0 = (in5->size[0] != 1);
  stride_1_0 = (in7->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in5_data[i * stride_0_0 + in5->size[0] * in6] - in7_data[i *
      stride_1_0];
  }

  mldivide(b_in2, b_in5, in1);
  emxFree_real_T(&b_in5);
  emxFree_real_T(&b_in2);
}

static void binary_expand_op_83(emxArray_real_T *in1)
{
  emxArray_real_T *b_in1;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in1->size[1] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in1->size[1];
  }

  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in1->size[0] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in1->size[0];
  }

  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] = (in1_data[i1 * stride_0_0 +
        in1->size[0] * (i * stride_0_1)] + in1_data[i * stride_0_0 + in1->size[0]
        * (i1 * stride_0_1)]) / 2.0;
    }
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }

  emxFree_real_T(&b_in1);
}

static void binary_expand_op_84(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }

  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  if (in1->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in1->size[1];
  }

  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in1->size[0] != 1);
  stride_1_1 = (in1->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[(i1 * stride_0_0 +
        in2->size[0] * (i * stride_0_1)) + in2->size[0] * in2->size[1] * in3] -
        in1_data[i1 * stride_1_0 + in1->size[0] * (i * stride_1_1)];
    }
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_86(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, const emxArray_real_T *in4)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in4_data;
  double *b_in2_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in4_data = in4->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 1);
  if (in4->size[0] == 1) {
    loop_ub = in3;
  } else {
    loop_ub = in4->size[0];
  }

  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in3 != 1);
  stride_1_0 = (in4->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[i * stride_0_0] + in4_data[i * stride_1_0];
  }

  b_diag(b_in2, in1);
  emxFree_real_T(&b_in2);
}

static void binary_expand_op_87(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, const emxArray_real_T *in4)
{
  emxArray_real_T *b_in2;
  emxArray_real_T *b_in3;
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  double *b_in2_data;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int in4_idx_0;
  int loop_ub;
  int stride_1_0;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in4_idx_0 = in4->size[0];
  emxInit_real_T(&b_in2, 2);
  loop_ub = in2->size[1];
  stride_1_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_loop_ub = in2->size[0];
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[i + in2->size[0] * i1];
    }
  }

  emxInit_real_T(&b_in3, 2);
  if (in4_idx_0 == 1) {
    b_loop_ub = in3->size[0];
  } else {
    b_loop_ub = in4_idx_0;
  }

  stride_1_0 = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = b_loop_ub;
  c_loop_ub = in3->size[1];
  b_in3->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(b_in3, stride_1_0);
  b_in2_data = b_in3->data;
  loop_ub = (in3->size[0] != 1);
  stride_1_0 = (in4_idx_0 != 1);
  for (i = 0; i < c_loop_ub; i++) {
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      b_in2_data[i1 + b_in3->size[0] * i] = in3_data[i1 * loop_ub + in3->size[0]
        * i] + in4_data[i1 * stride_1_0];
    }
  }

  b_mldivide(b_in2, b_in3, in1);
  emxFree_real_T(&b_in3);
  emxFree_real_T(&b_in2);
}

static void binary_expand_op_89(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in3 == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in3;
  }

  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in3 != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] = in1_data[i1 * stride_0_0 + in1->
        size[0] * i] + in2_data[i1 * stride_1_0];
    }
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }

  emxFree_real_T(&b_in1);
}

static void binary_expand_op_90(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5)
{
  const double *in2_data;
  double *in1_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  i = in5 - in4;
  if (i == 1) {
    loop_ub = in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    in1_data[i1] = in2_data[i1 * stride_0_0] - in2_data[in4 + i1 * stride_1_0];
  }
}

static void binary_expand_op_91(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  if (in3->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in3->size[1];
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_1_1 = (in3->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = in2_data[i1 * stride_0_0 + in2->size[0] *
        (i * stride_0_1)] * in3_data[i1 * stride_1_0 + in3->size[0] * (i *
        stride_1_1)];
    }
  }
}

static void binary_expand_op_92(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 1);
  i = in5 - in4;
  if (i == 1) {
    loop_ub = in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_in2_data[i1] = in2_data[i1 * stride_0_0] + in2_data[in4 + i1 * stride_1_0];
  }

  stride_1_0 = in1->size[0];
  in1->size[0] = (b_in2->size[0] + in7) - in6;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    in1_data[i1] = b_in2_data[i1];
  }

  stride_1_0 = in7 - in6;
  for (i1 = 0; i1 < stride_1_0; i1++) {
    in1_data[i1 + b_in2->size[0]] = in2_data[in6 + i1];
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_93(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }

  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] = in1_data[i1 * stride_0_0 + in1->
        size[0] * i] - in2_data[i1 * stride_1_0 + in2->size[0] * i];
    }
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }

  emxFree_real_T(&b_in1);
}

static void binary_expand_op_94(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in3_idx_0;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in3_idx_0 = in3->size[0];
  if (in3_idx_0 == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3_idx_0;
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  b_loop_ub = in2->size[1];
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3_idx_0 != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = (1.0 - in2_data[i1 * stride_0_0 +
        in2->size[0] * i]) * in3_data[i1 * stride_1_0];
    }
  }
}

static void binary_expand_op_95(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  in2_idx_0 = in2->size[0];
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in1->size[0];
  }

  stride_1_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_loop_ub = in1->size[1];
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  in2_idx_0 = (in2_idx_0 != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] = in2_data[i1 * in2_idx_0] -
        in1_data[i1 * stride_1_0 + in1->size[0] * i];
    }
  }

  in2_idx_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, in2_idx_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }

  emxFree_real_T(&b_in2);
}

static void binary_expand_op_97(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7)
{
  emxArray_real_T *b_in2;
  emxArray_real_T *c_in2;
  const double *in2_data;
  double *b_in2_data;
  double *c_in2_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 1);
  i = in5 - in4;
  if (i == 1) {
    loop_ub = in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_1_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_in2_data[i1] = in2_data[i1 * stride_0_0] + in2_data[in4 + i1 * stride_1_0];
  }

  emxInit_real_T(&c_in2, 1);
  stride_1_0 = c_in2->size[0];
  c_in2->size[0] = (b_in2->size[0] + in7) - in6;
  emxEnsureCapacity_real_T(c_in2, stride_1_0);
  c_in2_data = c_in2->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    c_in2_data[i1] = b_in2_data[i1];
  }

  stride_1_0 = in7 - in6;
  for (i1 = 0; i1 < stride_1_0; i1++) {
    c_in2_data[i1 + b_in2->size[0]] = in2_data[in6 + i1];
  }

  emxFree_real_T(&b_in2);
  b_diag(c_in2, in1);
  emxFree_real_T(&c_in2);
}

static void c_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }

  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }

  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] = in1_data[i1 * stride_0_0 + in1->
        size[0] * (i * stride_0_1)] - in2_data[i1 * stride_1_0 + in2->size[0] *
        (i * stride_1_1)];
    }
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }

  emxFree_real_T(&b_in1);
}

static void c_plus(double in1_data[], int *in1_size, const double in2_data[],
                   const int *in2_size)
{
  double b_in1_data[2000];
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in2_size == 1) {
    loop_ub = *in1_size;
  } else {
    loop_ub = *in2_size;
  }

  stride_0_0 = (*in1_size != 1);
  stride_1_0 = (*in2_size != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] + in2_data[i * stride_1_0];
  }

  *in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    memcpy(&in1_data[0], &b_in1_data[0], (unsigned int)loop_ub * sizeof(double));
  }
}

static void c_times(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 1);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }

  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[i * stride_0_0] * in1_data[i * stride_1_0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }

  emxFree_real_T(&b_in2);
}

static int collapsed_loglik_grid(const emxArray_real_T *xb, const
  emxArray_real_T *Z, const emxArray_real_T *U_xb, const emxArray_real_T *F0g,
  const emxArray_real_T *b_y0, const emxArray_real_T *d0, const emxArray_real_T *
  d1, const emxArray_real_T *b0_m, const emxArray_real_T *b0_v, double n_x,
  double s2, const emxArray_real_T *fus, double ll_data[])
{
  static rtEqualityCheckInfo cb_emlrtECI = { 1,/* nDims */
    1226,                              /* lineNo */
    "collapsed_loglik_grid"            /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { 1,/* nDims */
    1226,                              /* lineNo */
    "collapsed_loglik_grid"            /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { 1,/* nDims */
    1226,                              /* lineNo */
    "collapsed_loglik_grid"            /* fName */
  };

  emxArray_real_T A_WV;
  emxArray_real_T *A_VV;
  emxArray_real_T *A_WW;
  emxArray_real_T *DV;
  emxArray_real_T *W;
  emxArray_real_T *b_A_VV;
  emxArray_real_T *b_A_WV;
  emxArray_real_T *b_W;
  emxArray_real_T *b_lam;
  emxArray_real_T *b_r_V;
  emxArray_real_T *c_A_WV;
  emxArray_real_T *c_W;
  emxArray_real_T *lam;
  emxArray_real_T *lm;
  emxArray_real_T *r;
  emxArray_real_T *r2;
  emxArray_real_T *r3;
  emxArray_real_T *r4;
  emxArray_real_T *r5;
  emxArray_real_T *r_V;
  emxArray_real_T *zW;
  double yy_data[2000];
  const double *F0g_data;
  const double *U_xb_data;
  const double *Z_data;
  const double *b0_m_data;
  const double *d0_data;
  const double *d1_data;
  const double *fus_data;
  const double *xb_data;
  const double *y0_data;
  double nw;
  double varargin_1;
  double *A_VV_data;
  double *A_WV_data;
  double *A_WW_data;
  double *DV_data;
  double *W_data;
  double *b_W_data;
  double *lam_data;
  double *lm_data;
  double *r1;
  double *r_V_data;
  double *zW_data;
  int b_F0g[3];
  int c_F0g[3];
  int d_F0g[3];
  int e_F0g[3];
  int b_result[2];
  int c_result[2];
  int d_result[2];
  int result[2];
  int F0g_tmp;
  int b_loop_ub;
  int b_result_tmp;
  int c_loop_ub;
  int c_result_tmp;
  int i;
  int i1;
  int input_sizes_idx_1;
  int j;
  int ll_size;
  int loop_ub;
  int n;
  int nx;
  int result_tmp;
  int sizes_idx_1;
  bool b;
  bool empty_non_axis_sizes;
  fus_data = fus->data;
  b0_m_data = b0_m->data;
  d1_data = d1->data;
  d0_data = d0->data;
  y0_data = b_y0->data;
  F0g_data = F0g->data;
  U_xb_data = U_xb->data;
  Z_data = Z->data;
  xb_data = xb->data;

  /* COLLAPSED_LOGLIK_GRID  Log marginal likelihood (coefficients integrated */
  /*    out) of one (h,i) regression, for every threshold grid candidate, up to */
  /*    an additive constant that is the same for every candidate. */
  /*  */
  /*    Model for candidate tau: y(tau) = [F0.*xb, F1.*xb, Z]*beta + e, */
  /*    e ~ N(0, s2*I), beta ~ N(b0_m, b0_v) with b0_v diagonal, F1 = 1-F0. */
  /*    Reparameterized as (beta1, gamma, beta_d = beta0-beta1), so that */
  /*    x*beta = W*[beta1; gamma] + V(tau)*beta_d with W = [xb, Z] fixed and */
  /*    V(tau) = F0(tau).*xb. The prior precision in the new coordinates is */
  /*    T'*inv(b0_v)*T (T the linear map back to the old ones), which keeps the */
  /*    W block diagonal; the marginal likelihood is invariant to the change of */
  /*    coordinates. The posterior precision A(tau) is then factored blockwise: */
  /*    chol of the fixed W block once, and only the n_x-by-n_x Schur */
  /*    complement per candidate. */
  /*  */
  /*    Inputs: xb (n x n_x) unweighted regressors; Z (n x nz) threshold- */
  /*    invariant extra columns (AC controls, leads, dummies); U_xb per-obs */
  /*    outer products of xb (n x n_x^2); F0g (n x G) regime-0 weights for each */
  /*    candidate; y0 (n x 1) LHS before any smoothing adjustment; d0, d1 */
  /*    (n x 1, or [] for no adjustment) so that y(tau) = y0 - F0.*d0 - F1.*d1; */
  /*    b0_m, b0_v prior; n_x; s2 residual variance; fus (n_x x 1) extra prior */
  /*    precision on each regime difference beta0_j-beta1_j (see GEN_BETA) -- */
  /*    in the reparameterized coordinates that is simply extra precision on */
  /*    beta_d, so it only adds to the beta_d diagonal of A and to r_V. */
  /*    Output: ll (G x 1). */
  nw = n_x + (double)Z->size[1];
  emxInit_real_T(&lam, 1);
  diag(b0_v, lam);
  lam_data = lam->data;
  n = lam->size[0];
  for (i = 0; i < n; i++) {
    lam_data[i] = 1.0 / lam_data[i];
  }

  if ((lam->size[0] != b0_m->size[0]) && ((lam->size[0] != 1) && (b0_m->size[0]
        != 1))) {
    emlrtDimSizeImpxCheckR2021b(lam->size[0], b0_m->size[0], &ab_emlrtECI);
  }

  emxInit_real_T(&lm, 1);
  if (lam->size[0] == b0_m->size[0]) {
    nx = lm->size[0];
    lm->size[0] = lam->size[0];
    emxEnsureCapacity_real_T(lm, nx);
    lm_data = lm->data;
    for (i = 0; i < n; i++) {
      lm_data[i] = lam_data[i] * b0_m_data[i];
    }
  } else {
    d_times(lm, lam, b0_m);
    lm_data = lm->data;
  }

  if (n_x < 1.0) {
    loop_ub = 0;
  } else {
    if (lam->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lam->size[0], &lc_emlrtBCI);
    }

    if ((int)n_x > lam->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lam->size[0], &kc_emlrtBCI);
    }

    loop_ub = (int)n_x;
  }

  result[1] = loop_ub;
  indexShapeCheck(lam->size[0], result);
  varargin_1 = 2.0 * n_x;
  if (n_x + 1.0 > varargin_1) {
    result_tmp = 0;
    ll_size = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > lam->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, lam->size[0], &jc_emlrtBCI);
    }

    result_tmp = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > lam->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, lam->size[0], &ic_emlrtBCI);
    }

    ll_size = (int)varargin_1;
  }

  b_result_tmp = ll_size - result_tmp;
  result[1] = b_result_tmp;
  indexShapeCheck(lam->size[0], result);
  if (varargin_1 + 1.0 > lam->size[0]) {
    b_loop_ub = 0;
    F0g_tmp = 0;
  } else {
    if ((int)(varargin_1 + 1.0) > lam->size[0]) {
      rtDynamicBoundsError((int)(varargin_1 + 1.0), 1, lam->size[0],
                           &hc_emlrtBCI);
    }

    b_loop_ub = (int)(varargin_1 + 1.0) - 1;
    F0g_tmp = lam->size[0];
  }

  c_result_tmp = F0g_tmp - b_loop_ub;
  result[1] = c_result_tmp;
  indexShapeCheck(lam->size[0], result);
  b = ((xb->size[0] != 0) && (xb->size[1] != 0));
  if (b) {
    nx = xb->size[0];
  } else if ((Z->size[0] != 0) && (Z->size[1] != 0)) {
    nx = Z->size[0];
  } else {
    nx = xb->size[0];
    if (Z->size[0] > xb->size[0]) {
      nx = Z->size[0];
    }
  }

  if ((xb->size[0] != nx) && ((xb->size[0] != 0) && (xb->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  if ((Z->size[0] != nx) && ((Z->size[0] != 0) && (Z->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  empty_non_axis_sizes = (nx == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = xb->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }

  if (empty_non_axis_sizes || ((Z->size[0] != 0) && (Z->size[1] != 0))) {
    sizes_idx_1 = Z->size[1];
  } else {
    sizes_idx_1 = 0;
  }

  result[0] = nx;
  emxInit_real_T(&W, 2);
  n = W->size[0] * W->size[1];
  W->size[0] = nx;
  W->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(W, n);
  W_data = W->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < nx; i1++) {
      W_data[i1 + W->size[0] * i] = xb_data[i1 + nx * i];
    }
  }

  for (i = 0; i < sizes_idx_1; i++) {
    for (j = 0; j < nx; j++) {
      W_data[j + W->size[0] * (i + input_sizes_idx_1)] = Z_data[j + result[0] *
        i];
    }
  }

  if ((loop_ub != b_result_tmp) && ((loop_ub != 1) && (b_result_tmp != 1))) {
    emlrtDimSizeImpxCheckR2021b(loop_ub, b_result_tmp, &y_emlrtECI);
  }

  emxInit_real_T(&A_WW, 2);
  dynamic_size_checks(W, W, W->size[0], W->size[0]);
  emxInit_real_T(&b_W, 2);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = W->size[0];
  b_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = W_data[i];
  }

  emxInit_real_T(&c_W, 2);
  n = c_W->size[0] * c_W->size[1];
  c_W->size[0] = W->size[0];
  c_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(c_W, n);
  b_W_data = c_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = W_data[i];
  }

  mtimes(b_W, c_W, A_WW);
  A_WW_data = A_WW->data;
  nx = A_WW->size[0] * A_WW->size[1];
  for (i = 0; i < nx; i++) {
    A_WW_data[i] /= s2;
  }

  emxInit_real_T(&r, 2);
  emxInit_real_T(&b_lam, 1);
  if (loop_ub == b_result_tmp) {
    n = b_lam->size[0];
    b_lam->size[0] = (loop_ub + F0g_tmp) - b_loop_ub;
    emxEnsureCapacity_real_T(b_lam, n);
    b_W_data = b_lam->data;
    for (i = 0; i < loop_ub; i++) {
      b_W_data[i] = lam_data[i] + lam_data[result_tmp + i];
    }

    for (i = 0; i < c_result_tmp; i++) {
      b_W_data[i + loop_ub] = lam_data[b_loop_ub + i];
    }

    b_diag(b_lam, r);
    r1 = r->data;
  } else {
    binary_expand_op_97(r, lam, loop_ub, result_tmp, ll_size, b_loop_ub, F0g_tmp);
    r1 = r->data;
  }

  if ((A_WW->size[0] != r->size[0]) && ((A_WW->size[0] != 1) && (r->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(A_WW->size[0], r->size[0], &x_emlrtECI);
  }

  if ((A_WW->size[1] != r->size[1]) && ((A_WW->size[1] != 1) && (r->size[1] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(A_WW->size[1], r->size[1], &w_emlrtECI);
  }

  if ((A_WW->size[0] == r->size[0]) && (A_WW->size[1] == r->size[1])) {
    for (i = 0; i < nx; i++) {
      A_WW_data[i] += r1[i];
    }
  } else {
    plus(A_WW, r);
  }

  b_chol(A_WW);
  A_WW_data = A_WW->data;

  /*  upper triangular, L'*L = A_WW; its log-determinant is the same for every candidate, so it's left out of ll */
  emxInit_real_T(&r2, 2);
  if (d0->size[0] == 0) {
    repmat(b_y0, F0g->size[1], r);
    r1 = r->data;
  } else {
    sizes_idx_1 = F0g->size[0];
    if ((F0g->size[0] != d0->size[0]) && ((F0g->size[0] != 1) && (d0->size[0] !=
          1))) {
      emlrtDimSizeImpxCheckR2021b(F0g->size[0], d0->size[0], &cb_emlrtECI);
    }

    if (F0g->size[0] == d0->size[0]) {
      nx = r->size[0] * r->size[1];
      r->size[0] = F0g->size[0];
      n = F0g->size[1];
      r->size[1] = F0g->size[1];
      emxEnsureCapacity_real_T(r, nx);
      r1 = r->data;
      for (i = 0; i < n; i++) {
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          r1[i1 + r->size[0] * i] = F0g_data[i1 + F0g->size[0] * i] * d0_data[i1];
        }
      }
    } else {
      binary_expand_op_52(r, F0g, d0);
    }

    input_sizes_idx_1 = b_y0->size[0];
    if ((b_y0->size[0] != r->size[0]) && ((b_y0->size[0] != 1) && (r->size[0] !=
          1))) {
      emlrtDimSizeImpxCheckR2021b(b_y0->size[0], r->size[0], &db_emlrtECI);
    }

    if ((F0g->size[0] != d1->size[0]) && ((F0g->size[0] != 1) && (d1->size[0] !=
          1))) {
      emlrtDimSizeImpxCheckR2021b(F0g->size[0], d1->size[0], &eb_emlrtECI);
    }

    if (b_y0->size[0] == r->size[0]) {
      nx = r->size[0] * r->size[1];
      r->size[0] = b_y0->size[0];
      emxEnsureCapacity_real_T(r, nx);
      r1 = r->data;
      n = r->size[1];
      for (i = 0; i < n; i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          r1[i1 + r->size[0] * i] = y0_data[i1] - r1[i1 + r->size[0] * i];
        }
      }
    } else {
      binary_expand_op_95(r, b_y0);
      r1 = r->data;
    }

    if (F0g->size[0] == d1->size[0]) {
      nx = r2->size[0] * r2->size[1];
      r2->size[0] = F0g->size[0];
      n = F0g->size[1];
      r2->size[1] = F0g->size[1];
      emxEnsureCapacity_real_T(r2, nx);
      b_W_data = r2->data;
      for (i = 0; i < n; i++) {
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          b_W_data[i1 + r2->size[0] * i] = (1.0 - F0g_data[i1 + F0g->size[0] * i])
            * d1_data[i1];
        }
      }
    } else {
      binary_expand_op_94(r2, F0g, d1);
      b_W_data = r2->data;
    }

    if ((r->size[0] != r2->size[0]) && ((r->size[0] != 1) && (r2->size[0] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(r->size[0], r2->size[0], &db_emlrtECI);
    }

    if (r->size[0] == r2->size[0]) {
      nx = r->size[0] * r->size[1];
      for (i = 0; i < nx; i++) {
        r1[i] -= b_W_data[i];
      }
    } else {
      binary_expand_op_93(r, r2);
      r1 = r->data;
    }

    /*  n x G */
  }

  if (n_x < 1.0) {
    b_result_tmp = 0;
  } else {
    if (lm->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lm->size[0], &gc_emlrtBCI);
    }

    if ((int)n_x > lm->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lm->size[0], &fc_emlrtBCI);
    }

    b_result_tmp = (int)n_x;
  }

  result[1] = b_result_tmp;
  indexShapeCheck(lm->size[0], result);
  if (n_x + 1.0 > varargin_1) {
    ll_size = 0;
    nx = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > lm->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, lm->size[0], &ec_emlrtBCI);
    }

    ll_size = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > lm->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, lm->size[0], &dc_emlrtBCI);
    }

    nx = (int)varargin_1;
  }

  input_sizes_idx_1 = nx - ll_size;
  result[1] = input_sizes_idx_1;
  indexShapeCheck(lm->size[0], result);
  if ((b_result_tmp != input_sizes_idx_1) && ((b_result_tmp != 1) &&
       (input_sizes_idx_1 != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_result_tmp, input_sizes_idx_1, &v_emlrtECI);
  }

  if (varargin_1 + 1.0 > lm->size[0]) {
    F0g_tmp = 0;
    sizes_idx_1 = 0;
  } else {
    if ((int)(varargin_1 + 1.0) > lm->size[0]) {
      rtDynamicBoundsError((int)(varargin_1 + 1.0), 1, lm->size[0], &cc_emlrtBCI);
    }

    F0g_tmp = (int)(varargin_1 + 1.0) - 1;
    sizes_idx_1 = lm->size[0];
  }

  result_tmp = sizes_idx_1 - F0g_tmp;
  result[1] = result_tmp;
  indexShapeCheck(lm->size[0], result);
  emxInit_real_T(&DV, 2);
  dynamic_size_checks(W, r, W->size[0], r->size[0]);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = W->size[0];
  b_W->size[1] = W->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = W->size[0] * W->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = W_data[i];
  }

  n = c_W->size[0] * c_W->size[1];
  c_W->size[0] = r->size[0];
  c_W->size[1] = r->size[1];
  emxEnsureCapacity_real_T(c_W, n);
  b_W_data = c_W->data;
  n = r->size[0] * r->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = r1[i];
  }

  mtimes(b_W, c_W, DV);
  DV_data = DV->data;
  n = DV->size[0] * DV->size[1];
  for (i = 0; i < n; i++) {
    DV_data[i] /= s2;
  }

  emxInit_real_T(&r_V, 1);
  if (b_result_tmp == input_sizes_idx_1) {
    n = r_V->size[0];
    r_V->size[0] = (b_result_tmp + sizes_idx_1) - F0g_tmp;
    emxEnsureCapacity_real_T(r_V, n);
    A_WV_data = r_V->data;
    for (i = 0; i < b_result_tmp; i++) {
      A_WV_data[i] = lm_data[i] + lm_data[ll_size + i];
    }

    for (i = 0; i < result_tmp; i++) {
      A_WV_data[i + b_result_tmp] = lm_data[F0g_tmp + i];
    }
  } else {
    binary_expand_op_92(r_V, lm, b_result_tmp, ll_size, nx, F0g_tmp, sizes_idx_1);
    A_WV_data = r_V->data;
  }

  result_tmp = DV->size[0];
  if ((DV->size[0] != r_V->size[0]) && ((DV->size[0] != 1) && (r_V->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(DV->size[0], r_V->size[0], &u_emlrtECI);
  }

  /*  nw x G */
  if ((F0g->size[0] != r->size[0]) && ((F0g->size[0] != 1) && (r->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(F0g->size[0], r->size[0], &t_emlrtECI);
  }

  c_result_tmp = F0g->size[1];
  if ((F0g->size[1] != r->size[1]) && ((F0g->size[1] != 1) && (r->size[1] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(F0g->size[1], r->size[1], &s_emlrtECI);
  }

  if (n_x < 1.0) {
    b_result_tmp = 0;
  } else {
    if (lm->size[0] < 1) {
      rtDynamicBoundsError(1, 1, lm->size[0], &bc_emlrtBCI);
    }

    if ((int)n_x > lm->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, lm->size[0], &ac_emlrtBCI);
    }

    b_result_tmp = (int)n_x;
  }

  result[1] = b_result_tmp;
  indexShapeCheck(lm->size[0], result);
  emxInit_real_T(&b_r_V, 2);
  if ((F0g->size[0] == r->size[0]) && (F0g->size[1] == r->size[1])) {
    nx = W->size[0] * W->size[1];
    W->size[0] = F0g->size[0];
    W->size[1] = F0g->size[1];
    emxEnsureCapacity_real_T(W, nx);
    W_data = W->data;
    n = F0g->size[0] * F0g->size[1];
    for (i = 0; i < n; i++) {
      W_data[i] = F0g_data[i] * r1[i];
    }
  } else {
    binary_expand_op_91(W, F0g, r);
  }

  dynamic_size_checks(xb, W, xb->size[0], W->size[0]);
  nx = c_W->size[0] * c_W->size[1];
  c_W->size[0] = xb->size[0];
  c_W->size[1] = xb->size[1];
  emxEnsureCapacity_real_T(c_W, nx);
  b_W_data = c_W->data;
  n = xb->size[0] * xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    b_W_data[i] = xb_data[i];
  }

  mtimes(c_W, W, b_r_V);
  r_V_data = b_r_V->data;
  n = b_r_V->size[0] * b_r_V->size[1];
  for (i = 0; i < n; i++) {
    r_V_data[i] /= s2;
  }

  ll_size = b_r_V->size[0];
  if ((b_r_V->size[0] != b_result_tmp) && ((b_r_V->size[0] != 1) &&
       (b_result_tmp != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], b_result_tmp, &p_emlrtECI);
  }

  if (n_x < 1.0) {
    input_sizes_idx_1 = 0;
  } else {
    if (b0_m->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b0_m->size[0], &yb_emlrtBCI);
    }

    if ((int)n_x > b0_m->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, b0_m->size[0], &xb_emlrtBCI);
    }

    input_sizes_idx_1 = (int)n_x;
  }

  result[1] = input_sizes_idx_1;
  indexShapeCheck(b0_m->size[0], result);
  if (n_x + 1.0 > varargin_1) {
    sizes_idx_1 = 0;
    n = 0;
  } else {
    if (((int)n_x + 1 < 1) || ((int)n_x + 1 > b0_m->size[0])) {
      rtDynamicBoundsError((int)n_x + 1, 1, b0_m->size[0], &wb_emlrtBCI);
    }

    sizes_idx_1 = (int)n_x;
    if (((int)varargin_1 < 1) || ((int)varargin_1 > b0_m->size[0])) {
      rtDynamicBoundsError((int)varargin_1, 1, b0_m->size[0], &vb_emlrtBCI);
    }

    n = (int)varargin_1;
  }

  nx = n - sizes_idx_1;
  result[1] = nx;
  indexShapeCheck(b0_m->size[0], result);
  if ((input_sizes_idx_1 != nx) && ((input_sizes_idx_1 != 1) && (nx != 1))) {
    emlrtDimSizeImpxCheckR2021b(input_sizes_idx_1, nx, &r_emlrtECI);
  }

  emxInit_real_T(&r3, 1);
  if (input_sizes_idx_1 == nx) {
    n = r3->size[0];
    r3->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(r3, n);
    b_W_data = r3->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_W_data[i] = b0_m_data[i] - b0_m_data[sizes_idx_1 + i];
    }
  } else {
    binary_expand_op_90(r3, b0_m, input_sizes_idx_1, sizes_idx_1, n);
  }

  sizes_idx_1 = fus->size[0];
  if ((fus->size[0] != r3->size[0]) && ((fus->size[0] != 1) && (r3->size[0] != 1)))
  {
    emlrtDimSizeImpxCheckR2021b(fus->size[0], r3->size[0], &q_emlrtECI);
  }

  if (b_r_V->size[0] == b_result_tmp) {
    n = b_r_V->size[1];
    for (i = 0; i < n; i++) {
      for (i1 = 0; i1 < ll_size; i1++) {
        r_V_data[i1 + b_r_V->size[0] * i] += lm_data[i1];
      }
    }
  } else {
    binary_expand_op_89(b_r_V, lm, b_result_tmp);
    r_V_data = b_r_V->data;
  }

  if (fus->size[0] == r3->size[0]) {
    nx = r3->size[0];
    r3->size[0] = fus->size[0];
    emxEnsureCapacity_real_T(r3, nx);
    b_W_data = r3->data;
    for (i = 0; i < sizes_idx_1; i++) {
      b_W_data[i] *= fus_data[i];
    }
  } else {
    c_times(r3, fus);
    b_W_data = r3->data;
  }

  n = b_r_V->size[0];
  if ((b_r_V->size[0] != r3->size[0]) && ((b_r_V->size[0] != 1) && (r3->size[0]
        != 1))) {
    emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], r3->size[0], &p_emlrtECI);
  }

  if (b_r_V->size[0] == r3->size[0]) {
    nx = b_r_V->size[1];
    for (i = 0; i < nx; i++) {
      for (i1 = 0; i1 < n; i1++) {
        r_V_data[i1 + b_r_V->size[0] * i] += b_W_data[i1];
      }
    }
  } else {
    binary_expand_op_55(b_r_V, r3);
    r_V_data = b_r_V->data;
  }

  /*  n_x x G */
  nx = r2->size[0] * r2->size[1];
  r2->size[0] = r->size[0];
  r2->size[1] = r->size[1];
  emxEnsureCapacity_real_T(r2, nx);
  b_W_data = r2->data;
  nx = r->size[0] * r->size[1];
  for (i = 0; i < nx; i++) {
    varargin_1 = r1[i];
    b_W_data[i] = varargin_1 * varargin_1;
  }

  d_sum(r2, yy_data, result);
  b_loop_ub = result[1];
  for (i = 0; i < b_loop_ub; i++) {
    yy_data[i] /= s2;
  }

  /*  1 x G */
  emxInit_real_T(&zW, 2);
  if (DV->size[0] == r_V->size[0]) {
    nx = A_WW->size[1];
    n = W->size[0] * W->size[1];
    W->size[0] = A_WW->size[1];
    input_sizes_idx_1 = A_WW->size[0];
    W->size[1] = A_WW->size[0];
    emxEnsureCapacity_real_T(W, n);
    W_data = W->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (i1 = 0; i1 < nx; i1++) {
        W_data[i1 + W->size[0] * i] = A_WW_data[i + A_WW->size[0] * i1];
      }
    }

    n = c_W->size[0] * c_W->size[1];
    c_W->size[0] = DV->size[0];
    nx = DV->size[1];
    c_W->size[1] = DV->size[1];
    emxEnsureCapacity_real_T(c_W, n);
    b_W_data = c_W->data;
    for (i = 0; i < nx; i++) {
      for (i1 = 0; i1 < result_tmp; i1++) {
        b_W_data[i1 + c_W->size[0] * i] = DV_data[i1 + DV->size[0] * i] +
          A_WV_data[i1];
      }
    }

    b_mldivide(W, c_W, zW);
    zW_data = zW->data;
  } else {
    binary_expand_op_87(zW, A_WW, DV, r_V);
    zW_data = zW->data;
  }

  /*  nw x G */
  nx = b_lam->size[0];
  b_lam->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_lam, nx);
  b_W_data = b_lam->data;
  for (i = 0; i < loop_ub; i++) {
    b_W_data[i] = lam_data[i];
  }

  b_diag(b_lam, W);
  if ((loop_ub != fus->size[0]) && ((loop_ub != 1) && (fus->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(loop_ub, fus->size[0], &o_emlrtECI);
  }

  if (loop_ub == fus->size[0]) {
    for (i = 0; i < loop_ub; i++) {
      lam_data[i] += fus_data[i];
    }

    nx = lam->size[0];
    lam->size[0] = loop_ub;
    emxEnsureCapacity_real_T(lam, nx);
    b_diag(lam, DV);
  } else {
    binary_expand_op_86(DV, lam, loop_ub, fus);
  }

  /*  beta_d's own prior precision: the diagonal prior's plus the regime-difference prior's */
  dynamic_size_checks(F0g, U_xb, F0g->size[0], U_xb->size[0]);
  nx = c_W->size[0] * c_W->size[1];
  c_W->size[0] = F0g->size[0];
  c_W->size[1] = F0g->size[1];
  emxEnsureCapacity_real_T(c_W, nx);
  b_W_data = c_W->data;
  nx = F0g->size[0] * F0g->size[1] - 1;
  for (i = 0; i <= nx; i++) {
    b_W_data[i] = F0g_data[i];
  }

  nx = b_W->size[0] * b_W->size[1];
  b_W->size[0] = U_xb->size[0];
  b_W->size[1] = U_xb->size[1];
  emxEnsureCapacity_real_T(b_W, nx);
  DV_data = b_W->data;
  n = U_xb->size[0] * U_xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = U_xb_data[i];
  }

  mtimes(c_W, b_W, r);
  nx = r->size[0] * r->size[1];
  b_computeDimsData(F0g->size[1], n_x, n_x);
  n = r->size[0];
  if (r->size[1] > r->size[0]) {
    n = r->size[1];
  }

  if (nx >= n) {
    n = nx;
  }

  if (F0g->size[1] > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  input_sizes_idx_1 = F0g->size[1] * (int)n_x * (int)n_x;
  if (input_sizes_idx_1 != nx) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  b_F0g[0] = F0g->size[1];
  F0g_tmp = (int)n_x;
  A_WV = *r;
  c_F0g[0] = b_F0g[0];
  c_F0g[1] = (int)n_x;
  c_F0g[2] = (int)n_x;
  A_WV.size = &c_F0g[0];
  A_WV.numDimensions = 3;
  emxInit_real_T(&b_A_WV, 3);
  b_permute(&A_WV, b_A_WV);
  A_WV_data = b_A_WV->data;

  /*  xb'*diag(F0)*xb, n_x x n_x x G */
  n = r2->size[0] * r2->size[1];
  r2->size[0] = F0g->size[0];
  r2->size[1] = F0g->size[1];
  emxEnsureCapacity_real_T(r2, n);
  b_W_data = r2->data;
  n = F0g->size[0] * F0g->size[1];
  for (i = 0; i < n; i++) {
    varargin_1 = F0g_data[i];
    b_W_data[i] = varargin_1 * varargin_1;
  }

  dynamic_size_checks(r2, U_xb, F0g->size[0], U_xb->size[0]);
  n = b_W->size[0] * b_W->size[1];
  b_W->size[0] = U_xb->size[0];
  b_W->size[1] = U_xb->size[1];
  emxEnsureCapacity_real_T(b_W, n);
  DV_data = b_W->data;
  n = U_xb->size[0] * U_xb->size[1] - 1;
  for (i = 0; i <= n; i++) {
    DV_data[i] = U_xb_data[i];
  }

  mtimes(r2, b_W, r);
  emxFree_real_T(&r2);
  n = r->size[0] * r->size[1];
  b_computeDimsData(F0g->size[1], n_x, n_x);
  nx = r->size[0];
  if (r->size[1] > r->size[0]) {
    nx = r->size[1];
  }

  if (n >= nx) {
    nx = n;
  }

  if (F0g->size[1] > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if (input_sizes_idx_1 != n) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  b_F0g[0] = F0g->size[1];
  A_WV = *r;
  d_F0g[0] = b_F0g[0];
  d_F0g[1] = F0g_tmp;
  d_F0g[2] = F0g_tmp;
  A_WV.size = &d_F0g[0];
  A_WV.numDimensions = 3;
  emxInit_real_T(&A_VV, 3);
  b_permute(&A_WV, A_VV);
  A_VV_data = A_VV->data;

  /*  xb'*diag(F0.^2)*xb */
  emxInit_real_T(&b_A_VV, 3);
  emxInit_real_T(&c_A_WV, 3);
  if (Z->size[1] > 0) {
    emxInit_real_T(&r4, 3);
    permute(xb, r4);
    b_W_data = r4->data;
    nx = Z->size[0];
    if ((Z->size[0] != r4->size[0]) && ((Z->size[0] != 1) && (r4->size[0] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(Z->size[0], r4->size[0], &n_emlrtECI);
    }

    emxInit_real_T(&r5, 3);
    if (Z->size[0] == r4->size[0]) {
      b_F0g[0] = Z->size[0];
      input_sizes_idx_1 = Z->size[1];
      n = r5->size[0] * r5->size[1] * r5->size[2];
      r5->size[0] = Z->size[0];
      r5->size[1] = Z->size[1];
      sizes_idx_1 = r4->size[2];
      r5->size[2] = r4->size[2];
      emxEnsureCapacity_real_T(r5, n);
      DV_data = r5->data;
      for (i = 0; i < sizes_idx_1; i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          for (j = 0; j < nx; j++) {
            DV_data[(j + r5->size[0] * i1) + r5->size[0] * r5->size[1] * i] =
              Z_data[j + b_F0g[0] * i1] * b_W_data[j + r4->size[0] * i];
          }
        }
      }
    } else {
      binary_expand_op_45(r5, Z, r4);
    }

    emxFree_real_T(&r4);
    varargin_1 = (double)Z->size[1] * n_x;
    n = r5->size[0] * r5->size[1] * r5->size[2];
    assertValidSizeArg(F0g->size[0]);
    assertValidSizeArg(varargin_1);
    nx = r5->size[0];
    if (r5->size[1] > r5->size[0]) {
      nx = r5->size[1];
    }

    if (r5->size[2] > nx) {
      nx = r5->size[2];
    }

    if (n >= nx) {
      nx = n;
    }

    if (F0g->size[0] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)varargin_1 > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)varargin_1 < 0) {
      x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
    }

    if (F0g->size[0] * (int)varargin_1 != n) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }

    /*  per-obs Z_t*xb_t' */
    result[0] = F0g->size[0];
    A_WV = *r5;
    b_result[0] = result[0];
    b_result[1] = (int)varargin_1;
    A_WV.size = &b_result[0];
    A_WV.numDimensions = 2;
    dynamic_size_checks(F0g, &A_WV, F0g->size[0], F0g->size[0]);
    result[0] = F0g->size[0];
    nx = c_W->size[0] * c_W->size[1];
    c_W->size[0] = F0g->size[0];
    c_W->size[1] = F0g->size[1];
    emxEnsureCapacity_real_T(c_W, nx);
    b_W_data = c_W->data;
    n = F0g->size[0] * F0g->size[1] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = F0g_data[i];
    }

    A_WV = *r5;
    c_result[0] = result[0];
    c_result[1] = (int)varargin_1;
    A_WV.size = &c_result[0];
    A_WV.numDimensions = 2;
    mtimes(c_W, &A_WV, r);
    r5->data = A_WV.data;
    emxFree_real_T(&r5);
    n = r->size[0] * r->size[1];
    b_computeDimsData(F0g->size[1], Z->size[1], n_x);
    nx = r->size[0];
    if (r->size[1] > r->size[0]) {
      nx = r->size[1];
    }

    if (n >= nx) {
      nx = n;
    }

    if (F0g->size[1] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if (Z->size[1] > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if ((int)n_x > nx) {
      r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }

    if (F0g->size[1] * Z->size[1] * (int)n_x != n) {
      q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
    }

    b_F0g[0] = F0g->size[1];
    b_F0g[1] = Z->size[1];
    A_WV = *r;
    e_F0g[0] = b_F0g[0];
    e_F0g[1] = b_F0g[1];
    e_F0g[2] = F0g_tmp;
    A_WV.size = &e_F0g[0];
    A_WV.numDimensions = 3;
    b_permute(&A_WV, b_A_VV);
    nx = c_A_WV->size[0] * c_A_WV->size[1] * c_A_WV->size[2];
    c_A_WV->size[0] = b_A_WV->size[0];
    c_A_WV->size[1] = b_A_WV->size[1];
    c_A_WV->size[2] = b_A_WV->size[2];
    emxEnsureCapacity_real_T(c_A_WV, nx);
    b_W_data = c_A_WV->data;
    n = b_A_WV->size[0] * b_A_WV->size[1] * b_A_WV->size[2] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = A_WV_data[i];
    }

    cat(c_A_WV, b_A_VV, b_A_WV);
    A_WV_data = b_A_WV->data;

    /*  [xb; Z]'*diag(F0)*xb, nw x n_x x G */
  }

  b_result_tmp = b_A_WV->size[0] * b_A_WV->size[1] * b_A_WV->size[2];
  for (i = 0; i < b_result_tmp; i++) {
    A_WV_data[i] /= s2;
  }

  if (n_x < 1.0) {
    nx = 0;
    input_sizes_idx_1 = 0;
  } else {
    if (b_A_WV->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b_A_WV->size[0], &ub_emlrtBCI);
    }

    if ((int)n_x > b_A_WV->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, b_A_WV->size[0], &tb_emlrtBCI);
    }

    nx = F0g_tmp;
    if (b_A_WV->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b_A_WV->size[0], &sb_emlrtBCI);
    }

    if ((int)n_x > b_A_WV->size[0]) {
      rtDynamicBoundsError((int)n_x, 1, b_A_WV->size[0], &rb_emlrtBCI);
    }

    input_sizes_idx_1 = F0g_tmp;
  }

  n = c_A_WV->size[0] * c_A_WV->size[1] * c_A_WV->size[2];
  c_A_WV->size[0] = nx;
  sizes_idx_1 = b_A_WV->size[1];
  c_A_WV->size[1] = b_A_WV->size[1];
  ll_size = b_A_WV->size[2];
  c_A_WV->size[2] = b_A_WV->size[2];
  emxEnsureCapacity_real_T(c_A_WV, n);
  b_W_data = c_A_WV->data;
  for (i = 0; i < ll_size; i++) {
    for (i1 = 0; i1 < sizes_idx_1; i1++) {
      for (j = 0; j < nx; j++) {
        b_W_data[(j + c_A_WV->size[0] * i1) + c_A_WV->size[0] * c_A_WV->size[1] *
          i] = A_WV_data[(j + b_A_WV->size[0] * i1) + b_A_WV->size[0] *
          b_A_WV->size[1] * i];
      }
    }
  }

  bsxfun(c_A_WV, W, b_A_VV);
  b_W_data = b_A_VV->data;
  emxFree_real_T(&c_A_WV);
  b_F0g[0] = input_sizes_idx_1;
  b_F0g[1] = b_A_WV->size[1];
  b_F0g[2] = b_A_WV->size[2];
  rtSubAssignSizeCheck(&b_F0g[0], 3, &b_A_VV->size[0], 3, &m_emlrtECI);
  b_F0g[0] = input_sizes_idx_1;
  b_F0g[1] = b_A_WV->size[1];
  for (i = 0; i < ll_size; i++) {
    for (i1 = 0; i1 < sizes_idx_1; i1++) {
      for (j = 0; j < input_sizes_idx_1; j++) {
        A_WV_data[(j + b_A_WV->size[0] * i1) + b_A_WV->size[0] * b_A_WV->size[1]
          * i] = b_W_data[(j + input_sizes_idx_1 * i1) + input_sizes_idx_1 *
          b_F0g[1] * i];
      }
    }
  }

  /*  prior cross-precision between beta1 and beta_d (bsxfun rather than implicit expansion so this also runs in Octave) */
  n = b_A_VV->size[0] * b_A_VV->size[1] * b_A_VV->size[2];
  b_A_VV->size[0] = A_VV->size[0];
  b_A_VV->size[1] = A_VV->size[1];
  b_A_VV->size[2] = A_VV->size[2];
  emxEnsureCapacity_real_T(b_A_VV, n);
  b_W_data = b_A_VV->data;
  n = A_VV->size[0] * A_VV->size[1] * A_VV->size[2];
  for (i = 0; i < n; i++) {
    b_W_data[i] = A_VV_data[i] / s2;
  }

  bsxfun(b_A_VV, DV, A_VV);
  A_VV_data = A_VV->data;
  emxFree_real_T(&b_A_VV);
  varargin_1 = n_x * (double)F0g->size[1];
  assertValidSizeArg(nw);
  assertValidSizeArg(varargin_1);
  n = b_A_WV->size[0];
  if (b_A_WV->size[1] > b_A_WV->size[0]) {
    n = b_A_WV->size[1];
  }

  if (b_A_WV->size[2] > n) {
    n = b_A_WV->size[2];
  }

  if (b_result_tmp >= n) {
    n = b_result_tmp;
  }

  if ((int)nw > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)varargin_1 > n) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)varargin_1 < 0) {
    x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
  }

  if ((int)nw * (int)varargin_1 != b_result_tmp) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  result_tmp = (int)nw;
  result[0] = (int)nw;
  result[1] = (int)varargin_1;
  nx = A_WW->size[1];
  n = W->size[0] * W->size[1];
  W->size[0] = A_WW->size[1];
  input_sizes_idx_1 = A_WW->size[0];
  W->size[1] = A_WW->size[0];
  emxEnsureCapacity_real_T(W, n);
  W_data = W->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < nx; i1++) {
      W_data[i1 + W->size[0] * i] = A_WW_data[i + A_WW->size[0] * i1];
    }
  }

  emxFree_real_T(&A_WW);
  A_WV = *b_A_WV;
  d_result[0] = result[0];
  d_result[1] = result[1];
  A_WV.size = &d_result[0];
  A_WV.numDimensions = 2;
  b_mldivide(W, &A_WV, r);
  r1 = r->data;
  b_A_WV->data = A_WV.data;
  emxFree_real_T(&b_A_WV);
  n = r->size[0] * r->size[1];
  b_computeDimsData(nw, n_x, F0g->size[1]);
  nx = r->size[0];
  if (r->size[1] > r->size[0]) {
    nx = r->size[1];
  }

  if (n >= nx) {
    nx = n;
  }

  if ((int)nw > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)n_x > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if (F0g->size[1] > nx) {
    r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }

  if ((int)nw * (int)n_x * F0g->size[1] != n) {
    q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
  }

  /*  L'\A_WV for every candidate in one solve */
  ll_size = F0g->size[1];
  for (i = 0; i < c_result_tmp; i++) {
    ll_data[i] = rtMinusInf;
  }

  if (F0g->size[1] - 1 >= 0) {
    b_F0g[0] = result_tmp;
    b_F0g[1] = F0g_tmp;
    c_loop_ub = F0g_tmp;
  }

  for (j = 0; j < c_result_tmp; j++) {
    if (j + 1 > c_result_tmp) {
      rtDynamicBoundsError(j + 1, 1, c_result_tmp, &qb_emlrtBCI);
    }

    n = W->size[0] * W->size[1];
    W->size[0] = result_tmp;
    W->size[1] = F0g_tmp;
    emxEnsureCapacity_real_T(W, n);
    W_data = W->data;
    for (i = 0; i < c_loop_ub; i++) {
      for (i1 = 0; i1 < result_tmp; i1++) {
        W_data[i1 + W->size[0] * i] = r1[(i1 + b_F0g[0] * i) + b_F0g[0] * b_F0g
          [1] * j];
      }
    }

    if (j + 1 > A_VV->size[2]) {
      rtDynamicBoundsError(j + 1, 1, A_VV->size[2], &pb_emlrtBCI);
    }

    dynamic_size_checks(W, W, (int)nw, (int)nw);
    n = b_W->size[0] * b_W->size[1];
    b_W->size[0] = W->size[0];
    b_W->size[1] = W->size[1];
    emxEnsureCapacity_real_T(b_W, n);
    DV_data = b_W->data;
    n = W->size[0] * W->size[1] - 1;
    for (i = 0; i <= n; i++) {
      DV_data[i] = W_data[i];
    }

    n = c_W->size[0] * c_W->size[1];
    c_W->size[0] = W->size[0];
    c_W->size[1] = W->size[1];
    emxEnsureCapacity_real_T(c_W, n);
    b_W_data = c_W->data;
    n = W->size[0] * W->size[1] - 1;
    for (i = 0; i <= n; i++) {
      b_W_data[i] = W_data[i];
    }

    mtimes(b_W, c_W, DV);
    nx = A_VV->size[0];
    if ((A_VV->size[0] != DV->size[0]) && ((A_VV->size[0] != 1) && (DV->size[0]
          != 1))) {
      emlrtDimSizeImpxCheckR2021b(A_VV->size[0], DV->size[0], &l_emlrtECI);
    }

    input_sizes_idx_1 = A_VV->size[1];
    if ((A_VV->size[1] != DV->size[1]) && ((A_VV->size[1] != 1) && (DV->size[1]
          != 1))) {
      emlrtDimSizeImpxCheckR2021b(A_VV->size[1], DV->size[1], &k_emlrtECI);
    }

    if ((A_VV->size[0] == DV->size[0]) && (A_VV->size[1] == DV->size[1])) {
      n = DV->size[0] * DV->size[1];
      DV->size[0] = A_VV->size[0];
      DV->size[1] = A_VV->size[1];
      emxEnsureCapacity_real_T(DV, n);
      DV_data = DV->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        for (i1 = 0; i1 < nx; i1++) {
          DV_data[i1 + DV->size[0] * i] = A_VV_data[(i1 + A_VV->size[0] * i) +
            A_VV->size[0] * A_VV->size[1] * j] - DV_data[i1 + DV->size[0] * i];
        }
      }
    } else {
      binary_expand_op_84(DV, A_VV, j);
      DV_data = DV->data;
    }

    nx = DV->size[0];
    input_sizes_idx_1 = DV->size[1];
    if ((DV->size[0] != DV->size[1]) && ((DV->size[0] != 1) && (DV->size[1] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(DV->size[0], DV->size[1], &j_emlrtECI);
    }

    if ((DV->size[0] != DV->size[1]) && ((DV->size[1] != 1) && (DV->size[0] != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(DV->size[1], DV->size[0], &i_emlrtECI);
    }

    if (DV->size[0] == DV->size[1]) {
      n = c_W->size[0] * c_W->size[1];
      c_W->size[0] = DV->size[0];
      c_W->size[1] = DV->size[1];
      emxEnsureCapacity_real_T(c_W, n);
      b_W_data = c_W->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        for (i1 = 0; i1 < nx; i1++) {
          b_W_data[i1 + c_W->size[0] * i] = (DV_data[i1 + DV->size[0] * i] +
            DV_data[i + DV->size[0] * i1]) / 2.0;
        }
      }

      n = DV->size[0] * DV->size[1];
      DV->size[0] = nx;
      DV->size[1] = input_sizes_idx_1;
      emxEnsureCapacity_real_T(DV, n);
      DV_data = DV->data;
      n = c_W->size[0] * c_W->size[1];
      for (i = 0; i < n; i++) {
        DV_data[i] = b_W_data[i];
      }
    } else {
      binary_expand_op_83(DV);
    }

    n = chol(DV, &sizes_idx_1);
    DV_data = DV->data;
    if ((sizes_idx_1 > DV->size[0]) || (sizes_idx_1 > DV->size[1])) {
      eb_rtErrorWithMessageID(cb_emlrtRTEI.fName, cb_emlrtRTEI.lineNo);
    }

    if (sizes_idx_1 < 1) {
      sizes_idx_1 = 0;
    }

    if (n <= 0) {
      if (j + 1 > b_r_V->size[1]) {
        rtDynamicBoundsError(j + 1, 1, b_r_V->size[1], &ob_emlrtBCI);
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &nb_emlrtBCI);
      }

      input_sizes_idx_1 = zW->size[0];
      n = lam->size[0];
      lam->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(lam, n);
      lam_data = lam->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        lam_data[i] = zW_data[i + zW->size[0] * j];
      }

      b_dynamic_size_checks(W, lam, (int)nw, zW->size[0]);
      b_mtimes(W, lam, r_V);
      nx = b_r_V->size[0];
      if ((b_r_V->size[0] != r_V->size[0]) && ((b_r_V->size[0] != 1) &&
           (r_V->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b_r_V->size[0], r_V->size[0], &h_emlrtECI);
      }

      if (b_r_V->size[0] == r_V->size[0]) {
        n = c_W->size[0] * c_W->size[1];
        c_W->size[0] = sizes_idx_1;
        c_W->size[1] = sizes_idx_1;
        emxEnsureCapacity_real_T(c_W, n);
        b_W_data = c_W->data;
        for (i = 0; i < sizes_idx_1; i++) {
          for (i1 = 0; i1 < sizes_idx_1; i1++) {
            b_W_data[i1 + c_W->size[0] * i] = DV_data[i + DV->size[0] * i1];
          }
        }

        n = r_V->size[0];
        r_V->size[0] = b_r_V->size[0];
        emxEnsureCapacity_real_T(r_V, n);
        A_WV_data = r_V->data;
        for (i = 0; i < nx; i++) {
          A_WV_data[i] = r_V_data[i + b_r_V->size[0] * j] - A_WV_data[i];
        }

        mldivide(c_W, r_V, lm);
        lm_data = lm->data;
      } else {
        binary_expand_op_82(lm, DV, sizes_idx_1 - 1, sizes_idx_1 - 1, b_r_V, j,
                            r_V);
        lm_data = lm->data;
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &mb_emlrtBCI);
      }

      n = r_V->size[0];
      r_V->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(r_V, n);
      A_WV_data = r_V->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        A_WV_data[i] = zW_data[i + zW->size[0] * j];
      }

      if (j + 1 > zW->size[1]) {
        rtDynamicBoundsError(j + 1, 1, zW->size[1], &lb_emlrtBCI);
      }

      n = lam->size[0];
      lam->size[0] = zW->size[0];
      emxEnsureCapacity_real_T(lam, n);
      lam_data = lam->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        lam_data[i] = zW_data[i + zW->size[0] * j];
      }

      c_dynamic_size_checks(r_V, lam, zW->size[0], zW->size[0]);
      c_dynamic_size_checks(lm, lm, lm->size[0], lm->size[0]);
      for (i = 0; i < sizes_idx_1; i++) {
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          DV_data[i1 + sizes_idx_1 * i] = DV_data[i1 + DV->size[0] * i];
        }
      }

      n = DV->size[0] * DV->size[1];
      DV->size[0] = sizes_idx_1;
      DV->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(DV, n);
      diag(DV, r3);
      c_log(r3);
      if (j + 1 > b_loop_ub) {
        rtDynamicBoundsError(j + 1, 1, b_loop_ub, &mc_emlrtBCI);
      }

      if (j + 1 > c_result_tmp) {
        rtDynamicBoundsError(j + 1, 1, c_result_tmp, &nc_emlrtBCI);
      }

      n = b_lam->size[0];
      b_lam->size[0] = lm->size[0];
      emxEnsureCapacity_real_T(b_lam, n);
      b_W_data = b_lam->data;
      n = lm->size[0] - 1;
      for (i = 0; i <= n; i++) {
        b_W_data[i] = lm_data[i];
      }

      ll_data[j] = (-sum(r3) - 0.5 * yy_data[j]) + 0.5 * (d_mtimes(r_V, lam) +
        d_mtimes(b_lam, lm));
    }
  }

  emxFree_real_T(&c_W);
  emxFree_real_T(&b_W);
  emxFree_real_T(&r_V);
  emxFree_real_T(&b_lam);
  emxFree_real_T(&r3);
  emxFree_real_T(&r);
  emxFree_real_T(&A_VV);
  emxFree_real_T(&DV);
  emxFree_real_T(&zW);
  emxFree_real_T(&b_r_V);
  emxFree_real_T(&W);
  emxFree_real_T(&lm);
  emxFree_real_T(&lam);
  return ll_size;
}

static int d_plus(double in1_data[], const double in2_data[], const int
                  *in2_size, const double in3_data[], const int *in3_size)
{
  int i;
  int in1_size;
  int stride_0_0;
  int stride_1_0;
  if (*in3_size == 1) {
    in1_size = *in2_size;
  } else {
    in1_size = *in3_size;
  }

  stride_0_0 = (*in2_size != 1);
  stride_1_0 = (*in3_size != 1);
  for (i = 0; i < in1_size; i++) {
    in1_data[i] = in2_data[i * stride_0_0] + in3_data[i * stride_1_0];
  }

  return in1_size;
}

static void d_times(emxArray_real_T *in1, const emxArray_real_T *in2, const
                    emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[i * stride_0_0] * in3_data[i * stride_1_0];
  }
}

void BLP_gibbs_regimes_core(const emxArray_real_T *endogenous_variables, const
  emxArray_real_T *shock_series, const emxArray_real_T *regime_indicator, const
  c_struct_T *opts, b_struct_T *out)
{
  static rtBoundsCheckInfo ad_emlrtBCI = { 416,/* lineNo */
    "threshold_grid_prctile",          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 653,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ag_emlrtBCI = { 727,/* lineNo */
    "b0_m_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ah_emlrtBCI = { 568,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ai_emlrtBCI = { 844,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo aj_emlrtBCI = { 1040,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ak_emlrtBCI = { 1053,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo al_emlrtBCI = { 1000,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo am_emlrtBCI = { 969,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo an_emlrtBCI = { 933,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ao_emlrtBCI = { 851,/* lineNo */
    "x_raw_base",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ap_emlrtBCI = { 915,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo aq_emlrtBCI = { 1129,/* lineNo */
    "irfdiffmm",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ar_emlrtBCI = { 410,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 431,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 589,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 655,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bg_emlrtBCI = { 726,/* lineNo */
    "b0_m_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bh_emlrtBCI = { 568,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bi_emlrtBCI = { 925,/* lineNo */
    "b0_m_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bj_emlrtBCI = { 1040,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bk_emlrtBCI = { 1053,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bl_emlrtBCI = { 998,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bm_emlrtBCI = { 971,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bn_emlrtBCI = { 933,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bo_emlrtBCI = { 864,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bp_emlrtBCI = { 916,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo bq_emlrtBCI = { 1131,/* lineNo */
    "corrmm",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo br_emlrtBCI = { 410,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 431,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 589,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 655,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cg_emlrtBCI = { 726,/* lineNo */
    "b0_m_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ch_emlrtBCI = { 568,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ci_emlrtBCI = { 925,/* lineNo */
    "b0_m_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cj_emlrtBCI = { 1040,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ck_emlrtBCI = { 1051,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cl_emlrtBCI = { 998,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cm_emlrtBCI = { 972,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cn_emlrtBCI = { 933,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo co_emlrtBCI = { 864,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cp_emlrtBCI = { 916,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cq_emlrtBCI = { 1132,/* lineNo */
    "corr5mm",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo cr_emlrtBCI = { 410,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 432,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 589,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 657,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dg_emlrtBCI = { 731,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dh_emlrtBCI = { 568,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo di_emlrtBCI = { 926,/* lineNo */
    "b0_v_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dj_emlrtBCI = { 1044,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dk_emlrtBCI = { 1051,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dl_emlrtBCI = { 997,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dm_emlrtBCI = { 972,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dn_emlrtBCI = { 933,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo do_emlrtBCI = { 864,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dp_emlrtBCI = { 916,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dq_emlrtBCI = { 1133,/* lineNo */
    "corr2mm",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo dr_emlrtBCI = { 402,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 432,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 589,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 657,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo eg_emlrtBCI = { 732,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo eh_emlrtBCI = { 570,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ei_emlrtBCI = { 926,/* lineNo */
    "b0_v_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ej_emlrtBCI = { 1048,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ek_emlrtBCI = { 1051,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo el_emlrtBCI = { 997,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo em_emlrtBCI = { 972,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo en_emlrtBCI = { 932,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo eo_emlrtBCI = { 872,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ep_emlrtBCI = { 916,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo eq_emlrtBCI = { 1134,/* lineNo */
    "corrhmm",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo er_emlrtBCI = { 402,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 568,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 591,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 664,/* lineNo */
    "F1_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fg_emlrtBCI = { 732,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fh_emlrtBCI = { 570,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fi_emlrtBCI = { 930,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fj_emlrtBCI = { 1053,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fk_emlrtBCI = { 1051,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fl_emlrtBCI = { 1020,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fm_emlrtBCI = { 969,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fn_emlrtBCI = { 932,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fo_emlrtBCI = { 872,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fp_emlrtBCI = { 915,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo fq_emlrtBCI = { 1136,/* lineNo */
    "thresholdmm",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 589,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 591,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 665,/* lineNo */
    "x_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gg_emlrtBCI = { 732,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gh_emlrtBCI = { 570,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gi_emlrtBCI = { 931,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gj_emlrtBCI = { 1062,/* lineNo */
    "logliks",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gk_emlrtBCI = { 1051,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gl_emlrtBCI = { 1020,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gm_emlrtBCI = { 969,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gn_emlrtBCI = { 932,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo go_emlrtBCI = { 874,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gp_emlrtBCI = { 915,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo gq_emlrtBCI = { 1111,/* lineNo */
    "logliks",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 614,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 591,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 716,/* lineNo */
    "m_ac",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hg_emlrtBCI = { 732,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hh_emlrtBCI = { 570,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hi_emlrtBCI = { 932,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hj_emlrtBCI = { 1059,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hk_emlrtBCI = { 1051,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hl_emlrtBCI = { 1020,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hm_emlrtBCI = { 967,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hn_emlrtBCI = { 932,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ho_emlrtBCI = { 874,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hp_emlrtBCI = { 915,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo hq_emlrtBCI = { 1112,/* lineNo */
    "logliks_star",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 614,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 591,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 716,/* lineNo */
    "b0_m_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ig_emlrtBCI = { 732,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ih_emlrtBCI = { 573,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ii_emlrtBCI = { 936,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ij_emlrtBCI = { 1059,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ik_emlrtBCI = { 1048,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo il_emlrtBCI = { 1020,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo im_emlrtBCI = { 967,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo in_emlrtBCI = { 931,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo io_emlrtBCI = { 877,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ip_emlrtBCI = { 915,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo iq_emlrtBCI = { 1148,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 610,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 591,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 717,/* lineNo */
    "sd_ac",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jg_emlrtBCI = { 731,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jh_emlrtBCI = { 573,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ji_emlrtBCI = { 937,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jj_emlrtBCI = { 1059,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jk_emlrtBCI = { 1048,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jl_emlrtBCI = { 1020,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jm_emlrtBCI = { 939,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jn_emlrtBCI = { 931,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jo_emlrtBCI = { 888,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jp_emlrtBCI = { 893,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo jq_emlrtBCI = { 1149,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 610,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 591,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 717,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kg_emlrtBCI = { 731,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kh_emlrtBCI = { 818,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ki_emlrtBCI = { 938,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kj_emlrtBCI = { 1059,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kk_emlrtBCI = { 1045,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kl_emlrtBCI = { 1020,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo km_emlrtBCI = { 939,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kn_emlrtBCI = { 931,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ko_emlrtBCI = { 889,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kp_emlrtBCI = { 893,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo kq_emlrtBCI = { 1150,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 610,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 585,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 717,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lg_emlrtBCI = { 731,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lh_emlrtBCI = { 818,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo li_emlrtBCI = { 949,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lj_emlrtBCI = { 1059,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lk_emlrtBCI = { 1045,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ll_emlrtBCI = { 1020,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lm_emlrtBCI = { 939,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ln_emlrtBCI = { 931,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lo_emlrtBCI = { 889,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lp_emlrtBCI = { 878,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo lq_emlrtBCI = { 1151,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 610,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 585,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 728,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mg_emlrtBCI = { 731,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mh_emlrtBCI = { 822,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mi_emlrtBCI = { 954,/* lineNo */
    "prmtr_point_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mj_emlrtBCI = { 1059,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mk_emlrtBCI = { 1044,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ml_emlrtBCI = { 1020,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mm_emlrtBCI = { 939,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mn_emlrtBCI = { 930,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mo_emlrtBCI = { 889,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mp_emlrtBCI = { 878,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo mq_emlrtBCI = { 1151,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 610,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 623,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 737,/* lineNo */
    "b0_v_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ng_emlrtBCI = { 660,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nh_emlrtBCI = { 822,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ni_emlrtBCI = { 963,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nj_emlrtBCI = { 1056,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nk_emlrtBCI = { 1044,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nl_emlrtBCI = { 1022,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nm_emlrtBCI = { 938,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nn_emlrtBCI = { 930,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo no_emlrtBCI = { 889,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo np_emlrtBCI = { 878,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo nq_emlrtBCI = { 1151,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 641,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 610,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 623,/* lineNo */
    "n_x_precomp",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 737,/* lineNo */
    "b0_v_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo og_emlrtBCI = { 660,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oh_emlrtBCI = { 823,/* lineNo */
    "x_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oi_emlrtBCI = { 964,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oj_emlrtBCI = { 1056,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ok_emlrtBCI = { 1044,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ol_emlrtBCI = { 1022,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo om_emlrtBCI = { 938,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo on_emlrtBCI = { 930,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oo_emlrtBCI = { 888,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo op_emlrtBCI = { 878,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo oq_emlrtBCI = { 1150,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 663,/* lineNo */
    "F0_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 608,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 624,/* lineNo */
    "x_raw_base",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 738,/* lineNo */
    "b0_m_base",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pg_emlrtBCI = { 653,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ph_emlrtBCI = { 823,/* lineNo */
    "x_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pi_emlrtBCI = { 982,/* lineNo */
    "sig2_store",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pj_emlrtBCI = { 1054,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pk_emlrtBCI = { 1044,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pl_emlrtBCI = { 1022,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pm_emlrtBCI = { 938,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pn_emlrtBCI = { 930,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo po_emlrtBCI = { 888,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pp_emlrtBCI = { 877,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo pq_emlrtBCI = { 1150,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 641,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 608,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 624,/* lineNo */
    "x_raw_base",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 729,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qg_emlrtBCI = { 653,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qh_emlrtBCI = { 830,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qi_emlrtBCI = { 982,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qj_emlrtBCI = { 1054,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qk_emlrtBCI = { 1041,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ql_emlrtBCI = { 1022,/* lineNo */
    "U_xb",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qm_emlrtBCI = { 938,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qn_emlrtBCI = { 845,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qo_emlrtBCI = { 888,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qp_emlrtBCI = { 877,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo qq_emlrtBCI = { 1149,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 394,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 596,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 633,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 729,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rg_emlrtBCI = { 577,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rh_emlrtBCI = { 830,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ri_emlrtBCI = { 982,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rj_emlrtBCI = { 1054,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rk_emlrtBCI = { 1041,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rl_emlrtBCI = { 1022,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rm_emlrtBCI = { 937,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rn_emlrtBCI = { 845,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ro_emlrtBCI = { 888,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rp_emlrtBCI = { 877,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo rq_emlrtBCI = { 1149,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 405,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 596,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 628,/* lineNo */
    "fus_hi",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sf_emlrtBCI = { 729,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sg_emlrtBCI = { 577,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sh_emlrtBCI = { 830,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo si_emlrtBCI = { 989,/* lineNo */
    "sig2_store",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sj_emlrtBCI = { 1054,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sk_emlrtBCI = { 1040,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sl_emlrtBCI = { 1022,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sm_emlrtBCI = { 937,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sn_emlrtBCI = { 845,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo so_emlrtBCI = { 884,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sp_emlrtBCI = { 877,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo sq_emlrtBCI = { 1148,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 411,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 628,/* lineNo */
    "xb",                              /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tf_emlrtBCI = { 729,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tg_emlrtBCI = { 577,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo th_emlrtBCI = { 838,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ti_emlrtBCI = { 1006,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tj_emlrtBCI = { 1054,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tk_emlrtBCI = { 1040,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tl_emlrtBCI = { 1022,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tm_emlrtBCI = { 937,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tn_emlrtBCI = { 845,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo to_emlrtBCI = { 884,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tp_emlrtBCI = { 853,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo tq_emlrtBCI = { 1148,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 411,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 628,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uf_emlrtBCI = { 728,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ug_emlrtBCI = { 577,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uh_emlrtBCI = { 838,/* lineNo */
    "x_tail_regime",                   /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ui_emlrtBCI = { 1006,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uj_emlrtBCI = { 1054,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uk_emlrtBCI = { 1008,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ul_emlrtBCI = { 1022,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo um_emlrtBCI = { 937,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo un_emlrtBCI = { 844,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uo_emlrtBCI = { 904,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo up_emlrtBCI = { 853,/* lineNo */
    "regime_indicator",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo uq_emlrtBCI = { 430,/* lineNo */
    "threshold_grid_pwidth",           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 412,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 648,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vf_emlrtBCI = { 728,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vg_emlrtBCI = { 577,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vh_emlrtBCI = { 842,/* lineNo */
    "F0_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vi_emlrtBCI = { 1030,/* lineNo */
    "corrg",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vj_emlrtBCI = { 1053,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vk_emlrtBCI = { 1008,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vl_emlrtBCI = { 986,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vm_emlrtBCI = { 936,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vn_emlrtBCI = { 844,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vo_emlrtBCI = { 904,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vp_emlrtBCI = { 1069,/* lineNo */
    "corrhg",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo vq_emlrtBCI = { 430,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 412,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 648,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wf_emlrtBCI = { 728,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wg_emlrtBCI = { 577,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wh_emlrtBCI = { 842,/* lineNo */
    "F0_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wi_emlrtBCI = { 1033,/* lineNo */
    "errors_hg",                       /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wj_emlrtBCI = { 1053,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wk_emlrtBCI = { 1000,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wl_emlrtBCI = { 986,/* lineNo */
    "fus_base",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wm_emlrtBCI = { 936,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wn_emlrtBCI = { 844,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wo_emlrtBCI = { 904,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wp_emlrtBCI = { 1090,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo wq_emlrtBCI = { 430,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 412,/* lineNo */
    "threshold_grid_width",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 652,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xf_emlrtBCI = { 728,/* lineNo */
    "b0_v_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xg_emlrtBCI = { 575,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xh_emlrtBCI = { 843,/* lineNo */
    "F1_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xi_emlrtBCI = { 1039,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xj_emlrtBCI = { 1053,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xk_emlrtBCI = { 1000,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xl_emlrtBCI = { 976,/* lineNo */
    "sign_restrictions",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xm_emlrtBCI = { 936,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xn_emlrtBCI = { 844,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xo_emlrtBCI = { 912,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xp_emlrtBCI = { 1122,/* lineNo */
    "thresholdmm_all",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo xq_emlrtBCI = { 430,/* lineNo */
    "threshold_grid_p",                /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 416,/* lineNo */
    "threshold_grid",                  /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 598,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 653,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yf_emlrtBCI = { 727,/* lineNo */
    "b0_m_bh",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yg_emlrtBCI = { 575,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yh_emlrtBCI = { 843,/* lineNo */
    "F1_base",                         /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yi_emlrtBCI = { 1040,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yj_emlrtBCI = { 1053,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yk_emlrtBCI = { 1000,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yl_emlrtBCI = { 967,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo ym_emlrtBCI = { 936,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yn_emlrtBCI = { 851,/* lineNo */
    "x_raw_base",                      /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yo_emlrtBCI = { 912,/* lineNo */
    "y_base",                          /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yp_emlrtBCI = { 1127,/* lineNo */
    "irfmm",                           /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtBoundsCheckInfo yq_emlrtBCI = { 410,/* lineNo */
    "threshold_grid_width",            /* aName */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 511,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 685,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ad_emlrtDCI = { 838,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ae_emlrtDCI = { 844,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 511,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 660,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo bd_emlrtDCI = { 842,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo be_emlrtDCI = { 851,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 516,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo cc_emlrtDCI = { 653,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo cd_emlrtDCI = { 843,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ce_emlrtDCI = { 864,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 518,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo dc_emlrtDCI = { 577,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo dd_emlrtDCI = { 925,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo de_emlrtDCI = { 864,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 519,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ec_emlrtDCI = { 577,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ed_emlrtDCI = { 925,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ee_emlrtDCI = { 872,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 519,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo fc_emlrtDCI = { 575,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo fd_emlrtDCI = { 926,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo fe_emlrtDCI = { 874,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 476,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 554,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo gc_emlrtDCI = { 568,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo gd_emlrtDCI = { 954,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ge_emlrtDCI = { 874,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 476,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 562,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo hc_emlrtDCI = { 568,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo hd_emlrtDCI = { 957,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo he_emlrtDCI = { 889,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 478,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 573,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ic_emlrtDCI = { 570,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo id_emlrtDCI = { 961,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ie_emlrtDCI = { 888,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 478,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 573,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo jc_emlrtDCI = { 573,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo jd_emlrtDCI = { 961,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo je_emlrtDCI = { 884,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 478,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 614,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo kc_emlrtDCI = { 748,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo kd_emlrtDCI = { 982,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ke_emlrtDCI = { 904,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 485,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 610,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo lc_emlrtDCI = { 748,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ld_emlrtDCI = { 1006,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo le_emlrtDCI = { 904,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 485,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 610,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo mc_emlrtDCI = { 775,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo md_emlrtDCI = { 1036,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo me_emlrtDCI = { 912,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 485,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 608,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo nc_emlrtDCI = { 777,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo nd_emlrtDCI = { 1036,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ne_emlrtDCI = { 912,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 485,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 596,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo oc_emlrtDCI = { 782,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo od_emlrtDCI = { 1044,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo oe_emlrtDCI = { 916,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 491,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 598,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo pc_emlrtDCI = { 784,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo pd_emlrtDCI = { 1045,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo pe_emlrtDCI = { 915,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 491,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 598,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo qc_emlrtDCI = { 784,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo qd_emlrtDCI = { 1044,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo qe_emlrtDCI = { 893,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 493,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 589,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo rc_emlrtDCI = { 784,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo rd_emlrtDCI = { 1044,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo re_emlrtDCI = { 878,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 493,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 589,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo sc_emlrtDCI = { 813,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo sd_emlrtDCI = { 1020,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo se_emlrtDCI = { 877,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 493,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 591,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo tc_emlrtDCI = { 813,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo td_emlrtDCI = { 1020,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo te_emlrtDCI = { 853,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 493,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 591,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo uc_emlrtDCI = { 822,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ud_emlrtDCI = { 1020,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo ue_emlrtDCI = { 1127,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 506,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 585,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo vc_emlrtDCI = { 822,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo vd_emlrtDCI = { 986,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 506,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 628,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo wc_emlrtDCI = { 823,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo wd_emlrtDCI = { 969,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 509,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 648,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo xc_emlrtDCI = { 830,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo xd_emlrtDCI = { 969,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 509,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 685,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo yc_emlrtDCI = { 830,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtDoubleCheckInfo yd_emlrtDCI = { 845,/* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ac_emlrtECI = { 1,/* nDims */
    844,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ad_emlrtECI = { -1,/* nDims */
    1044,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ae_emlrtECI = { -1,/* nDims */
    1131,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo bc_emlrtECI = { 1,/* nDims */
    845,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo bd_emlrtECI = { -1,/* nDims */
    1048,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo be_emlrtECI = { -1,/* nDims */
    1132,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo cb_emlrtECI = { 1,/* nDims */
    410,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo cc_emlrtECI = { 1,/* nDims */
    845,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo cd_emlrtECI = { -1,/* nDims */
    1051,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ce_emlrtECI = { -1,/* nDims */
    1133,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { -1,/* nDims */
    410,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo dc_emlrtECI = { -1,/* nDims */
    930,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo dd_emlrtECI = { 1,/* nDims */
    1053,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo de_emlrtECI = { -1,/* nDims */
    1134,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { 1,/* nDims */
    430,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ec_emlrtECI = { -1,/* nDims */
    931,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ed_emlrtECI = { -1,/* nDims */
    1053,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ee_emlrtECI = { 1,/* nDims */
    1079,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo fb_emlrtECI = { -1,/* nDims */
    430,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo fc_emlrtECI = { -1,/* nDims */
    932,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo fd_emlrtECI = { -1,/* nDims */
    1054,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo gb_emlrtECI = { 1,/* nDims */
    433,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo gc_emlrtECI = { -1,/* nDims */
    933,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo gd_emlrtECI = { -1,/* nDims */
    1056,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo hb_emlrtECI = { 1,/* nDims */
    568,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo hc_emlrtECI = { -1,/* nDims */
    936,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo hd_emlrtECI = { -1,/* nDims */
    1059,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ib_emlrtECI = { 1,/* nDims */
    577,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ic_emlrtECI = { -1,/* nDims */
    937,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo id_emlrtECI = { 1,/* nDims */
    1020,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo jb_emlrtECI = { -1,/* nDims */
    577,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo jc_emlrtECI = { -1,/* nDims */
    938,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo jd_emlrtECI = { 1,/* nDims */
    1022,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo kb_emlrtECI = { 1,/* nDims */
    589,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo kc_emlrtECI = { -1,/* nDims */
    939,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo kd_emlrtECI = { 1,/* nDims */
    1025,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo lb_emlrtECI = { 1,/* nDims */
    610,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo lc_emlrtECI = { 1,/* nDims */
    993,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ld_emlrtECI = { 1,/* nDims */
    857,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo mb_emlrtECI = { -1,/* nDims */
    610,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo mc_emlrtECI = { 1,/* nDims */
    1004,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo md_emlrtECI = { 1,/* nDims */
    877,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo nb_emlrtECI = { 1,/* nDims */
    591,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo nc_emlrtECI = { 1,/* nDims */
    1004,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo nd_emlrtECI = { 1,/* nDims */
    877,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ob_emlrtECI = { -1,/* nDims */
    591,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo oc_emlrtECI = { 2,/* nDims */
    1004,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo od_emlrtECI = { 1,/* nDims */
    878,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo pb_emlrtECI = { -1,/* nDims */
    628,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo pc_emlrtECI = { 1,/* nDims */
    1006,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo pd_emlrtECI = { 1,/* nDims */
    878,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo qb_emlrtECI = { 1,/* nDims */
    641,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo qc_emlrtECI = { 1,/* nDims */
    1006,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo qd_emlrtECI = { 1,/* nDims */
    897,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo rb_emlrtECI = { 1,/* nDims */
    665,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo rc_emlrtECI = { 1,/* nDims */
    1006,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo rd_emlrtECI = { 1,/* nDims */
    915,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo sb_emlrtECI = { -1,/* nDims */
    726,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo sc_emlrtECI = { 2,/* nDims */
    1006,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo sd_emlrtECI = { 1,/* nDims */
    915,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo tb_emlrtECI = { -1,/* nDims */
    727,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo tc_emlrtECI = { 1,/* nDims */
    1010,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo td_emlrtECI = { 1,/* nDims */
    916,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ub_emlrtECI = { -1,/* nDims */
    728,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo uc_emlrtECI = { 2,/* nDims */
    1010,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo ud_emlrtECI = { 1,/* nDims */
    916,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo vb_emlrtECI = { -1,/* nDims */
    729,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo vc_emlrtECI = { 1,/* nDims */
    1013,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo vd_emlrtECI = { 1,/* nDims */
    1082,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo wb_emlrtECI = { -1,/* nDims */
    731,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo wc_emlrtECI = { -1,/* nDims */
    1033,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo wd_emlrtECI = { 1,/* nDims */
    1092,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo xb_emlrtECI = { -1,/* nDims */
    732,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo xc_emlrtECI = { -1,/* nDims */
    1036,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo xd_emlrtECI = { -1,/* nDims */
    1127,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo yb_emlrtECI = { 1,/* nDims */
    844,                               /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo yc_emlrtECI = { -1,/* nDims */
    1040,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static rtEqualityCheckInfo yd_emlrtECI = { -1,/* nDims */
    1129,                              /* lineNo */
    "BLP_gibbs_regimes_core"           /* fName */
  };

  static const int iv[2] = { 1, 3 };

  cell_wrap_0 *U_xb_data;
  cell_wrap_0 *b0_v_base_data;
  cell_wrap_0 *x_base_data;
  cell_wrap_0 *x_raw_base_data;
  cell_wrap_0 *x_tail_regime_data;
  cell_wrap_21 *F0_base_data;
  cell_wrap_21 *F1_base_data;
  cell_wrap_21 *b0_m_base_data;
  cell_wrap_21 *fus_base_data;
  cell_wrap_21 *y_base_data;
  emxArray_boolean_T b_dummy_eq_data;
  emxArray_boolean_T *b_zs;
  emxArray_boolean_T *hmask;
  emxArray_cell_wrap_0 *U_xb;
  emxArray_cell_wrap_0 *b0_v_base;
  emxArray_cell_wrap_0 *x_base;
  emxArray_cell_wrap_0 *x_raw_base;
  emxArray_cell_wrap_0 *x_tail_regime;
  emxArray_cell_wrap_21 *F0_base;
  emxArray_cell_wrap_21 *F1_base;
  emxArray_cell_wrap_21 *b0_m_base;
  emxArray_cell_wrap_21 *fus_base;
  emxArray_cell_wrap_21 *y_base;
  emxArray_int32_T *r;
  emxArray_int32_T *r4;
  emxArray_real_T c_tmp_data;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *F0_grid;
  emxArray_real_T *F0_star;
  emxArray_real_T *F1;
  emxArray_real_T *F1_grid;
  emxArray_real_T *b0_v_bh;
  emxArray_real_T *b_betagl;
  emxArray_real_T *b_dummies_all;
  emxArray_real_T *b_expl_temp;
  emxArray_real_T *b_jfus;
  emxArray_real_T *b_shock_series;
  emxArray_real_T *b_xt;
  emxArray_real_T *betag;
  emxArray_real_T *betagl;
  emxArray_real_T *corr2g;
  emxArray_real_T *corr5g;
  emxArray_real_T *corrg;
  emxArray_real_T *corrhg;
  emxArray_real_T *dummies_all;
  emxArray_real_T *dummies_lag_store;
  emxArray_real_T *errors_g;
  emxArray_real_T *errors_hg;
  emxArray_real_T *errors_star;
  emxArray_real_T *fitted_grid;
  emxArray_real_T *irfdiffg;
  emxArray_real_T *irfg;
  emxArray_real_T *jfus;
  emxArray_real_T *leads_lag_store;
  emxArray_real_T *logliks;
  emxArray_real_T *logliks_star;
  emxArray_real_T *posterior_moments;
  emxArray_real_T *prmtr_lag_store;
  emxArray_real_T *prmtr_level_store;
  emxArray_real_T *prmtr_point_store;
  emxArray_real_T *r1;
  emxArray_real_T *r2;
  emxArray_real_T *r3;
  emxArray_real_T *r5;
  emxArray_real_T *sig2_store;
  emxArray_real_T *sige2;
  emxArray_real_T *x;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *xb;
  emxArray_real_T *xt;
  emxArray_real_T *y_grid;
  emxArray_real_T *y_shock0;
  emxArray_real_T *y_shock1;
  emxArray_real_T *y_star;
  emxArray_real_T *zs;
  emxArray_uint32_T *n_x_precomp;
  k_struct_T expl_temp;
  double b_tmp_data[2000];
  double griddy_logprior_data[2000];
  double threshold_grid_prctile_data[2000];
  double threshold_grid_prob_sum_data[2000];
  double threshold_grid_pwidth_data[2000];
  double d_tmp_data[25];
  double e_tmp_data[25];
  double f_tmp_data[5];
  double h_tmp_data[2];
  double l_tmp_data[2];
  const double *endogenous_variables_data;
  const double *regime_indicator_data;
  const double *shock_series_data;
  double CAPN;
  double L_sc;
  double ac_width;
  double accept;
  double d;
  double d1;
  double d2;
  double errors_rows;
  double g;
  double hi_idx = 0.0;
  double j;
  double jj;
  double logprior = 0.0;
  double n_bh;
  double o_N0;
  double o_a0_beta;
  double o_b0_beta;
  double o_base;
  double o_gamma_lr;
  double o_h_max;
  double o_lambda_smooth;
  double o_ld;
  double o_leads;
  double o_logistic_gamma;
  double o_p;
  double o_peak;
  double o_scc_lags;
  double o_sign_lag;
  double p_run;
  double proposal_scale;
  double sig2g;
  double threshold_level;
  double threshold_lower;
  double threshold_upper;
  double threshold_vec;
  double threshold_vec_star;
  double *Bayes_irfs_upper_data;
  double *F0_grid_data;
  double *F0_star_data;
  double *F1_data;
  double *F1_grid_data;
  double *b0_v_bh_data;
  double *b_jfus_data;
  double *betag_data;
  double *corr2g_data;
  double *corr5g_data;
  double *corrg_data;
  double *corrhg_data;
  double *dummies_all_data;
  double *dummies_lag_store_data;
  double *errors_g_data;
  double *errors_hg_data;
  double *errors_star_data;
  double *fitted_grid_data;
  double *irfdiffg_data;
  double *irfg_data;
  double *jfus_data;
  double *leads_lag_store_data;
  double *logliks_data;
  double *logliks_star_data;
  double *prmtr_lag_store_data;
  double *prmtr_level_store_data;
  double *prmtr_point_store_data;
  double *sig2_store_data;
  double *sige2_data;
  double *x_data;
  double *x_other_lags_data;
  double *xb_data;
  double *xt_data;
  double *y_shock0_data;
  double *y_shock1_data;
  double *y_star_data;
  double *zs_data;
  int indx_data[2000];
  int b_dummy_eq_size[2];
  int b_tmp_size[2];
  int c_tmp_size[2];
  int dummy_eq_size[2];
  int input_sizes[2];
  int threshold_sampler_size[2];
  int tmp_size[2];
  int N;
  int T;
  int acj0;
  int b_N;
  int b_i;
  int b_input_sizes_idx_1;
  int b_loop_ub;
  unsigned int bb;
  int c_i;
  int c_input_sizes_idx_1;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int f_input_sizes_idx_1;
  int f_loop_ub;
  int g_loop_ub;
  int gi;
  int griddy_logprior_size;
  int griddy_ngrid;
  int h;
  int h_loop_ub;
  int has_dummies_size;
  int hh;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int ii;
  int infeasible;
  int input_sizes_idx_1;
  int k;
  int loop_ub;
  int n_x;
  int n_xnd = 0;
  int nz;
  int result;
  int sizes_idx_1;
  int t_nu;
  int threshold_grid_prctile_size;
  int threshold_grid_prob_sum_size;
  int threshold_grid_pwidth_size;
  unsigned int *n_x_precomp_data;
  int *r6;
  signed char g_tmp_data[14];
  signed char j_tmp_data[14];
  signed char k_tmp_data[14];
  char threshold_sampler_data[9];
  signed char d_input_sizes_idx_1;
  bool c_dummy_eq_data[70];
  bool dummy_eq_data[70];
  bool has_dummies_data[5];
  bool tmp_data[3];
  bool bv[2];
  bool b;
  bool b1 = false;
  bool b_empty_non_axis_sizes;
  bool collapsed;
  bool empty_non_axis_sizes;
  bool o_estimate_threshold;
  bool o_prior_only;
  bool prior_on_percentile;
  bool use_grid;
  bool weight_grid_by_width;
  bool *hmask_data;
  regime_indicator_data = regime_indicator->data;
  shock_series_data = shock_series->data;
  endogenous_variables_data = endogenous_variables->data;

  /* BLP_GIBBS_REGIMES_CORE  Function-ized Gibbs(+Metropolis-Hastings)-sampling */
  /*    nonlinear BLP core, refactored from BLP_Gibbs_fixed_regimes_NZ_slow.m and */
  /*    BLP_Gibbs_MH_regimes_NZ_slow.m (Javed and Morley, "Diminishing Monetary */
  /*    Potency under Fiscal Dominance"). One function covers both scripts, */
  /*    selected by opts.estimate_threshold: */
  /*  */
  /*      opts.estimate_threshold = false (default) -> FIXED REGIMES: */
  /*        logistic_gamma and threshold_level are constant for the whole run, */
  /*        exactly as in BLP_Gibbs_fixed_regimes_NZ.m. */
  /*  */
  /*      opts.estimate_threshold = true -> the threshold is drawn every sweep, */
  /*        by the sampler chosen in opts.threshold_sampler (below): 'collapsed' */
  /*        (partially collapsed Griddy Gibbs, used for the paper's results), */
  /*        'griddy', or 'mh'. The 'mh' option is a random-walk-t */
  /*        Metropolis-Hastings step, kept as a template for estimating other */
  /*        parameters (e.g. the smoothing parameter) by MH. With 'mh', the */
  /*        threshold is updated every draw */
  /*        exactly as in the ACTIVE code path of BLP_Gibbs_MH_regimes_NZ.m */
  /*        ("Just threshold estimation, with fixed smoothing parameter" -- */
  /*        logistic_gamma stays fixed at opts.logistic_gamma throughout). */
  /*        That script also carries a commented-out "joint threshold AND */
  /*        smoothing-parameter" variant and a commented-out independence- */
  /*        chain (rather than random-walk) proposal; NEITHER is ported here, */
  /*        since neither was active in the source (both were commented out */
  /*        there too) -- porting a live-but-unused code path only adds risk */
  /*        without anything to validate it against. Add it on top of this if */
  /*        you need it later. */
  /*  */
  /*      opts.threshold_sampler (only read when opts.estimate_threshold==true; default 'mh') */
  /*        -> 'mh' keeps the random-walk-t Metropolis step described just */
  /*        above, byte-identical to before this option existed. 'griddy' */
  /*        replaces it with an exact (up to discretization) draw from the */
  /*        threshold's full conditional posterior on a fixed grid of */
  /*        opts.griddy_ngrid (default 2000 -- coarser grids, e.g. 200, were */
  /*        found to work poorly, piling all mass onto one or two grid */
  /*        points) points spanning */
  /*        [threshold_lower,threshold_upper] -- every candidate's ordinate is */
  /*        evaluated using that sweep's already-drawn beta/sigma (same as the */
  /*        "_star" evaluation the random-walk step already did for its one */
  /*        proposal, just for every grid point instead of one), so there's no */
  /*        accept/reject step or acceptance rate to tune; out.accept is NaN in */
  /*        this mode, same as the opts.estimate_threshold==false case. Intended for when the */
  /*        tight a0_beta/b0_beta prior plus a likelihood that's sharply peaked */
  /*        (or piles up right at the trimmed [threshold_lower,threshold_upper] */
  /*        edges) leaves the random-walk step's acceptance rate too low to mix */
  /*        well in a reasonable number of draws. */
  /*        'collapsed' is the same grid draw, except that each (h,i) */
  /*        regression's own coefficients are INTEGRATED OUT (closed form, */
  /*        given that regression's residual variance and its normal prior) */
  /*        instead of held fixed at this sweep's draw -- see "NOTE ON THE */
  /*        COLLAPSED THRESHOLD SAMPLER" below. Grid size opts.collapsed_ngrid */
  /*        (default 300). */
  /*        opts.grid_spacing ('level' or 'percentile') sets how the grid is */
  /*        laid out: 'level' (the default for 'griddy', unchanged from before) */
  /*        spaces candidates evenly in the units of the transition variable; */
  /*        'percentile' (the default for 'collapsed') spaces them evenly in */
  /*        its empirical percentiles -- the scale the a0_beta/b0_beta prior is */
  /*        on -- so candidates are dense around the middle of the data, where */
  /*        the posterior is, and sparse in the tails. Each candidate's draw */
  /*        probability is then weighted by the width of the interval it */
  /*        represents (trapezoid rule), so the grid still discretizes the same */
  /*        continuous posterior density; with evenly spaced candidates every */
  /*        width is the same, which is why 'level' needs no weights. */
  /*        With opts.threshold_prior_space = 'percentile' (the default), the */
  /*        prior mass of each candidate is instead the Beta density at its */
  /*        interpolated percentile times the width, in percentile terms, of */
  /*        the interval it represents -- a Beta (or, for a flat prior, */
  /*        uniform) prior literally on the percentile; 'level' gives the */
  /*        earlier version described above. */
  /*        For 'griddy' and 'collapsed', out.threshold_grid and */
  /*        out.threshold_grid_prob also return the grid and the average (over */
  /*        post-burn-in draws) of each sweep's normalized grid probabilities */
  /*        (probability MASS per candidate -- divide by out.threshold_grid_width */
  /*        for a density, which matters with grid_spacing='percentile') -- */
  /*        a Rao-Blackwellized estimate of the threshold's posterior on that */
  /*        grid, which shows multimodality directly rather than only through */
  /*        the draws. */
  /*  */
  /*    NOTE ON THE REGIME-DIFFERENCE PRIOR (opts.lambda_regime_diff) */
  /*    By default every non-shock coefficient (trend, block-exogenous */
  /*    controls, lags, lagged shocks) gets an essentially flat N(0,1e10) prior */
  /*    independently in each regime. With the threshold estimated, that makes */
  /*    its marginal posterior dominated by how well-identified the regime */
  /*    differences are at each candidate threshold (the -1/2*log|X'X| part of */
  /*    the integrated likelihood swings by thousands of log points across the */
  /*    threshold grid), pushing it toward splits where one regime has few */
  /*    observations. Setting opts.lambda_regime_diff to a finite value adds */
  /*    an extra prior on the DIFFERENCE between the two regimes' coefficients */
  /*    for each such regressor j: beta0_j - beta1_j ~ N(0, D_j), with */
  /*    D_j = lambda_regime_diff^2 * sige2(i) / var(x_j), i.e. lambda_regime_diff */
  /*    is the prior SD of how much more (in residual SDs of variable i) a */
  /*    one-SD move in regressor j shifts the outcome in one regime than the */
  /*    other. The common level of each coefficient stays flat. The shock */
  /*    coefficients (whose regime differences are the object of interest, */
  /*    with their own impact/smoothing priors) and the intercept stay free to */
  /*    differ by regime. AC controls, leads and dummies are not regime-split */
  /*    to begin with. This makes the prior precision non-diagonal for those */
  /*    coefficients -- passed to GEN_BETA as its optional fus input, and */
  /*    handled in closed form by the collapsed threshold step. */
  /*  */
  /*    NOTE ON THE COLLAPSED THRESHOLD SAMPLER */
  /*    With 'griddy' (and 'mh'), the threshold is drawn conditional on this */
  /*    sweep's coefficient draws, and those coefficients were themselves drawn */
  /*    given the current threshold, so they are fitted to the current regime */
  /*    split. When the threshold posterior has more than one well-supported */
  /*    region, that conditional is concentrated so tightly around the current */
  /*    value that the chain never leaves the region it starts in (seen in */
  /*    practice for cyclical debt: chains started at 0 and at the median stayed */
  /*    about 70 posterior SDs apart). 'collapsed' instead draws the threshold */
  /*    from p(threshold | sig2, data) with each regression's coefficients */
  /*    integrated out, so the coefficients no longer hold the threshold in */
  /*    place. For each grid candidate tau and each (h,i), x*beta is rewritten */
  /*    as [xb, Z]*[beta1; gamma] + (F0(tau).*xb)*(beta0-beta1), so only one */
  /*    block of columns depends on tau; the [xb, Z] part of the posterior */
  /*    precision is factored once per (h,i) and only a Schur complement of */
  /*    size n_x is factored per candidate. */
  /*    To keep that blocked step valid (partially collapsed Gibbs, van Dyk and */
  /*    Park, 2008, JASA), each (h,i) draws its coefficients FIRST (given the */
  /*    new threshold and the residual variance used in the threshold step) and */
  /*    only then its residual variance -- the reverse of the 'mh'/'griddy' */
  /*    order. Two things are still conditioned on rather than integrated out, */
  /*    exactly as the coefficient steps themselves already do: the previous */
  /*    horizon's IRF level (which enters both the smoothing prior mean and the */
  /*    smoothing adjustment to y) and, with ac==1, the earlier horizons' */
  /*    residuals used as serial-correlation controls. Integrating those out */
  /*    too would require a joint (non-Gaussian, because of the residual */
  /*    controls) integral across horizons. The sign restrictions in GEN_BETA */
  /*    (sign_lag) are also not reflected in the integrated likelihood -- their */
  /*    threshold-dependent truncation probability is ignored, which only */
  /*    affects the h<=sign_lag regressions for i=2..4. */
  /*  */
  /*    Both source scripts are ~1500-1750 lines that are >95% identical -- */
  /*    diffing them line-for-line is how this shared core was designed: the */
  /*    entire "for h / for i" Gibbs body (x construction, priors, GEN_SIG/ */
  /*    GEN_BETA, bookkeeping) is byte-for-byte the same text in both scripts, */
  /*    with the MH script *additionally* computing a parallel "_star" version */
  /*    of everything against a proposed threshold, accumulating a */
  /*    log-likelihood for both versions across the full h/i sweep, then doing */
  /*    ONE Metropolis accept/reject after that sweep completes -- the */
  /*    threshold is common to every (h,i) within a draw, so the MH decision */
  /*    is made once per draw, not once per (h,i). */
  /*  */
  /*    THE KEY PRECOMPUTE INSIGHT FOR THIS MODEL: x is built as */
  /*    [F_0.*x_raw, F_1.*x_raw], where x_raw (shock + const + trend + */
  /*    block-exog + lags + controls, following the same ps==0/ps==1 */
  /*    branching as the linear code's BLP_gibbs_core.m) does NOT depend on */
  /*    the threshold or smoothing parameter at all -- only F_0/F_1 (the */
  /*    logistic regime weights) do. So: */
  /*      - x_raw, the AC/leads/dummies tail, and y (pre-smoothing-adjustment) */
  /*        are exactly as draw-invariant here as x_base/x_tail/y_base are in */
  /*        BLP_gibbs_core.m, and are precomputed once per (h,i) below, */
  /*        regardless of opts.estimate_threshold. */
  /*      - When opts.estimate_threshold==false, logistic_gamma/threshold_level never change, */
  /*        so F_0/F_1 -- and therefore the fully doubled x itself -- are ALSO */
  /*        draw-invariant, and get precomputed once per (h,i), exactly like */
  /*        BLP_gibbs_core.m's precompute_x fast path. */
  /*      - When opts.estimate_threshold==true, the current threshold can change every draw */
  /*        (on acceptance) and the PROPOSED threshold is a brand-new random */
  /*        draw every single g, so the doubled x/x_star genuinely cannot be */
  /*        cached across draws. What still gets precomputed is x_raw itself */
  /*        (the expensive part -- the nested lags/controls/block-exog */
  /*        horzcat loop); at runtime each draw only needs a cheap elementwise */
  /*        F_0.*x_raw / F_1.*x_raw multiply-and-concatenate for BOTH the */
  /*        current and proposed threshold, instead of rebuilding x_raw from */
  /*        the underlying data columns from scratch (h_max+1)*N*2 times */
  /*        (once for x, once for x_star) on every one of the tens of */
  /*        thousands of draws this sampler needs to get a usable number of */
  /*        post-burn-in draws out of a Metropolis step with a low acceptance */
  /*        rate. */
  /*  */
  /*    Inputs */
  /*      endogenous_variables : T x N matrix */
  /*      shock_series          : T x k matrix (k=2 in the NZ setup: the */
  /*                               positive/contractionary and negative/ */
  /*                               expansionary shock columns) */
  /*      regime_indicator      : T x 1 vector, the ALREADY STANDARDIZED */
  /*                               transition variable (wrapper divides by its */
  /*                               own std dev before calling this, exactly as */
  /*                               both original scripts do before their */
  /*                               first CLP call) */
  /*      opts                  : struct of settings; see DEFAULTS below */
  /*  */
  /*    Output (struct) */
  /*      out.irfmm/out.irfdiffmm   : MM x (2*k*N*(h_max+1)) draws, laid out */
  /*                                  exactly as irfmm/irfdiffmm in the */
  /*                                  original scripts (for each (h,i), in */
  /*                                  h-outer/i-inner order: k regime-0 IRF */
  /*                                  entries then k regime-1 IRF entries, */
  /*                                  i.e. betag(1:k) then betag(n_x+1:n_x+k)) */
  /*      out.sc_orders             : [1, L+1, L+4], the orders of serial */
  /*                                  correlation reported for L lagged */
  /*                                  previous-horizon disturbances ([1 2 5] in */
  /*                                  the baseline) */
  /*      out.corrmm/out.corr2mm/out.corr5mm : MM x N*(h_max+1), serial correlation of orders sc_orders (1st/2nd/5th in the baseline), residual */
  /*                                  serial correlation, same as the original */
  /*      out.corrhmm               : MM x (h_max+1), average absolute */
  /*                                  cross-variable correlation of residuals */
  /*                                  at each horizon, same formula as */
  /*                                  BLP_gibbs_linear_core.m's out.corrhmm */
  /*      out.thresholdmm           : MM x 1 post-burn-in threshold draws */
  /*                                  (opts.estimate_threshold==true only; empty otherwise) */
  /*      out.thresholdmm_all       : CAPN x 1, EVERY draw's threshold incl. */
  /*                                  burn-in (opts.estimate_threshold==true only; matches the */
  /*                                  original's thresholdmm_all, recorded */
  /*                                  before the g>N0 burn-in check) */
  /*      out.accept                : scalar count of accepted MH proposals */
  /*                                  (opts.estimate_threshold==true && opts.threshold_sampler== */
  /*                                  'mh' only; NaN otherwise, including the */
  /*                                  opts.threshold_sampler=='griddy' case) */
  /*      out.Bayes_irfs/_median/_lower/_upper : (h_max+1) x (2*k*N) posterior */
  /*                                  summary of the UNNORMALIZED irfmm (same */
  /*                                  caveat as BLP_gibbs_core.m: the wrapper */
  /*                                  still does its own normalize step and */
  /*                                  final moments_fcn call on top of this) */
  /*  Settings -- every default is in blp_defaults.m (model 'regimes'), shared with */
  /*   blp_regimes_estimate.m. Before December 2026 the core had its own defaults; */
  /*   those that changed for direct callers that leave them out are */
  /*   estimate_threshold (false -> true), threshold_sampler ('mh' -> 'collapsed'), */
  /*   collapsed_ngrid (300 -> 150), a0_beta/b0_beta (1500 -> 100), */
  /*   threshold_loglik_horizons (0:h_max -> 0), lambda_regime_diff (Inf -> 4), */
  /*   verbose (false -> true): the paper's nonlinear baseline. */
  emxInitStruct_struct_T8(&expl_temp);
  f_blp_defaults(opts, &expl_temp);
  o_p = expl_temp.p;
  o_h_max = expl_temp.h_max;
  o_ld = expl_temp.ld;
  threshold_vec = expl_temp.ps;
  o_prior_only = expl_temp.prior_only;
  o_leads = expl_temp.leads;
  o_scc_lags = expl_temp.scc_lags;
  o_lambda_smooth = expl_temp.lambda_smooth;
  o_gamma_lr = expl_temp.gamma_lr;
  o_peak = expl_temp.peak;
  o_base = expl_temp.base;
  threshold_vec_star = expl_temp.lambda_impact;
  o_sign_lag = expl_temp.sign_lag;
  o_N0 = expl_temp.N0;
  o_estimate_threshold = expl_temp.estimate_threshold;
  o_logistic_gamma = expl_temp.logistic_gamma;
  o_a0_beta = expl_temp.a0_beta;
  o_b0_beta = expl_temp.b0_beta;

  /* MATLAB Coder: arrays grown in loops (no effect in MATLAB) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* 1 (default) includes a linear time trend with the intercept in every LP regression; 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences) */
  if ((expl_temp.ps == 1.0) && (expl_temp.ld != 1.0)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  unused on the Gibbs/MH path itself, kept for the CLP_* initial-value calls below */
  /* number of lagged previous-horizon disturbances (opts.scc_lags; old name control_truncation) */
  /* 0 quarterly, 2 monthly (see _func/scc_prior_fcn.m) */
  /* 1 = the shock series is a proxy for the FIRST endogenous variable (e.g., the policy rate), so the impact prior centres that variable's impact response on norm_sign with lambda_impact; 0 = no proxied variable, so variable 1 gets the same weak impact prior (mean 0, lambda_impact_others) as all other variables (as in BLP_gibbs_linear_core.m) */
  /* N-by-1, one entry per endogenous variable: +1 = response non-negative, -1 = non-positive, 0 = unrestricted, for h<=sign_lag (stated for norm_sign=+1, flipped for norm_sign=-1; applied in both regimes). Empty = legacy NZ restrictions hard-coded in GEN_BETA.m */
  /* Regime-difference shrinkage prior (see "NOTE ON THE REGIME-DIFFERENCE */
  /* PRIOR" in the header): prior SD, in standardized units, of the difference */
  /* between the two regimes' coefficients on each non-shock regressor except */
  /* the intercept. Default 4 (blp_defaults.m); Inf switches it off. */
  /* true also puts the regime-difference prior on the INTERCEPT: beta0_int - beta1_int ~ N(0, lambda_regime_diff^2*sige2(i)), i.e. a prior SD of lambda_regime_diff residual SDs. With the intercept's flat N(0,1e10) prior in each regime (the default, false), the integrated likelihood used by the collapsed threshold step rewards emptying a regime by roughly 0.5*log(1e10*n) per regression (a Lindley/Bartlett effect), pulling the threshold towards the edge of its range unless the threshold prior is tight. The common level of the intercept stays flat either way. */
  /* true simulates every draw from the prior (GEN_BETA/GEN_SIG both ignore the data, and an estimated threshold is drawn from its prior alone) instead of the data-conditioned posterior -- see GEN_BETA.m/GEN_SIG.m. Requires minnesota_variance==1 (a proper, non-degenerate prior on the residual variance); v0=0,d0=0 (the minnesota_variance==0 default) is an improper prior and will produce NaN/Inf draws here. */
  /*  Regime / threshold-estimation settings */
  /*  logistic_gamma is always a fixed number in the code path implemented */
  /*  here: when estimate_threshold==false it's the whole model's (fixed) steepness; when */
  /*  estimate_threshold==true it's the fixed companion to the MH-estimated threshold (the */
  /*  "Just threshold estimation, with fixed smoothing parameter" branch of */
  /*  the original MH script -- logistic_gamma_fixed there). */
  /*  threshold_level: estimate_threshold==false -> the fixed threshold for */
  /*  the whole run. estimate_threshold==true -> the threshold used for the */
  /*  classical-LP initial values below, and the starting value of the */
  /*  threshold draws. */
  threshold_level = expl_temp.threshold_level.data[0];

  /* direct callers normally pass it (standardized units) */
  /* MATLAB Coder: defined on every path (set below when the threshold is estimated) */
  threshold_lower = 0.0;
  threshold_upper = 0.0;
  proposal_scale = 0.0;
  t_nu = 0;
  prior_on_percentile = false;
  griddy_ngrid = 0;
  out->threshold_grid.size[0] = 0;
  out->threshold_grid_p.size[0] = 0;
  out->threshold_grid_width.size[0] = 0;
  weight_grid_by_width = false;
  griddy_logprior_size = 0;
  threshold_grid_prob_sum_size = 0;
  emxInit_real_T(&zs, 1);
  emxInit_real_T(&jfus, 2);
  jfus_data = jfus->data;
  emxInit_real_T(&F0_star, 1);
  emxInit_boolean_T(&b_zs, 1);
  emxInit_real_T(&b_jfus, 1);
  if (expl_temp.estimate_threshold) {
    bool guard1;
    threshold_lower = expl_temp.threshold_lower.data[0];
    threshold_upper = expl_temp.threshold_upper.data[0];

    /*  The original carries proposal_scale/cov_p as 2-vectors/2x2 matrices */
    /*  to also support the commented-out joint threshold+gamma variant. */
    /*  Since only the single-threshold branch is implemented here, */
    /*  proposal_scale is just the scalar that mattered (cov_p(1,1) there). */
    proposal_scale = 0.00025;
    t_nu = 3;

    /*  Prior space: 'percentile' (default) puts the Beta prior (Beta(1,1) = */
    /*  uniform for a flat prior) literally on the threshold's percentile in */
    /*  the transition variable, interpolating between the sorted data; */
    /*  'level' (the paper's results before December 2026) uses the Beta */
    /*  density at the threshold's empirical percentile as a density over the */
    /*  threshold's value, which leans towards regions where the data are */
    /*  sparse and makes a flat prior uniform over the value */
    g_strcmp(expl_temp.threshold_prior_space, bv);
    tmp_size[1] = 2;
    for (i = 0; i < 2; i++) {
      tmp_data[i] = bv[i];
    }

    if (!vectorAny(tmp_data, tmp_size)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    prior_on_percentile = h_strcmp(expl_temp.threshold_prior_space);

    /*  Threshold likelihood across horizons. Every (h,i) regression contributes to the */
    /*  threshold's likelihood, and the factorized likelihood treats them as independent, */
    /*  although the same shocks enter the equations for every horizon (at shifted forecast */
    /*  origins). Summing them therefore counts the same information up to h_max+1 times and */
    /*  can make the threshold posterior far too precise. */
    /*    threshold_loglik_weight   (default 1): multiplies the summed log likelihood in the */
    /*        threshold step only, e.g. 1/(h_max+1) for a composite-likelihood-style correction. */
    /*    threshold_loglik_horizons (default 0:h_max): horizons whose regressions enter the */
    /*        threshold step, e.g. 0 to use only the impact (one-step) regressions -- a "cut" */
    /*        in which the longer-horizon regressions do not feed back into the threshold. */
    /*  The defaults reproduce the paper's sampler exactly. */
    /*  threshold_sampler=='griddy': exact discretized draw from the full */
    /*  conditional instead of the random-walk-t proposal/accept-reject above */
    /*  (see the header note on opts.threshold_sampler). threshold_grid and */
    /*  its prior ordinates are fixed for the whole run, so both are computed */
    /*  once here rather than every draw. */
    threshold_sampler_size[1] = 9;
    for (gi = 0; gi < 9; gi++) {
      threshold_sampler_data[gi] = expl_temp.threshold_sampler[gi];
    }

    i_strcmp(expl_temp.threshold_sampler, tmp_data);
    if (!vectorAny(tmp_data, iv)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    use_grid = true;

    /*  'griddy' or 'collapsed': both draw the threshold from a fixed grid */
    collapsed = j_strcmp(expl_temp.threshold_sampler);

    /*  integrate each regression's coefficients out of the grid likelihood */
    if (collapsed) {
      griddy_ngrid = 150;

      /* the collapsed conditional is far smoother than griddy's (no coefficient lock-in), so a much coarser grid suffices -- and each candidate costs an n_x-by-n_x Cholesky per (h,i) */
    } else {
      griddy_ngrid = 2000;
    }

    /* interpolated percentile of each candidate ('percentile' spacing only) */
    if (k_strcmp(expl_temp.grid_spacing)) {
      /* Evenly spaced in empirical percentiles: invert the empirical */
      /* CDF by linear interpolation through the sorted data (p=0 -> min, */
      /* p=1 -> max), over the percentile range [threshold_lower, */
      /* threshold_upper] covers, then drop any duplicate candidates */
      /* (tied data values) so every candidate has a positive width */
      input_sizes_idx_1 = regime_indicator->size[0];
      nz = zs->size[0];
      zs->size[0] = regime_indicator->size[0];
      emxEnsureCapacity_real_T(zs, nz);
      zs_data = zs->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        zs_data[i] = regime_indicator_data[i];
      }

      sort(zs);
      zs_data = zs->data;
      acj0 = zs->size[0];
      nz = b_zs->size[0];
      b_zs->size[0] = zs->size[0];
      emxEnsureCapacity_boolean_T(b_zs, nz);
      hmask_data = b_zs->data;
      for (i = 0; i < acj0; i++) {
        hmask_data[i] = (zs_data[i] < expl_temp.threshold_lower.data[0]);
      }

      n_bh = d_mean(b_zs);
      nz = b_zs->size[0];
      b_zs->size[0] = zs->size[0];
      emxEnsureCapacity_boolean_T(b_zs, nz);
      hmask_data = b_zs->data;
      for (i = 0; i < acj0; i++) {
        hmask_data[i] = (zs_data[i] <= expl_temp.threshold_upper.data[0]);
      }

      L_sc = d_mean(b_zs);
      linspace(fmax(0.0, n_bh), fmin(1.0, L_sc), griddy_ngrid, b_tmp_data,
               tmp_size);
      nz = tmp_size[1];
      out->threshold_grid_p.size[0] = tmp_size[1];
      memcpy(&out->threshold_grid_p.data[0], &b_tmp_data[0], (unsigned int)nz *
             sizeof(double));
      b_linspace(zs->size[0], jfus);
      jfus_data = jfus->data;
      acj0 = jfus->size[1];
      nz = b_jfus->size[0];
      b_jfus->size[0] = jfus->size[1];
      emxEnsureCapacity_real_T(b_jfus, nz);
      b_jfus_data = b_jfus->data;
      for (i = 0; i < acj0; i++) {
        b_jfus_data[i] = jfus_data[i];
      }

      out->threshold_grid.size[0] = interp1(b_jfus, zs,
        out->threshold_grid_p.data, out->threshold_grid_p.size[0],
        out->threshold_grid.data);
      nz = out->threshold_grid.size[0];
      for (i = 0; i < nz; i++) {
        griddy_logprior_data[i] = fmin(fmax(out->threshold_grid.data[i],
          expl_temp.threshold_lower.data[0]), expl_temp.threshold_upper.data[0]);
      }

      threshold_grid_pwidth_size = unique_vector(griddy_logprior_data,
        out->threshold_grid.size[0], threshold_grid_pwidth_data, indx_data, &nz);
      out->threshold_grid.size[0] = threshold_grid_pwidth_size;
      if (threshold_grid_pwidth_size - 1 >= 0) {
        memcpy(&out->threshold_grid.data[0], &threshold_grid_pwidth_data[0],
               (unsigned int)threshold_grid_pwidth_size * sizeof(double));
      }

      for (i = 0; i < nz; i++) {
        input_sizes_idx_1 = indx_data[i];
        if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 >
             out->threshold_grid_p.size[0])) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, out->threshold_grid_p.size
                               [0], &rc_emlrtBCI);
        }

        griddy_logprior_data[i] = out->threshold_grid_p.data[input_sizes_idx_1 -
          1];
      }

      out->threshold_grid_p.size[0] = nz;
      if (nz - 1 >= 0) {
        memcpy(&out->threshold_grid_p.data[0], &griddy_logprior_data[0],
               (unsigned int)nz * sizeof(double));
      }

      griddy_ngrid = threshold_grid_pwidth_size;
    } else {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    /* Guard: the candidate range can collapse to a single value, e.g., with a */
    /* flat prior when the transition variable has so many repeated values */
    /* that its 10th and 90th percentiles coincide (reported by Cristian Corrado) */
    guard1 = false;
    if (griddy_ngrid < 2) {
      guard1 = true;
    } else {
      if (out->threshold_grid.size[0] < 1) {
        rtDynamicBoundsError(1, 1, out->threshold_grid.size[0], &dr_emlrtBCI);
      }

      if (out->threshold_grid.size[0] < 1) {
        rtDynamicBoundsError(out->threshold_grid.size[0], 1,
                             out->threshold_grid.size[0], &er_emlrtBCI);
      }

      if (out->threshold_grid.data[out->threshold_grid.size[0] - 1] <=
          out->threshold_grid.data[0]) {
        guard1 = true;
      }
    }

    if (guard1) {
      if (out->threshold_grid.size[0] < 1) {
        rtDynamicBoundsError(1, 1, out->threshold_grid.size[0], &sc_emlrtBCI);
      }

      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    /* Width of the interval each candidate represents (trapezoid rule: */
    /* half the distance to each neighbour) -- constant for 'level' */
    out->threshold_grid_width.size[0] = griddy_ngrid;
    memset(&out->threshold_grid_width.data[0], 0, (unsigned int)griddy_ngrid *
           sizeof(double));
    if (out->threshold_grid.size[0] < 3) {
      acj0 = 0;
      input_sizes_idx_1 = 0;
    } else {
      acj0 = 2;
      if (out->threshold_grid.size[0] < 1) {
        rtDynamicBoundsError(out->threshold_grid.size[0], 1,
                             out->threshold_grid.size[0], &cr_emlrtBCI);
      }

      input_sizes_idx_1 = out->threshold_grid.size[0];
    }

    b_input_sizes_idx_1 = input_sizes_idx_1 - acj0;
    tmp_size[1] = b_input_sizes_idx_1;
    indexShapeCheck(out->threshold_grid.size[0], tmp_size);
    if (out->threshold_grid.size[0] - 2 < 1) {
      nz = 0;
    } else {
      if (out->threshold_grid.size[0] < 1) {
        rtDynamicBoundsError(1, 1, out->threshold_grid.size[0], &ar_emlrtBCI);
      }

      if ((out->threshold_grid.size[0] - 2 < 1) || (out->threshold_grid.size[0]
           - 2 > out->threshold_grid.size[0])) {
        rtDynamicBoundsError(out->threshold_grid.size[0] - 2, 1,
                             out->threshold_grid.size[0], &br_emlrtBCI);
      }

      nz = out->threshold_grid.size[0] - 2;
    }

    tmp_size[1] = nz;
    indexShapeCheck(out->threshold_grid.size[0], tmp_size);
    if ((b_input_sizes_idx_1 != nz) && ((b_input_sizes_idx_1 != 1) && (nz != 1)))
    {
      emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, nz, &cb_emlrtECI);
    }

    if (griddy_ngrid - 1 < 2) {
      b_loop_ub = 0;
      c_input_sizes_idx_1 = 0;
    } else {
      b_loop_ub = 1;
      if (griddy_ngrid - 1 > griddy_ngrid) {
        rtDynamicBoundsError(griddy_ngrid - 1, 1, griddy_ngrid, &yq_emlrtBCI);
      }

      c_input_sizes_idx_1 = griddy_ngrid - 1;
    }

    if (b_input_sizes_idx_1 == nz) {
      input_sizes_idx_1 = F0_star->size[0];
      F0_star->size[0] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(F0_star, input_sizes_idx_1);
      F0_star_data = F0_star->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        F0_star_data[i] = (out->threshold_grid.data[acj0 + i] -
                           out->threshold_grid.data[i]) / 2.0;
      }
    } else {
      binary_expand_op_76(F0_star, out, acj0, input_sizes_idx_1, nz);
      F0_star_data = F0_star->data;
    }

    nz = c_input_sizes_idx_1 - b_loop_ub;
    if (nz != F0_star->size[0]) {
      rtSizeEq1DError(nz, F0_star->size[0], &db_emlrtECI);
    }

    for (i = 0; i < nz; i++) {
      out->threshold_grid_width.data[b_loop_ub + i] = F0_star_data[i];
    }

    if (out->threshold_grid.size[0] < 2) {
      rtDynamicBoundsError(2, 1, out->threshold_grid.size[0], &tc_emlrtBCI);
    }

    if (out->threshold_grid.size[0] < 1) {
      rtDynamicBoundsError(1, 1, out->threshold_grid.size[0], &uc_emlrtBCI);
    }

    out->threshold_grid_width.data[0] = (out->threshold_grid.data[1] -
      out->threshold_grid.data[0]) / 2.0;
    if (out->threshold_grid.size[0] < 1) {
      rtDynamicBoundsError(out->threshold_grid.size[0], 1,
                           out->threshold_grid.size[0], &vc_emlrtBCI);
    }

    if ((out->threshold_grid.size[0] - 1 < 1) || (out->threshold_grid.size[0] -
         1 > out->threshold_grid.size[0])) {
      rtDynamicBoundsError(out->threshold_grid.size[0] - 1, 1,
                           out->threshold_grid.size[0], &wc_emlrtBCI);
    }

    if (out->threshold_grid_width.size[0] < 1) {
      rtDynamicBoundsError(out->threshold_grid_width.size[0], 1,
                           out->threshold_grid_width.size[0], &xc_emlrtBCI);
    }

    out->threshold_grid_width.data[out->threshold_grid_width.size[0] - 1] =
      (out->threshold_grid.data[out->threshold_grid.size[0] - 1] -
       out->threshold_grid.data[out->threshold_grid.size[0] - 2]) / 2.0;
    weight_grid_by_width = true;

    /* 'level' keeps exactly the old draw probabilities (equal widths, so the weights would cancel anyway) */
    input_sizes_idx_1 = regime_indicator->size[0];
    acj0 = out->threshold_grid.size[0];
    for (gi = 0; gi < griddy_ngrid; gi++) {
      if (gi + 1 > acj0) {
        rtDynamicBoundsError(gi + 1, 1, acj0, &yc_emlrtBCI);
      }

      nz = b_zs->size[0];
      b_zs->size[0] = input_sizes_idx_1;
      emxEnsureCapacity_boolean_T(b_zs, nz);
      hmask_data = b_zs->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        hmask_data[i] = (regime_indicator_data[i] < out->threshold_grid.data[gi]);
      }

      nz = c_combineVectorElements(b_zs);
      if (gi + 1 > griddy_ngrid) {
        rtDynamicBoundsError(gi + 1, 1, griddy_ngrid, &ad_emlrtBCI);
      }

      threshold_grid_prctile_data[gi] = (double)nz / (double)
        regime_indicator->size[0];
    }

    emxReserve_real_T(F0_star);
    (*(int (*)[1])F0_star->size)[0] = dist_beta(threshold_grid_prctile_data,
      griddy_ngrid, expl_temp.a0_beta, expl_temp.b0_beta, F0_star->data);
    c_log(F0_star);
    F0_star_data = F0_star->data;
    nz = F0_star->size[0];
    griddy_logprior_size = F0_star->size[0];
    for (i = 0; i < nz; i++) {
      griddy_logprior_data[i] = F0_star_data[i];
    }

    /* griddy_ngrid x 1, same a0_beta/b0_beta prior as the 'mh' path above */
    /* threshold_prior_space: 'level' (default, as in the paper's results) */
    /* uses the Beta density at each candidate's empirical percentile as a */
    /* density over the threshold's value; 'percentile' puts the Beta (or */
    /* uniform) prior literally on the percentile: Beta density at each */
    /* candidate's interpolated percentile, times the width in percentile */
    /* terms of the interval it stands for */
    if (prior_on_percentile) {
      if (out->threshold_grid_p.size[0] == 0) {
        /* 'level' grid: interpolated percentile of each candidate */
        out->threshold_grid_p.size[0] = prctile_interp_fcn(regime_indicator,
          out->threshold_grid.data, out->threshold_grid.size[0],
          out->threshold_grid_p.data);
      }

      threshold_grid_pwidth_size = griddy_ngrid;
      memset(&threshold_grid_pwidth_data[0], 0, (unsigned int)griddy_ngrid *
             sizeof(double));
      if (out->threshold_grid_p.size[0] < 3) {
        acj0 = 0;
        input_sizes_idx_1 = 0;
      } else {
        acj0 = 2;
        if (out->threshold_grid_p.size[0] < 1) {
          rtDynamicBoundsError(out->threshold_grid_p.size[0], 1,
                               out->threshold_grid_p.size[0], &xq_emlrtBCI);
        }

        input_sizes_idx_1 = out->threshold_grid_p.size[0];
      }

      b_input_sizes_idx_1 = input_sizes_idx_1 - acj0;
      tmp_size[1] = b_input_sizes_idx_1;
      indexShapeCheck(out->threshold_grid_p.size[0], tmp_size);
      if (out->threshold_grid_p.size[0] - 2 < 1) {
        nz = 0;
      } else {
        if (out->threshold_grid_p.size[0] < 1) {
          rtDynamicBoundsError(1, 1, out->threshold_grid_p.size[0], &vq_emlrtBCI);
        }

        if ((out->threshold_grid_p.size[0] - 2 < 1) ||
            (out->threshold_grid_p.size[0] - 2 > out->threshold_grid_p.size[0]))
        {
          rtDynamicBoundsError(out->threshold_grid_p.size[0] - 2, 1,
                               out->threshold_grid_p.size[0], &wq_emlrtBCI);
        }

        nz = out->threshold_grid_p.size[0] - 2;
      }

      tmp_size[1] = nz;
      indexShapeCheck(out->threshold_grid_p.size[0], tmp_size);
      if ((b_input_sizes_idx_1 != nz) && ((b_input_sizes_idx_1 != 1) && (nz != 1)))
      {
        emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, nz, &eb_emlrtECI);
      }

      if (griddy_ngrid - 1 < 2) {
        b_loop_ub = 0;
        c_input_sizes_idx_1 = 0;
      } else {
        b_loop_ub = 1;
        if (griddy_ngrid - 1 > griddy_ngrid) {
          rtDynamicBoundsError(griddy_ngrid - 1, 1, griddy_ngrid, &uq_emlrtBCI);
        }

        c_input_sizes_idx_1 = griddy_ngrid - 1;
      }

      if (b_input_sizes_idx_1 == nz) {
        input_sizes_idx_1 = F0_star->size[0];
        F0_star->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(F0_star, input_sizes_idx_1);
        F0_star_data = F0_star->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          F0_star_data[i] = (out->threshold_grid_p.data[acj0 + i] -
                             out->threshold_grid_p.data[i]) / 2.0;
        }
      } else {
        binary_expand_op_75(F0_star, out, acj0, input_sizes_idx_1, nz);
        F0_star_data = F0_star->data;
      }

      nz = c_input_sizes_idx_1 - b_loop_ub;
      if (nz != F0_star->size[0]) {
        rtSizeEq1DError(nz, F0_star->size[0], &fb_emlrtECI);
      }

      for (i = 0; i < nz; i++) {
        threshold_grid_pwidth_data[b_loop_ub + i] = F0_star_data[i];
      }

      if (out->threshold_grid_p.size[0] < 2) {
        rtDynamicBoundsError(2, 1, out->threshold_grid_p.size[0], &bd_emlrtBCI);
      }

      if (out->threshold_grid_p.size[0] < 1) {
        rtDynamicBoundsError(1, 1, out->threshold_grid_p.size[0], &cd_emlrtBCI);
      }

      threshold_grid_pwidth_data[0] = (out->threshold_grid_p.data[1] -
        out->threshold_grid_p.data[0]) / 2.0;
      if (out->threshold_grid_p.size[0] < 1) {
        rtDynamicBoundsError(out->threshold_grid_p.size[0], 1,
                             out->threshold_grid_p.size[0], &dd_emlrtBCI);
      }

      if ((out->threshold_grid_p.size[0] - 1 < 1) || (out->
           threshold_grid_p.size[0] - 1 > out->threshold_grid_p.size[0])) {
        rtDynamicBoundsError(out->threshold_grid_p.size[0] - 1, 1,
                             out->threshold_grid_p.size[0], &ed_emlrtBCI);
      }

      input_sizes_idx_1 = threshold_grid_pwidth_size;
      threshold_grid_pwidth_data[threshold_grid_pwidth_size - 1] =
        (out->threshold_grid_p.data[out->threshold_grid_p.size[0] - 1] -
         out->threshold_grid_p.data[out->threshold_grid_p.size[0] - 2]) / 2.0;
      emxReserve_real_T(F0_star);
      (*(int (*)[1])F0_star->size)[0] = dist_beta(out->threshold_grid_p.data,
        out->threshold_grid_p.size[0], expl_temp.a0_beta, expl_temp.b0_beta,
        F0_star->data);
      c_log(F0_star);
      F0_star_data = F0_star->data;
      nz = F0_star->size[0];
      griddy_logprior_size = F0_star->size[0];
      for (i = 0; i < nz; i++) {
        griddy_logprior_data[i] = F0_star_data[i];
      }

      acj0 = F0_star->size[0];
      F0_star->size[0] = threshold_grid_pwidth_size;
      emxEnsureCapacity_real_T(F0_star, acj0);
      F0_star_data = F0_star->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        F0_star_data[i] = threshold_grid_pwidth_data[i];
      }

      c_log(F0_star);
      F0_star_data = F0_star->data;
      if ((nz != F0_star->size[0]) && ((nz != 1) && (F0_star->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(nz, F0_star->size[0], &gb_emlrtECI);
      }

      if (griddy_logprior_size == F0_star->size[0]) {
        for (i = 0; i < nz; i++) {
          griddy_logprior_data[i] += F0_star_data[i];
        }
      } else {
        binary_expand_op_74(griddy_logprior_data, &griddy_logprior_size, F0_star);
      }

      /* prior mass per candidate */
    }
  } else {
    threshold_sampler_size[1] = 4;
    threshold_sampler_data[0] = 'n';
    threshold_sampler_data[1] = 'o';
    threshold_sampler_data[2] = 'n';
    threshold_sampler_data[3] = 'e';
    use_grid = false;
    collapsed = false;
  }

  CAPN = expl_temp.N0 + expl_temp.MM;

  /* independent of verbose (which also gates the confidence-band/correlation-between-draws dumps in the *_replication.m scripts) -- always prints "draw g of CAPN" to the command window every print_every draws, diary-toggled below so it's never written into replication_results.txt while a diary log is active */
  /*  Derived sizes */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];
  if (expl_temp.sign_restrictions.size[0] != 0) {
    if (expl_temp.sign_restrictions.size[0] != endogenous_variables->size[1]) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    } else {
      has_dummies_size = isMember(expl_temp.sign_restrictions.data,
        expl_temp.sign_restrictions.size[0], has_dummies_data);
      input_sizes_idx_1 = has_dummies_size;
      for (i = 0; i < input_sizes_idx_1; i++) {
        has_dummies_data[i] = !has_dummies_data[i];
      }

      b_dummy_eq_data.data = &has_dummies_data[0];
      b_dummy_eq_data.size = &has_dummies_size;
      b_dummy_eq_data.allocatedSize = 5;
      b_dummy_eq_data.numDimensions = 1;
      b_dummy_eq_data.canFreeData = false;
      if (any(&b_dummy_eq_data)) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
    }
  }

  k = shock_series->size[1];

  /*  Classical LP for initial values (unnormalized point estimates only) */
  /*  Uses `threshold_level` (the fixed threshold, or the starting value when */
  /*  the threshold is estimated). */
  emxInit_real_T(&dummies_all, 2);
  dummy_setup_fcn(expl_temp.dummies, expl_temp.dummy_equations.data,
                  expl_temp.dummy_equations.size, expl_temp.dummies1,
                  expl_temp.dummies2, T, endogenous_variables->size[1],
                  dummies_all, dummy_eq_data, dummy_eq_size);
  dummies_all_data = dummies_all->data;

  /* dummies and which equations they enter */
  emxInit_real_T(&b_dummies_all, 2);
  input_sizes_idx_1 = b_dummies_all->size[0] * b_dummies_all->size[1];
  b_dummies_all->size[0] = dummies_all->size[0];
  b_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(b_dummies_all, input_sizes_idx_1);
  zs_data = b_dummies_all->data;
  input_sizes_idx_1 = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= input_sizes_idx_1; i++) {
    zs_data[i] = dummies_all_data[i];
  }

  tmp_size[0] = dummy_eq_size[0];
  tmp_size[1] = dummy_eq_size[1];
  input_sizes_idx_1 = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (input_sizes_idx_1 >= 0) {
    memcpy(&c_dummy_eq_data[0], &dummy_eq_data[0], (unsigned int)
           (input_sizes_idx_1 + 1) * sizeof(bool));
  }

  emxInit_real_T(&x_other_lags, 2);
  emxInit_real_T(&b0_v_bh, 2);
  emxInit_real_T(&prmtr_point_store, 2);
  CLP_logistic_smoothing_fcn(endogenous_variables,
    expl_temp.block_exogenous_controls, shock_series, b_dummies_all,
    c_dummy_eq_data, tmp_size, regime_indicator, expl_temp.logistic_gamma,
    expl_temp.threshold_level.data[0], expl_temp.h_max, expl_temp.p,
    expl_temp.ld, expl_temp.leads, expl_temp.ps, expl_temp.trend, b0_v_bh,
    x_other_lags, prmtr_point_store);
  input_sizes_idx_1 = b_dummies_all->size[0] * b_dummies_all->size[1];
  b_dummies_all->size[0] = dummies_all->size[0];
  b_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(b_dummies_all, input_sizes_idx_1);
  zs_data = b_dummies_all->data;
  input_sizes_idx_1 = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= input_sizes_idx_1; i++) {
    zs_data[i] = dummies_all_data[i];
  }

  input_sizes[0] = dummy_eq_size[0];
  input_sizes[1] = dummy_eq_size[1];
  input_sizes_idx_1 = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (input_sizes_idx_1 >= 0) {
    memcpy(&c_dummy_eq_data[0], &dummy_eq_data[0], (unsigned int)
           (input_sizes_idx_1 + 1) * sizeof(bool));
  }

  CLP_logistic_smoothing_diff_fcn(endogenous_variables,
    expl_temp.block_exogenous_controls, shock_series, b_dummies_all,
    c_dummy_eq_data, input_sizes, regime_indicator, expl_temp.logistic_gamma,
    expl_temp.threshold_level.data[0], expl_temp.h_max, expl_temp.p,
    expl_temp.ld, expl_temp.leads, expl_temp.ps, expl_temp.trend, b0_v_bh,
    x_other_lags, prmtr_point_store);
  prmtr_point_store_data = prmtr_point_store->data;
  x_other_lags_data = x_other_lags->data;
  input_sizes_idx_1 = b_dummies_all->size[0] * b_dummies_all->size[1];
  b_dummies_all->size[0] = dummies_all->size[0];
  b_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(b_dummies_all, input_sizes_idx_1);
  zs_data = b_dummies_all->data;
  input_sizes_idx_1 = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= input_sizes_idx_1; i++) {
    zs_data[i] = dummies_all_data[i];
  }

  b_dummy_eq_size[0] = dummy_eq_size[0];
  b_dummy_eq_size[1] = dummy_eq_size[1];
  input_sizes_idx_1 = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (input_sizes_idx_1 >= 0) {
    memcpy(&c_dummy_eq_data[0], &dummy_eq_data[0], (unsigned int)
           (input_sizes_idx_1 + 1) * sizeof(bool));
  }

  emxInit_real_T(&sige2, 2);
  b_ARp_fcn(endogenous_variables, b_dummies_all, c_dummy_eq_data,
            b_dummy_eq_size, expl_temp.ld, sige2, b0_v_bh);
  b0_v_bh_data = b0_v_bh->data;
  sige2_data = sige2->data;
  emxFree_real_T(&b_dummies_all);

  /*  Storage */
  d = (double)endogenous_variables->size[1] * (expl_temp.h_max + 1.0);
  if (!(d >= 0.0)) {
    rtNonNegativeError(d, &g_emlrtDCI);
  }

  b_i = (int)floor(d);
  if (d != b_i) {
    rtIntegerError(d, &h_emlrtDCI);
  }

  loop_ub = (int)d;
  if (loop_ub != b_i) {
    rtIntegerError(d, &i_emlrtDCI);
  }

  if (!(expl_temp.scc_lags >= 0.0)) {
    rtNonNegativeError(expl_temp.scc_lags, &j_emlrtDCI);
  }

  if (expl_temp.scc_lags != (int)floor(expl_temp.scc_lags)) {
    rtIntegerError(expl_temp.scc_lags, &k_emlrtDCI);
  }

  empty_non_axis_sizes = ((d != 0.0) && (prmtr_point_store->size[1] != 0));
  b_empty_non_axis_sizes = (loop_ub == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes[1] = prmtr_point_store->size[1];
  } else {
    input_sizes[1] = 0;
  }

  if (b_empty_non_axis_sizes || ((d != 0.0) && ((int)expl_temp.scc_lags != 0)))
  {
    sizes_idx_1 = (int)expl_temp.scc_lags;
  } else {
    sizes_idx_1 = 0;
  }

  emxInit_real_T(&prmtr_lag_store, 2);
  input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = loop_ub;
  i1 = input_sizes[1] + sizes_idx_1;
  prmtr_lag_store->size[1] = i1;
  emxEnsureCapacity_real_T(prmtr_lag_store, input_sizes_idx_1);
  prmtr_lag_store_data = prmtr_lag_store->data;
  input_sizes_idx_1 = input_sizes[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (gi = 0; gi < loop_ub; gi++) {
      prmtr_lag_store_data[gi + prmtr_lag_store->size[0] * i] = 0.0;
    }
  }

  for (i = 0; i < sizes_idx_1; i++) {
    for (gi = 0; gi < loop_ub; gi++) {
      prmtr_lag_store_data[gi + prmtr_lag_store->size[0] * (i + input_sizes[1])]
        = 0.0;
    }
  }

  emxInit_real_T(&leads_lag_store, 2);
  leads_lag_store_data = leads_lag_store->data;
  leads_lag_store->size[0] = 0;
  leads_lag_store->size[1] = 0;

  /* MATLAB Coder: defined on every path */
  emxInit_real_T(&prmtr_level_store, 2);
  i2 = prmtr_lag_store->size[0];
  input_sizes_idx_1 = prmtr_level_store->size[0] * prmtr_level_store->size[1];
  prmtr_level_store->size[0] = prmtr_lag_store->size[0];
  prmtr_level_store->size[1] = i1;
  emxEnsureCapacity_real_T(prmtr_level_store, input_sizes_idx_1);
  prmtr_level_store_data = prmtr_level_store->data;
  input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    prmtr_level_store_data[i] = 0.0;
  }

  if (expl_temp.leads == 1.0) {
    n_bh = d * (double)shock_series->size[1];
    if (!(n_bh >= 0.0)) {
      rtNonNegativeError(n_bh, &l_emlrtDCI);
    }

    if (n_bh != (int)n_bh) {
      rtIntegerError(n_bh, &m_emlrtDCI);
    }

    L_sc = (double)shock_series->size[1] * expl_temp.p;
    if (!(L_sc >= 0.0)) {
      rtNonNegativeError(L_sc, &n_emlrtDCI);
    }

    if (L_sc != (int)floor(L_sc)) {
      rtIntegerError(L_sc, &o_emlrtDCI);
    }

    input_sizes_idx_1 = leads_lag_store->size[0] * leads_lag_store->size[1];
    leads_lag_store->size[0] = (int)n_bh;
    leads_lag_store->size[1] = (int)L_sc;
    emxEnsureCapacity_real_T(leads_lag_store, input_sizes_idx_1);
    leads_lag_store_data = leads_lag_store->data;
    input_sizes_idx_1 = (int)n_bh * (int)L_sc;
    for (i = 0; i < input_sizes_idx_1; i++) {
      leads_lag_store_data[i] = 0.0;
    }

    /* k*p columns: with k>1 shock series (e.g., sign asymmetry), up to k*min(p,h) columns are stored per row (was p, which MATLAB silently grew; results unaffected) */
  }

  /* Dummies: dummies_all (T x d) and dummy_eq (N x d logical, which equations */
  /* each dummy enters) from dummy_setup_fcn.m above; draws of their */
  /* coefficients are kept by horizon and equation for the next sweep */
  b_dummy_eq_data.data = &dummy_eq_data[0];
  b_dummy_eq_data.size = &dummy_eq_size[0];
  b_dummy_eq_data.allocatedSize = 70;
  b_dummy_eq_data.numDimensions = 2;
  b_dummy_eq_data.canFreeData = false;
  c_any(&b_dummy_eq_data, b_zs);
  hmask_data = b_zs->data;
  c_loop_ub = b_zs->size[0];
  has_dummies_size = b_zs->size[0];
  for (i = 0; i < c_loop_ub; i++) {
    has_dummies_data[i] = hmask_data[i];
  }

  /* N x 1 */
  d1 = expl_temp.h_max + 1.0;
  if (!(expl_temp.h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(expl_temp.h_max + 1.0, &p_emlrtDCI);
  }

  i3 = (int)floor(expl_temp.h_max + 1.0);
  if (expl_temp.h_max + 1.0 != i3) {
    rtIntegerError(expl_temp.h_max + 1.0, &q_emlrtDCI);
  }

  emxInit_real_T(&dummies_lag_store, 3);
  d_loop_ub = (int)(expl_temp.h_max + 1.0);
  input_sizes_idx_1 = dummies_lag_store->size[0] * dummies_lag_store->size[1] *
    dummies_lag_store->size[2];
  dummies_lag_store->size[0] = (int)(expl_temp.h_max + 1.0);
  dummies_lag_store->size[1] = dummies_all->size[1];
  dummies_lag_store->size[2] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(dummies_lag_store, input_sizes_idx_1);
  dummies_lag_store_data = dummies_lag_store->data;
  input_sizes_idx_1 = (int)(expl_temp.h_max + 1.0) * dummies_all->size[1] *
    endogenous_variables->size[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    dummies_lag_store_data[i] = 0.0;
  }

  if (!(expl_temp.MM >= 0.0)) {
    rtNonNegativeError(expl_temp.MM, &r_emlrtDCI);
  }

  b_input_sizes_idx_1 = (int)floor(expl_temp.MM);
  if (expl_temp.MM != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &s_emlrtDCI);
  }

  i4 = (shock_series->size[1] << 1) * endogenous_variables->size[1];
  d2 = (double)i4 * (expl_temp.h_max + 1.0);
  if (!(d2 >= 0.0)) {
    rtNonNegativeError(d2, &t_emlrtDCI);
  }

  i5 = (int)floor(d2);
  if (d2 != i5) {
    rtIntegerError(d2, &u_emlrtDCI);
  }

  b_loop_ub = (int)expl_temp.MM;
  nz = out->irfmm->size[0] * out->irfmm->size[1];
  out->irfmm->size[0] = b_loop_ub;
  e_loop_ub = (int)d2;
  out->irfmm->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(out->irfmm, nz);
  input_sizes_idx_1 = b_loop_ub * e_loop_ub;
  for (gi = 0; gi < input_sizes_idx_1; gi++) {
    out->irfmm->data[gi] = 0.0;
  }

  /* Orders of serial correlation reported: 1st, plus L+1 and L+4 for L lagged */
  /* previous-horizon disturbances ([1 2 5] in the baseline with L = 1) */
  L_sc = fmin(expl_temp.scc_lags, expl_temp.h_max);
  out->sc_orders[0] = 1.0;
  out->sc_orders[1] = L_sc + 1.0;
  out->sc_orders[2] = L_sc + 4.0;
  if (b_loop_ub != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &v_emlrtDCI);
  }

  if (loop_ub != b_i) {
    rtIntegerError(d, &w_emlrtDCI);
  }

  nz = out->corrmm->size[0] * out->corrmm->size[1];
  out->corrmm->size[0] = b_loop_ub;
  out->corrmm->size[1] = loop_ub;
  emxEnsureCapacity_real_T(out->corrmm, nz);
  acj0 = b_loop_ub * loop_ub;
  for (gi = 0; gi < acj0; gi++) {
    out->corrmm->data[gi] = 0.0;
  }

  nz = out->corr5mm->size[0] * out->corr5mm->size[1];
  out->corr5mm->size[0] = b_loop_ub;
  out->corr5mm->size[1] = loop_ub;
  emxEnsureCapacity_real_T(out->corr5mm, nz);
  for (gi = 0; gi < acj0; gi++) {
    out->corr5mm->data[gi] = 0.0;
  }

  nz = out->corr2mm->size[0] * out->corr2mm->size[1];
  out->corr2mm->size[0] = b_loop_ub;
  out->corr2mm->size[1] = loop_ub;
  emxEnsureCapacity_real_T(out->corr2mm, nz);
  for (gi = 0; gi < acj0; gi++) {
    out->corr2mm->data[gi] = 0.0;
  }

  if (b_loop_ub != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &x_emlrtDCI);
  }

  if (expl_temp.h_max + 1.0 != i3) {
    rtIntegerError(expl_temp.h_max + 1.0, &y_emlrtDCI);
  }

  nz = out->corrhmm->size[0] * out->corrhmm->size[1];
  out->corrhmm->size[0] = b_loop_ub;
  out->corrhmm->size[1] = (int)(expl_temp.h_max + 1.0);
  emxEnsureCapacity_real_T(out->corrhmm, nz);
  nz = b_loop_ub * (int)(expl_temp.h_max + 1.0);
  for (gi = 0; gi < nz; gi++) {
    out->corrhmm->data[gi] = 0.0;
  }

  if (b_loop_ub != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &ab_emlrtDCI);
  }

  if (e_loop_ub != i5) {
    rtIntegerError(d2, &bb_emlrtDCI);
  }

  nz = out->irfdiffmm->size[0] * out->irfdiffmm->size[1];
  out->irfdiffmm->size[0] = b_loop_ub;
  out->irfdiffmm->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(out->irfdiffmm, nz);
  for (gi = 0; gi < input_sizes_idx_1; gi++) {
    out->irfdiffmm->data[gi] = 0.0;
  }

  emxInit_real_T(&sig2_store, 1);
  if (loop_ub != b_i) {
    rtIntegerError(d, &cb_emlrtDCI);
  }

  nz = sig2_store->size[0];
  sig2_store->size[0] = loop_ub;
  emxEnsureCapacity_real_T(sig2_store, nz);
  sig2_store_data = sig2_store->data;
  if (loop_ub != b_i) {
    rtIntegerError(d, &cb_emlrtDCI);
  }

  for (gi = 0; gi < loop_ub; gi++) {
    sig2_store_data[gi] = 0.0;
  }

  /* MATLAB Coder: defined on every path (used only by the collapsed sampler) */
  if (expl_temp.estimate_threshold) {
    if (b_loop_ub != b_input_sizes_idx_1) {
      rtIntegerError(expl_temp.MM, &db_emlrtDCI);
    }

    nz = out->thresholdmm->size[0] * out->thresholdmm->size[1];
    out->thresholdmm->size[0] = b_loop_ub;
    out->thresholdmm->size[1] = 1;
    emxEnsureCapacity_real_T(out->thresholdmm, nz);
    for (i = 0; i < b_loop_ub; i++) {
      out->thresholdmm->data[i] = 0.0;
    }

    if (!(CAPN >= 0.0)) {
      rtNonNegativeError(CAPN, &eb_emlrtDCI);
    }

    if (CAPN != (int)floor(CAPN)) {
      rtIntegerError(CAPN, &fb_emlrtDCI);
    }

    b_input_sizes_idx_1 = (int)CAPN;
    nz = out->thresholdmm_all->size[0] * out->thresholdmm_all->size[1];
    out->thresholdmm_all->size[0] = (int)CAPN;
    out->thresholdmm_all->size[1] = 1;
    emxEnsureCapacity_real_T(out->thresholdmm_all, nz);
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      out->thresholdmm_all->data[i] = 0.0;
    }

    if (use_grid) {
      accept = rtNaN;

      /* not applicable -- griddy/collapsed always draw a fresh exact value, there's no accept/reject step to count */
      threshold_grid_prob_sum_size = griddy_ngrid;
      if (griddy_ngrid - 1 >= 0) {
        memset(&threshold_grid_prob_sum_data[0], 0, (unsigned int)griddy_ngrid *
               sizeof(double));
      }

      /* running sum of each post-burn-in sweep's normalized grid probabilities (Rao-Blackwellized threshold posterior) */
    } else {
      accept = 0.0;
    }
  } else {
    out->thresholdmm->size[0] = 0;
    out->thresholdmm->size[1] = 1;
    out->thresholdmm_all->size[0] = 0;
    out->thresholdmm_all->size[1] = 1;
    accept = rtNaN;
  }

  /*  Precompute the parts of x (and of y) that do not vary across draws */
  nz = (expl_temp.ld == 1.0);
  p_run = expl_temp.p + (double)nz;

  /*  scc_origin (default 'same'): projection origin of the previous-horizon */
  /*    disturbance used as the serial correlation control when ld=1. 'same' uses */
  /*    eps^{(h-1)}_{t+h-1} from the same origin t, as in the paper. 'next' reproduces */
  /*    the code before November 2026, in which a storage offset meant that, with */
  /*    long differences only, the control was eps^{(h-1)}_{t+h} from origin t+1. */
  /*    Levels (ld=0) are unaffected: both settings give the same-origin control. */
  b_strcmp(bv);
  tmp_size[1] = 2;
  for (i = 0; i < 2; i++) {
    tmp_data[i] = bv[i];
  }

  if (!vectorAny(tmp_data, tmp_size)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  if ((expl_temp.ld == 1.0) && c_strcmp(expl_temp.scc_origin)) {
    b = true;
  } else {
    b = false;
  }

  /*  extra rows before the stored disturbances */
  errors_rows = ((double)T - (double)nz) + (double)b;

  /*  'same': T rows; 'next' (legacy): T-(ld==1) */
  emxInit_cell_wrap_0(&x_raw_base);
  b_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], x_raw_base);
  x_raw_base_data = x_raw_base->data;
  emxInit_cell_wrap_0(&U_xb);
  b_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], U_xb);
  U_xb_data = U_xb->data;

  /* only filled for threshold_sampler=='collapsed', at threshold_loglik_horizons */
  emxInit_cell_wrap_21(&fus_base);
  c_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], fus_base);
  fus_base_data = fus_base->data;

  /* regime-difference prior precision per regressor (all zero unless opts.lambda_regime_diff is finite) */
  emxInit_cell_wrap_0(&x_tail_regime);
  b_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], x_tail_regime);
  x_tail_regime_data = x_tail_regime->data;
  emxInit_cell_wrap_21(&y_base);
  c_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], y_base);
  y_base_data = y_base->data;
  if (expl_temp.h_max + 1.0 != i3) {
    rtIntegerError(expl_temp.h_max + 1.0, &gb_emlrtDCI);
  }

  emxInit_uint32_T(&n_x_precomp);
  nz = n_x_precomp->size[0] * n_x_precomp->size[1];
  n_x_precomp->size[0] = d_loop_ub;
  n_x_precomp->size[1] = endogenous_variables->size[1];
  emxEnsureCapacity_uint32_T(n_x_precomp, nz);
  n_x_precomp_data = n_x_precomp->data;
  nz = (int)(expl_temp.h_max + 1.0) * endogenous_variables->size[1];
  for (i = 0; i < nz; i++) {
    n_x_precomp_data[i] = 0U;
  }

  emxInit_cell_wrap_0(&x_base);
  b_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], x_base);
  x_base_data = x_base->data;

  /* MATLAB Coder: created on every path, every element defined (filled only when the threshold is fixed) */
  emxInit_cell_wrap_21(&F0_base);
  c_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], F0_base);
  F0_base_data = F0_base->data;
  emxInit_cell_wrap_21(&F1_base);
  c_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], F1_base);
  F1_base_data = F1_base->data;
  emxInit_cell_wrap_0(&b0_v_base);
  b_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], b0_v_base);
  b0_v_base_data = b0_v_base->data;
  emxInit_cell_wrap_21(&b0_m_base);
  c_repmat(expl_temp.h_max + 1.0, endogenous_variables->size[1], b0_m_base);
  b0_m_base_data = b0_m_base->data;
  if (expl_temp.h_max != expl_temp.h_max) {
    rtIntegerError(expl_temp.h_max, &hb_emlrtDCI);
  }

  emxInit_real_T(&xb, 2);
  xb_data = xb->data;
  emxInit_real_T(&xt, 2);
  xt_data = xt->data;
  emxInit_real_T(&F1, 1);
  emxInit_real_T(&errors_g, 2);
  emxInit_real_T(&errors_hg, 2);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&betag, 1);
  emxInit_real_T(&Bayes_irfs_upper, 2);
  Bayes_irfs_upper_data = Bayes_irfs_upper->data;
  emxInit_int32_T(&r, 2);
  emxInit_real_T(&r1, 3);
  emxInit_real_T(&r2, 3);
  emxInit_real_T(&b_shock_series, 2);
  emxInit_real_T(&b_expl_temp, 2);
  emxInit_real_T(&b_xt, 2);
  for (hh = 0; hh < d_loop_ub; hh++) {
    if (N - 1 >= 0) {
      n_bh = (double)T - (double)hh;
      if (p_run + 1.0 > n_bh) {
        n_x = 0;
        nz = 0;
      } else {
        if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
          rtIntegerError(p_run + 1.0, &jc_emlrtDCI);
        }

        if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) > shock_series->
             size[0])) {
          rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->size[0],
                               &ih_emlrtBCI);
        }

        n_x = (int)(p_run + 1.0) - 1;
        if (((int)n_bh < 1) || ((int)n_bh > shock_series->size[0])) {
          rtDynamicBoundsError((int)n_bh, 1, shock_series->size[0], &jh_emlrtBCI);
        }

        nz = (int)n_bh;
      }

      if (k < 1) {
        c_i = 0;
      } else {
        c_i = k;
      }

      logprior = ((double)T - p_run) - (double)hh;
      if (hh > 0) {
        acj0 = 0;
        if (hh > o_scc_lags) {
          acj0 = hh - (int)o_scc_lags;
        }

        ac_width = (double)hh - (double)acj0;
      } else {
        ac_width = 0.0;
      }

      hi_idx = ((double)T - p_run) - (double)hh;
      n_xnd = nz - n_x;
      b1 = ((n_xnd != 0) && (c_i != 0));
    }

    for (ii = 0; ii < N; ii++) {
      signed char e_input_sizes_idx_1;
      bool b2;
      if (o_ld == 1.0) {
        L_sc = (p_run + 1.0) + (double)hh;
        if (L_sc > T) {
          input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &hc_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                 &ch_emlrtBCI);
          }

          input_sizes_idx_1 = (int)L_sc - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &dh_emlrtBCI);
          }

          nz = T;
        }

        L_sc = ((double)T - (double)hh) - 1.0;
        if ((p_run + 1.0) - 1.0 > L_sc) {
          c_input_sizes_idx_1 = 0;
          acj0 = 0;
        } else {
          if ((p_run + 1.0) - 1.0 != (int)floor((p_run + 1.0) - 1.0)) {
            rtIntegerError((p_run + 1.0) - 1.0, &gc_emlrtDCI);
          }

          if (((int)((p_run + 1.0) - 1.0) < 1) || ((int)((p_run + 1.0) - 1.0) >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)((p_run + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &ah_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)((p_run + 1.0) - 1.0) - 1;
          if (!(L_sc >= 1.0) || ((int)L_sc > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                 &bh_emlrtBCI);
          }

          acj0 = (int)L_sc;
        }

        if (ii + 1 > N) {
          rtDynamicBoundsError(ii + 1, 1, N, &fd_emlrtBCI);
        }

        b_loop_ub = nz - input_sizes_idx_1;
        b_input_sizes_idx_1 = acj0 - c_input_sizes_idx_1;
        if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 1) &&
             (b_input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_loop_ub, b_input_sizes_idx_1,
            &hb_emlrtECI);
        }

        if (b_loop_ub == b_input_sizes_idx_1) {
          acj0 = y_base->size[0] - 1;
          if (hh > y_base->size[0] - 1) {
            rtDynamicBoundsError(hh, 0, y_base->size[0] - 1, &n_emlrtBCI);
          }

          b_input_sizes_idx_1 = y_base->size[1] - 1;
          if (ii > y_base->size[1] - 1) {
            rtDynamicBoundsError(ii, 0, y_base->size[1] - 1, &n_emlrtBCI);
          }

          nz = y_base_data[hh + y_base->size[0] * ii].f1->size[0];
          y_base_data[hh + y_base->size[0] * ii].f1->size[0] = b_loop_ub;
          emxEnsureCapacity_real_T(y_base_data[hh + y_base->size[0] * ii].f1, nz);
          for (gi = 0; gi < b_loop_ub; gi++) {
            if (hh > acj0) {
              rtDynamicBoundsError(hh, 0, acj0, &n_emlrtBCI);
            }

            if (ii > b_input_sizes_idx_1) {
              rtDynamicBoundsError(ii, 0, b_input_sizes_idx_1, &n_emlrtBCI);
            }

            y_base_data[hh + y_base->size[0] * ii].f1->data[gi] =
              endogenous_variables_data[(input_sizes_idx_1 + gi) +
              endogenous_variables->size[0] * ii] - endogenous_variables_data
              [(c_input_sizes_idx_1 + gi) + endogenous_variables->size[0] * ii];
          }
        } else {
          binary_expand_op_47(y_base, hh, ii, endogenous_variables,
                              input_sizes_idx_1, nz, c_input_sizes_idx_1, acj0);
          y_base_data = y_base->data;
        }
      } else {
        L_sc = (p_run + 1.0) + (double)hh;
        if (L_sc > T) {
          b_input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &ic_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                 &gh_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)L_sc - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &hh_emlrtBCI);
          }

          nz = T;
        }

        if (ii + 1 > N) {
          rtDynamicBoundsError(ii + 1, 1, N, &eh_emlrtBCI);
        }

        c_input_sizes_idx_1 = y_base->size[0] - 1;
        if (hh > y_base->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, y_base->size[0] - 1, &fh_emlrtBCI);
        }

        b_loop_ub = y_base->size[1] - 1;
        if (ii > y_base->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, y_base->size[1] - 1, &fh_emlrtBCI);
        }

        acj0 = nz - b_input_sizes_idx_1;
        nz = y_base_data[hh + y_base->size[0] * ii].f1->size[0];
        y_base_data[hh + y_base->size[0] * ii].f1->size[0] = acj0;
        emxEnsureCapacity_real_T(y_base_data[hh + y_base->size[0] * ii].f1, nz);
        for (gi = 0; gi < acj0; gi++) {
          if (hh > c_input_sizes_idx_1) {
            rtDynamicBoundsError(hh, 0, c_input_sizes_idx_1, &fh_emlrtBCI);
          }

          if (ii > b_loop_ub) {
            rtDynamicBoundsError(ii, 0, b_loop_ub, &fh_emlrtBCI);
          }

          y_base_data[hh + y_base->size[0] * ii].f1->data[gi] =
            endogenous_variables_data[(b_input_sizes_idx_1 + gi) +
            endogenous_variables->size[0] * ii];
        }
      }

      if (rtIsNaN(logprior)) {
        nz = jfus->size[0] * jfus->size[1];
        jfus->size[0] = 1;
        jfus->size[1] = 1;
        emxEnsureCapacity_real_T(jfus, nz);
        jfus_data = jfus->data;
        jfus_data[0] = rtNaN;
      } else if (logprior < 1.0) {
        jfus->size[0] = 1;
        jfus->size[1] = 0;
      } else {
        nz = jfus->size[0] * jfus->size[1];
        jfus->size[0] = 1;
        jfus->size[1] = (int)(logprior - 1.0) + 1;
        emxEnsureCapacity_real_T(jfus, nz);
        jfus_data = jfus->data;
        nz = (int)(logprior - 1.0);
        for (gi = 0; gi <= nz; gi++) {
          jfus_data[gi] = (double)gi + 1.0;
        }
      }

      if (!(hi_idx >= 0.0)) {
        rtNonNegativeError(hi_idx, &ib_emlrtDCI);
      }

      if (hi_idx != (int)floor(hi_idx)) {
        rtIntegerError(hi_idx, &jb_emlrtDCI);
      }

      input_sizes_idx_1 = jfus->size[1];
      nz = b_jfus->size[0];
      b_jfus->size[0] = jfus->size[1];
      emxEnsureCapacity_real_T(b_jfus, nz);
      b_jfus_data = b_jfus->data;
      for (gi = 0; gi < input_sizes_idx_1; gi++) {
        b_jfus_data[gi] = jfus_data[gi];
      }

      repmat(b_jfus, expl_temp.trend, b0_v_bh);
      b0_v_bh_data = b0_v_bh->data;
      if (b1) {
        acj0 = n_xnd;
      } else if ((int)hi_idx != 0) {
        acj0 = (int)hi_idx;
      } else if ((b0_v_bh->size[0] != 0) && (b0_v_bh->size[1] != 0)) {
        acj0 = b0_v_bh->size[0];
      } else {
        if (n_xnd >= 0) {
          acj0 = n_xnd;
        } else {
          acj0 = 0;
        }

        if ((int)hi_idx > acj0) {
          acj0 = (int)hi_idx;
        }

        if (b0_v_bh->size[0] > acj0) {
          acj0 = b0_v_bh->size[0];
        }
      }

      if ((n_xnd != acj0) && ((n_xnd != 0) && (c_i != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if (((int)hi_idx != acj0) && ((int)hi_idx != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b0_v_bh->size[0] != acj0) && ((b0_v_bh->size[0] != 0) &&
           (b0_v_bh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (acj0 == 0);
      if (empty_non_axis_sizes || b1) {
        d_input_sizes_idx_1 = (signed char)c_i;
      } else {
        d_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || ((int)hi_idx != 0)) {
        e_input_sizes_idx_1 = 1;
      } else {
        e_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || ((b0_v_bh->size[0] != 0) && (b0_v_bh->size[1]
            != 0))) {
        sizes_idx_1 = b0_v_bh->size[1];
      } else {
        sizes_idx_1 = 0;
      }

      nz = b_shock_series->size[0] * b_shock_series->size[1];
      b_shock_series->size[0] = n_xnd;
      b_shock_series->size[1] = c_i;
      emxEnsureCapacity_real_T(b_shock_series, nz);
      zs_data = b_shock_series->data;
      for (gi = 0; gi < c_i; gi++) {
        for (i = 0; i < n_xnd; i++) {
          zs_data[i + b_shock_series->size[0] * gi] = shock_series_data[(n_x + i)
            + shock_series->size[0] * gi];
        }
      }

      nz = xb->size[0] * xb->size[1];
      xb->size[0] = acj0;
      xb->size[1] = (d_input_sizes_idx_1 + e_input_sizes_idx_1) + sizes_idx_1;
      emxEnsureCapacity_real_T(xb, nz);
      xb_data = xb->data;
      nz = d_input_sizes_idx_1;
      for (gi = 0; gi < nz; gi++) {
        for (i = 0; i < acj0; i++) {
          xb_data[i + xb->size[0] * gi] = zs_data[i + acj0 * gi];
        }
      }

      nz = e_input_sizes_idx_1;
      for (gi = 0; gi < nz; gi++) {
        for (i = 0; i < acj0; i++) {
          xb_data[i + xb->size[0] * d_input_sizes_idx_1] = 1.0;
        }
      }

      for (gi = 0; gi < sizes_idx_1; gi++) {
        for (i = 0; i < acj0; i++) {
          xb_data[i + xb->size[0] * ((gi + d_input_sizes_idx_1) +
            e_input_sizes_idx_1)] = b0_v_bh_data[i + acj0 * gi];
        }
      }

      b2 = !isequal(expl_temp.block_exogenous_controls);
      if (b2) {
        L_sc = (double)T - (double)hh;
        if (p_run + 1.0 > L_sc) {
          c_input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
            rtIntegerError(p_run + 1.0, &fc_emlrtDCI);
          }

          if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
               expl_temp.block_exogenous_controls->size[0])) {
            rtDynamicBoundsError((int)(p_run + 1.0), 1,
                                 expl_temp.block_exogenous_controls->size[0],
                                 &xg_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
          if (((int)L_sc < 1) || ((int)L_sc >
                                  expl_temp.block_exogenous_controls->size[0]))
          {
            rtDynamicBoundsError((int)L_sc, 1,
                                 expl_temp.block_exogenous_controls->size[0],
                                 &yg_emlrtBCI);
          }

          nz = (int)L_sc;
        }

        b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
        if (b_empty_non_axis_sizes) {
          b_loop_ub = xb->size[0];
        } else {
          input_sizes_idx_1 = nz - c_input_sizes_idx_1;
          if ((input_sizes_idx_1 != 0) &&
              (expl_temp.block_exogenous_controls->size[1] != 0)) {
            b_loop_ub = input_sizes_idx_1;
          } else {
            b_loop_ub = xb->size[0];
            if (input_sizes_idx_1 > xb->size[0]) {
              b_loop_ub = input_sizes_idx_1;
            }
          }
        }

        if ((xb->size[0] != b_loop_ub) && ((xb->size[0] != 0) && (xb->size[1] !=
              0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        acj0 = nz - c_input_sizes_idx_1;
        if ((acj0 != b_loop_ub) && ((acj0 != 0) &&
             (expl_temp.block_exogenous_controls->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (b_loop_ub == 0);
        if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
          b_input_sizes_idx_1 = xb->size[1];
        } else {
          b_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((acj0 != 0) &&
             (expl_temp.block_exogenous_controls->size[1] != 0))) {
          d_input_sizes_idx_1 = (signed char)
            expl_temp.block_exogenous_controls->size[1];
        } else {
          d_input_sizes_idx_1 = 0;
        }

        nz = b_expl_temp->size[0] * b_expl_temp->size[1];
        b_expl_temp->size[0] = acj0;
        f_loop_ub = expl_temp.block_exogenous_controls->size[1];
        b_expl_temp->size[1] = expl_temp.block_exogenous_controls->size[1];
        emxEnsureCapacity_real_T(b_expl_temp, nz);
        zs_data = b_expl_temp->data;
        for (gi = 0; gi < f_loop_ub; gi++) {
          for (i = 0; i < acj0; i++) {
            zs_data[i + b_expl_temp->size[0] * gi] =
              expl_temp.block_exogenous_controls->data[(c_input_sizes_idx_1 + i)
              + expl_temp.block_exogenous_controls->size[0] * gi];
          }
        }

        nz = errors_g->size[0] * errors_g->size[1];
        errors_g->size[0] = b_loop_ub;
        b_N = b_input_sizes_idx_1 + d_input_sizes_idx_1;
        errors_g->size[1] = b_N;
        emxEnsureCapacity_real_T(errors_g, nz);
        errors_g_data = errors_g->data;
        for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
          for (i = 0; i < b_loop_ub; i++) {
            errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + b_loop_ub *
              gi];
          }
        }

        nz = d_input_sizes_idx_1;
        for (gi = 0; gi < nz; gi++) {
          for (i = 0; i < b_loop_ub; i++) {
            errors_g_data[i + errors_g->size[0] * (gi + b_input_sizes_idx_1)] =
              zs_data[i + b_loop_ub * gi];
          }
        }

        sizes_idx_1 = errors_g->size[0];
        nz = xb->size[0] * xb->size[1];
        xb->size[0] = errors_g->size[0];
        xb->size[1] = b_N;
        emxEnsureCapacity_real_T(xb, nz);
        xb_data = xb->data;
        nz = errors_g->size[0] * errors_g->size[1];
        for (gi = 0; gi < nz; gi++) {
          xb_data[gi] = errors_g_data[gi];
        }

        if ((o_ld == 1.0) && (threshold_vec == 0.0)) {
          if (p_run + 1.0 > L_sc) {
            b_input_sizes_idx_1 = 0;
            acj0 = 0;
          } else {
            if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
              rtIntegerError(p_run + 1.0, &ec_emlrtDCI);
            }

            if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                 expl_temp.block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p_run + 1.0), 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &vg_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
            if (((int)L_sc < 1) || ((int)L_sc >
                                    expl_temp.block_exogenous_controls->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &wg_emlrtBCI);
            }

            acj0 = (int)L_sc;
          }

          if (p_run > L_sc - 1.0) {
            b_loop_ub = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (p_run != (int)floor(p_run)) {
              rtIntegerError(p_run, &dc_emlrtDCI);
            }

            if (((int)p_run < 1) || ((int)p_run >
                 expl_temp.block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)p_run, 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &tg_emlrtBCI);
            }

            b_loop_ub = (int)p_run - 1;
            if (!(L_sc - 1.0 >= 1.0) || ((int)(L_sc - 1.0) >
                 expl_temp.block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(L_sc - 1.0), 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &ug_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(L_sc - 1.0);
          }

          f_input_sizes_idx_1 = acj0 - b_input_sizes_idx_1;
          c_input_sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
          if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
              ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1, c_input_sizes_idx_1,
              &ib_emlrtECI);
          }

          L_sc = (double)(xb->size[1] - expl_temp.block_exogenous_controls->
                          size[1]) + 1.0;
          if (L_sc > xb->size[1]) {
            result = 0;
            b_N = 0;
          } else {
            nz = (int)L_sc;
            if ((L_sc < 1.0) || (nz > b_N)) {
              rtDynamicBoundsError(nz, 1, b_N, &rg_emlrtBCI);
            }

            result = nz - 1;
            if (b_N < 1) {
              rtDynamicBoundsError(b_N, 1, b_N, &sg_emlrtBCI);
            }
          }

          if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
            nz = errors_hg->size[0] * errors_hg->size[1];
            errors_hg->size[0] = f_input_sizes_idx_1;
            errors_hg->size[1] = expl_temp.block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(errors_hg, nz);
            errors_hg_data = errors_hg->data;
            for (gi = 0; gi < f_loop_ub; gi++) {
              for (i = 0; i < f_input_sizes_idx_1; i++) {
                errors_hg_data[i + errors_hg->size[0] * gi] =
                  expl_temp.block_exogenous_controls->data[(b_input_sizes_idx_1
                  + i) + expl_temp.block_exogenous_controls->size[0] * gi] -
                  expl_temp.block_exogenous_controls->data[(b_loop_ub + i) +
                  expl_temp.block_exogenous_controls->size[0] * gi];
              }
            }
          } else {
            binary_expand_op_39(errors_hg, &expl_temp, b_input_sizes_idx_1, acj0,
                                b_loop_ub, input_sizes_idx_1);
            errors_hg_data = errors_hg->data;
          }

          input_sizes[0] = errors_g->size[0];
          nz = b_N - result;
          input_sizes[1] = nz;
          rtSubAssignSizeCheck(&input_sizes[0], 2, &errors_hg->size[0], 2,
                               &jb_emlrtECI);
          input_sizes[0] = errors_g->size[0];
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < sizes_idx_1; i++) {
              xb_data[i + xb->size[0] * (result + gi)] = errors_hg_data[i +
                input_sizes[0] * gi];
            }
          }
        }
      }

      x_other_lags->size[0] = 0;
      x_other_lags->size[1] = 0;
      for (jj = 1.0; jj <= o_p; jj++) {
        if (threshold_vec == 0.0) {
          L_sc = (p_run + 1.0) - jj;
          n_bh = ((double)T - (double)hh) - jj;
          if (L_sc > n_bh) {
            b_input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &vb_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &le_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)L_sc - 1;
            if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                   &me_emlrtBCI);
            }

            nz = (int)n_bh;
          }

          b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            b_loop_ub = xb->size[0];
          } else {
            input_sizes_idx_1 = nz - b_input_sizes_idx_1;
            if ((input_sizes_idx_1 != 0) && (endogenous_variables->size[1] != 0))
            {
              b_loop_ub = input_sizes_idx_1;
            } else {
              b_loop_ub = xb->size[0];
              if (input_sizes_idx_1 > xb->size[0]) {
                b_loop_ub = input_sizes_idx_1;
              }
            }
          }

          if ((xb->size[0] != b_loop_ub) && ((xb->size[0] != 0) && (xb->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          acj0 = nz - b_input_sizes_idx_1;
          if ((acj0 != b_loop_ub) && ((acj0 != 0) && (endogenous_variables->
                size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_loop_ub == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            input_sizes_idx_1 = xb->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((acj0 != 0) &&
               (endogenous_variables->size[1] != 0))) {
            d_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          nz = x->size[0] * x->size[1];
          x->size[0] = acj0;
          x->size[1] = N;
          emxEnsureCapacity_real_T(x, nz);
          x_data = x->data;
          for (gi = 0; gi < N; gi++) {
            for (i = 0; i < acj0; i++) {
              x_data[i + x->size[0] * gi] = endogenous_variables_data
                [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0] * gi];
            }
          }

          nz = errors_g->size[0] * errors_g->size[1];
          errors_g->size[0] = b_loop_ub;
          acj0 = input_sizes_idx_1 + d_input_sizes_idx_1;
          errors_g->size[1] = acj0;
          emxEnsureCapacity_real_T(errors_g, nz);
          errors_g_data = errors_g->data;
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + b_loop_ub *
                gi];
            }
          }

          nz = d_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              errors_g_data[i + errors_g->size[0] * (gi + input_sizes_idx_1)] =
                x_data[i + b_loop_ub * gi];
            }
          }

          nz = xb->size[0] * xb->size[1];
          xb->size[0] = errors_g->size[0];
          xb->size[1] = acj0;
          emxEnsureCapacity_real_T(xb, nz);
          xb_data = xb->data;
          nz = errors_g->size[0] * errors_g->size[1];
          for (gi = 0; gi < nz; gi++) {
            xb_data[gi] = errors_g_data[gi];
          }
        }

        if (o_ld == 1.0) {
          if (threshold_vec == 1.0) {
            L_sc = (p_run + 1.0) - jj;
            sig2g = (double)T - (double)hh;
            n_bh = sig2g - jj;
            if (L_sc > n_bh) {
              b_loop_ub = 0;
              nz = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &sb_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &de_emlrtBCI);
              }

              b_loop_ub = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &ee_emlrtBCI);
              }

              nz = (int)n_bh;
            }

            n_bh = p_run - jj;
            L_sc = (sig2g - 1.0) - jj;
            if (n_bh > L_sc) {
              input_sizes_idx_1 = 0;
              acj0 = 0;
            } else {
              if (n_bh != (int)floor(n_bh)) {
                rtIntegerError(n_bh, &rb_emlrtDCI);
              }

              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &be_emlrtBCI);
              }

              input_sizes_idx_1 = (int)n_bh - 1;
              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &ce_emlrtBCI);
              }

              acj0 = (int)L_sc;
            }

            if (ii + 1 > N) {
              rtDynamicBoundsError(ii + 1, 1, N, &gd_emlrtBCI);
            }

            c_input_sizes_idx_1 = nz - b_loop_ub;
            b_input_sizes_idx_1 = acj0 - input_sizes_idx_1;
            if ((c_input_sizes_idx_1 != b_input_sizes_idx_1) &&
                ((c_input_sizes_idx_1 != 1) && (b_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1,
                b_input_sizes_idx_1, &kb_emlrtECI);
            }

            if (c_input_sizes_idx_1 == b_input_sizes_idx_1) {
              nz = betag->size[0];
              betag->size[0] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag, nz);
              betag_data = betag->data;
              for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
                betag_data[gi] = endogenous_variables_data[(b_loop_ub + gi) +
                  endogenous_variables->size[0] * ii] -
                  endogenous_variables_data[(input_sizes_idx_1 + gi) +
                  endogenous_variables->size[0] * ii];
              }
            } else {
              binary_expand_op_41(betag, endogenous_variables, b_loop_ub, nz, ii,
                                  input_sizes_idx_1, acj0);
              betag_data = betag->data;
            }

            b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
            if (b_empty_non_axis_sizes) {
              acj0 = xb->size[0];
            } else if (betag->size[0] != 0) {
              acj0 = betag->size[0];
            } else {
              acj0 = xb->size[0];
            }

            if ((xb->size[0] != acj0) && ((xb->size[0] != 0) && (xb->size[1] !=
                  0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((betag->size[0] != acj0) && (betag->size[0] != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (acj0 == 0);
            if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
              b_input_sizes_idx_1 = xb->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || (betag->size[0] != 0)) {
              sizes_idx_1 = 1;
            } else {
              sizes_idx_1 = 0;
            }

            nz = errors_g->size[0] * errors_g->size[1];
            errors_g->size[0] = acj0;
            input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
            errors_g->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(errors_g, nz);
            errors_g_data = errors_g->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              for (i = 0; i < acj0; i++) {
                errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + acj0 *
                  gi];
              }
            }

            for (gi = 0; gi < sizes_idx_1; gi++) {
              for (i = 0; i < acj0; i++) {
                errors_g_data[i + errors_g->size[0] * b_input_sizes_idx_1] =
                  betag_data[i];
              }
            }

            nz = xb->size[0] * xb->size[1];
            xb->size[0] = errors_g->size[0];
            xb->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(xb, nz);
            xb_data = xb->data;
            nz = errors_g->size[0] * errors_g->size[1];
            for (gi = 0; gi < nz; gi++) {
              xb_data[gi] = errors_g_data[gi];
            }
          } else {
            L_sc = (p_run + 1.0) - jj;
            sig2g = (double)T - (double)hh;
            n_bh = sig2g - jj;
            if (L_sc > n_bh) {
              c_input_sizes_idx_1 = 0;
              acj0 = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &ub_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &je_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &ke_emlrtBCI);
              }

              acj0 = (int)n_bh;
            }

            n_bh = p_run - jj;
            L_sc = (sig2g - 1.0) - jj;
            if (n_bh > L_sc) {
              b_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (n_bh != (int)floor(n_bh)) {
                rtIntegerError(n_bh, &tb_emlrtDCI);
              }

              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &he_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)n_bh - 1;
              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &ie_emlrtBCI);
              }

              b_loop_ub = (int)L_sc;
            }

            f_input_sizes_idx_1 = acj0 - c_input_sizes_idx_1;
            input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
            if ((f_input_sizes_idx_1 != input_sizes_idx_1) &&
                ((f_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1, input_sizes_idx_1,
                &nb_emlrtECI);
            }

            L_sc = (double)(xb->size[1] - N) + 1.0;
            if (L_sc > xb->size[1]) {
              sizes_idx_1 = 0;
              result = 0;
            } else {
              nz = (int)L_sc;
              if ((L_sc < 1.0) || (nz > xb->size[1])) {
                rtDynamicBoundsError(nz, 1, xb->size[1], &fe_emlrtBCI);
              }

              sizes_idx_1 = nz - 1;
              if (xb->size[1] < 1) {
                rtDynamicBoundsError(xb->size[1], 1, xb->size[1], &ge_emlrtBCI);
              }

              result = xb->size[1];
            }

            if (f_input_sizes_idx_1 == input_sizes_idx_1) {
              nz = xt->size[0] * xt->size[1];
              xt->size[0] = f_input_sizes_idx_1;
              xt->size[1] = N;
              emxEnsureCapacity_real_T(xt, nz);
              xt_data = xt->data;
              for (gi = 0; gi < N; gi++) {
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  xt_data[i + xt->size[0] * gi] = endogenous_variables_data
                    [(c_input_sizes_idx_1 + i) + endogenous_variables->size[0] *
                    gi] - endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                    endogenous_variables->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_10(xt, endogenous_variables, c_input_sizes_idx_1,
                                  acj0, b_input_sizes_idx_1, b_loop_ub);
              xt_data = xt->data;
            }

            acj0 = xb->size[0];
            input_sizes[0] = xb->size[0];
            nz = result - sizes_idx_1;
            input_sizes[1] = nz;
            rtSubAssignSizeCheck(&input_sizes[0], 2, &xt->size[0], 2,
                                 &ob_emlrtECI);
            input_sizes[0] = xb->size[0];
            for (gi = 0; gi < nz; gi++) {
              for (i = 0; i < acj0; i++) {
                xb_data[i + xb->size[0] * (sizes_idx_1 + gi)] = xt_data[i +
                  input_sizes[0] * gi];
              }
            }
          }
        }

        if (threshold_vec == 1.0) {
          if (ii == 0) {
            L_sc = (p_run + 1.0) - jj;
            n_bh = ((double)T - (double)hh) - jj;
            if (L_sc > n_bh) {
              c_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &ob_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &rd_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &sd_emlrtBCI);
              }

              nz = (int)n_bh;
            }

            if (N < 2) {
              b_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              b_input_sizes_idx_1 = 1;
              b_loop_ub = N;
            }

            b_empty_non_axis_sizes = ((x_other_lags->size[0] != 0) &&
              (x_other_lags->size[1] != 0));
            if (b_empty_non_axis_sizes) {
              result = x_other_lags->size[0];
            } else {
              acj0 = nz - c_input_sizes_idx_1;
              if ((acj0 != 0) && (b_loop_ub - b_input_sizes_idx_1 != 0)) {
                result = acj0;
              } else {
                result = x_other_lags->size[0];
                if (acj0 > x_other_lags->size[0]) {
                  result = acj0;
                }
              }
            }

            if ((x_other_lags->size[0] != result) && ((x_other_lags->size[0] !=
                  0) && (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_1 = nz - c_input_sizes_idx_1;
            if ((input_sizes_idx_1 != result) && ((input_sizes_idx_1 != 0) &&
                 (b_loop_ub - b_input_sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (result == 0);
            if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
              f_input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              f_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) && (b_loop_ub
                  - b_input_sizes_idx_1 != 0))) {
              d_input_sizes_idx_1 = (signed char)(b_loop_ub -
                b_input_sizes_idx_1);
            } else {
              d_input_sizes_idx_1 = 0;
            }

            nz = x->size[0] * x->size[1];
            x->size[0] = input_sizes_idx_1;
            acj0 = b_loop_ub - b_input_sizes_idx_1;
            x->size[1] = acj0;
            emxEnsureCapacity_real_T(x, nz);
            x_data = x->data;
            for (gi = 0; gi < acj0; gi++) {
              for (i = 0; i < input_sizes_idx_1; i++) {
                x_data[i + x->size[0] * gi] = endogenous_variables_data
                  [(c_input_sizes_idx_1 + i) + endogenous_variables->size[0] *
                  (b_input_sizes_idx_1 + gi)];
              }
            }

            nz = errors_g->size[0] * errors_g->size[1];
            errors_g->size[0] = result;
            acj0 = f_input_sizes_idx_1 + d_input_sizes_idx_1;
            errors_g->size[1] = acj0;
            emxEnsureCapacity_real_T(errors_g, nz);
            errors_g_data = errors_g->data;
            for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
              for (i = 0; i < result; i++) {
                errors_g_data[i + errors_g->size[0] * gi] = x_other_lags_data[i
                  + result * gi];
              }
            }

            nz = d_input_sizes_idx_1;
            for (gi = 0; gi < nz; gi++) {
              for (i = 0; i < result; i++) {
                errors_g_data[i + errors_g->size[0] * (gi + f_input_sizes_idx_1)]
                  = x_data[i + result * gi];
              }
            }

            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = errors_g->size[0];
            x_other_lags->size[1] = acj0;
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = errors_g->size[0] * errors_g->size[1];
            for (gi = 0; gi < nz; gi++) {
              x_other_lags_data[gi] = errors_g_data[gi];
            }
          } else {
            L_sc = (p_run + 1.0) - jj;
            n_bh = ((double)T - (double)hh) - jj;
            if (L_sc > n_bh) {
              b_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &qb_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &yd_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &ae_emlrtBCI);
              }

              nz = (int)n_bh;
            }

            if (N < 1) {
              rtDynamicBoundsError(1, 1, N, &td_emlrtBCI);
            }

            if (ii > N) {
              rtDynamicBoundsError(ii, 1, N, &ud_emlrtBCI);
            }

            if (L_sc > n_bh) {
              input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &pb_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                     &wd_emlrtBCI);
              }

              input_sizes_idx_1 = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh > endogenous_variables->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1, endogenous_variables->size[0],
                                     &xd_emlrtBCI);
              }

              b_loop_ub = (int)n_bh;
            }

            if (ii + 2 > N) {
              result = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (ii + 2 > N) {
                rtDynamicBoundsError(ii + 2, 1, N, &vd_emlrtBCI);
              }

              result = ii + 1;
              c_input_sizes_idx_1 = N;
            }

            b_empty_non_axis_sizes = ((x_other_lags->size[0] != 0) &&
              (x_other_lags->size[1] != 0));
            if (b_empty_non_axis_sizes) {
              sizes_idx_1 = x_other_lags->size[0];
            } else {
              sizes_idx_1 = nz - b_input_sizes_idx_1;
              if (sizes_idx_1 == 0) {
                acj0 = b_loop_ub - input_sizes_idx_1;
                if ((acj0 != 0) && (c_input_sizes_idx_1 - result != 0)) {
                  sizes_idx_1 = acj0;
                } else {
                  sizes_idx_1 = x_other_lags->size[0];
                  if (x_other_lags->size[0] < 0) {
                    sizes_idx_1 = nz - b_input_sizes_idx_1;
                  }

                  if (acj0 > sizes_idx_1) {
                    sizes_idx_1 = acj0;
                  }
                }
              }
            }

            if ((x_other_lags->size[0] != sizes_idx_1) && ((x_other_lags->size[0]
                  != 0) && (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            acj0 = nz - b_input_sizes_idx_1;
            if ((acj0 != sizes_idx_1) && (acj0 != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_loop_ub -= input_sizes_idx_1;
            if ((b_loop_ub != sizes_idx_1) && ((b_loop_ub != 0) &&
                 (c_input_sizes_idx_1 - result != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
              f_input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              f_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || (acj0 != 0)) {
              d_input_sizes_idx_1 = (signed char)ii;
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (c_input_sizes_idx_1 - result != 0))) {
              e_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 - result);
            } else {
              e_input_sizes_idx_1 = 0;
            }

            nz = x->size[0] * x->size[1];
            x->size[0] = acj0;
            x->size[1] = ii;
            emxEnsureCapacity_real_T(x, nz);
            x_data = x->data;
            for (gi = 0; gi < ii; gi++) {
              for (i = 0; i < acj0; i++) {
                x_data[i + x->size[0] * gi] = endogenous_variables_data
                  [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0] *
                  gi];
              }
            }

            nz = b_xt->size[0] * b_xt->size[1];
            b_xt->size[0] = b_loop_ub;
            acj0 = c_input_sizes_idx_1 - result;
            b_xt->size[1] = acj0;
            emxEnsureCapacity_real_T(b_xt, nz);
            fitted_grid_data = b_xt->data;
            for (gi = 0; gi < acj0; gi++) {
              for (i = 0; i < b_loop_ub; i++) {
                fitted_grid_data[i + b_xt->size[0] * gi] =
                  endogenous_variables_data[(input_sizes_idx_1 + i) +
                  endogenous_variables->size[0] * (result + gi)];
              }
            }

            nz = errors_g->size[0] * errors_g->size[1];
            errors_g->size[0] = sizes_idx_1;
            acj0 = (f_input_sizes_idx_1 + d_input_sizes_idx_1) +
              e_input_sizes_idx_1;
            errors_g->size[1] = acj0;
            emxEnsureCapacity_real_T(errors_g, nz);
            errors_g_data = errors_g->data;
            for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
              for (i = 0; i < sizes_idx_1; i++) {
                errors_g_data[i + errors_g->size[0] * gi] = x_other_lags_data[i
                  + sizes_idx_1 * gi];
              }
            }

            nz = d_input_sizes_idx_1;
            for (gi = 0; gi < nz; gi++) {
              for (i = 0; i < sizes_idx_1; i++) {
                errors_g_data[i + errors_g->size[0] * (gi + f_input_sizes_idx_1)]
                  = x_data[i + sizes_idx_1 * gi];
              }
            }

            nz = e_input_sizes_idx_1;
            for (gi = 0; gi < nz; gi++) {
              for (i = 0; i < sizes_idx_1; i++) {
                errors_g_data[i + errors_g->size[0] * ((gi + f_input_sizes_idx_1)
                  + d_input_sizes_idx_1)] = fitted_grid_data[i + sizes_idx_1 *
                  gi];
              }
            }

            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = errors_g->size[0];
            x_other_lags->size[1] = acj0;
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = errors_g->size[0] * errors_g->size[1];
            for (gi = 0; gi < nz; gi++) {
              x_other_lags_data[gi] = errors_g_data[gi];
            }
          }
        }

        if (b2) {
          L_sc = (p_run + 1.0) - jj;
          j = (double)T - (double)hh;
          n_bh = j - jj;
          if (L_sc > n_bh) {
            c_input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &nb_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc >
                                    expl_temp.block_exogenous_controls->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &pd_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)L_sc - 1;
            if (((int)n_bh < 1) || ((int)n_bh >
                                    expl_temp.block_exogenous_controls->size[0]))
            {
              rtDynamicBoundsError((int)n_bh, 1,
                                   expl_temp.block_exogenous_controls->size[0],
                                   &qd_emlrtBCI);
            }

            nz = (int)n_bh;
          }

          b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            b_loop_ub = xb->size[0];
          } else {
            input_sizes_idx_1 = nz - c_input_sizes_idx_1;
            if ((input_sizes_idx_1 != 0) &&
                (expl_temp.block_exogenous_controls->size[1] != 0)) {
              b_loop_ub = input_sizes_idx_1;
            } else {
              b_loop_ub = xb->size[0];
              if (input_sizes_idx_1 > xb->size[0]) {
                b_loop_ub = input_sizes_idx_1;
              }
            }
          }

          if ((xb->size[0] != b_loop_ub) && ((xb->size[0] != 0) && (xb->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          acj0 = nz - c_input_sizes_idx_1;
          if ((acj0 != b_loop_ub) && ((acj0 != 0) &&
               (expl_temp.block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_loop_ub == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            b_input_sizes_idx_1 = xb->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((acj0 != 0) &&
               (expl_temp.block_exogenous_controls->size[1] != 0))) {
            d_input_sizes_idx_1 = (signed char)
              expl_temp.block_exogenous_controls->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          nz = b_xt->size[0] * b_xt->size[1];
          b_xt->size[0] = acj0;
          f_loop_ub = expl_temp.block_exogenous_controls->size[1];
          b_xt->size[1] = expl_temp.block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_xt, nz);
          fitted_grid_data = b_xt->data;
          for (gi = 0; gi < f_loop_ub; gi++) {
            for (i = 0; i < acj0; i++) {
              fitted_grid_data[i + b_xt->size[0] * gi] =
                expl_temp.block_exogenous_controls->data[(c_input_sizes_idx_1 +
                i) + expl_temp.block_exogenous_controls->size[0] * gi];
            }
          }

          nz = errors_g->size[0] * errors_g->size[1];
          errors_g->size[0] = b_loop_ub;
          b_N = b_input_sizes_idx_1 + d_input_sizes_idx_1;
          errors_g->size[1] = b_N;
          emxEnsureCapacity_real_T(errors_g, nz);
          errors_g_data = errors_g->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + b_loop_ub *
                gi];
            }
          }

          nz = d_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              errors_g_data[i + errors_g->size[0] * (gi + b_input_sizes_idx_1)] =
                fitted_grid_data[i + b_loop_ub * gi];
            }
          }

          sizes_idx_1 = errors_g->size[0];
          nz = xb->size[0] * xb->size[1];
          xb->size[0] = errors_g->size[0];
          xb->size[1] = b_N;
          emxEnsureCapacity_real_T(xb, nz);
          xb_data = xb->data;
          nz = errors_g->size[0] * errors_g->size[1];
          for (gi = 0; gi < nz; gi++) {
            xb_data[gi] = errors_g_data[gi];
          }

          if ((o_ld == 1.0) && (threshold_vec == 0.0)) {
            if (L_sc > n_bh) {
              b_input_sizes_idx_1 = 0;
              acj0 = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &mb_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc >
                                      expl_temp.block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &nd_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)L_sc - 1;
              if (((int)n_bh < 1) || ((int)n_bh >
                                      expl_temp.block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &od_emlrtBCI);
              }

              acj0 = (int)n_bh;
            }

            n_bh = p_run - jj;
            L_sc = (j - 1.0) - jj;
            if (n_bh > L_sc) {
              b_loop_ub = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (n_bh != (int)floor(n_bh)) {
                rtIntegerError(n_bh, &lb_emlrtDCI);
              }

              if (((int)n_bh < 1) || ((int)n_bh >
                                      expl_temp.block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)n_bh, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &ld_emlrtBCI);
              }

              b_loop_ub = (int)n_bh - 1;
              if (((int)L_sc < 1) || ((int)L_sc >
                                      expl_temp.block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)L_sc, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &md_emlrtBCI);
              }

              input_sizes_idx_1 = (int)L_sc;
            }

            result = acj0 - b_input_sizes_idx_1;
            c_input_sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
            if ((result != c_input_sizes_idx_1) && ((result != 1) &&
                 (c_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(result, c_input_sizes_idx_1,
                &lb_emlrtECI);
            }

            L_sc = (double)(xb->size[1] -
                            expl_temp.block_exogenous_controls->size[1]) + 1.0;
            if (L_sc > xb->size[1]) {
              f_input_sizes_idx_1 = 0;
              b_N = 0;
            } else {
              nz = (int)L_sc;
              if ((L_sc < 1.0) || (nz > b_N)) {
                rtDynamicBoundsError(nz, 1, b_N, &jd_emlrtBCI);
              }

              f_input_sizes_idx_1 = nz - 1;
              if (b_N < 1) {
                rtDynamicBoundsError(b_N, 1, b_N, &kd_emlrtBCI);
              }
            }

            if (result == c_input_sizes_idx_1) {
              nz = xt->size[0] * xt->size[1];
              xt->size[0] = result;
              xt->size[1] = expl_temp.block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(xt, nz);
              xt_data = xt->data;
              for (gi = 0; gi < f_loop_ub; gi++) {
                for (i = 0; i < result; i++) {
                  xt_data[i + xt->size[0] * gi] =
                    expl_temp.block_exogenous_controls->data
                    [(b_input_sizes_idx_1 + i) +
                    expl_temp.block_exogenous_controls->size[0] * gi] -
                    expl_temp.block_exogenous_controls->data[(b_loop_ub + i) +
                    expl_temp.block_exogenous_controls->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_39(xt, &expl_temp, b_input_sizes_idx_1, acj0,
                                  b_loop_ub, input_sizes_idx_1);
              xt_data = xt->data;
            }

            input_sizes[0] = errors_g->size[0];
            nz = b_N - f_input_sizes_idx_1;
            input_sizes[1] = nz;
            rtSubAssignSizeCheck(&input_sizes[0], 2, &xt->size[0], 2,
                                 &mb_emlrtECI);
            input_sizes[0] = errors_g->size[0];
            for (gi = 0; gi < nz; gi++) {
              for (i = 0; i < sizes_idx_1; i++) {
                xb_data[i + xb->size[0] * (f_input_sizes_idx_1 + gi)] =
                  xt_data[i + input_sizes[0] * gi];
              }
            }
          }
        }

        if (o_leads == 1.0) {
          L_sc = (p_run + 1.0) - jj;
          n_bh = ((double)T - (double)hh) - jj;
          if (L_sc > n_bh) {
            b_loop_ub = 0;
            nz = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &kb_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
              rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                   &hd_emlrtBCI);
            }

            b_loop_ub = (int)L_sc - 1;
            if (((int)n_bh < 1) || ((int)n_bh > shock_series->size[0])) {
              rtDynamicBoundsError((int)n_bh, 1, shock_series->size[0],
                                   &id_emlrtBCI);
            }

            nz = (int)n_bh;
          }

          b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            c_input_sizes_idx_1 = xb->size[0];
          } else {
            input_sizes_idx_1 = nz - b_loop_ub;
            if ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
              c_input_sizes_idx_1 = input_sizes_idx_1;
            } else {
              c_input_sizes_idx_1 = xb->size[0];
              if (input_sizes_idx_1 > xb->size[0]) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              }
            }
          }

          if ((xb->size[0] != c_input_sizes_idx_1) && ((xb->size[0] != 0) &&
               (xb->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          acj0 = nz - b_loop_ub;
          if ((acj0 != c_input_sizes_idx_1) && ((acj0 != 0) &&
               (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            b_input_sizes_idx_1 = xb->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((acj0 != 0) && (shock_series->size[1] !=
                0))) {
            d_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          nz = b_xt->size[0] * b_xt->size[1];
          b_xt->size[0] = acj0;
          b_xt->size[1] = k;
          emxEnsureCapacity_real_T(b_xt, nz);
          fitted_grid_data = b_xt->data;
          for (gi = 0; gi < k; gi++) {
            for (i = 0; i < acj0; i++) {
              fitted_grid_data[i + b_xt->size[0] * gi] = shock_series_data
                [(b_loop_ub + i) + shock_series->size[0] * gi];
            }
          }

          nz = errors_g->size[0] * errors_g->size[1];
          errors_g->size[0] = c_input_sizes_idx_1;
          acj0 = b_input_sizes_idx_1 + d_input_sizes_idx_1;
          errors_g->size[1] = acj0;
          emxEnsureCapacity_real_T(errors_g, nz);
          errors_g_data = errors_g->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              errors_g_data[i + errors_g->size[0] * gi] = xb_data[i +
                c_input_sizes_idx_1 * gi];
            }
          }

          nz = d_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              errors_g_data[i + errors_g->size[0] * (gi + b_input_sizes_idx_1)] =
                fitted_grid_data[i + c_input_sizes_idx_1 * gi];
            }
          }

          nz = xb->size[0] * xb->size[1];
          xb->size[0] = errors_g->size[0];
          xb->size[1] = acj0;
          emxEnsureCapacity_real_T(xb, nz);
          xb_data = xb->data;
          nz = errors_g->size[0] * errors_g->size[1];
          for (gi = 0; gi < nz; gi++) {
            xb_data[gi] = errors_g_data[gi];
          }
        }
      }

      if (threshold_vec == 1.0) {
        b_empty_non_axis_sizes = ((xb->size[0] != 0) && (xb->size[1] != 0));
        if (b_empty_non_axis_sizes) {
          acj0 = xb->size[0];
        } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))
        {
          acj0 = x_other_lags->size[0];
        } else {
          acj0 = xb->size[0];
          if (x_other_lags->size[0] > xb->size[0]) {
            acj0 = x_other_lags->size[0];
          }
        }

        if ((xb->size[0] != acj0) && ((xb->size[0] != 0) && (xb->size[1] != 0)))
        {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((x_other_lags->size[0] != acj0) && ((x_other_lags->size[0] != 0) &&
             (x_other_lags->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (acj0 == 0);
        if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
          b_loop_ub = xb->size[1];
        } else {
          b_loop_ub = 0;
        }

        if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
             (x_other_lags->size[1] != 0))) {
          input_sizes_idx_1 = x_other_lags->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }

        nz = errors_g->size[0] * errors_g->size[1];
        errors_g->size[0] = acj0;
        c_input_sizes_idx_1 = b_loop_ub + input_sizes_idx_1;
        errors_g->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(errors_g, nz);
        errors_g_data = errors_g->data;
        for (gi = 0; gi < b_loop_ub; gi++) {
          for (i = 0; i < acj0; i++) {
            errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + acj0 * gi];
          }
        }

        for (gi = 0; gi < input_sizes_idx_1; gi++) {
          for (i = 0; i < acj0; i++) {
            errors_g_data[i + errors_g->size[0] * (gi + b_loop_ub)] =
              x_other_lags_data[i + acj0 * gi];
          }
        }

        nz = xb->size[0] * xb->size[1];
        xb->size[0] = errors_g->size[0];
        xb->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(xb, nz);
        xb_data = xb->data;
        nz = errors_g->size[0] * errors_g->size[1];
        for (gi = 0; gi < nz; gi++) {
          xb_data[gi] = errors_g_data[gi];
        }
      }

      if ((hh + 1 < 1) || (hh + 1 > d_loop_ub)) {
        rtDynamicBoundsError(hh + 1, 1, d_loop_ub, &ne_emlrtBCI);
      }

      if (ii + 1 > N) {
        rtDynamicBoundsError(ii + 1, 1, N, &oe_emlrtBCI);
      }

      n_x_precomp_data[hh + n_x_precomp->size[0] * ii] = (unsigned int)xb->size
        [1];
      if (hh > x_raw_base->size[0] - 1) {
        rtDynamicBoundsError(hh, 0, x_raw_base->size[0] - 1, &pe_emlrtBCI);
      }

      if (ii > x_raw_base->size[1] - 1) {
        rtDynamicBoundsError(ii, 0, x_raw_base->size[1] - 1, &qe_emlrtBCI);
      }

      f_input_sizes_idx_1 = xb->size[0];
      nz = x_raw_base_data[hh + x_raw_base->size[0] * ii].f1->size[0] *
        x_raw_base_data[hh + x_raw_base->size[0] * ii].f1->size[1];
      x_raw_base_data[hh + x_raw_base->size[0] * ii].f1->size[0] = xb->size[0];
      b_loop_ub = xb->size[1];
      x_raw_base_data[hh + x_raw_base->size[0] * ii].f1->size[1] = xb->size[1];
      emxEnsureCapacity_real_T(x_raw_base_data[hh + x_raw_base->size[0] * ii].f1,
        nz);
      nz = xb->size[0] * xb->size[1];
      for (gi = 0; gi < nz; gi++) {
        x_raw_base_data[hh + x_raw_base->size[0] * ii].f1->data[gi] = xb_data[gi];
      }

      c_input_sizes_idx_1 = fus_base->size[0] - 1;
      if (hh > fus_base->size[0] - 1) {
        rtDynamicBoundsError(hh, 0, fus_base->size[0] - 1, &re_emlrtBCI);
      }

      input_sizes_idx_1 = fus_base->size[1] - 1;
      if (ii > fus_base->size[1] - 1) {
        rtDynamicBoundsError(ii, 0, fus_base->size[1] - 1, &re_emlrtBCI);
      }

      nz = fus_base_data[hh + fus_base->size[0] * ii].f1->size[0];
      fus_base_data[hh + fus_base->size[0] * ii].f1->size[0] = xb->size[1];
      emxEnsureCapacity_real_T(fus_base_data[hh + fus_base->size[0] * ii].f1, nz);
      for (gi = 0; gi < b_loop_ub; gi++) {
        if (hh > c_input_sizes_idx_1) {
          rtDynamicBoundsError(hh, 0, c_input_sizes_idx_1, &re_emlrtBCI);
        }

        if (ii > input_sizes_idx_1) {
          rtDynamicBoundsError(ii, 0, input_sizes_idx_1, &re_emlrtBCI);
        }

        fus_base_data[hh + fus_base->size[0] * ii].f1->data[gi] = 0.0;
      }

      if (xb->size[1] < k + 2) {
        jfus->size[0] = 1;
        jfus->size[1] = 0;
      } else {
        nz = jfus->size[0] * jfus->size[1];
        jfus->size[0] = 1;
        acj0 = xb->size[1] - k;
        jfus->size[1] = acj0 - 1;
        emxEnsureCapacity_real_T(jfus, nz);
        jfus_data = jfus->data;
        nz = acj0 - 2;
        for (gi = 0; gi <= nz; gi++) {
          jfus_data[gi] = ((unsigned int)k + (unsigned int)gi) + 2U;
        }
      }

      /* every non-shock regressor except the intercept (column k+1) */
      nz = r->size[0] * r->size[1];
      r->size[0] = 1;
      b_input_sizes_idx_1 = jfus->size[1];
      r->size[1] = jfus->size[1];
      emxEnsureCapacity_int32_T(r, nz);
      r6 = r->data;
      for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
        nz = (int)jfus_data[gi];
        if (jfus_data[gi] != nz) {
          rtIntegerError(jfus_data[gi], &wb_emlrtDCI);
        }

        if ((nz < 1) || (nz > b_loop_ub)) {
          rtDynamicBoundsError(nz, 1, b_loop_ub, &se_emlrtBCI);
        }

        r6[gi] = nz;
      }

      nz = errors_g->size[0] * errors_g->size[1];
      errors_g->size[0] = xb->size[0];
      errors_g->size[1] = jfus->size[1];
      emxEnsureCapacity_real_T(errors_g, nz);
      errors_g_data = errors_g->data;
      for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
        for (i = 0; i < f_input_sizes_idx_1; i++) {
          nz = (int)jfus_data[gi];
          if ((nz < 1) || (nz > b_loop_ub)) {
            rtDynamicBoundsError(nz, 1, b_loop_ub, &te_emlrtBCI);
          }

          errors_g_data[i + errors_g->size[0] * gi] = xb_data[i + xb->size[0] *
            (nz - 1)];
        }
      }

      var(errors_g, jfus);
      jfus_data = jfus->data;
      result = sige2->size[0] * sige2->size[1];
      if (ii + 1 > result) {
        rtDynamicBoundsError(ii + 1, 1, result, &ue_emlrtBCI);
      }

      sig2g = sige2_data[ii];
      L_sc = 16.0 * sig2g;
      acj0 = jfus->size[1];
      nz = F0_star->size[0];
      F0_star->size[0] = jfus->size[1];
      emxEnsureCapacity_real_T(F0_star, nz);
      F0_star_data = F0_star->data;
      for (gi = 0; gi < acj0; gi++) {
        F0_star_data[gi] = jfus_data[gi] / L_sc;
      }

      if (b_input_sizes_idx_1 != jfus->size[1]) {
        rtSizeEq1DError(b_input_sizes_idx_1, jfus->size[1], &pb_emlrtECI);
      }

      for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
        if (hh > c_input_sizes_idx_1) {
          rtDynamicBoundsError(hh, 0, c_input_sizes_idx_1, &re_emlrtBCI);
        }

        if (ii > input_sizes_idx_1) {
          rtDynamicBoundsError(ii, 0, input_sizes_idx_1, &re_emlrtBCI);
        }

        fus_base_data[hh + fus_base->size[0] * ii].f1->data[r6[gi] - 1] =
          F0_star_data[gi];
      }

      /* 1/D_j */
      if (o_estimate_threshold && collapsed && b_isMember(hh)) {
        /* per-observation outer products xb_t*xb_t', one row per t, so */
        /* xb'*diag(w)*xb for every grid candidate's weights w is a single */
        /* matrix product (see collapsed_loglik_grid at the end of this file); */
        /* only needed for the horizons whose regressions enter the threshold */
        /* step (threshold_loglik_horizons: h=0 only in the paper), which */
        /* saves memory by a factor of up to h_max+1 */
        permute(xb, r1);
        zs_data = r1->data;
        if ((xb->size[0] != r1->size[0]) && ((xb->size[0] != 1) && (r1->size[0]
              != 1))) {
          emlrtDimSizeImpxCheckR2021b(xb->size[0], r1->size[0], &qb_emlrtECI);
        }

        if (xb->size[0] == r1->size[0]) {
          acj0 = xb->size[0];
          nz = r2->size[0] * r2->size[1] * r2->size[2];
          r2->size[0] = xb->size[0];
          r2->size[1] = xb->size[1];
          input_sizes_idx_1 = r1->size[2];
          r2->size[2] = r1->size[2];
          emxEnsureCapacity_real_T(r2, nz);
          fitted_grid_data = r2->data;
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              for (h = 0; h < f_input_sizes_idx_1; h++) {
                fitted_grid_data[(h + r2->size[0] * i) + r2->size[0] * r2->size
                  [1] * gi] = xb_data[h + acj0 * i] * zs_data[h + r1->size[0] *
                  gi];
              }
            }
          }
        } else {
          binary_expand_op_45(r2, xb, r1);
          fitted_grid_data = r2->data;
        }

        input_sizes_idx_1 = r2->size[0] * r2->size[1] * r2->size[2];
        acj0 = computeDimsData(input_sizes_idx_1, xb->size[0]);
        nz = r2->size[0];
        if (r2->size[1] > r2->size[0]) {
          nz = r2->size[1];
        }

        if (r2->size[2] > nz) {
          nz = r2->size[2];
        }

        if (input_sizes_idx_1 >= nz) {
          nz = input_sizes_idx_1;
        }

        if (xb->size[0] > nz) {
          r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
        }

        if (acj0 > nz) {
          r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
        }

        if (acj0 < 0) {
          x_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
        }

        b_input_sizes_idx_1 = xb->size[0] * acj0;
        if (b_input_sizes_idx_1 != input_sizes_idx_1) {
          q_rtErrorWithMessageID(m_emlrtRTEI.fName, m_emlrtRTEI.lineNo);
        }

        if (hh > U_xb->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, U_xb->size[0] - 1, &qc_emlrtBCI);
        }

        if (ii > U_xb->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, U_xb->size[1] - 1, &oc_emlrtBCI);
        }

        nz = U_xb_data[hh + U_xb->size[0] * ii].f1->size[0] * U_xb_data[hh +
          U_xb->size[0] * ii].f1->size[1];
        U_xb_data[hh + U_xb->size[0] * ii].f1->size[0] = xb->size[0];
        U_xb_data[hh + U_xb->size[0] * ii].f1->size[1] = acj0;
        emxEnsureCapacity_real_T(U_xb_data[hh + U_xb->size[0] * ii].f1, nz);
        for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
          U_xb_data[hh + U_xb->size[0] * ii].f1->data[gi] = fitted_grid_data[gi];
        }
      }

      xt->size[0] = 0;
      xt->size[1] = 0;
      if (o_leads == 1.0) {
        for (jj = 1.0; jj <= fmin(o_p, hh); jj++) {
          L_sc = (p_run + 1.0) + jj;
          n_bh = ((double)T - (double)hh) + jj;
          if (L_sc > n_bh) {
            input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &xb_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
              rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                   &ve_emlrtBCI);
            }

            input_sizes_idx_1 = (int)L_sc - 1;
            if (((int)n_bh < 1) || ((int)n_bh > shock_series->size[0])) {
              rtDynamicBoundsError((int)n_bh, 1, shock_series->size[0],
                                   &we_emlrtBCI);
            }

            nz = (int)n_bh;
          }

          b_empty_non_axis_sizes = ((xt->size[0] != 0) && (xt->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            b_loop_ub = xt->size[0];
          } else {
            acj0 = nz - input_sizes_idx_1;
            if ((acj0 != 0) && (shock_series->size[1] != 0)) {
              b_loop_ub = acj0;
            } else {
              b_loop_ub = xt->size[0];
              if (acj0 > xt->size[0]) {
                b_loop_ub = acj0;
              }
            }
          }

          if ((xt->size[0] != b_loop_ub) && ((xt->size[0] != 0) && (xt->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          acj0 = nz - input_sizes_idx_1;
          if ((acj0 != b_loop_ub) && ((acj0 != 0) && (shock_series->size[1] != 0)))
          {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_loop_ub == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            b_input_sizes_idx_1 = xt->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((acj0 != 0) && (shock_series->size[1] !=
                0))) {
            d_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          nz = b_shock_series->size[0] * b_shock_series->size[1];
          b_shock_series->size[0] = acj0;
          b_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(b_shock_series, nz);
          zs_data = b_shock_series->data;
          for (gi = 0; gi < k; gi++) {
            for (i = 0; i < acj0; i++) {
              zs_data[i + b_shock_series->size[0] * gi] = shock_series_data
                [(input_sizes_idx_1 + i) + shock_series->size[0] * gi];
            }
          }

          nz = b_xt->size[0] * b_xt->size[1];
          b_xt->size[0] = b_loop_ub;
          acj0 = b_input_sizes_idx_1 + d_input_sizes_idx_1;
          b_xt->size[1] = acj0;
          emxEnsureCapacity_real_T(b_xt, nz);
          fitted_grid_data = b_xt->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              fitted_grid_data[i + b_xt->size[0] * gi] = xt_data[i + b_loop_ub *
                gi];
            }
          }

          nz = d_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < b_loop_ub; i++) {
              fitted_grid_data[i + b_xt->size[0] * (gi + b_input_sizes_idx_1)] =
                zs_data[i + b_loop_ub * gi];
            }
          }

          nz = xt->size[0] * xt->size[1];
          xt->size[0] = b_xt->size[0];
          xt->size[1] = acj0;
          emxEnsureCapacity_real_T(xt, nz);
          xt_data = xt->data;
          nz = b_xt->size[0] * b_xt->size[1];
          for (gi = 0; gi < nz; gi++) {
            xt_data[gi] = fitted_grid_data[gi];
          }
        }
      }

      if (ii + 1 > c_loop_ub) {
        rtDynamicBoundsError(ii + 1, 1, c_loop_ub, &xe_emlrtBCI);
      }

      if (has_dummies_data[ii]) {
        L_sc = (p_run + 1.0) + (double)hh;
        if (L_sc > T) {
          input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &cc_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > dummies_all->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, dummies_all->size[0],
                                 &pg_emlrtBCI);
          }

          input_sizes_idx_1 = (int)L_sc - 1;
          if ((T < 1) || (T > dummies_all->size[0])) {
            rtDynamicBoundsError(T, 1, dummies_all->size[0], &qg_emlrtBCI);
          }

          nz = T;
        }

        if (ii + 1 > dummy_eq_size[0]) {
          rtDynamicBoundsError(ii + 1, 1, dummy_eq_size[0], &ye_emlrtBCI);
        }

        acj0 = dummy_eq_size[1];
        sizes_idx_1 = 0;
        b_input_sizes_idx_1 = 0;
        for (gi = 0; gi < acj0; gi++) {
          b_empty_non_axis_sizes = dummy_eq_data[ii + dummy_eq_size[0] * gi];
          if (b_empty_non_axis_sizes) {
            sizes_idx_1++;
            g_tmp_data[b_input_sizes_idx_1] = (signed char)gi;
            b_input_sizes_idx_1++;
          }
        }

        acj0 = nz - input_sizes_idx_1;
        nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
        Bayes_irfs_upper->size[0] = acj0;
        Bayes_irfs_upper->size[1] = sizes_idx_1;
        emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
        Bayes_irfs_upper_data = Bayes_irfs_upper->data;
        for (gi = 0; gi < sizes_idx_1; gi++) {
          for (i = 0; i < acj0; i++) {
            d_input_sizes_idx_1 = g_tmp_data[gi];
            if ((d_input_sizes_idx_1 < 0) || (d_input_sizes_idx_1 >
                 dummies_all->size[1] - 1)) {
              rtDynamicBoundsError(d_input_sizes_idx_1, 0, dummies_all->size[1]
                                   - 1, &af_emlrtBCI);
            }

            Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
              dummies_all_data[(input_sizes_idx_1 + i) + dummies_all->size[0] *
              d_input_sizes_idx_1];
          }
        }

        b_empty_non_axis_sizes = ((xt->size[0] != 0) && (xt->size[1] != 0));
        if (b_empty_non_axis_sizes) {
          input_sizes_idx_1 = xt->size[0];
        } else if ((acj0 != 0) && (sizes_idx_1 != 0)) {
          input_sizes_idx_1 = acj0;
        } else {
          input_sizes_idx_1 = xt->size[0];
          if (acj0 > xt->size[0]) {
            input_sizes_idx_1 = acj0;
          }
        }

        if ((xt->size[0] != input_sizes_idx_1) && ((xt->size[0] != 0) &&
             (xt->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((acj0 != input_sizes_idx_1) && ((acj0 != 0) && (sizes_idx_1 != 0)))
        {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
          c_input_sizes_idx_1 = xt->size[1];
        } else {
          c_input_sizes_idx_1 = 0;
        }

        if (!empty_non_axis_sizes && ((acj0 == 0) || (sizes_idx_1 == 0))) {
          sizes_idx_1 = 0;
        }

        nz = b_xt->size[0] * b_xt->size[1];
        b_xt->size[0] = input_sizes_idx_1;
        acj0 = c_input_sizes_idx_1 + sizes_idx_1;
        b_xt->size[1] = acj0;
        emxEnsureCapacity_real_T(b_xt, nz);
        fitted_grid_data = b_xt->data;
        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          for (i = 0; i < input_sizes_idx_1; i++) {
            fitted_grid_data[i + b_xt->size[0] * gi] = xt_data[i +
              input_sizes_idx_1 * gi];
          }
        }

        for (gi = 0; gi < sizes_idx_1; gi++) {
          for (i = 0; i < input_sizes_idx_1; i++) {
            fitted_grid_data[i + b_xt->size[0] * (gi + c_input_sizes_idx_1)] =
              Bayes_irfs_upper_data[i + input_sizes_idx_1 * gi];
          }
        }

        nz = xt->size[0] * xt->size[1];
        xt->size[0] = b_xt->size[0];
        xt->size[1] = acj0;
        emxEnsureCapacity_real_T(xt, nz);
        xt_data = xt->data;
        nz = b_xt->size[0] * b_xt->size[1];
        for (gi = 0; gi < nz; gi++) {
          xt_data[gi] = fitted_grid_data[gi];
        }
      }

      if (hh > x_tail_regime->size[0] - 1) {
        rtDynamicBoundsError(hh, 0, x_tail_regime->size[0] - 1, &bf_emlrtBCI);
      }

      if (ii > x_tail_regime->size[1] - 1) {
        rtDynamicBoundsError(ii, 0, x_tail_regime->size[1] - 1, &cf_emlrtBCI);
      }

      nz = x_tail_regime_data[hh + x_tail_regime->size[0] * ii].f1->size[0] *
        x_tail_regime_data[hh + x_tail_regime->size[0] * ii].f1->size[1];
      x_tail_regime_data[hh + x_tail_regime->size[0] * ii].f1->size[0] =
        xt->size[0];
      x_tail_regime_data[hh + x_tail_regime->size[0] * ii].f1->size[1] =
        xt->size[1];
      emxEnsureCapacity_real_T(x_tail_regime_data[hh + x_tail_regime->size[0] *
        ii].f1, nz);
      nz = xt->size[0] * xt->size[1];
      for (gi = 0; gi < nz; gi++) {
        x_tail_regime_data[hh + x_tail_regime->size[0] * ii].f1->data[gi] =
          xt_data[gi];
      }

      if (hh + 1 > d_loop_ub) {
        rtDynamicBoundsError(hh + 1, 1, d_loop_ub, &df_emlrtBCI);
      }

      if (ii + 1 > N) {
        rtDynamicBoundsError(ii + 1, 1, N, &ef_emlrtBCI);
      }

      f_input_sizes_idx_1 = (int)n_x_precomp_data[hh + n_x_precomp->size[0] * ii];
      if (!o_estimate_threshold) {
        L_sc = (double)T - (double)hh;
        if (p_run + 1.0 > L_sc) {
          b_input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
            rtIntegerError(p_run + 1.0, &bc_emlrtDCI);
          }

          if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
               regime_indicator->size[0])) {
            rtDynamicBoundsError((int)(p_run + 1.0), 1, regime_indicator->size[0],
                                 &ng_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
          if (((int)L_sc < 1) || ((int)L_sc > regime_indicator->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, regime_indicator->size[0],
                                 &og_emlrtBCI);
          }

          nz = (int)L_sc;
        }

        acj0 = nz - b_input_sizes_idx_1;
        tmp_size[1] = acj0;
        indexShapeCheck(regime_indicator->size[0], tmp_size);
        nz = zs->size[0];
        zs->size[0] = acj0;
        emxEnsureCapacity_real_T(zs, nz);
        zs_data = zs->data;
        for (gi = 0; gi < acj0; gi++) {
          zs_data[gi] = -o_logistic_gamma *
            (regime_indicator_data[b_input_sizes_idx_1 + gi] - threshold_level);
        }

        b_exp(zs);
        zs_data = zs->data;
        c_input_sizes_idx_1 = zs->size[0];
        nz = b_jfus->size[0];
        b_jfus->size[0] = zs->size[0];
        emxEnsureCapacity_real_T(b_jfus, nz);
        b_jfus_data = b_jfus->data;
        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          b_jfus_data[gi] = zs_data[gi] + 1.0;
        }

        if (zs->size[0] != b_jfus->size[0]) {
          g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
        }

        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          zs_data[gi] /= b_jfus_data[gi];
        }

        nz = F1->size[0];
        F1->size[0] = zs->size[0];
        emxEnsureCapacity_real_T(F1, nz);
        F1_data = F1->data;
        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          F1_data[gi] = 1.0 - zs_data[gi];
        }

        acj0 = F0_base->size[0] - 1;
        if (hh > F0_base->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, F0_base->size[0] - 1, &pc_emlrtBCI);
        }

        b_input_sizes_idx_1 = F0_base->size[1] - 1;
        if (ii > F0_base->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, F0_base->size[1] - 1, &pc_emlrtBCI);
        }

        nz = F0_base_data[hh + F0_base->size[0] * ii].f1->size[0];
        F0_base_data[hh + F0_base->size[0] * ii].f1->size[0] = zs->size[0];
        emxEnsureCapacity_real_T(F0_base_data[hh + F0_base->size[0] * ii].f1, nz);
        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          if (hh > acj0) {
            rtDynamicBoundsError(hh, 0, acj0, &pc_emlrtBCI);
          }

          if (ii > b_input_sizes_idx_1) {
            rtDynamicBoundsError(ii, 0, b_input_sizes_idx_1, &pc_emlrtBCI);
          }

          F0_base_data[hh + F0_base->size[0] * ii].f1->data[gi] = zs_data[gi];
        }

        acj0 = F1_base->size[0] - 1;
        if (hh > F1_base->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, F1_base->size[0] - 1, &ff_emlrtBCI);
        }

        b_input_sizes_idx_1 = F1_base->size[1] - 1;
        if (ii > F1_base->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, F1_base->size[1] - 1, &ff_emlrtBCI);
        }

        nz = F1_base_data[hh + F1_base->size[0] * ii].f1->size[0];
        F1_base_data[hh + F1_base->size[0] * ii].f1->size[0] = zs->size[0];
        emxEnsureCapacity_real_T(F1_base_data[hh + F1_base->size[0] * ii].f1, nz);
        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          if (hh > acj0) {
            rtDynamicBoundsError(hh, 0, acj0, &ff_emlrtBCI);
          }

          if (ii > b_input_sizes_idx_1) {
            rtDynamicBoundsError(ii, 0, b_input_sizes_idx_1, &ff_emlrtBCI);
          }

          F1_base_data[hh + F1_base->size[0] * ii].f1->data[gi] = F1_data[gi];
        }

        b_empty_non_axis_sizes = ((zs->size[0] != xb->size[0]) && ((zs->size[0]
          != 1) && (xb->size[0] != 1)));
        if (b_empty_non_axis_sizes) {
          emlrtDimSizeImpxCheckR2021b(zs->size[0], xb->size[0], &rb_emlrtECI);
        }

        if (zs->size[0] == xb->size[0]) {
          nz = b0_v_bh->size[0] * b0_v_bh->size[1];
          b0_v_bh->size[0] = zs->size[0];
          acj0 = xb->size[1];
          b0_v_bh->size[1] = xb->size[1];
          emxEnsureCapacity_real_T(b0_v_bh, nz);
          b0_v_bh_data = b0_v_bh->data;
          for (gi = 0; gi < acj0; gi++) {
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              b0_v_bh_data[i + b0_v_bh->size[0] * gi] = zs_data[i] * xb_data[i +
                xb->size[0] * gi];
            }
          }
        } else {
          binary_expand_op_44(b0_v_bh, zs, xb);
          b0_v_bh_data = b0_v_bh->data;
        }

        if (F1->size[0] == xb->size[0]) {
          nz = xb->size[0] * xb->size[1];
          xb->size[0] = zs->size[0];
          emxEnsureCapacity_real_T(xb, nz);
          xb_data = xb->data;
          nz = xb->size[1];
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              xb_data[i + xb->size[0] * gi] *= F1_data[i];
            }
          }
        } else {
          binary_expand_op_43(xb, F1);
          xb_data = xb->data;
        }

        b_empty_non_axis_sizes = ((b0_v_bh->size[0] != 0) && (b0_v_bh->size[1]
          != 0));
        if (b_empty_non_axis_sizes) {
          acj0 = b0_v_bh->size[0];
        } else if ((xb->size[0] != 0) && (xb->size[1] != 0)) {
          acj0 = xb->size[0];
        } else {
          acj0 = b0_v_bh->size[0];
          if (xb->size[0] > b0_v_bh->size[0]) {
            acj0 = xb->size[0];
          }
        }

        if ((b0_v_bh->size[0] != acj0) && ((b0_v_bh->size[0] != 0) &&
             (b0_v_bh->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((xb->size[0] != acj0) && ((xb->size[0] != 0) && (xb->size[1] != 0)))
        {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (acj0 == 0);
        if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
          input_sizes_idx_1 = b0_v_bh->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((xb->size[0] != 0) && (xb->size[1] != 0)))
        {
          sizes_idx_1 = xb->size[1];
        } else {
          sizes_idx_1 = 0;
        }

        b_input_sizes_idx_1 = x_base->size[0] - 1;
        if (hh > x_base->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, x_base->size[0] - 1, &gf_emlrtBCI);
        }

        b_loop_ub = x_base->size[1] - 1;
        if (ii > x_base->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, x_base->size[1] - 1, &gf_emlrtBCI);
        }

        nz = x_base_data[hh + x_base->size[0] * ii].f1->size[0] * x_base_data[hh
          + x_base->size[0] * ii].f1->size[1];
        x_base_data[hh + x_base->size[0] * ii].f1->size[0] = acj0;
        emxEnsureCapacity_real_T(x_base_data[hh + x_base->size[0] * ii].f1, nz);
        if (hh > x_base->size[0] - 1) {
          rtDynamicBoundsError(hh, 0, x_base->size[0] - 1, &gf_emlrtBCI);
        }

        if (ii > x_base->size[1] - 1) {
          rtDynamicBoundsError(ii, 0, x_base->size[1] - 1, &gf_emlrtBCI);
        }

        nz = x_base_data[hh + x_base->size[0] * ii].f1->size[0] * x_base_data[hh
          + x_base->size[0] * ii].f1->size[1];
        x_base_data[hh + x_base->size[0] * ii].f1->size[1] = input_sizes_idx_1 +
          sizes_idx_1;
        emxEnsureCapacity_real_T(x_base_data[hh + x_base->size[0] * ii].f1, nz);
        for (gi = 0; gi < input_sizes_idx_1; gi++) {
          for (i = 0; i < acj0; i++) {
            if (hh > b_input_sizes_idx_1) {
              rtDynamicBoundsError(hh, 0, b_input_sizes_idx_1, &gf_emlrtBCI);
            }

            if (ii > b_loop_ub) {
              rtDynamicBoundsError(ii, 0, b_loop_ub, &gf_emlrtBCI);
            }

            x_base_data[hh + x_base->size[0] * ii].f1->data[i + x_base_data[hh +
              x_base->size[0] * ii].f1->size[0] * gi] = b0_v_bh_data[i + acj0 *
              gi];
          }
        }

        for (gi = 0; gi < sizes_idx_1; gi++) {
          for (i = 0; i < acj0; i++) {
            if (hh > b_input_sizes_idx_1) {
              rtDynamicBoundsError(hh, 0, b_input_sizes_idx_1, &gf_emlrtBCI);
            }

            if (ii > b_loop_ub) {
              rtDynamicBoundsError(ii, 0, b_loop_ub, &gf_emlrtBCI);
            }

            x_base_data[hh + x_base->size[0] * ii].f1->data[i + x_base_data[hh +
              x_base->size[0] * ii].f1->size[0] * (gi + input_sizes_idx_1)] =
              xb_data[i + acj0 * gi];
          }
        }
      }

      bb = (unsigned int)f_input_sizes_idx_1 << 1;

      /*  full doubled width, before AC/leads/dummies -- matches `b=size(x,2)` in the original, computed right after x=[F_0.*x,F_1.*x] */
      n_bh = ((double)bb + ac_width) + (double)xt->size[1];
      if (!(n_bh >= 0.0)) {
        rtNonNegativeError(n_bh, &yb_emlrtDCI);
      }

      if (n_bh != (int)n_bh) {
        rtIntegerError(n_bh, &ac_emlrtDCI);
      }

      c_input_sizes_idx_1 = (int)n_bh;
      nz = zs->size[0];
      zs->size[0] = (int)n_bh;
      emxEnsureCapacity_real_T(zs, nz);
      zs_data = zs->data;
      if (n_bh != (int)n_bh) {
        rtIntegerError(n_bh, &ac_emlrtDCI);
      }

      for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
        zs_data[gi] = 0.0;
      }

      eye(n_bh, b0_v_bh);
      b0_v_bh_data = b0_v_bh->data;
      b_input_sizes_idx_1 = b0_v_bh->size[0] * b0_v_bh->size[1];
      for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
        b0_v_bh_data[gi] *= 1.0E+10;
      }

      if (hh > 0) {
        scc_prior_fcn(hh, o_scc_lags, expl_temp.mean_decay, expl_temp.scc_offset,
                      F1, F0_star);
        F0_star_data = F0_star->data;
        F1_data = F1->data;
        nz = F1->size[0];
        for (gi = 0; gi < nz; gi++) {
          if (gi + 1 > nz) {
            rtDynamicBoundsError(gi + 1, 1, nz, &hf_emlrtBCI);
          }

          acj0 = ((int)bb + gi) + 1;
          if ((acj0 < 1) || (acj0 > (int)n_bh)) {
            rtDynamicBoundsError(acj0, 1, (int)n_bh, &if_emlrtBCI);
          }

          zs_data[acj0 - 1] = F1_data[gi];
          if (gi + 1 > F0_star->size[0]) {
            rtDynamicBoundsError(gi + 1, 1, F0_star->size[0], &jf_emlrtBCI);
          }

          if (acj0 > b0_v_bh->size[0]) {
            rtDynamicBoundsError(acj0, 1, b0_v_bh->size[0], &kf_emlrtBCI);
          }

          if (acj0 > b0_v_bh->size[1]) {
            rtDynamicBoundsError(acj0, 1, b0_v_bh->size[1], &lf_emlrtBCI);
          }

          b0_v_bh_data[(acj0 + b0_v_bh->size[0] * (acj0 - 1)) - 1] =
            F0_star_data[gi] * F0_star_data[gi];
        }
      }

      if (hh == 0) {
        if ((ii == 0) && (expl_temp.proxy_first == 1.0)) {
          if (k < 1) {
            nz = 0;
          } else {
            if ((int)n_bh < 1) {
              rtDynamicBoundsError(1, 1, (int)n_bh, &bg_emlrtBCI);
            }

            if (k > (int)n_bh) {
              rtDynamicBoundsError(k, 1, (int)n_bh, &cg_emlrtBCI);
            }

            nz = k;
          }

          if (nz != 1) {
            rtSizeEq1DError(nz, 1, &sb_emlrtECI);
          }

          zs_data[0] = 1.0;
          bb = (unsigned int)f_input_sizes_idx_1 + (unsigned int)k;
          if ((unsigned int)f_input_sizes_idx_1 + 1U > bb) {
            acj0 = 0;
            nz = 0;
          } else {
            if (((int)((unsigned int)f_input_sizes_idx_1 + 1U) < 1) || ((int)
                 ((unsigned int)f_input_sizes_idx_1 + 1U) > (int)n_bh)) {
              rtDynamicBoundsError((int)((unsigned int)f_input_sizes_idx_1 + 1U),
                                   1, (int)n_bh, &yf_emlrtBCI);
            }

            acj0 = f_input_sizes_idx_1;
            if (((int)bb < 1) || ((int)bb > (int)n_bh)) {
              rtDynamicBoundsError((int)bb, 1, (int)n_bh, &ag_emlrtBCI);
            }

            nz = (int)bb;
          }

          nz -= acj0;
          if (nz != 1) {
            rtSizeEq1DError(nz, 1, &tb_emlrtECI);
          }

          zs_data[acj0] = 1.0;
          if (k < 1) {
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (b0_v_bh->size[0] < 1) {
              rtDynamicBoundsError(1, 1, b0_v_bh->size[0], &uf_emlrtBCI);
            }

            if (k > b0_v_bh->size[0]) {
              rtDynamicBoundsError(k, 1, b0_v_bh->size[0], &vf_emlrtBCI);
            }

            acj0 = k;
            if (b0_v_bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, b0_v_bh->size[1], &wf_emlrtBCI);
            }

            if (k > b0_v_bh->size[1]) {
              rtDynamicBoundsError(k, 1, b0_v_bh->size[1], &xf_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          if (result < 1) {
            rtDynamicBoundsError(1, 1, result, &mf_emlrtBCI);
          }

          L_sc = sige2_data[0] * (threshold_vec_star * threshold_vec_star);
          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          tmp_size[0] = acj0;
          tmp_size[1] = input_sizes_idx_1;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &ub_emlrtECI);
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              b0_v_bh_data[i + b0_v_bh->size[0] * gi] = x_other_lags_data[i +
                acj0 * gi];
            }
          }

          if ((unsigned int)f_input_sizes_idx_1 + 1U > bb) {
            f_input_sizes_idx_1 = 0;
            nz = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (((int)((unsigned int)f_input_sizes_idx_1 + 1U) < 1) || ((int)
                 ((unsigned int)f_input_sizes_idx_1 + 1U) > b0_v_bh->size[0])) {
              rtDynamicBoundsError((int)((unsigned int)f_input_sizes_idx_1 + 1U),
                                   1, b0_v_bh->size[0], &qf_emlrtBCI);
            }

            if (((int)bb < 1) || ((int)bb > b0_v_bh->size[0])) {
              rtDynamicBoundsError((int)bb, 1, b0_v_bh->size[0], &rf_emlrtBCI);
            }

            nz = (int)bb;
            if (((int)((unsigned int)f_input_sizes_idx_1 + 1U) < 1) || ((int)
                 ((unsigned int)f_input_sizes_idx_1 + 1U) > b0_v_bh->size[1])) {
              rtDynamicBoundsError((int)((unsigned int)f_input_sizes_idx_1 + 1U),
                                   1, b0_v_bh->size[1], &sf_emlrtBCI);
            }

            input_sizes_idx_1 = f_input_sizes_idx_1;
            if (((int)bb < 1) || ((int)bb > b0_v_bh->size[1])) {
              rtDynamicBoundsError((int)bb, 1, b0_v_bh->size[1], &tf_emlrtBCI);
            }
          }

          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          acj0 = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < acj0; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          nz -= f_input_sizes_idx_1;
          tmp_size[0] = nz;
          tmp_size[1] = nz;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &vb_emlrtECI);
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < nz; i++) {
              b0_v_bh_data[(f_input_sizes_idx_1 + i) + b0_v_bh->size[0] *
                (input_sizes_idx_1 + gi)] = x_other_lags_data[i + nz * gi];
            }
          }
        } else {
          if (k < 1) {
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (b0_v_bh->size[0] < 1) {
              rtDynamicBoundsError(1, 1, b0_v_bh->size[0], &jg_emlrtBCI);
            }

            if (k > b0_v_bh->size[0]) {
              rtDynamicBoundsError(k, 1, b0_v_bh->size[0], &kg_emlrtBCI);
            }

            acj0 = k;
            if (b0_v_bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, b0_v_bh->size[1], &lg_emlrtBCI);
            }

            if (k > b0_v_bh->size[1]) {
              rtDynamicBoundsError(k, 1, b0_v_bh->size[1], &mg_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          if (ii + 1 > result) {
            rtDynamicBoundsError(ii + 1, 1, result, &dg_emlrtBCI);
          }

          L_sc = sig2g * 225.0;
          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          tmp_size[0] = acj0;
          tmp_size[1] = input_sizes_idx_1;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &wb_emlrtECI);
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              b0_v_bh_data[i + b0_v_bh->size[0] * gi] = x_other_lags_data[i +
                acj0 * gi];
            }
          }

          bb = (unsigned int)f_input_sizes_idx_1 + (unsigned int)k;
          if ((unsigned int)f_input_sizes_idx_1 + 1U > bb) {
            f_input_sizes_idx_1 = 0;
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (((int)((unsigned int)f_input_sizes_idx_1 + 1U) < 1) || ((int)
                 ((unsigned int)f_input_sizes_idx_1 + 1U) > b0_v_bh->size[0])) {
              rtDynamicBoundsError((int)((unsigned int)f_input_sizes_idx_1 + 1U),
                                   1, b0_v_bh->size[0], &fg_emlrtBCI);
            }

            if (((int)bb < 1) || ((int)bb > b0_v_bh->size[0])) {
              rtDynamicBoundsError((int)bb, 1, b0_v_bh->size[0], &gg_emlrtBCI);
            }

            acj0 = (int)bb;
            if (((int)((unsigned int)f_input_sizes_idx_1 + 1U) < 1) || ((int)
                 ((unsigned int)f_input_sizes_idx_1 + 1U) > b0_v_bh->size[1])) {
              rtDynamicBoundsError((int)((unsigned int)f_input_sizes_idx_1 + 1U),
                                   1, b0_v_bh->size[1], &hg_emlrtBCI);
            }

            input_sizes_idx_1 = f_input_sizes_idx_1;
            if (((int)bb < 1) || ((int)bb > b0_v_bh->size[1])) {
              rtDynamicBoundsError((int)bb, 1, b0_v_bh->size[1], &ig_emlrtBCI);
            }
          }

          if (ii + 1 > result) {
            rtDynamicBoundsError(ii + 1, 1, result, &eg_emlrtBCI);
          }

          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          nz = acj0 - f_input_sizes_idx_1;
          tmp_size[0] = nz;
          tmp_size[1] = nz;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &xb_emlrtECI);
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < nz; i++) {
              b0_v_bh_data[(f_input_sizes_idx_1 + i) + b0_v_bh->size[0] *
                (input_sizes_idx_1 + gi)] = x_other_lags_data[i + nz * gi];
            }
          }
        }
      }

      if (hh > b0_v_base->size[0] - 1) {
        rtDynamicBoundsError(hh, 0, b0_v_base->size[0] - 1, &nf_emlrtBCI);
      }

      if (ii > b0_v_base->size[1] - 1) {
        rtDynamicBoundsError(ii, 0, b0_v_base->size[1] - 1, &of_emlrtBCI);
      }

      nz = b0_v_base_data[hh + b0_v_base->size[0] * ii].f1->size[0] *
        b0_v_base_data[hh + b0_v_base->size[0] * ii].f1->size[1];
      b0_v_base_data[hh + b0_v_base->size[0] * ii].f1->size[0] = b0_v_bh->size[0];
      b0_v_base_data[hh + b0_v_base->size[0] * ii].f1->size[1] = b0_v_bh->size[1];
      emxEnsureCapacity_real_T(b0_v_base_data[hh + b0_v_base->size[0] * ii].f1,
        nz);
      for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
        b0_v_base_data[hh + b0_v_base->size[0] * ii].f1->data[gi] =
          b0_v_bh_data[gi];
      }

      acj0 = b0_m_base->size[0] - 1;
      if (hh > b0_m_base->size[0] - 1) {
        rtDynamicBoundsError(hh, 0, b0_m_base->size[0] - 1, &pf_emlrtBCI);
      }

      b_input_sizes_idx_1 = b0_m_base->size[1] - 1;
      if (ii > b0_m_base->size[1] - 1) {
        rtDynamicBoundsError(ii, 0, b0_m_base->size[1] - 1, &pf_emlrtBCI);
      }

      nz = b0_m_base_data[hh + b0_m_base->size[0] * ii].f1->size[0];
      b0_m_base_data[hh + b0_m_base->size[0] * ii].f1->size[0] = (int)n_bh;
      emxEnsureCapacity_real_T(b0_m_base_data[hh + b0_m_base->size[0] * ii].f1,
        nz);
      for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
        if (hh > acj0) {
          rtDynamicBoundsError(hh, 0, acj0, &pf_emlrtBCI);
        }

        if (ii > b_input_sizes_idx_1) {
          rtDynamicBoundsError(ii, 0, b_input_sizes_idx_1, &pf_emlrtBCI);
        }

        b0_m_base_data[hh + b0_m_base->size[0] * ii].f1->data[gi] = zs_data[gi];
      }
    }
  }

  emxFree_real_T(&b_expl_temp);
  emxFree_real_T(&b_shock_series);
  emxFree_real_T(&r2);
  emxFree_real_T(&r1);
  emxFree_int32_T(&r);
  emxFree_real_T(&dummies_all);

  /*  Main sampling loop */
  threshold_vec = expl_temp.threshold_level.data[0];

  /* threshold draws start at threshold_level (MATLAB Coder: set on every path; unused when the threshold is fixed) */
  threshold_vec_star = expl_temp.threshold_level.data[0];
  infeasible = 0;

  /* MATLAB Coder: defined on every path */
  xt->size[0] = 0;
  xt->size[1] = 0;
  xb->size[0] = 0;
  xb->size[1] = 0;
  emxInit_real_T(&F0_grid, 2);
  F0_grid_data = F0_grid->data;
  F0_grid->size[0] = 0;
  F0_grid->size[1] = 0;
  emxInit_real_T(&F1_grid, 2);
  F1_grid_data = F1_grid->data;
  F1_grid->size[0] = 0;
  F1_grid->size[1] = 0;
  emxInit_real_T(&y_star, 1);
  y_star_data = y_star->data;
  y_star->size[0] = 0;
  emxInit_real_T(&y_shock0, 1);
  y_shock0_data = y_shock0->data;
  y_shock0->size[0] = 0;
  emxInit_real_T(&y_shock1, 1);
  y_shock1_data = y_shock1->data;
  y_shock1->size[0] = 0;
  emxInit_real_T(&errors_star, 1);
  errors_star_data = errors_star->data;
  errors_star->size[0] = 0;
  threshold_grid_prctile_size = griddy_ngrid;
  if (griddy_ngrid - 1 >= 0) {
    memset(&threshold_grid_prctile_data[0], 0, (unsigned int)griddy_ngrid *
           sizeof(double));
  }

  n_bh = (double)endogenous_variables->size[1] * (expl_temp.h_max + 1.0);
  if (!(n_bh >= 0.0)) {
    rtNonNegativeError(n_bh, &kc_emlrtDCI);
  }

  if (n_bh != (int)floor(n_bh)) {
    rtIntegerError(n_bh, &lc_emlrtDCI);
  }

  emxInit_real_T(&logliks, 2);
  nz = logliks->size[0] * logliks->size[1];
  logliks->size[0] = 1;
  b_loop_ub = (int)n_bh;
  logliks->size[1] = (int)n_bh;
  emxEnsureCapacity_real_T(logliks, nz);
  logliks_data = logliks->data;
  for (i = 0; i < b_loop_ub; i++) {
    logliks_data[i] = 0.0;
  }

  emxInit_real_T(&logliks_star, 2);
  nz = logliks_star->size[0] * logliks_star->size[1];
  logliks_star->size[0] = 1;
  logliks_star->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(logliks_star, nz);
  logliks_star_data = logliks_star->data;
  for (i = 0; i < b_loop_ub; i++) {
    logliks_star_data[i] = 0.0;
  }

  g = 1.0;
  emxInit_real_T(&irfdiffg, 2);
  emxInit_real_T(&irfg, 2);
  emxInit_real_T(&corrg, 2);
  emxInit_real_T(&corr5g, 2);
  emxInit_real_T(&corr2g, 2);
  emxInit_real_T(&corrhg, 2);
  emxInit_real_T(&betagl, 2);
  emxInit_real_T(&fitted_grid, 2);
  emxInit_real_T(&y_grid, 2);
  emxInit_boolean_T(&hmask, 2);
  emxInit_real_T(&r3, 2);
  emxInit_int32_T(&r4, 2);
  emxInit_real_T(&b_betagl, 2);
  emxInit_real_T(&r5, 2);
  while (g <= CAPN) {
    if (b_mod(g, expl_temp.print_every) == 0.0) {
      /* MATLAB Coder only (web tool progress bar); MATLAB runs the else branch below unchanged */
      if (g < 2.147483648E+9) {
        nz = (int)g;
      } else {
        nz = MAX_int32_T;
      }

      n_bh = rt_roundd_snf(CAPN);
      if (n_bh < 2.147483648E+9) {
        acj0 = (int)n_bh;
      } else {
        acj0 = MAX_int32_T;
      }

      blp_progress(nz, acj0);
    }

    if (e_loop_ub != i5) {
      rtIntegerError(d2, &mc_emlrtDCI);
    }

    input_sizes_idx_1 = irfg->size[0] * irfg->size[1];
    irfg->size[0] = 1;
    irfg->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(irfg, input_sizes_idx_1);
    irfg_data = irfg->data;
    for (i = 0; i < e_loop_ub; i++) {
      irfg_data[i] = 0.0;
    }

    if (e_loop_ub != i5) {
      rtIntegerError(d2, &nc_emlrtDCI);
    }

    input_sizes_idx_1 = irfdiffg->size[0] * irfdiffg->size[1];
    irfdiffg->size[0] = 1;
    irfdiffg->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(irfdiffg, input_sizes_idx_1);
    irfdiffg_data = irfdiffg->data;
    for (i = 0; i < e_loop_ub; i++) {
      irfdiffg_data[i] = 0.0;
    }

    input_sizes_idx_1 = corrg->size[0] * corrg->size[1];
    corrg->size[0] = 1;
    corrg->size[1] = loop_ub;
    emxEnsureCapacity_real_T(corrg, input_sizes_idx_1);
    corrg_data = corrg->data;
    for (i = 0; i < loop_ub; i++) {
      corrg_data[i] = 0.0;
    }

    input_sizes_idx_1 = corr5g->size[0] * corr5g->size[1];
    corr5g->size[0] = 1;
    corr5g->size[1] = loop_ub;
    emxEnsureCapacity_real_T(corr5g, input_sizes_idx_1);
    corr5g_data = corr5g->data;
    for (i = 0; i < loop_ub; i++) {
      corr5g_data[i] = 0.0;
    }

    input_sizes_idx_1 = corr2g->size[0] * corr2g->size[1];
    corr2g->size[0] = 1;
    corr2g->size[1] = loop_ub;
    emxEnsureCapacity_real_T(corr2g, input_sizes_idx_1);
    corr2g_data = corr2g->data;
    for (i = 0; i < loop_ub; i++) {
      corr2g_data[i] = 0.0;
    }

    if (d1 != i3) {
      rtIntegerError(d1, &oc_emlrtDCI);
    }

    input_sizes_idx_1 = corrhg->size[0] * corrhg->size[1];
    corrhg->size[0] = 1;
    corrhg->size[1] = d_loop_ub;
    emxEnsureCapacity_real_T(corrhg, input_sizes_idx_1);
    corrhg_data = corrhg->data;
    for (i = 0; i < d_loop_ub; i++) {
      corrhg_data[i] = 0.0;
    }

    if (!(errors_rows >= 0.0)) {
      rtNonNegativeError(-1.0, &pc_emlrtDCI);
    }

    if (errors_rows != (int)errors_rows) {
      rtIntegerError(errors_rows, &qc_emlrtDCI);
    }

    if (loop_ub != b_i) {
      rtIntegerError(d, &rc_emlrtDCI);
    }

    g_loop_ub = (int)errors_rows;
    nz = errors_g->size[0] * errors_g->size[1];
    errors_g->size[0] = (int)errors_rows;
    errors_g->size[1] = loop_ub;
    emxEnsureCapacity_real_T(errors_g, nz);
    errors_g_data = errors_g->data;
    nz = (int)errors_rows * loop_ub;
    for (i = 0; i < nz; i++) {
      errors_g_data[i] = 0.0;
    }

    if (o_estimate_threshold) {
      threshold_level = threshold_vec;
      if (use_grid) {
        /*  Accumulated across every (h,i) below, one column per grid */
        /*  candidate; combined with griddy_logprior after the h/i loop */
        /*  to draw the next threshold_vec exactly (see that block). */
        threshold_grid_prctile_size = griddy_ngrid;
        if (griddy_ngrid - 1 >= 0) {
          memset(&threshold_grid_prctile_data[0], 0, (unsigned int)griddy_ngrid *
                 sizeof(double));
        }
      } else {
        nz = logliks->size[0] * logliks->size[1];
        logliks->size[0] = 1;
        logliks->size[1] = loop_ub;
        emxEnsureCapacity_real_T(logliks, nz);
        logliks_data = logliks->data;
        for (i = 0; i < loop_ub; i++) {
          logliks_data[i] = 0.0;
        }

        nz = logliks_star->size[0] * logliks_star->size[1];
        logliks_star->size[0] = 1;
        logliks_star->size[1] = loop_ub;
        emxEnsureCapacity_real_T(logliks_star, nz);
        logliks_star_data = logliks_star->data;
        for (i = 0; i < loop_ub; i++) {
          logliks_star_data[i] = 0.0;
        }

        /*  fixed gamma, same for current and proposed */
        n_bh = rndc(t_nu) / (double)t_nu;
        L_sc = 1.0 / n_bh * proposal_scale;
        c_chol(&L_sc);
        threshold_vec_star = threshold_vec + L_sc * b_randn();
        infeasible = 0;
        if ((threshold_vec_star <= threshold_lower) || (threshold_vec_star >=
             threshold_upper)) {
          threshold_vec_star = threshold_vec;
          infeasible = 1;
        }
      }
    }

    for (o_ld = 0.0; o_ld <= o_h_max; o_ld++) {
      L_sc = ((double)T - p_run) - o_ld;
      if (!(L_sc >= 0.0)) {
        rtNonNegativeError(L_sc, &sc_emlrtDCI);
      }

      if (L_sc != (int)floor(L_sc)) {
        rtIntegerError(L_sc, &tc_emlrtDCI);
      }

      h_loop_ub = (int)L_sc;
      nz = errors_hg->size[0] * errors_hg->size[1];
      errors_hg->size[0] = (int)L_sc;
      errors_hg->size[1] = N;
      emxEnsureCapacity_real_T(errors_hg, nz);
      errors_hg_data = errors_hg->data;
      nz = (int)L_sc * N;
      for (gi = 0; gi < nz; gi++) {
        errors_hg_data[gi] = 0.0;
      }

      /* per-variable residuals at this horizon, for the cross-variable correlation diagnostic below */
      for (c_i = 0; c_i < N; c_i++) {
        double corr_pair[3];
        bool d_dummy_eq_data[14];
        ac_width = (double)N * o_ld;
        hi_idx = ac_width + (double)(c_i + 1);
        if (((int)(o_ld + 1.0) < 1) || ((int)(o_ld + 1.0) > d_loop_ub)) {
          rtDynamicBoundsError((int)(o_ld + 1.0), 1, d_loop_ub, &kh_emlrtBCI);
        }

        if (c_i + 1 > N) {
          rtDynamicBoundsError(c_i + 1, 1, N, &lh_emlrtBCI);
        }

        n_x = (int)n_x_precomp_data[((int)(o_ld + 1.0) + n_x_precomp->size[0] *
          c_i) - 1];
        if (!o_estimate_threshold) {
          /*                 %% ---- Fixed-regime fast path: x fully precomputed ---- */
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &uc_emlrtDCI);
          }

          b_empty_non_axis_sizes = (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld +
            1.0) - 1 > y_base->size[0] - 1));
          if (b_empty_non_axis_sizes) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, y_base->size[0] - 1,
                                 &mh_emlrtBCI);
          }

          acj0 = y_base->size[1] - 1;
          if (c_i > y_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &mh_emlrtBCI);
          }

          result = y_base_data[((int)(o_ld + 1.0) + y_base->size[0] * c_i) - 1].
            f1->size[0];
          nz = b_jfus->size[0];
          b_jfus->size[0] = result;
          emxEnsureCapacity_real_T(b_jfus, nz);
          b_jfus_data = b_jfus->data;
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &uc_emlrtDCI);
          }

          if (c_i > y_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &mh_emlrtBCI);
          }

          for (gi = 0; gi < result; gi++) {
            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &vc_emlrtDCI);
            }

            if (c_i > acj0) {
              rtDynamicBoundsError(c_i, 0, acj0, &nh_emlrtBCI);
            }

            b_jfus_data[gi] = y_base_data[((int)(o_ld + 1.0) + y_base->size[0] *
              c_i) - 1].f1->data[gi];
          }

          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &wc_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               x_base->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, x_base->size[0] - 1,
                                 &oh_emlrtBCI);
          }

          if (c_i > x_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, x_base->size[1] - 1, &ph_emlrtBCI);
          }

          nz = x_base_data[((int)(o_ld + 1.0) + x_base->size[0] * c_i) - 1]
            .f1->size[0];
          acj0 = x->size[0] * x->size[1];
          x->size[0] = nz;
          b_input_sizes_idx_1 = x_base_data[((int)(o_ld + 1.0) + x_base->size[0]
            * c_i) - 1].f1->size[1];
          x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(x, acj0);
          x_data = x->data;
          nz *= b_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            x_data[gi] = x_base_data[((int)(o_ld + 1.0) + x_base->size[0] * c_i)
              - 1].f1->data[gi];
          }

          if (o_ld > 0.0) {
            j = 0.0;
            if (o_ld > o_scc_lags) {
              j = o_ld - o_scc_lags;
            }

            while (j <= o_ld - 1.0) {
              L_sc = (p_run + 1.0) + j;
              n_bh = ((double)T - o_ld) + j;
              if (L_sc > n_bh) {
                acj0 = 0;
                nz = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &xc_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &rh_emlrtBCI);
                }

                acj0 = (int)L_sc - 1;
                if (n_bh != (int)floor(n_bh)) {
                  rtIntegerError(n_bh, &yc_emlrtDCI);
                }

                if (((int)n_bh < 1) || ((int)n_bh > (int)errors_rows)) {
                  rtDynamicBoundsError((int)n_bh, 1, (int)errors_rows,
                                       &sh_emlrtBCI);
                }

                nz = (int)n_bh;
              }

              b_input_sizes_idx_1 = (int)((double)N * j + (double)(c_i + 1));
              if ((b_input_sizes_idx_1 < 1) || (b_input_sizes_idx_1 > loop_ub))
              {
                rtDynamicBoundsError(b_input_sizes_idx_1, 1, loop_ub,
                                     &qh_emlrtBCI);
              }

              input_sizes_idx_1 = nz - acj0;
              nz = betag->size[0];
              betag->size[0] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag, nz);
              betag_data = betag->data;
              for (gi = 0; gi < input_sizes_idx_1; gi++) {
                betag_data[gi] = errors_g_data[(acj0 + gi) + errors_g->size[0] *
                  (b_input_sizes_idx_1 - 1)];
              }

              b_empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_empty_non_axis_sizes) {
                acj0 = x->size[0];
              } else if (input_sizes_idx_1 != 0) {
                acj0 = input_sizes_idx_1;
              } else {
                acj0 = x->size[0];
                if (x->size[0] < 0) {
                  acj0 = 0;
                }
              }

              if ((x->size[0] != acj0) && ((x->size[0] != 0) && (x->size[1] != 0)))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((input_sizes_idx_1 != acj0) && (input_sizes_idx_1 != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (acj0 == 0);
              if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              nz = b_xt->size[0] * b_xt->size[1];
              b_xt->size[0] = acj0;
              input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
              b_xt->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_xt, nz);
              fitted_grid_data = b_xt->data;
              for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  fitted_grid_data[i + b_xt->size[0] * gi] = x_data[i + acj0 *
                    gi];
                }
              }

              for (gi = 0; gi < sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  fitted_grid_data[i + b_xt->size[0] * c_input_sizes_idx_1] =
                    betag_data[i];
                }
              }

              nz = x->size[0] * x->size[1];
              x->size[0] = b_xt->size[0];
              x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, nz);
              x_data = x->data;
              nz = b_xt->size[0] * b_xt->size[1];
              for (gi = 0; gi < nz; gi++) {
                x_data[gi] = fitted_grid_data[gi];
              }

              j++;
            }
          }

          n_xnd = x->size[1];

          /*  matches n_xnd=size(x,2) in the original -- width before leads/dummies, used below to size betagl on g>1 */
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &ad_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               x_tail_regime->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, x_tail_regime->size[0]
                                 - 1, &th_emlrtBCI);
          }

          if (c_i > x_tail_regime->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, x_tail_regime->size[1] - 1,
                                 &uh_emlrtBCI);
          }

          b_empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            b_input_sizes_idx_1 = x->size[0];
          } else {
            nz = x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
              c_i) - 1].f1->size[0];
            if ((nz != 0) && (x_tail_regime_data[((int)(o_ld + 1.0) +
                  x_tail_regime->size[0] * c_i) - 1].f1->size[1] != 0)) {
              b_input_sizes_idx_1 = nz;
            } else {
              b_input_sizes_idx_1 = x->size[0];
              if (nz > x->size[0]) {
                b_input_sizes_idx_1 = nz;
              }
            }
          }

          if ((x->size[0] != b_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          nz = x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
            c_i) - 1].f1->size[0];
          if ((nz != b_input_sizes_idx_1) && ((nz != 0) && (x_tail_regime_data
                [((int)(o_ld + 1.0) + x_tail_regime->size[0] * c_i) - 1]
                .f1->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            acj0 = x->size[1];
          } else {
            acj0 = 0;
          }

          if (empty_non_axis_sizes || ((nz != 0) && (x_tail_regime_data[((int)
                 (o_ld + 1.0) + x_tail_regime->size[0] * c_i) - 1].f1->size[1]
                != 0))) {
            sizes_idx_1 = x_tail_regime_data[((int)(o_ld + 1.0) +
              x_tail_regime->size[0] * c_i) - 1].f1->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          nz = b_xt->size[0] * b_xt->size[1];
          b_xt->size[0] = b_input_sizes_idx_1;
          input_sizes_idx_1 = acj0 + sizes_idx_1;
          b_xt->size[1] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_xt, nz);
          fitted_grid_data = b_xt->data;
          for (gi = 0; gi < acj0; gi++) {
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              fitted_grid_data[i + b_xt->size[0] * gi] = x_data[i +
                b_input_sizes_idx_1 * gi];
            }
          }

          for (gi = 0; gi < sizes_idx_1; gi++) {
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              fitted_grid_data[i + b_xt->size[0] * (gi + acj0)] =
                x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
                                    c_i) - 1].f1->data[i + b_input_sizes_idx_1 *
                gi];
            }
          }

          nz = x->size[0] * x->size[1];
          x->size[0] = b_xt->size[0];
          x->size[1] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(x, nz);
          x_data = x->data;
          nz = b_xt->size[0] * b_xt->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_data[gi] = fitted_grid_data[gi];
          }

          if (o_ld > 0.0) {
            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &bd_emlrtDCI);
            }

            if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                 F0_base->size[0] - 1)) {
              rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, F0_base->size[0] -
                                   1, &vh_emlrtBCI);
            }

            if (c_i > F0_base->size[1] - 1) {
              rtDynamicBoundsError(c_i, 0, F0_base->size[1] - 1, &wh_emlrtBCI);
            }

            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &cd_emlrtDCI);
            }

            if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                 F1_base->size[0] - 1)) {
              rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, F1_base->size[0] -
                                   1, &xh_emlrtBCI);
            }

            if (c_i > F1_base->size[1] - 1) {
              rtDynamicBoundsError(c_i, 0, F1_base->size[1] - 1, &yh_emlrtBCI);
            }

            L_sc = (double)T - o_ld;
            if (p_run + 1.0 > L_sc) {
              b_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &ae_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->size[0],
                                     &wn_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                     &xn_emlrtBCI);
              }

              nz = (int)L_sc;
            }

            if (k < 1) {
              b_loop_ub = 0;
            } else {
              b_loop_ub = k;
            }

            c_input_sizes_idx_1 = F0_base_data[((int)(o_ld + 1.0) +
              F0_base->size[0] * c_i) - 1].f1->size[0];
            acj0 = nz - b_input_sizes_idx_1;
            if ((c_input_sizes_idx_1 != acj0) && ((c_input_sizes_idx_1 != 1) &&
                 (acj0 != 1))) {
              emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1, acj0,
                &yb_emlrtECI);
            }

            if (k < 1) {
              f_input_sizes_idx_1 = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &un_emlrtBCI);
              }

              if (k > i1) {
                rtDynamicBoundsError(k, 1, i1, &vn_emlrtBCI);
              }

              f_input_sizes_idx_1 = k;
            }

            b_N = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
            if ((b_N < 1) || (b_N > i2)) {
              rtDynamicBoundsError(b_N, 1, i2, &ai_emlrtBCI);
            }

            c_tmp_size[0] = 1;
            c_tmp_size[1] = f_input_sizes_idx_1;
            for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
              h_tmp_data[gi] = prmtr_level_store_data[(b_N +
                prmtr_level_store->size[0] * gi) - 1];
            }

            if (c_input_sizes_idx_1 == acj0) {
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = c_input_sizes_idx_1;
              Bayes_irfs_upper->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < b_loop_ub; gi++) {
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    F0_base_data[((int)(o_ld + 1.0) + F0_base->size[0] * c_i) -
                    1].f1->data[i] * shock_series_data[(b_input_sizes_idx_1 + i)
                    + shock_series->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_60(Bayes_irfs_upper, F0_base, o_ld, c_i,
                                  shock_series, b_input_sizes_idx_1, nz,
                                  b_loop_ub - 1);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            }

            c_tmp_data.data = &h_tmp_data[0];
            c_tmp_data.size = &c_tmp_size[0];
            c_tmp_data.allocatedSize = 2;
            c_tmp_data.numDimensions = 2;
            c_tmp_data.canFreeData = false;
            d_dynamic_size_checks(Bayes_irfs_upper, &c_tmp_data,
                                  Bayes_irfs_upper->size[1], f_input_sizes_idx_1);
            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = Bayes_irfs_upper->size[0];
            x_other_lags->size[1] = Bayes_irfs_upper->size[1];
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              x_other_lags_data[gi] = Bayes_irfs_upper_data[gi];
            }

            c_tmp_data.data = &h_tmp_data[0];
            c_tmp_data.size = &c_tmp_size[0];
            c_tmp_data.allocatedSize = 2;
            c_tmp_data.numDimensions = 2;
            c_tmp_data.canFreeData = false;
            g_mtimes(x_other_lags, &c_tmp_data, b_jfus);
            if ((result != b_jfus->size[0]) && ((result != 1) && (b_jfus->size[0]
                  != 1))) {
              emlrtDimSizeImpxCheckR2021b(result, b_jfus->size[0], &ac_emlrtECI);
            }

            if (result == b_jfus->size[0]) {
              nz = b_jfus->size[0];
              b_jfus->size[0] = result;
              emxEnsureCapacity_real_T(b_jfus, nz);
              b_jfus_data = b_jfus->data;
              for (gi = 0; gi < result; gi++) {
                b_jfus_data[gi] = y_base_data[((int)(o_ld + 1.0) + y_base->size
                  [0] * c_i) - 1].f1->data[gi] - b_jfus_data[gi];
              }
            } else {
              binary_expand_op_61(b_jfus, y_base, o_ld, c_i);
              b_jfus_data = b_jfus->data;
            }

            if (p_run + 1.0 > L_sc) {
              f_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &yd_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->size[0],
                                     &sn_emlrtBCI);
              }

              f_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                     &tn_emlrtBCI);
              }

              input_sizes_idx_1 = (int)L_sc;
            }

            if (k < 1) {
              result = 0;
            } else {
              result = k;
            }

            sizes_idx_1 = F1_base_data[((int)(o_ld + 1.0) + F1_base->size[0] *
              c_i) - 1].f1->size[0];
            b_input_sizes_idx_1 = input_sizes_idx_1 - f_input_sizes_idx_1;
            if ((sizes_idx_1 != b_input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                 (b_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, b_input_sizes_idx_1,
                &bc_emlrtECI);
            }

            bb = (unsigned int)n_x + (unsigned int)k;
            if ((unsigned int)n_x + 1U > bb) {
              b_loop_ub = 0;
              nz = 0;
            } else {
              if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)
                    n_x + 1U) > i1)) {
                rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                     &qn_emlrtBCI);
              }

              b_loop_ub = n_x;
              if (((int)bb < 1) || ((int)bb > i1)) {
                rtDynamicBoundsError((int)bb, 1, i1, &rn_emlrtBCI);
              }

              nz = (int)bb;
            }

            acj0 = jfus->size[0] * jfus->size[1];
            jfus->size[0] = 1;
            c_input_sizes_idx_1 = nz - b_loop_ub;
            jfus->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(jfus, acj0);
            jfus_data = jfus->data;
            for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
              jfus_data[gi] = prmtr_level_store_data[(b_N +
                prmtr_level_store->size[0] * (b_loop_ub + gi)) - 1];
            }

            if (sizes_idx_1 == b_input_sizes_idx_1) {
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = sizes_idx_1;
              Bayes_irfs_upper->size[1] = result;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < result; gi++) {
                for (i = 0; i < sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    F1_base_data[((int)(o_ld + 1.0) + F1_base->size[0] * c_i) -
                    1].f1->data[i] * shock_series_data[(f_input_sizes_idx_1 + i)
                    + shock_series->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_60(Bayes_irfs_upper, F1_base, o_ld, c_i,
                                  shock_series, f_input_sizes_idx_1,
                                  input_sizes_idx_1, result - 1);
            }

            d_dynamic_size_checks(Bayes_irfs_upper, jfus, Bayes_irfs_upper->
                                  size[1], c_input_sizes_idx_1);
            g_mtimes(Bayes_irfs_upper, jfus, F0_star);
            F0_star_data = F0_star->data;
            nz = b_jfus->size[0];
            if ((b_jfus->size[0] != F0_star->size[0]) && ((b_jfus->size[0] != 1)
                 && (F0_star->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_jfus->size[0], F0_star->size[0],
                &cc_emlrtECI);
            }

            if (b_jfus->size[0] == F0_star->size[0]) {
              for (gi = 0; gi < nz; gi++) {
                b_jfus_data[gi] -= F0_star_data[gi];
              }
            } else {
              b_minus(b_jfus, F0_star);
              b_jfus_data = b_jfus->data;
            }
          }
        } else {
          /*                 %% ---- MH/griddy path: reweight the precomputed raw block ---- */
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &be_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               x_raw_base->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, x_raw_base->size[0] -
                                 1, &yn_emlrtBCI);
          }

          if (c_i > x_raw_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, x_raw_base->size[1] - 1, &ao_emlrtBCI);
          }

          b_loop_ub = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
            c_i) - 1].f1->size[0];
          nz = xb->size[0] * xb->size[1];
          xb->size[0] = b_loop_ub;
          c_input_sizes_idx_1 = x_raw_base_data[((int)(o_ld + 1.0) +
            x_raw_base->size[0] * c_i) - 1].f1->size[1];
          xb->size[1] = c_input_sizes_idx_1;
          emxEnsureCapacity_real_T(xb, nz);
          xb_data = xb->data;
          nz = b_loop_ub * c_input_sizes_idx_1;
          for (gi = 0; gi < nz; gi++) {
            xb_data[gi] = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size
              [0] * c_i) - 1].f1->data[gi];
          }

          sig2g = (double)T - o_ld;
          if (p_run + 1.0 > sig2g) {
            b_input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
              rtIntegerError(p_run + 1.0, &te_emlrtDCI);
            }

            if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                 regime_indicator->size[0])) {
              rtDynamicBoundsError((int)(p_run + 1.0), 1, regime_indicator->
                                   size[0], &tp_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
            if (((int)sig2g < 1) || ((int)sig2g > regime_indicator->size[0])) {
              rtDynamicBoundsError((int)sig2g, 1, regime_indicator->size[0],
                                   &up_emlrtBCI);
            }

            nz = (int)sig2g;
          }

          acj0 = nz - b_input_sizes_idx_1;
          tmp_size[1] = acj0;
          indexShapeCheck(regime_indicator->size[0], tmp_size);
          nz = zs->size[0];
          zs->size[0] = acj0;
          emxEnsureCapacity_real_T(zs, nz);
          zs_data = zs->data;
          for (gi = 0; gi < acj0; gi++) {
            zs_data[gi] = -o_logistic_gamma *
              (regime_indicator_data[b_input_sizes_idx_1 + gi] - threshold_level);
          }

          b_exp(zs);
          zs_data = zs->data;
          b_input_sizes_idx_1 = zs->size[0];
          nz = b_jfus->size[0];
          b_jfus->size[0] = zs->size[0];
          emxEnsureCapacity_real_T(b_jfus, nz);
          b_jfus_data = b_jfus->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            b_jfus_data[gi] = zs_data[gi] + 1.0;
          }

          if (zs->size[0] != b_jfus->size[0]) {
            g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
          }

          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            zs_data[gi] /= b_jfus_data[gi];
          }

          nz = F1->size[0];
          F1->size[0] = zs->size[0];
          emxEnsureCapacity_real_T(F1, nz);
          F1_data = F1->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            F1_data[gi] = 1.0 - zs_data[gi];
          }

          empty_non_axis_sizes = ((zs->size[0] != b_loop_ub) && ((zs->size[0] !=
            1) && (b_loop_ub != 1)));
          if (empty_non_axis_sizes) {
            emlrtDimSizeImpxCheckR2021b(zs->size[0], b_loop_ub, &ld_emlrtECI);
          }

          if (zs->size[0] == b_loop_ub) {
            nz = b0_v_bh->size[0] * b0_v_bh->size[1];
            b0_v_bh->size[0] = zs->size[0];
            b0_v_bh->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b0_v_bh, nz);
            b0_v_bh_data = b0_v_bh->data;
            for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                b0_v_bh_data[i + b0_v_bh->size[0] * gi] = zs_data[i] *
                  x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] * c_i)
                  - 1].f1->data[i + x_raw_base_data[((int)(o_ld + 1.0) +
                  x_raw_base->size[0] * c_i) - 1].f1->size[0] * gi];
              }
            }
          } else {
            binary_expand_op_66(b0_v_bh, zs, x_raw_base, o_ld, c_i);
            b0_v_bh_data = b0_v_bh->data;
          }

          if (F1->size[0] == x_raw_base_data[((int)(o_ld + 1.0) +
               x_raw_base->size[0] * c_i) - 1].f1->size[0]) {
            nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
            Bayes_irfs_upper->size[0] = zs->size[0];
            acj0 = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
              c_i) - 1].f1->size[1];
            Bayes_irfs_upper->size[1] = acj0;
            emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
            Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            for (gi = 0; gi < acj0; gi++) {
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                  F1_data[i] * x_raw_base_data[((int)(o_ld + 1.0) +
                  x_raw_base->size[0] * c_i) - 1].f1->data[i + x_raw_base_data
                  [((int)(o_ld + 1.0) + x_raw_base->size[0] * c_i) - 1].f1->
                  size[0] * gi];
              }
            }
          } else {
            binary_expand_op_66(Bayes_irfs_upper, F1, x_raw_base, o_ld, c_i);
            Bayes_irfs_upper_data = Bayes_irfs_upper->data;
          }

          b_empty_non_axis_sizes = ((b0_v_bh->size[0] != 0) && (b0_v_bh->size[1]
            != 0));
          if (b_empty_non_axis_sizes) {
            acj0 = b0_v_bh->size[0];
          } else if ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->
                      size[1] != 0)) {
            acj0 = Bayes_irfs_upper->size[0];
          } else {
            acj0 = b0_v_bh->size[0];
            if (Bayes_irfs_upper->size[0] > b0_v_bh->size[0]) {
              acj0 = Bayes_irfs_upper->size[0];
            }
          }

          if ((b0_v_bh->size[0] != acj0) && ((b0_v_bh->size[0] != 0) &&
               (b0_v_bh->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((Bayes_irfs_upper->size[0] != acj0) && ((Bayes_irfs_upper->size[0]
                != 0) && (Bayes_irfs_upper->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (acj0 == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            input_sizes_idx_1 = b0_v_bh->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((Bayes_irfs_upper->size[0] != 0) &&
               (Bayes_irfs_upper->size[1] != 0))) {
            sizes_idx_1 = Bayes_irfs_upper->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          nz = x->size[0] * x->size[1];
          x->size[0] = acj0;
          x->size[1] = input_sizes_idx_1 + sizes_idx_1;
          emxEnsureCapacity_real_T(x, nz);
          x_data = x->data;
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              x_data[i + x->size[0] * gi] = b0_v_bh_data[i + acj0 * gi];
            }
          }

          for (gi = 0; gi < sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              x_data[i + x->size[0] * (gi + input_sizes_idx_1)] =
                Bayes_irfs_upper_data[i + acj0 * gi];
            }
          }

          if (o_ld > 0.0) {
            j = 0.0;
            if (o_ld > o_scc_lags) {
              j = o_ld - o_scc_lags;
            }

            while (j <= o_ld - 1.0) {
              L_sc = (p_run + 1.0) + j;
              n_bh = sig2g + j;
              if (L_sc > n_bh) {
                acj0 = 0;
                nz = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &ce_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &co_emlrtBCI);
                }

                acj0 = (int)L_sc - 1;
                if (n_bh != (int)floor(n_bh)) {
                  rtIntegerError(n_bh, &de_emlrtDCI);
                }

                if (((int)n_bh < 1) || ((int)n_bh > (int)errors_rows)) {
                  rtDynamicBoundsError((int)n_bh, 1, (int)errors_rows,
                                       &do_emlrtBCI);
                }

                nz = (int)n_bh;
              }

              b_input_sizes_idx_1 = (int)((double)N * j + (double)(c_i + 1));
              if ((b_input_sizes_idx_1 < 1) || (b_input_sizes_idx_1 > loop_ub))
              {
                rtDynamicBoundsError(b_input_sizes_idx_1, 1, loop_ub,
                                     &bo_emlrtBCI);
              }

              b_loop_ub = nz - acj0;
              nz = betag->size[0];
              betag->size[0] = b_loop_ub;
              emxEnsureCapacity_real_T(betag, nz);
              betag_data = betag->data;
              for (gi = 0; gi < b_loop_ub; gi++) {
                betag_data[gi] = errors_g_data[(acj0 + gi) + errors_g->size[0] *
                  (b_input_sizes_idx_1 - 1)];
              }

              b_empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_empty_non_axis_sizes) {
                acj0 = x->size[0];
              } else if (b_loop_ub != 0) {
                acj0 = b_loop_ub;
              } else {
                acj0 = x->size[0];
                if (x->size[0] < 0) {
                  acj0 = 0;
                }
              }

              if ((x->size[0] != acj0) && ((x->size[0] != 0) && (x->size[1] != 0)))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b_loop_ub != acj0) && (b_loop_ub != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (acj0 == 0);
              if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              nz = b_xt->size[0] * b_xt->size[1];
              b_xt->size[0] = acj0;
              c_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
              b_xt->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_xt, nz);
              fitted_grid_data = b_xt->data;
              for (gi = 0; gi < input_sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  fitted_grid_data[i + b_xt->size[0] * gi] = x_data[i + acj0 *
                    gi];
                }
              }

              for (gi = 0; gi < sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  fitted_grid_data[i + b_xt->size[0] * input_sizes_idx_1] =
                    betag_data[i];
                }
              }

              nz = x->size[0] * x->size[1];
              x->size[0] = b_xt->size[0];
              x->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, nz);
              x_data = x->data;
              nz = b_xt->size[0] * b_xt->size[1];
              for (gi = 0; gi < nz; gi++) {
                x_data[gi] = fitted_grid_data[gi];
              }

              j++;
            }
          }

          n_xnd = x->size[1];

          /*  matches n_xnd=size(x,2) in the original */
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &ee_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               x_tail_regime->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, x_tail_regime->size[0]
                                 - 1, &eo_emlrtBCI);
          }

          if (c_i > x_tail_regime->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, x_tail_regime->size[1] - 1,
                                 &fo_emlrtBCI);
          }

          b_empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_empty_non_axis_sizes) {
            input_sizes_idx_1 = x->size[0];
          } else {
            nz = x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
              c_i) - 1].f1->size[0];
            if ((nz != 0) && (x_tail_regime_data[((int)(o_ld + 1.0) +
                  x_tail_regime->size[0] * c_i) - 1].f1->size[1] != 0)) {
              input_sizes_idx_1 = nz;
            } else {
              input_sizes_idx_1 = x->size[0];
              if (nz > x->size[0]) {
                input_sizes_idx_1 = nz;
              }
            }
          }

          if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          f_loop_ub = x_tail_regime_data[((int)(o_ld + 1.0) +
            x_tail_regime->size[0] * c_i) - 1].f1->size[0];
          if ((f_loop_ub != input_sizes_idx_1) && ((f_loop_ub != 0) &&
               (x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
                 c_i) - 1].f1->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
            acj0 = x->size[1];
          } else {
            acj0 = 0;
          }

          if (empty_non_axis_sizes || ((f_loop_ub != 0) && (x_tail_regime_data
                [((int)(o_ld + 1.0) + x_tail_regime->size[0] * c_i) - 1]
                .f1->size[1] != 0))) {
            sizes_idx_1 = x_tail_regime_data[((int)(o_ld + 1.0) +
              x_tail_regime->size[0] * c_i) - 1].f1->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          nz = b_xt->size[0] * b_xt->size[1];
          b_xt->size[0] = input_sizes_idx_1;
          b_input_sizes_idx_1 = acj0 + sizes_idx_1;
          b_xt->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_xt, nz);
          fitted_grid_data = b_xt->data;
          for (gi = 0; gi < acj0; gi++) {
            for (i = 0; i < input_sizes_idx_1; i++) {
              fitted_grid_data[i + b_xt->size[0] * gi] = x_data[i +
                input_sizes_idx_1 * gi];
            }
          }

          for (gi = 0; gi < sizes_idx_1; gi++) {
            for (i = 0; i < input_sizes_idx_1; i++) {
              fitted_grid_data[i + b_xt->size[0] * (gi + acj0)] =
                x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0] *
                                    c_i) - 1].f1->data[i + input_sizes_idx_1 *
                gi];
            }
          }

          nz = x->size[0] * x->size[1];
          x->size[0] = b_xt->size[0];
          x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(x, nz);
          x_data = x->data;
          nz = b_xt->size[0] * b_xt->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_data[gi] = fitted_grid_data[gi];
          }

          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &fe_emlrtDCI);
          }

          empty_non_axis_sizes = (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld +
            1.0) - 1 > y_base->size[0] - 1));
          if (empty_non_axis_sizes) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, y_base->size[0] - 1,
                                 &go_emlrtBCI);
          }

          acj0 = y_base->size[1] - 1;
          if (c_i > y_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &go_emlrtBCI);
          }

          input_sizes_idx_1 = y_base_data[((int)(o_ld + 1.0) + y_base->size[0] *
            c_i) - 1].f1->size[0];
          nz = b_jfus->size[0];
          b_jfus->size[0] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_jfus, nz);
          b_jfus_data = b_jfus->data;
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &fe_emlrtDCI);
          }

          if (c_i > y_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &go_emlrtBCI);
          }

          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &ge_emlrtDCI);
            }

            if (c_i > acj0) {
              rtDynamicBoundsError(c_i, 0, acj0, &ho_emlrtBCI);
            }

            b_jfus_data[gi] = y_base_data[((int)(o_ld + 1.0) + y_base->size[0] *
              c_i) - 1].f1->data[gi];
          }

          if (o_ld > 0.0) {
            if (p_run + 1.0 > sig2g) {
              b_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &se_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->size[0],
                                     &rp_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                     &sp_emlrtBCI);
              }

              nz = (int)sig2g;
            }

            if (k < 1) {
              b_loop_ub = 0;
            } else {
              b_loop_ub = k;
            }

            c_input_sizes_idx_1 = zs->size[0];
            acj0 = nz - b_input_sizes_idx_1;
            if ((zs->size[0] != acj0) && ((zs->size[0] != 1) && (acj0 != 1))) {
              emlrtDimSizeImpxCheckR2021b(zs->size[0], acj0, &md_emlrtECI);
            }

            if (k < 1) {
              f_input_sizes_idx_1 = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &pp_emlrtBCI);
              }

              if (k > i1) {
                rtDynamicBoundsError(k, 1, i1, &qp_emlrtBCI);
              }

              f_input_sizes_idx_1 = k;
            }

            b_N = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
            if ((b_N < 1) || (b_N > i2)) {
              rtDynamicBoundsError(b_N, 1, i2, &io_emlrtBCI);
            }

            c_tmp_size[0] = 1;
            c_tmp_size[1] = f_input_sizes_idx_1;
            for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
              h_tmp_data[gi] = prmtr_level_store_data[(b_N +
                prmtr_level_store->size[0] * gi) - 1];
            }

            if (zs->size[0] == acj0) {
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = zs->size[0];
              Bayes_irfs_upper->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < b_loop_ub; gi++) {
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    zs_data[i] * shock_series_data[(b_input_sizes_idx_1 + i) +
                    shock_series->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_63(Bayes_irfs_upper, zs, shock_series,
                                  b_input_sizes_idx_1, nz, b_loop_ub - 1);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            }

            c_tmp_data.data = &h_tmp_data[0];
            c_tmp_data.size = &c_tmp_size[0];
            c_tmp_data.allocatedSize = 2;
            c_tmp_data.numDimensions = 2;
            c_tmp_data.canFreeData = false;
            d_dynamic_size_checks(Bayes_irfs_upper, &c_tmp_data,
                                  Bayes_irfs_upper->size[1], f_input_sizes_idx_1);
            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = Bayes_irfs_upper->size[0];
            x_other_lags->size[1] = Bayes_irfs_upper->size[1];
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              x_other_lags_data[gi] = Bayes_irfs_upper_data[gi];
            }

            c_tmp_data.data = &h_tmp_data[0];
            c_tmp_data.size = &c_tmp_size[0];
            c_tmp_data.allocatedSize = 2;
            c_tmp_data.numDimensions = 2;
            c_tmp_data.canFreeData = false;
            g_mtimes(x_other_lags, &c_tmp_data, b_jfus);
            if ((input_sizes_idx_1 != b_jfus->size[0]) && ((input_sizes_idx_1 !=
                  1) && (b_jfus->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(input_sizes_idx_1, b_jfus->size[0],
                &nd_emlrtECI);
            }

            if (input_sizes_idx_1 == b_jfus->size[0]) {
              nz = b_jfus->size[0];
              b_jfus->size[0] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_jfus, nz);
              b_jfus_data = b_jfus->data;
              for (gi = 0; gi < input_sizes_idx_1; gi++) {
                b_jfus_data[gi] = y_base_data[((int)(o_ld + 1.0) + y_base->size
                  [0] * c_i) - 1].f1->data[gi] - b_jfus_data[gi];
              }
            } else {
              binary_expand_op_61(b_jfus, y_base, o_ld, c_i);
              b_jfus_data = b_jfus->data;
            }

            if (p_run + 1.0 > sig2g) {
              input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &re_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->size[0],
                                     &np_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                     &op_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)sig2g;
            }

            if (k < 1) {
              result = 0;
            } else {
              result = k;
            }

            sizes_idx_1 = F1->size[0];
            b_loop_ub = b_input_sizes_idx_1 - input_sizes_idx_1;
            if ((F1->size[0] != b_loop_ub) && ((F1->size[0] != 1) && (b_loop_ub
                  != 1))) {
              emlrtDimSizeImpxCheckR2021b(F1->size[0], b_loop_ub, &od_emlrtECI);
            }

            bb = (unsigned int)n_x + (unsigned int)k;
            if ((unsigned int)n_x + 1U > bb) {
              c_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)
                    n_x + 1U) > i1)) {
                rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                     &lp_emlrtBCI);
              }

              c_input_sizes_idx_1 = n_x;
              if (((int)bb < 1) || ((int)bb > i1)) {
                rtDynamicBoundsError((int)bb, 1, i1, &mp_emlrtBCI);
              }

              nz = (int)bb;
            }

            acj0 = jfus->size[0] * jfus->size[1];
            jfus->size[0] = 1;
            f_input_sizes_idx_1 = nz - c_input_sizes_idx_1;
            jfus->size[1] = f_input_sizes_idx_1;
            emxEnsureCapacity_real_T(jfus, acj0);
            jfus_data = jfus->data;
            for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
              jfus_data[gi] = prmtr_level_store_data[(b_N +
                prmtr_level_store->size[0] * (c_input_sizes_idx_1 + gi)) - 1];
            }

            if (F1->size[0] == b_loop_ub) {
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = F1->size[0];
              Bayes_irfs_upper->size[1] = result;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < result; gi++) {
                for (i = 0; i < sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    F1_data[i] * shock_series_data[(input_sizes_idx_1 + i) +
                    shock_series->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_63(Bayes_irfs_upper, F1, shock_series,
                                  input_sizes_idx_1, b_input_sizes_idx_1, result
                                  - 1);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            }

            d_dynamic_size_checks(Bayes_irfs_upper, jfus, Bayes_irfs_upper->
                                  size[1], f_input_sizes_idx_1);
            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = Bayes_irfs_upper->size[0];
            x_other_lags->size[1] = Bayes_irfs_upper->size[1];
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              x_other_lags_data[gi] = Bayes_irfs_upper_data[gi];
            }

            g_mtimes(x_other_lags, jfus, F0_star);
            F0_star_data = F0_star->data;
            nz = b_jfus->size[0];
            if ((b_jfus->size[0] != F0_star->size[0]) && ((b_jfus->size[0] != 1)
                 && (F0_star->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_jfus->size[0], F0_star->size[0],
                &pd_emlrtECI);
            }

            if (b_jfus->size[0] == F0_star->size[0]) {
              for (gi = 0; gi < nz; gi++) {
                b_jfus_data[gi] -= F0_star_data[gi];
              }
            } else {
              b_minus(b_jfus, F0_star);
              b_jfus_data = b_jfus->data;
            }
          }

          if (use_grid) {
            /*                     %% ---- griddy/collapsed: regime weights for every grid candidate at once; residuals/logliks computed after betag is drawn below, once per candidate rather than rebuilding a full design matrix per candidate ---- */
            if (p_run + 1.0 > sig2g) {
              input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &je_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   regime_indicator->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1,
                                     regime_indicator->size[0], &so_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)sig2g < 1) || ((int)sig2g > regime_indicator->size[0]))
              {
                rtDynamicBoundsError((int)sig2g, 1, regime_indicator->size[0],
                                     &to_emlrtBCI);
              }

              nz = (int)sig2g;
            }

            acj0 = nz - input_sizes_idx_1;
            tmp_size[1] = acj0;
            indexShapeCheck(regime_indicator->size[0], tmp_size);
            nz = F0_grid->size[0] * F0_grid->size[1];
            F0_grid->size[0] = acj0;
            b_input_sizes_idx_1 = out->threshold_grid.size[0];
            F0_grid->size[1] = out->threshold_grid.size[0];
            emxEnsureCapacity_real_T(F0_grid, nz);
            F0_grid_data = F0_grid->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              for (i = 0; i < acj0; i++) {
                F0_grid_data[i + F0_grid->size[0] * gi] = -o_logistic_gamma *
                  (regime_indicator_data[input_sizes_idx_1 + i] -
                   out->threshold_grid.data[gi]);
              }
            }

            c_exp(F0_grid);
            F0_grid_data = F0_grid->data;

            /*  (T-p_run-h) x griddy_ngrid, one column per candidate */
            nz = F1_grid->size[0] * F1_grid->size[1];
            F1_grid->size[0] = F0_grid->size[0];
            F1_grid->size[1] = F0_grid->size[1];
            emxEnsureCapacity_real_T(F1_grid, nz);
            F1_grid_data = F1_grid->data;
            acj0 = F0_grid->size[0] * F0_grid->size[1];
            for (gi = 0; gi < acj0; gi++) {
              F1_grid_data[gi] = F0_grid_data[gi] + 1.0;
            }

            if ((F0_grid->size[0] != F1_grid->size[0]) || (F0_grid->size[1] !=
                 F1_grid->size[1])) {
              g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
            }

            for (gi = 0; gi < acj0; gi++) {
              F0_grid_data[gi] /= F1_grid_data[gi];
            }

            nz = F1_grid->size[0] * F1_grid->size[1];
            F1_grid->size[0] = F0_grid->size[0];
            F1_grid->size[1] = F0_grid->size[1];
            emxEnsureCapacity_real_T(F1_grid, nz);
            F1_grid_data = F1_grid->data;
            for (gi = 0; gi < acj0; gi++) {
              F1_grid_data[gi] = 1.0 - F0_grid_data[gi];
            }

            if (o_ld > 0.0) {
              if (p_run + 1.0 > sig2g) {
                input_sizes_idx_1 = 0;
                nz = 0;
              } else {
                if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                  rtIntegerError(p_run + 1.0, &ie_emlrtDCI);
                }

                if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                     shock_series->size[0])) {
                  rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->
                                       size[0], &qo_emlrtBCI);
                }

                input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
                if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                  rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                       &ro_emlrtBCI);
                }

                nz = (int)sig2g;
              }

              if (k < 1) {
                b_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                b_input_sizes_idx_1 = k;
                if (i1 < 1) {
                  rtDynamicBoundsError(1, 1, i1, &oo_emlrtBCI);
                }

                if (k > i1) {
                  rtDynamicBoundsError(k, 1, i1, &po_emlrtBCI);
                }

                b_loop_ub = k;
              }

              result = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
              if ((result < 1) || (result > i2)) {
                rtDynamicBoundsError(result, 1, i2, &jo_emlrtBCI);
              }

              c_tmp_size[0] = 1;
              c_tmp_size[1] = b_loop_ub;
              for (gi = 0; gi < b_loop_ub; gi++) {
                h_tmp_data[gi] = prmtr_level_store_data[(result +
                  prmtr_level_store->size[0] * gi) - 1];
              }

              acj0 = nz - input_sizes_idx_1;
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = acj0;
              Bayes_irfs_upper->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    shock_series_data[(input_sizes_idx_1 + i) +
                    shock_series->size[0] * gi];
                }
              }

              c_tmp_data.data = &h_tmp_data[0];
              c_tmp_data.size = &c_tmp_size[0];
              c_tmp_data.allocatedSize = 2;
              c_tmp_data.numDimensions = 2;
              c_tmp_data.canFreeData = false;
              d_dynamic_size_checks(Bayes_irfs_upper, &c_tmp_data,
                                    b_input_sizes_idx_1, b_loop_ub);
              c_tmp_data.data = &h_tmp_data[0];
              c_tmp_data.size = &c_tmp_size[0];
              c_tmp_data.allocatedSize = 2;
              c_tmp_data.numDimensions = 2;
              c_tmp_data.canFreeData = false;
              g_mtimes(Bayes_irfs_upper, &c_tmp_data, y_shock0);
              y_shock0_data = y_shock0->data;
              if (p_run + 1.0 > sig2g) {
                b_loop_ub = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                  rtIntegerError(p_run + 1.0, &he_emlrtDCI);
                }

                if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                     shock_series->size[0])) {
                  rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->
                                       size[0], &mo_emlrtBCI);
                }

                b_loop_ub = (int)(p_run + 1.0) - 1;
                if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                  rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                       &no_emlrtBCI);
                }

                input_sizes_idx_1 = (int)sig2g;
              }

              if (k < 1) {
                f_input_sizes_idx_1 = 0;
              } else {
                f_input_sizes_idx_1 = k;
              }

              bb = (unsigned int)n_x + (unsigned int)k;
              if ((unsigned int)n_x + 1U > bb) {
                c_input_sizes_idx_1 = 0;
                nz = 0;
              } else {
                if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)
                      n_x + 1U) > i1)) {
                  rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                       &ko_emlrtBCI);
                }

                c_input_sizes_idx_1 = n_x;
                if (((int)bb < 1) || ((int)bb > i1)) {
                  rtDynamicBoundsError((int)bb, 1, i1, &lo_emlrtBCI);
                }

                nz = (int)bb;
              }

              acj0 = jfus->size[0] * jfus->size[1];
              jfus->size[0] = 1;
              b_input_sizes_idx_1 = nz - c_input_sizes_idx_1;
              jfus->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(jfus, acj0);
              jfus_data = jfus->data;
              for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
                jfus_data[gi] = prmtr_level_store_data[(result +
                  prmtr_level_store->size[0] * (c_input_sizes_idx_1 + gi)) - 1];
              }

              acj0 = input_sizes_idx_1 - b_loop_ub;
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = acj0;
              Bayes_irfs_upper->size[1] = f_input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    shock_series_data[(b_loop_ub + i) + shock_series->size[0] *
                    gi];
                }
              }

              d_dynamic_size_checks(Bayes_irfs_upper, jfus, f_input_sizes_idx_1,
                                    b_input_sizes_idx_1);
              g_mtimes(Bayes_irfs_upper, jfus, y_shock1);
              y_shock1_data = y_shock1->data;
            }
          } else {
            /*                     %% ---- random-walk MH: also build the single proposed-threshold design ---- */
            if (p_run + 1.0 > sig2g) {
              b_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                rtIntegerError(p_run + 1.0, &qe_emlrtDCI);
              }

              if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                   regime_indicator->size[0])) {
                rtDynamicBoundsError((int)(p_run + 1.0), 1,
                                     regime_indicator->size[0], &jp_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
              if (((int)sig2g < 1) || ((int)sig2g > regime_indicator->size[0]))
              {
                rtDynamicBoundsError((int)sig2g, 1, regime_indicator->size[0],
                                     &kp_emlrtBCI);
              }

              nz = (int)sig2g;
            }

            acj0 = nz - b_input_sizes_idx_1;
            tmp_size[1] = acj0;
            indexShapeCheck(regime_indicator->size[0], tmp_size);
            nz = F0_star->size[0];
            F0_star->size[0] = acj0;
            emxEnsureCapacity_real_T(F0_star, nz);
            F0_star_data = F0_star->data;
            for (gi = 0; gi < acj0; gi++) {
              F0_star_data[gi] = -o_logistic_gamma *
                (regime_indicator_data[b_input_sizes_idx_1 + gi] -
                 threshold_vec_star);
            }

            b_exp(F0_star);
            F0_star_data = F0_star->data;
            b_input_sizes_idx_1 = F0_star->size[0];
            nz = zs->size[0];
            zs->size[0] = F0_star->size[0];
            emxEnsureCapacity_real_T(zs, nz);
            zs_data = zs->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              zs_data[gi] = F0_star_data[gi] + 1.0;
            }

            if (F0_star->size[0] != zs->size[0]) {
              g_rtErrorWithMessageID(s_emlrtRTEI.fName, s_emlrtRTEI.lineNo);
            }

            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              F0_star_data[gi] /= zs_data[gi];
            }

            nz = zs->size[0];
            zs->size[0] = F0_star->size[0];
            emxEnsureCapacity_real_T(zs, nz);
            zs_data = zs->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              zs_data[gi] = 1.0 - F0_star_data[gi];
            }

            nz = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] * c_i)
              - 1].f1->size[0];
            empty_non_axis_sizes = ((F0_star->size[0] != nz) && ((F0_star->size
              [0] != 1) && (nz != 1)));
            if (empty_non_axis_sizes) {
              emlrtDimSizeImpxCheckR2021b(F0_star->size[0], nz, &qd_emlrtECI);
            }

            if (F0_star->size[0] == nz) {
              nz = b0_v_bh->size[0] * b0_v_bh->size[1];
              b0_v_bh->size[0] = F0_star->size[0];
              acj0 = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
                c_i) - 1].f1->size[1];
              b0_v_bh->size[1] = acj0;
              emxEnsureCapacity_real_T(b0_v_bh, nz);
              b0_v_bh_data = b0_v_bh->data;
              for (gi = 0; gi < acj0; gi++) {
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  b0_v_bh_data[i + b0_v_bh->size[0] * gi] = F0_star_data[i] *
                    x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
                                     c_i) - 1].f1->data[i + x_raw_base_data
                    [((int)(o_ld + 1.0) + x_raw_base->size[0] * c_i) - 1]
                    .f1->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_66(b0_v_bh, F0_star, x_raw_base, o_ld, c_i);
              b0_v_bh_data = b0_v_bh->data;
            }

            if (zs->size[0] == x_raw_base_data[((int)(o_ld + 1.0) +
                 x_raw_base->size[0] * c_i) - 1].f1->size[0]) {
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = F0_star->size[0];
              acj0 = x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
                c_i) - 1].f1->size[1];
              Bayes_irfs_upper->size[1] = acj0;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < acj0; gi++) {
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    zs_data[i] * x_raw_base_data[((int)(o_ld + 1.0) +
                    x_raw_base->size[0] * c_i) - 1].f1->data[i +
                    x_raw_base_data[((int)(o_ld + 1.0) + x_raw_base->size[0] *
                                     c_i) - 1].f1->size[0] * gi];
                }
              }
            } else {
              binary_expand_op_66(Bayes_irfs_upper, zs, x_raw_base, o_ld, c_i);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            }

            b_empty_non_axis_sizes = ((b0_v_bh->size[0] != 0) && (b0_v_bh->size
              [1] != 0));
            if (b_empty_non_axis_sizes) {
              acj0 = b0_v_bh->size[0];
            } else if ((Bayes_irfs_upper->size[0] != 0) &&
                       (Bayes_irfs_upper->size[1] != 0)) {
              acj0 = Bayes_irfs_upper->size[0];
            } else {
              acj0 = b0_v_bh->size[0];
              if (Bayes_irfs_upper->size[0] > b0_v_bh->size[0]) {
                acj0 = Bayes_irfs_upper->size[0];
              }
            }

            if ((b0_v_bh->size[0] != acj0) && ((b0_v_bh->size[0] != 0) &&
                 (b0_v_bh->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((Bayes_irfs_upper->size[0] != acj0) && ((Bayes_irfs_upper->size
                  [0] != 0) && (Bayes_irfs_upper->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (acj0 == 0);
            if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
              input_sizes_idx_1 = b0_v_bh->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((Bayes_irfs_upper->size[0] != 0) &&
                 (Bayes_irfs_upper->size[1] != 0))) {
              sizes_idx_1 = Bayes_irfs_upper->size[1];
            } else {
              sizes_idx_1 = 0;
            }

            nz = xt->size[0] * xt->size[1];
            xt->size[0] = acj0;
            xt->size[1] = input_sizes_idx_1 + sizes_idx_1;
            emxEnsureCapacity_real_T(xt, nz);
            xt_data = xt->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              for (i = 0; i < acj0; i++) {
                xt_data[i + xt->size[0] * gi] = b0_v_bh_data[i + acj0 * gi];
              }
            }

            for (gi = 0; gi < sizes_idx_1; gi++) {
              for (i = 0; i < acj0; i++) {
                xt_data[i + xt->size[0] * (gi + input_sizes_idx_1)] =
                  Bayes_irfs_upper_data[i + acj0 * gi];
              }
            }

            if (o_ld > 0.0) {
              j = 0.0;
              if (o_ld > o_scc_lags) {
                j = o_ld - o_scc_lags;
              }

              while (j <= o_ld - 1.0) {
                L_sc = (p_run + 1.0) + j;
                n_bh = sig2g + j;
                if (L_sc > n_bh) {
                  acj0 = 0;
                  nz = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &ke_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                    rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                         &vo_emlrtBCI);
                  }

                  acj0 = (int)L_sc - 1;
                  if (n_bh != (int)floor(n_bh)) {
                    rtIntegerError(n_bh, &le_emlrtDCI);
                  }

                  if (((int)n_bh < 1) || ((int)n_bh > (int)errors_rows)) {
                    rtDynamicBoundsError((int)n_bh, 1, (int)errors_rows,
                                         &wo_emlrtBCI);
                  }

                  nz = (int)n_bh;
                }

                input_sizes_idx_1 = (int)((double)N * j + (double)(c_i + 1));
                if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > loop_ub)) {
                  rtDynamicBoundsError(input_sizes_idx_1, 1, loop_ub,
                                       &uo_emlrtBCI);
                }

                c_input_sizes_idx_1 = nz - acj0;
                nz = betag->size[0];
                betag->size[0] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(betag, nz);
                betag_data = betag->data;
                for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
                  betag_data[gi] = errors_g_data[(acj0 + gi) + errors_g->size[0]
                    * (input_sizes_idx_1 - 1)];
                }

                b_empty_non_axis_sizes = ((xt->size[0] != 0) && (xt->size[1] !=
                  0));
                if (b_empty_non_axis_sizes) {
                  acj0 = xt->size[0];
                } else if (c_input_sizes_idx_1 != 0) {
                  acj0 = c_input_sizes_idx_1;
                } else {
                  acj0 = xt->size[0];
                  if (xt->size[0] < 0) {
                    acj0 = 0;
                  }
                }

                if ((xt->size[0] != acj0) && ((xt->size[0] != 0) && (xt->size[1]
                      != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((c_input_sizes_idx_1 != acj0) && (c_input_sizes_idx_1 != 0))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (acj0 == 0);
                if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
                  input_sizes_idx_1 = xt->size[1];
                } else {
                  input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (c_input_sizes_idx_1 != 0)) {
                  sizes_idx_1 = 1;
                } else {
                  sizes_idx_1 = 0;
                }

                nz = b_xt->size[0] * b_xt->size[1];
                b_xt->size[0] = acj0;
                b_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
                b_xt->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_xt, nz);
                fitted_grid_data = b_xt->data;
                for (gi = 0; gi < input_sizes_idx_1; gi++) {
                  for (i = 0; i < acj0; i++) {
                    fitted_grid_data[i + b_xt->size[0] * gi] = xt_data[i + acj0 *
                      gi];
                  }
                }

                for (gi = 0; gi < sizes_idx_1; gi++) {
                  for (i = 0; i < acj0; i++) {
                    fitted_grid_data[i + b_xt->size[0] * input_sizes_idx_1] =
                      betag_data[i];
                  }
                }

                nz = xt->size[0] * xt->size[1];
                xt->size[0] = b_xt->size[0];
                xt->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(xt, nz);
                xt_data = xt->data;
                nz = b_xt->size[0] * b_xt->size[1];
                for (gi = 0; gi < nz; gi++) {
                  xt_data[gi] = fitted_grid_data[gi];
                }

                j++;
              }
            }

            b_empty_non_axis_sizes = ((xt->size[0] != 0) && (xt->size[1] != 0));
            if (b_empty_non_axis_sizes) {
              input_sizes_idx_1 = xt->size[0];
            } else if ((f_loop_ub != 0) && (x_tail_regime_data[((int)(o_ld + 1.0)
              + x_tail_regime->size[0] * c_i) - 1].f1->size[1] != 0)) {
              input_sizes_idx_1 = f_loop_ub;
            } else {
              input_sizes_idx_1 = xt->size[0];
              if (f_loop_ub > xt->size[0]) {
                input_sizes_idx_1 = f_loop_ub;
              }
            }

            if ((xt->size[0] != input_sizes_idx_1) && ((xt->size[0] != 0) &&
                 (xt->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((f_loop_ub != input_sizes_idx_1) && ((f_loop_ub != 0) &&
                 (x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0]
                   * c_i) - 1].f1->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
              b_input_sizes_idx_1 = xt->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((f_loop_ub != 0) &&
                 (x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size[0]
                   * c_i) - 1].f1->size[1] != 0))) {
              acj0 = x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->
                size[0] * c_i) - 1].f1->size[1];
            } else {
              acj0 = 0;
            }

            nz = b_xt->size[0] * b_xt->size[1];
            b_xt->size[0] = input_sizes_idx_1;
            b_loop_ub = b_input_sizes_idx_1 + acj0;
            b_xt->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(b_xt, nz);
            fitted_grid_data = b_xt->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              for (i = 0; i < input_sizes_idx_1; i++) {
                fitted_grid_data[i + b_xt->size[0] * gi] = xt_data[i +
                  input_sizes_idx_1 * gi];
              }
            }

            for (gi = 0; gi < acj0; gi++) {
              for (i = 0; i < input_sizes_idx_1; i++) {
                fitted_grid_data[i + b_xt->size[0] * (gi + b_input_sizes_idx_1)]
                  = x_tail_regime_data[((int)(o_ld + 1.0) + x_tail_regime->size
                  [0] * c_i) - 1].f1->data[i + input_sizes_idx_1 * gi];
              }
            }

            nz = xt->size[0] * xt->size[1];
            xt->size[0] = b_xt->size[0];
            xt->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(xt, nz);
            xt_data = xt->data;
            nz = b_xt->size[0] * b_xt->size[1];
            for (gi = 0; gi < nz; gi++) {
              xt_data[gi] = fitted_grid_data[gi];
            }

            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &me_emlrtDCI);
            }

            empty_non_axis_sizes = (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld +
              1.0) - 1 > y_base->size[0] - 1));
            if (empty_non_axis_sizes) {
              rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, y_base->size[0] - 1,
                                   &xo_emlrtBCI);
            }

            acj0 = y_base->size[1] - 1;
            if (c_i > y_base->size[1] - 1) {
              rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &xo_emlrtBCI);
            }

            input_sizes_idx_1 = y_base_data[((int)(o_ld + 1.0) + y_base->size[0]
              * c_i) - 1].f1->size[0];
            nz = y_star->size[0];
            y_star->size[0] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(y_star, nz);
            y_star_data = y_star->data;
            if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
              rtIntegerError(o_ld + 1.0, &me_emlrtDCI);
            }

            if (c_i > y_base->size[1] - 1) {
              rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &xo_emlrtBCI);
            }

            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
                rtIntegerError(o_ld + 1.0, &ne_emlrtDCI);
              }

              if (c_i > acj0) {
                rtDynamicBoundsError(c_i, 0, acj0, &yo_emlrtBCI);
              }

              y_star_data[gi] = y_base_data[((int)(o_ld + 1.0) + y_base->size[0]
                * c_i) - 1].f1->data[gi];
            }

            if (o_ld > 0.0) {
              if (p_run + 1.0 > sig2g) {
                b_input_sizes_idx_1 = 0;
                nz = 0;
              } else {
                if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                  rtIntegerError(p_run + 1.0, &pe_emlrtDCI);
                }

                if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                     shock_series->size[0])) {
                  rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->
                                       size[0], &hp_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
                if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                  rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                       &ip_emlrtBCI);
                }

                nz = (int)sig2g;
              }

              if (k < 1) {
                b_loop_ub = 0;
              } else {
                b_loop_ub = k;
              }

              c_input_sizes_idx_1 = F0_star->size[0];
              acj0 = nz - b_input_sizes_idx_1;
              if ((F0_star->size[0] != acj0) && ((F0_star->size[0] != 1) &&
                   (acj0 != 1))) {
                emlrtDimSizeImpxCheckR2021b(F0_star->size[0], acj0, &rd_emlrtECI);
              }

              if (k < 1) {
                f_input_sizes_idx_1 = 0;
              } else {
                if (i1 < 1) {
                  rtDynamicBoundsError(1, 1, i1, &fp_emlrtBCI);
                }

                if (k > i1) {
                  rtDynamicBoundsError(k, 1, i1, &gp_emlrtBCI);
                }

                f_input_sizes_idx_1 = k;
              }

              b_N = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
              if ((b_N < 1) || (b_N > i2)) {
                rtDynamicBoundsError(b_N, 1, i2, &ap_emlrtBCI);
              }

              c_tmp_size[0] = 1;
              c_tmp_size[1] = f_input_sizes_idx_1;
              for (gi = 0; gi < f_input_sizes_idx_1; gi++) {
                h_tmp_data[gi] = prmtr_level_store_data[(b_N +
                  prmtr_level_store->size[0] * gi) - 1];
              }

              if (F0_star->size[0] == acj0) {
                nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
                Bayes_irfs_upper->size[0] = F0_star->size[0];
                Bayes_irfs_upper->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
                Bayes_irfs_upper_data = Bayes_irfs_upper->data;
                for (gi = 0; gi < b_loop_ub; gi++) {
                  for (i = 0; i < c_input_sizes_idx_1; i++) {
                    Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                      F0_star_data[i] * shock_series_data[(b_input_sizes_idx_1 +
                      i) + shock_series->size[0] * gi];
                  }
                }
              } else {
                binary_expand_op_63(Bayes_irfs_upper, F0_star, shock_series,
                                    b_input_sizes_idx_1, nz, b_loop_ub - 1);
                Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              }

              c_tmp_data.data = &h_tmp_data[0];
              c_tmp_data.size = &c_tmp_size[0];
              c_tmp_data.allocatedSize = 2;
              c_tmp_data.numDimensions = 2;
              c_tmp_data.canFreeData = false;
              d_dynamic_size_checks(Bayes_irfs_upper, &c_tmp_data,
                                    Bayes_irfs_upper->size[1],
                                    f_input_sizes_idx_1);
              nz = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = Bayes_irfs_upper->size[0];
              x_other_lags->size[1] = Bayes_irfs_upper->size[1];
              emxEnsureCapacity_real_T(x_other_lags, nz);
              x_other_lags_data = x_other_lags->data;
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1] - 1;
              for (gi = 0; gi <= nz; gi++) {
                x_other_lags_data[gi] = Bayes_irfs_upper_data[gi];
              }

              c_tmp_data.data = &h_tmp_data[0];
              c_tmp_data.size = &c_tmp_size[0];
              c_tmp_data.allocatedSize = 2;
              c_tmp_data.numDimensions = 2;
              c_tmp_data.canFreeData = false;
              g_mtimes(x_other_lags, &c_tmp_data, y_star);
              if ((input_sizes_idx_1 != y_star->size[0]) && ((input_sizes_idx_1
                    != 1) && (y_star->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(input_sizes_idx_1, y_star->size[0],
                  &sd_emlrtECI);
              }

              if (input_sizes_idx_1 == y_star->size[0]) {
                nz = y_star->size[0];
                y_star->size[0] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(y_star, nz);
                y_star_data = y_star->data;
                for (gi = 0; gi < input_sizes_idx_1; gi++) {
                  y_star_data[gi] = y_base_data[((int)(o_ld + 1.0) +
                    y_base->size[0] * c_i) - 1].f1->data[gi] - y_star_data[gi];
                }
              } else {
                binary_expand_op_61(y_star, y_base, o_ld, c_i);
                y_star_data = y_star->data;
              }

              if (p_run + 1.0 > sig2g) {
                f_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (p_run + 1.0 != (int)floor(p_run + 1.0)) {
                  rtIntegerError(p_run + 1.0, &oe_emlrtDCI);
                }

                if (((int)(p_run + 1.0) < 1) || ((int)(p_run + 1.0) >
                     shock_series->size[0])) {
                  rtDynamicBoundsError((int)(p_run + 1.0), 1, shock_series->
                                       size[0], &dp_emlrtBCI);
                }

                f_input_sizes_idx_1 = (int)(p_run + 1.0) - 1;
                if (((int)sig2g < 1) || ((int)sig2g > shock_series->size[0])) {
                  rtDynamicBoundsError((int)sig2g, 1, shock_series->size[0],
                                       &ep_emlrtBCI);
                }

                input_sizes_idx_1 = (int)sig2g;
              }

              if (k < 1) {
                result = 0;
              } else {
                result = k;
              }

              sizes_idx_1 = zs->size[0];
              b_input_sizes_idx_1 = input_sizes_idx_1 - f_input_sizes_idx_1;
              if ((zs->size[0] != b_input_sizes_idx_1) && ((zs->size[0] != 1) &&
                   (b_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(zs->size[0], b_input_sizes_idx_1,
                  &td_emlrtECI);
              }

              bb = (unsigned int)n_x + (unsigned int)k;
              if ((unsigned int)n_x + 1U > bb) {
                b_loop_ub = 0;
                nz = 0;
              } else {
                if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)
                      n_x + 1U) > i1)) {
                  rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                       &bp_emlrtBCI);
                }

                b_loop_ub = n_x;
                if (((int)bb < 1) || ((int)bb > i1)) {
                  rtDynamicBoundsError((int)bb, 1, i1, &cp_emlrtBCI);
                }

                nz = (int)bb;
              }

              acj0 = jfus->size[0] * jfus->size[1];
              jfus->size[0] = 1;
              c_input_sizes_idx_1 = nz - b_loop_ub;
              jfus->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(jfus, acj0);
              jfus_data = jfus->data;
              for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
                jfus_data[gi] = prmtr_level_store_data[(b_N +
                  prmtr_level_store->size[0] * (b_loop_ub + gi)) - 1];
              }

              if (zs->size[0] == b_input_sizes_idx_1) {
                nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
                Bayes_irfs_upper->size[0] = zs->size[0];
                Bayes_irfs_upper->size[1] = result;
                emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
                Bayes_irfs_upper_data = Bayes_irfs_upper->data;
                for (gi = 0; gi < result; gi++) {
                  for (i = 0; i < sizes_idx_1; i++) {
                    Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                      zs_data[i] * shock_series_data[(f_input_sizes_idx_1 + i) +
                      shock_series->size[0] * gi];
                  }
                }
              } else {
                binary_expand_op_63(Bayes_irfs_upper, zs, shock_series,
                                    f_input_sizes_idx_1, input_sizes_idx_1,
                                    result - 1);
              }

              d_dynamic_size_checks(Bayes_irfs_upper, jfus,
                                    Bayes_irfs_upper->size[1],
                                    c_input_sizes_idx_1);
              g_mtimes(Bayes_irfs_upper, jfus, F0_star);
              F0_star_data = F0_star->data;
              nz = y_star->size[0];
              if ((y_star->size[0] != F0_star->size[0]) && ((y_star->size[0] !=
                    1) && (F0_star->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(y_star->size[0], F0_star->size[0],
                  &ud_emlrtECI);
              }

              if (y_star->size[0] == F0_star->size[0]) {
                for (gi = 0; gi < nz; gi++) {
                  y_star_data[gi] -= F0_star_data[gi];
                }
              } else {
                b_minus(y_star, F0_star);
                y_star_data = y_star->data;
              }
            }
          }
        }

        /*  reset for prior-parameter indexing, matching the original's reset before "PRIOR PARAMETERS" */
        /*             %% ---- Prior parameters: precomputed base + runtime smoothing overlay ---- */
        if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
          rtIntegerError(o_ld + 1.0, &dd_emlrtDCI);
        }

        empty_non_axis_sizes = (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0)
          - 1 > b0_m_base->size[0] - 1));
        if (empty_non_axis_sizes) {
          rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, b0_m_base->size[0] - 1,
                               &bi_emlrtBCI);
        }

        acj0 = b0_m_base->size[1] - 1;
        if (c_i > b0_m_base->size[1] - 1) {
          rtDynamicBoundsError(c_i, 0, b0_m_base->size[1] - 1, &bi_emlrtBCI);
        }

        sizes_idx_1 = b0_m_base_data[((int)(o_ld + 1.0) + b0_m_base->size[0] *
          c_i) - 1].f1->size[0];
        nz = F1->size[0];
        F1->size[0] = sizes_idx_1;
        emxEnsureCapacity_real_T(F1, nz);
        F1_data = F1->data;
        if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
          rtIntegerError(o_ld + 1.0, &dd_emlrtDCI);
        }

        if (c_i > b0_m_base->size[1] - 1) {
          rtDynamicBoundsError(c_i, 0, b0_m_base->size[1] - 1, &bi_emlrtBCI);
        }

        for (gi = 0; gi < sizes_idx_1; gi++) {
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &ed_emlrtDCI);
          }

          if (c_i > acj0) {
            rtDynamicBoundsError(c_i, 0, acj0, &ci_emlrtBCI);
          }

          F1_data[gi] = b0_m_base_data[((int)(o_ld + 1.0) + b0_m_base->size[0] *
            c_i) - 1].f1->data[gi];
        }

        if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
          rtIntegerError(o_ld + 1.0, &fd_emlrtDCI);
        }

        if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
             b0_v_base->size[0] - 1)) {
          rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, b0_v_base->size[0] - 1,
                               &di_emlrtBCI);
        }

        if (c_i > b0_v_base->size[1] - 1) {
          rtDynamicBoundsError(c_i, 0, b0_v_base->size[1] - 1, &ei_emlrtBCI);
        }

        f_input_sizes_idx_1 = b0_v_base_data[((int)(o_ld + 1.0) +
          b0_v_base->size[0] * c_i) - 1].f1->size[0];
        nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
        Bayes_irfs_upper->size[0] = f_input_sizes_idx_1;
        result = b0_v_base_data[((int)(o_ld + 1.0) + b0_v_base->size[0] * c_i) -
          1].f1->size[1];
        Bayes_irfs_upper->size[1] = result;
        emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
        Bayes_irfs_upper_data = Bayes_irfs_upper->data;
        nz = f_input_sizes_idx_1 * result;
        for (gi = 0; gi < nz; gi++) {
          Bayes_irfs_upper_data[gi] = b0_v_base_data[((int)(o_ld + 1.0) +
            b0_v_base->size[0] * c_i) - 1].f1->data[gi];
        }

        if ((o_ld < o_peak) && (o_ld > 0.0)) {
          if (k < 1) {
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (f_input_sizes_idx_1 < 1) {
              rtDynamicBoundsError(1, 1, f_input_sizes_idx_1, &mn_emlrtBCI);
            }

            if (k > f_input_sizes_idx_1) {
              rtDynamicBoundsError(k, 1, f_input_sizes_idx_1, &nn_emlrtBCI);
            }

            acj0 = k;
            if (result < 1) {
              rtDynamicBoundsError(1, 1, result, &on_emlrtBCI);
            }

            if (k > result) {
              rtDynamicBoundsError(k, 1, result, &pn_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          L_sc = o_lambda_smooth / ((o_base + o_peak) - o_ld);
          c_input_sizes_idx_1 = sige2->size[0] * sige2->size[1];
          if (c_i + 1 > c_input_sizes_idx_1) {
            rtDynamicBoundsError(c_i + 1, 1, c_input_sizes_idx_1, &fi_emlrtBCI);
          }

          L_sc = sige2_data[c_i] * (L_sc * L_sc);
          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          tmp_size[0] = acj0;
          tmp_size[1] = input_sizes_idx_1;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &dc_emlrtECI);
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                x_other_lags_data[i + acj0 * gi];
            }
          }

          bb = (unsigned int)n_x + (unsigned int)k;
          if ((unsigned int)n_x + 1U > bb) {
            b_input_sizes_idx_1 = 0;
            acj0 = 0;
            b_loop_ub = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > f_input_sizes_idx_1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1,
                                   f_input_sizes_idx_1, &in_emlrtBCI);
            }

            b_input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > f_input_sizes_idx_1)) {
              rtDynamicBoundsError((int)bb, 1, f_input_sizes_idx_1, &jn_emlrtBCI);
            }

            acj0 = (int)bb;
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > result)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, result,
                                   &kn_emlrtBCI);
            }

            b_loop_ub = n_x;
            if (((int)bb < 1) || ((int)bb > result)) {
              rtDynamicBoundsError((int)bb, 1, result, &ln_emlrtBCI);
            }
          }

          if (c_i + 1 > c_input_sizes_idx_1) {
            rtDynamicBoundsError(c_i + 1, 1, c_input_sizes_idx_1, &gi_emlrtBCI);
          }

          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          nz = acj0 - b_input_sizes_idx_1;
          tmp_size[0] = nz;
          tmp_size[1] = nz;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &ec_emlrtECI);
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < nz; i++) {
              Bayes_irfs_upper_data[(b_input_sizes_idx_1 + i) +
                Bayes_irfs_upper->size[0] * (b_loop_ub + gi)] =
                x_other_lags_data[i + nz * gi];
            }
          }

          if (k < 1) {
            nz = 0;
          } else {
            if (i1 < 1) {
              rtDynamicBoundsError(1, 1, i1, &gn_emlrtBCI);
            }

            if (k > i1) {
              rtDynamicBoundsError(k, 1, i1, &hn_emlrtBCI);
            }

            nz = k;
          }

          b_loop_ub = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
          if ((b_loop_ub < 1) || (b_loop_ub > i2)) {
            rtDynamicBoundsError(b_loop_ub, 1, i2, &hi_emlrtBCI);
          }

          c_tmp_size[0] = 1;
          c_tmp_size[1] = nz;
          for (gi = 0; gi < nz; gi++) {
            h_tmp_data[gi] = prmtr_level_store_data[(b_loop_ub +
              prmtr_level_store->size[0] * gi) - 1];
          }

          if (k < 1) {
            input_sizes_idx_1 = 0;
          } else {
            if (sizes_idx_1 < 1) {
              rtDynamicBoundsError(1, 1, sizes_idx_1, &en_emlrtBCI);
            }

            if (k > sizes_idx_1) {
              rtDynamicBoundsError(k, 1, sizes_idx_1, &fn_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          L_sc = rt_powd_snf(o_gamma_lr, o_peak - o_ld);
          acj0 = c_tmp_size[1];
          nz = zs->size[0];
          zs->size[0] = c_tmp_size[1];
          emxEnsureCapacity_real_T(zs, nz);
          zs_data = zs->data;
          for (gi = 0; gi < acj0; gi++) {
            zs_data[gi] = (1.0 - L_sc) * h_tmp_data[gi];
          }

          if (input_sizes_idx_1 != c_tmp_size[1]) {
            rtSizeEq1DError(input_sizes_idx_1, c_tmp_size[1], &fc_emlrtECI);
          }

          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            F1_data[gi] = zs_data[gi];
          }

          if ((unsigned int)n_x + 1U > bb) {
            input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > i1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                   &cn_emlrtBCI);
            }

            input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > i1)) {
              rtDynamicBoundsError((int)bb, 1, i1, &dn_emlrtBCI);
            }

            nz = (int)bb;
          }

          acj0 = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          b_input_sizes_idx_1 = nz - input_sizes_idx_1;
          jfus->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(jfus, acj0);
          jfus_data = jfus->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            jfus_data[gi] = prmtr_level_store_data[(b_loop_ub +
              prmtr_level_store->size[0] * (input_sizes_idx_1 + gi)) - 1];
          }

          if ((unsigned int)n_x + 1U > bb) {
            input_sizes_idx_1 = 0;
            acj0 = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > sizes_idx_1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, sizes_idx_1,
                                   &an_emlrtBCI);
            }

            input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > sizes_idx_1)) {
              rtDynamicBoundsError((int)bb, 1, sizes_idx_1, &bn_emlrtBCI);
            }

            acj0 = (int)bb;
          }

          nz = F0_star->size[0];
          F0_star->size[0] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(F0_star, nz);
          F0_star_data = F0_star->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            F0_star_data[gi] = (1.0 - L_sc) * jfus_data[gi];
          }

          nz = acj0 - input_sizes_idx_1;
          if (nz != b_input_sizes_idx_1) {
            rtSizeEq1DError(nz, b_input_sizes_idx_1, &gc_emlrtECI);
          }

          for (gi = 0; gi < nz; gi++) {
            F1_data[input_sizes_idx_1 + gi] = F0_star_data[gi];
          }
        }

        if ((o_ld >= o_peak) && (o_ld > 0.0)) {
          if (k < 1) {
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (f_input_sizes_idx_1 < 1) {
              rtDynamicBoundsError(1, 1, f_input_sizes_idx_1, &vm_emlrtBCI);
            }

            if (k > f_input_sizes_idx_1) {
              rtDynamicBoundsError(k, 1, f_input_sizes_idx_1, &wm_emlrtBCI);
            }

            acj0 = k;
            if (result < 1) {
              rtDynamicBoundsError(1, 1, result, &xm_emlrtBCI);
            }

            if (k > result) {
              rtDynamicBoundsError(k, 1, result, &ym_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          L_sc = o_lambda_smooth / ((o_base + o_ld) - o_peak);
          b_loop_ub = sige2->size[0] * sige2->size[1];
          if (c_i + 1 > b_loop_ub) {
            rtDynamicBoundsError(c_i + 1, 1, b_loop_ub, &ii_emlrtBCI);
          }

          L_sc = sige2_data[c_i] * (L_sc * L_sc);
          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          tmp_size[0] = acj0;
          tmp_size[1] = input_sizes_idx_1;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &hc_emlrtECI);
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            for (i = 0; i < acj0; i++) {
              Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                x_other_lags_data[i + acj0 * gi];
            }
          }

          bb = (unsigned int)n_x + (unsigned int)k;
          if ((unsigned int)n_x + 1U > bb) {
            b_input_sizes_idx_1 = 0;
            acj0 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > f_input_sizes_idx_1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1,
                                   f_input_sizes_idx_1, &rm_emlrtBCI);
            }

            b_input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > f_input_sizes_idx_1)) {
              rtDynamicBoundsError((int)bb, 1, f_input_sizes_idx_1, &sm_emlrtBCI);
            }

            acj0 = (int)bb;
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > result)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, result,
                                   &tm_emlrtBCI);
            }

            input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > result)) {
              rtDynamicBoundsError((int)bb, 1, result, &um_emlrtBCI);
            }
          }

          if (c_i + 1 > b_loop_ub) {
            rtDynamicBoundsError(c_i + 1, 1, b_loop_ub, &ji_emlrtBCI);
          }

          eye(k, x_other_lags);
          x_other_lags_data = x_other_lags->data;
          nz = x_other_lags->size[0] * x_other_lags->size[1];
          for (gi = 0; gi < nz; gi++) {
            x_other_lags_data[gi] *= L_sc;
          }

          nz = acj0 - b_input_sizes_idx_1;
          tmp_size[0] = nz;
          tmp_size[1] = nz;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &x_other_lags->size[0], 2,
                               &ic_emlrtECI);
          for (gi = 0; gi < nz; gi++) {
            for (i = 0; i < nz; i++) {
              Bayes_irfs_upper_data[(b_input_sizes_idx_1 + i) +
                Bayes_irfs_upper->size[0] * (input_sizes_idx_1 + gi)] =
                x_other_lags_data[i + nz * gi];
            }
          }

          if (k < 1) {
            nz = 0;
          } else {
            if (i1 < 1) {
              rtDynamicBoundsError(1, 1, i1, &pm_emlrtBCI);
            }

            if (k > i1) {
              rtDynamicBoundsError(k, 1, i1, &qm_emlrtBCI);
            }

            nz = k;
          }

          b_loop_ub = (int)((double)N * (o_ld - 1.0) + (double)(c_i + 1));
          if ((b_loop_ub < 1) || (b_loop_ub > i2)) {
            rtDynamicBoundsError(b_loop_ub, 1, i2, &ki_emlrtBCI);
          }

          c_tmp_size[0] = 1;
          c_tmp_size[1] = nz;
          for (gi = 0; gi < nz; gi++) {
            h_tmp_data[gi] = prmtr_level_store_data[(b_loop_ub +
              prmtr_level_store->size[0] * gi) - 1];
          }

          if (k < 1) {
            input_sizes_idx_1 = 0;
          } else {
            if (sizes_idx_1 < 1) {
              rtDynamicBoundsError(1, 1, sizes_idx_1, &nm_emlrtBCI);
            }

            if (k > sizes_idx_1) {
              rtDynamicBoundsError(k, 1, sizes_idx_1, &om_emlrtBCI);
            }

            input_sizes_idx_1 = k;
          }

          L_sc = rt_powd_snf(o_gamma_lr, o_ld - o_peak);
          acj0 = c_tmp_size[1];
          nz = zs->size[0];
          zs->size[0] = c_tmp_size[1];
          emxEnsureCapacity_real_T(zs, nz);
          zs_data = zs->data;
          for (gi = 0; gi < acj0; gi++) {
            zs_data[gi] = (L_sc - 1.0) * h_tmp_data[gi];
          }

          if (input_sizes_idx_1 != c_tmp_size[1]) {
            rtSizeEq1DError(input_sizes_idx_1, c_tmp_size[1], &jc_emlrtECI);
          }

          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            F1_data[gi] = zs_data[gi];
          }

          if ((unsigned int)n_x + 1U > bb) {
            input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > i1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                   &lm_emlrtBCI);
            }

            input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > i1)) {
              rtDynamicBoundsError((int)bb, 1, i1, &mm_emlrtBCI);
            }

            nz = (int)bb;
          }

          acj0 = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          b_input_sizes_idx_1 = nz - input_sizes_idx_1;
          jfus->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(jfus, acj0);
          jfus_data = jfus->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            jfus_data[gi] = prmtr_level_store_data[(b_loop_ub +
              prmtr_level_store->size[0] * (input_sizes_idx_1 + gi)) - 1];
          }

          if ((unsigned int)n_x + 1U > bb) {
            input_sizes_idx_1 = 0;
            acj0 = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > sizes_idx_1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, sizes_idx_1,
                                   &jm_emlrtBCI);
            }

            input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > sizes_idx_1)) {
              rtDynamicBoundsError((int)bb, 1, sizes_idx_1, &km_emlrtBCI);
            }

            acj0 = (int)bb;
          }

          nz = F0_star->size[0];
          F0_star->size[0] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(F0_star, nz);
          F0_star_data = F0_star->data;
          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            F0_star_data[gi] = (L_sc - 1.0) * jfus_data[gi];
          }

          nz = acj0 - input_sizes_idx_1;
          if (nz != b_input_sizes_idx_1) {
            rtSizeEq1DError(nz, b_input_sizes_idx_1, &kc_emlrtECI);
          }

          for (gi = 0; gi < nz; gi++) {
            F1_data[input_sizes_idx_1 + gi] = F0_star_data[gi];
          }
        }

        nz = sige2->size[0] * sige2->size[1];
        if (c_i + 1 > nz) {
          rtDynamicBoundsError(c_i + 1, 1, nz, &li_emlrtBCI);
        }

        n_bh = 52.0 * sige2_data[c_i];
        if (g == 1.0) {
          L_sc = (((double)(c_i + 1) - 1.0) * (o_h_max + 1.0) + o_ld) + 1.0;
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &gd_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > prmtr_point_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, prmtr_point_store->size[0],
                                 &mi_emlrtBCI);
          }

          input_sizes_idx_1 = prmtr_point_store->size[1];
          nz = betagl->size[0] * betagl->size[1];
          betagl->size[0] = prmtr_point_store->size[1];
          betagl->size[1] = 1;
          emxEnsureCapacity_real_T(betagl, nz);
          zs_data = betagl->data;
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            zs_data[gi] = prmtr_point_store_data[((int)L_sc +
              prmtr_point_store->size[0] * gi) - 1];
          }

          if (o_ld > 0.0) {
            L_sc = fmin(o_ld, o_scc_lags);
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &hd_emlrtDCI);
            }

            if (betagl->size[0] != 0) {
              acj0 = betagl->size[0];
            } else {
              acj0 = 0;
            }

            if ((int)L_sc != 0) {
              b_input_sizes_idx_1 = (int)L_sc;
            } else {
              b_input_sizes_idx_1 = 0;
            }

            input_sizes_idx_1 = acj0 + b_input_sizes_idx_1;
            nz = b_betagl->size[0] * b_betagl->size[1];
            b_betagl->size[0] = input_sizes_idx_1;
            b_betagl->size[1] = 1;
            emxEnsureCapacity_real_T(b_betagl, nz);
            fitted_grid_data = b_betagl->data;
            for (gi = 0; gi < acj0; gi++) {
              fitted_grid_data[gi] = zs_data[gi];
            }

            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              fitted_grid_data[gi + acj0] = 0.0;
            }

            nz = betagl->size[0] * betagl->size[1];
            betagl->size[0] = input_sizes_idx_1;
            betagl->size[1] = 1;
            emxEnsureCapacity_real_T(betagl, nz);
            zs_data = betagl->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              zs_data[gi] = fitted_grid_data[gi];
            }
          }

          if ((o_leads == 1.0) && (o_ld > 0.0)) {
            L_sc = (double)k * fmin(o_ld, o_p);
            if (!(L_sc >= 0.0)) {
              rtNonNegativeError(L_sc, &id_emlrtDCI);
            }

            nz = (int)floor(L_sc);
            if (L_sc != nz) {
              rtIntegerError(L_sc, &jd_emlrtDCI);
            }

            input_sizes_idx_1 = (int)L_sc;
            if (input_sizes_idx_1 != nz) {
              rtIntegerError(L_sc, &jd_emlrtDCI);
            }

            if (betagl->size[0] != 0) {
              acj0 = betagl->size[0];
            } else {
              acj0 = 0;
            }

            if (!(L_sc != 0.0)) {
              input_sizes_idx_1 = 0;
            }

            c_input_sizes_idx_1 = acj0 + input_sizes_idx_1;
            nz = b_betagl->size[0] * b_betagl->size[1];
            b_betagl->size[0] = c_input_sizes_idx_1;
            b_betagl->size[1] = 1;
            emxEnsureCapacity_real_T(b_betagl, nz);
            fitted_grid_data = b_betagl->data;
            for (gi = 0; gi < acj0; gi++) {
              fitted_grid_data[gi] = zs_data[gi];
            }

            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              fitted_grid_data[gi + acj0] = 0.0;
            }

            nz = betagl->size[0] * betagl->size[1];
            betagl->size[0] = c_input_sizes_idx_1;
            betagl->size[1] = 1;
            emxEnsureCapacity_real_T(betagl, nz);
            zs_data = betagl->data;
            for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
              zs_data[gi] = fitted_grid_data[gi];
            }
          }

          if (c_i + 1 > c_loop_ub) {
            rtDynamicBoundsError(c_i + 1, 1, c_loop_ub, &ni_emlrtBCI);
          }

          if (has_dummies_data[c_i]) {
            if (c_i + 1 > dummy_eq_size[0]) {
              rtDynamicBoundsError(c_i + 1, 1, dummy_eq_size[0], &oi_emlrtBCI);
            }

            nz = dummy_eq_size[1];
            tmp_size[1] = dummy_eq_size[1];
            for (gi = 0; gi < nz; gi++) {
              d_dummy_eq_data[gi] = dummy_eq_data[c_i + dummy_eq_size[0] * gi];
            }

            acj0 = intnnz(d_dummy_eq_data, tmp_size);
            if (betagl->size[0] != 0) {
              b_input_sizes_idx_1 = betagl->size[0];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (acj0 == 0) {
              acj0 = 0;
            }

            input_sizes_idx_1 = b_input_sizes_idx_1 + acj0;
            nz = b_betagl->size[0] * b_betagl->size[1];
            b_betagl->size[0] = input_sizes_idx_1;
            b_betagl->size[1] = 1;
            emxEnsureCapacity_real_T(b_betagl, nz);
            fitted_grid_data = b_betagl->data;
            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              fitted_grid_data[gi] = zs_data[gi];
            }

            for (gi = 0; gi < acj0; gi++) {
              fitted_grid_data[gi + b_input_sizes_idx_1] = 0.0;
            }

            nz = betagl->size[0] * betagl->size[1];
            betagl->size[0] = input_sizes_idx_1;
            betagl->size[1] = 1;
            emxEnsureCapacity_real_T(betagl, nz);
            zs_data = betagl->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              zs_data[gi] = fitted_grid_data[gi];
            }
          }
        } else {
          if (n_xnd < 1) {
            n_xnd = 0;
          } else {
            if (i1 < 1) {
              rtDynamicBoundsError(1, 1, i1, &hm_emlrtBCI);
            }

            if (n_xnd > i1) {
              rtDynamicBoundsError(n_xnd, 1, i1, &im_emlrtBCI);
            }
          }

          if (((int)hi_idx < 1) || ((int)hi_idx > i2)) {
            rtDynamicBoundsError((int)hi_idx, 1, i2, &yl_emlrtBCI);
          }

          nz = betagl->size[0] * betagl->size[1];
          betagl->size[0] = n_xnd;
          betagl->size[1] = 1;
          emxEnsureCapacity_real_T(betagl, nz);
          zs_data = betagl->data;
          for (gi = 0; gi < n_xnd; gi++) {
            zs_data[gi] = prmtr_lag_store_data[((int)hi_idx +
              prmtr_lag_store->size[0] * gi) - 1];
          }

          if ((o_leads == 1.0) && (o_ld > 0.0)) {
            L_sc = (double)k * fmin(o_p, o_ld);
            if (L_sc < 1.0) {
              input_sizes_idx_1 = 0;
            } else {
              if (leads_lag_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, leads_lag_store->size[1],
                                     &fm_emlrtBCI);
              }

              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &xd_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
                rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                     &gm_emlrtBCI);
              }

              input_sizes_idx_1 = (int)L_sc;
            }

            L_sc = ac_width * (double)k + (double)(c_i + 1);
            if (L_sc != (int)L_sc) {
              rtIntegerError(L_sc, &wd_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                   &am_emlrtBCI);
            }

            nz = betag->size[0];
            betag->size[0] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(betag, nz);
            betag_data = betag->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              betag_data[gi] = leads_lag_store_data[((int)L_sc +
                leads_lag_store->size[0] * gi) - 1];
            }

            if (betagl->size[0] != 0) {
              acj0 = betagl->size[0];
            } else {
              acj0 = 0;
            }

            if (betag->size[0] != 0) {
              b_input_sizes_idx_1 = betag->size[0];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            input_sizes_idx_1 = acj0 + b_input_sizes_idx_1;
            nz = b_betagl->size[0] * b_betagl->size[1];
            b_betagl->size[0] = input_sizes_idx_1;
            b_betagl->size[1] = 1;
            emxEnsureCapacity_real_T(b_betagl, nz);
            fitted_grid_data = b_betagl->data;
            for (gi = 0; gi < acj0; gi++) {
              fitted_grid_data[gi] = zs_data[gi];
            }

            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              fitted_grid_data[gi + acj0] = betag_data[gi];
            }

            nz = betagl->size[0] * betagl->size[1];
            betagl->size[0] = input_sizes_idx_1;
            betagl->size[1] = 1;
            emxEnsureCapacity_real_T(betagl, nz);
            zs_data = betagl->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              zs_data[gi] = fitted_grid_data[gi];
            }
          }

          if (c_i + 1 > c_loop_ub) {
            rtDynamicBoundsError(c_i + 1, 1, c_loop_ub, &bm_emlrtBCI);
          }

          if (has_dummies_data[c_i]) {
            double i_tmp_data[14];
            if (c_i + 1 > dummy_eq_size[0]) {
              rtDynamicBoundsError(c_i + 1, 1, dummy_eq_size[0], &cm_emlrtBCI);
            }

            nz = dummy_eq_size[1];
            b_input_sizes_idx_1 = 0;
            acj0 = 0;
            for (gi = 0; gi < nz; gi++) {
              empty_non_axis_sizes = dummy_eq_data[c_i + dummy_eq_size[0] * gi];
              if (empty_non_axis_sizes) {
                b_input_sizes_idx_1++;
                j_tmp_data[acj0] = (signed char)gi;
                acj0++;
              }
            }

            if (c_i + 1 > N) {
              rtDynamicBoundsError(c_i + 1, 1, N, &dm_emlrtBCI);
            }

            for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
              d_input_sizes_idx_1 = j_tmp_data[gi];
              if ((d_input_sizes_idx_1 < 0) || (d_input_sizes_idx_1 >
                   dummies_lag_store->size[1] - 1)) {
                rtDynamicBoundsError(d_input_sizes_idx_1, 0,
                                     dummies_lag_store->size[1] - 1,
                                     &em_emlrtBCI);
              }

              i_tmp_data[gi] = dummies_lag_store_data[(((int)(o_ld + 1.0) +
                dummies_lag_store->size[0] * d_input_sizes_idx_1) +
                dummies_lag_store->size[0] * dummies_lag_store->size[1] * c_i) -
                1];
            }

            nz = 1;
            if (b_input_sizes_idx_1 > 1) {
              nz = b_input_sizes_idx_1;
            }

            if (b_input_sizes_idx_1 >= nz) {
              nz = b_input_sizes_idx_1;
            }

            if (b_input_sizes_idx_1 > nz) {
              r_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
            }

            if (b_input_sizes_idx_1 != 0) {
              d_input_sizes_idx_1 = (signed char)b_input_sizes_idx_1;
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (betagl->size[0] != 0) {
              acj0 = betagl->size[0];
            } else {
              acj0 = 0;
            }

            input_sizes_idx_1 = acj0 + d_input_sizes_idx_1;
            nz = b_betagl->size[0] * b_betagl->size[1];
            b_betagl->size[0] = input_sizes_idx_1;
            b_betagl->size[1] = 1;
            emxEnsureCapacity_real_T(b_betagl, nz);
            fitted_grid_data = b_betagl->data;
            for (gi = 0; gi < acj0; gi++) {
              fitted_grid_data[gi] = zs_data[gi];
            }

            nz = d_input_sizes_idx_1;
            for (gi = 0; gi < nz; gi++) {
              fitted_grid_data[gi + acj0] = i_tmp_data[gi];
            }

            nz = betagl->size[0] * betagl->size[1];
            betagl->size[0] = input_sizes_idx_1;
            betagl->size[1] = 1;
            emxEnsureCapacity_real_T(betagl, nz);
            zs_data = betagl->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              zs_data[gi] = fitted_grid_data[gi];
            }
          }
        }

        if (expl_temp.sign_restrictions.size[0] == 0) {
          tmp_size[0] = 0;
          tmp_size[1] = 0;
        } else {
          tmp_size[0] = 1;
          tmp_size[1] = 1;
          if (c_i + 1 > expl_temp.sign_restrictions.size[0]) {
            rtDynamicBoundsError(c_i + 1, 1, expl_temp.sign_restrictions.size[0],
                                 &xl_emlrtBCI);
          }

          L_sc = expl_temp.sign_restrictions.data[c_i];
        }

        /* [] keeps GEN_BETA's legacy hard-coded NZ restrictions */
        /* =================START SAMPLING================ */
        if (collapsed && (g > 1.0)) {
          /* collapsed threshold step: coefficients first, given the new */
          /* threshold and the residual variance the threshold step used, */
          /* then the residual variance given them (see header note) */
          if (((int)hi_idx < 1) || ((int)hi_idx > loop_ub)) {
            rtDynamicBoundsError((int)hi_idx, 1, loop_ub, &pi_emlrtBCI);
          }

          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &kd_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               fus_base->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, fus_base->size[0] - 1,
                                 &qi_emlrtBCI);
          }

          if (c_i > fus_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, fus_base->size[1] - 1, &ri_emlrtBCI);
          }

          GEN_BETA(b_jfus, x, sig2_store_data[(int)hi_idx - 1], F1,
                   Bayes_irfs_upper, c_i + 1, o_ld, k, n_x, o_sign_lag,
                   o_prior_only, fus_base_data[((int)(o_ld + 1.0) +
                    fus_base->size[0] * c_i) - 1].f1, &L_sc, tmp_size, betag);
          betag_data = betag->data;
          sig2g = b_GEN_SIG(b_jfus, x, betag, n_bh, o_prior_only);
        } else {
          sig2g = GEN_SIG(b_jfus, x, betagl, n_bh, o_prior_only);
          if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
            rtIntegerError(o_ld + 1.0, &vd_emlrtDCI);
          }

          if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
               fus_base->size[0] - 1)) {
            rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, fus_base->size[0] - 1,
                                 &vl_emlrtBCI);
          }

          if (c_i > fus_base->size[1] - 1) {
            rtDynamicBoundsError(c_i, 0, fus_base->size[1] - 1, &wl_emlrtBCI);
          }

          GEN_BETA(b_jfus, x, sig2g, F1, Bayes_irfs_upper, c_i + 1, o_ld, k, n_x,
                   o_sign_lag, o_prior_only, fus_base_data[((int)(o_ld + 1.0) +
                    fus_base->size[0] * c_i) - 1].f1, &L_sc, tmp_size, betag);
          betag_data = betag->data;
        }

        if (collapsed) {
          if (((int)hi_idx < 1) || ((int)hi_idx > loop_ub)) {
            rtDynamicBoundsError((int)hi_idx, 1, loop_ub, &si_emlrtBCI);
          }

          sig2_store_data[(int)hi_idx - 1] = sig2g;
        }

        /* =============================================== */
        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        nz = x_other_lags->size[0] * x_other_lags->size[1];
        x_other_lags->size[0] = x->size[0];
        x_other_lags->size[1] = x->size[1];
        emxEnsureCapacity_real_T(x_other_lags, nz);
        x_other_lags_data = x_other_lags->data;
        nz = x->size[0] * x->size[1] - 1;
        for (gi = 0; gi <= nz; gi++) {
          x_other_lags_data[gi] = x_data[gi];
        }

        nz = zs->size[0];
        zs->size[0] = betag->size[0];
        emxEnsureCapacity_real_T(zs, nz);
        zs_data = zs->data;
        nz = betag->size[0] - 1;
        for (gi = 0; gi <= nz; gi++) {
          zs_data[gi] = betag_data[gi];
        }

        c_mtimes(x_other_lags, zs, F0_star);
        F0_star_data = F0_star->data;
        x_other_lags_data = x_other_lags->data;
        nz = b_jfus->size[0];
        if ((b_jfus->size[0] != F0_star->size[0]) && ((b_jfus->size[0] != 1) &&
             (F0_star->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_jfus->size[0], F0_star->size[0],
            &lc_emlrtECI);
        }

        if (b_jfus->size[0] == F0_star->size[0]) {
          for (gi = 0; gi < nz; gi++) {
            b_jfus_data[gi] -= F0_star_data[gi];
          }
        } else {
          b_minus(b_jfus, F0_star);
          b_jfus_data = b_jfus->data;
        }

        if (o_estimate_threshold) {
          if (l_strcmp(threshold_sampler_data, threshold_sampler_size)) {
            /*                     %% ---- griddy: residual sum of squares for every grid candidate at once, reusing this sweep's betag/sig2g (same conditioning as the random-walk MH path's errors_star) ---- */
            if (n_x < 1) {
              input_sizes_idx_1 = 0;
            } else {
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &dl_emlrtBCI);
              }

              if (n_x > betag->size[0]) {
                rtDynamicBoundsError(n_x, 1, betag->size[0], &el_emlrtBCI);
              }

              input_sizes_idx_1 = n_x;
            }

            tmp_size[1] = input_sizes_idx_1;
            indexShapeCheck(betag->size[0], tmp_size);
            nz = jfus->size[0] * jfus->size[1];
            jfus->size[0] = 1;
            jfus->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(jfus, nz);
            jfus_data = jfus->data;
            for (gi = 0; gi < input_sizes_idx_1; gi++) {
              jfus_data[gi] = betag_data[gi];
            }

            d_dynamic_size_checks(xb, jfus, xb->size[1], input_sizes_idx_1);
            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = xb->size[0];
            x_other_lags->size[1] = xb->size[1];
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = xb->size[0] * xb->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              x_other_lags_data[gi] = xb_data[gi];
            }

            g_mtimes(x_other_lags, jfus, zs);
            zs_data = zs->data;
            bb = (unsigned int)n_x << 1;
            if ((unsigned int)n_x + 1U > bb) {
              b_input_sizes_idx_1 = 0;
              nz = 0;
            } else {
              if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)
                    n_x + 1U) > betag->size[0])) {
                rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1,
                                     betag->size[0], &bl_emlrtBCI);
              }

              b_input_sizes_idx_1 = n_x;
              if (((int)bb < 1) || ((int)bb > betag->size[0])) {
                rtDynamicBoundsError((int)bb, 1, betag->size[0], &cl_emlrtBCI);
              }

              nz = (int)bb;
            }

            acj0 = nz - b_input_sizes_idx_1;
            tmp_size[1] = acj0;
            indexShapeCheck(betag->size[0], tmp_size);
            nz = jfus->size[0] * jfus->size[1];
            jfus->size[0] = 1;
            jfus->size[1] = acj0;
            emxEnsureCapacity_real_T(jfus, nz);
            jfus_data = jfus->data;
            for (gi = 0; gi < acj0; gi++) {
              jfus_data[gi] = betag_data[b_input_sizes_idx_1 + gi];
            }

            d_dynamic_size_checks(xb, jfus, xb->size[1], acj0);
            nz = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = xb->size[0];
            x_other_lags->size[1] = xb->size[1];
            emxEnsureCapacity_real_T(x_other_lags, nz);
            x_other_lags_data = x_other_lags->data;
            nz = xb->size[0] * xb->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              x_other_lags_data[gi] = xb_data[gi];
            }

            g_mtimes(x_other_lags, jfus, F1);
            F1_data = F1->data;
            x_other_lags_data = x_other_lags->data;
            if ((unsigned int)x->size[1] > bb) {
              if (bb + 1U > (unsigned int)x->size[1]) {
                b_loop_ub = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if ((int)(bb + 1U) > x->size[1]) {
                  rtDynamicBoundsError((int)(bb + 1U), 1, x->size[1],
                                       &yk_emlrtBCI);
                }

                b_loop_ub = (int)bb;
                if (x->size[1] < 1) {
                  rtDynamicBoundsError(x->size[1], 1, x->size[1], &al_emlrtBCI);
                }

                c_input_sizes_idx_1 = x->size[1];
              }

              if (bb + 1U > (unsigned int)betag->size[0]) {
                acj0 = 0;
                nz = 0;
              } else {
                if ((int)(bb + 1U) > betag->size[0]) {
                  rtDynamicBoundsError((int)(bb + 1U), 1, betag->size[0],
                                       &wk_emlrtBCI);
                }

                acj0 = (int)bb;
                if (betag->size[0] < 1) {
                  rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                       &xk_emlrtBCI);
                }

                nz = betag->size[0];
              }

              b_input_sizes_idx_1 = nz - acj0;
              tmp_size[1] = b_input_sizes_idx_1;
              indexShapeCheck(betag->size[0], tmp_size);
              nz = jfus->size[0] * jfus->size[1];
              jfus->size[0] = 1;
              jfus->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(jfus, nz);
              jfus_data = jfus->data;
              for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
                jfus_data[gi] = betag_data[acj0 + gi];
              }

              input_sizes_idx_1 = x->size[0];
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = x->size[0];
              acj0 = c_input_sizes_idx_1 - b_loop_ub;
              Bayes_irfs_upper->size[1] = acj0;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              for (gi = 0; gi < acj0; gi++) {
                for (i = 0; i < input_sizes_idx_1; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi] =
                    x_data[i + x->size[0] * (b_loop_ub + gi)];
                }
              }

              d_dynamic_size_checks(Bayes_irfs_upper, jfus, acj0,
                                    b_input_sizes_idx_1);
              nz = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = Bayes_irfs_upper->size[0];
              x_other_lags->size[1] = Bayes_irfs_upper->size[1];
              emxEnsureCapacity_real_T(x_other_lags, nz);
              x_other_lags_data = x_other_lags->data;
              nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1] - 1;
              for (gi = 0; gi <= nz; gi++) {
                x_other_lags_data[gi] = Bayes_irfs_upper_data[gi];
              }

              g_mtimes(x_other_lags, jfus, F0_star);
              F0_star_data = F0_star->data;
              x_other_lags_data = x_other_lags->data;

              /*  ac/leads/dummies columns -- threshold-invariant, same for every grid candidate */
            } else {
              nz = F0_star->size[0];
              F0_star->size[0] = 1;
              emxEnsureCapacity_real_T(F0_star, nz);
              F0_star_data = F0_star->data;
              F0_star_data[0] = 0.0;
            }

            acj0 = F0_grid->size[0];
            if ((F0_grid->size[0] != zs->size[0]) && ((F0_grid->size[0] != 1) &&
                 (zs->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(F0_grid->size[0], zs->size[0],
                &mc_emlrtECI);
            }

            input_sizes_idx_1 = F1_grid->size[0];
            if ((F1_grid->size[0] != F1->size[0]) && ((F1_grid->size[0] != 1) &&
                 (F1->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(F1_grid->size[0], F1->size[0],
                &nc_emlrtECI);
            }

            if (F0_grid->size[0] == zs->size[0]) {
              nz = fitted_grid->size[0] * fitted_grid->size[1];
              fitted_grid->size[0] = F0_grid->size[0];
              b_input_sizes_idx_1 = F0_grid->size[1];
              fitted_grid->size[1] = F0_grid->size[1];
              emxEnsureCapacity_real_T(fitted_grid, nz);
              fitted_grid_data = fitted_grid->data;
              for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
                for (i = 0; i < acj0; i++) {
                  fitted_grid_data[i + fitted_grid->size[0] * gi] =
                    F0_grid_data[i + F0_grid->size[0] * gi] * zs_data[i];
                }
              }
            } else {
              binary_expand_op_52(fitted_grid, F0_grid, zs);
              fitted_grid_data = fitted_grid->data;
            }

            if (F1_grid->size[0] == F1->size[0]) {
              nz = r3->size[0] * r3->size[1];
              r3->size[0] = F1_grid->size[0];
              acj0 = F1_grid->size[1];
              r3->size[1] = F1_grid->size[1];
              emxEnsureCapacity_real_T(r3, nz);
              dummies_all_data = r3->data;
              for (gi = 0; gi < acj0; gi++) {
                for (i = 0; i < input_sizes_idx_1; i++) {
                  dummies_all_data[i + r3->size[0] * gi] = F1_grid_data[i +
                    F1_grid->size[0] * gi] * F1_data[i];
                }
              }
            } else {
              binary_expand_op_52(r3, F1_grid, F1);
              dummies_all_data = r3->data;
            }

            if ((fitted_grid->size[0] != r3->size[0]) && ((fitted_grid->size[0]
                  != 1) && (r3->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(fitted_grid->size[0], r3->size[0],
                &mc_emlrtECI);
            }

            if ((fitted_grid->size[1] != r3->size[1]) && ((fitted_grid->size[1]
                  != 1) && (r3->size[1] != 1))) {
              emlrtDimSizeImpxCheckR2021b(fitted_grid->size[1], r3->size[1],
                &oc_emlrtECI);
            }

            if ((fitted_grid->size[0] == r3->size[0]) && (fitted_grid->size[1] ==
                 r3->size[1])) {
              nz = fitted_grid->size[0] * fitted_grid->size[1];
              for (gi = 0; gi < nz; gi++) {
                fitted_grid_data[gi] += dummies_all_data[gi];
              }
            } else {
              plus(fitted_grid, r3);
              fitted_grid_data = fitted_grid->data;
            }

            nz = fitted_grid->size[0];
            if ((fitted_grid->size[0] != F0_star->size[0]) &&
                ((fitted_grid->size[0] != 1) && (F0_star->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(fitted_grid->size[0], F0_star->size[0],
                &mc_emlrtECI);
            }

            if (fitted_grid->size[0] == F0_star->size[0]) {
              acj0 = fitted_grid->size[1];
              for (gi = 0; gi < acj0; gi++) {
                for (i = 0; i < nz; i++) {
                  fitted_grid_data[i + fitted_grid->size[0] * gi] +=
                    F0_star_data[i];
                }
              }
            } else {
              binary_expand_op_55(fitted_grid, F0_star);
              fitted_grid_data = fitted_grid->data;
            }

            /*  (T-p_run-h) x griddy_ngrid */
            if (o_ld > 0.0) {
              acj0 = F0_grid->size[0];
              if ((F0_grid->size[0] != y_shock0->size[0]) && ((F0_grid->size[0]
                    != 1) && (y_shock0->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(F0_grid->size[0], y_shock0->size[0],
                  &pc_emlrtECI);
              }

              if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
                rtIntegerError(o_ld + 1.0, &ld_emlrtDCI);
              }

              if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                   y_base->size[0] - 1)) {
                rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, y_base->size[0] -
                                     1, &ti_emlrtBCI);
              }

              if (c_i > y_base->size[1] - 1) {
                rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &ui_emlrtBCI);
              }

              if (F0_grid->size[0] == y_shock0->size[0]) {
                nz = y_grid->size[0] * y_grid->size[1];
                y_grid->size[0] = F0_grid->size[0];
                b_input_sizes_idx_1 = F0_grid->size[1];
                y_grid->size[1] = F0_grid->size[1];
                emxEnsureCapacity_real_T(y_grid, nz);
                zs_data = y_grid->data;
                for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
                  for (i = 0; i < acj0; i++) {
                    zs_data[i + y_grid->size[0] * gi] = F0_grid_data[i +
                      F0_grid->size[0] * gi] * y_shock0_data[i];
                  }
                }
              } else {
                binary_expand_op_52(y_grid, F0_grid, y_shock0);
              }

              acj0 = y_base_data[((int)(o_ld + 1.0) + y_base->size[0] * c_i) - 1]
                .f1->size[0];
              if ((acj0 != y_grid->size[0]) && ((acj0 != 1) && (y_grid->size[0]
                    != 1))) {
                emlrtDimSizeImpxCheckR2021b(acj0, y_grid->size[0], &qc_emlrtECI);
              }

              input_sizes_idx_1 = F1_grid->size[0];
              if ((F1_grid->size[0] != y_shock1->size[0]) && ((F1_grid->size[0]
                    != 1) && (y_shock1->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(F1_grid->size[0], y_shock1->size[0],
                  &rc_emlrtECI);
              }

              if (acj0 == y_grid->size[0]) {
                nz = y_grid->size[0] * y_grid->size[1];
                y_grid->size[0] = acj0;
                emxEnsureCapacity_real_T(y_grid, nz);
                zs_data = y_grid->data;
                nz = y_grid->size[1];
                for (gi = 0; gi < nz; gi++) {
                  for (i = 0; i < acj0; i++) {
                    zs_data[i + y_grid->size[0] * gi] = y_base_data[((int)(o_ld
                      + 1.0) + y_base->size[0] * c_i) - 1].f1->data[i] -
                      zs_data[i + y_grid->size[0] * gi];
                  }
                }
              } else {
                binary_expand_op_53(y_grid, y_base, o_ld, c_i);
                zs_data = y_grid->data;
              }

              if (F1_grid->size[0] == y_shock1->size[0]) {
                nz = r3->size[0] * r3->size[1];
                r3->size[0] = F1_grid->size[0];
                acj0 = F1_grid->size[1];
                r3->size[1] = F1_grid->size[1];
                emxEnsureCapacity_real_T(r3, nz);
                dummies_all_data = r3->data;
                for (gi = 0; gi < acj0; gi++) {
                  for (i = 0; i < input_sizes_idx_1; i++) {
                    dummies_all_data[i + r3->size[0] * gi] = F1_grid_data[i +
                      F1_grid->size[0] * gi] * y_shock1_data[i];
                  }
                }
              } else {
                binary_expand_op_52(r3, F1_grid, y_shock1);
                dummies_all_data = r3->data;
              }

              if ((y_grid->size[0] != r3->size[0]) && ((y_grid->size[0] != 1) &&
                   (r3->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(y_grid->size[0], r3->size[0],
                  &qc_emlrtECI);
              }

              if ((y_grid->size[1] != r3->size[1]) && ((y_grid->size[1] != 1) &&
                   (r3->size[1] != 1))) {
                emlrtDimSizeImpxCheckR2021b(y_grid->size[1], r3->size[1],
                  &sc_emlrtECI);
              }

              if ((y_grid->size[0] == r3->size[0]) && (y_grid->size[1] ==
                   r3->size[1])) {
                nz = y_grid->size[0] * y_grid->size[1];
                for (gi = 0; gi < nz; gi++) {
                  zs_data[gi] -= dummies_all_data[gi];
                }
              } else {
                c_minus(y_grid, r3);
                zs_data = y_grid->data;
              }
            } else {
              if (y_base->size[0] - 1 < 0) {
                rtDynamicBoundsError(0, 0, y_base->size[0] - 1, &uk_emlrtBCI);
              }

              if (c_i > y_base->size[1] - 1) {
                rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &vk_emlrtBCI);
              }

              input_sizes_idx_1 = y_base_data[y_base->size[0] * c_i].f1->size[0];
              nz = y_grid->size[0] * y_grid->size[1];
              y_grid->size[0] = input_sizes_idx_1;
              y_grid->size[1] = 1;
              emxEnsureCapacity_real_T(y_grid, nz);
              zs_data = y_grid->data;
              for (gi = 0; gi < input_sizes_idx_1; gi++) {
                zs_data[gi] = y_base_data[y_base->size[0] * c_i].f1->data[gi];
              }
            }

            if ((y_grid->size[0] != fitted_grid->size[0]) && ((y_grid->size[0]
                  != 1) && (fitted_grid->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y_grid->size[0], fitted_grid->size[0],
                &tc_emlrtECI);
            }

            if ((y_grid->size[1] != fitted_grid->size[1]) && ((y_grid->size[1]
                  != 1) && (fitted_grid->size[1] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y_grid->size[1], fitted_grid->size[1],
                &uc_emlrtECI);
            }

            /*  broadcasts to (T-p_run-h) x griddy_ngrid */
            /*  1 x griddy_ngrid */
            if (b_isMember(o_ld)) {
              if ((y_grid->size[0] == fitted_grid->size[0]) && (y_grid->size[1] ==
                   fitted_grid->size[1])) {
                nz = r5->size[0] * r5->size[1];
                r5->size[0] = y_grid->size[0];
                r5->size[1] = y_grid->size[1];
                emxEnsureCapacity_real_T(r5, nz);
                dummies_all_data = r5->data;
                nz = y_grid->size[0] * y_grid->size[1];
                for (gi = 0; gi < nz; gi++) {
                  L_sc = zs_data[gi] - fitted_grid_data[gi];
                  dummies_all_data[gi] = L_sc * L_sc;
                }

                d_sum(r5, b_tmp_data, tmp_size);
              } else {
                binary_expand_op_51(b_tmp_data, y_grid, fitted_grid, tmp_size);
              }

              nz = tmp_size[1];
              for (gi = 0; gi < nz; gi++) {
                b_tmp_data[gi] = 0.5 * b_tmp_data[gi] / sig2g;
              }

              if ((threshold_grid_prctile_size != tmp_size[1]) &&
                  ((threshold_grid_prctile_size != 1) && (tmp_size[1] != 1))) {
                emlrtDimSizeImpxCheckR2021b(threshold_grid_prctile_size,
                  tmp_size[1], &vc_emlrtECI);
              }

              L_sc = 6.283185307179586 * sig2g;
              b_sqrt(&L_sc);
              b_log(&L_sc);
              if (threshold_grid_prctile_size == tmp_size[1]) {
                for (gi = 0; gi < threshold_grid_prctile_size; gi++) {
                  threshold_grid_prctile_data[gi] += -L_sc - b_tmp_data[gi];
                }
              } else {
                binary_expand_op_50(threshold_grid_prctile_data,
                                    &threshold_grid_prctile_size, L_sc,
                                    b_tmp_data, tmp_size);
              }

              /*  griddy_ngrid x 1, accumulated across every (h,i) */
            }
          } else if (collapsed) {
            /*                     %% ---- collapsed: this regression's log marginal likelihood for every grid candidate, coefficients integrated out ---- */
            if (b_isMember(o_ld)) {
              if (o_ld > 0.0) {
                bb = ((unsigned int)n_x << 1) + 1U;
                if (bb > (unsigned int)x->size[1]) {
                  acj0 = 0;
                  nz = 0;
                } else {
                  if ((int)bb > x->size[1]) {
                    rtDynamicBoundsError((int)bb, 1, x->size[1], &ll_emlrtBCI);
                  }

                  acj0 = (int)bb - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ml_emlrtBCI);
                  }

                  nz = x->size[1];
                }

                b_input_sizes_idx_1 = x->size[0];
                c_input_sizes_idx_1 = nz - acj0;
                for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
                  for (i = 0; i < b_input_sizes_idx_1; i++) {
                    x_data[i + b_input_sizes_idx_1 * gi] = x_data[i + x->size[0]
                      * (acj0 + gi)];
                  }
                }

                nz = x->size[0] * x->size[1];
                x->size[1] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(x, nz);
                if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
                  rtIntegerError(o_ld + 1.0, &sd_emlrtDCI);
                }

                if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                     U_xb->size[0] - 1)) {
                  rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, U_xb->size[0] -
                                       1, &fl_emlrtBCI);
                }

                if (c_i > U_xb->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, U_xb->size[1] - 1, &gl_emlrtBCI);
                }

                if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
                  rtIntegerError(o_ld + 1.0, &td_emlrtDCI);
                }

                if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                     y_base->size[0] - 1)) {
                  rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, y_base->size[0]
                                       - 1, &hl_emlrtBCI);
                }

                if (c_i > y_base->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &il_emlrtBCI);
                }

                if (o_ld + 1.0 != (int)(o_ld + 1.0)) {
                  rtIntegerError(o_ld + 1.0, &ud_emlrtDCI);
                }

                if (((int)(o_ld + 1.0) - 1 < 0) || ((int)(o_ld + 1.0) - 1 >
                     fus_base->size[0] - 1)) {
                  rtDynamicBoundsError((int)(o_ld + 1.0) - 1, 0, fus_base->size
                                       [0] - 1, &jl_emlrtBCI);
                }

                if (c_i > fus_base->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, fus_base->size[1] - 1,
                                       &kl_emlrtBCI);
                }

                emxReserve_real_T(F0_star);
                F0_star_data = F0_star->data;
                (*(int (*)[1])F0_star->size)[0] = collapsed_loglik_grid(xb, x,
                  U_xb_data[((int)(o_ld + 1.0) + U_xb->size[0] * c_i) - 1].f1,
                  F0_grid, y_base_data[((int)(o_ld + 1.0) + y_base->size[0] *
                  c_i) - 1].f1, y_shock0, y_shock1, F1, Bayes_irfs_upper, n_x,
                  sig2g, fus_base_data[((int)(o_ld + 1.0) + fus_base->size[0] *
                  c_i) - 1].f1, F0_star->data);
                if ((threshold_grid_prctile_size != F0_star->size[0]) &&
                    ((threshold_grid_prctile_size != 1) && (F0_star->size[0] !=
                      1))) {
                  emlrtDimSizeImpxCheckR2021b(threshold_grid_prctile_size,
                    F0_star->size[0], &id_emlrtECI);
                }

                if (threshold_grid_prctile_size == F0_star->size[0]) {
                  for (gi = 0; gi < threshold_grid_prctile_size; gi++) {
                    threshold_grid_prctile_data[gi] += F0_star_data[gi];
                  }
                } else {
                  binary_expand_op_58(threshold_grid_prctile_data,
                                      &threshold_grid_prctile_size, F0_star);
                }
              } else {
                bb = ((unsigned int)n_x << 1) + 1U;
                if (bb > (unsigned int)x->size[1]) {
                  acj0 = 0;
                  nz = 0;
                } else {
                  if ((int)bb > x->size[1]) {
                    rtDynamicBoundsError((int)bb, 1, x->size[1], &tl_emlrtBCI);
                  }

                  acj0 = (int)bb - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ul_emlrtBCI);
                  }

                  nz = x->size[1];
                }

                if (U_xb->size[0] - 1 < 0) {
                  rtDynamicBoundsError(0, 0, U_xb->size[0] - 1, &nl_emlrtBCI);
                }

                if (y_base->size[0] - 1 < 0) {
                  rtDynamicBoundsError(0, 0, y_base->size[0] - 1, &ol_emlrtBCI);
                }

                if (fus_base->size[0] - 1 < 0) {
                  rtDynamicBoundsError(0, 0, fus_base->size[0] - 1, &pl_emlrtBCI);
                }

                b_input_sizes_idx_1 = x->size[0];
                b_loop_ub = nz - acj0;
                for (gi = 0; gi < b_loop_ub; gi++) {
                  for (i = 0; i < b_input_sizes_idx_1; i++) {
                    x_data[i + b_input_sizes_idx_1 * gi] = x_data[i + x->size[0]
                      * (acj0 + gi)];
                  }
                }

                nz = x->size[0] * x->size[1];
                x->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x, nz);
                if (c_i > U_xb->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, U_xb->size[1] - 1, &ql_emlrtBCI);
                }

                if (c_i > y_base->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, y_base->size[1] - 1, &rl_emlrtBCI);
                }

                if (c_i > fus_base->size[1] - 1) {
                  rtDynamicBoundsError(c_i, 0, fus_base->size[1] - 1,
                                       &sl_emlrtBCI);
                }

                emxReserve_real_T(F0_star);
                F0_star_data = F0_star->data;
                (*(int (*)[1])F0_star->size)[0] = b_collapsed_loglik_grid(xb, x,
                  U_xb_data[U_xb->size[0] * c_i].f1, F0_grid, y_base_data
                  [y_base->size[0] * c_i].f1, F1, Bayes_irfs_upper, n_x, sig2g,
                  fus_base_data[fus_base->size[0] * c_i].f1, F0_star->data);
                if ((threshold_grid_prctile_size != F0_star->size[0]) &&
                    ((threshold_grid_prctile_size != 1) && (F0_star->size[0] !=
                      1))) {
                  emlrtDimSizeImpxCheckR2021b(threshold_grid_prctile_size,
                    F0_star->size[0], &jd_emlrtECI);
                }

                if (threshold_grid_prctile_size == F0_star->size[0]) {
                  for (gi = 0; gi < threshold_grid_prctile_size; gi++) {
                    threshold_grid_prctile_data[gi] += F0_star_data[gi];
                  }
                } else {
                  binary_expand_op_58(threshold_grid_prctile_data,
                                      &threshold_grid_prctile_size, F0_star);
                }
              }
            } else {
              /*  this horizon does not enter the threshold step */
            }
          } else {
            b_dynamic_size_checks(xt, betag, xt->size[1], betag->size[0]);
            nz = b_xt->size[0] * b_xt->size[1];
            b_xt->size[0] = xt->size[0];
            b_xt->size[1] = xt->size[1];
            emxEnsureCapacity_real_T(b_xt, nz);
            fitted_grid_data = b_xt->data;
            nz = xt->size[0] * xt->size[1] - 1;
            for (gi = 0; gi <= nz; gi++) {
              fitted_grid_data[gi] = xt_data[gi];
            }

            nz = zs->size[0];
            zs->size[0] = betag->size[0];
            emxEnsureCapacity_real_T(zs, nz);
            zs_data = zs->data;
            nz = betag->size[0] - 1;
            for (gi = 0; gi <= nz; gi++) {
              zs_data[gi] = betag_data[gi];
            }

            c_mtimes(b_xt, zs, errors_star);
            input_sizes_idx_1 = y_star->size[0];
            if ((y_star->size[0] != errors_star->size[0]) && ((y_star->size[0]
                  != 1) && (errors_star->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y_star->size[0], errors_star->size[0],
                &kd_emlrtECI);
            }

            if (y_star->size[0] == errors_star->size[0]) {
              nz = errors_star->size[0];
              errors_star->size[0] = y_star->size[0];
              emxEnsureCapacity_real_T(errors_star, nz);
              errors_star_data = errors_star->data;
              for (gi = 0; gi < input_sizes_idx_1; gi++) {
                errors_star_data[gi] = y_star_data[gi] - errors_star_data[gi];
              }
            } else {
              minus(errors_star, y_star);
              errors_star_data = errors_star->data;
            }
          }
        }

        serial_correlation_pair_fcn(b_jfus, out->sc_orders, corr_pair);
        if (((int)hi_idx < 1) || ((int)hi_idx > loop_ub)) {
          rtDynamicBoundsError((int)hi_idx, 1, loop_ub, &vi_emlrtBCI);
        }

        corrg_data[(int)hi_idx - 1] = corr_pair[0];
        corr2g_data[(int)hi_idx - 1] = corr_pair[1];
        corr5g_data[(int)hi_idx - 1] = corr_pair[2];
        if (c_i + 1 > N) {
          rtDynamicBoundsError(c_i + 1, 1, N, &wi_emlrtBCI);
        }

        rtSubAssignSizeCheck(&h_loop_ub, 1, &b_jfus->size[0], 1, &wc_emlrtECI);
        for (gi = 0; gi < h_loop_ub; gi++) {
          errors_hg_data[gi + errors_hg->size[0] * c_i] = b_jfus_data[gi];
        }

        L_sc = (o_p + o_ld) + (double)b;
        if (!(L_sc >= 0.0)) {
          rtNonNegativeError(L_sc, &md_emlrtDCI);
        }

        acj0 = (int)floor(L_sc);
        if (L_sc != acj0) {
          rtIntegerError(L_sc, &nd_emlrtDCI);
        }

        nz = F0_star->size[0];
        b_input_sizes_idx_1 = (int)L_sc;
        F0_star->size[0] = b_input_sizes_idx_1 + b_jfus->size[0];
        emxEnsureCapacity_real_T(F0_star, nz);
        F0_star_data = F0_star->data;
        if (b_input_sizes_idx_1 != acj0) {
          rtIntegerError(L_sc, &nd_emlrtDCI);
        }

        for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
          F0_star_data[gi] = 0.0;
        }

        nz = b_jfus->size[0];
        for (gi = 0; gi < nz; gi++) {
          if (b_input_sizes_idx_1 != acj0) {
            rtIntegerError(L_sc, &nd_emlrtDCI);
          }

          F0_star_data[gi + b_input_sizes_idx_1] = b_jfus_data[gi];
        }

        rtSubAssignSizeCheck(&g_loop_ub, 1, &F0_star->size[0], 1, &xc_emlrtECI);
        for (gi = 0; gi < g_loop_ub; gi++) {
          errors_g_data[gi + errors_g->size[0] * ((int)hi_idx - 1)] =
            F0_star_data[gi];
        }

        /*  errors = y-x*betag, already computed above -- avoid recomputing it */
        if (c_i + 1 > c_loop_ub) {
          rtDynamicBoundsError(c_i + 1, 1, c_loop_ub, &xi_emlrtBCI);
        }

        if (has_dummies_data[c_i]) {
          if (c_i + 1 > dummy_eq_size[0]) {
            rtDynamicBoundsError(c_i + 1, 1, dummy_eq_size[0], &yi_emlrtBCI);
          }

          c_input_sizes_idx_1 = dummy_eq_size[1];
          tmp_size[1] = dummy_eq_size[1];
          for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
            d_dummy_eq_data[gi] = dummy_eq_data[c_i + dummy_eq_size[0] * gi];
          }

          L_sc = (double)betag->size[0] - (double)intnnz(d_dummy_eq_data,
            tmp_size);
          if (L_sc + 1.0 > betag->size[0]) {
            b_input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) > betag->size[0]))
            {
              rtDynamicBoundsError((int)(L_sc + 1.0), 1, betag->size[0],
                                   &sk_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(L_sc + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &tk_emlrtBCI);
            }

            nz = betag->size[0];
          }

          acj0 = nz - b_input_sizes_idx_1;
          tmp_size[1] = acj0;
          indexShapeCheck(betag->size[0], tmp_size);
          if (c_i + 1 > dummy_eq_size[0]) {
            rtDynamicBoundsError(c_i + 1, 1, dummy_eq_size[0], &aj_emlrtBCI);
          }

          input_sizes_idx_1 = 0;
          for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
            empty_non_axis_sizes = dummy_eq_data[c_i + dummy_eq_size[0] * gi];
            d_dummy_eq_data[gi] = empty_non_axis_sizes;
            if (empty_non_axis_sizes) {
              input_sizes_idx_1++;
            }
          }

          nz = 0;
          for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
            if (d_dummy_eq_data[gi]) {
              if (gi > dummies_lag_store->size[1] - 1) {
                rtDynamicBoundsError(gi, 0, dummies_lag_store->size[1] - 1,
                                     &bj_emlrtBCI);
              }

              k_tmp_data[nz] = (signed char)gi;
              nz++;
            }
          }

          if (c_i + 1 > N) {
            rtDynamicBoundsError(c_i + 1, 1, N, &cj_emlrtBCI);
          }

          tmp_size[0] = 1;
          tmp_size[1] = input_sizes_idx_1;
          input_sizes[0] = 1;
          input_sizes[1] = acj0;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &input_sizes[0], 2, &yc_emlrtECI);
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            dummies_lag_store_data[(((int)(o_ld + 1.0) + dummies_lag_store->
              size[0] * k_tmp_data[gi]) + dummies_lag_store->size[0] *
              dummies_lag_store->size[1] * c_i) - 1] =
              betag_data[b_input_sizes_idx_1 + gi];
          }

          if (L_sc < 1.0) {
            nz = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &qk_emlrtBCI);
            }

            if ((int)L_sc > betag->size[0]) {
              rtDynamicBoundsError((int)L_sc, 1, betag->size[0], &rk_emlrtBCI);
            }

            nz = (int)L_sc;
          }

          tmp_size[1] = nz;
          indexShapeCheck(betag->size[0], tmp_size);
          input_sizes_idx_1 = betag->size[0];
          betag->size[0] = nz;
          emxEnsureCapacity_real_T(betag, input_sizes_idx_1);
          betag_data = betag->data;
        }

        if ((o_leads == 1.0) && (o_ld > 0.0)) {
          L_sc = (double)k * fmin(o_p, o_ld);
          n_bh = (double)betag->size[0] - L_sc;
          if (n_bh + 1.0 > betag->size[0]) {
            b_input_sizes_idx_1 = 0;
            nz = 0;
          } else {
            if (n_bh + 1.0 != (int)floor(n_bh + 1.0)) {
              rtIntegerError(n_bh + 1.0, &rd_emlrtDCI);
            }

            if (((int)(n_bh + 1.0) < 1) || ((int)(n_bh + 1.0) > betag->size[0]))
            {
              rtDynamicBoundsError((int)(n_bh + 1.0), 1, betag->size[0],
                                   &ok_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(n_bh + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &pk_emlrtBCI);
            }

            nz = betag->size[0];
          }

          nz -= b_input_sizes_idx_1;
          tmp_size[1] = nz;
          indexShapeCheck(betag->size[0], tmp_size);
          if (L_sc < 1.0) {
            acj0 = 0;
          } else {
            if (leads_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, leads_lag_store->size[1], &mk_emlrtBCI);
            }

            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &qd_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                   &nk_emlrtBCI);
            }

            acj0 = (int)L_sc;
          }

          L_sc = ac_width * (double)k + (double)(c_i + 1);
          if (L_sc != (int)L_sc) {
            rtIntegerError(L_sc, &od_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                 &dj_emlrtBCI);
          }

          tmp_size[0] = 1;
          tmp_size[1] = acj0;
          input_sizes[0] = 1;
          input_sizes[1] = nz;
          rtSubAssignSizeCheck(&tmp_size[0], 2, &input_sizes[0], 2, &ad_emlrtECI);
          for (gi = 0; gi < acj0; gi++) {
            leads_lag_store_data[((int)L_sc + leads_lag_store->size[0] * gi) - 1]
              = betag_data[b_input_sizes_idx_1 + gi];
          }

          if (n_bh < 1.0) {
            nz = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &kk_emlrtBCI);
            }

            if (n_bh != (int)floor(n_bh)) {
              rtIntegerError(n_bh, &pd_emlrtDCI);
            }

            if (((int)n_bh < 1) || ((int)n_bh > betag->size[0])) {
              rtDynamicBoundsError((int)n_bh, 1, betag->size[0], &lk_emlrtBCI);
            }

            nz = (int)n_bh;
          }

          tmp_size[1] = nz;
          indexShapeCheck(betag->size[0], tmp_size);
          input_sizes_idx_1 = betag->size[0];
          betag->size[0] = nz;
          emxEnsureCapacity_real_T(betag, input_sizes_idx_1);
          betag_data = betag->data;
        }

        if (betag->size[0] < 1) {
          nz = 0;
        } else {
          if (i1 < 1) {
            rtDynamicBoundsError(1, 1, i1, &ik_emlrtBCI);
          }

          if (betag->size[0] > i1) {
            rtDynamicBoundsError(betag->size[0], 1, i1, &jk_emlrtBCI);
          }

          nz = betag->size[0];
        }

        if (((int)hi_idx < 1) || ((int)hi_idx > i2)) {
          rtDynamicBoundsError((int)hi_idx, 1, i2, &ej_emlrtBCI);
        }

        tmp_size[0] = 1;
        tmp_size[1] = nz;
        input_sizes[0] = 1;
        input_sizes[1] = betag->size[0];
        rtSubAssignSizeCheck(&tmp_size[0], 2, &input_sizes[0], 2, &bd_emlrtECI);
        for (gi = 0; gi < nz; gi++) {
          prmtr_lag_store_data[((int)hi_idx + prmtr_lag_store->size[0] * gi) - 1]
            = betag_data[gi];
        }

        if (k < 1) {
          acj0 = 0;
        } else {
          if (betag->size[0] < 1) {
            rtDynamicBoundsError(1, 1, betag->size[0], &gk_emlrtBCI);
          }

          if (k > betag->size[0]) {
            rtDynamicBoundsError(k, 1, betag->size[0], &hk_emlrtBCI);
          }

          acj0 = k;
        }

        tmp_size[1] = acj0;
        indexShapeCheck(betag->size[0], tmp_size);
        bb = (unsigned int)n_x + (unsigned int)k;
        if ((unsigned int)n_x + 1U > bb) {
          input_sizes_idx_1 = 0;
          nz = 0;
        } else {
          if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x +
                1U) > betag->size[0])) {
            rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, betag->size[0],
                                 &ek_emlrtBCI);
          }

          input_sizes_idx_1 = n_x;
          if (((int)bb < 1) || ((int)bb > betag->size[0])) {
            rtDynamicBoundsError((int)bb, 1, betag->size[0], &fk_emlrtBCI);
          }

          nz = (int)bb;
        }

        c_input_sizes_idx_1 = nz - input_sizes_idx_1;
        tmp_size[1] = c_input_sizes_idx_1;
        indexShapeCheck(betag->size[0], tmp_size);
        L_sc = (hi_idx - 1.0) * 2.0 * (double)k + 1.0;
        n_bh = hi_idx * 2.0 * (double)k;
        if (L_sc > n_bh) {
          f_input_sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if (((int)L_sc < 1) || ((int)L_sc > e_loop_ub)) {
            rtDynamicBoundsError((int)L_sc, 1, e_loop_ub, &ck_emlrtBCI);
          }

          f_input_sizes_idx_1 = (int)L_sc - 1;
          if (((int)n_bh < 1) || ((int)n_bh > e_loop_ub)) {
            rtDynamicBoundsError((int)n_bh, 1, e_loop_ub, &dk_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)n_bh;
        }

        b_loop_ub = (acj0 + nz) - input_sizes_idx_1;
        nz = F0_star->size[0];
        F0_star->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(F0_star, nz);
        F0_star_data = F0_star->data;
        for (gi = 0; gi < acj0; gi++) {
          F0_star_data[gi] = betag_data[gi];
        }

        for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
          F0_star_data[gi + acj0] = betag_data[input_sizes_idx_1 + gi];
        }

        nz = b_input_sizes_idx_1 - f_input_sizes_idx_1;
        if (nz != b_loop_ub) {
          rtSizeEq1DError(nz, b_loop_ub, &cd_emlrtECI);
        }

        for (gi = 0; gi < b_loop_ub; gi++) {
          irfdiffg_data[f_input_sizes_idx_1 + gi] = F0_star_data[gi];
        }

        if (o_ld > 0.0) {
          if (k < 1) {
            nz = 0;
            acj0 = 0;
          } else {
            if (i1 < 1) {
              rtDynamicBoundsError(1, 1, i1, &xj_emlrtBCI);
            }

            if (k > i1) {
              rtDynamicBoundsError(k, 1, i1, &yj_emlrtBCI);
            }

            nz = k;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &ak_emlrtBCI);
            }

            if (k > betag->size[0]) {
              rtDynamicBoundsError(k, 1, betag->size[0], &bk_emlrtBCI);
            }

            acj0 = k;
          }

          tmp_size[1] = acj0;
          indexShapeCheck(betag->size[0], tmp_size);
          c_input_sizes_idx_1 = (int)((double)N * (o_ld - 1.0) + (double)(c_i +
            1));
          if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > i2)) {
            rtDynamicBoundsError(c_input_sizes_idx_1, 1, i2, &fj_emlrtBCI);
          }

          c_tmp_size[0] = 1;
          c_tmp_size[1] = nz;
          for (gi = 0; gi < nz; gi++) {
            h_tmp_data[gi] = prmtr_level_store_data[(c_input_sizes_idx_1 +
              prmtr_level_store->size[0] * gi) - 1];
          }

          if ((nz != acj0) && ((nz != 1) && (acj0 != 1))) {
            emlrtDimSizeImpxCheckR2021b(nz, acj0, &dd_emlrtECI);
          }

          if (k < 1) {
            b_input_sizes_idx_1 = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &vj_emlrtBCI);
            }

            if (k > betag->size[0]) {
              rtDynamicBoundsError(k, 1, betag->size[0], &wj_emlrtBCI);
            }

            b_input_sizes_idx_1 = k;
          }

          if (c_tmp_size[1] == acj0) {
            nz = c_tmp_size[1];
            acj0 = c_tmp_size[1];
            for (gi = 0; gi < nz; gi++) {
              l_tmp_data[gi] = h_tmp_data[gi] + betag_data[gi];
            }
          } else {
            acj0 = binary_expand_op_11(l_tmp_data, h_tmp_data, c_tmp_size, betag,
              acj0);
          }

          if (b_input_sizes_idx_1 != acj0) {
            rtSizeEq1DError(b_input_sizes_idx_1, acj0, &ed_emlrtECI);
          }

          for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
            betag_data[gi] = l_tmp_data[gi];
          }

          if ((unsigned int)n_x + 1U > bb) {
            acj0 = 0;
            b_input_sizes_idx_1 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > i1)) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, i1,
                                   &rj_emlrtBCI);
            }

            acj0 = n_x;
            if (((int)bb < 1) || ((int)bb > i1)) {
              rtDynamicBoundsError((int)bb, 1, i1, &sj_emlrtBCI);
            }

            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > betag->size[0])) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, betag->
                                   size[0], &tj_emlrtBCI);
            }

            b_input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > betag->size[0])) {
              rtDynamicBoundsError((int)bb, 1, betag->size[0], &uj_emlrtBCI);
            }

            input_sizes_idx_1 = (int)bb;
          }

          b_loop_ub = input_sizes_idx_1 - b_input_sizes_idx_1;
          tmp_size[1] = b_loop_ub;
          indexShapeCheck(betag->size[0], tmp_size);
          nz = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          jfus->size[1] = b_loop_ub;
          emxEnsureCapacity_real_T(jfus, nz);
          jfus_data = jfus->data;
          for (gi = 0; gi < b_loop_ub; gi++) {
            jfus_data[gi] = prmtr_level_store_data[(c_input_sizes_idx_1 +
              prmtr_level_store->size[0] * (acj0 + gi)) - 1];
          }

          if ((unsigned int)n_x + 1U > bb) {
            c_input_sizes_idx_1 = 0;
            acj0 = 0;
          } else {
            if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x
                  + 1U) > betag->size[0])) {
              rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, betag->
                                   size[0], &pj_emlrtBCI);
            }

            c_input_sizes_idx_1 = n_x;
            if (((int)bb < 1) || ((int)bb > betag->size[0])) {
              rtDynamicBoundsError((int)bb, 1, betag->size[0], &qj_emlrtBCI);
            }

            acj0 = (int)bb;
          }

          if (jfus->size[1] == b_loop_ub) {
            nz = F0_star->size[0];
            F0_star->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(F0_star, nz);
            F0_star_data = F0_star->data;
            for (gi = 0; gi < b_loop_ub; gi++) {
              F0_star_data[gi] = jfus_data[gi] + betag_data[b_input_sizes_idx_1
                + gi];
            }
          } else {
            binary_expand_op_48(F0_star, jfus, betag, b_input_sizes_idx_1,
                                input_sizes_idx_1);
            F0_star_data = F0_star->data;
          }

          nz = acj0 - c_input_sizes_idx_1;
          if (nz != F0_star->size[0]) {
            rtSizeEq1DError(nz, F0_star->size[0], &fd_emlrtECI);
          }

          for (gi = 0; gi < nz; gi++) {
            betag_data[c_input_sizes_idx_1 + gi] = F0_star_data[gi];
          }
        }

        if (betag->size[0] < 1) {
          nz = 0;
        } else {
          if (i1 < 1) {
            rtDynamicBoundsError(1, 1, i1, &nj_emlrtBCI);
          }

          if (betag->size[0] > i1) {
            rtDynamicBoundsError(betag->size[0], 1, i1, &oj_emlrtBCI);
          }

          nz = betag->size[0];
        }

        tmp_size[0] = 1;
        tmp_size[1] = nz;
        input_sizes[0] = 1;
        input_sizes[1] = betag->size[0];
        rtSubAssignSizeCheck(&tmp_size[0], 2, &input_sizes[0], 2, &gd_emlrtECI);
        for (gi = 0; gi < nz; gi++) {
          prmtr_level_store_data[((int)hi_idx + prmtr_level_store->size[0] * gi)
            - 1] = betag_data[gi];
        }

        if (k < 1) {
          acj0 = 0;
        } else {
          if (betag->size[0] < 1) {
            rtDynamicBoundsError(1, 1, betag->size[0], &lj_emlrtBCI);
          }

          if (k > betag->size[0]) {
            rtDynamicBoundsError(k, 1, betag->size[0], &mj_emlrtBCI);
          }

          acj0 = k;
        }

        tmp_size[1] = acj0;
        indexShapeCheck(betag->size[0], tmp_size);
        if ((unsigned int)n_x + 1U > bb) {
          n_x = 0;
          nz = 0;
        } else {
          if (((int)((unsigned int)n_x + 1U) < 1) || ((int)((unsigned int)n_x +
                1U) > betag->size[0])) {
            rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, betag->size[0],
                                 &jj_emlrtBCI);
          }

          if (((int)bb < 1) || ((int)bb > betag->size[0])) {
            rtDynamicBoundsError((int)bb, 1, betag->size[0], &kj_emlrtBCI);
          }

          nz = (int)bb;
        }

        input_sizes_idx_1 = nz - n_x;
        tmp_size[1] = input_sizes_idx_1;
        indexShapeCheck(betag->size[0], tmp_size);
        if (L_sc > n_bh) {
          b_loop_ub = 0;
          c_input_sizes_idx_1 = 0;
        } else {
          if (((int)L_sc < 1) || ((int)L_sc > e_loop_ub)) {
            rtDynamicBoundsError((int)L_sc, 1, e_loop_ub, &hj_emlrtBCI);
          }

          b_loop_ub = (int)L_sc - 1;
          if (((int)n_bh < 1) || ((int)n_bh > e_loop_ub)) {
            rtDynamicBoundsError((int)n_bh, 1, e_loop_ub, &ij_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)n_bh;
        }

        b_input_sizes_idx_1 = (acj0 + nz) - n_x;
        nz = F0_star->size[0];
        F0_star->size[0] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(F0_star, nz);
        F0_star_data = F0_star->data;
        for (gi = 0; gi < acj0; gi++) {
          F0_star_data[gi] = betag_data[gi];
        }

        for (gi = 0; gi < input_sizes_idx_1; gi++) {
          F0_star_data[gi + acj0] = betag_data[n_x + gi];
        }

        nz = c_input_sizes_idx_1 - b_loop_ub;
        if (nz != b_input_sizes_idx_1) {
          rtSizeEq1DError(nz, b_input_sizes_idx_1, &hd_emlrtECI);
        }

        for (gi = 0; gi < b_input_sizes_idx_1; gi++) {
          irfg_data[b_loop_ub + gi] = F0_star_data[gi];
        }

        if (o_estimate_threshold && !use_grid) {
          c_dynamic_size_checks(b_jfus, b_jfus, b_jfus->size[0], b_jfus->size[0]);
          L_sc = 6.283185307179586 * sig2g;
          n_bh = L_sc;
          b_sqrt(&n_bh);
          b_log(&n_bh);
          empty_non_axis_sizes = (((int)hi_idx < 1) || ((int)hi_idx >
            logliks->size[1]));
          if (empty_non_axis_sizes) {
            rtDynamicBoundsError((int)hi_idx, 1, logliks->size[1], &gj_emlrtBCI);
          }

          nz = zs->size[0];
          zs->size[0] = b_jfus->size[0];
          emxEnsureCapacity_real_T(zs, nz);
          zs_data = zs->data;
          nz = b_jfus->size[0] - 1;
          for (gi = 0; gi <= nz; gi++) {
            zs_data[gi] = b_jfus_data[gi];
          }

          logliks_data[(int)hi_idx - 1] = -n_bh - 0.5 * d_mtimes(zs, b_jfus) /
            sig2g;
          c_dynamic_size_checks(errors_star, errors_star, errors_star->size[0],
                                errors_star->size[0]);
          b_sqrt(&L_sc);
          b_log(&L_sc);
          nz = zs->size[0];
          zs->size[0] = errors_star->size[0];
          emxEnsureCapacity_real_T(zs, nz);
          zs_data = zs->data;
          nz = errors_star->size[0] - 1;
          for (gi = 0; gi <= nz; gi++) {
            zs_data[gi] = errors_star_data[gi];
          }

          logliks_star_data[(int)hi_idx - 1] = -L_sc - 0.5 * d_mtimes(zs,
            errors_star) / sig2g;
        }
      }

      corrcoef(errors_hg, d_tmp_data, tmp_size);
      b_abs(d_tmp_data, tmp_size, e_tmp_data, input_sizes);
      b_sum(e_tmp_data, input_sizes, f_tmp_data, b_tmp_size);
      if (((int)(o_ld + 1.0) < 1) || ((int)(o_ld + 1.0) > d_loop_ub)) {
        rtDynamicBoundsError((int)(o_ld + 1.0), 1, d_loop_ub, &vp_emlrtBCI);
      }

      c_tmp_data.data = &f_tmp_data[0];
      c_tmp_data.size = &b_tmp_size[0];
      c_tmp_data.allocatedSize = 5;
      c_tmp_data.numDimensions = 2;
      c_tmp_data.canFreeData = false;
      corrhg_data[(int)(o_ld + 1.0) - 1] = (c_sum(&c_tmp_data) - (double)N) /
        ((double)(N * N - N) + 2.220446049250313E-16);

      /* average absolute cross-variable correlation of errors at this horizon, same formula as BLP_gibbs_linear_core.m */
    }

    if (o_estimate_threshold) {
      if (use_grid) {
        bool b_x_data[2000];

        /*             %% ---- griddy/collapsed: exact (up to the fixed grid's discretization) draw from the threshold's (full or collapsed) conditional, no accept/reject ---- */
        if (o_prior_only) {
          threshold_grid_pwidth_size = griddy_logprior_size;
          if (griddy_logprior_size - 1 >= 0) {
            memcpy(&threshold_grid_pwidth_data[0], &griddy_logprior_data[0],
                   (unsigned int)griddy_logprior_size * sizeof(double));
          }

          /* prior_only: the threshold is drawn from its prior alone, ignoring the data (like GEN_BETA/GEN_SIG); the regime weights still use the observed transition variable */
        } else {
          if ((threshold_grid_prctile_size != griddy_logprior_size) &&
              ((threshold_grid_prctile_size != 1) && (griddy_logprior_size != 1)))
          {
            emlrtDimSizeImpxCheckR2021b(threshold_grid_prctile_size,
              griddy_logprior_size, &ee_emlrtECI);
          }

          if (threshold_grid_prctile_size == griddy_logprior_size) {
            threshold_grid_pwidth_size = threshold_grid_prctile_size;
            for (i = 0; i < threshold_grid_prctile_size; i++) {
              threshold_grid_pwidth_data[i] = threshold_grid_prctile_data[i] +
                griddy_logprior_data[i];
            }
          } else {
            threshold_grid_pwidth_size = d_plus(threshold_grid_pwidth_data,
              threshold_grid_prctile_data, &threshold_grid_prctile_size,
              griddy_logprior_data, &griddy_logprior_size);
          }

          /*  griddy_ngrid x 1 */
        }

        if (weight_grid_by_width && !prior_on_percentile) {
          b_input_sizes_idx_1 = out->threshold_grid_width.size[0];
          nz = F0_star->size[0];
          F0_star->size[0] = out->threshold_grid_width.size[0];
          emxEnsureCapacity_real_T(F0_star, nz);
          F0_star_data = F0_star->data;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            F0_star_data[i] = out->threshold_grid_width.data[i];
          }

          c_log(F0_star);
          F0_star_data = F0_star->data;
          nz = threshold_grid_pwidth_size;
          if ((threshold_grid_pwidth_size != F0_star->size[0]) &&
              ((threshold_grid_pwidth_size != 1) && (F0_star->size[0] != 1))) {
            emlrtDimSizeImpxCheckR2021b(threshold_grid_pwidth_size,
              F0_star->size[0], &vd_emlrtECI);
          }

          if (threshold_grid_pwidth_size == F0_star->size[0]) {
            for (i = 0; i < nz; i++) {
              threshold_grid_pwidth_data[i] += F0_star_data[i];
            }
          } else {
            binary_expand_op_58(threshold_grid_pwidth_data,
                                &threshold_grid_pwidth_size, F0_star);
          }

          /* probability mass = density x width of the interval each candidate stands for */
        }

        c_tmp_data.data = &threshold_grid_pwidth_data[0];
        c_tmp_data.size = &threshold_grid_pwidth_size;
        c_tmp_data.allocatedSize = 2000;
        c_tmp_data.numDimensions = 1;
        c_tmp_data.canFreeData = false;
        n_bh = maximum(&c_tmp_data);
        b_input_sizes_idx_1 = threshold_grid_pwidth_size;
        nz = F0_star->size[0];
        F0_star->size[0] = threshold_grid_pwidth_size;
        emxEnsureCapacity_real_T(F0_star, nz);
        F0_star_data = F0_star->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          F0_star_data[i] = threshold_grid_pwidth_data[i] - n_bh;
        }

        b_exp(F0_star);
        F0_star_data = F0_star->data;
        acj0 = F0_star->size[0];
        threshold_grid_pwidth_size = F0_star->size[0];
        for (i = 0; i < acj0; i++) {
          threshold_grid_pwidth_data[i] = F0_star_data[i];
        }

        /*  log-sum-exp normalization for numerical stability */
        c_tmp_data.data = &threshold_grid_pwidth_data[0];
        c_tmp_data.size = &threshold_grid_pwidth_size;
        c_tmp_data.allocatedSize = 2000;
        c_tmp_data.numDimensions = 1;
        c_tmp_data.canFreeData = false;
        n_bh = sum(&c_tmp_data);
        for (i = 0; i < acj0; i++) {
          threshold_grid_pwidth_data[i] /= n_bh;
        }

        nz = F0_star->size[0];
        F0_star->size[0] = acj0;
        emxEnsureCapacity_real_T(F0_star, nz);
        F0_star_data = F0_star->data;
        for (i = 0; i < acj0; i++) {
          F0_star_data[i] = threshold_grid_pwidth_data[i];
        }

        c_tmp_data.data = &threshold_grid_pwidth_data[0];
        c_tmp_data.size = &threshold_grid_pwidth_size;
        c_tmp_data.allocatedSize = 2000;
        c_tmp_data.numDimensions = 1;
        c_tmp_data.canFreeData = false;
        emxReserve_real_T(F0_star);
        F0_star_data = F0_star->data;
        useConstantDim(F0_star->data, &(*(int (*)[1])F0_star->size)[0],
                       nonSingletonDim(&c_tmp_data));
        n_bh = b_rand();
        nz = F0_star->size[0];
        input_sizes_idx_1 = F0_star->size[0];
        for (gi = 0; gi < nz; gi++) {
          b_x_data[gi] = (n_bh <= F0_star_data[gi]);
        }

        nz = c_findHelper(b_x_data, input_sizes_idx_1, &b_input_sizes_idx_1);
        if (nz == 0) {
          /*  guards against cumsum(w)'s last entry landing just under 1 by floating-point round-off */
          b_input_sizes_idx_1 = griddy_ngrid;
        }

        if ((b_input_sizes_idx_1 < 1) || (b_input_sizes_idx_1 >
             out->threshold_grid.size[0])) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, out->threshold_grid.size
                               [0], &wp_emlrtBCI);
        }

        threshold_vec = out->threshold_grid.data[b_input_sizes_idx_1 - 1];
        if (g > o_N0) {
          if ((threshold_grid_prob_sum_size != acj0) &&
              ((threshold_grid_prob_sum_size != 1) && (acj0 != 1))) {
            emlrtDimSizeImpxCheckR2021b(threshold_grid_prob_sum_size, acj0,
              &wd_emlrtECI);
          }

          if (threshold_grid_prob_sum_size == threshold_grid_pwidth_size) {
            for (i = 0; i < threshold_grid_prob_sum_size; i++) {
              threshold_grid_prob_sum_data[i] += threshold_grid_pwidth_data[i];
            }
          } else {
            c_plus(threshold_grid_prob_sum_data, &threshold_grid_prob_sum_size,
                   threshold_grid_pwidth_data, &threshold_grid_pwidth_size);
          }
        }
      } else {
        if (prior_on_percentile) {
          /* prior density over the value: Beta density at the interpolated percentile times dp/dtau */
          L_sc = b_prctile_interp_fcn(regime_indicator, threshold_vec, &jj);
          ac_width = b_prctile_interp_fcn(regime_indicator, threshold_vec_star,
            &o_ld);

          /*  James Morley */
          /*  31 July 2026 */
          /*  Evaluates Beta ordinate */
          /*  */
          /*  INPUTS */
          /*  */
          /* x        realized value */
          /* a0       alpha */
          /* b0       beta */
          /*  */
          /*  OUTPUTS */
          /* x        ordinate for x based on Beta */
          n_bh = o_a0_beta;
          gammaln(&n_bh);
          sig2g = o_b0_beta;
          gammaln(&sig2g);
          hi_idx = o_a0_beta + o_b0_beta;
          j = hi_idx;
          gammaln(&j);
          logprior = L_sc;
          b_log(&logprior);
          L_sc = 1.0 - L_sc;
          b_log(&L_sc);
          L_sc = exp((-((n_bh + sig2g) - j) + (o_a0_beta - 1.0) * logprior) +
                     (o_b0_beta - 1.0) * L_sc);
          b_log(&L_sc);
          b_log(&jj);
          logprior = L_sc + jj;

          /*  James Morley */
          /*  31 July 2026 */
          /*  Evaluates Beta ordinate */
          /*  */
          /*  INPUTS */
          /*  */
          /* x        realized value */
          /* a0       alpha */
          /* b0       beta */
          /*  */
          /*  OUTPUTS */
          /* x        ordinate for x based on Beta */
          n_bh = o_a0_beta;
          gammaln(&n_bh);
          sig2g = o_b0_beta;
          gammaln(&sig2g);
          gammaln(&hi_idx);
          j = ac_width;
          b_log(&j);
          L_sc = 1.0 - ac_width;
          b_log(&L_sc);
          L_sc = exp((-((n_bh + sig2g) - hi_idx) + (o_a0_beta - 1.0) * j) +
                     (o_b0_beta - 1.0) * L_sc);
          b_log(&L_sc);
          b_log(&o_ld);
          L_sc += o_ld;
        } else {
          input_sizes_idx_1 = regime_indicator->size[0];
          nz = b_zs->size[0];
          b_zs->size[0] = regime_indicator->size[0];
          emxEnsureCapacity_boolean_T(b_zs, nz);
          hmask_data = b_zs->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            hmask_data[i] = (regime_indicator_data[i] < threshold_vec);
          }

          nz = c_combineVectorElements(b_zs);
          L_sc = (double)nz / (double)regime_indicator->size[0];
          nz = b_zs->size[0];
          b_zs->size[0] = regime_indicator->size[0];
          emxEnsureCapacity_boolean_T(b_zs, nz);
          hmask_data = b_zs->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            hmask_data[i] = (regime_indicator_data[i] < threshold_vec_star);
          }

          input_sizes_idx_1 = c_combineVectorElements(b_zs);
          jj = (double)input_sizes_idx_1 / (double)regime_indicator->size[0];

          /*  James Morley */
          /*  31 July 2026 */
          /*  Evaluates Beta ordinate */
          /*  */
          /*  INPUTS */
          /*  */
          /* x        realized value */
          /* a0       alpha */
          /* b0       beta */
          /*  */
          /*  OUTPUTS */
          /* x        ordinate for x based on Beta */
          n_bh = o_a0_beta;
          gammaln(&n_bh);
          sig2g = o_b0_beta;
          gammaln(&sig2g);
          ac_width = o_a0_beta + o_b0_beta;
          j = ac_width;
          gammaln(&j);
          logprior = L_sc;
          b_log(&logprior);
          L_sc = 1.0 - L_sc;
          b_log(&L_sc);
          logprior = exp((-((n_bh + sig2g) - j) + (o_a0_beta - 1.0) * logprior)
                         + (o_b0_beta - 1.0) * L_sc);
          b_log(&logprior);

          /*  James Morley */
          /*  31 July 2026 */
          /*  Evaluates Beta ordinate */
          /*  */
          /*  INPUTS */
          /*  */
          /* x        realized value */
          /* a0       alpha */
          /* b0       beta */
          /*  */
          /*  OUTPUTS */
          /* x        ordinate for x based on Beta */
          n_bh = o_a0_beta;
          gammaln(&n_bh);
          sig2g = o_b0_beta;
          gammaln(&sig2g);
          gammaln(&ac_width);
          j = jj;
          b_log(&j);
          L_sc = 1.0 - jj;
          b_log(&L_sc);
          L_sc = exp((-((n_bh + sig2g) - ac_width) + (o_a0_beta - 1.0) * j) +
                     (o_b0_beta - 1.0) * L_sc);
          b_log(&L_sc);
        }

        if (logliks->size[1] - 1 < 0) {
          jfus->size[1] = 0;
        } else {
          input_sizes_idx_1 = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          jfus->size[1] = logliks->size[1];
          emxEnsureCapacity_real_T(jfus, input_sizes_idx_1);
          jfus_data = jfus->data;
          nz = logliks->size[1] - 1;
          for (i = 0; i <= nz; i++) {
            jfus_data[i] = i;
          }
        }

        b_input_sizes_idx_1 = jfus->size[1];
        nz = jfus->size[0] * jfus->size[1];
        jfus->size[0] = 1;
        emxEnsureCapacity_real_T(jfus, nz);
        jfus_data = jfus->data;
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          jfus_data[i] /= (double)N;
        }

        b_floor(jfus);
        c_isMember(jfus, hmask);
        hmask_data = hmask->data;

        /*  which (h,i) regressions enter the threshold step */
        if (!o_prior_only) {
          input_sizes_idx_1 = hmask->size[1];
          c_input_sizes_idx_1 = 0;
          for (i = 0; i < input_sizes_idx_1; i++) {
            if (hmask_data[i]) {
              c_input_sizes_idx_1++;
            }
          }

          nz = r4->size[0] * r4->size[1];
          r4->size[0] = 1;
          r4->size[1] = c_input_sizes_idx_1;
          emxEnsureCapacity_int32_T(r4, nz);
          r6 = r4->data;
          nz = 0;
          for (gi = 0; gi < input_sizes_idx_1; gi++) {
            if (hmask_data[gi]) {
              r6[nz] = gi;
              nz++;
            }
          }

          nz = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          input_sizes_idx_1 = r4->size[1];
          jfus->size[1] = r4->size[1];
          emxEnsureCapacity_real_T(jfus, nz);
          jfus_data = jfus->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            if ((r6[i] < 0) || (r6[i] > logliks->size[1] - 1)) {
              rtDynamicBoundsError(r6[i], 0, logliks->size[1] - 1, &gq_emlrtBCI);
            }

            jfus_data[i] = logliks_data[r6[i]];
          }

          logprior += c_sum(jfus);
          nz = jfus->size[0] * jfus->size[1];
          jfus->size[0] = 1;
          jfus->size[1] = r4->size[1];
          emxEnsureCapacity_real_T(jfus, nz);
          jfus_data = jfus->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            if ((r6[i] < 0) || (r6[i] > logliks_star->size[1] - 1)) {
              rtDynamicBoundsError(r6[i], 0, logliks_star->size[1] - 1,
                                   &hq_emlrtBCI);
            }

            jfus_data[i] = logliks_star_data[r6[i]];
          }

          L_sc += c_sum(jfus);
        } else {
          /* the threshold is drawn from its prior alone, ignoring the data */
        }

        n_bh = b_rand();
        if ((n_bh < exp(L_sc - logprior)) && (infeasible == 0)) {
          accept++;
          threshold_vec = threshold_vec_star;
        }
      }

      if (((int)g < 1) || ((int)g > out->thresholdmm_all->size[0])) {
        rtDynamicBoundsError((int)g, 1, out->thresholdmm_all->size[0],
                             &xp_emlrtBCI);
      }

      out->thresholdmm_all->data[(int)g - 1] = threshold_vec;
    }

    if (g > o_N0) {
      n_bh = g - o_N0;
      if (n_bh != (int)floor(n_bh)) {
        rtIntegerError(n_bh, &ue_emlrtDCI);
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->irfmm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->irfmm->size[0], &yp_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->irfmm->size[1];
      tmp_size[1] = out->irfmm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &irfg->size[0], 2, &xd_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->irfmm->data[((int)n_bh + out->irfmm->size[0] * i) - 1] =
          irfg_data[i];
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->irfdiffmm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->irfdiffmm->size[0], &aq_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->irfdiffmm->size[1];
      tmp_size[1] = out->irfdiffmm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &irfdiffg->size[0], 2, &yd_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->irfdiffmm->data[((int)n_bh + out->irfdiffmm->size[0] * i) - 1] =
          irfdiffg_data[i];
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->corrmm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->corrmm->size[0], &bq_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->corrmm->size[1];
      tmp_size[1] = out->corrmm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &corrg->size[0], 2, &ae_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->corrmm->data[((int)n_bh + out->corrmm->size[0] * i) - 1] =
          corrg_data[i];
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->corr5mm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->corr5mm->size[0], &cq_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->corr5mm->size[1];
      tmp_size[1] = out->corr5mm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &corr5g->size[0], 2, &be_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->corr5mm->data[((int)n_bh + out->corr5mm->size[0] * i) - 1] =
          corr5g_data[i];
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->corr2mm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->corr2mm->size[0], &dq_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->corr2mm->size[1];
      tmp_size[1] = out->corr2mm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &corr2g->size[0], 2, &ce_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->corr2mm->data[((int)n_bh + out->corr2mm->size[0] * i) - 1] =
          corr2g_data[i];
      }

      if (((int)n_bh < 1) || ((int)n_bh > out->corrhmm->size[0])) {
        rtDynamicBoundsError((int)n_bh, 1, out->corrhmm->size[0], &eq_emlrtBCI);
      }

      tmp_size[0] = 1;
      nz = out->corrhmm->size[1];
      tmp_size[1] = out->corrhmm->size[1];
      rtSubAssignSizeCheck(&tmp_size[0], 2, &corrhg->size[0], 2, &de_emlrtECI);
      for (i = 0; i < nz; i++) {
        out->corrhmm->data[((int)n_bh + out->corrhmm->size[0] * i) - 1] =
          corrhg_data[i];
      }

      if (o_estimate_threshold) {
        if (((int)n_bh < 1) || ((int)n_bh > out->thresholdmm->size[0])) {
          rtDynamicBoundsError((int)n_bh, 1, out->thresholdmm->size[0],
                               &fq_emlrtBCI);
        }

        out->thresholdmm->data[(int)n_bh - 1] = threshold_vec;
      }
    }

    g++;
  }

  emxFree_real_T(&r5);
  emxFree_real_T(&b_betagl);
  emxFree_boolean_T(&b_zs);
  emxFree_int32_T(&r4);
  emxFree_real_T(&r3);
  emxFree_real_T(&sige2);
  emxFree_real_T(&prmtr_point_store);
  emxFree_boolean_T(&hmask);
  emxFree_real_T(&y_grid);
  emxFree_real_T(&fitted_grid);
  emxFree_real_T(&betag);
  emxFree_real_T(&betagl);
  emxFree_real_T(&F0_star);
  emxFree_real_T(&x);
  emxFree_real_T(&errors_hg);
  emxFree_real_T(&corrhg);
  emxFree_real_T(&corr2g);
  emxFree_real_T(&corr5g);
  emxFree_real_T(&corrg);
  emxFree_real_T(&irfg);
  emxFree_real_T(&irfdiffg);
  emxFree_real_T(&logliks_star);
  emxFree_real_T(&logliks);
  emxFree_real_T(&errors_star);
  emxFree_real_T(&y_shock1);
  emxFree_real_T(&y_shock0);
  emxFree_real_T(&y_star);
  emxFree_real_T(&F1_grid);
  emxFree_real_T(&F0_grid);
  emxFree_real_T(&F1);
  emxFree_real_T(&jfus);
  emxFree_real_T(&xb);
  emxFree_cell_wrap_21(&b0_m_base);
  emxFree_cell_wrap_0(&b0_v_base);
  emxFree_cell_wrap_21(&F1_base);
  emxFree_cell_wrap_21(&F0_base);
  emxFree_cell_wrap_0(&x_base);
  emxFree_uint32_T(&n_x_precomp);
  emxFree_cell_wrap_21(&y_base);
  emxFree_cell_wrap_0(&x_tail_regime);
  emxFree_cell_wrap_21(&fus_base);
  emxFree_cell_wrap_0(&U_xb);
  emxFree_cell_wrap_0(&x_raw_base);
  emxFree_real_T(&sig2_store);
  emxFree_real_T(&dummies_lag_store);
  emxFree_real_T(&leads_lag_store);
  emxFree_real_T(&prmtr_level_store);
  emxFree_real_T(&prmtr_lag_store);
  emxFree_real_T(&zs);

  /*  Posterior moments (equal-tailed bands, same as original scripts) */
  emxInit_real_T(&posterior_moments, 2);
  moments_fcn(out->irfmm, expl_temp.c_level, posterior_moments);
  zs_data = posterior_moments->data;
  b0_v_bh->size[0] = 0;
  b0_v_bh->size[1] = 0;
  x_other_lags->size[0] = 0;
  x_other_lags->size[1] = 0;
  xt->size[0] = 0;
  xt->size[1] = 0;
  Bayes_irfs_upper->size[0] = 0;
  Bayes_irfs_upper->size[1] = 0;
  for (h = 0; h < d_loop_ub; h++) {
    n_bh = (double)i4 * (double)h;
    L_sc = n_bh + (double)i4;
    if (n_bh + 1.0 > L_sc) {
      b_input_sizes_idx_1 = 0;
      nz = 0;
    } else {
      if (((int)(n_bh + 1.0) < 1) || ((int)(n_bh + 1.0) >
           posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(n_bh + 1.0), 1, posterior_moments->size[0],
                             &sq_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)(n_bh + 1.0) - 1;
      if (((int)L_sc < 1) || ((int)L_sc > posterior_moments->size[0])) {
        rtDynamicBoundsError((int)L_sc, 1, posterior_moments->size[0],
                             &tq_emlrtBCI);
      }

      nz = (int)L_sc;
    }

    if (posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, posterior_moments->size[1], &iq_emlrtBCI);
    }

    b_empty_non_axis_sizes = ((b0_v_bh->size[0] != 0) && (b0_v_bh->size[1] != 0));
    if (b_empty_non_axis_sizes) {
      b_loop_ub = b0_v_bh->size[0];
    } else {
      b_loop_ub = nz - b_input_sizes_idx_1;
      if (b_loop_ub == 0) {
        b_loop_ub = b0_v_bh->size[0];
        if (b0_v_bh->size[0] < 0) {
          b_loop_ub = 0;
        }
      }
    }

    if ((b0_v_bh->size[0] != b_loop_ub) && ((b0_v_bh->size[0] != 0) &&
         (b0_v_bh->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    input_sizes_idx_1 = nz - b_input_sizes_idx_1;
    if ((input_sizes_idx_1 != b_loop_ub) && (input_sizes_idx_1 != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (b_loop_ub == 0);
    if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
      c_input_sizes_idx_1 = b0_v_bh->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    acj0 = b_jfus->size[0];
    b_jfus->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_jfus, acj0);
    b_jfus_data = b_jfus->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_jfus_data[i] = zs_data[b_input_sizes_idx_1 + i];
    }

    nz = b_xt->size[0] * b_xt->size[1];
    b_xt->size[0] = b_loop_ub;
    input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_xt->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_xt, nz);
    fitted_grid_data = b_xt->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * i] = b0_v_bh_data[gi + b_loop_ub *
          i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * c_input_sizes_idx_1] =
          b_jfus_data[gi];
      }
    }

    acj0 = b0_v_bh->size[0] * b0_v_bh->size[1];
    b0_v_bh->size[0] = b_xt->size[0];
    b0_v_bh->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b0_v_bh, acj0);
    b0_v_bh_data = b0_v_bh->data;
    acj0 = b_xt->size[0] * b_xt->size[1];
    for (i = 0; i < acj0; i++) {
      b0_v_bh_data[i] = fitted_grid_data[i];
    }

    if (n_bh + 1.0 > L_sc) {
      b_input_sizes_idx_1 = 0;
      nz = 0;
    } else {
      if (((int)(n_bh + 1.0) < 1) || ((int)(n_bh + 1.0) >
           posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(n_bh + 1.0), 1, posterior_moments->size[0],
                             &qq_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)(n_bh + 1.0) - 1;
      if (((int)L_sc < 1) || ((int)L_sc > posterior_moments->size[0])) {
        rtDynamicBoundsError((int)L_sc, 1, posterior_moments->size[0],
                             &rq_emlrtBCI);
      }

      nz = (int)L_sc;
    }

    if (posterior_moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, posterior_moments->size[1], &jq_emlrtBCI);
    }

    b_empty_non_axis_sizes = ((x_other_lags->size[0] != 0) &&
      (x_other_lags->size[1] != 0));
    if (b_empty_non_axis_sizes) {
      c_input_sizes_idx_1 = x_other_lags->size[0];
    } else {
      c_input_sizes_idx_1 = nz - b_input_sizes_idx_1;
      if (c_input_sizes_idx_1 == 0) {
        c_input_sizes_idx_1 = x_other_lags->size[0];
        if (x_other_lags->size[0] < 0) {
          c_input_sizes_idx_1 = 0;
        }
      }
    }

    if ((x_other_lags->size[0] != c_input_sizes_idx_1) && ((x_other_lags->size[0]
          != 0) && (x_other_lags->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    input_sizes_idx_1 = nz - b_input_sizes_idx_1;
    if ((input_sizes_idx_1 != c_input_sizes_idx_1) && (input_sizes_idx_1 != 0))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
      b_loop_ub = x_other_lags->size[1];
    } else {
      b_loop_ub = 0;
    }

    if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    acj0 = b_jfus->size[0];
    b_jfus->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_jfus, acj0);
    b_jfus_data = b_jfus->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_jfus_data[i] = zs_data[(b_input_sizes_idx_1 + i) +
        posterior_moments->size[0] * 2];
    }

    nz = errors_g->size[0] * errors_g->size[1];
    errors_g->size[0] = c_input_sizes_idx_1;
    acj0 = b_loop_ub + sizes_idx_1;
    errors_g->size[1] = acj0;
    emxEnsureCapacity_real_T(errors_g, nz);
    errors_g_data = errors_g->data;
    for (i = 0; i < b_loop_ub; i++) {
      for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
        errors_g_data[gi + errors_g->size[0] * i] = x_other_lags_data[gi +
          c_input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (gi = 0; gi < c_input_sizes_idx_1; gi++) {
        errors_g_data[gi + errors_g->size[0] * b_loop_ub] = b_jfus_data[gi];
      }
    }

    input_sizes_idx_1 = x_other_lags->size[0] * x_other_lags->size[1];
    x_other_lags->size[0] = errors_g->size[0];
    x_other_lags->size[1] = acj0;
    emxEnsureCapacity_real_T(x_other_lags, input_sizes_idx_1);
    x_other_lags_data = x_other_lags->data;
    input_sizes_idx_1 = errors_g->size[0] * errors_g->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      x_other_lags_data[i] = errors_g_data[i];
    }

    if (n_bh + 1.0 > L_sc) {
      b_input_sizes_idx_1 = 0;
      nz = 0;
    } else {
      if (((int)(n_bh + 1.0) < 1) || ((int)(n_bh + 1.0) >
           posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(n_bh + 1.0), 1, posterior_moments->size[0],
                             &oq_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)(n_bh + 1.0) - 1;
      if (((int)L_sc < 1) || ((int)L_sc > posterior_moments->size[0])) {
        rtDynamicBoundsError((int)L_sc, 1, posterior_moments->size[0],
                             &pq_emlrtBCI);
      }

      nz = (int)L_sc;
    }

    if (posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, posterior_moments->size[1], &kq_emlrtBCI);
    }

    b_empty_non_axis_sizes = ((xt->size[0] != 0) && (xt->size[1] != 0));
    if (b_empty_non_axis_sizes) {
      b_loop_ub = xt->size[0];
    } else {
      b_loop_ub = nz - b_input_sizes_idx_1;
      if (b_loop_ub == 0) {
        b_loop_ub = xt->size[0];
        if (xt->size[0] < 0) {
          b_loop_ub = 0;
        }
      }
    }

    if ((xt->size[0] != b_loop_ub) && ((xt->size[0] != 0) && (xt->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    input_sizes_idx_1 = nz - b_input_sizes_idx_1;
    if ((input_sizes_idx_1 != b_loop_ub) && (input_sizes_idx_1 != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (b_loop_ub == 0);
    if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
      c_input_sizes_idx_1 = xt->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    acj0 = b_jfus->size[0];
    b_jfus->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_jfus, acj0);
    b_jfus_data = b_jfus->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_jfus_data[i] = zs_data[(b_input_sizes_idx_1 + i) +
        posterior_moments->size[0] * 3];
    }

    nz = b_xt->size[0] * b_xt->size[1];
    b_xt->size[0] = b_loop_ub;
    input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_xt->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_xt, nz);
    fitted_grid_data = b_xt->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * i] = xt_data[gi + b_loop_ub * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * c_input_sizes_idx_1] =
          b_jfus_data[gi];
      }
    }

    nz = xt->size[0] * xt->size[1];
    xt->size[0] = b_xt->size[0];
    xt->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(xt, nz);
    xt_data = xt->data;
    nz = b_xt->size[0] * b_xt->size[1];
    for (i = 0; i < nz; i++) {
      xt_data[i] = fitted_grid_data[i];
    }

    if (n_bh + 1.0 > L_sc) {
      b_input_sizes_idx_1 = 0;
      nz = 0;
    } else {
      if (((int)(n_bh + 1.0) < 1) || ((int)(n_bh + 1.0) >
           posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(n_bh + 1.0), 1, posterior_moments->size[0],
                             &mq_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)(n_bh + 1.0) - 1;
      if (((int)L_sc < 1) || ((int)L_sc > posterior_moments->size[0])) {
        rtDynamicBoundsError((int)L_sc, 1, posterior_moments->size[0],
                             &nq_emlrtBCI);
      }

      nz = (int)L_sc;
    }

    if (posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, posterior_moments->size[1], &lq_emlrtBCI);
    }

    b_empty_non_axis_sizes = ((Bayes_irfs_upper->size[0] != 0) &&
      (Bayes_irfs_upper->size[1] != 0));
    if (b_empty_non_axis_sizes) {
      b_loop_ub = Bayes_irfs_upper->size[0];
    } else {
      b_loop_ub = nz - b_input_sizes_idx_1;
      if (b_loop_ub == 0) {
        b_loop_ub = Bayes_irfs_upper->size[0];
        if (Bayes_irfs_upper->size[0] < 0) {
          b_loop_ub = 0;
        }
      }
    }

    if ((Bayes_irfs_upper->size[0] != b_loop_ub) && ((Bayes_irfs_upper->size[0]
          != 0) && (Bayes_irfs_upper->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    input_sizes_idx_1 = nz - b_input_sizes_idx_1;
    if ((input_sizes_idx_1 != b_loop_ub) && (input_sizes_idx_1 != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (b_loop_ub == 0);
    if (empty_non_axis_sizes || b_empty_non_axis_sizes) {
      c_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    acj0 = b_jfus->size[0];
    b_jfus->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_jfus, acj0);
    b_jfus_data = b_jfus->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_jfus_data[i] = zs_data[(b_input_sizes_idx_1 + i) +
        posterior_moments->size[0] * 4];
    }

    nz = b_xt->size[0] * b_xt->size[1];
    b_xt->size[0] = b_loop_ub;
    input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_xt->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_xt, nz);
    fitted_grid_data = b_xt->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * i] = Bayes_irfs_upper_data[gi +
          b_loop_ub * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (gi = 0; gi < b_loop_ub; gi++) {
        fitted_grid_data[gi + b_xt->size[0] * c_input_sizes_idx_1] =
          b_jfus_data[gi];
      }
    }

    nz = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
    Bayes_irfs_upper->size[0] = b_xt->size[0];
    Bayes_irfs_upper->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(Bayes_irfs_upper, nz);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    nz = b_xt->size[0] * b_xt->size[1];
    for (i = 0; i < nz; i++) {
      Bayes_irfs_upper_data[i] = fitted_grid_data[i];
    }
  }

  emxFree_real_T(&b_xt);
  emxFree_real_T(&b_jfus);
  emxFree_real_T(&posterior_moments);
  emxFree_real_T(&errors_g);
  out->accept = accept;
  if (use_grid) {
    out->threshold_grid_prob.size[0] = threshold_grid_prob_sum_size;
    for (i = 0; i < threshold_grid_prob_sum_size; i++) {
      out->threshold_grid_prob.data[i] = threshold_grid_prob_sum_data[i] /
        expl_temp.MM;
    }
  } else {
    out->threshold_grid.size[0] = 0;

    /* MATLAB Coder: same field order and type as above */
    out->threshold_grid_prob.size[0] = 0;
    out->threshold_grid_width.size[0] = 0;
    out->threshold_grid_p.size[0] = 0;
  }

  emxFreeStruct_struct_T8(&expl_temp);
  acj0 = b0_v_bh->size[1];
  nz = out->Bayes_irfs->size[0] * out->Bayes_irfs->size[1];
  out->Bayes_irfs->size[0] = b0_v_bh->size[1];
  input_sizes_idx_1 = b0_v_bh->size[0];
  out->Bayes_irfs->size[1] = b0_v_bh->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs, nz);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (gi = 0; gi < acj0; gi++) {
      out->Bayes_irfs->data[gi + out->Bayes_irfs->size[0] * i] = b0_v_bh_data[i
        + b0_v_bh->size[0] * gi];
    }
  }

  emxFree_real_T(&b0_v_bh);
  acj0 = x_other_lags->size[1];
  nz = out->Bayes_irfs_median->size[0] * out->Bayes_irfs_median->size[1];
  out->Bayes_irfs_median->size[0] = x_other_lags->size[1];
  input_sizes_idx_1 = x_other_lags->size[0];
  out->Bayes_irfs_median->size[1] = x_other_lags->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_median, nz);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (gi = 0; gi < acj0; gi++) {
      out->Bayes_irfs_median->data[gi + out->Bayes_irfs_median->size[0] * i] =
        x_other_lags_data[i + x_other_lags->size[0] * gi];
    }
  }

  emxFree_real_T(&x_other_lags);
  acj0 = xt->size[1];
  nz = out->Bayes_irfs_lower->size[0] * out->Bayes_irfs_lower->size[1];
  out->Bayes_irfs_lower->size[0] = xt->size[1];
  input_sizes_idx_1 = xt->size[0];
  out->Bayes_irfs_lower->size[1] = xt->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_lower, nz);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (gi = 0; gi < acj0; gi++) {
      out->Bayes_irfs_lower->data[gi + out->Bayes_irfs_lower->size[0] * i] =
        xt_data[i + xt->size[0] * gi];
    }
  }

  emxFree_real_T(&xt);
  acj0 = Bayes_irfs_upper->size[1];
  nz = out->Bayes_irfs_upper->size[0] * out->Bayes_irfs_upper->size[1];
  out->Bayes_irfs_upper->size[0] = Bayes_irfs_upper->size[1];
  input_sizes_idx_1 = Bayes_irfs_upper->size[0];
  out->Bayes_irfs_upper->size[1] = Bayes_irfs_upper->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_upper, nz);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (gi = 0; gi < acj0; gi++) {
      out->Bayes_irfs_upper->data[gi + out->Bayes_irfs_upper->size[0] * i] =
        Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * gi];
    }
  }

  emxFree_real_T(&Bayes_irfs_upper);
}

void binary_expand_op_44(emxArray_real_T *in1, const emxArray_real_T *in2, const
  emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in2_idx_0 = in2->size[0];
  if (in3->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in3->size[0];
  }

  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  b_loop_ub = in3->size[1];
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2_idx_0 != 1);
  in2_idx_0 = (in3->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = in2_data[i1 * stride_0_0] * in3_data[i1 *
        in2_idx_0 + in3->size[0] * i];
    }
  }
}

/* End of code generation (BLP_gibbs_regimes_core.c) */
