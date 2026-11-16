/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BLP_gibbs_linear_core.c
 *
 * Code generation for function 'BLP_gibbs_linear_core'
 *
 */

/* Include files */
#include "BLP_gibbs_linear_core.h"
#include "ARp_fcn.h"
#include "CLP_diff_fcn.h"
#include "CLP_fcn.h"
#include "GEN_BETA.h"
#include "GEN_SIG.h"
#include "abs.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "corrcoef.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "eye.h"
#include "indexShapeCheck.h"
#include "isequal.h"
#include "ismember.h"
#include "length.h"
#include "mldivide.h"
#include "mod.h"
#include "moments_fcn.h"
#include "ols_fcn.h"
#include "repelem.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "serial_correlation_pair_fcn.h"
#include "strcmp.h"
#include "sum.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Declarations */
static void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2, const
                    emxArray_real_T *in3);
static int binary_expand_op_11(double in1_data[], const double in2_data[], const
  int in2_size[2], const emxArray_real_T *in3, int in4);
static void binary_expand_op_13(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3);
static void binary_expand_op_15(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, double in4, const emxArray_real_T *in5, const
  emxArray_real_T *in6, double in7, const d_struct_T *in8, double in9, bool in10,
  const double in11_data[], const int in11_size[2]);
static void binary_expand_op_7(emxArray_real_T *in1, const d_struct_T *in2, int
  in3, int in4, int in5, int in6);
static double rt_roundd_snf(double u);

/* Function Definitions */
static void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2, const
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
    in1_data[i] = in2_data[i * stride_0_0] - in3_data[i * stride_1_0];
  }
}

static int binary_expand_op_11(double in1_data[], const double in2_data[], const
  int in2_size[2], const emxArray_real_T *in3, int in4)
{
  const double *in3_data;
  int i;
  int in1_size;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  if (in4 == 1) {
    in1_size = in2_size[1];
  } else {
    in1_size = in4;
  }

  stride_0_0 = (in2_size[1] != 1);
  stride_1_0 = (in4 != 1);
  for (i = 0; i < in1_size; i++) {
    in1_data[i] = in2_data[i * stride_0_0] + in3_data[i * stride_1_0];
  }

  return in1_size;
}

static void binary_expand_op_13(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3)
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
    b_in2_data[i] = in2_data[i * stride_0_0 + in2->size[0] * in3] - in1_data[i *
      stride_1_0];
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

static void binary_expand_op_15(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, double in4, const emxArray_real_T *in5, const
  emxArray_real_T *in6, double in7, const d_struct_T *in8, double in9, bool in10,
  const double in11_data[], const int in11_size[2])
{
  emxArray_real_T *c_in1;
  const double *in6_data;
  double *b_in1_data;
  double *in1_data;
  int b_in1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_1_0;
  in6_data = in6->data;
  in1_data = in1->data;
  b_in1 = in1->size[0];
  emxInit_real_T(&c_in1, 2);
  if (in6->size[0] == 1) {
    loop_ub = b_in1;
  } else {
    loop_ub = in6->size[0];
  }

  stride_1_0 = c_in1->size[0] * c_in1->size[1];
  c_in1->size[0] = loop_ub;
  b_loop_ub = in6->size[1];
  c_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(c_in1, stride_1_0);
  b_in1_data = c_in1->data;
  b_in1 = (b_in1 != 1);
  stride_1_0 = (in6->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + c_in1->size[0] * i] = in1_data[i1 * b_in1] * in6_data[i1 *
        stride_1_0 + in6->size[0] * i];
    }
  }

  GEN_BETA(in2, in3, in4, in5, c_in1, 1.0, 0.0, in7, in8->norm_sign.data,
           in8->norm_sign.size[0], in9, in10, in11_data, in11_size, in1);
  emxFree_real_T(&c_in1);
}

static void binary_expand_op_7(emxArray_real_T *in1, const d_struct_T *in2, int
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

static double rt_roundd_snf(double u)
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

void BLP_gibbs_linear_core(const emxArray_real_T *endogenous_variables, const
  emxArray_real_T *shock_series, const d_struct_T *opts, struct_T *out)
{
  static rtBoundsCheckInfo ab_emlrtBCI = { 914,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 954,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 1423,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 1409,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 1340,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ag_emlrtBCI = { 1292,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ah_emlrtBCI = { 1195,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ai_emlrtBCI = { 883,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo aj_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ak_emlrtBCI = { 1041,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo al_emlrtBCI = { 1461,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 902,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 971,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 1426,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 1409,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 1340,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bg_emlrtBCI = { 1249,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bh_emlrtBCI = { 1195,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bi_emlrtBCI = { 883,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bj_emlrtBCI = { 1051,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bk_emlrtBCI = { 1041,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bl_emlrtBCI = { 1462,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 902,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 1191,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 1426,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 1409,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 1336,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cg_emlrtBCI = { 1249,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ch_emlrtBCI = { 1192,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ci_emlrtBCI = { 881,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cj_emlrtBCI = { 1051,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ck_emlrtBCI = { 1041,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cl_emlrtBCI = { 1462,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 1192,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 1426,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 1409,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 1336,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dg_emlrtBCI = { 1249,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dh_emlrtBCI = { 1192,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo di_emlrtBCI = { 881,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dj_emlrtBCI = { 1051,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dk_emlrtBCI = { 1041,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dl_emlrtBCI = { 1462,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 1195,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 1426,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 1360,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 1336,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eg_emlrtBCI = { 1249,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eh_emlrtBCI = { 1192,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ei_emlrtBCI = { 881,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ej_emlrtBCI = { 1051,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ek_emlrtBCI = { 1039,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo el_emlrtBCI = { 1461,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 1196,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 1423,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 1358,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 1335,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fg_emlrtBCI = { 1248,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fh_emlrtBCI = { 1192,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fi_emlrtBCI = { 881,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fj_emlrtBCI = { 1053,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fk_emlrtBCI = { 1039,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fl_emlrtBCI = { 1461,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 1223,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 1423,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 1358,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 1335,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gg_emlrtBCI = { 1248,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gh_emlrtBCI = { 1191,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gi_emlrtBCI = { 1051,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gj_emlrtBCI = { 1053,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gk_emlrtBCI = { 1037,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gl_emlrtBCI = { 1460,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 1351,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 1329,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hg_emlrtBCI = { 1236,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hh_emlrtBCI = { 1191,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hi_emlrtBCI = { 1076,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hj_emlrtBCI = { 1053,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hk_emlrtBCI = { 1037,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hl_emlrtBCI = { 1460,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 1351,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 1326,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ig_emlrtBCI = { 1236,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ih_emlrtBCI = { 1191,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ii_emlrtBCI = { 1076,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ij_emlrtBCI = { 1053,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ik_emlrtBCI = { 828,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo il_emlrtBCI = { 1459,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 895,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 1236,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 1421,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 1353,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 1326,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jg_emlrtBCI = { 1236,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jh_emlrtBCI = { 1191,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ji_emlrtBCI = { 1072,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jj_emlrtBCI = { 1053,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jk_emlrtBCI = { 828,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jl_emlrtBCI = { 1459,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 895,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 1262,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 1421,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 1353,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 1325,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kg_emlrtBCI = { 1236,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kh_emlrtBCI = { 971,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ki_emlrtBCI = { 1072,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kj_emlrtBCI = { 1053,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kk_emlrtBCI = { 828,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kl_emlrtBCI = { 169,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 895,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 1263,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 1324,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 1324,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lg_emlrtBCI = { 1235,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lh_emlrtBCI = { 971,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo li_emlrtBCI = { 1072,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lj_emlrtBCI = { 1047,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lk_emlrtBCI = { 828,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ll_emlrtBCI = { 169,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo m_emlrtBCI = { 148,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 895,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 1268,/* lineNo */
    "prmtr_point_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 1324,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 1309,/* lineNo */
    "sign_restrictions",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mg_emlrtBCI = { 1235,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mh_emlrtBCI = { 971,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mi_emlrtBCI = { 1072,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mj_emlrtBCI = { 1047,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mk_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 828,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 897,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 1317,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 1419,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 1325,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 1270,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ng_emlrtBCI = { 1235,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nh_emlrtBCI = { 971,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ni_emlrtBCI = { 1072,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nj_emlrtBCI = { 1095,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nk_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 872,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 897,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 1318,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 1419,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 1326,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 1270,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo og_emlrtBCI = { 1238,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oh_emlrtBCI = { 971,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oi_emlrtBCI = { 1072,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oj_emlrtBCI = { 1095,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ok_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 877,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 1319,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 1419,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 1326,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 1290,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pg_emlrtBCI = { 1238,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ph_emlrtBCI = { 971,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pi_emlrtBCI = { 1070,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pj_emlrtBCI = { 1095,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pk_emlrtBCI = { 1432,/* lineNo */
    "corrhg",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 877,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 1348,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 1419,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 1328,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 1295,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qg_emlrtBCI = { 1238,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qh_emlrtBCI = { 928,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qi_emlrtBCI = { 1070,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qj_emlrtBCI = { 1106,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qk_emlrtBCI = { 1439,/* lineNo */
    "irfmm",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 895,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 1348,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 1415,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 1329,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 1295,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rg_emlrtBCI = { 1238,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rh_emlrtBCI = { 928,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ri_emlrtBCI = { 1058,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rj_emlrtBCI = { 1106,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rk_emlrtBCI = { 1441,/* lineNo */
    "irfdiffmm",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 916,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 1376,/* lineNo */
    "errors_hg",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 1415,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 1330,/* lineNo */
    "zj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sf_emlrtBCI = { 1295,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sg_emlrtBCI = { 1238,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sh_emlrtBCI = { 928,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo si_emlrtBCI = { 1058,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sj_emlrtBCI = { 1121,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sk_emlrtBCI = { 1443,/* lineNo */
    "corrmm",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 916,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 891,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 1381,/* lineNo */
    "corrg",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 1415,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 1331,/* lineNo */
    "xj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tf_emlrtBCI = { 1290,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tg_emlrtBCI = { 1196,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo th_emlrtBCI = { 885,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ti_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tj_emlrtBCI = { 1121,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tk_emlrtBCI = { 1444,/* lineNo */
    "corr5mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 891,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 1389,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 1415,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 1335,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uf_emlrtBCI = { 1290,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ug_emlrtBCI = { 1196,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uh_emlrtBCI = { 885,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ui_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uj_emlrtBCI = { 1121,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uk_emlrtBCI = { 1445,/* lineNo */
    "corr2mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 938,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 1389,/* lineNo */
    "thetag",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 1413,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 1335,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vf_emlrtBCI = { 1289,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vg_emlrtBCI = { 1196,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vh_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vi_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vj_emlrtBCI = { 1121,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vk_emlrtBCI = { 1446,/* lineNo */
    "corrhmm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 938,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 1409,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 1413,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 1336,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wf_emlrtBCI = { 1289,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wg_emlrtBCI = { 1196,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wh_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wi_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wj_emlrtBCI = { 1121,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wk_emlrtBCI = { 1447,/* lineNo */
    "thetamm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 938,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 1413,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 1410,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 1337,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xf_emlrtBCI = { 1292,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xg_emlrtBCI = { 1195,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xh_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xi_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xj_emlrtBCI = { 1041,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xk_emlrtBCI = { 1459,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 914,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 954,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 1421,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 1410,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 1337,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yf_emlrtBCI = { 1292,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yg_emlrtBCI = { 1195,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yh_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yi_emlrtBCI = { 1060,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yj_emlrtBCI = { 1041,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yk_emlrtBCI = { 1460,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 793,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 938,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ad_emlrtDCI = { 881,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ae_emlrtDCI = { 828,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo b_emlrtDCI = { 177,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 794,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 954,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bd_emlrtDCI = { 881,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo be_emlrtDCI = { 828,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo c_emlrtDCI = { 177,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 797,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cc_emlrtDCI = { 954,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cd_emlrtDCI = { 1037,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ce_emlrtDCI = { 830,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 179,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 799,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dc_emlrtDCI = { 1268,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dd_emlrtDCI = { 1037,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo de_emlrtDCI = { 1439,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 183,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 799,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ec_emlrtDCI = { 1279,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ed_emlrtDCI = { 1076,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ee_emlrtDCI = { 1458,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 189,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 802,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fc_emlrtDCI = { 1279,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fd_emlrtDCI = { 1072,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 189,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 802,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gc_emlrtDCI = { 1279,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gd_emlrtDCI = { 1072,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 189,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 802,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hc_emlrtDCI = { 1360,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hd_emlrtDCI = { 1070,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 189,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 809,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ic_emlrtDCI = { 1395,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo id_emlrtDCI = { 1058,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 809,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jc_emlrtDCI = { 1395,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jd_emlrtDCI = { 1060,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 877,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kc_emlrtDCI = { 1409,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kd_emlrtDCI = { 1060,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 881,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lc_emlrtDCI = { 1410,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ld_emlrtDCI = { 1051,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 881,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mc_emlrtDCI = { 1409,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo md_emlrtDCI = { 1051,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 202,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 916,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nc_emlrtDCI = { 1409,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nd_emlrtDCI = { 1053,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 202,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 916,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo oc_emlrtDCI = { 1324,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo od_emlrtDCI = { 1053,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 205,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 914,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pc_emlrtDCI = { 1336,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pd_emlrtDCI = { 1047,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 205,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 902,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qc_emlrtDCI = { 1335,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qd_emlrtDCI = { 1095,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 205,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 904,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rc_emlrtDCI = { 1295,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rd_emlrtDCI = { 1095,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 206,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 904,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sc_emlrtDCI = { 1295,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sd_emlrtDCI = { 1106,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 206,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tc_emlrtDCI = { 971,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo td_emlrtDCI = { 1106,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 206,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo uc_emlrtDCI = { 971,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ud_emlrtDCI = { 1121,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 897,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vc_emlrtDCI = { 928,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vd_emlrtDCI = { 1041,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 897,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wc_emlrtDCI = { 885,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wd_emlrtDCI = { 1041,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 891,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xc_emlrtDCI = { 885,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xd_emlrtDCI = { 1039,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 792,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 938,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yc_emlrtDCI = { 883,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yd_emlrtDCI = { 1037,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ab_emlrtECI = { -1,/* nDims */
    1376,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ac_emlrtECI = { 1,/* nDims */
    1121,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo b_emlrtECI = { 1,/* nDims */
    828,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bb_emlrtECI = { 1,/* nDims */
    1386,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bc_emlrtECI = { -1,/* nDims */
    1439,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo c_emlrtECI = { 1,/* nDims */
    877,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cb_emlrtECI = { -1,/* nDims */
    1395,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cc_emlrtECI = { -1,/* nDims */
    1441,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo d_emlrtECI = { 1,/* nDims */
    881,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { -1,/* nDims */
    1409,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo dc_emlrtECI = { -1,/* nDims */
    1443,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo e_emlrtECI = { 1,/* nDims */
    885,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { -1,/* nDims */
    1413,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ec_emlrtECI = { -1,/* nDims */
    1444,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo f_emlrtECI = { -1,/* nDims */
    885,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fb_emlrtECI = { -1,/* nDims */
    1415,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fc_emlrtECI = { -1,/* nDims */
    1445,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo g_emlrtECI = { 1,/* nDims */
    895,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gb_emlrtECI = { -1,/* nDims */
    1419,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gc_emlrtECI = { -1,/* nDims */
    1446,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo h_emlrtECI = { 1,/* nDims */
    916,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hb_emlrtECI = { 1,/* nDims */
    1421,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hc_emlrtECI = { -1,/* nDims */
    1447,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo i_emlrtECI = { -1,/* nDims */
    916,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ib_emlrtECI = { -1,/* nDims */
    1421,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo j_emlrtECI = { 1,/* nDims */
    897,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo jb_emlrtECI = { -1,/* nDims */
    1423,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo k_emlrtECI = { -1,/* nDims */
    897,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo kb_emlrtECI = { -1,/* nDims */
    1426,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
    971,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo lb_emlrtECI = { 1,/* nDims */
    1351,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo m_emlrtECI = { 1,/* nDims */
    971,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo mb_emlrtECI = { -1,/* nDims */
    1353,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { -1,/* nDims */
    1191,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo nb_emlrtECI = { 1,/* nDims */
    1326,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { -1,/* nDims */
    1192,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ob_emlrtECI = { -1,/* nDims */
    1335,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { -1,/* nDims */
    1195,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo pb_emlrtECI = { -1,/* nDims */
    1336,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { -1,/* nDims */
    1196,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo qb_emlrtECI = { 1,/* nDims */
    1337,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo r_emlrtECI = { -1,/* nDims */
    1235,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo rb_emlrtECI = { -1,/* nDims */
    1238,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo s_emlrtECI = { -1,/* nDims */
    1236,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo sb_emlrtECI = { 1,/* nDims */
    1041,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo t_emlrtECI = { -1,/* nDims */
    1248,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo tb_emlrtECI = { -1,/* nDims */
    1041,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo u_emlrtECI = { -1,/* nDims */
    1249,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ub_emlrtECI = { 1,/* nDims */
    1051,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo v_emlrtECI = { 1,/* nDims */
    1319,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo vb_emlrtECI = { 1,/* nDims */
    1072,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo w_emlrtECI = { 1,/* nDims */
    1348,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo wb_emlrtECI = { -1,/* nDims */
    1072,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo x_emlrtECI = { -1,/* nDims */
    1358,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo xb_emlrtECI = { 1,/* nDims */
    1053,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo y_emlrtECI = { 1,/* nDims */
    1374,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo yb_emlrtECI = { -1,/* nDims */
    1053,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  emxArray_boolean_T *b_shock_series;
  emxArray_boolean_T *r;
  emxArray_int32_T *r2;
  emxArray_int32_T *r4;
  emxArray_real_T b_vjb_data;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_median;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *a;
  emxArray_real_T *b0_m;
  emxArray_real_T *b0s1_m;
  emxArray_real_T *b0s1_mj;
  emxArray_real_T *b0s1_v;
  emxArray_real_T *b_betag1;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irfdiffg;
  emxArray_real_T *b_opts;
  emxArray_real_T *b_posterior_moments;
  emxArray_real_T *b_prmtr_lag_store;
  emxArray_real_T *betag;
  emxArray_real_T *betag1;
  emxArray_real_T *betag1j;
  emxArray_real_T *betagl;
  emxArray_real_T *betagl1;
  emxArray_real_T *betagl1j_tmp;
  emxArray_real_T *c_shock_series;
  emxArray_real_T *corr2g;
  emxArray_real_T *corr5g;
  emxArray_real_T *corrg;
  emxArray_real_T *corrhg;
  emxArray_real_T *d_shock_series;
  emxArray_real_T *errors_g;
  emxArray_real_T *errors_hg;
  emxArray_real_T *grp;
  emxArray_real_T *instrumented_variables;
  emxArray_real_T *irfdiffg;
  emxArray_real_T *irfg;
  emxArray_real_T *leads_lag_store;
  emxArray_real_T *norm_sign_z;
  emxArray_real_T *posterior_moments;
  emxArray_real_T *prmtr1_lag_store;
  emxArray_real_T *prmtr1_point_store;
  emxArray_real_T *prmtr_lag_store;
  emxArray_real_T *prmtr_level_store;
  emxArray_real_T *prmtr_point_store;
  emxArray_real_T *r1;
  emxArray_real_T *r3;
  emxArray_real_T *sige2;
  emxArray_real_T *thetag;
  emxArray_real_T *v;
  emxArray_real_T *x;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *y;
  emxArray_real_T *z;
  emxArray_real_T *z11;
  double b_tmp_data[25];
  double c_tmp_data[25];
  double d_tmp_data[5];
  double dv[2];
  double e_tmp_data[2];
  double f_tmp_data[2];
  const double *endogenous_variables_data;
  const double *shock_series_data;
  double CAPN;
  double N0;
  double base;
  double d;
  double d1;
  double d2;
  double d3;
  double d4;
  double errors_rows;
  double g;
  double gamma_lr;
  double group_size;
  double h;
  double h_max;
  double iv;
  double j;
  double jj;
  double l;
  double ld;
  double leads;
  double p_max;
  double peak;
  double ps;
  double sig2g1;
  double sign_lag;
  double smoothing;
  double trend;
  double vjb_data;
  double *Bayes_irfs_data;
  double *Bayes_irfs_lower_data;
  double *Bayes_irfs_median_data;
  double *Bayes_irfs_upper_data;
  double *b0_m_data;
  double *b0s1_m_data;
  double *b0s1_v_data;
  double *b_prmtr_lag_store_data;
  double *betag1_data;
  double *betag1j_data;
  double *betagl1_data;
  double *betagl1j_tmp_data;
  double *corr2g_data;
  double *corr5g_data;
  double *corrg_data;
  double *corrhg_data;
  double *errors_g_data;
  double *errors_hg_data;
  double *grp_data;
  double *instrumented_variables_data;
  double *irfdiffg_data;
  double *irfg_data;
  double *leads_lag_store_data;
  double *norm_sign_z_data;
  double *posterior_moments_data;
  double *prmtr1_lag_store_data;
  double *prmtr1_point_store_data;
  double *prmtr_lag_store_data;
  double *prmtr_level_store_data;
  double *prmtr_point_store_data;
  double *sige2_data;
  double *thetag_data;
  double *v_data;
  double *x_data;
  double *x_other_lags_data;
  double *y_data;
  double *z11_data;
  double *z_data;
  int input_sizes[2];
  int result[2];
  int sr_i_size[2];
  int vjb_size[2];
  int N;
  int T;
  int b_b0s1_m;
  int b_b0s1_v;
  int b_betagl1;
  int b_i;
  int b_input_sizes_idx_1;
  int b_loop_ub;
  int b_z;
  int c_b0s1_v;
  int c_i;
  int c_input_sizes_idx_1;
  int c_loop_ub;
  int d_i;
  int d_loop_ub;
  int e_loop_ub;
  int errors_rows_tmp;
  int f_loop_ub;
  int g_loop_ub;
  int h_loop_ub;
  int i;
  int i1;
  int i10;
  int i11;
  int i12;
  int i13;
  int i14;
  int i15;
  int i16;
  int i17;
  int i18;
  int i2;
  int i3;
  int i4;
  int i5;
  int i7;
  int i8;
  int i9;
  int i_loop_ub;
  int input_sizes_idx_1;
  int j_loop_ub = 0;
  int k;
  int k_loop_ub;
  int l_loop_ub;
  int loop_ub;
  int m;
  int m_loop_ub;
  int n_loop_ub;
  int sizes_idx_1;
  int *r7;
  bool tmp_data[5];
  bool bv[2];
  bool b;
  bool b1;
  bool empty_non_axis_sizes;
  bool prior_only;
  bool *b_shock_series_data;
  shock_series_data = shock_series->data;
  endogenous_variables_data = endogenous_variables->data;

  /* BLP_GIBBS_LINEAR_CORE  Function-ized Gibbs-sampling BLP core, refactored from */
  /*    BLP_Gibbs_linear_NZ_slow.m (Javed and Morley, "Diminishing Monetary Potency */
  /*    under Fiscal Dominance"). */
  /*  */
  /*    out = BLP_GIBBS_CORE(endogenous_variables, shock_series, opts) */
  /*  */
  /*    WHAT THIS IS: the sampling loop (Preliminaries through the end of the */
  /*    main Gibbs loop, plus the posterior-moments step) from */
  /*    BLP_Gibbs_linear_NZ_slow.m, cut out and wrapped in a function so it can be */
  /*    called repeatedly inside a Monte Carlo without reloading NZ data each */
  /*    time. Every line of actual sampling logic (the h/i/g loop structure, */
  /*    the construction of x and y at each horizon, the prior setup, the */
  /*    GEN_SIG/GEN_BETA calls, the smoothing-prior bookkeeping) is copied */
  /*    unchanged from the original script. Settings that were hardcoded at */
  /*    the top of the original script (p, h_max, iv, ld, ps, ac, leads, all */
  /*    the prior toggles) are now fields of `opts`, defaulting to the same */
  /*    values used in BLP_Gibbs_linear_NZ_slow.m so behavior is unchanged if you */
  /*    call this with N=4 NZ-shaped inputs and default opts. */
  /*  */
  /*    Inputs */
  /*      endogenous_variables : T x N matrix (N=1 for the univariate AR(8) */
  /*                              Monte Carlo) */
  /*      shock_series          : T x k matrix of observed shock(s) */
  /*      opts                  : struct of settings; see DEFAULTS below. */
  /*                              Any field you omit takes the value used in */
  /*                              BLP_Gibbs_linear_NZ.m's global settings. */
  /*  */
  /*    Output (struct) */
  /*      out.irfmm            : MM x (l*N*(h_max+1)) matrix of post-burn-in */
  /*                              IRF draws, same layout as the original */
  /*                              script's irfmm */
  /*      out.irfdiffmm         : same, for the change-in-IRF draws, if */
  /*                              opts.smoothing==1 (empty otherwise) */
  /*      out.Bayes_irfs        : (h_max+1) x (l*N) posterior mean IRF */
  /*      out.Bayes_irfs_lower  : (h_max+1) x (l*N) lower c_level credible bound */
  /*      out.Bayes_irfs_upper  : (h_max+1) x (l*N) upper c_level credible bound */
  /*      out.Bayes_irfs_median : (h_max+1) x (l*N) posterior median IRF */
  /*                              (added here; the original script only kept */
  /*                              mean/lower/upper in Bayes_irfs, but the */
  /*                              median is in posterior_moments column 3 */
  /*                              already computed by moments_fcn, just not */
  /*                              carried through to Bayes_irfs in the */
  /*                              original) */
  /*      out.corrmm/corr2mm/corr5mm : MM x N matrices of 1st-, 2nd- and 5th-order */
  /*                              residual serial correlation per draw, and */
  /*      out.corrhmm           : MM x (h_max+1) matrix of average absolute */
  /*                              cross-equation residual correlation per */
  /*                              draw at each horizon -- all computed inside */
  /*                              the loop in every version of the original */
  /*                              script, now surfaced so a wrapper can */
  /*                              reproduce its serial-correlation diagnostic */
  /*                              plots */
  /* MATLAB Coder: arrays grown in loops (no effect in MATLAB) */
  /*  Defaults -- same values as the global settings in BLP_Gibbs_linear_NZ.m */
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
  p_max = opts->p;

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
  h_max = opts->h_max;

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
  iv = opts->iv;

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
  ld = opts->ld;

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
  ps = opts->ps;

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
  trend = opts->trend;

  /* 1 (default) includes a linear time trend with the intercept in every LP regression; 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences) */
  if ((opts->ps == 1.0) && ((opts->ld != 1.0) || (opts->iv != 0.0))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  unused when iv==0,smoothing/Gibbs path, kept for CLP_fcn calls */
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
  leads = opts->leads;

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
  smoothing = opts->smoothing;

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
  gamma_lr = opts->gamma_lr;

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
  peak = opts->peak;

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
  base = opts->base;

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
  /* 1 (default) = the shock series is a proxy/instrument for the FIRST endogenous variable (e.g., the policy rate), so the impact prior centres that variable's impact response on norm_sign with lambda_impact, and normalization/IV are available; 0 = no proxied variable, so variable 1 gets the same weak impact prior (mean 0, lambda_impact_others) as all other variables and iv must be 0 */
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
  sign_lag = opts->sign_lag;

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
  /* N-by-1 vector, one entry per endogenous variable (in the column order of endogenous_variables): +1 = response must be non-negative, -1 = non-positive, 0 = unrestricted, for horizons h<=sign_lag. Signs are stated for a shock with norm_sign=+1 (e.g., a contractionary shock) and flip automatically for a shock with norm_sign=-1 (e.g., the expansionary side under sign_asymmetry). Leave empty to use the legacy NZ restrictions hard-coded in GEN_BETA.m (GDP and inflation fall, TWI appreciates, OCR unrestricted). */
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
  prior_only = opts->prior_only;

  /* true simulates every draw from the prior (GEN_BETA/GEN_SIG both ignore the data) instead of the data-conditioned posterior -- see GEN_BETA.m/GEN_SIG.m. Requires minnesota_variance==1 (a proper, non-degenerate prior on the residual variance); v0=0,d0=0 (the minnesota_variance==0 default) is an improper prior and will produce NaN/Inf draws here. */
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
  N0 = opts->N0;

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
  /* independent of verbose (which also gates other dumps in the *_replication.m scripts) -- always prints Gibbs-draw progress to the command window every print_every draws, diary-toggled below so it's never written into replication_results.txt while a diary log is active */
  CAPN = opts->N0 + opts->MM;

  /*  Derived sizes */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];
  if ((opts->proxy_first != 1.0) && (opts->iv == 1.0)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  if (opts->sign_restrictions.size[0] != 0) {
    if (opts->sign_restrictions.size[0] != endogenous_variables->size[1]) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    } else {
      input_sizes_idx_1 = isMember(opts->sign_restrictions.data,
        opts->sign_restrictions.size[0], tmp_data);
      for (i = 0; i < input_sizes_idx_1; i++) {
        tmp_data[i] = !tmp_data[i];
      }

      if (any(tmp_data, input_sizes_idx_1)) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
    }
  }

  k = shock_series->size[1];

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
  l = opts->l;

  /* number of instrumented variables -- defaults to k (one instrument per instrumented variable) unless opts.l overrides it, e.g. opts.l=1 for a "many instruments (k>1), one variable instrumented via control-function 2SLS" case. Must be threaded through from opts rather than re-derived as k unconditionally, so a run/case script's own local l override reaches this function. */
  group_size = (double)shock_series->size[1] / opts->l;

  /* number of raw shock_series/instrument columns grouped per instrumented variable ("side") -- 1 in the original designs (k==l: either l=k with one shock per side in the non-IV case, or l=1 with all k instruments jointly serving the single IV side); >1 when opts.l puts fewer sides than instrument columns, e.g. l=2 for the iv=1 & sign_asymmetry=true case with several instruments per sign. Assumes contiguous equal-sized groups: shock_series/z columns (m-1)*group_size+1 : m*group_size belong to side m (matches how a run/case script stacks [positive-part instruments, negative-part instruments] when both iv and sign_asymmetry are on). */
  emxInit_real_T(&norm_sign_z, 1);
  if (opts->l > 1.0) {
    if (opts->norm_sign.size[0] < 2) {
      rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &m_emlrtBCI);
    }

    result[1] = 2;
    indexShapeCheck(opts->norm_sign.size[0], result);
    repelem(opts->norm_sign.data, group_size, norm_sign_z);
    norm_sign_z_data = norm_sign_z->data;

    /* expands the per-side sign (length l) to one entry per raw instrument column (length k) for the IV prior mean below, which is indexed by instrument column rather than by side */
  } else {
    loop_ub = opts->norm_sign.size[0];
    input_sizes_idx_1 = norm_sign_z->size[0];
    norm_sign_z->size[0] = opts->norm_sign.size[0];
    emxEnsureCapacity_real_T(norm_sign_z, input_sizes_idx_1);
    norm_sign_z_data = norm_sign_z->data;
    for (i = 0; i < loop_ub; i++) {
      norm_sign_z_data[i] = opts->norm_sign.data[i];
    }

    /* l==1: a single side uses all k instruments jointly with no grouping, so norm_sign (length k, as opts.norm_sign already provides or defaults to) is used directly, unchanged from prior behavior */
  }

  /* MATLAB Coder: define arrays that are only assigned under option-dependent branches below (no effect in MATLAB) */
  emxInit_real_T(&prmtr1_point_store, 2);
  prmtr1_point_store_data = prmtr1_point_store->data;
  prmtr1_point_store->size[0] = 0;
  prmtr1_point_store->size[1] = 0;
  emxInit_real_T(&prmtr1_lag_store, 2);
  prmtr1_lag_store_data = prmtr1_lag_store->data;
  prmtr1_lag_store->size[0] = 0;
  prmtr1_lag_store->size[1] = 0;
  emxInit_real_T(&prmtr_level_store, 2);
  prmtr_level_store_data = prmtr_level_store->data;
  prmtr_level_store->size[0] = 0;
  prmtr_level_store->size[1] = 0;
  emxInit_real_T(&leads_lag_store, 2);
  leads_lag_store_data = leads_lag_store->data;
  leads_lag_store->size[0] = 0;
  leads_lag_store->size[1] = 0;
  out->irfdiffmm->size[0] = 0;
  out->irfdiffmm->size[1] = 0;
  emxInit_real_T(&irfdiffg, 2);
  irfdiffg_data = irfdiffg->data;
  irfdiffg->size[0] = 0;
  irfdiffg->size[1] = 0;
  emxInit_real_T(&betag1, 2);
  betag1_data = betag1->data;
  betag1->size[0] = 0;
  betag1->size[1] = 0;
  emxInit_real_T(&betagl1, 2);
  betagl1_data = betagl1->data;
  betagl1->size[0] = 0;
  betagl1->size[1] = 0;
  vjb_size[0] = 0;
  vjb_size[1] = 0;
  emxInit_real_T(&z, 2);
  z_data = z->data;
  z->size[0] = 0;
  z->size[1] = 0;
  emxInit_real_T(&z11, 2);
  z11_data = z11->data;
  z11->size[0] = 0;
  z11->size[1] = 0;
  emxInit_real_T(&b0s1_m, 1);
  b0s1_m_data = b0s1_m->data;
  b0s1_m->size[0] = 0;
  emxInit_real_T(&b0s1_v, 2);
  b0s1_v_data = b0s1_v->data;
  b0s1_v->size[0] = 0;
  b0s1_v->size[1] = 0;
  emxInit_real_T(&instrumented_variables, 2);
  instrumented_variables->size[1] = 0;

  /*  Classical LP for initial values (unnormalized point estimates only) */
  emxInit_real_T(&prmtr_point_store, 2);
  emxInit_real_T(&Bayes_irfs, 2);
  emxInit_real_T(&Bayes_irfs_median, 2);
  emxInit_real_T(&Bayes_irfs_lower, 2);
  CLP_fcn(endogenous_variables, opts->block_exogenous_controls, shock_series,
          opts->l, opts->dummies1, opts->dummies2, opts->norm_sign.data,
          opts->norm_sign.size[0], opts->iv, opts->h_max, opts->p, opts->ld,
          opts->leads, opts->ps, opts->trend, Bayes_irfs, Bayes_irfs_median,
          prmtr_point_store, Bayes_irfs_lower);
  Bayes_irfs_lower_data = Bayes_irfs_lower->data;
  prmtr_point_store_data = prmtr_point_store->data;
  Bayes_irfs_median_data = Bayes_irfs_median->data;
  if (opts->smoothing == 1.0) {
    CLP_diff_fcn(endogenous_variables, opts->block_exogenous_controls,
                 shock_series, opts->l, opts->dummies1, opts->dummies2,
                 opts->norm_sign.data, opts->norm_sign.size[0], opts->iv,
                 opts->h_max, opts->p, opts->ld, opts->leads, opts->ps,
                 opts->trend, Bayes_irfs, Bayes_irfs_median, prmtr_point_store,
                 Bayes_irfs_lower);
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    prmtr_point_store_data = prmtr_point_store->data;
    Bayes_irfs_median_data = Bayes_irfs_median->data;
  }

  emxInit_real_T(&Bayes_irfs_upper, 2);
  Bayes_irfs_upper_data = Bayes_irfs_upper->data;
  if (opts->iv == 1.0) {
    CLP_fcn(endogenous_variables, opts->block_exogenous_controls, shock_series,
            opts->l, opts->dummies1, opts->dummies2, opts->norm_sign.data,
            opts->norm_sign.size[0], 1.0, opts->h_max, opts->p, opts->ld,
            opts->leads, opts->ps, opts->trend, Bayes_irfs, Bayes_irfs_median,
            Bayes_irfs_lower, Bayes_irfs_upper);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    Bayes_irfs_median_data = Bayes_irfs_median->data;

    /* ps only affects the iv==0 branch of CLP_fcn, so this call's result (used only for the iv==1 first-stage seed b1) is unaffected by which ps is passed here */
    if (opts->l < 1.0) {
      loop_ub = 0;
    } else {
      if (Bayes_irfs_upper->size[1] < 1) {
        rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1], &kl_emlrtBCI);
      }

      if ((int)opts->l > Bayes_irfs_upper->size[1]) {
        rtDynamicBoundsError((int)opts->l, 1, Bayes_irfs_upper->size[1],
                             &ll_emlrtBCI);
      }

      loop_ub = (int)opts->l;
    }

    input_sizes_idx_1 = prmtr1_point_store->size[0] * prmtr1_point_store->size[1];
    prmtr1_point_store->size[0] = loop_ub;
    b_loop_ub = Bayes_irfs_upper->size[0];
    prmtr1_point_store->size[1] = Bayes_irfs_upper->size[0];
    emxEnsureCapacity_real_T(prmtr1_point_store, input_sizes_idx_1);
    prmtr1_point_store_data = prmtr1_point_store->data;
    for (i = 0; i < b_loop_ub; i++) {
      for (c_i = 0; c_i < loop_ub; c_i++) {
        prmtr1_point_store_data[c_i + prmtr1_point_store->size[0] * i] =
          Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * c_i];
      }
    }
  }

  emxInit_real_T(&sige2, 2);
  b_ARp_fcn(endogenous_variables, opts->dummies1, opts->dummies2, opts->ld,
            sige2, Bayes_irfs);
  Bayes_irfs_data = Bayes_irfs->data;
  sige2_data = sige2->data;

  /*  Storage */
  d = (double)endogenous_variables->size[1] * (opts->h_max + 1.0);
  if (!(d >= 0.0)) {
    rtNonNegativeError(d, &b_emlrtDCI);
  }

  b_i = (int)floor(d);
  if (d != b_i) {
    rtIntegerError(d, &c_emlrtDCI);
  }

  emxInit_real_T(&prmtr_lag_store, 2);
  c_loop_ub = (int)d;
  input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = c_loop_ub;
  d_loop_ub = prmtr_point_store->size[1];
  prmtr_lag_store->size[1] = prmtr_point_store->size[1];
  emxEnsureCapacity_real_T(prmtr_lag_store, input_sizes_idx_1);
  if (opts->iv == 1.0) {
    if (c_loop_ub != b_i) {
      rtIntegerError(d, &d_emlrtDCI);
    }

    b = ((d != 0.0) && (prmtr_point_store->size[1] != 0));
    empty_non_axis_sizes = (c_loop_ub == 0);
    if (empty_non_axis_sizes || b) {
      input_sizes[1] = prmtr_point_store->size[1];
    } else {
      input_sizes[1] = 0;
    }

    if (empty_non_axis_sizes || ((d != 0.0) && (opts->l != 0.0))) {
      sizes_idx_1 = (int)opts->l;
    } else {
      sizes_idx_1 = 0;
    }

    input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
    prmtr_lag_store->size[0] = c_loop_ub;
    prmtr_lag_store->size[1] = input_sizes[1] + sizes_idx_1;
    emxEnsureCapacity_real_T(prmtr_lag_store, input_sizes_idx_1);
    input_sizes_idx_1 = prmtr1_lag_store->size[0] * prmtr1_lag_store->size[1];
    prmtr1_lag_store->size[0] = (int)opts->l;
    prmtr1_lag_store->size[1] = prmtr1_point_store->size[1];
    emxEnsureCapacity_real_T(prmtr1_lag_store, input_sizes_idx_1);
    prmtr1_lag_store_data = prmtr1_lag_store->data;
    input_sizes_idx_1 = (int)opts->l * prmtr1_point_store->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      prmtr1_lag_store_data[i] = 0.0;
    }
  }

  if (c_loop_ub != b_i) {
    rtIntegerError(d, &e_emlrtDCI);
  }

  b = ((prmtr_lag_store->size[0] != 0) && (prmtr_lag_store->size[1] != 0));
  if (b) {
    b_input_sizes_idx_1 = prmtr_lag_store->size[0];
  } else if (d != 0.0) {
    b_input_sizes_idx_1 = c_loop_ub;
  } else {
    b_input_sizes_idx_1 = prmtr_lag_store->size[0];
    if (c_loop_ub > prmtr_lag_store->size[0]) {
      b_input_sizes_idx_1 = c_loop_ub;
    }
  }

  if ((prmtr_lag_store->size[0] != b_input_sizes_idx_1) &&
      ((prmtr_lag_store->size[0] != 0) && (prmtr_lag_store->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  if ((c_loop_ub != b_input_sizes_idx_1) && !(d == 0.0)) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
  if (empty_non_axis_sizes || b) {
    c_input_sizes_idx_1 = prmtr_lag_store->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }

  if (empty_non_axis_sizes || (d != 0.0)) {
    sizes_idx_1 = 1;
  } else {
    sizes_idx_1 = 0;
  }

  emxInit_real_T(&b_prmtr_lag_store, 2);
  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
  b_prmtr_lag_store->size[0] = b_input_sizes_idx_1;
  i1 = c_input_sizes_idx_1 + sizes_idx_1;
  b_prmtr_lag_store->size[1] = i1;
  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
  i2 = b_prmtr_lag_store->size[0];
  b_input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = b_prmtr_lag_store->size[0];
  prmtr_lag_store->size[1] = i1;
  emxEnsureCapacity_real_T(prmtr_lag_store, b_input_sizes_idx_1);
  prmtr_lag_store_data = prmtr_lag_store->data;
  b_loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    prmtr_lag_store_data[i] = 0.0;
  }

  if (opts->smoothing == 1.0) {
    loop_ub = prmtr_level_store->size[0] * prmtr_level_store->size[1];
    prmtr_level_store->size[0] = b_prmtr_lag_store->size[0];
    prmtr_level_store->size[1] = i1;
    emxEnsureCapacity_real_T(prmtr_level_store, loop_ub);
    prmtr_level_store_data = prmtr_level_store->data;
    for (i = 0; i < b_loop_ub; i++) {
      prmtr_level_store_data[i] = 0.0;
    }
  }

  if (opts->leads == 1.0) {
    jj = d * (double)shock_series->size[1];
    if (!(jj >= 0.0)) {
      rtNonNegativeError(jj, &f_emlrtDCI);
    }

    if (jj != (int)jj) {
      rtIntegerError(jj, &g_emlrtDCI);
    }

    sig2g1 = (double)shock_series->size[1] * opts->p;
    if (!(sig2g1 >= 0.0)) {
      rtNonNegativeError(sig2g1, &h_emlrtDCI);
    }

    if (sig2g1 != (int)floor(sig2g1)) {
      rtIntegerError(sig2g1, &i_emlrtDCI);
    }

    b_input_sizes_idx_1 = leads_lag_store->size[0] * leads_lag_store->size[1];
    leads_lag_store->size[0] = (int)jj;
    leads_lag_store->size[1] = (int)sig2g1;
    emxEnsureCapacity_real_T(leads_lag_store, b_input_sizes_idx_1);
    leads_lag_store_data = leads_lag_store->data;
    loop_ub = (int)jj * (int)sig2g1;
    for (i = 0; i < loop_ub; i++) {
      leads_lag_store_data[i] = 0.0;
    }
  }

  sum(opts->dummies1);
  sum(opts->dummies2);
  if (!(opts->MM >= 0.0)) {
    rtNonNegativeError(opts->MM, &j_emlrtDCI);
  }

  c_input_sizes_idx_1 = (int)floor(opts->MM);
  if (opts->MM != c_input_sizes_idx_1) {
    rtIntegerError(opts->MM, &k_emlrtDCI);
  }

  d1 = opts->l * (double)endogenous_variables->size[1];
  d2 = d1 * (opts->h_max + 1.0);
  if (!(d2 >= 0.0)) {
    rtNonNegativeError(d2, &l_emlrtDCI);
  }

  i3 = (int)floor(d2);
  if (d2 != i3) {
    rtIntegerError(d2, &m_emlrtDCI);
  }

  loop_ub = out->irfmm->size[0] * out->irfmm->size[1];
  input_sizes_idx_1 = (int)opts->MM;
  out->irfmm->size[0] = input_sizes_idx_1;
  e_loop_ub = (int)d2;
  out->irfmm->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(out->irfmm, loop_ub);
  loop_ub = input_sizes_idx_1 * e_loop_ub;
  for (i = 0; i < loop_ub; i++) {
    out->irfmm->data[i] = 0.0;
  }

  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(opts->MM, &n_emlrtDCI);
  }

  if (c_loop_ub != b_i) {
    rtIntegerError(d, &o_emlrtDCI);
  }

  loop_ub = out->corrmm->size[0] * out->corrmm->size[1];
  out->corrmm->size[0] = input_sizes_idx_1;
  out->corrmm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corrmm, loop_ub);
  b_loop_ub = input_sizes_idx_1 * c_loop_ub;
  for (i = 0; i < b_loop_ub; i++) {
    out->corrmm->data[i] = 0.0;
  }

  loop_ub = out->corr5mm->size[0] * out->corr5mm->size[1];
  out->corr5mm->size[0] = input_sizes_idx_1;
  out->corr5mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr5mm, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    out->corr5mm->data[i] = 0.0;
  }

  loop_ub = out->corr2mm->size[0] * out->corr2mm->size[1];
  out->corr2mm->size[0] = input_sizes_idx_1;
  out->corr2mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr2mm, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    out->corr2mm->data[i] = 0.0;
  }

  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(opts->MM, &p_emlrtDCI);
  }

  d3 = opts->h_max + 1.0;
  if (!(opts->h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(opts->h_max + 1.0, &q_emlrtDCI);
  }

  i4 = (int)floor(opts->h_max + 1.0);
  if (opts->h_max + 1.0 != i4) {
    rtIntegerError(opts->h_max + 1.0, &r_emlrtDCI);
  }

  loop_ub = out->corrhmm->size[0] * out->corrhmm->size[1];
  out->corrhmm->size[0] = input_sizes_idx_1;
  f_loop_ub = (int)(opts->h_max + 1.0);
  out->corrhmm->size[1] = (int)(opts->h_max + 1.0);
  emxEnsureCapacity_real_T(out->corrhmm, loop_ub);
  loop_ub = input_sizes_idx_1 * (int)(opts->h_max + 1.0);
  for (i = 0; i < loop_ub; i++) {
    out->corrhmm->data[i] = 0.0;
  }

  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(opts->MM, &s_emlrtDCI);
  }

  d4 = (double)endogenous_variables->size[1] * opts->h_max;
  if (!(d4 >= 0.0)) {
    rtNonNegativeError(d4, &t_emlrtDCI);
  }

  i5 = (int)floor(d4);
  if (d4 != i5) {
    rtIntegerError(d4, &u_emlrtDCI);
  }

  loop_ub = out->thetamm->size[0] * out->thetamm->size[1];
  out->thetamm->size[0] = input_sizes_idx_1;
  g_loop_ub = (int)d4;
  out->thetamm->size[1] = g_loop_ub;
  emxEnsureCapacity_real_T(out->thetamm, loop_ub);
  loop_ub = input_sizes_idx_1 * g_loop_ub;
  for (i = 0; i < loop_ub; i++) {
    out->thetamm->data[i] = 0.0;
  }

  /*  draws of theta_h (coefficient on the previous-horizon control), h=1..h_max, ac=1 */
  if (opts->smoothing == 1.0) {
    if (input_sizes_idx_1 != c_input_sizes_idx_1) {
      rtIntegerError(opts->MM, &v_emlrtDCI);
    }

    jj = (double)(shock_series->size[1] * endogenous_variables->size[1]) *
      (opts->h_max + 1.0);
    if (!(jj >= 0.0)) {
      rtNonNegativeError(jj, &w_emlrtDCI);
    }

    if (jj != (int)floor(jj)) {
      rtIntegerError(jj, &x_emlrtDCI);
    }

    loop_ub = out->irfdiffmm->size[0] * out->irfdiffmm->size[1];
    out->irfdiffmm->size[0] = input_sizes_idx_1;
    out->irfdiffmm->size[1] = (int)jj;
    emxEnsureCapacity_real_T(out->irfdiffmm, loop_ub);
    loop_ub = input_sizes_idx_1 * (int)jj;
    for (i = 0; i < loop_ub; i++) {
      out->irfdiffmm->data[i] = 0.0;
    }
  }

  /*  scc_origin (default 'same'): projection origin of the previous-horizon */
  /*    disturbance used as the serial correlation control when ld=1. 'same' uses */
  /*    eps^{(h-1)}_{t+h-1} from the same origin t, as in the paper. 'next' reproduces */
  /*    the code before November 2026, in which a storage offset meant that, with */
  /*    long differences only, the control was eps^{(h-1)}_{t+h} from origin t+1. */
  /*    Levels (ld=0) are unaffected: both settings give the same-origin control. */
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
  b_strcmp(bv);
  if (!c_any(bv)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  if ((opts->ld == 1.0) && c_strcmp(opts->scc_origin)) {
    b1 = true;
  } else {
    b1 = false;
  }

  /*  extra rows before the stored disturbances */
  /*  scc_control (default 'disturbance'): what is stored and used as the serial */
  /*    correlation control (ac=1 only). 'disturbance' = eps^{(h-1)}, the residual */
  /*    of the horizon h-1 regression INCLUDING its own control, as in the paper. */
  /*    'projection_error' = u^{(h-1)}, the residual EXCLUDING the control term */
  /*    (u = eps + theta*control), the alternative discussed in the footnote on */
  /*    controlling for the previous-horizon projection error. out.thetamm returns */
  /*    the draws of the coefficient theta_h on the previous-horizon control. */
  errors_rows_tmp = (opts->ld == 1.0);
  errors_rows = ((double)T - (double)errors_rows_tmp) + (double)b1;

  /*  'same': T rows; 'next' (legacy): T-(ld==1) */
  /*  Precompute the parts of x (and of y) that do not vary across draws */
  /*  */
  /*   For a given horizon h and variable i, the regressor matrix x is built */
  /*   from three pieces, in this column order: */
  /*     [ x_base{h+1,i}   -- shock/constant/trend/block-exog/endog-lags/ */
  /*                           controls/lagged-shock terms: built purely from */
  /*                           the input data, identical for every draw g */
  /*       <AC-control columns>  -- built from errors_g, genuinely differ by */
  /*                                 draw since they depend on this draw's own */
  /*                                 lower-horizon residuals */
  /*       x_tail{h+1,i}   -- leads of the shock + i-specific dummy columns: */
  /*                           again built purely from the input data, same */
  /*                           for every draw g ] */
  /*   and y is, before the smoothing adjustment (which IS draw-dependent), */
  /*   also the same for every draw: y_base{h+1,i}. */
  /* MATLAB Coder: generated code uses the equivalent inline path below (cell-array precompute is not supported for code generation) */
  /*  Precompute for iv==1 & ps==0 */
  /*  */
  /*   For iv==1, the second-stage regressor x_hat is [x, AC-control columns] */
  /*   where x = [instrumented_variables(window), const, trend, */
  /*   block-exog?, endog-lags, controls?, block-exog-lags?] followed by an */
  /*   l-column placeholder that gets overwritten every draw with v (the */
  /*   first-stage IV residuals -- the iv==1 analogue of the AC columns: */
  /*   genuinely draw-dependent, since it depends on this draw's own */
  /*   first-stage betag1). Everything else here -- instrumented_variables, */
  /*   x itself, z (built from x), and z11 (built from z, and never touched */
  /*   by the i-specific dummy columns that x_hat/z get) -- is built purely */
  /*   from fixed inputs (endogenous_variables, shock_series, norm_sign, */
  /*   block_exogenous_controls, controls, dummies1/2), so it is exactly as */
  /*   draw-invariant as x_base is for the non-iv case. This only covers */
  /*   ps==0 (see the note above precompute_x_ps below); iv==1 & ps==1 falls */
  /*   back to the original inline code. */
  /*  */
  /*   The first-stage IV regression itself (the i==1,h==0 special case */
  /*   further down, drawing betag1 fresh from x/z) is left untouched -- it */
  /*   only runs once per draw (not once per (h,i,draw)), so it is nowhere */
  /*   near the volume that makes the second-stage regressor construction */
  /*   worth precomputing. */
  /*  Precompute for ps==1 & iv==0 */
  /*  */
  /*   ps==1 (Piger-Stockwell's alternative controls) changes the lag */
  /*   structure of x: instead of appending all N variables' lags at each lag */
  /*   length j (interleaved with controls/block-exog/leads), it appends only */
  /*   the own-variable lagged DIFFERENCE at each j (and only when ld==1 -- */
  /*   faithfully reproduced as-is, including that ld==0 & ps==1 adds no */
  /*   endogenous-lag term at all, exactly like the original), while */
  /*   accumulating every OTHER variable's lagged LEVEL into x_other_lags */
  /*   across the whole lag loop and appending that block once at the end. */
  /*   None of that depends on the draw -- only on (h,i) and the fixed inputs */
  /*   -- so it precomputes the same way x_base does for ps==0. This only */
  /*   covers iv==0; ps==1 & iv==1 falls back to the original inline code. */
  /*  Main Gibbs loop (verbatim from BLP_Gibbs_linear_NZ_slow.m, g/h/i structure) */
  g = 1.0;
  emxInit_real_T(&errors_g, 2);
  emxInit_real_T(&v, 2);
  v_data = v->data;
  emxInit_real_T(&grp, 2);
  grp_data = grp->data;
  emxInit_real_T(&x_other_lags, 2);
  x_other_lags_data = x_other_lags->data;
  emxInit_real_T(&irfg, 1);
  emxInit_real_T(&corrg, 1);
  emxInit_real_T(&thetag, 1);
  emxInit_real_T(&corr5g, 1);
  emxInit_real_T(&corr2g, 1);
  emxInit_real_T(&corrhg, 1);
  emxInit_real_T(&errors_hg, 2);
  emxInit_real_T(&y, 1);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&b0_m, 1);
  emxInit_real_T(&betagl, 1);
  emxInit_real_T(&b0s1_mj, 1);
  emxInit_real_T(&betag1j, 1);
  emxInit_real_T(&betag, 1);
  emxInit_boolean_T(&r, 1);
  emxInit_real_T(&r1, 2);
  emxInit_int32_T(&r2, 1);
  emxInit_real_T(&r3, 2);
  emxInit_int32_T(&r4, 1);
  emxInit_real_T(&a, 2);
  emxInit_real_T(&betagl1j_tmp, 1);
  emxInit_real_T(&b_irfdiffg, 2);
  emxInit_real_T(&posterior_moments, 1);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_real_T(&d_shock_series, 2);
  emxInit_real_T(&b_opts, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&b_betag1, 2);
  while (g <= CAPN) {
    if (b_mod(g, opts->print_every) == 0.0) {
      /* MATLAB Coder only (web tool progress bar); MATLAB runs the else branch below unchanged */
      if (g < 2.147483648E+9) {
        loop_ub = (int)g;
      } else {
        loop_ub = MAX_int32_T;
      }

      jj = rt_roundd_snf(CAPN);
      if (jj < 2.147483648E+9) {
        b_loop_ub = (int)jj;
      } else {
        b_loop_ub = MAX_int32_T;
      }

      blp_progress(loop_ub, b_loop_ub);
    }

    x_other_lags->size[0] = 0;
    x_other_lags->size[1] = 0;
    if (e_loop_ub != i3) {
      rtIntegerError(d2, &y_emlrtDCI);
    }

    loop_ub = irfg->size[0];
    irfg->size[0] = e_loop_ub;
    emxEnsureCapacity_real_T(irfg, loop_ub);
    irfg_data = irfg->data;
    if (e_loop_ub != i3) {
      rtIntegerError(d2, &y_emlrtDCI);
    }

    for (i = 0; i < e_loop_ub; i++) {
      irfg_data[i] = 0.0;
    }

    if (c_loop_ub != b_i) {
      rtIntegerError(d, &ab_emlrtDCI);
    }

    loop_ub = corrg->size[0];
    corrg->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corrg, loop_ub);
    corrg_data = corrg->data;
    if (c_loop_ub != b_i) {
      rtIntegerError(d, &ab_emlrtDCI);
    }

    for (i = 0; i < c_loop_ub; i++) {
      corrg_data[i] = 0.0;
    }

    if (g_loop_ub != i5) {
      rtIntegerError(d4, &bb_emlrtDCI);
    }

    loop_ub = thetag->size[0];
    thetag->size[0] = g_loop_ub;
    emxEnsureCapacity_real_T(thetag, loop_ub);
    thetag_data = thetag->data;
    if (g_loop_ub != i5) {
      rtIntegerError(d4, &bb_emlrtDCI);
    }

    for (i = 0; i < g_loop_ub; i++) {
      thetag_data[i] = 0.0;
    }

    loop_ub = corr5g->size[0];
    corr5g->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corr5g, loop_ub);
    corr5g_data = corr5g->data;
    for (i = 0; i < c_loop_ub; i++) {
      corr5g_data[i] = 0.0;
    }

    loop_ub = corr2g->size[0];
    corr2g->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corr2g, loop_ub);
    corr2g_data = corr2g->data;
    for (i = 0; i < c_loop_ub; i++) {
      corr2g_data[i] = 0.0;
    }

    if (d3 != i4) {
      rtIntegerError(d3, &cb_emlrtDCI);
    }

    loop_ub = corrhg->size[0];
    corrhg->size[0] = f_loop_ub;
    emxEnsureCapacity_real_T(corrhg, loop_ub);
    corrhg_data = corrhg->data;
    if ((int)d3 != i4) {
      rtIntegerError(d3, &cb_emlrtDCI);
    }

    for (i = 0; i < f_loop_ub; i++) {
      corrhg_data[i] = 0.0;
    }

    if (smoothing == 1.0) {
      jj = (double)(k * N) * (h_max + 1.0);
      if (!(jj >= 0.0)) {
        rtNonNegativeError(jj, &db_emlrtDCI);
      }

      if (jj != (int)floor(jj)) {
        rtIntegerError(jj, &eb_emlrtDCI);
      }

      b_loop_ub = (int)jj;
      loop_ub = irfdiffg->size[0] * irfdiffg->size[1];
      irfdiffg->size[0] = (int)jj;
      irfdiffg->size[1] = 1;
      emxEnsureCapacity_real_T(irfdiffg, loop_ub);
      irfdiffg_data = irfdiffg->data;
      for (i = 0; i < b_loop_ub; i++) {
        irfdiffg_data[i] = 0.0;
      }
    }

    if (!(errors_rows >= 0.0)) {
      rtNonNegativeError(-1.0, &fb_emlrtDCI);
    }

    if (errors_rows != (int)errors_rows) {
      rtIntegerError(errors_rows, &gb_emlrtDCI);
    }

    if (c_loop_ub != b_i) {
      rtIntegerError(d, &hb_emlrtDCI);
    }

    h_loop_ub = (int)errors_rows;
    loop_ub = errors_g->size[0] * errors_g->size[1];
    errors_g->size[0] = (int)errors_rows;
    errors_g->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(errors_g, loop_ub);
    errors_g_data = errors_g->data;
    loop_ub = (int)errors_rows * c_loop_ub;
    for (i = 0; i < loop_ub; i++) {
      errors_g_data[i] = 0.0;
    }

    for (h = 0.0; h <= h_max; h++) {
      sig2g1 = ((double)T - (p_max + (double)errors_rows_tmp)) - h;
      if (!(sig2g1 >= 0.0)) {
        rtNonNegativeError(sig2g1, &ib_emlrtDCI);
      }

      if (sig2g1 != (int)floor(sig2g1)) {
        rtIntegerError(sig2g1, &jb_emlrtDCI);
      }

      i_loop_ub = (int)sig2g1;
      loop_ub = errors_hg->size[0] * errors_hg->size[1];
      errors_hg->size[0] = (int)sig2g1;
      errors_hg->size[1] = N;
      emxEnsureCapacity_real_T(errors_hg, loop_ub);
      errors_hg_data = errors_hg->data;
      loop_ub = (int)sig2g1 * N;
      for (i = 0; i < loop_ub; i++) {
        errors_hg_data[i] = 0.0;
      }

      for (d_i = 1; d_i <= N; d_i++) {
        __m128d r5;
        __m128d r6;
        double corr_pair[3];
        double d0;
        double p;
        double sr_first_data;
        int b_b;
        int d_input_sizes_idx_1;
        int e_input_sizes_idx_1;
        int f_input_sizes_idx_1;
        int g_input_sizes_idx_1;
        int i6;
        int n_xnd;
        p = p_max;
        if (ld == 1.0) {
          p = p_max + 1.0;
          jj = ((p_max + 1.0) + 1.0) + h;
          if (jj > T) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (jj != (int)floor(jj)) {
              rtIntegerError(jj, &be_emlrtDCI);
            }

            if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)jj, 1, endogenous_variables->size[0],
                                   &kk_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)jj - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &lk_emlrtBCI);
            }

            loop_ub = T;
          }

          jj = ((double)T - h) - 1.0;
          if (((p_max + 1.0) + 1.0) - 1.0 > jj) {
            b_input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (((p_max + 1.0) + 1.0) - 1.0 != (int)floor(((p_max + 1.0) + 1.0)
                 - 1.0)) {
              rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &ae_emlrtDCI);
            }

            if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) || ((int)(((p_max + 1.0)
                   + 1.0) - 1.0) > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                   endogenous_variables->size[0], &ik_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
            if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)jj, 1, endogenous_variables->size[0],
                                   &jk_emlrtBCI);
            }

            b_loop_ub = (int)jj;
          }

          if (d_i > N) {
            rtDynamicBoundsError(d_i, 1, N, &n_emlrtBCI);
          }

          d_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
          input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
          if ((d_input_sizes_idx_1 != input_sizes_idx_1) &&
              ((d_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, input_sizes_idx_1,
              &b_emlrtECI);
          }

          if (d_input_sizes_idx_1 == input_sizes_idx_1) {
            loop_ub = y->size[0];
            y->size[0] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(y, loop_ub);
            y_data = y->data;
            loop_ub = (d_input_sizes_idx_1 / 2) << 1;
            b_loop_ub = loop_ub - 2;
            for (i = 0; i <= b_loop_ub; i += 2) {
              _mm_storeu_pd(&y_data[i], _mm_sub_pd(_mm_loadu_pd
                (&endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                 endogenous_variables->size[0] * (d_i - 1)]), _mm_loadu_pd
                (&endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                 endogenous_variables->size[0] * (d_i - 1)])));
            }

            for (i = loop_ub; i < d_input_sizes_idx_1; i++) {
              y_data[i] = endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                endogenous_variables->size[0] * (d_i - 1)] -
                endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                endogenous_variables->size[0] * (d_i - 1)];
            }
          } else {
            binary_expand_op_9(y, endogenous_variables, c_input_sizes_idx_1,
                               loop_ub, d_i, b_input_sizes_idx_1, b_loop_ub);
            y_data = y->data;
          }
        } else {
          sig2g1 = (p_max + 1.0) + h;
          if (sig2g1 > T) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (sig2g1 != (int)floor(sig2g1)) {
              rtIntegerError(sig2g1, &ce_emlrtDCI);
            }

            if (((int)sig2g1 < 1) || ((int)sig2g1 > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)sig2g1, 1, endogenous_variables->size[0],
                                   &nk_emlrtBCI);
            }

            input_sizes_idx_1 = (int)sig2g1 - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &ok_emlrtBCI);
            }

            loop_ub = T;
          }

          if (d_i > N) {
            rtDynamicBoundsError(d_i, 1, N, &mk_emlrtBCI);
          }

          b_loop_ub = loop_ub - input_sizes_idx_1;
          loop_ub = y->size[0];
          y->size[0] = b_loop_ub;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (i = 0; i < b_loop_ub; i++) {
            y_data[i] = endogenous_variables_data[(input_sizes_idx_1 + i) +
              endogenous_variables->size[0] * (d_i - 1)];
          }
        }

        if (iv == 1.0) {
          signed char h_input_sizes_idx_1;
          bool b2;
          if (N < 1) {
            rtDynamicBoundsError(1, 1, N, &o_emlrtBCI);
          }

          jj = opts->norm_sign.data[0];
          n_xnd = endogenous_variables->size[0];
          loop_ub = betag1j->size[0];
          betag1j->size[0] = endogenous_variables->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          e_input_sizes_idx_1 = (endogenous_variables->size[0] / 2) << 1;
          loop_ub = e_input_sizes_idx_1 - 2;
          for (i = 0; i <= loop_ub; i += 2) {
            _mm_storeu_pd(&betag1j_data[i], _mm_mul_pd(_mm_set1_pd(jj),
              _mm_loadu_pd(&endogenous_variables_data[i])));
          }

          for (i = e_input_sizes_idx_1; i < n_xnd; i++) {
            betag1j_data[i] = jj * endogenous_variables_data[i];
          }

          b_loop_ub = betag1j->size[0];
          loop_ub = instrumented_variables->size[0] *
            instrumented_variables->size[1];
          instrumented_variables->size[0] = betag1j->size[0];
          instrumented_variables->size[1] = 1;
          emxEnsureCapacity_real_T(instrumented_variables, loop_ub);
          instrumented_variables_data = instrumented_variables->data;
          for (i = 0; i < b_loop_ub; i++) {
            instrumented_variables_data[i] = betag1j_data[i];
          }

          if (l > 1.0) {
            instrumented_variables->size[0] = 0;
            instrumented_variables->size[1] = 0;
            d_input_sizes_idx_1 = e_input_sizes_idx_1 - 2;
            for (m = 0; m < 2; m++) {
              sig2g1 = (((double)m + 1.0) - 1.0) * group_size + 1.0;
              jj = ((double)m + 1.0) * group_size;
              if (rtIsNaN(sig2g1) || rtIsNaN(jj)) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                grp->size[1] = 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                grp_data[0] = rtNaN;
              } else if (jj < sig2g1) {
                grp->size[0] = 1;
                grp->size[1] = 0;
              } else if ((rtIsInf(sig2g1) || rtIsInf(jj)) && (sig2g1 == jj)) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                grp->size[1] = 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                grp_data[0] = rtNaN;
              } else if (floor(sig2g1) == sig2g1) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                input_sizes_idx_1 = (int)(jj - sig2g1);
                grp->size[1] = input_sizes_idx_1 + 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                loop_ub = ((input_sizes_idx_1 + 1) / 2) << 1;
                b_loop_ub = loop_ub - 2;
                for (i = 0; i <= b_loop_ub; i += 2) {
                  dv[0] = i;
                  dv[1] = i + 1;
                  r5 = _mm_loadu_pd(&dv[0]);
                  _mm_storeu_pd(&grp_data[i], _mm_add_pd(_mm_set1_pd(sig2g1), r5));
                }

                for (i = loop_ub; i <= input_sizes_idx_1; i++) {
                  grp_data[i] = sig2g1 + (double)i;
                }
              } else {
                eml_float_colon(sig2g1, jj, grp);
                grp_data = grp->data;
              }

              /* side m's own group of instrument columns within shock_series */
              if (m + 1 > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(m + 1, 1, opts->norm_sign.size[0],
                                     &p_emlrtBCI);
              }

              jj = opts->norm_sign.data[m];
              loop_ub = betag1j->size[0];
              betag1j->size[0] = n_xnd;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (i = 0; i <= d_input_sizes_idx_1; i += 2) {
                _mm_storeu_pd(&betag1j_data[i], _mm_mul_pd(_mm_set1_pd(jj),
                  _mm_loadu_pd(&endogenous_variables_data[i])));
              }

              for (i = e_input_sizes_idx_1; i < n_xnd; i++) {
                betag1j_data[i] = jj * endogenous_variables_data[i];
              }

              b_loop_ub = shock_series->size[0];
              loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
              b_shock_series->size[0] = shock_series->size[0];
              c_input_sizes_idx_1 = grp->size[1];
              b_shock_series->size[1] = grp->size[1];
              emxEnsureCapacity_boolean_T(b_shock_series, loop_ub);
              b_shock_series_data = b_shock_series->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  if (grp_data[i] != (int)floor(grp_data[i])) {
                    rtIntegerError(grp_data[i], &kb_emlrtDCI);
                  }

                  loop_ub = (int)grp_data[i];
                  if ((loop_ub < 1) || (loop_ub > k)) {
                    rtDynamicBoundsError(loop_ub, 1, k, &q_emlrtBCI);
                  }

                  b_shock_series_data[c_i + b_shock_series->size[0] * i] =
                    (shock_series_data[c_i + shock_series->size[0] * (loop_ub -
                      1)] > 0.0);
                }
              }

              b_any(b_shock_series, r);
              b_shock_series_data = r->data;
              loop_ub = betag1j->size[0];
              if ((betag1j->size[0] != r->size[0]) && ((betag1j->size[0] != 1) &&
                   (r->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(betag1j->size[0], r->size[0],
                  &c_emlrtECI);
              }

              if (betag1j->size[0] == r->size[0]) {
                for (i = 0; i < loop_ub; i++) {
                  betag1j_data[i] *= (double)b_shock_series_data[i];
                }
              } else {
                binary_expand_op_6(betag1j, r);
                betag1j_data = betag1j->data;
              }

              b = ((instrumented_variables->size[0] != 0) &&
                   (instrumented_variables->size[1] != 0));
              if (b) {
                b_loop_ub = instrumented_variables->size[0];
              } else if (betag1j->size[0] != 0) {
                b_loop_ub = betag1j->size[0];
              } else {
                b_loop_ub = instrumented_variables->size[0];
              }

              if ((instrumented_variables->size[0] != b_loop_ub) &&
                  ((instrumented_variables->size[0] != 0) &&
                   (instrumented_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = instrumented_variables->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                input_sizes_idx_1 = 1;
              } else {
                input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_input_sizes_idx_1 = c_input_sizes_idx_1 + input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    instrumented_variables_data[c_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[c_i];
                }
              }

              loop_ub = instrumented_variables->size[0] *
                instrumented_variables->size[1];
              instrumented_variables->size[0] = b_prmtr_lag_store->size[0];
              instrumented_variables->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(instrumented_variables, loop_ub);
              instrumented_variables_data = instrumented_variables->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                instrumented_variables_data[i] = b_prmtr_lag_store_data[i];
              }

              /* any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times */
            }
          }

          sr_first_data = (double)T - h;
          if (p + 1.0 > sr_first_data) {
            f_input_sizes_idx_1 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &bd_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   instrumented_variables->size[0], &ei_emlrtBCI);
            }

            f_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1,
                                   instrumented_variables->size[0], &fi_emlrtBCI);
            }

            input_sizes_idx_1 = (int)sr_first_data;
          }

          if (p > sr_first_data - 1.0) {
            e_input_sizes_idx_1 = 0;
            b_input_sizes_idx_1 = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &ad_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                   &ci_emlrtBCI);
            }

            e_input_sizes_idx_1 = (int)p - 1;
            if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                   instrumented_variables->size[0], &di_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
          }

          g_input_sizes_idx_1 = input_sizes_idx_1 - f_input_sizes_idx_1;
          d_input_sizes_idx_1 = b_input_sizes_idx_1 - e_input_sizes_idx_1;
          if ((g_input_sizes_idx_1 != d_input_sizes_idx_1) &&
              ((g_input_sizes_idx_1 != 1) && (d_input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(g_input_sizes_idx_1, d_input_sizes_idx_1,
              &d_emlrtECI);
          }

          jj = ((double)T - p) - h;
          if (jj < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(jj - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(jj - 1.0);
            b_loop_ub = (((int)(jj - 1.0) + 1) / 2) << 1;
            c_input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= c_input_sizes_idx_1; i += 2) {
              dv[0] = i;
              dv[1] = i + 1;
              r5 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&grp_data[i], _mm_add_pd(r5, _mm_set1_pd(1.0)));
            }

            for (i = b_loop_ub; i <= loop_ub; i++) {
              grp_data[i] = (double)i + 1.0;
            }
          }

          if (g_input_sizes_idx_1 == d_input_sizes_idx_1) {
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = g_input_sizes_idx_1;
            c_input_sizes_idx_1 = instrumented_variables->size[1];
            Bayes_irfs->size[1] = instrumented_variables->size[1];
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              loop_ub = (g_input_sizes_idx_1 / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                r5 = _mm_loadu_pd(&instrumented_variables_data
                                  [(f_input_sizes_idx_1 + c_i) +
                                  instrumented_variables->size[0] * i]);
                r6 = _mm_loadu_pd(&instrumented_variables_data
                                  [(e_input_sizes_idx_1 + c_i) +
                                  instrumented_variables->size[0] * i]);
                _mm_storeu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i],
                              _mm_sub_pd(r5, r6));
              }

              for (c_i = loop_ub; c_i < g_input_sizes_idx_1; c_i++) {
                Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i] =
                  instrumented_variables_data[(f_input_sizes_idx_1 + c_i) +
                  instrumented_variables->size[0] * i] -
                  instrumented_variables_data[(e_input_sizes_idx_1 + c_i) +
                  instrumented_variables->size[0] * i];
              }
            }
          } else {
            binary_expand_op_10(Bayes_irfs, instrumented_variables,
                                f_input_sizes_idx_1, input_sizes_idx_1,
                                e_input_sizes_idx_1, b_input_sizes_idx_1);
            Bayes_irfs_data = Bayes_irfs->data;
          }

          if (!(jj >= 0.0)) {
            rtNonNegativeError(jj, &lb_emlrtDCI);
          }

          if (jj != (int)floor(jj)) {
            rtIntegerError(jj, &mb_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (i = 0; i < b_loop_ub; i++) {
            posterior_moments_data[i] = grp_data[i];
          }

          repmat(posterior_moments, trend, Bayes_irfs_median);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          b = ((Bayes_irfs->size[0] != 0) && (Bayes_irfs->size[1] != 0));
          if (b) {
            b_loop_ub = Bayes_irfs->size[0];
          } else if ((int)jj != 0) {
            b_loop_ub = (int)jj;
          } else if ((Bayes_irfs_median->size[0] != 0) &&
                     (Bayes_irfs_median->size[1] != 0)) {
            b_loop_ub = Bayes_irfs_median->size[0];
          } else {
            b_loop_ub = Bayes_irfs->size[0];
            if ((int)jj > Bayes_irfs->size[0]) {
              b_loop_ub = (int)jj;
            }

            if (Bayes_irfs_median->size[0] > b_loop_ub) {
              b_loop_ub = Bayes_irfs_median->size[0];
            }
          }

          if ((Bayes_irfs->size[0] != b_loop_ub) && ((Bayes_irfs->size[0] != 0) &&
               (Bayes_irfs->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)jj != b_loop_ub) && ((int)jj != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((Bayes_irfs_median->size[0] != b_loop_ub) &&
              ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_loop_ub == 0);
          if (empty_non_axis_sizes || b) {
            c_input_sizes_idx_1 = Bayes_irfs->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)jj != 0)) {
            h_input_sizes_idx_1 = 1;
          } else {
            h_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((Bayes_irfs_median->size[0] != 0) &&
               (Bayes_irfs_median->size[1] != 0))) {
            sizes_idx_1 = Bayes_irfs_median->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_loop_ub;
          x->size[1] = (c_input_sizes_idx_1 + h_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              x_data[c_i + x->size[0] * i] = Bayes_irfs_data[c_i + b_loop_ub * i];
            }
          }

          loop_ub = h_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              x_data[c_i + x->size[0] * c_input_sizes_idx_1] = 1.0;
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              x_data[c_i + x->size[0] * ((i + c_input_sizes_idx_1) +
                h_input_sizes_idx_1)] = Bayes_irfs_median_data[c_i + b_loop_ub *
                i];
            }
          }

          b2 = !isequal(opts->block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &yc_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   opts->block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     opts->block_exogenous_controls->size[0],
                                     &ai_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   opts->block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     opts->block_exogenous_controls->size[0],
                                     &bi_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (opts->block_exogenous_controls->size[1]
                   != 0)) {
                input_sizes_idx_1 = b_loop_ub;
              } else {
                input_sizes_idx_1 = x->size[0];
                if (b_loop_ub > x->size[0]) {
                  input_sizes_idx_1 = b_loop_ub;
                }
              }
            }

            if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_loop_ub = loop_ub - c_input_sizes_idx_1;
            if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (opts->block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (opts->block_exogenous_controls->size[1] != 0))) {
              h_input_sizes_idx_1 = (signed char)opts->
                block_exogenous_controls->size[1];
            } else {
              h_input_sizes_idx_1 = 0;
            }

            loop_ub = b_opts->size[0] * b_opts->size[1];
            b_opts->size[0] = b_loop_ub;
            sizes_idx_1 = opts->block_exogenous_controls->size[1];
            b_opts->size[1] = opts->block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_opts, loop_ub);
            b0_m_data = b_opts->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                b0_m_data[c_i + b_opts->size[0] * i] =
                  opts->block_exogenous_controls->data[(c_input_sizes_idx_1 +
                  c_i) + opts->block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = input_sizes_idx_1;
            i6 = b_input_sizes_idx_1 + h_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = i6;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                  x_data[c_i + input_sizes_idx_1 * i];
              }
            }

            loop_ub = h_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                  b_input_sizes_idx_1)] = b0_m_data[c_i + input_sizes_idx_1 * i];
              }
            }

            g_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = i6;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = Bayes_irfs_median_data[i];
            }

            if ((ld == 1.0) && (ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                e_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &xc_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       opts->block_exogenous_controls->size[0],
                                       &xh_emlrtBCI);
                }

                e_input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &yh_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                f_input_sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &wc_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > opts->
                                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)p, 1, opts->
                                       block_exogenous_controls->size[0],
                                       &vh_emlrtBCI);
                }

                f_input_sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       opts->block_exogenous_controls->size[0],
                                       &wh_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              b_input_sizes_idx_1 = b_loop_ub - e_input_sizes_idx_1;
              input_sizes_idx_1 = c_input_sizes_idx_1 - f_input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1,
                  input_sizes_idx_1, &e_emlrtECI);
              }

              jj = (double)(x->size[1] - opts->block_exogenous_controls->size[1])
                + 1.0;
              if (jj > x->size[1]) {
                d_input_sizes_idx_1 = 0;
                i6 = 0;
              } else {
                loop_ub = (int)jj;
                if ((jj < 1.0) || (loop_ub > i6)) {
                  rtDynamicBoundsError(loop_ub, 1, i6, &th_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - 1;
                if (i6 < 1) {
                  rtDynamicBoundsError(i6, 1, i6, &uh_emlrtBCI);
                }
              }

              if (b_input_sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = b_input_sizes_idx_1;
                r1->size[1] = opts->block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (i = 0; i < sizes_idx_1; i++) {
                  loop_ub = (b_input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                    _mm_storeu_pd(&b0_m_data[c_i + r1->size[0] * i], _mm_sub_pd
                                  (_mm_loadu_pd(&opts->
                      block_exogenous_controls->data[(e_input_sizes_idx_1 + c_i)
                      + opts->block_exogenous_controls->size[0] * i]),
                                   _mm_loadu_pd(&opts->
                      block_exogenous_controls->data[(f_input_sizes_idx_1 + c_i)
                      + opts->block_exogenous_controls->size[0] * i])));
                  }

                  for (c_i = loop_ub; c_i < b_input_sizes_idx_1; c_i++) {
                    b0_m_data[c_i + r1->size[0] * i] =
                      opts->block_exogenous_controls->data[(e_input_sizes_idx_1
                      + c_i) + opts->block_exogenous_controls->size[0] * i] -
                      opts->block_exogenous_controls->data[(f_input_sizes_idx_1
                      + c_i) + opts->block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_7(r1, opts, e_input_sizes_idx_1, b_loop_ub,
                                   f_input_sizes_idx_1, c_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = i6 - d_input_sizes_idx_1;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &f_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                  x_data[c_i + x->size[0] * (d_input_sizes_idx_1 + i)] =
                    b0_m_data[c_i + input_sizes[0] * i];
                }
              }
            }
          }

          for (j = 1.0; j <= p_max; j++) {
            if (ps == 0.0) {
              sig2g1 = (p + 1.0) - j;
              jj = sr_first_data - j;
              if (sig2g1 > jj) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (sig2g1 != (int)floor(sig2g1)) {
                  rtIntegerError(sig2g1, &xb_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                  rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &tb_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)sig2g1 - 1;
                if (((int)jj < 1) || ((int)jj > n_xnd)) {
                  rtDynamicBoundsError((int)jj, 1, n_xnd, &ub_emlrtBCI);
                }

                loop_ub = (int)jj;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (endogenous_variables->size[1] != 0)) {
                  e_input_sizes_idx_1 = b_loop_ub;
                } else {
                  e_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    e_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              b0_m_data = b_endogenous_variables->data;
              for (i = 0; i < N; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + e_input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    input_sizes_idx_1)] = b0_m_data[c_i + e_input_sizes_idx_1 *
                    i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }
            }

            if (ld == 1.0) {
              if (ps == 1.0) {
                sig2g1 = (p + 1.0) - j;
                jj = sr_first_data - j;
                if (sig2g1 > jj) {
                  c_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &ub_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &lb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &mb_emlrtBCI);
                  }

                  loop_ub = (int)jj;
                }

                sig2g1 = p - j;
                jj = (sr_first_data - 1.0) - j;
                if (sig2g1 > jj) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &tb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &jb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &kb_emlrtBCI);
                  }

                  b_loop_ub = (int)jj;
                }

                if (d_i > N) {
                  rtDynamicBoundsError(d_i, 1, N, &r_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
                input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((d_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                    input_sizes_idx_1, &g_emlrtECI);
                }

                if (d_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = d_input_sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  loop_ub = (d_input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i <= b_loop_ub; i += 2) {
                    _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(_mm_loadu_pd
                      (&endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                       endogenous_variables->size[0] * (d_i - 1)]), _mm_loadu_pd
                      (&endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                       endogenous_variables->size[0] * (d_i - 1)])));
                  }

                  for (i = loop_ub; i < d_input_sizes_idx_1; i++) {
                    betag1j_data[i] = endogenous_variables_data
                      [(c_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)] - endogenous_variables_data
                      [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     c_input_sizes_idx_1, loop_ub, d_i,
                                     b_input_sizes_idx_1, b_loop_ub);
                  betag1j_data = betag1j->data;
                }

                b = ((x->size[0] != 0) && (x->size[1] != 0));
                if (b) {
                  b_loop_ub = x->size[0];
                } else if (betag1j->size[0] != 0) {
                  b_loop_ub = betag1j->size[0];
                } else {
                  b_loop_ub = x->size[0];
                }

                if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size
                      [1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (b_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  c_input_sizes_idx_1 = x->size[1];
                } else {
                  c_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  sizes_idx_1 = 1;
                } else {
                  sizes_idx_1 = 0;
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = b_loop_ub;
                input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_data[c_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[c_i];
                  }
                }

                loop_ub = x->size[0] * x->size[1];
                x->size[0] = Bayes_irfs_median->size[0];
                x->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(x, loop_ub);
                x_data = x->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_data[i] = Bayes_irfs_median_data[i];
                }
              } else {
                sig2g1 = (p + 1.0) - j;
                jj = sr_first_data - j;
                if (sig2g1 > jj) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &wb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &rb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &sb_emlrtBCI);
                  }

                  b_loop_ub = (int)jj;
                }

                sig2g1 = p - j;
                jj = (sr_first_data - 1.0) - j;
                if (sig2g1 > jj) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &vb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &pb_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &qb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)jj;
                }

                e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    input_sizes_idx_1, &j_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  g_input_sizes_idx_1 = 0;
                  f_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &nb_emlrtBCI);
                  }

                  g_input_sizes_idx_1 = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ob_emlrtBCI);
                  }

                  f_input_sizes_idx_1 = x->size[1];
                }

                if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  loop_ub = (e_input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i < N; i++) {
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      _mm_storeu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size[0] *
                                    i], _mm_sub_pd(_mm_loadu_pd
                        (&endogenous_variables_data[(b_input_sizes_idx_1 + c_i)
                         + endogenous_variables->size[0] * i]), _mm_loadu_pd
                        (&endogenous_variables_data[(d_input_sizes_idx_1 + c_i)
                         + endogenous_variables->size[0] * i])));
                    }

                    for (c_i = loop_ub; c_i < e_input_sizes_idx_1; c_i++) {
                      Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i] =
                        endogenous_variables_data[(b_input_sizes_idx_1 + c_i) +
                        endogenous_variables->size[0] * i] -
                        endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                        endogenous_variables->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      b_input_sizes_idx_1, b_loop_ub,
                                      d_input_sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = f_input_sizes_idx_1 - g_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &k_emlrtECI);
                input_sizes[0] = x->size[0];
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    x_data[c_i + x->size[0] * (g_input_sizes_idx_1 + i)] =
                      Bayes_irfs_data[c_i + input_sizes[0] * i];
                  }
                }
              }
            }

            if (ps == 1.0) {
              if (d_i == 1) {
                sig2g1 = (p + 1.0) - j;
                jj = sr_first_data - j;
                if (sig2g1 > jj) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &qb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &bb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &cb_emlrtBCI);
                  }

                  loop_ub = (int)jj;
                }

                if (N < 2) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  d_input_sizes_idx_1 = 1;
                  c_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  e_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - b_input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (c_input_sizes_idx_1 -
                       d_input_sizes_idx_1 != 0)) {
                    e_input_sizes_idx_1 = b_loop_ub;
                  } else {
                    e_input_sizes_idx_1 = x_other_lags->size[0];
                    if (b_loop_ub > x_other_lags->size[0]) {
                      e_input_sizes_idx_1 = b_loop_ub;
                    }
                  }
                }

                if ((x_other_lags->size[0] != e_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != e_input_sizes_idx_1) &&
                    ((input_sizes_idx_1 != 0) && (c_input_sizes_idx_1 -
                      d_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  f_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                     (c_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  h_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  h_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = input_sizes_idx_1;
                b_loop_ub = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                    b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
                b_loop_ub = f_input_sizes_idx_1 + h_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_other_lags_data[c_i + e_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = h_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i
                      + f_input_sizes_idx_1)] = b0_m_data[c_i +
                      e_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_other_lags_data[i] = Bayes_irfs_median_data[i];
                }
              } else {
                signed char b_sizes_idx_1;
                sig2g1 = (p + 1.0) - j;
                jj = sr_first_data - j;
                if (sig2g1 > jj) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &sb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &hb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &ib_emlrtBCI);
                  }

                  loop_ub = (int)jj;
                }

                if (d_i - 1 > N) {
                  rtDynamicBoundsError(d_i - 1, 1, N, &db_emlrtBCI);
                }

                if (sig2g1 > jj) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &rb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 > n_xnd)) {
                    rtDynamicBoundsError((int)sig2g1, 1, n_xnd, &fb_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > n_xnd)) {
                    rtDynamicBoundsError((int)jj, 1, n_xnd, &gb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)jj;
                }

                if (d_i + 1 > N) {
                  e_input_sizes_idx_1 = 0;
                  input_sizes_idx_1 = 0;
                } else {
                  if (d_i + 1 > N) {
                    rtDynamicBoundsError(d_i + 1, 1, N, &eb_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = d_i;
                  input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  g_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  g_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                  if (g_input_sizes_idx_1 == 0) {
                    b_loop_ub = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                    if ((b_loop_ub != 0) && (input_sizes_idx_1 -
                         e_input_sizes_idx_1 != 0)) {
                      g_input_sizes_idx_1 = b_loop_ub;
                    } else {
                      g_input_sizes_idx_1 = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        g_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                      }

                      if (b_loop_ub > g_input_sizes_idx_1) {
                        g_input_sizes_idx_1 = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != g_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != g_input_sizes_idx_1) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                c_input_sizes_idx_1 -= d_input_sizes_idx_1;
                if ((c_input_sizes_idx_1 != g_input_sizes_idx_1) &&
                    ((c_input_sizes_idx_1 != 0) && (input_sizes_idx_1 -
                      e_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (g_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  f_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  h_input_sizes_idx_1 = (signed char)(d_i - 1);
                } else {
                  h_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (input_sizes_idx_1 - e_input_sizes_idx_1 != 0))) {
                  b_sizes_idx_1 = (signed char)(input_sizes_idx_1 -
                    e_input_sizes_idx_1);
                } else {
                  b_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = b_loop_ub;
                b_endogenous_variables->size[1] = d_i - 1;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (i = 0; i <= d_i - 2; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
                b_loop_ub = input_sizes_idx_1 - e_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * (e_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = g_input_sizes_idx_1;
                b_loop_ub = (f_input_sizes_idx_1 + h_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_other_lags_data[c_i + g_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = h_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i
                      + f_input_sizes_idx_1)] = b0_m_data[c_i +
                      g_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] *
                      ((i + f_input_sizes_idx_1) + h_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[c_i + g_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_other_lags_data[i] = Bayes_irfs_median_data[i];
                }
              }
            }

            if (b2) {
              sig2g1 = (p + 1.0) - j;
              jj = sr_first_data - j;
              if (sig2g1 > jj) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (sig2g1 != (int)floor(sig2g1)) {
                  rtIntegerError(sig2g1, &pb_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sig2g1, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &y_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)sig2g1 - 1;
                if (((int)jj < 1) || ((int)jj > opts->
                                      block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)jj, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &ab_emlrtBCI);
                }

                loop_ub = (int)jj;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (opts->block_exogenous_controls->size[1]
                     != 0)) {
                  input_sizes_idx_1 = b_loop_ub;
                } else {
                  input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (opts->block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (opts->block_exogenous_controls->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)
                  opts->block_exogenous_controls->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              sizes_idx_1 = opts->block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] = opts->block_exogenous_controls->size
                [1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    opts->block_exogenous_controls->data[(c_input_sizes_idx_1 +
                    c_i) + opts->block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = input_sizes_idx_1;
              i6 = d_input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = i6;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < d_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    d_input_sizes_idx_1)] = b_prmtr_lag_store_data[c_i +
                    input_sizes_idx_1 * i];
                }
              }

              g_input_sizes_idx_1 = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = i6;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }

              if ((ld == 1.0) && (ps == 0.0)) {
                if (sig2g1 > jj) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &ob_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       opts->block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &w_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > opts->
                                        block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)jj, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &x_emlrtBCI);
                  }

                  b_loop_ub = (int)jj;
                }

                sig2g1 = p - j;
                jj = (sr_first_data - 1.0) - j;
                if (sig2g1 > jj) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (sig2g1 != (int)floor(sig2g1)) {
                    rtIntegerError(sig2g1, &nb_emlrtDCI);
                  }

                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       opts->block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &u_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)sig2g1 - 1;
                  if (((int)jj < 1) || ((int)jj > opts->
                                        block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)jj, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &v_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)jj;
                }

                f_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((f_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((f_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    input_sizes_idx_1, &h_emlrtECI);
                }

                sig2g1 = (double)(x->size[1] - opts->
                                  block_exogenous_controls->size[1]) + 1.0;
                if (sig2g1 > x->size[1]) {
                  e_input_sizes_idx_1 = 0;
                  i6 = 0;
                } else {
                  loop_ub = (int)sig2g1;
                  if ((sig2g1 < 1.0) || (loop_ub > i6)) {
                    rtDynamicBoundsError(loop_ub, 1, i6, &s_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = loop_ub - 1;
                  if (i6 < 1) {
                    rtDynamicBoundsError(i6, 1, i6, &t_emlrtBCI);
                  }
                }

                if (f_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = f_input_sizes_idx_1;
                  Bayes_irfs->size[1] = opts->block_exogenous_controls->size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < sizes_idx_1; i++) {
                    loop_ub = (f_input_sizes_idx_1 / 2) << 1;
                    b_loop_ub = loop_ub - 2;
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      _mm_storeu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size[0] *
                                    i], _mm_sub_pd(_mm_loadu_pd
                        (&opts->block_exogenous_controls->data
                         [(b_input_sizes_idx_1 + c_i) +
                         opts->block_exogenous_controls->size[0] * i]),
                        _mm_loadu_pd(&opts->block_exogenous_controls->data
                                     [(d_input_sizes_idx_1 + c_i) +
                                     opts->block_exogenous_controls->size[0] * i])));
                    }

                    for (c_i = loop_ub; c_i < f_input_sizes_idx_1; c_i++) {
                      Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i] =
                        opts->block_exogenous_controls->data
                        [(b_input_sizes_idx_1 + c_i) +
                        opts->block_exogenous_controls->size[0] * i] -
                        opts->block_exogenous_controls->data
                        [(d_input_sizes_idx_1 + c_i) +
                        opts->block_exogenous_controls->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, opts, b_input_sizes_idx_1,
                                     b_loop_ub, d_input_sizes_idx_1,
                                     c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = i6 - e_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &i_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    x_data[c_i + x->size[0] * (e_input_sizes_idx_1 + i)] =
                      Bayes_irfs_data[c_i + input_sizes[0] * i];
                  }
                }
              }
            }
          }

          if (ps == 1.0) {
            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              b_loop_ub = x->size[0];
            } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] !=
                        0)) {
              b_loop_ub = x_other_lags->size[0];
            } else {
              b_loop_ub = x->size[0];
              if (x_other_lags->size[0] > x->size[0]) {
                b_loop_ub = x_other_lags->size[0];
              }
            }

            if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((x_other_lags->size[0] != b_loop_ub) && ((x_other_lags->size[0]
                  != 0) && (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_loop_ub == 0);
            if (empty_non_axis_sizes || b) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
                 (x_other_lags->size[1] != 0))) {
              b_input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = b_loop_ub;
            c_input_sizes_idx_1 = input_sizes_idx_1 + b_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                  x_data[c_i + b_loop_ub * i];
              }
            }

            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                  input_sizes_idx_1)] = x_other_lags_data[c_i + b_loop_ub * i];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = Bayes_irfs_median_data[i];
            }

            x_other_lags->size[0] = 0;
            x_other_lags->size[1] = 0;
          }

          loop_ub = intlength(x->size[0], x->size[1]);
          b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b) {
            b_loop_ub = x->size[0];
          } else if ((loop_ub != 0) && (l != 0.0)) {
            b_loop_ub = loop_ub;
          } else {
            b_loop_ub = x->size[0];
            if (loop_ub > x->size[0]) {
              b_loop_ub = loop_ub;
            }
          }

          if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size[1] !=
                0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((loop_ub != b_loop_ub) && ((loop_ub != 0) && !(l == 0.0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_loop_ub == 0);
          if (empty_non_axis_sizes || b) {
            c_input_sizes_idx_1 = x->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((loop_ub != 0) && (l != 0.0))) {
            sizes_idx_1 = (int)l;
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
          Bayes_irfs_lower->size[0] = b_loop_ub;
          b_b = c_input_sizes_idx_1 + sizes_idx_1;
          Bayes_irfs_lower->size[1] = b_b;
          emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
          Bayes_irfs_lower_data = Bayes_irfs_lower->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              Bayes_irfs_lower_data[c_i + Bayes_irfs_lower->size[0] * i] =
                x_data[c_i + b_loop_ub * i];
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              Bayes_irfs_lower_data[c_i + Bayes_irfs_lower->size[0] * (i +
                c_input_sizes_idx_1)] = 0.0;
            }
          }

          if (p + 1.0 > sr_first_data) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &vc_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &rh_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &sh_emlrtBCI);
            }

            loop_ub = (int)sr_first_data;
          }

          if (l + 1.0 > x->size[1]) {
            e_input_sizes_idx_1 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if ((int)(l + 1.0) > x->size[1]) {
              rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &qh_emlrtBCI);
            }

            e_input_sizes_idx_1 = (int)(l + 1.0) - 1;
            input_sizes_idx_1 = x->size[1];
          }

          b_loop_ub = loop_ub - c_input_sizes_idx_1;
          b = ((b_loop_ub != 0) && (shock_series->size[1] != 0));
          if (b) {
            b_input_sizes_idx_1 = b_loop_ub;
          } else if ((x->size[0] != 0) && (input_sizes_idx_1 -
                      e_input_sizes_idx_1 != 0)) {
            b_input_sizes_idx_1 = x->size[0];
          } else {
            if (b_loop_ub >= 0) {
              b_input_sizes_idx_1 = b_loop_ub;
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (x->size[0] > b_input_sizes_idx_1) {
              b_input_sizes_idx_1 = x->size[0];
            }
          }

          if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
               (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((x->size[0] != b_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (input_sizes_idx_1 - e_input_sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b) {
            h_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            h_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((x->size[0] != 0) && (input_sizes_idx_1 -
                e_input_sizes_idx_1 != 0))) {
            d_input_sizes_idx_1 = input_sizes_idx_1 - e_input_sizes_idx_1;
          } else {
            d_input_sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = b_loop_ub;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          b0_m_data = c_shock_series->data;
          for (i = 0; i < k; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              b0_m_data[c_i + c_shock_series->size[0] * i] = shock_series_data
                [(c_input_sizes_idx_1 + c_i) + shock_series->size[0] * i];
            }
          }

          c_input_sizes_idx_1 = x->size[0];
          loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
          Bayes_irfs_median->size[0] = x->size[0];
          b_loop_ub = input_sizes_idx_1 - e_input_sizes_idx_1;
          Bayes_irfs_median->size[1] = b_loop_ub;
          emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          for (i = 0; i < b_loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                x_data[c_i + x->size[0] * (e_input_sizes_idx_1 + i)];
            }
          }

          loop_ub = z->size[0] * z->size[1];
          z->size[0] = b_input_sizes_idx_1;
          e_input_sizes_idx_1 = h_input_sizes_idx_1 + d_input_sizes_idx_1;
          z->size[1] = e_input_sizes_idx_1;
          emxEnsureCapacity_real_T(z, loop_ub);
          z_data = z->data;
          loop_ub = h_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              z_data[c_i + z->size[0] * i] = b0_m_data[c_i + b_input_sizes_idx_1
                * i];
            }
          }

          for (i = 0; i < d_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              z_data[c_i + z->size[0] * (i + h_input_sizes_idx_1)] =
                Bayes_irfs_median_data[c_i + b_input_sizes_idx_1 * i];
            }
          }

          if (h > 0.0) {
            j = 0.0;
            if (h > 1.0) {
              j = h - 1.0;
            }

            while (j <= h - 1.0) {
              sig2g1 = (p + 1.0) + j;
              jj = sr_first_data + j;
              if (sig2g1 > jj) {
                b_loop_ub = 0;
                loop_ub = 0;
              } else {
                if (sig2g1 != (int)floor(sig2g1)) {
                  rtIntegerError(sig2g1, &yb_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 > (int)errors_rows)) {
                  rtDynamicBoundsError((int)sig2g1, 1, (int)errors_rows,
                                       &wb_emlrtBCI);
                }

                b_loop_ub = (int)sig2g1 - 1;
                if (jj != (int)jj) {
                  rtIntegerError(jj, &ac_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > (int)errors_rows)) {
                  rtDynamicBoundsError((int)jj, 1, (int)errors_rows,
                                       &xb_emlrtBCI);
                }

                loop_ub = (int)jj;
              }

              input_sizes_idx_1 = (int)((double)N * j + (double)d_i);
              if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_loop_ub)) {
                rtDynamicBoundsError(input_sizes_idx_1, 1, c_loop_ub,
                                     &vb_emlrtBCI);
              }

              c_input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                betag1j_data[i] = errors_g_data[(b_loop_ub + i) + errors_g->
                  size[0] * (input_sizes_idx_1 - 1)];
              }

              b = ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0));
              if (b) {
                b_loop_ub = Bayes_irfs_lower->size[0];
              } else if (c_input_sizes_idx_1 != 0) {
                b_loop_ub = c_input_sizes_idx_1;
              } else {
                b_loop_ub = Bayes_irfs_lower->size[0];
                if (Bayes_irfs_lower->size[0] < 0) {
                  b_loop_ub = 0;
                }
              }

              if ((Bayes_irfs_lower->size[0] != b_loop_ub) &&
                  ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((c_input_sizes_idx_1 != b_loop_ub) && (c_input_sizes_idx_1 !=
                   0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = Bayes_irfs_lower->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (c_input_sizes_idx_1 != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              c_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
              b_prmtr_lag_store->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    Bayes_irfs_lower_data[c_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                    input_sizes_idx_1] = betag1j_data[c_i];
                }
              }

              loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
              Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
              Bayes_irfs_lower->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
              Bayes_irfs_lower_data = Bayes_irfs_lower->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                Bayes_irfs_lower_data[i] = b_prmtr_lag_store_data[i];
              }

              j++;
            }
          }

          n_xnd = Bayes_irfs_lower->size[1];
          loop_ub = z11->size[0] * z11->size[1];
          z11->size[0] = z->size[0];
          z11->size[1] = e_input_sizes_idx_1;
          emxEnsureCapacity_real_T(z11, loop_ub);
          z11_data = z11->data;
          loop_ub = z->size[0] * z->size[1];
          for (i = 0; i < loop_ub; i++) {
            z11_data[i] = z_data[i];
          }

          if (leads == 1.0) {
            for (j = 1.0; j <= fmin(p_max, h); j++) {
              sig2g1 = (p + 1.0) + j;
              jj = sr_first_data + j;
              if (sig2g1 > jj) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (sig2g1 != (int)floor(sig2g1)) {
                  rtIntegerError(sig2g1, &bc_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 > shock_series->size[0]))
                {
                  rtDynamicBoundsError((int)sig2g1, 1, shock_series->size[0],
                                       &yb_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)sig2g1 - 1;
                if (jj != (int)jj) {
                  rtIntegerError(jj, &cc_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > shock_series->size[0])) {
                  rtDynamicBoundsError((int)jj, 1, shock_series->size[0],
                                       &ac_emlrtBCI);
                }

                loop_ub = (int)jj;
              }

              b = ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0));
              if (b) {
                b_input_sizes_idx_1 = Bayes_irfs_lower->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  b_input_sizes_idx_1 = b_loop_ub;
                } else {
                  b_input_sizes_idx_1 = Bayes_irfs_lower->size[0];
                  if (b_loop_ub > Bayes_irfs_lower->size[0]) {
                    b_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((Bayes_irfs_lower->size[0] != b_input_sizes_idx_1) &&
                  ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = Bayes_irfs_lower->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (i = 0; i < k; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b0_m_data[c_i + c_shock_series->size[0] * i] =
                    shock_series_data[(c_input_sizes_idx_1 + c_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + h_input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    Bayes_irfs_lower_data[c_i + b_input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * (i +
                    input_sizes_idx_1)] = b0_m_data[c_i + b_input_sizes_idx_1 *
                    i];
                }
              }

              loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
              Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
              Bayes_irfs_lower->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
              Bayes_irfs_lower_data = Bayes_irfs_lower->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                Bayes_irfs_lower_data[i] = b_prmtr_lag_store_data[i];
              }
            }
          }

          if ((smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &uc_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     instrumented_variables->size[0],
                                     &oh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     instrumented_variables->size[0],
                                     &ph_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            if (p > sr_first_data - 1.0) {
              d_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &tc_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                     &mh_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)p - 1;
              if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0)
                   > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                     instrumented_variables->size[0],
                                     &nh_emlrtBCI);
              }

              b_loop_ub = (int)(sr_first_data - 1.0);
            }

            e_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
            c_input_sizes_idx_1 = b_loop_ub - d_input_sizes_idx_1;
            if ((e_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((e_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                c_input_sizes_idx_1, &l_emlrtECI);
            }

            if (l < 1.0) {
              f_input_sizes_idx_1 = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &kh_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &lh_emlrtBCI);
              }

              f_input_sizes_idx_1 = (int)l;
            }

            input_sizes_idx_1 = (int)((h - 1.0) * (double)N + (double)d_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 >
                 prmtr_level_store->size[0])) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, prmtr_level_store->
                                   size[0], &bc_emlrtBCI);
            }

            input_sizes[1] = f_input_sizes_idx_1;
            for (i = 0; i < f_input_sizes_idx_1; i++) {
              e_tmp_data[i] = prmtr_level_store_data[(input_sizes_idx_1 +
                prmtr_level_store->size[0] * i) - 1];
            }

            if (e_input_sizes_idx_1 == c_input_sizes_idx_1) {
              loop_ub = a->size[0] * a->size[1];
              a->size[0] = e_input_sizes_idx_1;
              c_input_sizes_idx_1 = instrumented_variables->size[1];
              a->size[1] = instrumented_variables->size[1];
              emxEnsureCapacity_real_T(a, loop_ub);
              b0_m_data = a->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                loop_ub = (e_input_sizes_idx_1 / 2) << 1;
                b_loop_ub = loop_ub - 2;
                for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                  r5 = _mm_loadu_pd(&instrumented_variables_data
                                    [(b_input_sizes_idx_1 + c_i) +
                                    instrumented_variables->size[0] * i]);
                  r6 = _mm_loadu_pd(&instrumented_variables_data
                                    [(d_input_sizes_idx_1 + c_i) +
                                    instrumented_variables->size[0] * i]);
                  _mm_storeu_pd(&b0_m_data[c_i + a->size[0] * i], _mm_sub_pd(r5,
                    r6));
                }

                for (c_i = loop_ub; c_i < e_input_sizes_idx_1; c_i++) {
                  b0_m_data[c_i + a->size[0] * i] = instrumented_variables_data
                    [(b_input_sizes_idx_1 + c_i) + instrumented_variables->size
                    [0] * i] - instrumented_variables_data[(d_input_sizes_idx_1
                    + c_i) + instrumented_variables->size[0] * i];
                }
              }
            } else {
              binary_expand_op_10(a, instrumented_variables, b_input_sizes_idx_1,
                                  loop_ub, d_input_sizes_idx_1, b_loop_ub);
              b0_m_data = a->data;
            }

            d_dynamic_size_checks(a, input_sizes, a->size[1],
                                  f_input_sizes_idx_1);
            c_input_sizes_idx_1 = a->size[0];
            input_sizes_idx_1 = a->size[1];
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = a->size[0];
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              posterior_moments_data[i] = 0.0;
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              sig2g1 = e_tmp_data[i];
              loop_ub = (c_input_sizes_idx_1 / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                r5 = _mm_loadu_pd(&b0_m_data[c_i + a->size[0] * i]);
                _mm_storeu_pd(&posterior_moments_data[c_i], _mm_add_pd
                              (_mm_loadu_pd(&posterior_moments_data[c_i]),
                               _mm_mul_pd(r5, _mm_set1_pd(sig2g1))));
              }

              for (c_i = loop_ub; c_i < c_input_sizes_idx_1; c_i++) {
                posterior_moments_data[c_i] += b0_m_data[c_i + a->size[0] * i] *
                  sig2g1;
              }
            }

            loop_ub = y->size[0];
            if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1)
                 && (posterior_moments->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
                &m_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              b_loop_ub = (y->size[0] / 2) << 1;
              input_sizes_idx_1 = b_loop_ub - 2;
              for (i = 0; i <= input_sizes_idx_1; i += 2) {
                _mm_storeu_pd(&y_data[i], _mm_sub_pd(_mm_loadu_pd(&y_data[i]),
                  _mm_loadu_pd(&posterior_moments_data[i])));
              }

              for (i = b_loop_ub; i < loop_ub; i++) {
                y_data[i] -= posterior_moments_data[i];
              }
            } else {
              c_minus(y, posterior_moments);
              y_data = y->data;
            }
          }
        } else {
          signed char b_sizes_idx_1;
          signed char h_input_sizes_idx_1;
          bool b2;
          sr_first_data = (double)T - h;
          if (p + 1.0 > sr_first_data) {
            b_input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &yd_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &gk_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &hk_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)sr_first_data;
          }

          if (k < 1) {
            d_input_sizes_idx_1 = 0;
          } else {
            d_input_sizes_idx_1 = k;
          }

          sig2g1 = ((double)T - p) - h;
          if (rtIsNaN(sig2g1)) {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (sig2g1 < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(sig2g1 - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(sig2g1 - 1.0);
            b_loop_ub = (((int)(sig2g1 - 1.0) + 1) / 2) << 1;
            input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= input_sizes_idx_1; i += 2) {
              dv[0] = i;
              dv[1] = i + 1;
              r5 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&grp_data[i], _mm_add_pd(r5, _mm_set1_pd(1.0)));
            }

            for (i = b_loop_ub; i <= loop_ub; i++) {
              grp_data[i] = (double)i + 1.0;
            }
          }

          if (!(sig2g1 >= 0.0)) {
            rtNonNegativeError(sig2g1, &cd_emlrtDCI);
          }

          if (sig2g1 != (int)floor(sig2g1)) {
            rtIntegerError(sig2g1, &dd_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (i = 0; i < b_loop_ub; i++) {
            posterior_moments_data[i] = grp_data[i];
          }

          repmat(posterior_moments, trend, Bayes_irfs_median);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          b_loop_ub = c_input_sizes_idx_1 - b_input_sizes_idx_1;
          b = ((b_loop_ub != 0) && (d_input_sizes_idx_1 != 0));
          if (b) {
            c_input_sizes_idx_1 = b_loop_ub;
          } else if ((int)sig2g1 != 0) {
            c_input_sizes_idx_1 = (int)sig2g1;
          } else if ((Bayes_irfs_median->size[0] != 0) &&
                     (Bayes_irfs_median->size[1] != 0)) {
            c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
          } else {
            if (b_loop_ub >= 0) {
              c_input_sizes_idx_1 = b_loop_ub;
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if ((int)sig2g1 > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = (int)sig2g1;
            }

            if (Bayes_irfs_median->size[0] > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            }
          }

          if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
               (d_input_sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)sig2g1 != c_input_sizes_idx_1) && ((int)sig2g1 != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((Bayes_irfs_median->size[0] != c_input_sizes_idx_1) &&
              ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b) {
            h_input_sizes_idx_1 = (signed char)d_input_sizes_idx_1;
          } else {
            h_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)sig2g1 != 0)) {
            b_sizes_idx_1 = 1;
          } else {
            b_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((Bayes_irfs_median->size[0] != 0) &&
               (Bayes_irfs_median->size[1] != 0))) {
            sizes_idx_1 = Bayes_irfs_median->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = b_loop_ub;
          c_shock_series->size[1] = d_input_sizes_idx_1;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          b0_m_data = c_shock_series->data;
          for (i = 0; i < d_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              b0_m_data[c_i + c_shock_series->size[0] * i] = shock_series_data
                [(b_input_sizes_idx_1 + c_i) + shock_series->size[0] * i];
            }
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = c_input_sizes_idx_1;
          x->size[1] = (h_input_sizes_idx_1 + b_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = h_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              x_data[c_i + x->size[0] * i] = b0_m_data[c_i + c_input_sizes_idx_1
                * i];
            }
          }

          loop_ub = b_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              x_data[c_i + x->size[0] * h_input_sizes_idx_1] = 1.0;
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              x_data[c_i + x->size[0] * ((i + h_input_sizes_idx_1) +
                b_sizes_idx_1)] = Bayes_irfs_median_data[c_i +
                c_input_sizes_idx_1 * i];
            }
          }

          b2 = !isequal(opts->block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &xd_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   opts->block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     opts->block_exogenous_controls->size[0],
                                     &ek_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   opts->block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     opts->block_exogenous_controls->size[0],
                                     &fk_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (opts->block_exogenous_controls->size[1]
                   != 0)) {
                input_sizes_idx_1 = b_loop_ub;
              } else {
                input_sizes_idx_1 = x->size[0];
                if (b_loop_ub > x->size[0]) {
                  input_sizes_idx_1 = b_loop_ub;
                }
              }
            }

            if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_loop_ub = loop_ub - c_input_sizes_idx_1;
            if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (opts->block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (opts->block_exogenous_controls->size[1] != 0))) {
              h_input_sizes_idx_1 = (signed char)opts->
                block_exogenous_controls->size[1];
            } else {
              h_input_sizes_idx_1 = 0;
            }

            loop_ub = b_opts->size[0] * b_opts->size[1];
            b_opts->size[0] = b_loop_ub;
            sizes_idx_1 = opts->block_exogenous_controls->size[1];
            b_opts->size[1] = opts->block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_opts, loop_ub);
            b0_m_data = b_opts->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                b0_m_data[c_i + b_opts->size[0] * i] =
                  opts->block_exogenous_controls->data[(c_input_sizes_idx_1 +
                  c_i) + opts->block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = input_sizes_idx_1;
            i6 = b_input_sizes_idx_1 + h_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = i6;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                  x_data[c_i + input_sizes_idx_1 * i];
              }
            }

            loop_ub = h_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                  b_input_sizes_idx_1)] = b0_m_data[c_i + input_sizes_idx_1 * i];
              }
            }

            g_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = i6;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = Bayes_irfs_median_data[i];
            }

            if ((ld == 1.0) && (ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                e_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &wd_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       opts->block_exogenous_controls->size[0],
                                       &ck_emlrtBCI);
                }

                e_input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &dk_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                f_input_sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &vd_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > opts->
                                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)p, 1, opts->
                                       block_exogenous_controls->size[0],
                                       &ak_emlrtBCI);
                }

                f_input_sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       opts->block_exogenous_controls->size[0],
                                       &bk_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              b_input_sizes_idx_1 = b_loop_ub - e_input_sizes_idx_1;
              input_sizes_idx_1 = c_input_sizes_idx_1 - f_input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1,
                  input_sizes_idx_1, &sb_emlrtECI);
              }

              sig2g1 = (double)(x->size[1] - opts->
                                block_exogenous_controls->size[1]) + 1.0;
              if (sig2g1 > x->size[1]) {
                d_input_sizes_idx_1 = 0;
                i6 = 0;
              } else {
                loop_ub = (int)sig2g1;
                if ((sig2g1 < 1.0) || (loop_ub > i6)) {
                  rtDynamicBoundsError(loop_ub, 1, i6, &xj_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - 1;
                if (i6 < 1) {
                  rtDynamicBoundsError(i6, 1, i6, &yj_emlrtBCI);
                }
              }

              if (b_input_sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = b_input_sizes_idx_1;
                r1->size[1] = opts->block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (i = 0; i < sizes_idx_1; i++) {
                  loop_ub = (b_input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                    _mm_storeu_pd(&b0_m_data[c_i + r1->size[0] * i], _mm_sub_pd
                                  (_mm_loadu_pd(&opts->
                      block_exogenous_controls->data[(e_input_sizes_idx_1 + c_i)
                      + opts->block_exogenous_controls->size[0] * i]),
                                   _mm_loadu_pd(&opts->
                      block_exogenous_controls->data[(f_input_sizes_idx_1 + c_i)
                      + opts->block_exogenous_controls->size[0] * i])));
                  }

                  for (c_i = loop_ub; c_i < b_input_sizes_idx_1; c_i++) {
                    b0_m_data[c_i + r1->size[0] * i] =
                      opts->block_exogenous_controls->data[(e_input_sizes_idx_1
                      + c_i) + opts->block_exogenous_controls->size[0] * i] -
                      opts->block_exogenous_controls->data[(f_input_sizes_idx_1
                      + c_i) + opts->block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_7(r1, opts, e_input_sizes_idx_1, b_loop_ub,
                                   f_input_sizes_idx_1, c_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = i6 - d_input_sizes_idx_1;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &tb_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                  x_data[c_i + x->size[0] * (d_input_sizes_idx_1 + i)] =
                    b0_m_data[c_i + input_sizes[0] * i];
                }
              }
            }
          }

          for (j = 1.0; j <= p_max; j++) {
            if (ps == 0.0) {
              jj = (p + 1.0) - j;
              sig2g1 = sr_first_data - j;
              if (jj > sig2g1) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (jj != (int)floor(jj)) {
                  rtIntegerError(jj, &pd_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)jj, 1, endogenous_variables->size[0],
                                       &lj_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)jj - 1;
                if (((int)sig2g1 < 1) || ((int)sig2g1 >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)sig2g1, 1,
                                       endogenous_variables->size[0],
                                       &mj_emlrtBCI);
                }

                loop_ub = (int)sig2g1;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (endogenous_variables->size[1] != 0)) {
                  e_input_sizes_idx_1 = b_loop_ub;
                } else {
                  e_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    e_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              b0_m_data = b_endogenous_variables->data;
              for (i = 0; i < N; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + e_input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    input_sizes_idx_1)] = b0_m_data[c_i + e_input_sizes_idx_1 *
                    i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }
            }

            if (ld == 1.0) {
              if (ps == 1.0) {
                jj = (p + 1.0) - j;
                sig2g1 = sr_first_data - j;
                if (jj > sig2g1) {
                  c_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &md_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &dj_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &ej_emlrtBCI);
                  }

                  loop_ub = (int)sig2g1;
                }

                jj = p - j;
                sig2g1 = (sr_first_data - 1.0) - j;
                if (jj > sig2g1) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &ld_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &bj_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &cj_emlrtBCI);
                  }

                  b_loop_ub = (int)sig2g1;
                }

                if (d_i > N) {
                  rtDynamicBoundsError(d_i, 1, N, &gi_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
                input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((d_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                    input_sizes_idx_1, &ub_emlrtECI);
                }

                if (d_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = d_input_sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  loop_ub = (d_input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i <= b_loop_ub; i += 2) {
                    _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(_mm_loadu_pd
                      (&endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                       endogenous_variables->size[0] * (d_i - 1)]), _mm_loadu_pd
                      (&endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                       endogenous_variables->size[0] * (d_i - 1)])));
                  }

                  for (i = loop_ub; i < d_input_sizes_idx_1; i++) {
                    betag1j_data[i] = endogenous_variables_data
                      [(c_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)] - endogenous_variables_data
                      [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     c_input_sizes_idx_1, loop_ub, d_i,
                                     b_input_sizes_idx_1, b_loop_ub);
                  betag1j_data = betag1j->data;
                }

                b = ((x->size[0] != 0) && (x->size[1] != 0));
                if (b) {
                  b_loop_ub = x->size[0];
                } else if (betag1j->size[0] != 0) {
                  b_loop_ub = betag1j->size[0];
                } else {
                  b_loop_ub = x->size[0];
                }

                if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size
                      [1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (b_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  c_input_sizes_idx_1 = x->size[1];
                } else {
                  c_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  sizes_idx_1 = 1;
                } else {
                  sizes_idx_1 = 0;
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = b_loop_ub;
                input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_data[c_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[c_i];
                  }
                }

                loop_ub = x->size[0] * x->size[1];
                x->size[0] = Bayes_irfs_median->size[0];
                x->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(x, loop_ub);
                x_data = x->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_data[i] = Bayes_irfs_median_data[i];
                }
              } else {
                jj = (p + 1.0) - j;
                sig2g1 = sr_first_data - j;
                if (jj > sig2g1) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &od_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &jj_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &kj_emlrtBCI);
                  }

                  b_loop_ub = (int)sig2g1;
                }

                jj = p - j;
                sig2g1 = (sr_first_data - 1.0) - j;
                if (jj > sig2g1) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &nd_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &hj_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &ij_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)sig2g1;
                }

                e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    input_sizes_idx_1, &xb_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  g_input_sizes_idx_1 = 0;
                  f_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &fj_emlrtBCI);
                  }

                  g_input_sizes_idx_1 = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &gj_emlrtBCI);
                  }

                  f_input_sizes_idx_1 = x->size[1];
                }

                if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < N; i++) {
                    loop_ub = (e_input_sizes_idx_1 / 2) << 1;
                    b_loop_ub = loop_ub - 2;
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      _mm_storeu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size[0] *
                                    i], _mm_sub_pd(_mm_loadu_pd
                        (&endogenous_variables_data[(b_input_sizes_idx_1 + c_i)
                         + endogenous_variables->size[0] * i]), _mm_loadu_pd
                        (&endogenous_variables_data[(d_input_sizes_idx_1 + c_i)
                         + endogenous_variables->size[0] * i])));
                    }

                    for (c_i = loop_ub; c_i < e_input_sizes_idx_1; c_i++) {
                      Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i] =
                        endogenous_variables_data[(b_input_sizes_idx_1 + c_i) +
                        endogenous_variables->size[0] * i] -
                        endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                        endogenous_variables->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      b_input_sizes_idx_1, b_loop_ub,
                                      d_input_sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = f_input_sizes_idx_1 - g_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &yb_emlrtECI);
                input_sizes[0] = x->size[0];
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    x_data[c_i + x->size[0] * (g_input_sizes_idx_1 + i)] =
                      Bayes_irfs_data[c_i + input_sizes[0] * i];
                  }
                }
              }
            }

            if (ps == 1.0) {
              if (d_i == 1) {
                jj = (p + 1.0) - j;
                sig2g1 = sr_first_data - j;
                if (jj > sig2g1) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &id_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &ri_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &si_emlrtBCI);
                  }

                  loop_ub = (int)sig2g1;
                }

                if (N < 2) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  d_input_sizes_idx_1 = 1;
                  c_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  g_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - b_input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (c_input_sizes_idx_1 -
                       d_input_sizes_idx_1 != 0)) {
                    g_input_sizes_idx_1 = b_loop_ub;
                  } else {
                    g_input_sizes_idx_1 = x_other_lags->size[0];
                    if (b_loop_ub > x_other_lags->size[0]) {
                      g_input_sizes_idx_1 = b_loop_ub;
                    }
                  }
                }

                if ((x_other_lags->size[0] != g_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != g_input_sizes_idx_1) &&
                    ((input_sizes_idx_1 != 0) && (c_input_sizes_idx_1 -
                      d_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (g_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  e_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  e_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                     (c_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  h_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  h_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = input_sizes_idx_1;
                b_loop_ub = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                    b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = g_input_sizes_idx_1;
                b_loop_ub = e_input_sizes_idx_1 + h_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_other_lags_data[c_i + g_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = h_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i
                      + e_input_sizes_idx_1)] = b0_m_data[c_i +
                      g_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_other_lags_data[i] = Bayes_irfs_median_data[i];
                }
              } else {
                jj = (p + 1.0) - j;
                sig2g1 = sr_first_data - j;
                if (jj > sig2g1) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &kd_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &yi_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &aj_emlrtBCI);
                  }

                  loop_ub = (int)sig2g1;
                }

                if (N < 1) {
                  rtDynamicBoundsError(1, 1, N, &ti_emlrtBCI);
                }

                if (d_i - 1 > N) {
                  rtDynamicBoundsError(d_i - 1, 1, N, &ui_emlrtBCI);
                }

                if (jj > sig2g1) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &jd_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)jj, 1, endogenous_variables->size
                                         [0], &wi_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       endogenous_variables->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         endogenous_variables->size[0],
                                         &xi_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)sig2g1;
                }

                if (d_i + 1 > N) {
                  e_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (d_i + 1 > N) {
                    rtDynamicBoundsError(d_i + 1, 1, N, &vi_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = d_i;
                  b_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  f_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  f_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                  if (f_input_sizes_idx_1 == 0) {
                    b_loop_ub = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                    if ((b_loop_ub != 0) && (b_input_sizes_idx_1 -
                         e_input_sizes_idx_1 != 0)) {
                      f_input_sizes_idx_1 = b_loop_ub;
                    } else {
                      f_input_sizes_idx_1 = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        f_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                      }

                      if (b_loop_ub > f_input_sizes_idx_1) {
                        f_input_sizes_idx_1 = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != f_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - input_sizes_idx_1;
                if ((b_loop_ub != f_input_sizes_idx_1) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                c_input_sizes_idx_1 -= d_input_sizes_idx_1;
                if ((c_input_sizes_idx_1 != f_input_sizes_idx_1) &&
                    ((c_input_sizes_idx_1 != 0) && (b_input_sizes_idx_1 -
                      e_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (f_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  g_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  g_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  h_input_sizes_idx_1 = (signed char)(d_i - 1);
                } else {
                  h_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (b_input_sizes_idx_1 - e_input_sizes_idx_1 != 0))) {
                  b_sizes_idx_1 = (signed char)(b_input_sizes_idx_1 -
                    e_input_sizes_idx_1);
                } else {
                  b_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = b_loop_ub;
                b_endogenous_variables->size[1] = d_i - 1;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (i = 0; i <= d_i - 2; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
                b_loop_ub = b_input_sizes_idx_1 - e_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * (e_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = f_input_sizes_idx_1;
                b_loop_ub = (g_input_sizes_idx_1 + h_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < g_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < f_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = x_other_lags_data[c_i + f_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = h_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < f_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i
                      + g_input_sizes_idx_1)] = b0_m_data[c_i +
                      f_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < f_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] *
                      ((i + g_input_sizes_idx_1) + h_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[c_i + f_input_sizes_idx_1 * i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (i = 0; i < loop_ub; i++) {
                  x_other_lags_data[i] = Bayes_irfs_median_data[i];
                }
              }
            }

            if (b2) {
              jj = (p + 1.0) - j;
              sig2g1 = sr_first_data - j;
              if (jj > sig2g1) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (jj != (int)floor(jj)) {
                  rtIntegerError(jj, &hd_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > opts->
                                      block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)jj, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &pi_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)jj - 1;
                if (((int)sig2g1 < 1) || ((int)sig2g1 >
                     opts->block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sig2g1, 1,
                                       opts->block_exogenous_controls->size[0],
                                       &qi_emlrtBCI);
                }

                loop_ub = (int)sig2g1;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (opts->block_exogenous_controls->size[1]
                     != 0)) {
                  input_sizes_idx_1 = b_loop_ub;
                } else {
                  input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (opts->block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (opts->block_exogenous_controls->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)
                  opts->block_exogenous_controls->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              sizes_idx_1 = opts->block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] = opts->block_exogenous_controls->size
                [1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    opts->block_exogenous_controls->data[(c_input_sizes_idx_1 +
                    c_i) + opts->block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = input_sizes_idx_1;
              i6 = b_input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = i6;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    b_input_sizes_idx_1)] = b_prmtr_lag_store_data[c_i +
                    input_sizes_idx_1 * i];
                }
              }

              g_input_sizes_idx_1 = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = i6;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }

              if ((ld == 1.0) && (ps == 0.0)) {
                if (jj > sig2g1) {
                  e_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &gd_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > opts->
                                        block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)jj, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &ni_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       opts->block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &oi_emlrtBCI);
                  }

                  b_loop_ub = (int)sig2g1;
                }

                jj = p - j;
                sig2g1 = (sr_first_data - 1.0) - j;
                if (jj > sig2g1) {
                  f_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (jj != (int)floor(jj)) {
                    rtIntegerError(jj, &fd_emlrtDCI);
                  }

                  if (((int)jj < 1) || ((int)jj > opts->
                                        block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)jj, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &li_emlrtBCI);
                  }

                  f_input_sizes_idx_1 = (int)jj - 1;
                  if (((int)sig2g1 < 1) || ((int)sig2g1 >
                       opts->block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)sig2g1, 1,
                                         opts->block_exogenous_controls->size[0],
                                         &mi_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)sig2g1;
                }

                b_input_sizes_idx_1 = b_loop_ub - e_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - f_input_sizes_idx_1;
                if ((b_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1,
                    input_sizes_idx_1, &vb_emlrtECI);
                }

                sig2g1 = (double)(x->size[1] - opts->
                                  block_exogenous_controls->size[1]) + 1.0;
                if (sig2g1 > x->size[1]) {
                  d_input_sizes_idx_1 = 0;
                  i6 = 0;
                } else {
                  loop_ub = (int)sig2g1;
                  if ((sig2g1 < 1.0) || (loop_ub > i6)) {
                    rtDynamicBoundsError(loop_ub, 1, i6, &ji_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = loop_ub - 1;
                  if (i6 < 1) {
                    rtDynamicBoundsError(i6, 1, i6, &ki_emlrtBCI);
                  }
                }

                if (b_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = b_input_sizes_idx_1;
                  Bayes_irfs->size[1] = opts->block_exogenous_controls->size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < sizes_idx_1; i++) {
                    loop_ub = (b_input_sizes_idx_1 / 2) << 1;
                    b_loop_ub = loop_ub - 2;
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      _mm_storeu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size[0] *
                                    i], _mm_sub_pd(_mm_loadu_pd
                        (&opts->block_exogenous_controls->data
                         [(e_input_sizes_idx_1 + c_i) +
                         opts->block_exogenous_controls->size[0] * i]),
                        _mm_loadu_pd(&opts->block_exogenous_controls->data
                                     [(f_input_sizes_idx_1 + c_i) +
                                     opts->block_exogenous_controls->size[0] * i])));
                    }

                    for (c_i = loop_ub; c_i < b_input_sizes_idx_1; c_i++) {
                      Bayes_irfs_data[c_i + Bayes_irfs->size[0] * i] =
                        opts->block_exogenous_controls->data
                        [(e_input_sizes_idx_1 + c_i) +
                        opts->block_exogenous_controls->size[0] * i] -
                        opts->block_exogenous_controls->data
                        [(f_input_sizes_idx_1 + c_i) +
                        opts->block_exogenous_controls->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, opts, e_input_sizes_idx_1,
                                     b_loop_ub, f_input_sizes_idx_1,
                                     c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = i6 - d_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &wb_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    x_data[c_i + x->size[0] * (d_input_sizes_idx_1 + i)] =
                      Bayes_irfs_data[c_i + input_sizes[0] * i];
                  }
                }
              }
            }

            if (leads == 1.0) {
              jj = (p + 1.0) - j;
              sig2g1 = sr_first_data - j;
              if (jj > sig2g1) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (jj != (int)floor(jj)) {
                  rtIntegerError(jj, &ed_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > shock_series->size[0])) {
                  rtDynamicBoundsError((int)jj, 1, shock_series->size[0],
                                       &hi_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)jj - 1;
                if (((int)sig2g1 < 1) || ((int)sig2g1 > shock_series->size[0]))
                {
                  rtDynamicBoundsError((int)sig2g1, 1, shock_series->size[0],
                                       &ii_emlrtBCI);
                }

                loop_ub = (int)sig2g1;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  e_input_sizes_idx_1 = b_loop_ub;
                } else {
                  e_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    e_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_prmtr_lag_store->size[1] = k;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < k; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    shock_series_data[(c_input_sizes_idx_1 + c_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + e_input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    input_sizes_idx_1)] = b_prmtr_lag_store_data[c_i +
                    e_input_sizes_idx_1 * i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }
            }
          }

          if (ps == 1.0) {
            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              b_loop_ub = x->size[0];
            } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] !=
                        0)) {
              b_loop_ub = x_other_lags->size[0];
            } else {
              b_loop_ub = x->size[0];
              if (x_other_lags->size[0] > x->size[0]) {
                b_loop_ub = x_other_lags->size[0];
              }
            }

            if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((x_other_lags->size[0] != b_loop_ub) && ((x_other_lags->size[0]
                  != 0) && (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_loop_ub == 0);
            if (empty_non_axis_sizes || b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
                 (x_other_lags->size[1] != 0))) {
              input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = b_loop_ub;
            b_input_sizes_idx_1 = c_input_sizes_idx_1 + input_sizes_idx_1;
            Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                  x_data[c_i + b_loop_ub * i];
              }
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_loop_ub; c_i++) {
                Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                  c_input_sizes_idx_1)] = x_other_lags_data[c_i + b_loop_ub * i];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = Bayes_irfs_median_data[i];
            }

            x_other_lags->size[0] = 0;
            x_other_lags->size[1] = 0;
          }

          b_b = x->size[1];
          if (h > 0.0) {
            j = 0.0;
            if (h > 1.0) {
              j = h - 1.0;
            }

            while (j <= h - 1.0) {
              jj = (p + 1.0) + j;
              sig2g1 = sr_first_data + j;
              if (jj > sig2g1) {
                b_loop_ub = 0;
                loop_ub = 0;
              } else {
                if (jj != (int)floor(jj)) {
                  rtIntegerError(jj, &qd_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > (int)errors_rows)) {
                  rtDynamicBoundsError((int)jj, 1, (int)errors_rows,
                                       &oj_emlrtBCI);
                }

                b_loop_ub = (int)jj - 1;
                if (sig2g1 != (int)sig2g1) {
                  rtIntegerError(sig2g1, &rd_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 > (int)errors_rows)) {
                  rtDynamicBoundsError((int)sig2g1, 1, (int)errors_rows,
                                       &pj_emlrtBCI);
                }

                loop_ub = (int)sig2g1;
              }

              input_sizes_idx_1 = (int)((double)N * j + (double)d_i);
              if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_loop_ub)) {
                rtDynamicBoundsError(input_sizes_idx_1, 1, c_loop_ub,
                                     &nj_emlrtBCI);
              }

              b_input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                betag1j_data[i] = errors_g_data[(b_loop_ub + i) + errors_g->
                  size[0] * (input_sizes_idx_1 - 1)];
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                b_loop_ub = x->size[0];
              } else if (b_input_sizes_idx_1 != 0) {
                b_loop_ub = b_input_sizes_idx_1;
              } else {
                b_loop_ub = x->size[0];
                if (x->size[0] < 0) {
                  b_loop_ub = 0;
                }
              }

              if ((x->size[0] != b_loop_ub) && ((x->size[0] != 0) && (x->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b_input_sizes_idx_1 != b_loop_ub) && (b_input_sizes_idx_1 !=
                   0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = b_loop_ub;
              input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
              Bayes_irfs_median->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[c_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }

              j++;
            }
          }

          n_xnd = x->size[1];
          if (leads == 1.0) {
            for (j = 1.0; j <= fmin(p_max, h); j++) {
              jj = (p + 1.0) + j;
              sig2g1 = sr_first_data + j;
              if (jj > sig2g1) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (jj != (int)floor(jj)) {
                  rtIntegerError(jj, &sd_emlrtDCI);
                }

                if (((int)jj < 1) || ((int)jj > shock_series->size[0])) {
                  rtDynamicBoundsError((int)jj, 1, shock_series->size[0],
                                       &qj_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)jj - 1;
                if (sig2g1 != (int)sig2g1) {
                  rtIntegerError(sig2g1, &td_emlrtDCI);
                }

                if (((int)sig2g1 < 1) || ((int)sig2g1 > shock_series->size[0]))
                {
                  rtDynamicBoundsError((int)sig2g1, 1, shock_series->size[0],
                                       &rj_emlrtBCI);
                }

                loop_ub = (int)sig2g1;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                b_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  b_input_sizes_idx_1 = b_loop_ub;
                } else {
                  b_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    b_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != b_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                h_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                h_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (i = 0; i < k; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b0_m_data[c_i + c_shock_series->size[0] * i] =
                    shock_series_data[(c_input_sizes_idx_1 + c_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = b_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + h_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i] =
                    x_data[c_i + b_input_sizes_idx_1 * i];
                }
              }

              loop_ub = h_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i +
                    input_sizes_idx_1)] = b0_m_data[c_i + b_input_sizes_idx_1 *
                    i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = Bayes_irfs_median_data[i];
              }
            }
          }

          if ((smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              input_sizes_idx_1 = -1;
              loop_ub = -1;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &ud_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                     &vj_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 2;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                     &wj_emlrtBCI);
              }

              loop_ub = (int)sr_first_data - 1;
            }

            if (k < 1) {
              d_input_sizes_idx_1 = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              d_input_sizes_idx_1 = k;
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &tj_emlrtBCI);
              }

              if (k > prmtr_level_store->size[1]) {
                rtDynamicBoundsError(k, 1, prmtr_level_store->size[1],
                                     &uj_emlrtBCI);
              }

              c_input_sizes_idx_1 = k;
            }

            b_loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((b_loop_ub < 1) || (b_loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(b_loop_ub, 1, prmtr_level_store->size[0],
                                   &sj_emlrtBCI);
            }

            input_sizes[1] = c_input_sizes_idx_1;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              e_tmp_data[i] = prmtr_level_store_data[(b_loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            b_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
            loop_ub = d_shock_series->size[0] * d_shock_series->size[1];
            d_shock_series->size[0] = b_input_sizes_idx_1;
            d_shock_series->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(d_shock_series, loop_ub);
            b0_m_data = d_shock_series->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                b0_m_data[c_i + d_shock_series->size[0] * i] =
                  shock_series_data[((input_sizes_idx_1 + c_i) +
                                     shock_series->size[0] * i) + 1];
              }
            }

            d_dynamic_size_checks(d_shock_series, input_sizes,
                                  d_input_sizes_idx_1, c_input_sizes_idx_1);
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              posterior_moments_data[i] = 0.0;
            }

            for (i = 0; i < d_input_sizes_idx_1; i++) {
              jj = e_tmp_data[i];
              loop_ub = (b_input_sizes_idx_1 / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                _mm_storeu_pd(&posterior_moments_data[c_i], _mm_add_pd
                              (_mm_loadu_pd(&posterior_moments_data[c_i]),
                               _mm_mul_pd(_mm_loadu_pd(&shock_series_data
                  [((input_sizes_idx_1 + c_i) + shock_series->size[0] * i) + 1]),
                  _mm_set1_pd(jj))));
              }

              for (c_i = loop_ub; c_i < b_input_sizes_idx_1; c_i++) {
                posterior_moments_data[c_i] += shock_series_data
                  [((input_sizes_idx_1 + c_i) + shock_series->size[0] * i) + 1] *
                  jj;
              }
            }

            loop_ub = y->size[0];
            if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1)
                 && (posterior_moments->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
                &ac_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              b_loop_ub = (y->size[0] / 2) << 1;
              input_sizes_idx_1 = b_loop_ub - 2;
              for (i = 0; i <= input_sizes_idx_1; i += 2) {
                _mm_storeu_pd(&y_data[i], _mm_sub_pd(_mm_loadu_pd(&y_data[i]),
                  _mm_loadu_pd(&posterior_moments_data[i])));
              }

              for (i = b_loop_ub; i < loop_ub; i++) {
                y_data[i] -= posterior_moments_data[i];
              }
            } else {
              c_minus(y, posterior_moments);
              y_data = y->data;
            }
          }

          loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
          Bayes_irfs_lower->size[0] = x->size[0];
          Bayes_irfs_lower->size[1] = x->size[1];
          emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
          Bayes_irfs_lower_data = Bayes_irfs_lower->data;
          loop_ub = x->size[0] * x->size[1];
          for (i = 0; i < loop_ub; i++) {
            Bayes_irfs_lower_data[i] = x_data[i];
          }
        }

        /* =================  PRIOR PARAMETERS ==================== */
        d_input_sizes_idx_1 = Bayes_irfs_lower->size[1];
        loop_ub = b0_m->size[0];
        b0_m->size[0] = Bayes_irfs_lower->size[1];
        emxEnsureCapacity_real_T(b0_m, loop_ub);
        b0_m_data = b0_m->data;
        for (i = 0; i < d_input_sizes_idx_1; i++) {
          b0_m_data[i] = 0.0;
        }

        eye(Bayes_irfs_lower->size[1], Bayes_irfs_upper);
        Bayes_irfs_upper_data = Bayes_irfs_upper->data;
        loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
        b_loop_ub = (loop_ub / 2) << 1;
        input_sizes_idx_1 = b_loop_ub - 2;
        for (i = 0; i <= input_sizes_idx_1; i += 2) {
          _mm_storeu_pd(&Bayes_irfs_upper_data[i], _mm_mul_pd(_mm_set1_pd
            (1.0E+10), _mm_loadu_pd(&Bayes_irfs_upper_data[i])));
        }

        for (i = b_loop_ub; i < loop_ub; i++) {
          Bayes_irfs_upper_data[i] *= 1.0E+10;
        }

        if (smoothing == 1.0) {
          if ((h < peak) && (h > 0.0)) {
            if (l < 1.0) {
              input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &gh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &hh_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &ih_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &jh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            sig2g1 = 8.0 / ((base + peak) - h);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &cc_emlrtBCI);
            }

            jj = sige2_data[d_i - 1] * (sig2g1 * sig2g1);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            b_loop_ub = (loop_ub / 2) << 1;
            c_input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= c_input_sizes_idx_1; i += 2) {
              _mm_storeu_pd(&Bayes_irfs_data[i], _mm_mul_pd(_mm_set1_pd(jj),
                _mm_loadu_pd(&Bayes_irfs_data[i])));
            }

            for (i = b_loop_ub; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= jj;
            }

            result[0] = input_sizes_idx_1;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &n_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_upper_data[c_i + Bayes_irfs_upper->size[0] * i] =
                  Bayes_irfs_data[c_i + input_sizes_idx_1 * i];
              }
            }

            if (l < 1.0) {
              input_sizes_idx_1 = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &eh_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &fh_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &dc_emlrtBCI);
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              e_tmp_data[i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            if (l < 1.0) {
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &ch_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &dh_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            jj = rt_powd_snf(gamma_lr, peak - h);
            loop_ub = (input_sizes_idx_1 / 2) << 1;
            b_loop_ub = loop_ub - 2;
            for (i = 0; i <= b_loop_ub; i += 2) {
              r5 = _mm_loadu_pd(&e_tmp_data[0]);
              _mm_storeu_pd(&f_tmp_data[0], _mm_mul_pd(_mm_set1_pd(1.0 - jj), r5));
            }

            for (i = loop_ub; i < input_sizes_idx_1; i++) {
              f_tmp_data[i] = (1.0 - jj) * e_tmp_data[i];
            }

            if (c_input_sizes_idx_1 != input_sizes_idx_1) {
              rtSizeEq1DError(c_input_sizes_idx_1, input_sizes_idx_1,
                              &o_emlrtECI);
            }

            for (i = 0; i < c_input_sizes_idx_1; i++) {
              b0_m_data[i] = f_tmp_data[i];
            }
          }

          if ((h >= peak) && (h > 0.0)) {
            if (l < 1.0) {
              input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &xg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &yg_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &ah_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &bh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            jj = 8.0 / ((base + h) - peak);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &ec_emlrtBCI);
            }

            jj = sige2_data[d_i - 1] * (jj * jj);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            b_loop_ub = (loop_ub / 2) << 1;
            c_input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= c_input_sizes_idx_1; i += 2) {
              _mm_storeu_pd(&Bayes_irfs_data[i], _mm_mul_pd(_mm_set1_pd(jj),
                _mm_loadu_pd(&Bayes_irfs_data[i])));
            }

            for (i = b_loop_ub; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= jj;
            }

            result[0] = input_sizes_idx_1;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &p_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                Bayes_irfs_upper_data[c_i + Bayes_irfs_upper->size[0] * i] =
                  Bayes_irfs_data[c_i + input_sizes_idx_1 * i];
              }
            }

            if (l < 1.0) {
              input_sizes_idx_1 = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &vg_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &wg_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &fc_emlrtBCI);
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              e_tmp_data[i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            if (l < 1.0) {
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &tg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &ug_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            jj = rt_powd_snf(gamma_lr, h - peak);
            loop_ub = (input_sizes_idx_1 / 2) << 1;
            b_loop_ub = loop_ub - 2;
            for (i = 0; i <= b_loop_ub; i += 2) {
              r5 = _mm_loadu_pd(&e_tmp_data[0]);
              _mm_storeu_pd(&f_tmp_data[0], _mm_mul_pd(_mm_set1_pd(jj - 1.0), r5));
            }

            for (i = loop_ub; i < input_sizes_idx_1; i++) {
              f_tmp_data[i] = (jj - 1.0) * e_tmp_data[i];
            }

            if (c_input_sizes_idx_1 != input_sizes_idx_1) {
              rtSizeEq1DError(c_input_sizes_idx_1, input_sizes_idx_1,
                              &q_emlrtECI);
            }

            for (i = 0; i < c_input_sizes_idx_1; i++) {
              b0_m_data[i] = f_tmp_data[i];
            }
          }
        }

        if (h > 0.0) {
          j = 0.0;
          jj = 0.0;
          if (h > 1.0) {
            jj = h - 1.0;
          }

          while (jj <= h - 1.0) {
            loop_ub = (int)(((double)b_b + 1.0) + j);
            if ((loop_ub < 1) || (loop_ub > d_input_sizes_idx_1)) {
              rtDynamicBoundsError(loop_ub, 1, d_input_sizes_idx_1, &gc_emlrtBCI);
            }

            b0_m_data[loop_ub - 1] = rt_powd_snf(0.75, (h - 1.0) - jj);
            sig2g1 = 0.3333333333333333 / (h - jj);
            if (loop_ub > Bayes_irfs_upper->size[0]) {
              rtDynamicBoundsError(loop_ub, 1, Bayes_irfs_upper->size[0],
                                   &hc_emlrtBCI);
            }

            if (loop_ub > Bayes_irfs_upper->size[1]) {
              rtDynamicBoundsError(loop_ub, 1, Bayes_irfs_upper->size[1],
                                   &ic_emlrtBCI);
            }

            Bayes_irfs_upper_data[(loop_ub + Bayes_irfs_upper->size[0] *
              (loop_ub - 1)) - 1] = sig2g1 * sig2g1;
            j++;
            jj++;
          }
        }

        if ((opts->impact_prior == 1.0) && (h == 0.0)) {
          if ((d_i == 1) && (opts->proxy_first == 1.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError((int)l, 1, opts->norm_sign.size[0],
                                     &lg_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &mg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &ng_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &r_emlrtECI);
            }

            for (i = 0; i < b_loop_ub; i++) {
              b0_m_data[i] = opts->norm_sign.data[i];
            }

            if (l < 1.0) {
              c_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &hg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &ig_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &jg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &kg_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (loop_ub < 1) {
              rtDynamicBoundsError(1, 1, loop_ub, &jc_emlrtBCI);
            }

            jj = sige2_data[0] * 0.25;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            b_loop_ub = (loop_ub / 2) << 1;
            input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= input_sizes_idx_1; i += 2) {
              _mm_storeu_pd(&Bayes_irfs_data[i], _mm_mul_pd(_mm_set1_pd(jj),
                _mm_loadu_pd(&Bayes_irfs_data[i])));
            }

            for (i = b_loop_ub; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= jj;
            }

            result[0] = c_input_sizes_idx_1;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &s_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                Bayes_irfs_upper_data[c_i + Bayes_irfs_upper->size[0] * i] =
                  Bayes_irfs_data[c_i + c_input_sizes_idx_1 * i];
              }
            }
          } else {
            if (l < 1.0) {
              c_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &pg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &qg_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &rg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &sg_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &og_emlrtBCI);
            }

            jj = sige2_data[d_i - 1] * 225.0;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            b_loop_ub = (loop_ub / 2) << 1;
            input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= input_sizes_idx_1; i += 2) {
              _mm_storeu_pd(&Bayes_irfs_data[i], _mm_mul_pd(_mm_set1_pd(jj),
                _mm_loadu_pd(&Bayes_irfs_data[i])));
            }

            for (i = b_loop_ub; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= jj;
            }

            result[0] = c_input_sizes_idx_1;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &rb_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                Bayes_irfs_upper_data[c_i + Bayes_irfs_upper->size[0] * i] =
                  Bayes_irfs_data[c_i + c_input_sizes_idx_1 * i];
              }
            }
          }
        }

        if (iv == 1.0) {
          b_loop_ub = z->size[1];
          loop_ub = b0s1_m->size[0];
          b0s1_m->size[0] = z->size[1];
          emxEnsureCapacity_real_T(b0s1_m, loop_ub);
          b0s1_m_data = b0s1_m->data;
          for (i = 0; i < b_loop_ub; i++) {
            b0s1_m_data[i] = 0.0;
          }

          eye(z->size[1], b0s1_v);
          b0s1_v_data = b0s1_v->data;
          loop_ub = b0s1_v->size[0] * b0s1_v->size[1];
          b_loop_ub = (loop_ub / 2) << 1;
          input_sizes_idx_1 = b_loop_ub - 2;
          for (i = 0; i <= input_sizes_idx_1; i += 2) {
            _mm_storeu_pd(&b0s1_v_data[i], _mm_mul_pd(_mm_set1_pd(1.0E+10),
              _mm_loadu_pd(&b0s1_v_data[i])));
          }

          for (i = b_loop_ub; i < loop_ub; i++) {
            b0s1_v_data[i] *= 1.0E+10;
          }

          if (opts->prior_iv == 1.0) {
            if (k < 1) {
              loop_ub = 0;
            } else {
              if (z->size[1] < 1) {
                rtDynamicBoundsError(1, 1, z->size[1], &fg_emlrtBCI);
              }

              if (k > z->size[1]) {
                rtDynamicBoundsError(k, 1, z->size[1], &gg_emlrtBCI);
              }

              loop_ub = k;
            }

            if (loop_ub != norm_sign_z->size[0]) {
              rtSizeEq1DError(loop_ub, norm_sign_z->size[0], &t_emlrtECI);
            }

            for (i = 0; i < loop_ub; i++) {
              b0s1_m_data[i] = norm_sign_z_data[i];
            }

            /* norm_sign_z (length k, one entry per instrument column), not norm_sign (length l, one per side) -- see norm_sign_z's definition above */
            if (k < 1) {
              c_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (b0s1_v->size[0] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[0], &bg_emlrtBCI);
              }

              if (k > b0s1_v->size[0]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[0], &cg_emlrtBCI);
              }

              c_input_sizes_idx_1 = k;
              if (b0s1_v->size[1] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[1], &dg_emlrtBCI);
              }

              if (k > b0s1_v->size[1]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[1], &eg_emlrtBCI);
              }

              b_input_sizes_idx_1 = k;
            }

            eye(k, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            b_loop_ub = (loop_ub / 2) << 1;
            input_sizes_idx_1 = b_loop_ub - 2;
            for (i = 0; i <= input_sizes_idx_1; i += 2) {
              _mm_storeu_pd(&Bayes_irfs_data[i], _mm_mul_pd(_mm_set1_pd(0.25),
                _mm_loadu_pd(&Bayes_irfs_data[i])));
            }

            for (i = b_loop_ub; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= 0.25;
            }

            result[0] = c_input_sizes_idx_1;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &u_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                b0s1_v_data[c_i + b0s1_v->size[0] * i] = Bayes_irfs_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }
          }
        }

        loop_ub = sige2->size[0] * sige2->size[1];
        if (d_i > loop_ub) {
          rtDynamicBoundsError(d_i, 1, loop_ub, &kc_emlrtBCI);
        }

        d0 = 52.0 * sige2_data[d_i - 1];
        if (loop_ub < 1) {
          rtDynamicBoundsError(1, 1, loop_ub, &lc_emlrtBCI);
        }

        j = 52.0 * sige2_data[0];
        if (g == 1.0) {
          sig2g1 = (((double)d_i - 1.0) * (h_max + 1.0) + h) + 1.0;
          if (sig2g1 != (int)floor(sig2g1)) {
            rtIntegerError(sig2g1, &dc_emlrtDCI);
          }

          if (((int)sig2g1 < 1) || ((int)sig2g1 > prmtr_point_store->size[0])) {
            rtDynamicBoundsError((int)sig2g1, 1, prmtr_point_store->size[0],
                                 &mc_emlrtBCI);
          }

          loop_ub = betagl->size[0];
          betagl->size[0] = d_loop_ub;
          emxEnsureCapacity_real_T(betagl, loop_ub);
          b0_m_data = betagl->data;
          for (i = 0; i < d_loop_ub; i++) {
            b0_m_data[i] = prmtr_point_store_data[((int)sig2g1 +
              prmtr_point_store->size[0] * i) - 1];
          }

          if (iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_point_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_point_store->size[0],
                                     &nf_emlrtBCI);
              }

              if ((int)l > prmtr1_point_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_point_store->size[0],
                                     &of_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            input_sizes_idx_1 = prmtr1_point_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_point_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (i = 0; i < b_loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                betagl1_data[c_i + betagl1->size[0] * i] =
                  prmtr1_point_store_data[i + prmtr1_point_store->size[0] * c_i];
              }
            }

            loop_ub = betagl->size[0];
            betagl->size[0] += (int)l;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            loop_ub = (int)l;
            for (i = 0; i < loop_ub; i++) {
              b0_m_data[d_loop_ub + i] = 0.0;
            }
          }

          if (h > 0.0) {
            loop_ub = betagl->size[0];
            b_loop_ub = betagl->size[0];
            betagl->size[0]++;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            b0_m_data[loop_ub] = 0.0;
          }

          if ((leads == 1.0) && (h > 0.0)) {
            input_sizes_idx_1 = betagl->size[0];
            sig2g1 = (double)k * fmin(h, p_max);
            if (!(sig2g1 >= 0.0)) {
              rtNonNegativeError(sig2g1, &ec_emlrtDCI);
            }

            loop_ub = (int)floor(sig2g1);
            if (sig2g1 != loop_ub) {
              rtIntegerError(sig2g1, &fc_emlrtDCI);
            }

            b_loop_ub = betagl->size[0];
            b_input_sizes_idx_1 = (int)sig2g1;
            betagl->size[0] += b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            if (b_input_sizes_idx_1 != loop_ub) {
              rtIntegerError(sig2g1, &gc_emlrtDCI);
            }

            for (i = 0; i < b_input_sizes_idx_1; i++) {
              b0_m_data[input_sizes_idx_1 + i] = 0.0;
            }
          }
        } else {
          if (iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_lag_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0],
                                     &vf_emlrtBCI);
              }

              if ((int)l > prmtr1_lag_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                     &wf_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            input_sizes_idx_1 = prmtr1_lag_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_lag_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (i = 0; i < b_loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                betagl1_data[c_i + betagl1->size[0] * i] =
                  prmtr1_lag_store_data[i + prmtr1_lag_store->size[0] * c_i];
              }
            }

            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &tf_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &uf_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            input_sizes_idx_1 = (int)((double)N * h + (double)d_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, i2, &pf_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (i = 0; i < b_loop_ub; i++) {
              b0_m_data[i] = prmtr_lag_store_data[(input_sizes_idx_1 +
                prmtr_lag_store->size[0] * i) - 1];
            }
          } else {
            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &yf_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &ag_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            input_sizes_idx_1 = (int)((double)N * h + (double)d_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, i2, &xf_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (i = 0; i < b_loop_ub; i++) {
              b0_m_data[i] = prmtr_lag_store_data[(input_sizes_idx_1 +
                prmtr_lag_store->size[0] * i) - 1];
            }
          }

          if ((leads == 1.0) && (h > 0.0)) {
            sig2g1 = (double)k * fmin(p_max, h);
            if (sig2g1 < 1.0) {
              b_loop_ub = 0;
            } else {
              if (leads_lag_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, leads_lag_store->size[1],
                                     &rf_emlrtBCI);
              }

              if (sig2g1 != (int)floor(sig2g1)) {
                rtIntegerError(sig2g1, &sc_emlrtDCI);
              }

              if (((int)sig2g1 < 1) || ((int)sig2g1 > leads_lag_store->size[1]))
              {
                rtDynamicBoundsError((int)sig2g1, 1, leads_lag_store->size[1],
                                     &sf_emlrtBCI);
              }

              b_loop_ub = (int)sig2g1;
            }

            input_sizes_idx_1 = betagl->size[0];
            loop_ub = betagl->size[0];
            betagl->size[0] += b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            sig2g1 = (double)N * h * (double)k + (double)d_i;
            if (sig2g1 != (int)sig2g1) {
              rtIntegerError(sig2g1, &rc_emlrtDCI);
            }

            if (((int)sig2g1 < 1) || ((int)sig2g1 > leads_lag_store->size[0])) {
              rtDynamicBoundsError((int)sig2g1, 1, leads_lag_store->size[0],
                                   &qf_emlrtBCI);
            }

            for (i = 0; i < b_loop_ub; i++) {
              b0_m_data[input_sizes_idx_1 + i] = leads_lag_store_data[((int)
                sig2g1 + leads_lag_store->size[0] * i) - 1];
            }
          }
        }

        /* sign restriction for this equation (see opts.sign_restrictions): [] keeps GEN_BETA's legacy hard-coded NZ restrictions; first-stage (IV) draws are never sign-restricted */
        if (opts->sign_restrictions.size[0] == 0) {
          sr_i_size[0] = 0;
          sr_i_size[1] = 0;
          input_sizes[0] = 0;
          input_sizes[1] = 0;
        } else {
          sr_i_size[0] = 1;
          sr_i_size[1] = 1;
          if (d_i > opts->sign_restrictions.size[0]) {
            rtDynamicBoundsError(d_i, 1, opts->sign_restrictions.size[0],
                                 &mf_emlrtBCI);
          }

          p = opts->sign_restrictions.data[d_i - 1];
          input_sizes[0] = 1;
          input_sizes[1] = 1;
          sr_first_data = 0.0;
        }

        /* =================START SAMPLING================ */
        if (iv == 1.0) {
          if ((d_i == 1) && (h == 0.0)) {
            v->size[0] = 0;
            v->size[1] = 0;
            if (l == 1.0) {
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &nc_emlrtBCI);
              }

              b_loop_ub = x->size[0];
              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = x_data[i];
              }

              sig2g1 = GEN_SIG(posterior_moments, z, betagl1, j, prior_only);
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &oc_emlrtBCI);
              }

              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = x_data[i];
              }

              GEN_BETA(posterior_moments, z, sig2g1, b0s1_m, b0s1_v, 1.0, 0.0,
                       1.0, opts->norm_sign.data, opts->norm_sign.size[0],
                       sign_lag, prior_only, &sr_first_data, input_sizes,
                       betag1j);
              betag1j_data = betag1j->data;
              b_loop_ub = betag1j->size[0];
              loop_ub = betag1->size[0] * betag1->size[1];
              betag1->size[0] = betag1j->size[0];
              betag1->size[1] = 1;
              emxEnsureCapacity_real_T(betag1, loop_ub);
              betag1_data = betag1->data;
              for (i = 0; i < b_loop_ub; i++) {
                betag1_data[i] = betag1j_data[i];
              }

              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &pc_emlrtBCI);
              }

              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = betag1j->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = betag1j_data[i];
              }

              b_dynamic_size_checks(z, posterior_moments, z->size[1],
                                    betag1j->size[0]);
              if ((x->size[0] != z->size[0]) && ((x->size[0] != 1) && (z->size[0]
                    != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], z->size[0], &v_emlrtECI);
              }
            } else {
              g_input_sizes_idx_1 = z->size[1];
              loop_ub = betag1->size[0] * betag1->size[1];
              betag1->size[0] = z->size[1];
              i6 = (int)l;
              betag1->size[1] = (int)l;
              emxEnsureCapacity_real_T(betag1, loop_ub);
              betag1_data = betag1->data;
              loop_ub = z->size[1] * (int)l;
              for (i = 0; i < loop_ub; i++) {
                betag1_data[i] = 0.0;
              }

              /* sized by size(z,2) (the instrument/regressor count each side's first-stage regression draws from), not size(x,2) (the number of instrumented variables) */
              if ((int)l - 1 >= 0) {
                if (k + 1 > betagl1->size[0]) {
                  i7 = 0;
                  i10 = 0;
                } else {
                  if (k + 1 > betagl1->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, betagl1->size[0],
                                         &lf_emlrtBCI);
                  }

                  i7 = k;
                  i10 = betagl1->size[0];
                }

                b_betagl1 = betagl1->size[0];
                if (k + 1 > b0s1_m->size[0]) {
                  i11 = 0;
                  i12 = 0;
                } else {
                  if (k + 1 > b0s1_m->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_m->size[0], &kf_emlrtBCI);
                  }

                  i11 = k;
                  i12 = b0s1_m->size[0];
                }

                b_b0s1_m = b0s1_m->size[0];
                k_loop_ub = i12 - i11;
                if (k + 1 > b0s1_v->size[0]) {
                  i9 = 0;
                  i8 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[0], &jf_emlrtBCI);
                  }

                  i9 = k;
                  i8 = b0s1_v->size[0];
                }

                if (k + 1 > b0s1_v->size[1]) {
                  i13 = 0;
                  i14 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[1]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[1], &if_emlrtBCI);
                  }

                  i13 = k;
                  i14 = b0s1_v->size[1];
                }

                b_b0s1_v = b0s1_v->size[0];
                c_b0s1_v = b0s1_v->size[1];
                l_loop_ub = i14 - i13;
                if (k + 1 > z->size[1]) {
                  i15 = 0;
                  i16 = 0;
                } else {
                  if (k + 1 > z->size[1]) {
                    rtDynamicBoundsError(k + 1, 1, z->size[1], &hf_emlrtBCI);
                  }

                  i15 = k;
                  i16 = z->size[1];
                }

                b_z = z->size[1];
                m_loop_ub = i16 - i15;
                n_loop_ub = i10 - i7;
                i17 = z->size[0];
                i18 = z->size[1];
              }

              if (i6 - 1 >= 0) {
                j_loop_ub = i8 - i9;
              }

              for (m = 0; m < i6; m++) {
                jj = (((double)m + 1.0) - 1.0) * group_size + 1.0;
                sig2g1 = ((double)m + 1.0) * group_size;
                if (rtIsNaN(jj) || rtIsNaN(sig2g1)) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  grp->size[1] = 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  grp_data[0] = rtNaN;
                } else if (sig2g1 < jj) {
                  grp->size[0] = 1;
                  grp->size[1] = 0;
                } else if ((rtIsInf(jj) || rtIsInf(sig2g1)) && (jj == sig2g1)) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  grp->size[1] = 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  grp_data[0] = rtNaN;
                } else if (floor(jj) == jj) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  c_input_sizes_idx_1 = (int)(sig2g1 - jj);
                  grp->size[1] = c_input_sizes_idx_1 + 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  loop_ub = ((c_input_sizes_idx_1 + 1) / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i <= b_loop_ub; i += 2) {
                    dv[0] = i;
                    dv[1] = i + 1;
                    r5 = _mm_loadu_pd(&dv[0]);
                    _mm_storeu_pd(&grp_data[i], _mm_add_pd(_mm_set1_pd(jj), r5));
                  }

                  for (i = loop_ub; i <= c_input_sizes_idx_1; i++) {
                    grp_data[i] = jj + (double)i;
                  }
                } else {
                  eml_float_colon(jj, sig2g1, grp);
                  grp_data = grp->data;
                }

                /* side j's own group of instrument columns (rows of betagl1/b0s1_m/b0s1_v, columns of z) -- group_size==1 reduces this exactly to the original single-column-j design */
                f_input_sizes_idx_1 = grp->size[1];
                loop_ub = betagl1j_tmp->size[0];
                betagl1j_tmp->size[0] = grp->size[1];
                emxEnsureCapacity_real_T(betagl1j_tmp, loop_ub);
                betagl1j_tmp_data = betagl1j_tmp->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  betagl1j_tmp_data[i] = grp_data[i];
                }

                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  if (betagl1j_tmp_data[i] != (int)floor(betagl1j_tmp_data[i]))
                  {
                    rtIntegerError(betagl1j_tmp_data[i], &oc_emlrtDCI);
                  }

                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_betagl1)) {
                    rtDynamicBoundsError(loop_ub, 1, b_betagl1, &le_emlrtBCI);
                  }
                }

                if (m + 1 > betagl1->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, betagl1->size[1], &me_emlrtBCI);
                }

                /* k+1 (not l+1): z's shared/control block starts after all k instrument columns, which only coincided with l+1 when k==l */
                indexShapeCheck(b0s1_m->size[0], grp->size);
                result[1] = i12 - i11;
                indexShapeCheck(b0s1_m->size[0], result);
                loop_ub = b0s1_mj->size[0];
                b0s1_mj->size[0] = (grp->size[1] + i12) - i11;
                emxEnsureCapacity_real_T(b0s1_mj, loop_ub);
                b0_m_data = b0s1_mj->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  loop_ub = (int)grp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_b0s1_m)) {
                    rtDynamicBoundsError(loop_ub, 1, b_b0s1_m, &ne_emlrtBCI);
                  }

                  b0_m_data[i] = b0s1_m_data[loop_ub - 1];
                }

                for (i = 0; i < k_loop_ub; i++) {
                  b0_m_data[i + grp->size[1]] = b0s1_m_data[i11 + i];
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = grp->size[1];
                b_prmtr_lag_store->size[1] = grp->size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < f_input_sizes_idx_1; c_i++) {
                    loop_ub = (int)betagl1j_tmp_data[c_i];
                    if ((loop_ub < 1) || (loop_ub > b_b0s1_v)) {
                      rtDynamicBoundsError(loop_ub, 1, b_b0s1_v, &oe_emlrtBCI);
                    }

                    b_loop_ub = (int)betagl1j_tmp_data[i];
                    if ((b_loop_ub < 1) || (b_loop_ub > c_b0s1_v)) {
                      rtDynamicBoundsError(b_loop_ub, 1, c_b0s1_v, &pe_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = b0s1_v_data[(loop_ub + b0s1_v->size[0] * (b_loop_ub - 1))
                      - 1];
                  }
                }

                diag(b_prmtr_lag_store, posterior_moments);
                posterior_moments_data = posterior_moments->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = j_loop_ub;
                b_prmtr_lag_store->size[1] = i14 - i13;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < l_loop_ub; i++) {
                  for (c_i = 0; c_i < j_loop_ub; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = b0s1_v_data[(i9 + c_i) + b0s1_v->size[0] * (i13 + i)];
                  }
                }

                diag(b_prmtr_lag_store, betag);
                instrumented_variables_data = betag->data;
                d_input_sizes_idx_1 = posterior_moments->size[0] + betag->size[0];
                loop_ub = betag1j->size[0];
                betag1j->size[0] = d_input_sizes_idx_1;
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                loop_ub = posterior_moments->size[0];
                for (i = 0; i < loop_ub; i++) {
                  betag1j_data[i] = posterior_moments_data[i];
                }

                loop_ub = betag->size[0];
                for (i = 0; i < loop_ub; i++) {
                  betag1j_data[i + posterior_moments->size[0]] =
                    instrumented_variables_data[i];
                }

                eye(b0s1_mj->size[0], Bayes_irfs);
                Bayes_irfs_data = Bayes_irfs->data;
                if ((d_input_sizes_idx_1 != Bayes_irfs->size[0]) &&
                    ((d_input_sizes_idx_1 != 1) && (Bayes_irfs->size[0] != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                    Bayes_irfs->size[0], &nb_emlrtECI);
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &qe_emlrtBCI);
                }

                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_z)) {
                    rtDynamicBoundsError(loop_ub, 1, b_z, &re_emlrtBCI);
                  }
                }

                b = ((z->size[0] != 0) && (betagl1j_tmp->size[0] != 0));
                if (b) {
                  c_input_sizes_idx_1 = z->size[0];
                } else if ((z->size[0] != 0) && (i16 - i15 != 0)) {
                  c_input_sizes_idx_1 = z->size[0];
                } else {
                  c_input_sizes_idx_1 = z->size[0];
                }

                if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (betagl1j_tmp->size[0] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (i16 - i15 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  input_sizes_idx_1 = betagl1j_tmp->size[0];
                } else {
                  input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((z->size[0] != 0) && (i16 - i15 !=
                      0))) {
                  sizes_idx_1 = i16 - i15;
                } else {
                  sizes_idx_1 = 0;
                }

                b_loop_ub = z->size[0];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = z->size[0];
                b_prmtr_lag_store->size[1] = grp->size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = z_data[c_i + z->size[0] * ((int)betagl1j_tmp_data[i] - 1)];
                  }
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = z->size[0];
                b_endogenous_variables->size[1] = i16 - i15;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (i = 0; i < m_loop_ub; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b0_m_data[c_i + b_endogenous_variables->size[0] * i] =
                      z_data[c_i + z->size[0] * (i15 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
                b_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * i]
                      = b_prmtr_lag_store_data[c_i + c_input_sizes_idx_1 * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                    Bayes_irfs_median_data[c_i + Bayes_irfs_median->size[0] * (i
                      + input_sizes_idx_1)] = b0_m_data[c_i +
                      c_input_sizes_idx_1 * i];
                  }
                }

                /* this side's own instrument group plus the shared/control columns -- excludes the OTHER sides' instrument groups, same exclusion-restriction logic as the original single-column design */
                e_input_sizes_idx_1 = x->size[0];
                loop_ub = r->size[0];
                r->size[0] = x->size[0];
                emxEnsureCapacity_boolean_T(r, loop_ub);
                b_shock_series_data = r->data;
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  b_shock_series_data[i] = (x_data[i + x->size[0] * m] != 0.0);
                }

                b_loop_ub = 0;
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  if (b_shock_series_data[i]) {
                    b_loop_ub++;
                  }
                }

                loop_ub = r4->size[0];
                r4->size[0] = b_loop_ub;
                emxEnsureCapacity_int32_T(r4, loop_ub);
                r7 = r4->data;
                loop_ub = 0;
                for (c_i = 0; c_i < e_input_sizes_idx_1; c_i++) {
                  if (b_shock_series_data[c_i]) {
                    r7[loop_ub] = c_i;
                    loop_ub++;
                  }
                }

                b_loop_ub = r4->size[0];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = r4->size[0];
                b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    if (r7[c_i] > Bayes_irfs_median->size[0] - 1) {
                      rtDynamicBoundsError(r7[c_i], 0, Bayes_irfs_median->size[0]
                                           - 1, &se_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = Bayes_irfs_median_data[r7[c_i] + Bayes_irfs_median->
                      size[0] * i];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = r4->size[0];
                Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (i = 0; i < loop_ub; i++) {
                  Bayes_irfs_median_data[i] = b_prmtr_lag_store_data[i];
                }

                loop_ub = betag->size[0];
                betag->size[0] = r4->size[0];
                emxEnsureCapacity_real_T(betag, loop_ub);
                instrumented_variables_data = betag->data;
                for (i = 0; i < b_loop_ub; i++) {
                  if (r7[i] > x->size[0] - 1) {
                    rtDynamicBoundsError(r7[i], 0, x->size[0] - 1, &te_emlrtBCI);
                  }

                  instrumented_variables_data[i] = x_data[r7[i] + x->size[0] * m];
                }

                loop_ub = posterior_moments->size[0];
                posterior_moments->size[0] = (betagl1j_tmp->size[0] + i10) - i7;
                emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                posterior_moments_data = posterior_moments->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  posterior_moments_data[i] = betagl1_data[((int)
                    betagl1j_tmp_data[i] + betagl1->size[0] * m) - 1];
                }

                for (i = 0; i < n_loop_ub; i++) {
                  posterior_moments_data[i + betagl1j_tmp->size[0]] =
                    betagl1_data[(i7 + i) + betagl1->size[0] * m];
                }

                sig2g1 = b_GEN_SIG(betag, Bayes_irfs_median, posterior_moments,
                                   j, prior_only);
                if (betag1j->size[0] == Bayes_irfs->size[0]) {
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = d_input_sizes_idx_1;
                  c_input_sizes_idx_1 = Bayes_irfs->size[1];
                  b_prmtr_lag_store->size[1] = Bayes_irfs->size[1];
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  for (i = 0; i < c_input_sizes_idx_1; i++) {
                    loop_ub = (betag1j->size[0] / 2) << 1;
                    b_loop_ub = loop_ub - 2;
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      r5 = _mm_loadu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size
                                        [0] * i]);
                      _mm_storeu_pd(&b_prmtr_lag_store_data[c_i +
                                    b_prmtr_lag_store->size[0] * i], _mm_mul_pd
                                    (_mm_loadu_pd(&betag1j_data[c_i]), r5));
                    }

                    for (c_i = loop_ub; c_i < d_input_sizes_idx_1; c_i++) {
                      b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                        i] = betag1j_data[c_i] * Bayes_irfs_data[c_i +
                        Bayes_irfs->size[0] * i];
                    }
                  }

                  GEN_BETA(betag, Bayes_irfs_median, sig2g1, b0s1_mj,
                           b_prmtr_lag_store, 1.0, 0.0, l, opts->norm_sign.data,
                           opts->norm_sign.size[0], sign_lag, prior_only,
                           &sr_first_data, input_sizes, betag1j);
                  betag1j_data = betag1j->data;
                } else {
                  binary_expand_op_15(betag1j, betag, Bayes_irfs_median, sig2g1,
                                      b0s1_mj, Bayes_irfs, l, opts, sign_lag,
                                      prior_only, &sr_first_data, input_sizes);
                  betag1j_data = betag1j->data;
                }

                if (group_size < 1.0) {
                  b_loop_ub = 0;
                } else {
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(1, 1, betag1j->size[0], &ff_emlrtBCI);
                  }

                  if (group_size != (int)floor(group_size)) {
                    rtIntegerError(group_size, &qc_emlrtDCI);
                  }

                  if (((int)group_size < 1) || ((int)group_size > betag1j->size
                       [0])) {
                    rtDynamicBoundsError((int)group_size, 1, betag1j->size[0],
                                         &gf_emlrtBCI);
                  }

                  b_loop_ub = (int)group_size;
                }

                result[1] = b_loop_ub;
                indexShapeCheck(betag1j->size[0], result);
                loop_ub = r2->size[0];
                r2->size[0] = grp->size[1];
                emxEnsureCapacity_int32_T(r2, loop_ub);
                r7 = r2->data;
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > g_input_sizes_idx_1)) {
                    rtDynamicBoundsError(loop_ub, 1, g_input_sizes_idx_1,
                                         &ue_emlrtBCI);
                  }

                  r7[i] = loop_ub - 1;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &ve_emlrtBCI);
                }

                rtSubAssignSizeCheck(&grp->size[1], 1, &b_loop_ub, 1,
                                     &ob_emlrtECI);
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  betag1_data[r7[i] + betag1->size[0] * m] = betag1j_data[i];
                }

                if (group_size + 1.0 > betag1j->size[0]) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (group_size + 1.0 != (int)floor(group_size + 1.0)) {
                    rtIntegerError(group_size + 1.0, &pc_emlrtDCI);
                  }

                  if (((int)(group_size + 1.0) < 1) || ((int)(group_size + 1.0) >
                       betag1j->size[0])) {
                    rtDynamicBoundsError((int)(group_size + 1.0), 1,
                                         betag1j->size[0], &df_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)(group_size + 1.0) - 1;
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(betag1j->size[0], 1, betag1j->size[0],
                                         &ef_emlrtBCI);
                  }

                  loop_ub = betag1j->size[0];
                }

                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                result[1] = b_loop_ub;
                indexShapeCheck(betag1j->size[0], result);
                if (k + 1 > betag1->size[0]) {
                  input_sizes_idx_1 = 1;
                  loop_ub = 0;
                } else {
                  if (k + 1 > g_input_sizes_idx_1) {
                    rtDynamicBoundsError(k + 1, 1, g_input_sizes_idx_1,
                                         &cf_emlrtBCI);
                  }

                  input_sizes_idx_1 = k + 1;
                  loop_ub = g_input_sizes_idx_1;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &we_emlrtBCI);
                }

                c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                loop_ub = c_input_sizes_idx_1 + 1;
                rtSubAssignSizeCheck(&loop_ub, 1, &b_loop_ub, 1, &pb_emlrtECI);
                for (i = 0; i <= c_input_sizes_idx_1; i++) {
                  betag1_data[((input_sizes_idx_1 + i) + betag1->size[0] * m) -
                    1] = betag1j_data[b_input_sizes_idx_1 + i];
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &xe_emlrtBCI);
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &ye_emlrtBCI);
                }

                loop_ub = posterior_moments->size[0];
                posterior_moments->size[0] = g_input_sizes_idx_1;
                emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                posterior_moments_data = posterior_moments->data;
                for (i = 0; i < g_input_sizes_idx_1; i++) {
                  posterior_moments_data[i] = betag1_data[i + betag1->size[0] *
                    m];
                }

                b_dynamic_size_checks(z, posterior_moments, z->size[1],
                                      betag1->size[0]);
                loop_ub = betag1j->size[0];
                betag1j->size[0] = z->size[0];
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                for (i = 0; i < i17; i++) {
                  betag1j_data[i] = 0.0;
                }

                for (i = 0; i < i18; i++) {
                  jj = betag1_data[i + betag1->size[0] * m];
                  loop_ub = (i17 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                    r5 = _mm_loadu_pd(&z_data[c_i + z->size[0] * i]);
                    _mm_storeu_pd(&betag1j_data[c_i], _mm_add_pd(_mm_loadu_pd
                      (&betag1j_data[c_i]), _mm_mul_pd(r5, _mm_set1_pd(jj))));
                  }

                  for (c_i = loop_ub; c_i < i17; c_i++) {
                    betag1j_data[c_i] += z_data[c_i + z->size[0] * i] * jj;
                  }
                }

                if ((x->size[0] != betag1j->size[0]) && ((x->size[0] != 1) &&
                     (betag1j->size[0] != 1))) {
                  emlrtDimSizeImpxCheckR2021b(x->size[0], betag1j->size[0],
                    &qb_emlrtECI);
                }

                if (x->size[0] == betag1j->size[0]) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = x->size[0];
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  loop_ub = (x->size[0] / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i <= b_loop_ub; i += 2) {
                    r5 = _mm_loadu_pd(&x_data[i + x->size[0] * m]);
                    _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(r5, _mm_loadu_pd(
                      &betag1j_data[i])));
                  }

                  for (i = loop_ub; i < e_input_sizes_idx_1; i++) {
                    betag1j_data[i] = x_data[i + x->size[0] * m] -
                      betag1j_data[i];
                  }
                } else {
                  binary_expand_op_13(betag1j, x, m);
                  betag1j_data = betag1j->data;
                }

                b = ((v->size[0] != 0) && (v->size[1] != 0));
                if (b) {
                  b_loop_ub = v->size[0];
                } else if (betag1j->size[0] != 0) {
                  b_loop_ub = betag1j->size[0];
                } else {
                  b_loop_ub = v->size[0];
                }

                if ((v->size[0] != b_loop_ub) && ((v->size[0] != 0) && (v->size
                      [1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (b_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  c_input_sizes_idx_1 = v->size[1];
                } else {
                  c_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  input_sizes_idx_1 = 1;
                } else {
                  input_sizes_idx_1 = 0;
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = b_loop_ub;
                b_input_sizes_idx_1 = c_input_sizes_idx_1 + input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i]
                      = v_data[c_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < input_sizes_idx_1; i++) {
                  for (c_i = 0; c_i < b_loop_ub; c_i++) {
                    b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[c_i];
                  }
                }

                b_loop_ub = b_prmtr_lag_store->size[0];
                loop_ub = v->size[0] * v->size[1];
                v->size[0] = b_prmtr_lag_store->size[0];
                v->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(v, loop_ub);
                v_data = v->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (i = 0; i < loop_ub; i++) {
                  v_data[i] = b_prmtr_lag_store_data[i];
                }

                if (m > 0) {
                  if (b_input_sizes_idx_1 < 1) {
                    rtDynamicBoundsError(1, 1, b_input_sizes_idx_1, &af_emlrtBCI);
                  }

                  if (b_input_sizes_idx_1 < 2) {
                    rtDynamicBoundsError(2, 1, 1, &bf_emlrtBCI);
                  }

                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
                  Bayes_irfs->size[1] = 1;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = b_loop_ub;
                  b_prmtr_lag_store->size[1] = 1;
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    Bayes_irfs_data[i] = v_data[i];
                    b_prmtr_lag_store_data[i] = v_data[i];
                  }

                  dynamic_size_checks(b_prmtr_lag_store, Bayes_irfs, v->size[0],
                                      v->size[0]);
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = 1;
                  b_prmtr_lag_store->size[1] = 1;
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  jj = 0.0;
                  for (i = 0; i < b_loop_ub; i++) {
                    jj += v_data[i] * Bayes_irfs_data[i];
                  }

                  b_prmtr_lag_store_data[0] = jj;
                  loop_ub = b_endogenous_variables->size[0] *
                    b_endogenous_variables->size[1];
                  b_endogenous_variables->size[0] = 1;
                  b_endogenous_variables->size[1] = b_loop_ub;
                  emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                  b0_m_data = b_endogenous_variables->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    b0_m_data[b_endogenous_variables->size[0] * i] = v_data[i];
                  }

                  mldivide(b_prmtr_lag_store, b_endogenous_variables, Bayes_irfs);
                  Bayes_irfs_data = Bayes_irfs->data;
                  loop_ub = posterior_moments->size[0];
                  posterior_moments->size[0] = b_loop_ub;
                  emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                  posterior_moments_data = posterior_moments->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    posterior_moments_data[i] = v_data[i + v->size[0]];
                  }

                  b_dynamic_size_checks(Bayes_irfs, posterior_moments,
                                        Bayes_irfs->size[1], v->size[0]);
                  c_input_sizes_idx_1 = Bayes_irfs->size[0];
                  input_sizes_idx_1 = Bayes_irfs->size[1];
                  loop_ub = posterior_moments->size[0];
                  posterior_moments->size[0] = Bayes_irfs->size[0];
                  emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                  posterior_moments_data = posterior_moments->data;
                  for (i = 0; i < c_input_sizes_idx_1; i++) {
                    posterior_moments_data[i] = 0.0;
                  }

                  for (i = 0; i < input_sizes_idx_1; i++) {
                    jj = v_data[i + v->size[0]];
                    loop_ub = (c_input_sizes_idx_1 / 2) << 1;
                    b_loop_ub = loop_ub - 2;
                    for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                      r5 = _mm_loadu_pd(&Bayes_irfs_data[c_i + Bayes_irfs->size
                                        [0] * i]);
                      _mm_storeu_pd(&posterior_moments_data[c_i], _mm_add_pd
                                    (_mm_loadu_pd(&posterior_moments_data[c_i]),
                                     _mm_mul_pd(r5, _mm_set1_pd(jj))));
                    }

                    for (c_i = loop_ub; c_i < c_input_sizes_idx_1; c_i++) {
                      posterior_moments_data[c_i] += Bayes_irfs_data[c_i +
                        Bayes_irfs->size[0] * i] * jj;
                    }
                  }

                  vjb_size[0] = 1;
                  vjb_size[1] = 1;
                  vjb_data = posterior_moments_data[0];
                }
              }
            }
          }

          v->size[0] = 0;
          v->size[1] = 0;
          if (l == 1.0) {
            if (x->size[1] < 1) {
              rtDynamicBoundsError(1, 1, x->size[1], &qc_emlrtBCI);
            }

            if (betag1->size[1] < 1) {
              rtDynamicBoundsError(1, 1, betag1->size[1], &rc_emlrtBCI);
            }

            b_loop_ub = betag1->size[0];
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = betag1->size[0];
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (i = 0; i < b_loop_ub; i++) {
              posterior_moments_data[i] = betag1_data[i];
            }

            b_dynamic_size_checks(z11, posterior_moments, z11->size[1],
                                  betag1->size[0]);
            c_input_sizes_idx_1 = z11->size[0];
            input_sizes_idx_1 = z11->size[1];
            loop_ub = betag1j->size[0];
            betag1j->size[0] = z11->size[0];
            emxEnsureCapacity_real_T(betag1j, loop_ub);
            betag1j_data = betag1j->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              betag1j_data[i] = 0.0;
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              sig2g1 = betag1_data[i];
              loop_ub = (c_input_sizes_idx_1 / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                r5 = _mm_loadu_pd(&z11_data[c_i + z11->size[0] * i]);
                _mm_storeu_pd(&betag1j_data[c_i], _mm_add_pd(_mm_loadu_pd
                  (&betag1j_data[c_i]), _mm_mul_pd(r5, _mm_set1_pd(sig2g1))));
              }

              for (c_i = loop_ub; c_i < c_input_sizes_idx_1; c_i++) {
                betag1j_data[c_i] += z11_data[c_i + z11->size[0] * i] * sig2g1;
              }
            }

            input_sizes_idx_1 = x->size[0];
            if ((x->size[0] != betag1j->size[0]) && ((x->size[0] != 1) &&
                 (betag1j->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(x->size[0], betag1j->size[0],
                &w_emlrtECI);
            }

            if (x->size[0] == betag1j->size[0]) {
              loop_ub = betag1j->size[0];
              betag1j->size[0] = x->size[0];
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              loop_ub = (x->size[0] / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (i = 0; i <= b_loop_ub; i += 2) {
                _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(_mm_loadu_pd
                  (&x_data[i]), _mm_loadu_pd(&betag1j_data[i])));
              }

              for (i = loop_ub; i < input_sizes_idx_1; i++) {
                betag1j_data[i] = x_data[i] - betag1j_data[i];
              }
            } else {
              minus(betag1j, x);
              betag1j_data = betag1j->data;
            }

            b_loop_ub = betag1j->size[0];
            loop_ub = v->size[0] * v->size[1];
            v->size[0] = betag1j->size[0];
            v->size[1] = 1;
            emxEnsureCapacity_real_T(v, loop_ub);
            v_data = v->data;
            for (i = 0; i < b_loop_ub; i++) {
              v_data[i] = betag1j_data[i];
            }
          } else {
            d_input_sizes_idx_1 = (int)l;
            for (m = 0; m < d_input_sizes_idx_1; m++) {
              if (m + 1 > x->size[1]) {
                rtDynamicBoundsError(m + 1, 1, x->size[1], &he_emlrtBCI);
              }

              if (m + 1 > betag1->size[1]) {
                rtDynamicBoundsError(m + 1, 1, betag1->size[1], &ie_emlrtBCI);
              }

              b_loop_ub = betag1->size[0];
              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = betag1->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = betag1_data[i + betag1->size[0] * m];
              }

              b_dynamic_size_checks(z11, posterior_moments, z11->size[1],
                                    betag1->size[0]);
              c_input_sizes_idx_1 = z11->size[0];
              input_sizes_idx_1 = z11->size[1];
              loop_ub = betag1j->size[0];
              betag1j->size[0] = z11->size[0];
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                betag1j_data[i] = 0.0;
              }

              for (i = 0; i < input_sizes_idx_1; i++) {
                sig2g1 = betag1_data[i + betag1->size[0] * m];
                loop_ub = (c_input_sizes_idx_1 / 2) << 1;
                b_loop_ub = loop_ub - 2;
                for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                  r5 = _mm_loadu_pd(&z11_data[c_i + z11->size[0] * i]);
                  _mm_storeu_pd(&betag1j_data[c_i], _mm_add_pd(_mm_loadu_pd
                    (&betag1j_data[c_i]), _mm_mul_pd(r5, _mm_set1_pd(sig2g1))));
                }

                for (c_i = loop_ub; c_i < c_input_sizes_idx_1; c_i++) {
                  betag1j_data[c_i] += z11_data[c_i + z11->size[0] * i] * sig2g1;
                }
              }

              c_input_sizes_idx_1 = x->size[0];
              if ((x->size[0] != betag1j->size[0]) && ((x->size[0] != 1) &&
                   (betag1j->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], betag1j->size[0],
                  &lb_emlrtECI);
              }

              if (x->size[0] == betag1j->size[0]) {
                loop_ub = betag1j->size[0];
                betag1j->size[0] = x->size[0];
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                loop_ub = (x->size[0] / 2) << 1;
                b_loop_ub = loop_ub - 2;
                for (i = 0; i <= b_loop_ub; i += 2) {
                  r5 = _mm_loadu_pd(&x_data[i + x->size[0] * m]);
                  _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(r5, _mm_loadu_pd
                    (&betag1j_data[i])));
                }

                for (i = loop_ub; i < c_input_sizes_idx_1; i++) {
                  betag1j_data[i] = x_data[i + x->size[0] * m] - betag1j_data[i];
                }
              } else {
                binary_expand_op_13(betag1j, x, m);
                betag1j_data = betag1j->data;
              }

              b = ((v->size[0] != 0) && (v->size[1] != 0));
              if (b) {
                b_loop_ub = v->size[0];
              } else if (betag1j->size[0] != 0) {
                b_loop_ub = betag1j->size[0];
              } else {
                b_loop_ub = v->size[0];
              }

              if ((v->size[0] != b_loop_ub) && ((v->size[0] != 0) && (v->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = v->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                input_sizes_idx_1 = 1;
              } else {
                input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_input_sizes_idx_1 = c_input_sizes_idx_1 + input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
                    v_data[c_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_loop_ub; c_i++) {
                  b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[c_i];
                }
              }

              input_sizes_idx_1 = b_prmtr_lag_store->size[0];
              loop_ub = v->size[0] * v->size[1];
              v->size[0] = b_prmtr_lag_store->size[0];
              v->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(v, loop_ub);
              v_data = v->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                v_data[i] = b_prmtr_lag_store_data[i];
              }

              if (m > 0) {
                if (b_input_sizes_idx_1 < 1) {
                  rtDynamicBoundsError(1, 1, b_input_sizes_idx_1, &je_emlrtBCI);
                }

                if (b_input_sizes_idx_1 < 2) {
                  rtDynamicBoundsError(2, 1, 1, &ke_emlrtBCI);
                }

                loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
                Bayes_irfs->size[1] = 1;
                emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                Bayes_irfs_data = Bayes_irfs->data;
                for (i = 0; i < input_sizes_idx_1; i++) {
                  Bayes_irfs_data[i] = v_data[i];
                }

                b_vjb_data.data = &vjb_data;
                b_vjb_data.size = &vjb_size[0];
                b_vjb_data.allocatedSize = 1;
                b_vjb_data.numDimensions = 2;
                b_vjb_data.canFreeData = false;
                dynamic_size_checks(Bayes_irfs, &b_vjb_data, 1, vjb_size[0]);
                c_input_sizes_idx_1 = vjb_size[1];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = vjb_size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  for (i = 0; i < input_sizes_idx_1; i++) {
                    b_prmtr_lag_store_data[i] = 0.0;
                  }

                  sig2g1 = vjb_data;
                  loop_ub = (input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (i = 0; i <= b_loop_ub; i += 2) {
                    _mm_storeu_pd(&b_prmtr_lag_store_data[i], _mm_add_pd
                                  (_mm_loadu_pd(&b_prmtr_lag_store_data[i]),
                                   _mm_mul_pd(_mm_loadu_pd(&Bayes_irfs_data[i]),
                      _mm_set1_pd(sig2g1))));
                  }

                  for (i = loop_ub; i < input_sizes_idx_1; i++) {
                    b_prmtr_lag_store_data[i] += Bayes_irfs_data[i] * sig2g1;
                  }
                }

                loop_ub = r3->size[0] * r3->size[1];
                r3->size[0] = input_sizes_idx_1;
                c_input_sizes_idx_1 = b_prmtr_lag_store->size[1];
                r3->size[1] = b_prmtr_lag_store->size[1];
                emxEnsureCapacity_real_T(r3, loop_ub);
                b0_m_data = r3->data;
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  loop_ub = (input_sizes_idx_1 / 2) << 1;
                  b_loop_ub = loop_ub - 2;
                  for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
                    r5 = _mm_loadu_pd(&v_data[c_i + v->size[0]]);
                    r6 = _mm_loadu_pd(&b_prmtr_lag_store_data[c_i +
                                      b_prmtr_lag_store->size[0] * i]);
                    _mm_storeu_pd(&b0_m_data[c_i + r3->size[0] * i], _mm_sub_pd
                                  (r5, r6));
                  }

                  for (c_i = loop_ub; c_i < input_sizes_idx_1; c_i++) {
                    b0_m_data[c_i + r3->size[0] * i] = v_data[c_i + v->size[0]]
                      - b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
                      i];
                  }
                }

                rtSubAssignSizeCheck(&input_sizes_idx_1, 1, &r3->size[0], 2,
                                     &mb_emlrtECI);
                for (i = 0; i < input_sizes_idx_1; i++) {
                  v_data[i + v->size[0]] = b0_m_data[i];
                }
              }
            }
          }

          sig2g1 = ((double)b_b - l) + 1.0;
          if (sig2g1 > b_b) {
            b_loop_ub = 0;
            b_b = 0;
          } else {
            if (((int)sig2g1 < 1) || ((int)sig2g1 > Bayes_irfs_lower->size[1]))
            {
              rtDynamicBoundsError((int)sig2g1, 1, Bayes_irfs_lower->size[1],
                                   &fe_emlrtBCI);
            }

            b_loop_ub = (int)sig2g1 - 1;
            if ((b_b < 1) || (b_b > Bayes_irfs_lower->size[1])) {
              rtDynamicBoundsError(b_b, 1, Bayes_irfs_lower->size[1],
                                   &ge_emlrtBCI);
            }
          }

          input_sizes_idx_1 = Bayes_irfs_lower->size[0];
          input_sizes[0] = Bayes_irfs_lower->size[0];
          loop_ub = b_b - b_loop_ub;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&input_sizes[0], 2, &v->size[0], 2, &x_emlrtECI);
          input_sizes[0] = Bayes_irfs_lower->size[0];
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              Bayes_irfs_lower_data[c_i + Bayes_irfs_lower->size[0] * (b_loop_ub
                + i)] = v_data[c_i + input_sizes[0] * i];
            }
          }

          if ((d_i == 1) && (h == 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError((int)l, 1, opts->norm_sign.size[0],
                                     &ee_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(opts->norm_sign.size[0], result);
            input_sizes_idx_1 = Bayes_irfs_lower->size[1] -
              instrumented_variables->size[1];
            if (input_sizes_idx_1 < 0) {
              rtNonNegativeError(input_sizes_idx_1, &hc_emlrtDCI);
            }

            loop_ub = betag->size[0];
            betag->size[0] = b_loop_ub + input_sizes_idx_1;
            emxEnsureCapacity_real_T(betag, loop_ub);
            instrumented_variables_data = betag->data;
            for (i = 0; i < b_loop_ub; i++) {
              instrumented_variables_data[i] = opts->norm_sign.data[i];
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              instrumented_variables_data[i + b_loop_ub] = 0.0;
            }
          } else {
            jj = b_GEN_SIG(y, Bayes_irfs_lower, betagl, d0, prior_only);
            GEN_BETA(y, Bayes_irfs_lower, jj, b0_m, Bayes_irfs_upper, d_i, h, l,
                     opts->norm_sign.data, opts->norm_sign.size[0], sign_lag,
                     prior_only, &p, sr_i_size, betag);
            instrumented_variables_data = betag->data;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = Bayes_irfs_lower->size[0];
          x->size[1] = Bayes_irfs_lower->size[1];
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = Bayes_irfs_lower_data[i];
          }
        } else {
          jj = b_GEN_SIG(y, x, betagl, d0, prior_only);
          GEN_BETA(y, x, jj, b0_m, Bayes_irfs_upper, d_i, h, l,
                   opts->norm_sign.data, opts->norm_sign.size[0], sign_lag,
                   prior_only, &p, sr_i_size, betag);
          instrumented_variables_data = betag->data;
        }

        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        c_input_sizes_idx_1 = x->size[0];
        input_sizes_idx_1 = x->size[1];
        loop_ub = posterior_moments->size[0];
        posterior_moments->size[0] = x->size[0];
        emxEnsureCapacity_real_T(posterior_moments, loop_ub);
        posterior_moments_data = posterior_moments->data;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          posterior_moments_data[i] = 0.0;
        }

        for (i = 0; i < input_sizes_idx_1; i++) {
          jj = instrumented_variables_data[i];
          loop_ub = (c_input_sizes_idx_1 / 2) << 1;
          b_loop_ub = loop_ub - 2;
          for (c_i = 0; c_i <= b_loop_ub; c_i += 2) {
            r5 = _mm_loadu_pd(&x_data[c_i + x->size[0] * i]);
            _mm_storeu_pd(&posterior_moments_data[c_i], _mm_add_pd(_mm_loadu_pd(
              &posterior_moments_data[c_i]), _mm_mul_pd(r5, _mm_set1_pd(jj))));
          }

          for (c_i = loop_ub; c_i < c_input_sizes_idx_1; c_i++) {
            posterior_moments_data[c_i] += x_data[c_i + x->size[0] * i] * jj;
          }
        }

        input_sizes_idx_1 = y->size[0];
        if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1) &&
             (posterior_moments->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
            &y_emlrtECI);
        }

        if (y->size[0] == posterior_moments->size[0]) {
          loop_ub = betag1j->size[0];
          betag1j->size[0] = y->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          loop_ub = (y->size[0] / 2) << 1;
          b_loop_ub = loop_ub - 2;
          for (i = 0; i <= b_loop_ub; i += 2) {
            _mm_storeu_pd(&betag1j_data[i], _mm_sub_pd(_mm_loadu_pd(&y_data[i]),
              _mm_loadu_pd(&posterior_moments_data[i])));
          }

          for (i = loop_ub; i < input_sizes_idx_1; i++) {
            betag1j_data[i] = y_data[i] - posterior_moments_data[i];
          }
        } else {
          b_minus(betag1j, y, posterior_moments);
          betag1j_data = betag1j->data;
        }

        jj = (double)N * h;
        j = jj + (double)d_i;
        if (d_i > N) {
          rtDynamicBoundsError(d_i, 1, N, &sc_emlrtBCI);
        }

        rtSubAssignSizeCheck(&i_loop_ub, 1, &betag1j->size[0], 1, &ab_emlrtECI);
        for (i = 0; i < i_loop_ub; i++) {
          errors_hg_data[i + errors_hg->size[0] * (d_i - 1)] = betag1j_data[i];
        }

        serial_correlation_pair_fcn(betag1j, corr_pair);
        if (((int)j < 1) || ((int)j > c_loop_ub)) {
          rtDynamicBoundsError((int)j, 1, c_loop_ub, &tc_emlrtBCI);
        }

        corrg_data[(int)j - 1] = corr_pair[0];
        corr2g_data[(int)j - 1] = corr_pair[1];
        corr5g_data[(int)j - 1] = corr_pair[2];
        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1) &&
             (posterior_moments->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
            &bb_emlrtECI);
        }

        if (h > 0.0) {
          /*  control columns sit just before the AC/leads/dummies tail, ending at n_xnd */
          if ((n_xnd < 1) || (n_xnd > betag->size[0])) {
            rtDynamicBoundsError(n_xnd, 1, betag->size[0], &uc_emlrtBCI);
          }

          loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
          if ((loop_ub < 1) || (loop_ub > g_loop_ub)) {
            rtDynamicBoundsError(loop_ub, 1, g_loop_ub, &vc_emlrtBCI);
          }

          thetag_data[loop_ub - 1] = instrumented_variables_data[n_xnd - 1];

          /*  coefficient on the previous-horizon (h-1) control */
        }

        sig2g1 = (p_max + h) + (double)b1;
        if (!(sig2g1 >= 0.0)) {
          rtNonNegativeError(sig2g1, &ic_emlrtDCI);
        }

        b_loop_ub = (int)floor(sig2g1);
        if (sig2g1 != b_loop_ub) {
          rtIntegerError(sig2g1, &jc_emlrtDCI);
        }

        loop_ub = posterior_moments->size[0];
        input_sizes_idx_1 = (int)sig2g1;
        posterior_moments->size[0] = input_sizes_idx_1 + betag1j->size[0];
        emxEnsureCapacity_real_T(posterior_moments, loop_ub);
        posterior_moments_data = posterior_moments->data;
        if (input_sizes_idx_1 != b_loop_ub) {
          rtIntegerError(sig2g1, &jc_emlrtDCI);
        }

        for (i = 0; i < input_sizes_idx_1; i++) {
          posterior_moments_data[i] = 0.0;
        }

        loop_ub = betag1j->size[0];
        for (i = 0; i < loop_ub; i++) {
          if (input_sizes_idx_1 != b_loop_ub) {
            rtIntegerError(sig2g1, &jc_emlrtDCI);
          }

          posterior_moments_data[i + input_sizes_idx_1] = betag1j_data[i];
        }

        rtSubAssignSizeCheck(&h_loop_ub, 1, &posterior_moments->size[0], 1,
                             &cb_emlrtECI);
        for (i = 0; i < h_loop_ub; i++) {
          errors_g_data[i + errors_g->size[0] * ((int)j - 1)] =
            posterior_moments_data[i];
        }

        if ((leads == 1.0) && (h > 0.0)) {
          sig2g1 = (double)k * fmin(p_max, h);
          sr_first_data = (double)betag->size[0] - sig2g1;
          if (sr_first_data + 1.0 > betag->size[0]) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (sr_first_data + 1.0 != (int)floor(sr_first_data + 1.0)) {
              rtIntegerError(sr_first_data + 1.0, &nc_emlrtDCI);
            }

            if (((int)(sr_first_data + 1.0) < 1) || ((int)(sr_first_data + 1.0) >
                 betag->size[0])) {
              rtDynamicBoundsError((int)(sr_first_data + 1.0), 1, betag->size[0],
                                   &ce_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(sr_first_data + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &de_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          loop_ub -= input_sizes_idx_1;
          result[1] = loop_ub;
          indexShapeCheck(betag->size[0], result);
          if (sig2g1 < 1.0) {
            b_loop_ub = 0;
          } else {
            if (leads_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, leads_lag_store->size[1], &ae_emlrtBCI);
            }

            if (sig2g1 != (int)floor(sig2g1)) {
              rtIntegerError(sig2g1, &mc_emlrtDCI);
            }

            if (((int)sig2g1 < 1) || ((int)sig2g1 > leads_lag_store->size[1])) {
              rtDynamicBoundsError((int)sig2g1, 1, leads_lag_store->size[1],
                                   &be_emlrtBCI);
            }

            b_loop_ub = (int)sig2g1;
          }

          sig2g1 = jj * (double)k + (double)d_i;
          if (sig2g1 != (int)sig2g1) {
            rtIntegerError(sig2g1, &kc_emlrtDCI);
          }

          if (((int)sig2g1 < 1) || ((int)sig2g1 > leads_lag_store->size[0])) {
            rtDynamicBoundsError((int)sig2g1, 1, leads_lag_store->size[0],
                                 &wc_emlrtBCI);
          }

          result[0] = 1;
          result[1] = b_loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &db_emlrtECI);
          for (i = 0; i < b_loop_ub; i++) {
            leads_lag_store_data[((int)sig2g1 + leads_lag_store->size[0] * i) -
              1] = instrumented_variables_data[input_sizes_idx_1 + i];
          }

          if (sr_first_data < 1.0) {
            loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &xd_emlrtBCI);
            }

            if (sr_first_data != (int)floor(sr_first_data)) {
              rtIntegerError(sr_first_data, &lc_emlrtDCI);
            }

            if (((int)sr_first_data < 1) || ((int)sr_first_data > betag->size[0]))
            {
              rtDynamicBoundsError((int)sr_first_data, 1, betag->size[0],
                                   &yd_emlrtBCI);
            }

            loop_ub = (int)sr_first_data;
          }

          result[1] = loop_ub;
          indexShapeCheck(betag->size[0], result);
          b_loop_ub = betag->size[0];
          betag->size[0] = loop_ub;
          emxEnsureCapacity_real_T(betag, b_loop_ub);
          instrumented_variables_data = betag->data;
        }

        if (betag->size[0] < 1) {
          loop_ub = 0;
        } else {
          if (i1 < 1) {
            rtDynamicBoundsError(1, 1, i1, &vd_emlrtBCI);
          }

          if (betag->size[0] > i1) {
            rtDynamicBoundsError(betag->size[0], 1, i1, &wd_emlrtBCI);
          }

          loop_ub = betag->size[0];
        }

        if (((int)j < 1) || ((int)j > i2)) {
          rtDynamicBoundsError((int)j, 1, i2, &xc_emlrtBCI);
        }

        result[0] = 1;
        result[1] = loop_ub;
        input_sizes[0] = 1;
        input_sizes[1] = betag->size[0];
        rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &eb_emlrtECI);
        for (i = 0; i < loop_ub; i++) {
          prmtr_lag_store_data[((int)j + prmtr_lag_store->size[0] * i) - 1] =
            instrumented_variables_data[i];
        }

        if (iv == 1.0) {
          if (l < 1.0) {
            c_input_sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[0] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0], &td_emlrtBCI);
            }

            if ((int)l > prmtr1_lag_store->size[0]) {
              rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                   &ud_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)l;
          }

          b_input_sizes_idx_1 = intlength(betag1->size[0], betag1->size[1]);
          if (b_input_sizes_idx_1 < 1) {
            b_input_sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[1], &rd_emlrtBCI);
            }

            if (b_input_sizes_idx_1 > prmtr1_lag_store->size[1]) {
              rtDynamicBoundsError(b_input_sizes_idx_1, 1,
                                   prmtr1_lag_store->size[1], &sd_emlrtBCI);
            }
          }

          result[0] = c_input_sizes_idx_1;
          result[1] = b_input_sizes_idx_1;
          b_loop_ub = betag1->size[1];
          input_sizes[0] = betag1->size[1];
          input_sizes_idx_1 = betag1->size[0];
          input_sizes[1] = betag1->size[0];
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &fb_emlrtECI);
          loop_ub = b_betag1->size[0] * b_betag1->size[1];
          b_betag1->size[0] = betag1->size[1];
          b_betag1->size[1] = betag1->size[0];
          emxEnsureCapacity_real_T(b_betag1, loop_ub);
          b0_m_data = b_betag1->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_loop_ub; c_i++) {
              b0_m_data[c_i + b_betag1->size[0] * i] = betag1_data[i +
                betag1->size[0] * c_i];
            }
          }

          for (i = 0; i < b_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              prmtr1_lag_store_data[c_i + prmtr1_lag_store->size[0] * i] =
                b0_m_data[c_i + c_input_sizes_idx_1 * i];
            }
          }
        }

        if (smoothing == 1.0) {
          unsigned int u;
          unsigned int u1;
          if (k < 1) {
            b_loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &pd_emlrtBCI);
            }

            if (k > betag->size[0]) {
              rtDynamicBoundsError(k, 1, betag->size[0], &qd_emlrtBCI);
            }

            b_loop_ub = k;
          }

          u = (unsigned int)((int)j - 1) * (unsigned int)k + 1U;
          u1 = (unsigned int)j * (unsigned int)k;
          if (u > u1) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            loop_ub = irfdiffg->size[0] * irfdiffg->size[1];
            if (((int)u < 1) || ((int)u > loop_ub)) {
              rtDynamicBoundsError((int)u, 1, loop_ub, &nd_emlrtBCI);
            }

            input_sizes_idx_1 = (int)u - 1;
            if (((int)u1 < 1) || ((int)u1 > loop_ub)) {
              rtDynamicBoundsError((int)u1, 1, loop_ub, &od_emlrtBCI);
            }

            loop_ub = (int)u1;
          }

          loop_ub -= input_sizes_idx_1;
          if (loop_ub != b_loop_ub) {
            rtSizeEq1DError(loop_ub, b_loop_ub, &gb_emlrtECI);
          }

          for (i = 0; i < b_loop_ub; i++) {
            irfdiffg_data[input_sizes_idx_1 + i] = instrumented_variables_data[i];
          }

          if (h > 0.0) {
            if (l < 1.0) {
              b_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &jd_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &kd_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &ld_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &md_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(betag->size[0], result);
            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &yc_emlrtBCI);
            }

            input_sizes[1] = b_input_sizes_idx_1;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              e_tmp_data[i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            if ((b_input_sizes_idx_1 != b_loop_ub) && ((b_input_sizes_idx_1 != 1)
                 && (b_loop_ub != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, b_loop_ub,
                &hb_emlrtECI);
            }

            if (l < 1.0) {
              input_sizes_idx_1 = 0;
            } else {
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &hd_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &id_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
            }

            if (b_input_sizes_idx_1 == b_loop_ub) {
              loop_ub = (b_input_sizes_idx_1 / 2) << 1;
              b_loop_ub = loop_ub - 2;
              for (i = 0; i <= b_loop_ub; i += 2) {
                r5 = _mm_loadu_pd(&e_tmp_data[0]);
                _mm_storeu_pd(&f_tmp_data[0], _mm_add_pd(r5, _mm_loadu_pd
                  (&instrumented_variables_data[0])));
              }

              for (i = loop_ub; i < b_input_sizes_idx_1; i++) {
                f_tmp_data[i] = e_tmp_data[i] + instrumented_variables_data[i];
              }
            } else {
              b_input_sizes_idx_1 = binary_expand_op_11(f_tmp_data, e_tmp_data,
                input_sizes, betag, b_loop_ub);
            }

            if (input_sizes_idx_1 != b_input_sizes_idx_1) {
              rtSizeEq1DError(input_sizes_idx_1, b_input_sizes_idx_1,
                              &ib_emlrtECI);
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              instrumented_variables_data[i] = f_tmp_data[i];
            }
          }

          if (betag->size[0] < 1) {
            loop_ub = 0;
          } else {
            if (prmtr_level_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                   &fd_emlrtBCI);
            }

            if (betag->size[0] > prmtr_level_store->size[1]) {
              rtDynamicBoundsError(betag->size[0], 1, prmtr_level_store->size[1],
                                   &gd_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          if (((int)j < 1) || ((int)j > prmtr_level_store->size[0])) {
            rtDynamicBoundsError((int)j, 1, prmtr_level_store->size[0],
                                 &ad_emlrtBCI);
          }

          result[0] = 1;
          result[1] = loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = betag->size[0];
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &jb_emlrtECI);
          for (i = 0; i < loop_ub; i++) {
            prmtr_level_store_data[((int)j + prmtr_level_store->size[0] * i) - 1]
              = instrumented_variables_data[i];
          }
        }

        if (l < 1.0) {
          b_loop_ub = 0;
        } else {
          if (betag->size[0] < 1) {
            rtDynamicBoundsError(1, 1, betag->size[0], &dd_emlrtBCI);
          }

          if ((int)l > betag->size[0]) {
            rtDynamicBoundsError((int)l, 1, betag->size[0], &ed_emlrtBCI);
          }

          b_loop_ub = (int)l;
        }

        sig2g1 = (j - 1.0) * l + 1.0;
        jj = j * l;
        if (sig2g1 > jj) {
          input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (((int)sig2g1 < 1) || ((int)sig2g1 > e_loop_ub)) {
            rtDynamicBoundsError((int)sig2g1, 1, e_loop_ub, &bd_emlrtBCI);
          }

          input_sizes_idx_1 = (int)sig2g1 - 1;
          if (((int)jj < 1) || ((int)jj > e_loop_ub)) {
            rtDynamicBoundsError((int)jj, 1, e_loop_ub, &cd_emlrtBCI);
          }

          loop_ub = (int)jj;
        }

        loop_ub -= input_sizes_idx_1;
        if (loop_ub != b_loop_ub) {
          rtSizeEq1DError(loop_ub, b_loop_ub, &kb_emlrtECI);
        }

        for (i = 0; i < b_loop_ub; i++) {
          irfg_data[input_sizes_idx_1 + i] = instrumented_variables_data[i];
        }
      }

      corrcoef(errors_hg, b_tmp_data, input_sizes);
      b_abs(b_tmp_data, input_sizes, c_tmp_data, result);
      b_sum(c_tmp_data, result, d_tmp_data, input_sizes);
      if (((int)(h + 1.0) < 1) || ((int)(h + 1.0) > f_loop_ub)) {
        rtDynamicBoundsError((int)(h + 1.0), 1, f_loop_ub, &pk_emlrtBCI);
      }

      corrhg_data[(int)(h + 1.0) - 1] = (c_sum(d_tmp_data, input_sizes) -
        (double)N) / ((double)(N * N - N) + 2.220446049250313E-16);

      /* corrcoef (same column correlations as corr) because MATLAB Coder does not support corr */
    }

    if (g > N0) {
      jj = g - N0;
      if (jj != (int)floor(jj)) {
        rtIntegerError(jj, &de_emlrtDCI);
      }

      if (((int)jj < 1) || ((int)jj > out->irfmm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->irfmm->size[0], &qk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->irfmm->size[1];
      result[1] = out->irfmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = e_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &bc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->irfmm->data[((int)jj + out->irfmm->size[0] * i) - 1] = irfg_data[i];
      }

      if (smoothing == 1.0) {
        if (((int)jj < 1) || ((int)jj > out->irfdiffmm->size[0])) {
          rtDynamicBoundsError((int)jj, 1, out->irfdiffmm->size[0], &rk_emlrtBCI);
        }

        result[0] = 1;
        b_input_sizes_idx_1 = out->irfdiffmm->size[1];
        result[1] = out->irfdiffmm->size[1];
        b_loop_ub = irfdiffg->size[1];
        input_sizes[0] = irfdiffg->size[1];
        input_sizes_idx_1 = irfdiffg->size[0];
        input_sizes[1] = irfdiffg->size[0];
        rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &cc_emlrtECI);
        loop_ub = b_irfdiffg->size[0] * b_irfdiffg->size[1];
        b_irfdiffg->size[0] = irfdiffg->size[1];
        b_irfdiffg->size[1] = irfdiffg->size[0];
        emxEnsureCapacity_real_T(b_irfdiffg, loop_ub);
        b0_m_data = b_irfdiffg->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_loop_ub; c_i++) {
            b0_m_data[b_irfdiffg->size[0] * i] = irfdiffg_data[i];
          }
        }

        for (i = 0; i < b_input_sizes_idx_1; i++) {
          out->irfdiffmm->data[((int)jj + out->irfdiffmm->size[0] * i) - 1] =
            b0_m_data[i];
        }
      }

      if (((int)jj < 1) || ((int)jj > out->corrmm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->corrmm->size[0], &sk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrmm->size[1];
      result[1] = out->corrmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &dc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corrmm->data[((int)jj + out->corrmm->size[0] * i) - 1] =
          corrg_data[i];
      }

      if (((int)jj < 1) || ((int)jj > out->corr5mm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->corr5mm->size[0], &tk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr5mm->size[1];
      result[1] = out->corr5mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &ec_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corr5mm->data[((int)jj + out->corr5mm->size[0] * i) - 1] =
          corr5g_data[i];
      }

      if (((int)jj < 1) || ((int)jj > out->corr2mm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->corr2mm->size[0], &uk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr2mm->size[1];
      result[1] = out->corr2mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &fc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corr2mm->data[((int)jj + out->corr2mm->size[0] * i) - 1] =
          corr2g_data[i];
      }

      if (((int)jj < 1) || ((int)jj > out->corrhmm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->corrhmm->size[0], &vk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrhmm->size[1];
      result[1] = out->corrhmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = f_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &gc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corrhmm->data[((int)jj + out->corrhmm->size[0] * i) - 1] =
          corrhg_data[i];
      }

      if (((int)jj < 1) || ((int)jj > out->thetamm->size[0])) {
        rtDynamicBoundsError((int)jj, 1, out->thetamm->size[0], &wk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->thetamm->size[1];
      result[1] = out->thetamm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = g_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &hc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->thetamm->data[((int)jj + out->thetamm->size[0] * i) - 1] =
          thetag_data[i];
      }
    }

    g++;
  }

  emxFree_real_T(&b_betag1);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_opts);
  emxFree_real_T(&d_shock_series);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irfdiffg);
  emxFree_real_T(&betagl1j_tmp);
  emxFree_real_T(&a);
  emxFree_int32_T(&r4);
  emxFree_real_T(&r3);
  emxFree_int32_T(&r2);
  emxFree_real_T(&r1);
  emxFree_boolean_T(&r);
  emxFree_real_T(&sige2);
  emxFree_real_T(&betag);
  emxFree_real_T(&betag1j);
  emxFree_real_T(&b0s1_mj);
  emxFree_real_T(&betagl);
  emxFree_real_T(&b0_m);
  emxFree_real_T(&x);
  emxFree_real_T(&y);
  emxFree_real_T(&errors_hg);
  emxFree_real_T(&corrhg);
  emxFree_real_T(&corr2g);
  emxFree_real_T(&corr5g);
  emxFree_real_T(&thetag);
  emxFree_real_T(&corrg);
  emxFree_real_T(&irfg);
  emxFree_real_T(&x_other_lags);
  emxFree_real_T(&grp);
  emxFree_real_T(&prmtr_lag_store);
  emxFree_real_T(&prmtr_point_store);
  emxFree_real_T(&v);
  emxFree_real_T(&instrumented_variables);
  emxFree_real_T(&b0s1_v);
  emxFree_real_T(&b0s1_m);
  emxFree_real_T(&z11);
  emxFree_real_T(&z);
  emxFree_real_T(&betagl1);
  emxFree_real_T(&betag1);
  emxFree_real_T(&errors_g);
  emxFree_real_T(&irfdiffg);
  emxFree_real_T(&leads_lag_store);
  emxFree_real_T(&prmtr_level_store);
  emxFree_real_T(&prmtr1_lag_store);
  emxFree_real_T(&prmtr1_point_store);
  emxFree_real_T(&norm_sign_z);

  /*  Posterior moments (equal-tailed bands, same as original script) */
  emxInit_real_T(&b_posterior_moments, 2);
  moments_fcn(out->irfmm, opts->c_level, b_posterior_moments);
  b0_m_data = b_posterior_moments->data;
  Bayes_irfs->size[0] = 0;
  Bayes_irfs->size[1] = 0;
  Bayes_irfs_median->size[0] = 0;
  Bayes_irfs_median->size[1] = 0;
  Bayes_irfs_lower->size[0] = 0;
  Bayes_irfs_lower->size[1] = 0;
  Bayes_irfs_upper->size[0] = 0;
  Bayes_irfs_upper->size[1] = 0;
  if (opts->h_max != opts->h_max) {
    rtIntegerError(opts->h_max, &ee_emlrtDCI);
  }

  for (m = 0; m < f_loop_ub; m++) {
    jj = d1 * (double)m;
    sig2g1 = jj + d1;
    if (jj + 1.0 > sig2g1) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(jj + 1.0) < 1) || ((int)(jj + 1.0) > b_posterior_moments->size
           [0])) {
        rtDynamicBoundsError((int)(jj + 1.0), 1, b_posterior_moments->size[0],
                             &il_emlrtBCI);
      }

      b_loop_ub = (int)(jj + 1.0) - 1;
      if (((int)sig2g1 < 1) || ((int)sig2g1 > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)sig2g1, 1, b_posterior_moments->size[0],
                             &jl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)sig2g1;
    }

    if (b_posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, b_posterior_moments->size[1], &xk_emlrtBCI);
    }

    b = ((Bayes_irfs->size[0] != 0) && (Bayes_irfs->size[1] != 0));
    if (b) {
      c_input_sizes_idx_1 = Bayes_irfs->size[0];
    } else {
      c_input_sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
      if (c_input_sizes_idx_1 == 0) {
        c_input_sizes_idx_1 = Bayes_irfs->size[0];
        if (Bayes_irfs->size[0] < 0) {
          c_input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs->size[0] != c_input_sizes_idx_1) && ((Bayes_irfs->size[0] !=
          0) && (Bayes_irfs->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    loop_ub = input_sizes_idx_1 - b_loop_ub;
    if ((loop_ub != c_input_sizes_idx_1) && (loop_ub != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      b_input_sizes_idx_1 = Bayes_irfs->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    input_sizes_idx_1 = posterior_moments->size[0];
    posterior_moments->size[0] = loop_ub;
    emxEnsureCapacity_real_T(posterior_moments, input_sizes_idx_1);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < loop_ub; i++) {
      posterior_moments_data[i] = b0_m_data[b_loop_ub + i];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        b_prmtr_lag_store_data[i + b_prmtr_lag_store->size[0] * c_i] =
          Bayes_irfs_data[i + c_input_sizes_idx_1 * c_i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[c_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs->size[0] * Bayes_irfs->size[1];
    Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs, input_sizes_idx_1);
    Bayes_irfs_data = Bayes_irfs->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      Bayes_irfs_data[i] = b_prmtr_lag_store_data[i];
    }

    if (jj + 1.0 > sig2g1) {
      loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(jj + 1.0) < 1) || ((int)(jj + 1.0) > b_posterior_moments->size
           [0])) {
        rtDynamicBoundsError((int)(jj + 1.0), 1, b_posterior_moments->size[0],
                             &gl_emlrtBCI);
      }

      loop_ub = (int)(jj + 1.0) - 1;
      if (((int)sig2g1 < 1) || ((int)sig2g1 > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)sig2g1, 1, b_posterior_moments->size[0],
                             &hl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)sig2g1;
    }

    if (b_posterior_moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, b_posterior_moments->size[1], &yk_emlrtBCI);
    }

    b = ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1] != 0));
    if (b) {
      c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
    } else {
      c_input_sizes_idx_1 = input_sizes_idx_1 - loop_ub;
      if (c_input_sizes_idx_1 == 0) {
        c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
        if (Bayes_irfs_median->size[0] < 0) {
          c_input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_median->size[0] != c_input_sizes_idx_1) &&
        ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_loop_ub = input_sizes_idx_1 - loop_ub;
    if ((b_loop_ub != c_input_sizes_idx_1) && (b_loop_ub != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      b_input_sizes_idx_1 = Bayes_irfs_median->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (b_loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    input_sizes_idx_1 = posterior_moments->size[0];
    posterior_moments->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(posterior_moments, input_sizes_idx_1);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < b_loop_ub; i++) {
      posterior_moments_data[i] = b0_m_data[(loop_ub + i) +
        b_posterior_moments->size[0] * 2];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_median_data[c_i + c_input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[c_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
    Bayes_irfs_median->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_median->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_median, input_sizes_idx_1);
    Bayes_irfs_median_data = Bayes_irfs_median->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      Bayes_irfs_median_data[i] = b_prmtr_lag_store_data[i];
    }

    if (jj + 1.0 > sig2g1) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(jj + 1.0) < 1) || ((int)(jj + 1.0) > b_posterior_moments->size
           [0])) {
        rtDynamicBoundsError((int)(jj + 1.0), 1, b_posterior_moments->size[0],
                             &el_emlrtBCI);
      }

      b_loop_ub = (int)(jj + 1.0) - 1;
      if (((int)sig2g1 < 1) || ((int)sig2g1 > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)sig2g1, 1, b_posterior_moments->size[0],
                             &fl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)sig2g1;
    }

    if (b_posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, b_posterior_moments->size[1], &al_emlrtBCI);
    }

    b = ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1] != 0));
    if (b) {
      c_input_sizes_idx_1 = Bayes_irfs_lower->size[0];
    } else {
      c_input_sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
      if (c_input_sizes_idx_1 == 0) {
        c_input_sizes_idx_1 = Bayes_irfs_lower->size[0];
        if (Bayes_irfs_lower->size[0] < 0) {
          c_input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_lower->size[0] != c_input_sizes_idx_1) &&
        ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    loop_ub = input_sizes_idx_1 - b_loop_ub;
    if ((loop_ub != c_input_sizes_idx_1) && (loop_ub != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      b_input_sizes_idx_1 = Bayes_irfs_lower->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    input_sizes_idx_1 = posterior_moments->size[0];
    posterior_moments->size[0] = loop_ub;
    emxEnsureCapacity_real_T(posterior_moments, input_sizes_idx_1);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < loop_ub; i++) {
      posterior_moments_data[i] = b0_m_data[(b_loop_ub + i) +
        b_posterior_moments->size[0] * 3];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_lower_data[c_i + c_input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[c_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
    Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_lower->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_lower, input_sizes_idx_1);
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      Bayes_irfs_lower_data[i] = b_prmtr_lag_store_data[i];
    }

    if (jj + 1.0 > sig2g1) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(jj + 1.0) < 1) || ((int)(jj + 1.0) > b_posterior_moments->size
           [0])) {
        rtDynamicBoundsError((int)(jj + 1.0), 1, b_posterior_moments->size[0],
                             &cl_emlrtBCI);
      }

      b_loop_ub = (int)(jj + 1.0) - 1;
      if (((int)sig2g1 < 1) || ((int)sig2g1 > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)sig2g1, 1, b_posterior_moments->size[0],
                             &dl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)sig2g1;
    }

    if (b_posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, b_posterior_moments->size[1], &bl_emlrtBCI);
    }

    b = ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1] != 0));
    if (b) {
      c_input_sizes_idx_1 = Bayes_irfs_upper->size[0];
    } else {
      c_input_sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
      if (c_input_sizes_idx_1 == 0) {
        c_input_sizes_idx_1 = Bayes_irfs_upper->size[0];
        if (Bayes_irfs_upper->size[0] < 0) {
          c_input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_upper->size[0] != c_input_sizes_idx_1) &&
        ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    loop_ub = input_sizes_idx_1 - b_loop_ub;
    if ((loop_ub != c_input_sizes_idx_1) && (loop_ub != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      b_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    input_sizes_idx_1 = posterior_moments->size[0];
    posterior_moments->size[0] = loop_ub;
    emxEnsureCapacity_real_T(posterior_moments, input_sizes_idx_1);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < loop_ub; i++) {
      posterior_moments_data[i] = b0_m_data[(b_loop_ub + i) +
        b_posterior_moments->size[0] * 4];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_upper_data[c_i + c_input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        b_prmtr_lag_store_data[c_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[c_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
    Bayes_irfs_upper->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_upper->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_upper, input_sizes_idx_1);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      Bayes_irfs_upper_data[i] = b_prmtr_lag_store_data[i];
    }
  }

  emxFree_real_T(&posterior_moments);
  emxFree_real_T(&b_prmtr_lag_store);
  emxFree_real_T(&b_posterior_moments);
  if (!(opts->smoothing == 1.0)) {
    out->irfdiffmm->size[0] = 0;
    out->irfdiffmm->size[1] = 0;
  }

  loop_ub = Bayes_irfs->size[1];
  input_sizes_idx_1 = out->Bayes_irfs->size[0] * out->Bayes_irfs->size[1];
  out->Bayes_irfs->size[0] = Bayes_irfs->size[1];
  b_loop_ub = Bayes_irfs->size[0];
  out->Bayes_irfs->size[1] = Bayes_irfs->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs, input_sizes_idx_1);
  for (i = 0; i < b_loop_ub; i++) {
    for (c_i = 0; c_i < loop_ub; c_i++) {
      out->Bayes_irfs->data[c_i + out->Bayes_irfs->size[0] * i] =
        Bayes_irfs_data[i + Bayes_irfs->size[0] * c_i];
    }
  }

  emxFree_real_T(&Bayes_irfs);
  loop_ub = Bayes_irfs_median->size[1];
  input_sizes_idx_1 = out->Bayes_irfs_median->size[0] * out->
    Bayes_irfs_median->size[1];
  out->Bayes_irfs_median->size[0] = Bayes_irfs_median->size[1];
  b_loop_ub = Bayes_irfs_median->size[0];
  out->Bayes_irfs_median->size[1] = Bayes_irfs_median->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_median, input_sizes_idx_1);
  for (i = 0; i < b_loop_ub; i++) {
    for (c_i = 0; c_i < loop_ub; c_i++) {
      out->Bayes_irfs_median->data[c_i + out->Bayes_irfs_median->size[0] * i] =
        Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * c_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_median);
  loop_ub = Bayes_irfs_lower->size[1];
  input_sizes_idx_1 = out->Bayes_irfs_lower->size[0] * out->
    Bayes_irfs_lower->size[1];
  out->Bayes_irfs_lower->size[0] = Bayes_irfs_lower->size[1];
  b_loop_ub = Bayes_irfs_lower->size[0];
  out->Bayes_irfs_lower->size[1] = Bayes_irfs_lower->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_lower, input_sizes_idx_1);
  for (i = 0; i < b_loop_ub; i++) {
    for (c_i = 0; c_i < loop_ub; c_i++) {
      out->Bayes_irfs_lower->data[c_i + out->Bayes_irfs_lower->size[0] * i] =
        Bayes_irfs_lower_data[i + Bayes_irfs_lower->size[0] * c_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_lower);
  loop_ub = Bayes_irfs_upper->size[1];
  input_sizes_idx_1 = out->Bayes_irfs_upper->size[0] * out->
    Bayes_irfs_upper->size[1];
  out->Bayes_irfs_upper->size[0] = Bayes_irfs_upper->size[1];
  b_loop_ub = Bayes_irfs_upper->size[0];
  out->Bayes_irfs_upper->size[1] = Bayes_irfs_upper->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_upper, input_sizes_idx_1);
  for (i = 0; i < b_loop_ub; i++) {
    for (c_i = 0; c_i < loop_ub; c_i++) {
      out->Bayes_irfs_upper->data[c_i + out->Bayes_irfs_upper->size[0] * i] =
        Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * c_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_upper);

  /*  Serial-correlation diagnostics (1st- and 5th-order correlation of */
  /*  residuals across draws, and cross-equation correlation at each */
  /*  horizon), computed during the loop above -- surfaced here so a wrapper */
  /*  can reproduce the serial-correlation diagnostic plots. */
  /*  MM x N*h_max draws of theta_h, ordered h=1 (all variables), h=2, ... */
}

void binary_expand_op_10(emxArray_real_T *in1, const emxArray_real_T *in2, int
  in3, int in4, int in5, int in6)
{
  const double *in2_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  i = in6 - in5;
  if (i == 1) {
    loop_ub = in4 - in3;
  } else {
    loop_ub = i;
  }

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  b_loop_ub = in2->size[1];
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2_data[(in3 + i2 * stride_0_0) +
        in2->size[0] * i1] - in2_data[(in5 + i2 * stride_1_0) + in2->size[0] *
        i1];
    }
  }
}

void binary_expand_op_6(emxArray_real_T *in1, const emxArray_boolean_T *in2)
{
  emxArray_real_T *b_in1;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  const bool *in2_data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }

  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] * (double)in2_data[i * stride_1_0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }

  emxFree_real_T(&b_in1);
}

void binary_expand_op_9(emxArray_real_T *in1, const emxArray_real_T *in2, int
  in3, int in4, int in5, int in6, int in7)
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
    in1_data[i1] = in2_data[(in3 + i1 * stride_0_0) + in2->size[0] * (in5 - 1)]
      - in2_data[(in6 + i1 * stride_1_0) + in2->size[0] * (in5 - 1)];
  }
}

void c_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }

  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] - in2_data[i * stride_1_0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }

  emxFree_real_T(&b_in1);
}

/* End of code generation (BLP_gibbs_linear_core.c) */
