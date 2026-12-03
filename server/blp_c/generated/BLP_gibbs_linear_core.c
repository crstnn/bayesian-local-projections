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
#include "blp_defaults.h"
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
#include "scc_prior_fcn.h"
#include "serial_correlation_pair_fcn.h"
#include "strcmp.h"
#include "sum.h"
#include "rt_nonfinite.h"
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
  emxArray_real_T *in6, double in7, const f_struct_T *in8, double in9, bool in10,
  const double in11_data[], const int in11_size[2]);
static void binary_expand_op_7(emxArray_real_T *in1, const c_struct_T *in2, int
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
  emxArray_real_T *in6, double in7, const f_struct_T *in8, double in9, bool in10,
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

static void binary_expand_op_7(emxArray_real_T *in1, const c_struct_T *in2, int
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
  emxArray_real_T *shock_series, const f_struct_T *opts, struct_T *out)
{
  static rtBoundsCheckInfo ab_emlrtBCI = { 928,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 968,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 1425,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 1422,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 1346,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ag_emlrtBCI = { 1301,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ah_emlrtBCI = { 1209,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ai_emlrtBCI = { 899,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo aj_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ak_emlrtBCI = { 1055,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo al_emlrtBCI = { 1477,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 916,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 985,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 1433,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 1422,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 1346,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bg_emlrtBCI = { 1301,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bh_emlrtBCI = { 1209,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bi_emlrtBCI = { 899,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bj_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bk_emlrtBCI = { 1055,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bl_emlrtBCI = { 1478,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 916,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 1205,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 1435,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 1421,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 1349,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cg_emlrtBCI = { 1301,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ch_emlrtBCI = { 1209,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ci_emlrtBCI = { 897,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cj_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ck_emlrtBCI = { 1055,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cl_emlrtBCI = { 1479,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 1206,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 1438,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 1421,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 1349,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dg_emlrtBCI = { 1258,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dh_emlrtBCI = { 1209,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo di_emlrtBCI = { 897,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dj_emlrtBCI = { 1065,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dk_emlrtBCI = { 1055,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dl_emlrtBCI = { 1480,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 1209,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 1438,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 1345,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eg_emlrtBCI = { 1258,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eh_emlrtBCI = { 1206,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ei_emlrtBCI = { 895,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ej_emlrtBCI = { 1065,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ek_emlrtBCI = { 1055,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo el_emlrtBCI = { 1480,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 1210,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 1438,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 1421,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 1345,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fg_emlrtBCI = { 1258,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fh_emlrtBCI = { 1206,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fi_emlrtBCI = { 895,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fj_emlrtBCI = { 1065,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fk_emlrtBCI = { 1055,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fl_emlrtBCI = { 1480,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 1234,/* lineNo */
    "m_ac",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 1438,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 1369,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 1345,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gg_emlrtBCI = { 1258,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gh_emlrtBCI = { 1206,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gi_emlrtBCI = { 895,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gj_emlrtBCI = { 1065,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gk_emlrtBCI = { 1053,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gl_emlrtBCI = { 1479,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 1234,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 1435,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 1367,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 1344,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hg_emlrtBCI = { 1257,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hh_emlrtBCI = { 1206,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hi_emlrtBCI = { 895,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hj_emlrtBCI = { 1067,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hk_emlrtBCI = { 1053,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hl_emlrtBCI = { 1479,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 918,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 1235,/* lineNo */
    "sd_ac",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 1435,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 1367,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 1344,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ig_emlrtBCI = { 1257,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ih_emlrtBCI = { 1205,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ii_emlrtBCI = { 1065,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ij_emlrtBCI = { 1067,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ik_emlrtBCI = { 1051,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo il_emlrtBCI = { 1478,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 909,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 1235,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 1433,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 1360,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 1338,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jg_emlrtBCI = { 1245,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jh_emlrtBCI = { 1205,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ji_emlrtBCI = { 1090,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jj_emlrtBCI = { 1067,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jk_emlrtBCI = { 1051,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jl_emlrtBCI = { 1478,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 909,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 1235,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 1433,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 1360,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 1335,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kg_emlrtBCI = { 1245,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kh_emlrtBCI = { 1205,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ki_emlrtBCI = { 1090,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kj_emlrtBCI = { 1067,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kk_emlrtBCI = { 842,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kl_emlrtBCI = { 1477,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 909,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 1245,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 1433,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 1362,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 1335,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lg_emlrtBCI = { 1245,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lh_emlrtBCI = { 1205,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo li_emlrtBCI = { 1086,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lj_emlrtBCI = { 1067,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lk_emlrtBCI = { 842,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ll_emlrtBCI = { 1477,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo m_emlrtBCI = { 167,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 909,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 1271,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 1433,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 1362,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 1334,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mg_emlrtBCI = { 1245,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mh_emlrtBCI = { 985,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mi_emlrtBCI = { 1086,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mj_emlrtBCI = { 1067,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mk_emlrtBCI = { 842,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ml_emlrtBCI = { 188,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 842,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 911,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 1272,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 1433,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 1333,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 1333,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ng_emlrtBCI = { 1244,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nh_emlrtBCI = { 985,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ni_emlrtBCI = { 1086,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nj_emlrtBCI = { 1061,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nk_emlrtBCI = { 842,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nl_emlrtBCI = { 188,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 886,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 911,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 1277,/* lineNo */
    "prmtr_point_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 1433,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 1333,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 1318,/* lineNo */
    "sign_restrictions",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo og_emlrtBCI = { 1244,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oh_emlrtBCI = { 985,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oi_emlrtBCI = { 1086,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oj_emlrtBCI = { 1061,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ok_emlrtBCI = { 844,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 891,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 911,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 1326,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 1431,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 1334,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 1279,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pg_emlrtBCI = { 1244,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ph_emlrtBCI = { 985,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pi_emlrtBCI = { 1086,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pj_emlrtBCI = { 1109,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pk_emlrtBCI = { 844,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 891,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 911,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 1327,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 1431,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 1335,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 1279,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qg_emlrtBCI = { 1247,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qh_emlrtBCI = { 985,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qi_emlrtBCI = { 1086,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qj_emlrtBCI = { 1109,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qk_emlrtBCI = { 844,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 909,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 911,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 1328,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 1431,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 1335,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 1299,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rg_emlrtBCI = { 1247,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rh_emlrtBCI = { 985,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ri_emlrtBCI = { 1084,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rj_emlrtBCI = { 1109,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rk_emlrtBCI = { 1450,/* lineNo */
    "corrhg",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 930,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 911,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 1357,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 1431,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 1337,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sf_emlrtBCI = { 1304,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sg_emlrtBCI = { 1247,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sh_emlrtBCI = { 942,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo si_emlrtBCI = { 1084,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sj_emlrtBCI = { 1120,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sk_emlrtBCI = { 1457,/* lineNo */
    "irfmm",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 930,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 905,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 1357,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 1427,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 1338,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tf_emlrtBCI = { 1304,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tg_emlrtBCI = { 1247,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo th_emlrtBCI = { 942,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ti_emlrtBCI = { 1072,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tj_emlrtBCI = { 1120,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tk_emlrtBCI = { 1459,/* lineNo */
    "irfdiffmm",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 930,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 905,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 1385,/* lineNo */
    "errors_hg",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 1427,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 1339,/* lineNo */
    "zj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uf_emlrtBCI = { 1304,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ug_emlrtBCI = { 1247,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uh_emlrtBCI = { 942,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ui_emlrtBCI = { 1072,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uj_emlrtBCI = { 1135,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uk_emlrtBCI = { 1461,/* lineNo */
    "corrmm",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 930,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 952,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 1393,/* lineNo */
    "corrg",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 1427,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 1340,/* lineNo */
    "xj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vf_emlrtBCI = { 1299,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vg_emlrtBCI = { 1210,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vh_emlrtBCI = { 899,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vi_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vj_emlrtBCI = { 1135,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vk_emlrtBCI = { 1462,/* lineNo */
    "corr5mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 930,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 952,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 1401,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 1427,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 1344,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wf_emlrtBCI = { 1299,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wg_emlrtBCI = { 1210,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wh_emlrtBCI = { 899,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wi_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wj_emlrtBCI = { 1135,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wk_emlrtBCI = { 1463,/* lineNo */
    "corr2mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 930,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 952,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 1401,/* lineNo */
    "thetag",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 1425,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 1344,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xf_emlrtBCI = { 1298,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xg_emlrtBCI = { 1210,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xh_emlrtBCI = { 899,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xi_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xj_emlrtBCI = { 1135,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xk_emlrtBCI = { 1464,/* lineNo */
    "corrhmm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 928,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 968,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 1421,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 1425,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 1345,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yf_emlrtBCI = { 1298,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yg_emlrtBCI = { 1210,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yh_emlrtBCI = { 899,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yi_emlrtBCI = { 1074,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yj_emlrtBCI = { 1135,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yk_emlrtBCI = { 1465,/* lineNo */
    "thetamm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 237,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 905,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ad_emlrtDCI = { 942,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ae_emlrtDCI = { 1055,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo b_emlrtDCI = { 196,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 806,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 952,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bd_emlrtDCI = { 899,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo be_emlrtDCI = { 1055,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo c_emlrtDCI = { 196,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 807,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cc_emlrtDCI = { 952,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cd_emlrtDCI = { 899,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ce_emlrtDCI = { 1053,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 198,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 808,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dc_emlrtDCI = { 968,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dd_emlrtDCI = { 897,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo de_emlrtDCI = { 1051,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 202,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 811,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ec_emlrtDCI = { 968,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ed_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ee_emlrtDCI = { 842,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 202,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 813,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fc_emlrtDCI = { 1277,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fd_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fe_emlrtDCI = { 842,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 202,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 813,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gc_emlrtDCI = { 1284,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gd_emlrtDCI = { 1051,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ge_emlrtDCI = { 844,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 816,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hc_emlrtDCI = { 1284,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hd_emlrtDCI = { 1051,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo he_emlrtDCI = { 1457,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 816,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ic_emlrtDCI = { 1288,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo id_emlrtDCI = { 1090,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ie_emlrtDCI = { 1476,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 816,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jc_emlrtDCI = { 1288,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jd_emlrtDCI = { 1086,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 208,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 823,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kc_emlrtDCI = { 1288,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kd_emlrtDCI = { 1086,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 220,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 823,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lc_emlrtDCI = { 1369,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ld_emlrtDCI = { 1084,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 220,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 891,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mc_emlrtDCI = { 1407,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo md_emlrtDCI = { 1072,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 220,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nc_emlrtDCI = { 1407,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nd_emlrtDCI = { 1074,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 220,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 895,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo oc_emlrtDCI = { 1421,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo od_emlrtDCI = { 1074,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 231,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 930,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pc_emlrtDCI = { 1422,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pd_emlrtDCI = { 1065,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 231,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 930,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qc_emlrtDCI = { 1421,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qd_emlrtDCI = { 1065,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 234,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 928,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rc_emlrtDCI = { 1421,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rd_emlrtDCI = { 1067,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 234,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 916,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sc_emlrtDCI = { 1333,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sd_emlrtDCI = { 1067,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 234,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 918,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tc_emlrtDCI = { 1345,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo td_emlrtDCI = { 1061,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 918,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo uc_emlrtDCI = { 1344,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ud_emlrtDCI = { 1109,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 909,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vc_emlrtDCI = { 1304,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vd_emlrtDCI = { 1109,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 909,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wc_emlrtDCI = { 1304,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wd_emlrtDCI = { 1120,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 237,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 911,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xc_emlrtDCI = { 985,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xd_emlrtDCI = { 1120,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 237,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 911,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yc_emlrtDCI = { 985,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yd_emlrtDCI = { 1135,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ab_emlrtECI = { -1,/* nDims */
    1385,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ac_emlrtECI = { 1,/* nDims */
    1135,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo b_emlrtECI = { 1,/* nDims */
    842,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bb_emlrtECI = { 1,/* nDims */
    1398,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bc_emlrtECI = { -1,/* nDims */
    1457,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo c_emlrtECI = { 1,/* nDims */
    891,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cb_emlrtECI = { -1,/* nDims */
    1407,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cc_emlrtECI = { -1,/* nDims */
    1459,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo d_emlrtECI = { 1,/* nDims */
    895,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { -1,/* nDims */
    1421,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo dc_emlrtECI = { -1,/* nDims */
    1461,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo e_emlrtECI = { 1,/* nDims */
    899,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { -1,/* nDims */
    1425,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ec_emlrtECI = { -1,/* nDims */
    1462,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo f_emlrtECI = { -1,/* nDims */
    899,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fb_emlrtECI = { -1,/* nDims */
    1427,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fc_emlrtECI = { -1,/* nDims */
    1463,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo g_emlrtECI = { 1,/* nDims */
    909,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gb_emlrtECI = { -1,/* nDims */
    1431,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gc_emlrtECI = { -1,/* nDims */
    1464,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo h_emlrtECI = { 1,/* nDims */
    930,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hb_emlrtECI = { 1,/* nDims */
    1433,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hc_emlrtECI = { -1,/* nDims */
    1465,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo i_emlrtECI = { -1,/* nDims */
    930,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ib_emlrtECI = { -1,/* nDims */
    1433,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo j_emlrtECI = { 1,/* nDims */
    911,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo jb_emlrtECI = { -1,/* nDims */
    1435,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo k_emlrtECI = { -1,/* nDims */
    911,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo kb_emlrtECI = { -1,/* nDims */
    1438,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
    985,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo lb_emlrtECI = { 1,/* nDims */
    1360,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo m_emlrtECI = { 1,/* nDims */
    985,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo mb_emlrtECI = { -1,/* nDims */
    1362,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { -1,/* nDims */
    1205,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo nb_emlrtECI = { 1,/* nDims */
    1335,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { -1,/* nDims */
    1206,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ob_emlrtECI = { -1,/* nDims */
    1344,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { -1,/* nDims */
    1209,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo pb_emlrtECI = { -1,/* nDims */
    1345,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { -1,/* nDims */
    1210,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo qb_emlrtECI = { 1,/* nDims */
    1346,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo r_emlrtECI = { -1,/* nDims */
    1244,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo rb_emlrtECI = { -1,/* nDims */
    1247,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo s_emlrtECI = { -1,/* nDims */
    1245,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo sb_emlrtECI = { 1,/* nDims */
    1055,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo t_emlrtECI = { -1,/* nDims */
    1257,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo tb_emlrtECI = { -1,/* nDims */
    1055,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo u_emlrtECI = { -1,/* nDims */
    1258,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ub_emlrtECI = { 1,/* nDims */
    1065,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo v_emlrtECI = { 1,/* nDims */
    1328,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo vb_emlrtECI = { 1,/* nDims */
    1086,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo w_emlrtECI = { 1,/* nDims */
    1357,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo wb_emlrtECI = { -1,/* nDims */
    1086,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo x_emlrtECI = { -1,/* nDims */
    1367,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo xb_emlrtECI = { 1,/* nDims */
    1067,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo y_emlrtECI = { 1,/* nDims */
    1383,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo yb_emlrtECI = { -1,/* nDims */
    1067,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  c_struct_T expl_temp;
  emxArray_boolean_T b_tmp_data;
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
  emxArray_real_T *b_expl_temp;
  emxArray_real_T *b_irfdiffg;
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
  double c_tmp_data[25];
  double d_tmp_data[25];
  double e_tmp_data[5];
  double g_tmp_data[2];
  const double *endogenous_variables_data;
  const double *shock_series_data;
  double CAPN;
  double L_sc;
  double d;
  double d1;
  double d2;
  double d3;
  double d4;
  double errors_rows;
  double g;
  double group_size;
  double h;
  double j;
  double l;
  double o_N0;
  double o_base;
  double o_gamma_lr;
  double o_h_max;
  double o_iv;
  double o_ld;
  double o_leads;
  double o_p;
  double o_peak;
  double o_ps;
  double o_scc_lags;
  double o_sign_lag;
  double o_smoothing;
  double o_trend;
  double row;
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
  int b_errors_hg;
  int b_i;
  int b_input_sizes_idx_1;
  int b_loop_ub;
  int b_z;
  int c_b0s1_v;
  int c_i;
  int c_input_sizes_idx_1;
  int c_loop_ub;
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
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int i7;
  int i8;
  int i9;
  int input_sizes_idx_1;
  int jac;
  int k;
  int k_loop_ub = 0;
  int l_loop_ub;
  int loop_ub;
  int m;
  int m_loop_ub;
  int n_loop_ub;
  int o_loop_ub;
  int sizes_idx_1;
  int tmp_size;
  int *r5;
  bool tmp_data[5];
  bool bv[2];
  bool b;
  bool b1;
  bool empty_non_axis_sizes;
  bool o_prior_only;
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
  /*      opts                  : struct of settings. Any field you omit */
  /*                              takes its default in blp_defaults.m (the */
  /*                              same defaults as blp_estimate.m; before */
  /*                              December 2026 the core had its own, which */
  /*                              differed for impact_prior, N0, MM and */
  /*                              verbose). */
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
  /*      out.sc_orders         : the three orders of serial correlation */
  /*                              reported: [1, L+1, L+4], where L is the number */
  /*                              of lagged previous-horizon disturbances */
  /*                              (min(scc_lags,h_max); L = 1 if ac = 0), i.e., */
  /*                              [1 2 5] in the baseline. Order L+1 is the */
  /*                              lowest order the control leaves (see the AR(1) */
  /*                              appendix), so it shows whether enough lags were */
  /*                              included */
  /*      out.corrmm/corr2mm/corr5mm : MM x N matrices of serial correlation of */
  /*                              orders sc_orders(1), sc_orders(2) and */
  /*                              sc_orders(3) (1st, 2nd and 5th in the baseline; */
  /*                              NaN where undefined, e.g., the OCR at h = 0 with */
  /*                              LP-IV, where the first stage fixes the fit) */
  /*                              residual serial correlation per draw, and */
  /*      out.corrhmm           : MM x (h_max+1) matrix of average absolute */
  /*                              cross-equation residual correlation per */
  /*                              draw at each horizon -- all computed inside */
  /*                              the loop in every version of the original */
  /*                              script, now surfaced so a wrapper can */
  /*                              reproduce its serial-correlation diagnostic */
  /*                              plots */
  /* MATLAB Coder: arrays grown in loops (no effect in MATLAB) */
  /*  Settings -- every default is in blp_defaults.m (the same defaults as blp_estimate.m) */
  /*  Internal settings that blp_estimate.m derives (norm_sign, l, n_x, */
  /*  orthogonalize) are read from opts below, with defaults for direct callers. */
  emxInitStruct_struct_T2(&expl_temp);
  c_blp_defaults(opts, &expl_temp);
  o_iv = expl_temp.iv;
  o_p = expl_temp.p;
  o_h_max = expl_temp.h_max;
  o_ld = expl_temp.ld;
  o_ps = expl_temp.ps;
  o_trend = expl_temp.trend;
  o_prior_only = expl_temp.prior_only;
  o_leads = expl_temp.leads;
  o_scc_lags = expl_temp.scc_lags;
  o_smoothing = expl_temp.smoothing;
  o_gamma_lr = expl_temp.gamma_lr;
  o_peak = expl_temp.peak;
  o_base = expl_temp.base;
  o_sign_lag = expl_temp.sign_lag;
  o_N0 = expl_temp.N0;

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
  /* 1 includes a linear time trend with the intercept in every LP regression; 0 drops it (intercept only, as in Piger and Stockwell, 2025, for long differences) */
  if ((expl_temp.ps == 1.0) && ((expl_temp.ld != 1.0) || (expl_temp.iv != 0.0)))
  {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  unused when iv==0,smoothing/Gibbs path, kept for CLP_fcn calls */
  /* number of lagged previous-horizon disturbances (opts.scc_lags; old name control_truncation) */
  /* 0 quarterly, 2 monthly: prior sd lambda_controls*(1+scc_offset)/(j+scc_offset) on lag j (see _func/scc_prior_fcn.m) */
  /* 1 = the shock series is a proxy/instrument for the FIRST endogenous variable (e.g., the policy rate), so the impact prior centres that variable's impact response on norm_sign with lambda_impact, and normalization/IV are available; 0 = no proxied variable, so variable 1 gets the same weak impact prior (mean 0, lambda_impact_others) as all other variables and iv must be 0 */
  /* N-by-1 vector, one entry per endogenous variable (in the column order of endogenous_variables): +1 = response must be non-negative, -1 = non-positive, 0 = unrestricted, for horizons h<=sign_lag. Signs are stated for a shock with norm_sign=+1 (e.g., a contractionary shock) and flip automatically for a shock with norm_sign=-1 (e.g., the expansionary side under sign_asymmetry). Leave empty to use the legacy NZ restrictions hard-coded in GEN_BETA.m (GDP and inflation fall, TWI appreciates, OCR unrestricted). */
  /* true simulates every draw from the prior (GEN_BETA/GEN_SIG both ignore the data) instead of the data-conditioned posterior -- see GEN_BETA.m/GEN_SIG.m. Requires minnesota_variance==1 (a proper, non-degenerate prior on the residual variance); v0=0,d0=0 (the minnesota_variance==0 default) is an improper prior and will produce NaN/Inf draws here. */
  /* independent of verbose -- prints Gibbs-draw progress to the command window every print_every draws, diary-toggled below so it's never written into a diary log */
  CAPN = expl_temp.N0 + expl_temp.MM;

  /*  Derived sizes */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];
  if ((expl_temp.proxy_first != 1.0) && (expl_temp.iv == 1.0)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  if (expl_temp.sign_restrictions.size[0] != 0) {
    if (expl_temp.sign_restrictions.size[0] != endogenous_variables->size[1]) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    } else {
      tmp_size = isMember(expl_temp.sign_restrictions.data,
                          expl_temp.sign_restrictions.size[0], tmp_data);
      input_sizes_idx_1 = tmp_size;
      for (jac = 0; jac < input_sizes_idx_1; jac++) {
        tmp_data[jac] = !tmp_data[jac];
      }

      b_tmp_data.data = &tmp_data[0];
      b_tmp_data.size = &tmp_size;
      b_tmp_data.allocatedSize = 5;
      b_tmp_data.numDimensions = 1;
      b_tmp_data.canFreeData = false;
      if (any(&b_tmp_data)) {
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
    for (jac = 0; jac < loop_ub; jac++) {
      norm_sign_z_data[jac] = opts->norm_sign.data[jac];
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
  CLP_fcn(endogenous_variables, expl_temp.block_exogenous_controls, shock_series,
          opts->l, expl_temp.dummies1, expl_temp.dummies2, opts->norm_sign.data,
          opts->norm_sign.size[0], expl_temp.iv, expl_temp.h_max, expl_temp.p,
          expl_temp.ld, expl_temp.leads, expl_temp.ps, expl_temp.trend,
          Bayes_irfs, Bayes_irfs_median, prmtr_point_store, Bayes_irfs_lower);
  Bayes_irfs_lower_data = Bayes_irfs_lower->data;
  prmtr_point_store_data = prmtr_point_store->data;
  Bayes_irfs_median_data = Bayes_irfs_median->data;
  if (expl_temp.smoothing == 1.0) {
    CLP_diff_fcn(endogenous_variables, expl_temp.block_exogenous_controls,
                 shock_series, opts->l, expl_temp.dummies1, expl_temp.dummies2,
                 opts->norm_sign.data, opts->norm_sign.size[0], expl_temp.iv,
                 expl_temp.h_max, expl_temp.p, expl_temp.ld, expl_temp.leads,
                 expl_temp.ps, expl_temp.trend, Bayes_irfs, Bayes_irfs_median,
                 prmtr_point_store, Bayes_irfs_lower);
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    prmtr_point_store_data = prmtr_point_store->data;
    Bayes_irfs_median_data = Bayes_irfs_median->data;
  }

  emxInit_real_T(&Bayes_irfs_upper, 2);
  Bayes_irfs_upper_data = Bayes_irfs_upper->data;
  if (expl_temp.iv == 1.0) {
    CLP_fcn(endogenous_variables, expl_temp.block_exogenous_controls,
            shock_series, opts->l, expl_temp.dummies1, expl_temp.dummies2,
            opts->norm_sign.data, opts->norm_sign.size[0], 1.0, expl_temp.h_max,
            expl_temp.p, expl_temp.ld, expl_temp.leads, expl_temp.ps,
            expl_temp.trend, Bayes_irfs, Bayes_irfs_median, Bayes_irfs_lower,
            Bayes_irfs_upper);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    Bayes_irfs_median_data = Bayes_irfs_median->data;

    /* ps only affects the iv==0 branch of CLP_fcn, so this call's result (used only for the iv==1 first-stage seed b1) is unaffected by which ps is passed here */
    if (opts->l < 1.0) {
      loop_ub = 0;
    } else {
      if (Bayes_irfs_upper->size[1] < 1) {
        rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1], &ml_emlrtBCI);
      }

      if ((int)opts->l > Bayes_irfs_upper->size[1]) {
        rtDynamicBoundsError((int)opts->l, 1, Bayes_irfs_upper->size[1],
                             &nl_emlrtBCI);
      }

      loop_ub = (int)opts->l;
    }

    input_sizes_idx_1 = prmtr1_point_store->size[0] * prmtr1_point_store->size[1];
    prmtr1_point_store->size[0] = loop_ub;
    b_loop_ub = Bayes_irfs_upper->size[0];
    prmtr1_point_store->size[1] = Bayes_irfs_upper->size[0];
    emxEnsureCapacity_real_T(prmtr1_point_store, input_sizes_idx_1);
    prmtr1_point_store_data = prmtr1_point_store->data;
    for (jac = 0; jac < b_loop_ub; jac++) {
      for (b_i = 0; b_i < loop_ub; b_i++) {
        prmtr1_point_store_data[b_i + prmtr1_point_store->size[0] * jac] =
          Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i];
      }
    }
  }

  emxInit_real_T(&sige2, 2);
  b_ARp_fcn(endogenous_variables, expl_temp.dummies1, expl_temp.dummies2,
            expl_temp.ld, sige2, Bayes_irfs);
  Bayes_irfs_data = Bayes_irfs->data;
  sige2_data = sige2->data;

  /*  Storage */
  d = (double)endogenous_variables->size[1] * (expl_temp.h_max + 1.0);
  if (!(d >= 0.0)) {
    rtNonNegativeError(d, &b_emlrtDCI);
  }

  i = (int)floor(d);
  if (d != i) {
    rtIntegerError(d, &c_emlrtDCI);
  }

  emxInit_real_T(&prmtr_lag_store, 2);
  c_loop_ub = (int)d;
  input_sizes_idx_1 = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = c_loop_ub;
  d_loop_ub = prmtr_point_store->size[1];
  prmtr_lag_store->size[1] = prmtr_point_store->size[1];
  emxEnsureCapacity_real_T(prmtr_lag_store, input_sizes_idx_1);
  if (expl_temp.iv == 1.0) {
    if (c_loop_ub != i) {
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
    for (jac = 0; jac < input_sizes_idx_1; jac++) {
      prmtr1_lag_store_data[jac] = 0.0;
    }
  }

  if (c_loop_ub != i) {
    rtIntegerError(d, &e_emlrtDCI);
  }

  if (!(expl_temp.scc_lags >= 0.0)) {
    rtNonNegativeError(expl_temp.scc_lags, &f_emlrtDCI);
  }

  if (expl_temp.scc_lags != (int)floor(expl_temp.scc_lags)) {
    rtIntegerError(expl_temp.scc_lags, &g_emlrtDCI);
  }

  b = ((prmtr_lag_store->size[0] != 0) && (prmtr_lag_store->size[1] != 0));
  if (b) {
    b_input_sizes_idx_1 = prmtr_lag_store->size[0];
  } else if ((d != 0.0) && ((int)expl_temp.scc_lags != 0)) {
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

  if ((c_loop_ub != b_input_sizes_idx_1) && (!(d == 0.0) && ((int)
        expl_temp.scc_lags != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
  if (empty_non_axis_sizes || b) {
    c_input_sizes_idx_1 = prmtr_lag_store->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }

  if (empty_non_axis_sizes || ((d != 0.0) && ((int)expl_temp.scc_lags != 0))) {
    sizes_idx_1 = (int)expl_temp.scc_lags;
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
  for (jac = 0; jac < b_loop_ub; jac++) {
    prmtr_lag_store_data[jac] = 0.0;
  }

  if (expl_temp.smoothing == 1.0) {
    loop_ub = prmtr_level_store->size[0] * prmtr_level_store->size[1];
    prmtr_level_store->size[0] = b_prmtr_lag_store->size[0];
    prmtr_level_store->size[1] = i1;
    emxEnsureCapacity_real_T(prmtr_level_store, loop_ub);
    prmtr_level_store_data = prmtr_level_store->data;
    for (jac = 0; jac < b_loop_ub; jac++) {
      prmtr_level_store_data[jac] = 0.0;
    }
  }

  if (expl_temp.leads == 1.0) {
    L_sc = d * (double)shock_series->size[1];
    if (!(L_sc >= 0.0)) {
      rtNonNegativeError(L_sc, &h_emlrtDCI);
    }

    if (L_sc != (int)L_sc) {
      rtIntegerError(L_sc, &i_emlrtDCI);
    }

    row = (double)shock_series->size[1] * expl_temp.p;
    if (!(row >= 0.0)) {
      rtNonNegativeError(row, &j_emlrtDCI);
    }

    if (row != (int)floor(row)) {
      rtIntegerError(row, &k_emlrtDCI);
    }

    b_input_sizes_idx_1 = leads_lag_store->size[0] * leads_lag_store->size[1];
    leads_lag_store->size[0] = (int)L_sc;
    leads_lag_store->size[1] = (int)row;
    emxEnsureCapacity_real_T(leads_lag_store, b_input_sizes_idx_1);
    leads_lag_store_data = leads_lag_store->data;
    loop_ub = (int)L_sc * (int)row;
    for (jac = 0; jac < loop_ub; jac++) {
      leads_lag_store_data[jac] = 0.0;
    }
  }

  sum(expl_temp.dummies1);
  sum(expl_temp.dummies2);
  if (!(expl_temp.MM >= 0.0)) {
    rtNonNegativeError(expl_temp.MM, &l_emlrtDCI);
  }

  c_input_sizes_idx_1 = (int)floor(expl_temp.MM);
  if (expl_temp.MM != c_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &m_emlrtDCI);
  }

  d1 = opts->l * (double)endogenous_variables->size[1];
  d2 = d1 * (expl_temp.h_max + 1.0);
  if (!(d2 >= 0.0)) {
    rtNonNegativeError(d2, &n_emlrtDCI);
  }

  i3 = (int)floor(d2);
  if (d2 != i3) {
    rtIntegerError(d2, &o_emlrtDCI);
  }

  loop_ub = out->irfmm->size[0] * out->irfmm->size[1];
  input_sizes_idx_1 = (int)expl_temp.MM;
  out->irfmm->size[0] = input_sizes_idx_1;
  e_loop_ub = (int)d2;
  out->irfmm->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(out->irfmm, loop_ub);
  loop_ub = input_sizes_idx_1 * e_loop_ub;
  for (jac = 0; jac < loop_ub; jac++) {
    out->irfmm->data[jac] = 0.0;
  }

  /* Orders of serial correlation reported: 1st, plus L+1 and L+4 for L lagged */
  /* previous-horizon disturbances ([1 2 5] in the baseline with L = 1) */
  L_sc = fmin(expl_temp.scc_lags, expl_temp.h_max);
  out->sc_orders[0] = 1.0;
  out->sc_orders[1] = L_sc + 1.0;
  out->sc_orders[2] = L_sc + 4.0;

  /* MATLAB Coder (no effect in MATLAB) */
  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &p_emlrtDCI);
  }

  if (c_loop_ub != i) {
    rtIntegerError(d, &q_emlrtDCI);
  }

  loop_ub = out->corrmm->size[0] * out->corrmm->size[1];
  out->corrmm->size[0] = input_sizes_idx_1;
  out->corrmm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corrmm, loop_ub);
  b_loop_ub = input_sizes_idx_1 * c_loop_ub;
  for (jac = 0; jac < b_loop_ub; jac++) {
    out->corrmm->data[jac] = 0.0;
  }

  loop_ub = out->corr5mm->size[0] * out->corr5mm->size[1];
  out->corr5mm->size[0] = input_sizes_idx_1;
  out->corr5mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr5mm, loop_ub);
  for (jac = 0; jac < b_loop_ub; jac++) {
    out->corr5mm->data[jac] = 0.0;
  }

  loop_ub = out->corr2mm->size[0] * out->corr2mm->size[1];
  out->corr2mm->size[0] = input_sizes_idx_1;
  out->corr2mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr2mm, loop_ub);
  for (jac = 0; jac < b_loop_ub; jac++) {
    out->corr2mm->data[jac] = 0.0;
  }

  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &r_emlrtDCI);
  }

  d3 = expl_temp.h_max + 1.0;
  if (!(expl_temp.h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(expl_temp.h_max + 1.0, &s_emlrtDCI);
  }

  i4 = (int)floor(expl_temp.h_max + 1.0);
  if (expl_temp.h_max + 1.0 != i4) {
    rtIntegerError(expl_temp.h_max + 1.0, &t_emlrtDCI);
  }

  loop_ub = out->corrhmm->size[0] * out->corrhmm->size[1];
  out->corrhmm->size[0] = input_sizes_idx_1;
  f_loop_ub = (int)(expl_temp.h_max + 1.0);
  out->corrhmm->size[1] = (int)(expl_temp.h_max + 1.0);
  emxEnsureCapacity_real_T(out->corrhmm, loop_ub);
  loop_ub = input_sizes_idx_1 * (int)(expl_temp.h_max + 1.0);
  for (jac = 0; jac < loop_ub; jac++) {
    out->corrhmm->data[jac] = 0.0;
  }

  if (input_sizes_idx_1 != c_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &u_emlrtDCI);
  }

  d4 = (double)endogenous_variables->size[1] * expl_temp.h_max;
  if (!(d4 >= 0.0)) {
    rtNonNegativeError(d4, &v_emlrtDCI);
  }

  i5 = (int)floor(d4);
  if (d4 != i5) {
    rtIntegerError(d4, &w_emlrtDCI);
  }

  loop_ub = out->thetamm->size[0] * out->thetamm->size[1];
  out->thetamm->size[0] = input_sizes_idx_1;
  g_loop_ub = (int)d4;
  out->thetamm->size[1] = g_loop_ub;
  emxEnsureCapacity_real_T(out->thetamm, loop_ub);
  loop_ub = input_sizes_idx_1 * g_loop_ub;
  for (jac = 0; jac < loop_ub; jac++) {
    out->thetamm->data[jac] = 0.0;
  }

  /*  draws of theta_h (coefficient on the previous-horizon control), h=1..h_max, ac=1 */
  if (expl_temp.smoothing == 1.0) {
    if (input_sizes_idx_1 != c_input_sizes_idx_1) {
      rtIntegerError(expl_temp.MM, &x_emlrtDCI);
    }

    row = (double)(shock_series->size[1] * endogenous_variables->size[1]) *
      (expl_temp.h_max + 1.0);
    if (!(row >= 0.0)) {
      rtNonNegativeError(row, &y_emlrtDCI);
    }

    if (row != (int)floor(row)) {
      rtIntegerError(row, &ab_emlrtDCI);
    }

    loop_ub = out->irfdiffmm->size[0] * out->irfdiffmm->size[1];
    out->irfdiffmm->size[0] = input_sizes_idx_1;
    out->irfdiffmm->size[1] = (int)row;
    emxEnsureCapacity_real_T(out->irfdiffmm, loop_ub);
    loop_ub = input_sizes_idx_1 * (int)row;
    for (jac = 0; jac < loop_ub; jac++) {
      out->irfdiffmm->data[jac] = 0.0;
    }
  }

  /*  scc_origin (default 'same'): projection origin of the previous-horizon */
  /*    disturbance used as the serial correlation control when ld=1. 'same' uses */
  /*    eps^{(h-1)}_{t+h-1} from the same origin t, as in the paper. 'next' reproduces */
  /*    the code before November 2026, in which a storage offset meant that, with */
  /*    long differences only, the control was eps^{(h-1)}_{t+h} from origin t+1. */
  /*    Levels (ld=0) are unaffected: both settings give the same-origin control. */
  b_strcmp(bv);
  if (!c_any(bv)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  if ((expl_temp.ld == 1.0) && c_strcmp(expl_temp.scc_origin)) {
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
  d_strcmp(expl_temp.scc_control, bv);
  if (!c_any(bv)) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  errors_rows_tmp = (expl_temp.ld == 1.0);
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
  emxInit_real_T(&b_expl_temp, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&b_betag1, 2);
  while (g <= CAPN) {
    if (b_mod(g, expl_temp.print_every) == 0.0) {
      /* MATLAB Coder only (web tool progress bar); MATLAB runs the else branch below unchanged */
      if (g < 2.147483648E+9) {
        loop_ub = (int)g;
      } else {
        loop_ub = MAX_int32_T;
      }

      row = rt_roundd_snf(CAPN);
      if (row < 2.147483648E+9) {
        b_loop_ub = (int)row;
      } else {
        b_loop_ub = MAX_int32_T;
      }

      blp_progress(loop_ub, b_loop_ub);
    }

    x_other_lags->size[0] = 0;
    x_other_lags->size[1] = 0;
    if (e_loop_ub != i3) {
      rtIntegerError(d2, &bb_emlrtDCI);
    }

    loop_ub = irfg->size[0];
    irfg->size[0] = e_loop_ub;
    emxEnsureCapacity_real_T(irfg, loop_ub);
    irfg_data = irfg->data;
    if (e_loop_ub != i3) {
      rtIntegerError(d2, &bb_emlrtDCI);
    }

    for (jac = 0; jac < e_loop_ub; jac++) {
      irfg_data[jac] = 0.0;
    }

    if (c_loop_ub != i) {
      rtIntegerError(d, &cb_emlrtDCI);
    }

    loop_ub = corrg->size[0];
    corrg->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corrg, loop_ub);
    corrg_data = corrg->data;
    if (c_loop_ub != i) {
      rtIntegerError(d, &cb_emlrtDCI);
    }

    for (jac = 0; jac < c_loop_ub; jac++) {
      corrg_data[jac] = 0.0;
    }

    if (g_loop_ub != i5) {
      rtIntegerError(d4, &db_emlrtDCI);
    }

    loop_ub = thetag->size[0];
    thetag->size[0] = g_loop_ub;
    emxEnsureCapacity_real_T(thetag, loop_ub);
    thetag_data = thetag->data;
    if (g_loop_ub != i5) {
      rtIntegerError(d4, &db_emlrtDCI);
    }

    for (jac = 0; jac < g_loop_ub; jac++) {
      thetag_data[jac] = 0.0;
    }

    loop_ub = corr5g->size[0];
    corr5g->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corr5g, loop_ub);
    corr5g_data = corr5g->data;
    for (jac = 0; jac < c_loop_ub; jac++) {
      corr5g_data[jac] = 0.0;
    }

    loop_ub = corr2g->size[0];
    corr2g->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corr2g, loop_ub);
    corr2g_data = corr2g->data;
    for (jac = 0; jac < c_loop_ub; jac++) {
      corr2g_data[jac] = 0.0;
    }

    if (d3 != i4) {
      rtIntegerError(d3, &eb_emlrtDCI);
    }

    loop_ub = corrhg->size[0];
    corrhg->size[0] = f_loop_ub;
    emxEnsureCapacity_real_T(corrhg, loop_ub);
    corrhg_data = corrhg->data;
    if ((int)d3 != i4) {
      rtIntegerError(d3, &eb_emlrtDCI);
    }

    for (jac = 0; jac < f_loop_ub; jac++) {
      corrhg_data[jac] = 0.0;
    }

    if (o_smoothing == 1.0) {
      row = (double)(k * N) * (o_h_max + 1.0);
      if (!(row >= 0.0)) {
        rtNonNegativeError(row, &fb_emlrtDCI);
      }

      if (row != (int)floor(row)) {
        rtIntegerError(row, &gb_emlrtDCI);
      }

      b_loop_ub = (int)row;
      loop_ub = irfdiffg->size[0] * irfdiffg->size[1];
      irfdiffg->size[0] = (int)row;
      irfdiffg->size[1] = 1;
      emxEnsureCapacity_real_T(irfdiffg, loop_ub);
      irfdiffg_data = irfdiffg->data;
      for (jac = 0; jac < b_loop_ub; jac++) {
        irfdiffg_data[jac] = 0.0;
      }
    }

    if (!(errors_rows >= 0.0)) {
      rtNonNegativeError(-1.0, &hb_emlrtDCI);
    }

    if (errors_rows != (int)errors_rows) {
      rtIntegerError(errors_rows, &ib_emlrtDCI);
    }

    if (c_loop_ub != i) {
      rtIntegerError(d, &jb_emlrtDCI);
    }

    h_loop_ub = (int)errors_rows;
    loop_ub = errors_g->size[0] * errors_g->size[1];
    errors_g->size[0] = (int)errors_rows;
    errors_g->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(errors_g, loop_ub);
    errors_g_data = errors_g->data;
    loop_ub = (int)errors_rows * c_loop_ub;
    for (jac = 0; jac < loop_ub; jac++) {
      errors_g_data[jac] = 0.0;
    }

    for (h = 0.0; h <= o_h_max; h++) {
      double d5;
      d5 = ((double)T - (o_p + (double)errors_rows_tmp)) - h;
      if (!(d5 >= 0.0)) {
        rtNonNegativeError(d5, &kb_emlrtDCI);
      }

      if (d5 != (int)floor(d5)) {
        rtIntegerError(d5, &lb_emlrtDCI);
      }

      b_errors_hg = (int)d5;
      loop_ub = errors_hg->size[0] * errors_hg->size[1];
      errors_hg->size[0] = (int)d5;
      errors_hg->size[1] = N;
      emxEnsureCapacity_real_T(errors_hg, loop_ub);
      errors_hg_data = errors_hg->data;
      loop_ub = (int)d5 * N;
      for (jac = 0; jac < loop_ub; jac++) {
        errors_hg_data[jac] = 0.0;
      }

      for (c_i = 1; c_i <= N; c_i++) {
        double corr_pair[3];
        double f_tmp_data[2];
        double d0;
        double p;
        double sr_first_data;
        int b_b;
        int d_input_sizes_idx_1;
        int e_input_sizes_idx_1;
        int i_loop_ub;
        int j_loop_ub;
        int n_xnd;
        p = o_p;
        if (o_ld == 1.0) {
          p = o_p + 1.0;
          L_sc = ((o_p + 1.0) + 1.0) + h;
          if (L_sc > T) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &fe_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &mk_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)L_sc - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &nk_emlrtBCI);
            }

            loop_ub = T;
          }

          L_sc = ((double)T - h) - 1.0;
          if (((o_p + 1.0) + 1.0) - 1.0 > L_sc) {
            c_input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (((o_p + 1.0) + 1.0) - 1.0 != (int)floor(((o_p + 1.0) + 1.0) -
                 1.0)) {
              rtIntegerError(((o_p + 1.0) + 1.0) - 1.0, &ee_emlrtDCI);
            }

            if (((int)(((o_p + 1.0) + 1.0) - 1.0) < 1) || ((int)(((o_p + 1.0) +
                   1.0) - 1.0) > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)(((o_p + 1.0) + 1.0) - 1.0), 1,
                                   endogenous_variables->size[0], &kk_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(((o_p + 1.0) + 1.0) - 1.0) - 1;
            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &lk_emlrtBCI);
            }

            b_loop_ub = (int)L_sc;
          }

          if (c_i > N) {
            rtDynamicBoundsError(c_i, 1, N, &n_emlrtBCI);
          }

          sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
          input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
          if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
               (input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
              &b_emlrtECI);
          }

          if (sizes_idx_1 == input_sizes_idx_1) {
            loop_ub = y->size[0];
            y->size[0] = sizes_idx_1;
            emxEnsureCapacity_real_T(y, loop_ub);
            y_data = y->data;
            for (jac = 0; jac < sizes_idx_1; jac++) {
              y_data[jac] = endogenous_variables_data[(b_input_sizes_idx_1 + jac)
                + endogenous_variables->size[0] * (c_i - 1)] -
                endogenous_variables_data[(c_input_sizes_idx_1 + jac) +
                endogenous_variables->size[0] * (c_i - 1)];
            }
          } else {
            binary_expand_op_9(y, endogenous_variables, b_input_sizes_idx_1,
                               loop_ub, c_i, c_input_sizes_idx_1, b_loop_ub);
            y_data = y->data;
          }
        } else {
          L_sc = (o_p + 1.0) + h;
          if (L_sc > T) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &ge_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &pk_emlrtBCI);
            }

            input_sizes_idx_1 = (int)L_sc - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &qk_emlrtBCI);
            }

            loop_ub = T;
          }

          if (c_i > N) {
            rtDynamicBoundsError(c_i, 1, N, &ok_emlrtBCI);
          }

          b_loop_ub = loop_ub - input_sizes_idx_1;
          loop_ub = y->size[0];
          y->size[0] = b_loop_ub;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (jac = 0; jac < b_loop_ub; jac++) {
            y_data[jac] = endogenous_variables_data[(input_sizes_idx_1 + jac) +
              endogenous_variables->size[0] * (c_i - 1)];
          }
        }

        if (o_iv == 1.0) {
          signed char f_input_sizes_idx_1;
          bool b2;
          if (N < 1) {
            rtDynamicBoundsError(1, 1, N, &o_emlrtBCI);
          }

          b_b = endogenous_variables->size[0];
          loop_ub = betag1j->size[0];
          betag1j->size[0] = endogenous_variables->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          for (jac = 0; jac < b_b; jac++) {
            betag1j_data[jac] = opts->norm_sign.data[0] *
              endogenous_variables_data[jac];
          }

          loop_ub = instrumented_variables->size[0] *
            instrumented_variables->size[1];
          instrumented_variables->size[0] = endogenous_variables->size[0];
          instrumented_variables->size[1] = 1;
          emxEnsureCapacity_real_T(instrumented_variables, loop_ub);
          instrumented_variables_data = instrumented_variables->data;
          for (jac = 0; jac < b_b; jac++) {
            instrumented_variables_data[jac] = betag1j_data[jac];
          }

          if (l > 1.0) {
            instrumented_variables->size[0] = 0;
            instrumented_variables->size[1] = 0;
            for (m = 0; m < 2; m++) {
              L_sc = (((double)m + 1.0) - 1.0) * group_size + 1.0;
              row = ((double)m + 1.0) * group_size;
              if (rtIsNaN(L_sc) || rtIsNaN(row)) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                grp->size[1] = 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                grp_data[0] = rtNaN;
              } else if (row < L_sc) {
                grp->size[0] = 1;
                grp->size[1] = 0;
              } else if ((rtIsInf(L_sc) || rtIsInf(row)) && (L_sc == row)) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                grp->size[1] = 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                grp_data[0] = rtNaN;
              } else if (floor(L_sc) == L_sc) {
                loop_ub = grp->size[0] * grp->size[1];
                grp->size[0] = 1;
                b_loop_ub = (int)(row - L_sc);
                grp->size[1] = b_loop_ub + 1;
                emxEnsureCapacity_real_T(grp, loop_ub);
                grp_data = grp->data;
                for (jac = 0; jac <= b_loop_ub; jac++) {
                  grp_data[jac] = L_sc + (double)jac;
                }
              } else {
                eml_float_colon(L_sc, row, grp);
                grp_data = grp->data;
              }

              /* side m's own group of instrument columns within shock_series */
              if (m + 1 > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &p_emlrtBCI);
              }

              loop_ub = betag1j->size[0];
              betag1j->size[0] = b_b;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (jac = 0; jac < b_b; jac++) {
                betag1j_data[jac] = opts->norm_sign.data[m] *
                  endogenous_variables_data[jac];
              }

              b_loop_ub = shock_series->size[0];
              loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
              b_shock_series->size[0] = shock_series->size[0];
              input_sizes_idx_1 = grp->size[1];
              b_shock_series->size[1] = grp->size[1];
              emxEnsureCapacity_boolean_T(b_shock_series, loop_ub);
              b_shock_series_data = b_shock_series->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  if (grp_data[b_i] != (int)floor(grp_data[b_i])) {
                    rtIntegerError(grp_data[b_i], &mb_emlrtDCI);
                  }

                  loop_ub = (int)grp_data[b_i];
                  if ((loop_ub < 1) || (loop_ub > k)) {
                    rtDynamicBoundsError(loop_ub, 1, k, &q_emlrtBCI);
                  }

                  b_shock_series_data[jac + b_shock_series->size[0] * b_i] =
                    (shock_series_data[jac + shock_series->size[0] * (loop_ub -
                      1)] > 0.0);
                }
              }

              b_any(b_shock_series, r);
              b_shock_series_data = r->data;
              if ((b_b != r->size[0]) && ((b_b != 1) && (r->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_b, r->size[0], &c_emlrtECI);
              }

              if (betag1j->size[0] == r->size[0]) {
                for (jac = 0; jac < b_b; jac++) {
                  betag1j_data[jac] *= (double)b_shock_series_data[jac];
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
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = instrumented_variables_data[jac + b_loop_ub * b_i];
                }
              }

              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[jac];
                }
              }

              loop_ub = instrumented_variables->size[0] *
                instrumented_variables->size[1];
              instrumented_variables->size[0] = b_prmtr_lag_store->size[0];
              instrumented_variables->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(instrumented_variables, loop_ub);
              instrumented_variables_data = instrumented_variables->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                instrumented_variables_data[jac] = b_prmtr_lag_store_data[jac];
              }

              /* any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times */
            }
          }

          sr_first_data = (double)T - h;
          if (p + 1.0 > sr_first_data) {
            b_input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &fd_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   instrumented_variables->size[0], &gi_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1,
                                   instrumented_variables->size[0], &hi_emlrtBCI);
            }

            b_loop_ub = (int)sr_first_data;
          }

          if (p > sr_first_data - 1.0) {
            sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &ed_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                   &ei_emlrtBCI);
            }

            sizes_idx_1 = (int)p - 1;
            if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                   instrumented_variables->size[0], &fi_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
          }

          e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
          input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
          if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
              ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1, input_sizes_idx_1,
              &d_emlrtECI);
          }

          L_sc = ((double)T - p) - h;
          if (L_sc < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(L_sc - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(L_sc - 1.0);
            for (b_i = 0; b_i <= loop_ub; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (e_input_sizes_idx_1 == input_sizes_idx_1) {
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = e_input_sizes_idx_1;
            b_loop_ub = instrumented_variables->size[1];
            Bayes_irfs->size[1] = instrumented_variables->size[1];
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i] =
                  instrumented_variables_data[(b_input_sizes_idx_1 + jac) +
                  instrumented_variables->size[0] * b_i] -
                  instrumented_variables_data[(sizes_idx_1 + jac) +
                  instrumented_variables->size[0] * b_i];
              }
            }
          } else {
            binary_expand_op_10(Bayes_irfs, instrumented_variables,
                                b_input_sizes_idx_1, b_loop_ub, sizes_idx_1,
                                c_input_sizes_idx_1);
            Bayes_irfs_data = Bayes_irfs->data;
          }

          if (!(L_sc >= 0.0)) {
            rtNonNegativeError(L_sc, &nb_emlrtDCI);
          }

          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &ob_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (jac = 0; jac < b_loop_ub; jac++) {
            posterior_moments_data[jac] = grp_data[jac];
          }

          repmat(posterior_moments, o_trend, Bayes_irfs_median);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          b = ((Bayes_irfs->size[0] != 0) && (Bayes_irfs->size[1] != 0));
          if (b) {
            b_loop_ub = Bayes_irfs->size[0];
          } else if ((int)L_sc != 0) {
            b_loop_ub = (int)L_sc;
          } else if ((Bayes_irfs_median->size[0] != 0) &&
                     (Bayes_irfs_median->size[1] != 0)) {
            b_loop_ub = Bayes_irfs_median->size[0];
          } else {
            b_loop_ub = Bayes_irfs->size[0];
            if ((int)L_sc > Bayes_irfs->size[0]) {
              b_loop_ub = (int)L_sc;
            }

            if (Bayes_irfs_median->size[0] > b_loop_ub) {
              b_loop_ub = Bayes_irfs_median->size[0];
            }
          }

          if ((Bayes_irfs->size[0] != b_loop_ub) && ((Bayes_irfs->size[0] != 0) &&
               (Bayes_irfs->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)L_sc != b_loop_ub) && ((int)L_sc != 0)) {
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

          if (empty_non_axis_sizes || ((int)L_sc != 0)) {
            f_input_sizes_idx_1 = 1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((Bayes_irfs_median->size[0] != 0) &&
               (Bayes_irfs_median->size[1] != 0))) {
            sizes_idx_1 = Bayes_irfs_median->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_loop_ub;
          x->size[1] = (c_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              x_data[b_i + x->size[0] * jac] = Bayes_irfs_data[b_i + b_loop_ub *
                jac];
            }
          }

          loop_ub = f_input_sizes_idx_1;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            for (jac = 0; jac < b_loop_ub; jac++) {
              x_data[jac + x->size[0] * c_input_sizes_idx_1] = 1.0;
            }
          }

          for (jac = 0; jac < sizes_idx_1; jac++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              x_data[b_i + x->size[0] * ((jac + c_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = Bayes_irfs_median_data[b_i + b_loop_ub *
                jac];
            }
          }

          b2 = !isequal(expl_temp.block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &dd_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &ci_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &di_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (expl_temp.block_exogenous_controls->size
                   [1] != 0)) {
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
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              f_input_sizes_idx_1 = (signed char)
                expl_temp.block_exogenous_controls->size[1];
            } else {
              f_input_sizes_idx_1 = 0;
            }

            loop_ub = b_expl_temp->size[0] * b_expl_temp->size[1];
            b_expl_temp->size[0] = b_loop_ub;
            n_xnd = expl_temp.block_exogenous_controls->size[1];
            b_expl_temp->size[1] = expl_temp.block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_expl_temp, loop_ub);
            b0_m_data = b_expl_temp->data;
            for (b_i = 0; b_i < n_xnd; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                b0_m_data[jac + b_expl_temp->size[0] * b_i] =
                  expl_temp.block_exogenous_controls->data[(c_input_sizes_idx_1
                  + jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = input_sizes_idx_1;
            j_loop_ub = b_input_sizes_idx_1 + f_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = j_loop_ub;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i] =
                  x_data[jac + input_sizes_idx_1 * b_i];
              }
            }

            loop_ub = f_input_sizes_idx_1;
            for (b_i = 0; b_i < loop_ub; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i +
                  b_input_sizes_idx_1)] = b0_m_data[jac + input_sizes_idx_1 *
                  b_i];
              }
            }

            i_loop_ub = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = j_loop_ub;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (jac = 0; jac < loop_ub; jac++) {
              x_data[jac] = Bayes_irfs_median_data[jac];
            }

            if ((o_ld == 1.0) && (o_ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                b_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &cd_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ai_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &bi_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &bd_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p >
                                     expl_temp.block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &xh_emlrtBCI);
                }

                sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &yh_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
              input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
              if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                  input_sizes_idx_1, &e_emlrtECI);
              }

              L_sc = (double)(x->size[1] -
                              expl_temp.block_exogenous_controls->size[1]) + 1.0;
              if (L_sc > x->size[1]) {
                d_input_sizes_idx_1 = 0;
                j_loop_ub = 0;
              } else {
                loop_ub = (int)L_sc;
                if ((L_sc < 1.0) || (loop_ub > j_loop_ub)) {
                  rtDynamicBoundsError(loop_ub, 1, j_loop_ub, &vh_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - 1;
                if (j_loop_ub < 1) {
                  rtDynamicBoundsError(j_loop_ub, 1, j_loop_ub, &wh_emlrtBCI);
                }
              }

              if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = e_input_sizes_idx_1;
                r1->size[1] = expl_temp.block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (b_i = 0; b_i < n_xnd; b_i++) {
                  for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                    b0_m_data[jac + r1->size[0] * b_i] =
                      expl_temp.block_exogenous_controls->data
                      [(b_input_sizes_idx_1 + jac) +
                      expl_temp.block_exogenous_controls->size[0] * b_i] -
                      expl_temp.block_exogenous_controls->data[(sizes_idx_1 +
                      jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_7(r1, &expl_temp, b_input_sizes_idx_1,
                                   b_loop_ub, sizes_idx_1, c_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = j_loop_ub - d_input_sizes_idx_1;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &f_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (jac = 0; jac < loop_ub; jac++) {
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  x_data[b_i + x->size[0] * (d_input_sizes_idx_1 + jac)] =
                    b0_m_data[b_i + input_sizes[0] * jac];
                }
              }
            }
          }

          for (j = 1.0; j <= o_p; j++) {
            if (o_ps == 0.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &ac_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                  rtDynamicBoundsError((int)L_sc, 1, b_b, &tb_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > b_b)) {
                  rtDynamicBoundsError((int)row, 1, b_b, &ub_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                d_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (endogenous_variables->size[1] != 0)) {
                  d_input_sizes_idx_1 = b_loop_ub;
                } else {
                  d_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    d_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != d_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != d_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              b0_m_data = b_endogenous_variables->data;
              for (b_i = 0; b_i < N; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + jac) +
                    endogenous_variables->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = d_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * jac]
                    = x_data[b_i + d_input_sizes_idx_1 * jac];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + input_sizes_idx_1)] = b0_m_data[jac + d_input_sizes_idx_1 *
                    b_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }
            }

            if (o_ld == 1.0) {
              if (o_ps == 1.0) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &wb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &lb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &mb_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  c_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &vb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &jb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &kb_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                if (c_i > N) {
                  rtDynamicBoundsError(c_i, 1, N, &r_emlrtBCI);
                }

                sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
                if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                     (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                    &g_emlrtECI);
                }

                if (sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (jac = 0; jac < sizes_idx_1; jac++) {
                    betag1j_data[jac] = endogenous_variables_data
                      [(b_input_sizes_idx_1 + jac) + endogenous_variables->size
                      [0] * (c_i - 1)] - endogenous_variables_data
                      [(c_input_sizes_idx_1 + jac) + endogenous_variables->size
                      [0] * (c_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     b_input_sizes_idx_1, loop_ub, c_i,
                                     c_input_sizes_idx_1, b_loop_ub);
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
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      b_i] = x_data[jac + b_loop_ub * b_i];
                  }
                }

                for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[jac];
                  }
                }

                loop_ub = x->size[0] * x->size[1];
                x->size[0] = Bayes_irfs_median->size[0];
                x->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(x, loop_ub);
                x_data = x->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_data[jac] = Bayes_irfs_median_data[jac];
                }
              } else {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &yb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &rb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &sb_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &xb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &pb_emlrtBCI);
                  }

                  sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &qb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
                if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    input_sizes_idx_1, &j_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  i_loop_ub = 0;
                  d_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &nb_emlrtBCI);
                  }

                  i_loop_ub = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ob_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = x->size[1];
                }

                if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (b_i = 0; b_i < N; b_i++) {
                    for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                      Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i] =
                        endogenous_variables_data[(b_input_sizes_idx_1 + jac) +
                        endogenous_variables->size[0] * b_i] -
                        endogenous_variables_data[(sizes_idx_1 + jac) +
                        endogenous_variables->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      b_input_sizes_idx_1, b_loop_ub,
                                      sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = d_input_sizes_idx_1 - i_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &k_emlrtECI);
                input_sizes[0] = x->size[0];
                for (jac = 0; jac < loop_ub; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    x_data[b_i + x->size[0] * (i_loop_ub + jac)] =
                      Bayes_irfs_data[b_i + input_sizes[0] * jac];
                  }
                }
              }
            }

            if (o_ps == 1.0) {
              if (c_i == 1) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &sb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &bb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &cb_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 2) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  sizes_idx_1 = 1;
                  c_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  d_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - b_input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (c_input_sizes_idx_1 - sizes_idx_1 !=
                       0)) {
                    d_input_sizes_idx_1 = b_loop_ub;
                  } else {
                    d_input_sizes_idx_1 = x_other_lags->size[0];
                    if (b_loop_ub > x_other_lags->size[0]) {
                      d_input_sizes_idx_1 = b_loop_ub;
                    }
                  }
                }

                if ((x_other_lags->size[0] != d_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != d_input_sizes_idx_1) &&
                    ((input_sizes_idx_1 != 0) && (c_input_sizes_idx_1 -
                      sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  e_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  e_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                     (c_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                  f_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 -
                    sizes_idx_1);
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = input_sizes_idx_1;
                b_loop_ub = c_input_sizes_idx_1 - sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (jac = 0; jac < input_sizes_idx_1; jac++) {
                    b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + jac) +
                      endogenous_variables->size[0] * (sizes_idx_1 + b_i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = d_input_sizes_idx_1;
                b_loop_ub = e_input_sizes_idx_1 + f_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      jac] = x_other_lags_data[b_i + d_input_sizes_idx_1 * jac];
                  }
                }

                loop_ub = f_input_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      (b_i + e_input_sizes_idx_1)] = b0_m_data[jac +
                      d_input_sizes_idx_1 * b_i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_other_lags_data[jac] = Bayes_irfs_median_data[jac];
                }
              } else {
                signed char b_sizes_idx_1;
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &ub_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &hb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &ib_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (c_i - 1 > N) {
                  rtDynamicBoundsError(c_i - 1, 1, N, &db_emlrtBCI);
                }

                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &tb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > b_b)) {
                    rtDynamicBoundsError((int)L_sc, 1, b_b, &fb_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > b_b)) {
                    rtDynamicBoundsError((int)row, 1, b_b, &gb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                if (c_i + 1 > N) {
                  sizes_idx_1 = 0;
                  e_input_sizes_idx_1 = 0;
                } else {
                  if (c_i + 1 > N) {
                    rtDynamicBoundsError(c_i + 1, 1, N, &eb_emlrtBCI);
                  }

                  sizes_idx_1 = c_i;
                  e_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  i_loop_ub = x_other_lags->size[0];
                } else {
                  i_loop_ub = loop_ub - b_input_sizes_idx_1;
                  if (i_loop_ub == 0) {
                    b_loop_ub = c_input_sizes_idx_1 - input_sizes_idx_1;
                    if ((b_loop_ub != 0) && (e_input_sizes_idx_1 - sizes_idx_1
                         != 0)) {
                      i_loop_ub = b_loop_ub;
                    } else {
                      i_loop_ub = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        i_loop_ub = loop_ub - b_input_sizes_idx_1;
                      }

                      if (b_loop_ub > i_loop_ub) {
                        i_loop_ub = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != i_loop_ub) && ((x_other_lags->
                      size[0] != 0) && (x_other_lags->size[1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != i_loop_ub) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                c_input_sizes_idx_1 -= input_sizes_idx_1;
                if ((c_input_sizes_idx_1 != i_loop_ub) && ((c_input_sizes_idx_1
                      != 0) && (e_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (i_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  d_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  d_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  f_input_sizes_idx_1 = (signed char)(c_i - 1);
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (e_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                  b_sizes_idx_1 = (signed char)(e_input_sizes_idx_1 -
                    sizes_idx_1);
                } else {
                  b_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = b_loop_ub;
                b_endogenous_variables->size[1] = c_i - 1;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (b_i = 0; b_i <= c_i - 2; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + jac) +
                      endogenous_variables->size[0] * b_i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
                b_loop_ub = e_input_sizes_idx_1 - sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
                    b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                      b_i] = endogenous_variables_data[(input_sizes_idx_1 + jac)
                      + endogenous_variables->size[0] * (sizes_idx_1 + b_i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = i_loop_ub;
                b_loop_ub = (d_input_sizes_idx_1 + f_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < i_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      jac] = x_other_lags_data[b_i + i_loop_ub * jac];
                  }
                }

                loop_ub = f_input_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < i_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      (b_i + d_input_sizes_idx_1)] = b0_m_data[jac + i_loop_ub *
                      b_i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < i_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      ((b_i + d_input_sizes_idx_1) + f_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[jac + i_loop_ub * b_i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_other_lags_data[jac] = Bayes_irfs_median_data[jac];
                }
              }
            }

            if (b2) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &rb_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc >
                                        expl_temp.block_exogenous_controls->
                                        size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &y_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row >
                                       expl_temp.block_exogenous_controls->size
                                       [0])) {
                  rtDynamicBoundsError((int)row, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ab_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) &&
                    (expl_temp.block_exogenous_controls->size[1] != 0)) {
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
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                sizes_idx_1 = x->size[1];
              } else {
                sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)
                  expl_temp.block_exogenous_controls->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              n_xnd = expl_temp.block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] =
                expl_temp.block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (b_i = 0; b_i < n_xnd; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = expl_temp.block_exogenous_controls->data
                    [(c_input_sizes_idx_1 + jac) +
                    expl_temp.block_exogenous_controls->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = input_sizes_idx_1;
              j_loop_ub = sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = j_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i]
                    = x_data[jac + input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + sizes_idx_1)] = b_prmtr_lag_store_data[jac +
                    input_sizes_idx_1 * b_i];
                }
              }

              d_input_sizes_idx_1 = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = j_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }

              if ((o_ld == 1.0) && (o_ps == 0.0)) {
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &qb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &w_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &x_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &pb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &u_emlrtBCI);
                  }

                  sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &v_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
                if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    input_sizes_idx_1, &h_emlrtECI);
                }

                L_sc = (double)(x->size[1] -
                                expl_temp.block_exogenous_controls->size[1]) +
                  1.0;
                if (L_sc > x->size[1]) {
                  i_loop_ub = 0;
                  j_loop_ub = 0;
                } else {
                  loop_ub = (int)L_sc;
                  if ((L_sc < 1.0) || (loop_ub > j_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, j_loop_ub, &s_emlrtBCI);
                  }

                  i_loop_ub = loop_ub - 1;
                  if (j_loop_ub < 1) {
                    rtDynamicBoundsError(j_loop_ub, 1, j_loop_ub, &t_emlrtBCI);
                  }
                }

                if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = expl_temp.block_exogenous_controls->
                    size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (b_i = 0; b_i < n_xnd; b_i++) {
                    for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                      Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i] =
                        expl_temp.block_exogenous_controls->data
                        [(b_input_sizes_idx_1 + jac) +
                        expl_temp.block_exogenous_controls->size[0] * b_i] -
                        expl_temp.block_exogenous_controls->data[(sizes_idx_1 +
                        jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, &expl_temp, b_input_sizes_idx_1,
                                     b_loop_ub, sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = j_loop_ub - i_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &i_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (jac = 0; jac < loop_ub; jac++) {
                  for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                    x_data[b_i + x->size[0] * (i_loop_ub + jac)] =
                      Bayes_irfs_data[b_i + input_sizes[0] * jac];
                  }
                }
              }
            }
          }

          if (o_ps == 1.0) {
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
            for (jac = 0; jac < input_sizes_idx_1; jac++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * jac] =
                  x_data[b_i + b_loop_ub * jac];
              }
            }

            for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (jac +
                  input_sizes_idx_1)] = x_other_lags_data[b_i + b_loop_ub * jac];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (jac = 0; jac < loop_ub; jac++) {
              x_data[jac] = Bayes_irfs_median_data[jac];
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
          for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * jac] =
                x_data[b_i + b_loop_ub * jac];
            }
          }

          for (jac = 0; jac < sizes_idx_1; jac++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * (jac +
                c_input_sizes_idx_1)] = 0.0;
            }
          }

          if (p + 1.0 > sr_first_data) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ad_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &th_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &uh_emlrtBCI);
            }

            loop_ub = (int)sr_first_data;
          }

          if (l + 1.0 > x->size[1]) {
            e_input_sizes_idx_1 = 0;
            input_sizes_idx_1 = 0;
          } else {
            if ((int)(l + 1.0) > x->size[1]) {
              rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &sh_emlrtBCI);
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
            f_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((x->size[0] != 0) && (input_sizes_idx_1 -
                e_input_sizes_idx_1 != 0))) {
            sizes_idx_1 = input_sizes_idx_1 - e_input_sizes_idx_1;
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = b_loop_ub;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          b0_m_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac + c_shock_series->size[0] * b_i] =
                shock_series_data[(c_input_sizes_idx_1 + jac) +
                shock_series->size[0] * b_i];
            }
          }

          c_input_sizes_idx_1 = x->size[0];
          loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
          Bayes_irfs_median->size[0] = x->size[0];
          b_loop_ub = input_sizes_idx_1 - e_input_sizes_idx_1;
          Bayes_irfs_median->size[1] = b_loop_ub;
          emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
              Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i] =
                x_data[jac + x->size[0] * (e_input_sizes_idx_1 + b_i)];
            }
          }

          loop_ub = z->size[0] * z->size[1];
          z->size[0] = b_input_sizes_idx_1;
          e_input_sizes_idx_1 = f_input_sizes_idx_1 + sizes_idx_1;
          z->size[1] = e_input_sizes_idx_1;
          emxEnsureCapacity_real_T(z, loop_ub);
          z_data = z->data;
          loop_ub = f_input_sizes_idx_1;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
              z_data[jac + z->size[0] * b_i] = b0_m_data[jac +
                b_input_sizes_idx_1 * b_i];
            }
          }

          for (jac = 0; jac < sizes_idx_1; jac++) {
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              z_data[b_i + z->size[0] * (jac + f_input_sizes_idx_1)] =
                Bayes_irfs_median_data[b_i + b_input_sizes_idx_1 * jac];
            }
          }

          if (h > 0.0) {
            j = 0.0;
            if (h > o_scc_lags) {
              j = h - o_scc_lags;
            }

            while (j <= h - 1.0) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                b_loop_ub = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &bc_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &wb_emlrtBCI);
                }

                b_loop_ub = (int)L_sc - 1;
                if (row != (int)floor(row)) {
                  rtIntegerError(row, &cc_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > (int)errors_rows)) {
                  rtDynamicBoundsError((int)row, 1, (int)errors_rows,
                                       &xb_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              input_sizes_idx_1 = (int)((double)N * j + (double)c_i);
              if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_loop_ub)) {
                rtDynamicBoundsError(input_sizes_idx_1, 1, c_loop_ub,
                                     &vb_emlrtBCI);
              }

              c_input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
                betag1j_data[jac] = errors_g_data[(b_loop_ub + jac) +
                  errors_g->size[0] * (input_sizes_idx_1 - 1)];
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
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = Bayes_irfs_lower_data[jac + b_loop_ub * b_i];
                }
              }

              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                    input_sizes_idx_1] = betag1j_data[jac];
                }
              }

              loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
              Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
              Bayes_irfs_lower->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
              Bayes_irfs_lower_data = Bayes_irfs_lower->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                Bayes_irfs_lower_data[jac] = b_prmtr_lag_store_data[jac];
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
          for (jac = 0; jac < loop_ub; jac++) {
            z11_data[jac] = z_data[jac];
          }

          if (o_leads == 1.0) {
            for (j = 1.0; j <= fmin(o_p, h); j++) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &dc_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &yb_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (row != (int)row) {
                  rtIntegerError(row, &ec_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &ac_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0));
              if (b) {
                input_sizes_idx_1 = Bayes_irfs_lower->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  input_sizes_idx_1 = b_loop_ub;
                } else {
                  input_sizes_idx_1 = Bayes_irfs_lower->size[0];
                  if (b_loop_ub > Bayes_irfs_lower->size[0]) {
                    input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((Bayes_irfs_lower->size[0] != input_sizes_idx_1) &&
                  ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                e_input_sizes_idx_1 = Bayes_irfs_lower->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b0_m_data[jac + c_shock_series->size[0] * b_i] =
                    shock_series_data[(c_input_sizes_idx_1 + jac) +
                    shock_series->size[0] * b_i];
                }
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = input_sizes_idx_1;
              b_loop_ub = e_input_sizes_idx_1 + f_input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = Bayes_irfs_lower_data[jac + input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * (b_i
                    + e_input_sizes_idx_1)] = b0_m_data[jac + input_sizes_idx_1 *
                    b_i];
                }
              }

              loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
              Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
              Bayes_irfs_lower->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
              Bayes_irfs_lower_data = Bayes_irfs_lower->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                Bayes_irfs_lower_data[jac] = b_prmtr_lag_store_data[jac];
              }
            }
          }

          if ((o_smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &yc_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     instrumented_variables->size[0],
                                     &qh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     instrumented_variables->size[0],
                                     &rh_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            if (p > sr_first_data - 1.0) {
              sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &xc_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                     &oh_emlrtBCI);
              }

              sizes_idx_1 = (int)p - 1;
              if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0)
                   > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                     instrumented_variables->size[0],
                                     &ph_emlrtBCI);
              }

              b_loop_ub = (int)(sr_first_data - 1.0);
            }

            e_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
            c_input_sizes_idx_1 = b_loop_ub - sizes_idx_1;
            if ((e_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((e_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                c_input_sizes_idx_1, &l_emlrtECI);
            }

            if (l < 1.0) {
              d_input_sizes_idx_1 = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &mh_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &nh_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)l;
            }

            input_sizes_idx_1 = (int)((h - 1.0) * (double)N + (double)c_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 >
                 prmtr_level_store->size[0])) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, prmtr_level_store->
                                   size[0], &bc_emlrtBCI);
            }

            input_sizes[1] = d_input_sizes_idx_1;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              f_tmp_data[b_i] = prmtr_level_store_data[(input_sizes_idx_1 +
                prmtr_level_store->size[0] * b_i) - 1];
            }

            if (e_input_sizes_idx_1 == c_input_sizes_idx_1) {
              loop_ub = a->size[0] * a->size[1];
              a->size[0] = e_input_sizes_idx_1;
              b_loop_ub = instrumented_variables->size[1];
              a->size[1] = instrumented_variables->size[1];
              emxEnsureCapacity_real_T(a, loop_ub);
              b0_m_data = a->data;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                  b0_m_data[jac + a->size[0] * b_i] =
                    instrumented_variables_data[(b_input_sizes_idx_1 + jac) +
                    instrumented_variables->size[0] * b_i] -
                    instrumented_variables_data[(sizes_idx_1 + jac) +
                    instrumented_variables->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_10(a, instrumented_variables, b_input_sizes_idx_1,
                                  loop_ub, sizes_idx_1, b_loop_ub);
              b0_m_data = a->data;
            }

            d_dynamic_size_checks(a, input_sizes, a->size[1],
                                  d_input_sizes_idx_1);
            b_loop_ub = a->size[0];
            input_sizes_idx_1 = a->size[1];
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = a->size[0];
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              posterior_moments_data[jac] = 0.0;
            }

            for (jac = 0; jac < input_sizes_idx_1; jac++) {
              L_sc = f_tmp_data[jac];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                posterior_moments_data[b_i] += b0_m_data[b_i + a->size[0] * jac]
                  * L_sc;
              }
            }

            loop_ub = y->size[0];
            if ((y->size[0] != a->size[0]) && ((y->size[0] != 1) && (a->size[0]
                  != 1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], a->size[0], &m_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              for (jac = 0; jac < loop_ub; jac++) {
                y_data[jac] -= posterior_moments_data[jac];
              }
            } else {
              c_minus(y, posterior_moments);
              y_data = y->data;
            }
          }
        } else {
          signed char b_sizes_idx_1;
          signed char f_input_sizes_idx_1;
          bool b2;
          sr_first_data = (double)T - h;
          if (p + 1.0 > sr_first_data) {
            input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &de_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &ik_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &jk_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)sr_first_data;
          }

          if (k < 1) {
            d_input_sizes_idx_1 = 0;
          } else {
            d_input_sizes_idx_1 = k;
          }

          L_sc = ((double)T - p) - h;
          if (rtIsNaN(L_sc)) {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (L_sc < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(L_sc - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(L_sc - 1.0);
            for (jac = 0; jac <= loop_ub; jac++) {
              grp_data[jac] = (double)jac + 1.0;
            }
          }

          if (!(L_sc >= 0.0)) {
            rtNonNegativeError(L_sc, &gd_emlrtDCI);
          }

          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &hd_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (jac = 0; jac < b_loop_ub; jac++) {
            posterior_moments_data[jac] = grp_data[jac];
          }

          repmat(posterior_moments, o_trend, Bayes_irfs_median);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          b_loop_ub = c_input_sizes_idx_1 - input_sizes_idx_1;
          b = ((b_loop_ub != 0) && (d_input_sizes_idx_1 != 0));
          if (b) {
            c_input_sizes_idx_1 = b_loop_ub;
          } else if ((int)L_sc != 0) {
            c_input_sizes_idx_1 = (int)L_sc;
          } else if ((Bayes_irfs_median->size[0] != 0) &&
                     (Bayes_irfs_median->size[1] != 0)) {
            c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
          } else {
            if (b_loop_ub >= 0) {
              c_input_sizes_idx_1 = b_loop_ub;
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if ((int)L_sc > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = (int)L_sc;
            }

            if (Bayes_irfs_median->size[0] > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            }
          }

          if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
               (d_input_sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)L_sc != c_input_sizes_idx_1) && ((int)L_sc != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((Bayes_irfs_median->size[0] != c_input_sizes_idx_1) &&
              ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b) {
            f_input_sizes_idx_1 = (signed char)d_input_sizes_idx_1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)L_sc != 0)) {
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
          for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac + c_shock_series->size[0] * b_i] =
                shock_series_data[(input_sizes_idx_1 + jac) + shock_series->
                size[0] * b_i];
            }
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = c_input_sizes_idx_1;
          x->size[1] = (f_input_sizes_idx_1 + b_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = f_input_sizes_idx_1;
          for (jac = 0; jac < loop_ub; jac++) {
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              x_data[b_i + x->size[0] * jac] = b0_m_data[b_i +
                c_input_sizes_idx_1 * jac];
            }
          }

          loop_ub = b_sizes_idx_1;
          for (jac = 0; jac < loop_ub; jac++) {
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              x_data[b_i + x->size[0] * f_input_sizes_idx_1] = 1.0;
            }
          }

          for (jac = 0; jac < sizes_idx_1; jac++) {
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              x_data[b_i + x->size[0] * ((jac + f_input_sizes_idx_1) +
                b_sizes_idx_1)] = Bayes_irfs_median_data[b_i +
                c_input_sizes_idx_1 * jac];
            }
          }

          b2 = !isequal(expl_temp.block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &ce_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &gk_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &hk_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (expl_temp.block_exogenous_controls->size
                   [1] != 0)) {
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
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              f_input_sizes_idx_1 = (signed char)
                expl_temp.block_exogenous_controls->size[1];
            } else {
              f_input_sizes_idx_1 = 0;
            }

            loop_ub = b_expl_temp->size[0] * b_expl_temp->size[1];
            b_expl_temp->size[0] = b_loop_ub;
            n_xnd = expl_temp.block_exogenous_controls->size[1];
            b_expl_temp->size[1] = expl_temp.block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_expl_temp, loop_ub);
            b0_m_data = b_expl_temp->data;
            for (b_i = 0; b_i < n_xnd; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                b0_m_data[jac + b_expl_temp->size[0] * b_i] =
                  expl_temp.block_exogenous_controls->data[(c_input_sizes_idx_1
                  + jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = input_sizes_idx_1;
            j_loop_ub = b_input_sizes_idx_1 + f_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = j_loop_ub;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i] =
                  x_data[jac + input_sizes_idx_1 * b_i];
              }
            }

            loop_ub = f_input_sizes_idx_1;
            for (b_i = 0; b_i < loop_ub; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i +
                  b_input_sizes_idx_1)] = b0_m_data[jac + input_sizes_idx_1 *
                  b_i];
              }
            }

            e_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = j_loop_ub;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (jac = 0; jac < loop_ub; jac++) {
              x_data[jac] = Bayes_irfs_median_data[jac];
            }

            if ((o_ld == 1.0) && (o_ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                b_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &be_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ek_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &fk_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &ae_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p >
                                     expl_temp.block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ck_emlrtBCI);
                }

                sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &dk_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              d_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
              input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
              if ((d_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((d_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                  input_sizes_idx_1, &sb_emlrtECI);
              }

              L_sc = (double)(x->size[1] -
                              expl_temp.block_exogenous_controls->size[1]) + 1.0;
              if (L_sc > x->size[1]) {
                i_loop_ub = 0;
                j_loop_ub = 0;
              } else {
                loop_ub = (int)L_sc;
                if ((L_sc < 1.0) || (loop_ub > j_loop_ub)) {
                  rtDynamicBoundsError(loop_ub, 1, j_loop_ub, &ak_emlrtBCI);
                }

                i_loop_ub = loop_ub - 1;
                if (j_loop_ub < 1) {
                  rtDynamicBoundsError(j_loop_ub, 1, j_loop_ub, &bk_emlrtBCI);
                }
              }

              if (d_input_sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = d_input_sizes_idx_1;
                r1->size[1] = expl_temp.block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (b_i = 0; b_i < n_xnd; b_i++) {
                  for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                    b0_m_data[jac + r1->size[0] * b_i] =
                      expl_temp.block_exogenous_controls->data
                      [(b_input_sizes_idx_1 + jac) +
                      expl_temp.block_exogenous_controls->size[0] * b_i] -
                      expl_temp.block_exogenous_controls->data[(sizes_idx_1 +
                      jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_7(r1, &expl_temp, b_input_sizes_idx_1,
                                   b_loop_ub, sizes_idx_1, c_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = j_loop_ub - i_loop_ub;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &tb_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (jac = 0; jac < loop_ub; jac++) {
                for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                  x_data[b_i + x->size[0] * (i_loop_ub + jac)] = b0_m_data[b_i +
                    input_sizes[0] * jac];
                }
              }
            }
          }

          for (j = 1.0; j <= o_p; j++) {
            if (o_ps == 0.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &td_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size
                                       [0], &nj_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)row, 1, endogenous_variables->size[0],
                                       &oj_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                d_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (endogenous_variables->size[1] != 0)) {
                  d_input_sizes_idx_1 = b_loop_ub;
                } else {
                  d_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    d_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != d_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != d_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              b0_m_data = b_endogenous_variables->data;
              for (b_i = 0; b_i < N; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + jac) +
                    endogenous_variables->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = d_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * jac]
                    = x_data[b_i + d_input_sizes_idx_1 * jac];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + input_sizes_idx_1)] = b0_m_data[jac + d_input_sizes_idx_1 *
                    b_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }
            }

            if (o_ld == 1.0) {
              if (o_ps == 1.0) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &qd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &fj_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &gj_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  c_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &pd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &dj_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &ej_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                if (c_i > N) {
                  rtDynamicBoundsError(c_i, 1, N, &ii_emlrtBCI);
                }

                sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
                if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                     (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                    &ub_emlrtECI);
                }

                if (sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (jac = 0; jac < sizes_idx_1; jac++) {
                    betag1j_data[jac] = endogenous_variables_data
                      [(b_input_sizes_idx_1 + jac) + endogenous_variables->size
                      [0] * (c_i - 1)] - endogenous_variables_data
                      [(c_input_sizes_idx_1 + jac) + endogenous_variables->size
                      [0] * (c_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     b_input_sizes_idx_1, loop_ub, c_i,
                                     c_input_sizes_idx_1, b_loop_ub);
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
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      b_i] = x_data[jac + b_loop_ub * b_i];
                  }
                }

                for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[jac];
                  }
                }

                loop_ub = x->size[0] * x->size[1];
                x->size[0] = Bayes_irfs_median->size[0];
                x->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(x, loop_ub);
                x_data = x->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_data[jac] = Bayes_irfs_median_data[jac];
                }
              } else {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &sd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &lj_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &mj_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &rd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &jj_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &kj_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                e_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                sizes_idx_1 = c_input_sizes_idx_1 - b_input_sizes_idx_1;
                if ((e_input_sizes_idx_1 != sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1, sizes_idx_1,
                    &xb_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  i_loop_ub = 0;
                  d_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &hj_emlrtBCI);
                  }

                  i_loop_ub = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ij_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = x->size[1];
                }

                if (e_input_sizes_idx_1 == sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (b_i = 0; b_i < N; b_i++) {
                    for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                      Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i] =
                        endogenous_variables_data[(input_sizes_idx_1 + jac) +
                        endogenous_variables->size[0] * b_i] -
                        endogenous_variables_data[(b_input_sizes_idx_1 + jac) +
                        endogenous_variables->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      input_sizes_idx_1, b_loop_ub,
                                      b_input_sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = d_input_sizes_idx_1 - i_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &yb_emlrtECI);
                input_sizes[0] = x->size[0];
                for (jac = 0; jac < loop_ub; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    x_data[b_i + x->size[0] * (i_loop_ub + jac)] =
                      Bayes_irfs_data[b_i + input_sizes[0] * jac];
                  }
                }
              }
            }

            if (o_ps == 1.0) {
              if (c_i == 1) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &md_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &ti_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &ui_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 2) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  sizes_idx_1 = 1;
                  c_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  d_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - b_input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (c_input_sizes_idx_1 - sizes_idx_1 !=
                       0)) {
                    d_input_sizes_idx_1 = b_loop_ub;
                  } else {
                    d_input_sizes_idx_1 = x_other_lags->size[0];
                    if (b_loop_ub > x_other_lags->size[0]) {
                      d_input_sizes_idx_1 = b_loop_ub;
                    }
                  }
                }

                if ((x_other_lags->size[0] != d_input_sizes_idx_1) &&
                    ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != d_input_sizes_idx_1) &&
                    ((input_sizes_idx_1 != 0) && (c_input_sizes_idx_1 -
                      sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  e_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  e_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                     (c_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                  f_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 -
                    sizes_idx_1);
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = input_sizes_idx_1;
                b_loop_ub = c_input_sizes_idx_1 - sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (jac = 0; jac < input_sizes_idx_1; jac++) {
                    b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                      endogenous_variables_data[(b_input_sizes_idx_1 + jac) +
                      endogenous_variables->size[0] * (sizes_idx_1 + b_i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = d_input_sizes_idx_1;
                b_loop_ub = e_input_sizes_idx_1 + f_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      jac] = x_other_lags_data[b_i + d_input_sizes_idx_1 * jac];
                  }
                }

                loop_ub = f_input_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      (b_i + e_input_sizes_idx_1)] = b0_m_data[jac +
                      d_input_sizes_idx_1 * b_i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_other_lags_data[jac] = Bayes_irfs_median_data[jac];
                }
              } else {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &od_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &bj_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &cj_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 1) {
                  rtDynamicBoundsError(1, 1, N, &vi_emlrtBCI);
                }

                if (c_i - 1 > N) {
                  rtDynamicBoundsError(c_i - 1, 1, N, &wi_emlrtBCI);
                }

                if (L_sc > row) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &nd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &yi_emlrtBCI);
                  }

                  sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &aj_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                if (c_i + 1 > N) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (c_i + 1 > N) {
                    rtDynamicBoundsError(c_i + 1, 1, N, &xi_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = c_i;
                  b_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  i_loop_ub = x_other_lags->size[0];
                } else {
                  i_loop_ub = loop_ub - input_sizes_idx_1;
                  if (i_loop_ub == 0) {
                    b_loop_ub = c_input_sizes_idx_1 - sizes_idx_1;
                    if ((b_loop_ub != 0) && (b_input_sizes_idx_1 -
                         d_input_sizes_idx_1 != 0)) {
                      i_loop_ub = b_loop_ub;
                    } else {
                      i_loop_ub = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        i_loop_ub = loop_ub - input_sizes_idx_1;
                      }

                      if (b_loop_ub > i_loop_ub) {
                        i_loop_ub = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != i_loop_ub) && ((x_other_lags->
                      size[0] != 0) && (x_other_lags->size[1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - input_sizes_idx_1;
                if ((b_loop_ub != i_loop_ub) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                c_input_sizes_idx_1 -= sizes_idx_1;
                if ((c_input_sizes_idx_1 != i_loop_ub) && ((c_input_sizes_idx_1
                      != 0) && (b_input_sizes_idx_1 - d_input_sizes_idx_1 != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (i_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  e_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  e_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  f_input_sizes_idx_1 = (signed char)(c_i - 1);
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (b_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  b_sizes_idx_1 = (signed char)(b_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  b_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = b_loop_ub;
                b_endogenous_variables->size[1] = c_i - 1;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (b_i = 0; b_i <= c_i - 2; b_i++) {
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    b0_m_data[jac + b_endogenous_variables->size[0] * b_i] =
                      endogenous_variables_data[(input_sizes_idx_1 + jac) +
                      endogenous_variables->size[0] * b_i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
                b_loop_ub = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
                    b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                      b_i] = endogenous_variables_data[(sizes_idx_1 + jac) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + b_i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = i_loop_ub;
                b_loop_ub = (e_input_sizes_idx_1 + f_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < i_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      jac] = x_other_lags_data[b_i + i_loop_ub * jac];
                  }
                }

                loop_ub = f_input_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < i_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      (b_i + e_input_sizes_idx_1)] = b0_m_data[jac + i_loop_ub *
                      b_i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (jac = 0; jac < i_loop_ub; jac++) {
                    Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                      ((b_i + e_input_sizes_idx_1) + f_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[jac + i_loop_ub * b_i];
                  }
                }

                loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
                x_other_lags->size[0] = Bayes_irfs_median->size[0];
                x_other_lags->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(x_other_lags, loop_ub);
                x_other_lags_data = x_other_lags->data;
                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  x_other_lags_data[jac] = Bayes_irfs_median_data[jac];
                }
              }
            }

            if (b2) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &ld_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc >
                                        expl_temp.block_exogenous_controls->
                                        size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ri_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row >
                                       expl_temp.block_exogenous_controls->size
                                       [0])) {
                  rtDynamicBoundsError((int)row, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &si_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) &&
                    (expl_temp.block_exogenous_controls->size[1] != 0)) {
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
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)
                  expl_temp.block_exogenous_controls->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              n_xnd = expl_temp.block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] =
                expl_temp.block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (b_i = 0; b_i < n_xnd; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = expl_temp.block_exogenous_controls->data
                    [(c_input_sizes_idx_1 + jac) +
                    expl_temp.block_exogenous_controls->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = input_sizes_idx_1;
              j_loop_ub = b_input_sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = j_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i]
                    = x_data[jac + input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + b_input_sizes_idx_1)] = b_prmtr_lag_store_data[jac +
                    input_sizes_idx_1 * b_i];
                }
              }

              i_loop_ub = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = j_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }

              if ((o_ld == 1.0) && (o_ps == 0.0)) {
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &kd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &pi_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &qi_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &jd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &ni_emlrtBCI);
                  }

                  sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &oi_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)row;
                }

                e_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 - sizes_idx_1;
                if ((e_input_sizes_idx_1 != input_sizes_idx_1) &&
                    ((e_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    input_sizes_idx_1, &vb_emlrtECI);
                }

                L_sc = (double)(x->size[1] -
                                expl_temp.block_exogenous_controls->size[1]) +
                  1.0;
                if (L_sc > x->size[1]) {
                  d_input_sizes_idx_1 = 0;
                  j_loop_ub = 0;
                } else {
                  loop_ub = (int)L_sc;
                  if ((L_sc < 1.0) || (loop_ub > j_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, j_loop_ub, &li_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = loop_ub - 1;
                  if (j_loop_ub < 1) {
                    rtDynamicBoundsError(j_loop_ub, 1, j_loop_ub, &mi_emlrtBCI);
                  }
                }

                if (e_input_sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = e_input_sizes_idx_1;
                  Bayes_irfs->size[1] = expl_temp.block_exogenous_controls->
                    size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (b_i = 0; b_i < n_xnd; b_i++) {
                    for (jac = 0; jac < e_input_sizes_idx_1; jac++) {
                      Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i] =
                        expl_temp.block_exogenous_controls->data
                        [(b_input_sizes_idx_1 + jac) +
                        expl_temp.block_exogenous_controls->size[0] * b_i] -
                        expl_temp.block_exogenous_controls->data[(sizes_idx_1 +
                        jac) + expl_temp.block_exogenous_controls->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, &expl_temp, b_input_sizes_idx_1,
                                     b_loop_ub, sizes_idx_1, c_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = j_loop_ub - d_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &wb_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (jac = 0; jac < loop_ub; jac++) {
                  for (b_i = 0; b_i < i_loop_ub; b_i++) {
                    x_data[b_i + x->size[0] * (d_input_sizes_idx_1 + jac)] =
                      Bayes_irfs_data[b_i + input_sizes[0] * jac];
                  }
                }
              }
            }

            if (o_leads == 1.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &id_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &ji_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &ki_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                d_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  d_input_sizes_idx_1 = b_loop_ub;
                } else {
                  d_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    d_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != d_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - c_input_sizes_idx_1;
              if ((b_loop_ub != d_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                f_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_prmtr_lag_store->size[1] = k;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = shock_series_data[(c_input_sizes_idx_1 + jac) +
                    shock_series->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = d_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * jac]
                    = x_data[b_i + d_input_sizes_idx_1 * jac];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < d_input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + input_sizes_idx_1)] = b_prmtr_lag_store_data[jac +
                    d_input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }
            }
          }

          if (o_ps == 1.0) {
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
              sizes_idx_1 = x_other_lags->size[1];
            } else {
              sizes_idx_1 = 0;
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = b_loop_ub;
            input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
            Bayes_irfs_median->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i] =
                  x_data[jac + b_loop_ub * b_i];
              }
            }

            for (b_i = 0; b_i < sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i +
                  c_input_sizes_idx_1)] = x_other_lags_data[jac + b_loop_ub *
                  b_i];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (jac = 0; jac < loop_ub; jac++) {
              x_data[jac] = Bayes_irfs_median_data[jac];
            }

            x_other_lags->size[0] = 0;
            x_other_lags->size[1] = 0;
          }

          b_b = x->size[1];
          if (h > 0.0) {
            j = 0.0;
            if (h > o_scc_lags) {
              j = h - o_scc_lags;
            }

            while (j <= h - 1.0) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                b_loop_ub = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &ud_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &qj_emlrtBCI);
                }

                b_loop_ub = (int)L_sc - 1;
                if (row != (int)floor(row)) {
                  rtIntegerError(row, &vd_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > (int)errors_rows)) {
                  rtDynamicBoundsError((int)row, 1, (int)errors_rows,
                                       &rj_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              input_sizes_idx_1 = (int)((double)N * j + (double)c_i);
              if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > c_loop_ub)) {
                rtDynamicBoundsError(input_sizes_idx_1, 1, c_loop_ub,
                                     &pj_emlrtBCI);
              }

              b_input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
                betag1j_data[jac] = errors_g_data[(b_loop_ub + jac) +
                  errors_g->size[0] * (input_sizes_idx_1 - 1)];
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
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i]
                    = x_data[jac + b_loop_ub * b_i];
                }
              }

              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[jac];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }

              j++;
            }
          }

          n_xnd = x->size[1];
          if (o_leads == 1.0) {
            for (j = 1.0; j <= fmin(o_p, h); j++) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &wd_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &sj_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)L_sc - 1;
                if (row != (int)row) {
                  rtIntegerError(row, &xd_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &tj_emlrtBCI);
                }

                loop_ub = (int)row;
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
                f_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b0_m_data[jac + c_shock_series->size[0] * b_i] =
                    shock_series_data[(c_input_sizes_idx_1 + jac) +
                    shock_series->size[0] * b_i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = b_input_sizes_idx_1;
              b_loop_ub = input_sizes_idx_1 + f_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i]
                    = x_data[jac + b_input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
                  Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * (b_i
                    + input_sizes_idx_1)] = b0_m_data[jac + b_input_sizes_idx_1 *
                    b_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (jac = 0; jac < loop_ub; jac++) {
                x_data[jac] = Bayes_irfs_median_data[jac];
              }
            }
          }

          if ((o_smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              input_sizes_idx_1 = -1;
              loop_ub = -1;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &yd_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                     &xj_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 2;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                     &yj_emlrtBCI);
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
                                     &vj_emlrtBCI);
              }

              if (k > prmtr_level_store->size[1]) {
                rtDynamicBoundsError(k, 1, prmtr_level_store->size[1],
                                     &wj_emlrtBCI);
              }

              c_input_sizes_idx_1 = k;
            }

            b_loop_ub = (int)((double)N * (h - 1.0) + (double)c_i);
            if ((b_loop_ub < 1) || (b_loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(b_loop_ub, 1, prmtr_level_store->size[0],
                                   &uj_emlrtBCI);
            }

            input_sizes[1] = c_input_sizes_idx_1;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              f_tmp_data[b_i] = prmtr_level_store_data[(b_loop_ub +
                prmtr_level_store->size[0] * b_i) - 1];
            }

            b_loop_ub = loop_ub - input_sizes_idx_1;
            loop_ub = d_shock_series->size[0] * d_shock_series->size[1];
            d_shock_series->size[0] = b_loop_ub;
            d_shock_series->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(d_shock_series, loop_ub);
            b0_m_data = d_shock_series->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                b0_m_data[jac + d_shock_series->size[0] * b_i] =
                  shock_series_data[((input_sizes_idx_1 + jac) +
                                     shock_series->size[0] * b_i) + 1];
              }
            }

            d_dynamic_size_checks(d_shock_series, input_sizes,
                                  d_input_sizes_idx_1, c_input_sizes_idx_1);
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              posterior_moments_data[b_i] = 0.0;
            }

            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              L_sc = f_tmp_data[b_i];
              for (jac = 0; jac < b_loop_ub; jac++) {
                posterior_moments_data[jac] += shock_series_data
                  [((input_sizes_idx_1 + jac) + shock_series->size[0] * b_i) + 1]
                  * L_sc;
              }
            }

            loop_ub = y->size[0];
            if ((y->size[0] != b_loop_ub) && ((y->size[0] != 1) && (b_loop_ub !=
                  1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], b_loop_ub, &ac_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              for (jac = 0; jac < loop_ub; jac++) {
                y_data[jac] -= posterior_moments_data[jac];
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
          for (jac = 0; jac < loop_ub; jac++) {
            Bayes_irfs_lower_data[jac] = x_data[jac];
          }
        }

        /* =================  PRIOR PARAMETERS ==================== */
        input_sizes_idx_1 = Bayes_irfs_lower->size[1];
        loop_ub = b0_m->size[0];
        b0_m->size[0] = Bayes_irfs_lower->size[1];
        emxEnsureCapacity_real_T(b0_m, loop_ub);
        b0_m_data = b0_m->data;
        for (jac = 0; jac < input_sizes_idx_1; jac++) {
          b0_m_data[jac] = 0.0;
        }

        eye(Bayes_irfs_lower->size[1], Bayes_irfs_upper);
        Bayes_irfs_upper_data = Bayes_irfs_upper->data;
        loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
        for (jac = 0; jac < loop_ub; jac++) {
          Bayes_irfs_upper_data[jac] *= 1.0E+10;
        }

        if (o_smoothing == 1.0) {
          if ((h < o_peak) && (h > 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &ih_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &jh_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &kh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &lh_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            L_sc = 8.0 / ((o_base + o_peak) - h);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (c_i > loop_ub) {
              rtDynamicBoundsError(c_i, 1, loop_ub, &cc_emlrtBCI);
            }

            L_sc = sige2_data[c_i - 1] * (L_sc * L_sc);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              Bayes_irfs_data[b_i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = c_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &n_emlrtECI);
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i] =
                  Bayes_irfs_data[jac + b_loop_ub * b_i];
              }
            }

            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &gh_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &hh_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)c_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &dc_emlrtBCI);
            }

            for (jac = 0; jac < b_loop_ub; jac++) {
              f_tmp_data[jac] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * jac) - 1];
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &eh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &fh_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            L_sc = rt_powd_snf(o_gamma_lr, o_peak - h);
            for (jac = 0; jac < b_loop_ub; jac++) {
              g_tmp_data[jac] = (1.0 - L_sc) * f_tmp_data[jac];
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &o_emlrtECI);
            }

            for (jac = 0; jac < loop_ub; jac++) {
              b0_m_data[jac] = g_tmp_data[jac];
            }
          }

          if ((h >= o_peak) && (h > 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &ah_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &bh_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &ch_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &dh_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            L_sc = 8.0 / ((o_base + h) - o_peak);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (c_i > loop_ub) {
              rtDynamicBoundsError(c_i, 1, loop_ub, &ec_emlrtBCI);
            }

            L_sc = sige2_data[c_i - 1] * (L_sc * L_sc);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              Bayes_irfs_data[b_i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = c_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &p_emlrtECI);
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i] =
                  Bayes_irfs_data[jac + b_loop_ub * b_i];
              }
            }

            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &xg_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &yg_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)c_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &fc_emlrtBCI);
            }

            for (jac = 0; jac < b_loop_ub; jac++) {
              f_tmp_data[jac] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * jac) - 1];
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &vg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &wg_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            L_sc = rt_powd_snf(o_gamma_lr, h - o_peak);
            for (jac = 0; jac < b_loop_ub; jac++) {
              g_tmp_data[jac] = (L_sc - 1.0) * f_tmp_data[jac];
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &q_emlrtECI);
            }

            for (jac = 0; jac < loop_ub; jac++) {
              b0_m_data[jac] = g_tmp_data[jac];
            }
          }
        }

        if (h > 0.0) {
          scc_prior_fcn(h, o_scc_lags, expl_temp.mean_decay,
                        expl_temp.scc_offset, betag1j, betag);
          instrumented_variables_data = betag->data;
          betag1j_data = betag1j->data;
          loop_ub = betag1j->size[0];
          for (jac = 0; jac < loop_ub; jac++) {
            if (jac + 1 > loop_ub) {
              rtDynamicBoundsError(jac + 1, 1, loop_ub, &gc_emlrtBCI);
            }

            b_loop_ub = (int)(((unsigned int)b_b + (unsigned int)jac) + 1U);
            if ((b_loop_ub < 1) || (b_loop_ub > input_sizes_idx_1)) {
              rtDynamicBoundsError(b_loop_ub, 1, input_sizes_idx_1, &hc_emlrtBCI);
            }

            b0_m_data[b_loop_ub - 1] = betag1j_data[jac];
            if (jac + 1 > betag->size[0]) {
              rtDynamicBoundsError(jac + 1, 1, betag->size[0], &ic_emlrtBCI);
            }

            if (b_loop_ub > Bayes_irfs_upper->size[0]) {
              rtDynamicBoundsError(b_loop_ub, 1, Bayes_irfs_upper->size[0],
                                   &jc_emlrtBCI);
            }

            if (b_loop_ub > Bayes_irfs_upper->size[1]) {
              rtDynamicBoundsError(b_loop_ub, 1, Bayes_irfs_upper->size[1],
                                   &kc_emlrtBCI);
            }

            Bayes_irfs_upper_data[(b_loop_ub + Bayes_irfs_upper->size[0] *
              (b_loop_ub - 1)) - 1] = instrumented_variables_data[jac] *
              instrumented_variables_data[jac];
          }
        }

        if ((expl_temp.impact_prior == 1.0) && (h == 0.0)) {
          if ((c_i == 1) && (expl_temp.proxy_first == 1.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &ng_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &og_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &pg_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &r_emlrtECI);
            }

            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac] = opts->norm_sign.data[jac];
            }

            if (l < 1.0) {
              b_loop_ub = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &jg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &kg_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &lg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &mg_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (loop_ub < 1) {
              rtDynamicBoundsError(1, 1, loop_ub, &lc_emlrtBCI);
            }

            L_sc = sige2_data[0] * 0.25;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              Bayes_irfs_data[b_i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = c_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &s_emlrtECI);
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i] =
                  Bayes_irfs_data[jac + b_loop_ub * b_i];
              }
            }
          } else {
            if (l < 1.0) {
              b_loop_ub = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_upper->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[0],
                                     &rg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[0],
                                     &sg_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_upper->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1],
                                     &tg_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_upper->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_upper->size[1],
                                     &ug_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (c_i > loop_ub) {
              rtDynamicBoundsError(c_i, 1, loop_ub, &qg_emlrtBCI);
            }

            L_sc = sige2_data[c_i - 1] * 225.0;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              Bayes_irfs_data[b_i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = c_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &rb_emlrtECI);
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i] =
                  Bayes_irfs_data[jac + b_loop_ub * b_i];
              }
            }
          }
        }

        if (o_iv == 1.0) {
          b_loop_ub = z->size[1];
          loop_ub = b0s1_m->size[0];
          b0s1_m->size[0] = z->size[1];
          emxEnsureCapacity_real_T(b0s1_m, loop_ub);
          b0s1_m_data = b0s1_m->data;
          for (jac = 0; jac < b_loop_ub; jac++) {
            b0s1_m_data[jac] = 0.0;
          }

          eye(z->size[1], b0s1_v);
          b0s1_v_data = b0s1_v->data;
          loop_ub = b0s1_v->size[0] * b0s1_v->size[1];
          for (jac = 0; jac < loop_ub; jac++) {
            b0s1_v_data[jac] *= 1.0E+10;
          }

          if (expl_temp.prior_iv == 1.0) {
            if (k < 1) {
              loop_ub = 0;
            } else {
              if (z->size[1] < 1) {
                rtDynamicBoundsError(1, 1, z->size[1], &hg_emlrtBCI);
              }

              if (k > z->size[1]) {
                rtDynamicBoundsError(k, 1, z->size[1], &ig_emlrtBCI);
              }

              loop_ub = k;
            }

            if (loop_ub != norm_sign_z->size[0]) {
              rtSizeEq1DError(loop_ub, norm_sign_z->size[0], &t_emlrtECI);
            }

            for (jac = 0; jac < loop_ub; jac++) {
              b0s1_m_data[jac] = norm_sign_z_data[jac];
            }

            /* norm_sign_z (length k, one entry per instrument column), not norm_sign (length l, one per side) -- see norm_sign_z's definition above */
            if (k < 1) {
              b_loop_ub = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (b0s1_v->size[0] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[0], &dg_emlrtBCI);
              }

              if (k > b0s1_v->size[0]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[0], &eg_emlrtBCI);
              }

              b_loop_ub = k;
              if (b0s1_v->size[1] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[1], &fg_emlrtBCI);
              }

              if (k > b0s1_v->size[1]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[1], &gg_emlrtBCI);
              }

              input_sizes_idx_1 = k;
            }

            eye(k, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              Bayes_irfs_data[b_i] *= 0.25;
            }

            result[0] = b_loop_ub;
            result[1] = input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &u_emlrtECI);
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (jac = 0; jac < b_loop_ub; jac++) {
                b0s1_v_data[jac + b0s1_v->size[0] * b_i] = Bayes_irfs_data[jac +
                  b_loop_ub * b_i];
              }
            }
          }
        }

        loop_ub = sige2->size[0] * sige2->size[1];
        if (c_i > loop_ub) {
          rtDynamicBoundsError(c_i, 1, loop_ub, &mc_emlrtBCI);
        }

        d0 = 52.0 * sige2_data[c_i - 1];
        if (loop_ub < 1) {
          rtDynamicBoundsError(1, 1, loop_ub, &nc_emlrtBCI);
        }

        j = 52.0 * sige2_data[0];
        if (g == 1.0) {
          L_sc = (((double)c_i - 1.0) * (o_h_max + 1.0) + h) + 1.0;
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &fc_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > prmtr_point_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, prmtr_point_store->size[0],
                                 &oc_emlrtBCI);
          }

          loop_ub = betagl->size[0];
          betagl->size[0] = d_loop_ub;
          emxEnsureCapacity_real_T(betagl, loop_ub);
          b0_m_data = betagl->data;
          for (jac = 0; jac < d_loop_ub; jac++) {
            b0_m_data[jac] = prmtr_point_store_data[((int)L_sc +
              prmtr_point_store->size[0] * jac) - 1];
          }

          if (o_iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_point_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_point_store->size[0],
                                     &pf_emlrtBCI);
              }

              if ((int)l > prmtr1_point_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_point_store->size[0],
                                     &qf_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            input_sizes_idx_1 = prmtr1_point_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_point_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                betagl1_data[jac + betagl1->size[0] * b_i] =
                  prmtr1_point_store_data[b_i + prmtr1_point_store->size[0] *
                  jac];
              }
            }

            loop_ub = betagl->size[0];
            betagl->size[0] += (int)l;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            loop_ub = (int)l;
            for (jac = 0; jac < loop_ub; jac++) {
              b0_m_data[d_loop_ub + jac] = 0.0;
            }
          }

          if (h > 0.0) {
            L_sc = fmin(h, o_scc_lags);
            input_sizes_idx_1 = betagl->size[0];
            loop_ub = (int)floor(L_sc);
            if (L_sc != loop_ub) {
              rtIntegerError(L_sc, &gc_emlrtDCI);
            }

            b_loop_ub = betagl->size[0];
            b_input_sizes_idx_1 = (int)L_sc;
            betagl->size[0] += b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            if (b_input_sizes_idx_1 != loop_ub) {
              rtIntegerError(L_sc, &hc_emlrtDCI);
            }

            for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
              b0_m_data[input_sizes_idx_1 + jac] = 0.0;
            }
          }

          if ((o_leads == 1.0) && (h > 0.0)) {
            input_sizes_idx_1 = betagl->size[0];
            L_sc = (double)k * fmin(h, o_p);
            if (!(L_sc >= 0.0)) {
              rtNonNegativeError(L_sc, &ic_emlrtDCI);
            }

            loop_ub = (int)floor(L_sc);
            if (L_sc != loop_ub) {
              rtIntegerError(L_sc, &jc_emlrtDCI);
            }

            b_loop_ub = betagl->size[0];
            b_input_sizes_idx_1 = (int)L_sc;
            betagl->size[0] += b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            if (b_input_sizes_idx_1 != loop_ub) {
              rtIntegerError(L_sc, &kc_emlrtDCI);
            }

            for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
              b0_m_data[input_sizes_idx_1 + jac] = 0.0;
            }
          }
        } else {
          if (o_iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_lag_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0],
                                     &xf_emlrtBCI);
              }

              if ((int)l > prmtr1_lag_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                     &yf_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            input_sizes_idx_1 = prmtr1_lag_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_lag_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                betagl1_data[jac + betagl1->size[0] * b_i] =
                  prmtr1_lag_store_data[b_i + prmtr1_lag_store->size[0] * jac];
              }
            }

            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &vf_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &wf_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            input_sizes_idx_1 = (int)((double)N * h + (double)c_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, i2, &rf_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac] = prmtr_lag_store_data[(input_sizes_idx_1 +
                prmtr_lag_store->size[0] * jac) - 1];
            }
          } else {
            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &bg_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &cg_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            input_sizes_idx_1 = (int)((double)N * h + (double)c_i);
            if ((input_sizes_idx_1 < 1) || (input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(input_sizes_idx_1, 1, i2, &ag_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac] = prmtr_lag_store_data[(input_sizes_idx_1 +
                prmtr_lag_store->size[0] * jac) - 1];
            }
          }

          if ((o_leads == 1.0) && (h > 0.0)) {
            L_sc = (double)k * fmin(o_p, h);
            if (L_sc < 1.0) {
              b_loop_ub = 0;
            } else {
              if (leads_lag_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, leads_lag_store->size[1],
                                     &tf_emlrtBCI);
              }

              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &wc_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
                rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                     &uf_emlrtBCI);
              }

              b_loop_ub = (int)L_sc;
            }

            input_sizes_idx_1 = betagl->size[0];
            loop_ub = betagl->size[0];
            betagl->size[0] += b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            L_sc = (double)N * h * (double)k + (double)c_i;
            if (L_sc != (int)L_sc) {
              rtIntegerError(L_sc, &vc_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                   &sf_emlrtBCI);
            }

            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[input_sizes_idx_1 + jac] = leads_lag_store_data[((int)
                L_sc + leads_lag_store->size[0] * jac) - 1];
            }
          }
        }

        /* sign restriction for this equation (see opts.sign_restrictions): [] keeps GEN_BETA's legacy hard-coded NZ restrictions; first-stage (IV) draws are never sign-restricted */
        if (expl_temp.sign_restrictions.size[0] == 0) {
          sr_i_size[0] = 0;
          sr_i_size[1] = 0;
          input_sizes[0] = 0;
          input_sizes[1] = 0;
        } else {
          sr_i_size[0] = 1;
          sr_i_size[1] = 1;
          if (c_i > expl_temp.sign_restrictions.size[0]) {
            rtDynamicBoundsError(c_i, 1, expl_temp.sign_restrictions.size[0],
                                 &of_emlrtBCI);
          }

          p = expl_temp.sign_restrictions.data[c_i - 1];
          input_sizes[0] = 1;
          input_sizes[1] = 1;
          sr_first_data = 0.0;
        }

        /* =================START SAMPLING================ */
        if (o_iv == 1.0) {
          if ((c_i == 1) && (h == 0.0)) {
            v->size[0] = 0;
            v->size[1] = 0;
            if (l == 1.0) {
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &pc_emlrtBCI);
              }

              b_loop_ub = x->size[0];
              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (jac = 0; jac < b_loop_ub; jac++) {
                posterior_moments_data[jac] = x_data[jac];
              }

              L_sc = GEN_SIG(posterior_moments, z, betagl1, j, o_prior_only);
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &qc_emlrtBCI);
              }

              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (jac = 0; jac < b_loop_ub; jac++) {
                posterior_moments_data[jac] = x_data[jac];
              }

              GEN_BETA(posterior_moments, z, L_sc, b0s1_m, b0s1_v, 1.0, 0.0, 1.0,
                       opts->norm_sign.data, opts->norm_sign.size[0], o_sign_lag,
                       o_prior_only, &sr_first_data, input_sizes, betag1j);
              betag1j_data = betag1j->data;
              b_loop_ub = betag1j->size[0];
              loop_ub = betag1->size[0] * betag1->size[1];
              betag1->size[0] = betag1j->size[0];
              betag1->size[1] = 1;
              emxEnsureCapacity_real_T(betag1, loop_ub);
              betag1_data = betag1->data;
              for (jac = 0; jac < b_loop_ub; jac++) {
                betag1_data[jac] = betag1j_data[jac];
              }

              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &rc_emlrtBCI);
              }

              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = betag1j->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (jac = 0; jac < b_loop_ub; jac++) {
                posterior_moments_data[jac] = betag1j_data[jac];
              }

              b_dynamic_size_checks(z, posterior_moments, z->size[1],
                                    betag1j->size[0]);
              if ((x->size[0] != z->size[0]) && ((x->size[0] != 1) && (z->size[0]
                    != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], z->size[0], &v_emlrtECI);
              }
            } else {
              j_loop_ub = z->size[1];
              loop_ub = betag1->size[0] * betag1->size[1];
              betag1->size[0] = z->size[1];
              d_input_sizes_idx_1 = (int)l;
              betag1->size[1] = (int)l;
              emxEnsureCapacity_real_T(betag1, loop_ub);
              betag1_data = betag1->data;
              loop_ub = z->size[1] * (int)l;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                betag1_data[b_i] = 0.0;
              }

              /* sized by size(z,2) (the instrument/regressor count each side's first-stage regression draws from), not size(x,2) (the number of instrumented variables) */
              if ((int)l - 1 >= 0) {
                if (k + 1 > betagl1->size[0]) {
                  i6 = 0;
                  i9 = 0;
                } else {
                  if (k + 1 > betagl1->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, betagl1->size[0],
                                         &nf_emlrtBCI);
                  }

                  i6 = k;
                  i9 = betagl1->size[0];
                }

                b_betagl1 = betagl1->size[0];
                if (k + 1 > b0s1_m->size[0]) {
                  i10 = 0;
                  i11 = 0;
                } else {
                  if (k + 1 > b0s1_m->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_m->size[0], &mf_emlrtBCI);
                  }

                  i10 = k;
                  i11 = b0s1_m->size[0];
                }

                b_b0s1_m = b0s1_m->size[0];
                l_loop_ub = i11 - i10;
                if (k + 1 > b0s1_v->size[0]) {
                  i8 = 0;
                  i7 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[0], &lf_emlrtBCI);
                  }

                  i8 = k;
                  i7 = b0s1_v->size[0];
                }

                if (k + 1 > b0s1_v->size[1]) {
                  i12 = 0;
                  i13 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[1]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[1], &kf_emlrtBCI);
                  }

                  i12 = k;
                  i13 = b0s1_v->size[1];
                }

                b_b0s1_v = b0s1_v->size[0];
                c_b0s1_v = b0s1_v->size[1];
                m_loop_ub = i13 - i12;
                if (k + 1 > z->size[1]) {
                  i14 = 0;
                  i15 = 0;
                } else {
                  if (k + 1 > z->size[1]) {
                    rtDynamicBoundsError(k + 1, 1, z->size[1], &jf_emlrtBCI);
                  }

                  i14 = k;
                  i15 = z->size[1];
                }

                b_z = z->size[1];
                n_loop_ub = i15 - i14;
                o_loop_ub = i9 - i6;
                i16 = z->size[0];
                i17 = z->size[1];
              }

              if (d_input_sizes_idx_1 - 1 >= 0) {
                k_loop_ub = i7 - i8;
              }

              for (m = 0; m < d_input_sizes_idx_1; m++) {
                L_sc = (((double)m + 1.0) - 1.0) * group_size + 1.0;
                row = ((double)m + 1.0) * group_size;
                if (rtIsNaN(L_sc) || rtIsNaN(row)) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  grp->size[1] = 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  grp_data[0] = rtNaN;
                } else if (row < L_sc) {
                  grp->size[0] = 1;
                  grp->size[1] = 0;
                } else if ((rtIsInf(L_sc) || rtIsInf(row)) && (L_sc == row)) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  grp->size[1] = 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  grp_data[0] = rtNaN;
                } else if (floor(L_sc) == L_sc) {
                  loop_ub = grp->size[0] * grp->size[1];
                  grp->size[0] = 1;
                  b_loop_ub = (int)(row - L_sc);
                  grp->size[1] = b_loop_ub + 1;
                  emxEnsureCapacity_real_T(grp, loop_ub);
                  grp_data = grp->data;
                  for (b_i = 0; b_i <= b_loop_ub; b_i++) {
                    grp_data[b_i] = L_sc + (double)b_i;
                  }
                } else {
                  eml_float_colon(L_sc, row, grp);
                  grp_data = grp->data;
                }

                /* side j's own group of instrument columns (rows of betagl1/b0s1_m/b0s1_v, columns of z) -- group_size==1 reduces this exactly to the original single-column-j design */
                i_loop_ub = grp->size[1];
                loop_ub = betagl1j_tmp->size[0];
                betagl1j_tmp->size[0] = grp->size[1];
                emxEnsureCapacity_real_T(betagl1j_tmp, loop_ub);
                betagl1j_tmp_data = betagl1j_tmp->data;
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  betagl1j_tmp_data[b_i] = grp_data[b_i];
                }

                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  if (betagl1j_tmp_data[b_i] != (int)floor(betagl1j_tmp_data[b_i]))
                  {
                    rtIntegerError(betagl1j_tmp_data[b_i], &sc_emlrtDCI);
                  }

                  loop_ub = (int)betagl1j_tmp_data[b_i];
                  if ((loop_ub < 1) || (loop_ub > b_betagl1)) {
                    rtDynamicBoundsError(loop_ub, 1, b_betagl1, &ne_emlrtBCI);
                  }
                }

                if (m + 1 > betagl1->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, betagl1->size[1], &oe_emlrtBCI);
                }

                /* k+1 (not l+1): z's shared/control block starts after all k instrument columns, which only coincided with l+1 when k==l */
                indexShapeCheck(b0s1_m->size[0], grp->size);
                result[1] = i11 - i10;
                indexShapeCheck(b0s1_m->size[0], result);
                loop_ub = b0s1_mj->size[0];
                b0s1_mj->size[0] = (grp->size[1] + i11) - i10;
                emxEnsureCapacity_real_T(b0s1_mj, loop_ub);
                b0_m_data = b0s1_mj->data;
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  loop_ub = (int)grp_data[b_i];
                  if ((loop_ub < 1) || (loop_ub > b_b0s1_m)) {
                    rtDynamicBoundsError(loop_ub, 1, b_b0s1_m, &pe_emlrtBCI);
                  }

                  b0_m_data[b_i] = b0s1_m_data[loop_ub - 1];
                }

                for (b_i = 0; b_i < l_loop_ub; b_i++) {
                  b0_m_data[b_i + grp->size[1]] = b0s1_m_data[i10 + b_i];
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = grp->size[1];
                b_prmtr_lag_store->size[1] = grp->size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  for (jac = 0; jac < i_loop_ub; jac++) {
                    loop_ub = (int)betagl1j_tmp_data[jac];
                    if ((loop_ub < 1) || (loop_ub > b_b0s1_v)) {
                      rtDynamicBoundsError(loop_ub, 1, b_b0s1_v, &qe_emlrtBCI);
                    }

                    b_loop_ub = (int)betagl1j_tmp_data[b_i];
                    if ((b_loop_ub < 1) || (b_loop_ub > c_b0s1_v)) {
                      rtDynamicBoundsError(b_loop_ub, 1, c_b0s1_v, &re_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                      b_i] = b0s1_v_data[(loop_ub + b0s1_v->size[0] * (b_loop_ub
                      - 1)) - 1];
                  }
                }

                diag(b_prmtr_lag_store, posterior_moments);
                posterior_moments_data = posterior_moments->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = k_loop_ub;
                b_prmtr_lag_store->size[1] = i13 - i12;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (b_i = 0; b_i < m_loop_ub; b_i++) {
                  for (jac = 0; jac < k_loop_ub; jac++) {
                    b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                      b_i] = b0s1_v_data[(i8 + jac) + b0s1_v->size[0] * (i12 +
                      b_i)];
                  }
                }

                diag(b_prmtr_lag_store, betag);
                instrumented_variables_data = betag->data;
                e_input_sizes_idx_1 = posterior_moments->size[0] + betag->size[0];
                loop_ub = betag1j->size[0];
                betag1j->size[0] = e_input_sizes_idx_1;
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                loop_ub = posterior_moments->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  betag1j_data[b_i] = posterior_moments_data[b_i];
                }

                loop_ub = betag->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  betag1j_data[b_i + posterior_moments->size[0]] =
                    instrumented_variables_data[b_i];
                }

                eye(b0s1_mj->size[0], Bayes_irfs);
                Bayes_irfs_data = Bayes_irfs->data;
                if ((e_input_sizes_idx_1 != Bayes_irfs->size[0]) &&
                    ((e_input_sizes_idx_1 != 1) && (Bayes_irfs->size[0] != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                    Bayes_irfs->size[0], &nb_emlrtECI);
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &se_emlrtBCI);
                }

                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  loop_ub = (int)betagl1j_tmp_data[b_i];
                  if ((loop_ub < 1) || (loop_ub > b_z)) {
                    rtDynamicBoundsError(loop_ub, 1, b_z, &te_emlrtBCI);
                  }
                }

                b = ((z->size[0] != 0) && (betagl1j_tmp->size[0] != 0));
                if (b) {
                  c_input_sizes_idx_1 = z->size[0];
                } else if ((z->size[0] != 0) && (i15 - i14 != 0)) {
                  c_input_sizes_idx_1 = z->size[0];
                } else {
                  c_input_sizes_idx_1 = z->size[0];
                }

                if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (betagl1j_tmp->size[0] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (i15 - i14 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  input_sizes_idx_1 = betagl1j_tmp->size[0];
                } else {
                  input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((z->size[0] != 0) && (i15 - i14 !=
                      0))) {
                  sizes_idx_1 = i15 - i14;
                } else {
                  sizes_idx_1 = 0;
                }

                b_loop_ub = z->size[0];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = z->size[0];
                b_prmtr_lag_store->size[1] = grp->size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (jac = 0; jac < i_loop_ub; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                      jac] = z_data[b_i + z->size[0] * ((int)
                      betagl1j_tmp_data[jac] - 1)];
                  }
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = z->size[0];
                b_endogenous_variables->size[1] = i15 - i14;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                b0_m_data = b_endogenous_variables->data;
                for (jac = 0; jac < n_loop_ub; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b0_m_data[b_i + b_endogenous_variables->size[0] * jac] =
                      z_data[b_i + z->size[0] * (i14 + jac)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
                b_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      jac] = b_prmtr_lag_store_data[b_i + c_input_sizes_idx_1 *
                      jac];
                  }
                }

                for (jac = 0; jac < sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      (jac + input_sizes_idx_1)] = b0_m_data[b_i +
                      c_input_sizes_idx_1 * jac];
                  }
                }

                /* this side's own instrument group plus the shared/control columns -- excludes the OTHER sides' instrument groups, same exclusion-restriction logic as the original single-column design */
                sizes_idx_1 = x->size[0];
                loop_ub = r->size[0];
                r->size[0] = x->size[0];
                emxEnsureCapacity_boolean_T(r, loop_ub);
                b_shock_series_data = r->data;
                for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                  b_shock_series_data[b_i] = (x_data[b_i + x->size[0] * m] !=
                    0.0);
                }

                b_loop_ub = 0;
                for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                  if (b_shock_series_data[b_i]) {
                    b_loop_ub++;
                  }
                }

                loop_ub = r4->size[0];
                r4->size[0] = b_loop_ub;
                emxEnsureCapacity_int32_T(r4, loop_ub);
                r5 = r4->data;
                loop_ub = 0;
                for (jac = 0; jac < sizes_idx_1; jac++) {
                  if (b_shock_series_data[jac]) {
                    r5[loop_ub] = jac;
                    loop_ub++;
                  }
                }

                b_loop_ub = r4->size[0];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = r4->size[0];
                b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    if (r5[b_i] > Bayes_irfs_median->size[0] - 1) {
                      rtDynamicBoundsError(r5[b_i], 0, Bayes_irfs_median->size[0]
                                           - 1, &ue_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                      jac] = Bayes_irfs_median_data[r5[b_i] +
                      Bayes_irfs_median->size[0] * jac];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = r4->size[0];
                Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (jac = 0; jac < loop_ub; jac++) {
                  Bayes_irfs_median_data[jac] = b_prmtr_lag_store_data[jac];
                }

                loop_ub = betag->size[0];
                betag->size[0] = r4->size[0];
                emxEnsureCapacity_real_T(betag, loop_ub);
                instrumented_variables_data = betag->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  if (r5[b_i] > x->size[0] - 1) {
                    rtDynamicBoundsError(r5[b_i], 0, x->size[0] - 1,
                                         &ve_emlrtBCI);
                  }

                  instrumented_variables_data[b_i] = x_data[r5[b_i] + x->size[0]
                    * m];
                }

                loop_ub = posterior_moments->size[0];
                posterior_moments->size[0] = (betagl1j_tmp->size[0] + i9) - i6;
                emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                posterior_moments_data = posterior_moments->data;
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  posterior_moments_data[b_i] = betagl1_data[((int)
                    betagl1j_tmp_data[b_i] + betagl1->size[0] * m) - 1];
                }

                for (b_i = 0; b_i < o_loop_ub; b_i++) {
                  posterior_moments_data[b_i + betagl1j_tmp->size[0]] =
                    betagl1_data[(i6 + b_i) + betagl1->size[0] * m];
                }

                L_sc = b_GEN_SIG(betag, Bayes_irfs_median, posterior_moments, j,
                                 o_prior_only);
                if (betag1j->size[0] == Bayes_irfs->size[0]) {
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = e_input_sizes_idx_1;
                  b_loop_ub = Bayes_irfs->size[1];
                  b_prmtr_lag_store->size[1] = Bayes_irfs->size[1];
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  for (jac = 0; jac < b_loop_ub; jac++) {
                    for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                      b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                        jac] = betag1j_data[b_i] * Bayes_irfs_data[b_i +
                        Bayes_irfs->size[0] * jac];
                    }
                  }

                  GEN_BETA(betag, Bayes_irfs_median, L_sc, b0s1_mj,
                           b_prmtr_lag_store, 1.0, 0.0, l, opts->norm_sign.data,
                           opts->norm_sign.size[0], o_sign_lag, o_prior_only,
                           &sr_first_data, input_sizes, betag1j);
                  betag1j_data = betag1j->data;
                } else {
                  binary_expand_op_15(betag1j, betag, Bayes_irfs_median, L_sc,
                                      b0s1_mj, Bayes_irfs, l, opts, o_sign_lag,
                                      o_prior_only, &sr_first_data, input_sizes);
                  betag1j_data = betag1j->data;
                }

                if (group_size < 1.0) {
                  b_loop_ub = 0;
                } else {
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(1, 1, betag1j->size[0], &hf_emlrtBCI);
                  }

                  if (group_size != (int)floor(group_size)) {
                    rtIntegerError(group_size, &uc_emlrtDCI);
                  }

                  if (((int)group_size < 1) || ((int)group_size > betag1j->size
                       [0])) {
                    rtDynamicBoundsError((int)group_size, 1, betag1j->size[0],
                                         &if_emlrtBCI);
                  }

                  b_loop_ub = (int)group_size;
                }

                result[1] = b_loop_ub;
                indexShapeCheck(betag1j->size[0], result);
                loop_ub = r2->size[0];
                r2->size[0] = grp->size[1];
                emxEnsureCapacity_int32_T(r2, loop_ub);
                r5 = r2->data;
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  loop_ub = (int)betagl1j_tmp_data[b_i];
                  if ((loop_ub < 1) || (loop_ub > j_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, j_loop_ub, &we_emlrtBCI);
                  }

                  r5[b_i] = loop_ub - 1;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &xe_emlrtBCI);
                }

                rtSubAssignSizeCheck(&grp->size[1], 1, &b_loop_ub, 1,
                                     &ob_emlrtECI);
                for (b_i = 0; b_i < i_loop_ub; b_i++) {
                  betag1_data[r5[b_i] + betag1->size[0] * m] = betag1j_data[b_i];
                }

                if (group_size + 1.0 > betag1j->size[0]) {
                  b_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (group_size + 1.0 != (int)floor(group_size + 1.0)) {
                    rtIntegerError(group_size + 1.0, &tc_emlrtDCI);
                  }

                  if (((int)(group_size + 1.0) < 1) || ((int)(group_size + 1.0) >
                       betag1j->size[0])) {
                    rtDynamicBoundsError((int)(group_size + 1.0), 1,
                                         betag1j->size[0], &ff_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)(group_size + 1.0) - 1;
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(betag1j->size[0], 1, betag1j->size[0],
                                         &gf_emlrtBCI);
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
                  if (k + 1 > j_loop_ub) {
                    rtDynamicBoundsError(k + 1, 1, j_loop_ub, &ef_emlrtBCI);
                  }

                  input_sizes_idx_1 = k + 1;
                  loop_ub = j_loop_ub;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &ye_emlrtBCI);
                }

                c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                loop_ub = c_input_sizes_idx_1 + 1;
                rtSubAssignSizeCheck(&loop_ub, 1, &b_loop_ub, 1, &pb_emlrtECI);
                for (b_i = 0; b_i <= c_input_sizes_idx_1; b_i++) {
                  betag1_data[((input_sizes_idx_1 + b_i) + betag1->size[0] * m)
                    - 1] = betag1j_data[b_input_sizes_idx_1 + b_i];
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &af_emlrtBCI);
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &bf_emlrtBCI);
                }

                loop_ub = posterior_moments->size[0];
                posterior_moments->size[0] = j_loop_ub;
                emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                posterior_moments_data = posterior_moments->data;
                for (b_i = 0; b_i < j_loop_ub; b_i++) {
                  posterior_moments_data[b_i] = betag1_data[b_i + betag1->size[0]
                    * m];
                }

                b_dynamic_size_checks(z, posterior_moments, z->size[1],
                                      betag1->size[0]);
                loop_ub = betag1j->size[0];
                betag1j->size[0] = z->size[0];
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                for (b_i = 0; b_i < i16; b_i++) {
                  betag1j_data[b_i] = 0.0;
                }

                for (b_i = 0; b_i < i17; b_i++) {
                  L_sc = betag1_data[b_i + betag1->size[0] * m];
                  for (jac = 0; jac < i16; jac++) {
                    betag1j_data[jac] += z_data[jac + z->size[0] * b_i] * L_sc;
                  }
                }

                if ((x->size[0] != z->size[0]) && ((x->size[0] != 1) && (z->
                      size[0] != 1))) {
                  emlrtDimSizeImpxCheckR2021b(x->size[0], z->size[0],
                    &qb_emlrtECI);
                }

                if (x->size[0] == betag1j->size[0]) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = x->size[0];
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                    betag1j_data[b_i] = x_data[b_i + x->size[0] * m] -
                      betag1j_data[b_i];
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
                for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                      jac] = v_data[b_i + b_loop_ub * jac];
                  }
                }

                for (jac = 0; jac < input_sizes_idx_1; jac++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                      c_input_sizes_idx_1] = betag1j_data[b_i];
                  }
                }

                b_loop_ub = b_prmtr_lag_store->size[0];
                loop_ub = v->size[0] * v->size[1];
                v->size[0] = b_prmtr_lag_store->size[0];
                v->size[1] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(v, loop_ub);
                v_data = v->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  v_data[b_i] = b_prmtr_lag_store_data[b_i];
                }

                if (m > 0) {
                  if (b_input_sizes_idx_1 < 1) {
                    rtDynamicBoundsError(1, 1, b_input_sizes_idx_1, &cf_emlrtBCI);
                  }

                  if (b_input_sizes_idx_1 < 2) {
                    rtDynamicBoundsError(2, 1, 1, &df_emlrtBCI);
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
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    Bayes_irfs_data[b_i] = v_data[b_i];
                    b_prmtr_lag_store_data[b_i] = v_data[b_i];
                  }

                  dynamic_size_checks(b_prmtr_lag_store, Bayes_irfs, v->size[0],
                                      v->size[0]);
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = 1;
                  b_prmtr_lag_store->size[1] = 1;
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  L_sc = 0.0;
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    L_sc += v_data[b_i] * Bayes_irfs_data[b_i];
                  }

                  b_prmtr_lag_store_data[0] = L_sc;
                  loop_ub = b_endogenous_variables->size[0] *
                    b_endogenous_variables->size[1];
                  b_endogenous_variables->size[0] = 1;
                  b_endogenous_variables->size[1] = b_loop_ub;
                  emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                  b0_m_data = b_endogenous_variables->data;
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b0_m_data[b_endogenous_variables->size[0] * b_i] =
                      v_data[b_i];
                  }

                  mldivide(b_prmtr_lag_store, b_endogenous_variables, Bayes_irfs);
                  Bayes_irfs_data = Bayes_irfs->data;
                  loop_ub = posterior_moments->size[0];
                  posterior_moments->size[0] = b_loop_ub;
                  emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                  posterior_moments_data = posterior_moments->data;
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    posterior_moments_data[b_i] = v_data[b_i + v->size[0]];
                  }

                  b_dynamic_size_checks(Bayes_irfs, posterior_moments,
                                        Bayes_irfs->size[1], v->size[0]);
                  b_loop_ub = Bayes_irfs->size[0];
                  c_input_sizes_idx_1 = Bayes_irfs->size[1];
                  loop_ub = posterior_moments->size[0];
                  posterior_moments->size[0] = Bayes_irfs->size[0];
                  emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                  posterior_moments_data = posterior_moments->data;
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    posterior_moments_data[b_i] = 0.0;
                  }

                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    L_sc = v_data[b_i + v->size[0]];
                    for (jac = 0; jac < b_loop_ub; jac++) {
                      posterior_moments_data[jac] += Bayes_irfs_data[jac +
                        Bayes_irfs->size[0] * b_i] * L_sc;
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
              rtDynamicBoundsError(1, 1, x->size[1], &sc_emlrtBCI);
            }

            if (betag1->size[1] < 1) {
              rtDynamicBoundsError(1, 1, betag1->size[1], &tc_emlrtBCI);
            }

            b_loop_ub = betag1->size[0];
            loop_ub = posterior_moments->size[0];
            posterior_moments->size[0] = betag1->size[0];
            emxEnsureCapacity_real_T(posterior_moments, loop_ub);
            posterior_moments_data = posterior_moments->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              posterior_moments_data[jac] = betag1_data[jac];
            }

            b_dynamic_size_checks(z11, posterior_moments, z11->size[1],
                                  betag1->size[0]);
            b_loop_ub = z11->size[0];
            input_sizes_idx_1 = z11->size[1];
            loop_ub = betag1j->size[0];
            betag1j->size[0] = z11->size[0];
            emxEnsureCapacity_real_T(betag1j, loop_ub);
            betag1j_data = betag1j->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              betag1j_data[jac] = 0.0;
            }

            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              L_sc = betag1_data[b_i];
              for (jac = 0; jac < b_loop_ub; jac++) {
                betag1j_data[jac] += z11_data[jac + z11->size[0] * b_i] * L_sc;
              }
            }

            b_loop_ub = x->size[0];
            if ((x->size[0] != z11->size[0]) && ((x->size[0] != 1) && (z11->
                  size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(x->size[0], z11->size[0], &w_emlrtECI);
            }

            if (x->size[0] == betag1j->size[0]) {
              loop_ub = betag1j->size[0];
              betag1j->size[0] = x->size[0];
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (jac = 0; jac < b_loop_ub; jac++) {
                betag1j_data[jac] = x_data[jac] - betag1j_data[jac];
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
            for (jac = 0; jac < b_loop_ub; jac++) {
              v_data[jac] = betag1j_data[jac];
            }
          } else {
            sizes_idx_1 = (int)l;
            for (m = 0; m < sizes_idx_1; m++) {
              if (m + 1 > x->size[1]) {
                rtDynamicBoundsError(m + 1, 1, x->size[1], &je_emlrtBCI);
              }

              if (m + 1 > betag1->size[1]) {
                rtDynamicBoundsError(m + 1, 1, betag1->size[1], &ke_emlrtBCI);
              }

              b_loop_ub = betag1->size[0];
              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = betag1->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                posterior_moments_data[b_i] = betag1_data[b_i + betag1->size[0] *
                  m];
              }

              b_dynamic_size_checks(z11, posterior_moments, z11->size[1],
                                    betag1->size[0]);
              b_loop_ub = z11->size[0];
              c_input_sizes_idx_1 = z11->size[1];
              loop_ub = betag1j->size[0];
              betag1j->size[0] = z11->size[0];
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                betag1j_data[b_i] = 0.0;
              }

              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                L_sc = betag1_data[b_i + betag1->size[0] * m];
                for (jac = 0; jac < b_loop_ub; jac++) {
                  betag1j_data[jac] += z11_data[jac + z11->size[0] * b_i] * L_sc;
                }
              }

              b_loop_ub = x->size[0];
              if ((x->size[0] != z11->size[0]) && ((x->size[0] != 1) &&
                   (z11->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], z11->size[0],
                  &lb_emlrtECI);
              }

              if (x->size[0] == betag1j->size[0]) {
                loop_ub = betag1j->size[0];
                betag1j->size[0] = x->size[0];
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  betag1j_data[b_i] = x_data[b_i + x->size[0] * m] -
                    betag1j_data[b_i];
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
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i]
                    = v_data[jac + b_loop_ub * b_i];
                }
              }

              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (jac = 0; jac < b_loop_ub; jac++) {
                  b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[jac];
                }
              }

              c_input_sizes_idx_1 = b_prmtr_lag_store->size[0];
              loop_ub = v->size[0] * v->size[1];
              v->size[0] = b_prmtr_lag_store->size[0];
              v->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(v, loop_ub);
              v_data = v->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (b_i = 0; b_i < loop_ub; b_i++) {
                v_data[b_i] = b_prmtr_lag_store_data[b_i];
              }

              if (m > 0) {
                if (b_input_sizes_idx_1 < 1) {
                  rtDynamicBoundsError(1, 1, b_input_sizes_idx_1, &le_emlrtBCI);
                }

                if (b_input_sizes_idx_1 < 2) {
                  rtDynamicBoundsError(2, 1, 1, &me_emlrtBCI);
                }

                loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
                Bayes_irfs->size[1] = 1;
                emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                Bayes_irfs_data = Bayes_irfs->data;
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_data[b_i] = v_data[b_i];
                }

                b_vjb_data.data = &vjb_data;
                b_vjb_data.size = &vjb_size[0];
                b_vjb_data.allocatedSize = 1;
                b_vjb_data.numDimensions = 2;
                b_vjb_data.canFreeData = false;
                dynamic_size_checks(Bayes_irfs, &b_vjb_data, 1, vjb_size[0]);
                b_loop_ub = vjb_size[1];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = vjb_size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (jac = 0; jac < b_loop_ub; jac++) {
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    b_prmtr_lag_store_data[b_i] = 0.0;
                  }

                  L_sc = vjb_data;
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    b_prmtr_lag_store_data[b_i] += Bayes_irfs_data[b_i] * L_sc;
                  }
                }

                loop_ub = r3->size[0] * r3->size[1];
                r3->size[0] = c_input_sizes_idx_1;
                r3->size[1] = vjb_size[1];
                emxEnsureCapacity_real_T(r3, loop_ub);
                b0_m_data = r3->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
                    b0_m_data[jac] = v_data[jac + v->size[0]] -
                      b_prmtr_lag_store_data[jac];
                  }
                }

                rtSubAssignSizeCheck(&c_input_sizes_idx_1, 1, &r3->size[0], 2,
                                     &mb_emlrtECI);
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  v_data[b_i + v->size[0]] = b0_m_data[b_i];
                }
              }
            }
          }

          L_sc = ((double)b_b - l) + 1.0;
          if (L_sc > b_b) {
            b_loop_ub = 0;
            b_b = 0;
          } else {
            if (((int)L_sc < 1) || ((int)L_sc > Bayes_irfs_lower->size[1])) {
              rtDynamicBoundsError((int)L_sc, 1, Bayes_irfs_lower->size[1],
                                   &he_emlrtBCI);
            }

            b_loop_ub = (int)L_sc - 1;
            if ((b_b < 1) || (b_b > Bayes_irfs_lower->size[1])) {
              rtDynamicBoundsError(b_b, 1, Bayes_irfs_lower->size[1],
                                   &ie_emlrtBCI);
            }
          }

          input_sizes_idx_1 = Bayes_irfs_lower->size[0];
          input_sizes[0] = Bayes_irfs_lower->size[0];
          loop_ub = b_b - b_loop_ub;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&input_sizes[0], 2, &v->size[0], 2, &x_emlrtECI);
          input_sizes[0] = Bayes_irfs_lower->size[0];
          for (b_i = 0; b_i < loop_ub; b_i++) {
            for (jac = 0; jac < input_sizes_idx_1; jac++) {
              Bayes_irfs_lower_data[jac + Bayes_irfs_lower->size[0] * (b_loop_ub
                + b_i)] = v_data[jac + input_sizes[0] * b_i];
            }
          }

          if ((c_i == 1) && (h == 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &ge_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(opts->norm_sign.size[0], result);
            input_sizes_idx_1 = Bayes_irfs_lower->size[1] -
              instrumented_variables->size[1];
            if (input_sizes_idx_1 < 0) {
              rtNonNegativeError(input_sizes_idx_1, &lc_emlrtDCI);
            }

            loop_ub = betag->size[0];
            betag->size[0] = b_loop_ub + input_sizes_idx_1;
            emxEnsureCapacity_real_T(betag, loop_ub);
            instrumented_variables_data = betag->data;
            for (jac = 0; jac < b_loop_ub; jac++) {
              instrumented_variables_data[jac] = opts->norm_sign.data[jac];
            }

            for (jac = 0; jac < input_sizes_idx_1; jac++) {
              instrumented_variables_data[jac + b_loop_ub] = 0.0;
            }
          } else {
            L_sc = b_GEN_SIG(y, Bayes_irfs_lower, betagl, d0, o_prior_only);
            GEN_BETA(y, Bayes_irfs_lower, L_sc, b0_m, Bayes_irfs_upper, c_i, h,
                     l, opts->norm_sign.data, opts->norm_sign.size[0],
                     o_sign_lag, o_prior_only, &p, sr_i_size, betag);
            instrumented_variables_data = betag->data;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = Bayes_irfs_lower->size[0];
          x->size[1] = Bayes_irfs_lower->size[1];
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
          for (jac = 0; jac < loop_ub; jac++) {
            x_data[jac] = Bayes_irfs_lower_data[jac];
          }
        } else {
          L_sc = b_GEN_SIG(y, x, betagl, d0, o_prior_only);
          GEN_BETA(y, x, L_sc, b0_m, Bayes_irfs_upper, c_i, h, l,
                   opts->norm_sign.data, opts->norm_sign.size[0], o_sign_lag,
                   o_prior_only, &p, sr_i_size, betag);
          instrumented_variables_data = betag->data;
        }

        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        b_loop_ub = x->size[0];
        input_sizes_idx_1 = x->size[1];
        loop_ub = posterior_moments->size[0];
        posterior_moments->size[0] = x->size[0];
        emxEnsureCapacity_real_T(posterior_moments, loop_ub);
        posterior_moments_data = posterior_moments->data;
        for (jac = 0; jac < b_loop_ub; jac++) {
          posterior_moments_data[jac] = 0.0;
        }

        for (jac = 0; jac < input_sizes_idx_1; jac++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            posterior_moments_data[b_i] += x_data[b_i + x->size[0] * jac] *
              instrumented_variables_data[jac];
          }
        }

        b_loop_ub = y->size[0];
        if ((y->size[0] != x->size[0]) && ((y->size[0] != 1) && (x->size[0] != 1)))
        {
          emlrtDimSizeImpxCheckR2021b(y->size[0], x->size[0], &y_emlrtECI);
        }

        if (y->size[0] == posterior_moments->size[0]) {
          loop_ub = betag1j->size[0];
          betag1j->size[0] = y->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          for (jac = 0; jac < b_loop_ub; jac++) {
            betag1j_data[jac] = y_data[jac] - posterior_moments_data[jac];
          }
        } else {
          b_minus(betag1j, y, posterior_moments);
          betag1j_data = betag1j->data;
        }

        row = (double)N * h;
        j = row + (double)c_i;
        if (c_i > N) {
          rtDynamicBoundsError(c_i, 1, N, &uc_emlrtBCI);
        }

        rtSubAssignSizeCheck(&b_errors_hg, 1, &betag1j->size[0], 1, &ab_emlrtECI);
        for (jac = 0; jac < b_errors_hg; jac++) {
          errors_hg_data[jac + errors_hg->size[0] * (c_i - 1)] =
            betag1j_data[jac];
        }

        serial_correlation_pair_fcn(betag1j, out->sc_orders, corr_pair);
        if ((o_iv == 1.0) && (c_i == 1) && (h == 0.0)) {
          corr_pair[0] = rtNaN;
          corr_pair[1] = rtNaN;
          corr_pair[2] = rtNaN;

          /* the first stage fixes the h = 0 fit for the instrumented variable, so its "errors" are not regression errors */
        }

        if (((int)j < 1) || ((int)j > c_loop_ub)) {
          rtDynamicBoundsError((int)j, 1, c_loop_ub, &vc_emlrtBCI);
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
            rtDynamicBoundsError(n_xnd, 1, betag->size[0], &wc_emlrtBCI);
          }

          loop_ub = (int)((double)N * (h - 1.0) + (double)c_i);
          if ((loop_ub < 1) || (loop_ub > g_loop_ub)) {
            rtDynamicBoundsError(loop_ub, 1, g_loop_ub, &xc_emlrtBCI);
          }

          thetag_data[loop_ub - 1] = instrumented_variables_data[n_xnd - 1];

          /*  coefficient on the previous-horizon (h-1) control */
        }

        L_sc = (o_p + h) + (double)b1;
        if (!(L_sc >= 0.0)) {
          rtNonNegativeError(L_sc, &mc_emlrtDCI);
        }

        b_loop_ub = (int)floor(L_sc);
        if (L_sc != b_loop_ub) {
          rtIntegerError(L_sc, &nc_emlrtDCI);
        }

        loop_ub = posterior_moments->size[0];
        input_sizes_idx_1 = (int)L_sc;
        posterior_moments->size[0] = input_sizes_idx_1 + betag1j->size[0];
        emxEnsureCapacity_real_T(posterior_moments, loop_ub);
        posterior_moments_data = posterior_moments->data;
        if (input_sizes_idx_1 != b_loop_ub) {
          rtIntegerError(L_sc, &nc_emlrtDCI);
        }

        for (jac = 0; jac < input_sizes_idx_1; jac++) {
          posterior_moments_data[jac] = 0.0;
        }

        loop_ub = betag1j->size[0];
        for (jac = 0; jac < loop_ub; jac++) {
          if (input_sizes_idx_1 != b_loop_ub) {
            rtIntegerError(L_sc, &nc_emlrtDCI);
          }

          posterior_moments_data[jac + input_sizes_idx_1] = betag1j_data[jac];
        }

        rtSubAssignSizeCheck(&h_loop_ub, 1, &posterior_moments->size[0], 1,
                             &cb_emlrtECI);
        for (jac = 0; jac < h_loop_ub; jac++) {
          errors_g_data[jac + errors_g->size[0] * ((int)j - 1)] =
            posterior_moments_data[jac];
        }

        if ((o_leads == 1.0) && (h > 0.0)) {
          L_sc = (double)k * fmin(o_p, h);
          sr_first_data = (double)betag->size[0] - L_sc;
          if (sr_first_data + 1.0 > betag->size[0]) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (sr_first_data + 1.0 != (int)floor(sr_first_data + 1.0)) {
              rtIntegerError(sr_first_data + 1.0, &rc_emlrtDCI);
            }

            if (((int)(sr_first_data + 1.0) < 1) || ((int)(sr_first_data + 1.0) >
                 betag->size[0])) {
              rtDynamicBoundsError((int)(sr_first_data + 1.0), 1, betag->size[0],
                                   &ee_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(sr_first_data + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &fe_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          loop_ub -= input_sizes_idx_1;
          result[1] = loop_ub;
          indexShapeCheck(betag->size[0], result);
          if (L_sc < 1.0) {
            b_loop_ub = 0;
          } else {
            if (leads_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, leads_lag_store->size[1], &ce_emlrtBCI);
            }

            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &qc_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                   &de_emlrtBCI);
            }

            b_loop_ub = (int)L_sc;
          }

          L_sc = row * (double)k + (double)c_i;
          if (L_sc != (int)L_sc) {
            rtIntegerError(L_sc, &oc_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                 &yc_emlrtBCI);
          }

          result[0] = 1;
          result[1] = b_loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &db_emlrtECI);
          for (jac = 0; jac < b_loop_ub; jac++) {
            leads_lag_store_data[((int)L_sc + leads_lag_store->size[0] * jac) -
              1] = instrumented_variables_data[input_sizes_idx_1 + jac];
          }

          if (sr_first_data < 1.0) {
            loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &ae_emlrtBCI);
            }

            if (sr_first_data != (int)floor(sr_first_data)) {
              rtIntegerError(sr_first_data, &pc_emlrtDCI);
            }

            if (((int)sr_first_data < 1) || ((int)sr_first_data > betag->size[0]))
            {
              rtDynamicBoundsError((int)sr_first_data, 1, betag->size[0],
                                   &be_emlrtBCI);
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
            rtDynamicBoundsError(1, 1, i1, &xd_emlrtBCI);
          }

          if (betag->size[0] > i1) {
            rtDynamicBoundsError(betag->size[0], 1, i1, &yd_emlrtBCI);
          }

          loop_ub = betag->size[0];
        }

        if (((int)j < 1) || ((int)j > i2)) {
          rtDynamicBoundsError((int)j, 1, i2, &ad_emlrtBCI);
        }

        result[0] = 1;
        result[1] = loop_ub;
        input_sizes[0] = 1;
        input_sizes[1] = betag->size[0];
        rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &eb_emlrtECI);
        for (jac = 0; jac < loop_ub; jac++) {
          prmtr_lag_store_data[((int)j + prmtr_lag_store->size[0] * jac) - 1] =
            instrumented_variables_data[jac];
        }

        if (o_iv == 1.0) {
          if (l < 1.0) {
            c_input_sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[0] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0], &vd_emlrtBCI);
            }

            if ((int)l > prmtr1_lag_store->size[0]) {
              rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                   &wd_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)l;
          }

          sizes_idx_1 = intlength(betag1->size[0], betag1->size[1]);
          if (sizes_idx_1 < 1) {
            sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[1], &td_emlrtBCI);
            }

            if (sizes_idx_1 > prmtr1_lag_store->size[1]) {
              rtDynamicBoundsError(sizes_idx_1, 1, prmtr1_lag_store->size[1],
                                   &ud_emlrtBCI);
            }
          }

          result[0] = c_input_sizes_idx_1;
          result[1] = sizes_idx_1;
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
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            for (jac = 0; jac < b_loop_ub; jac++) {
              b0_m_data[jac + b_betag1->size[0] * b_i] = betag1_data[b_i +
                betag1->size[0] * jac];
            }
          }

          for (jac = 0; jac < sizes_idx_1; jac++) {
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              prmtr1_lag_store_data[b_i + prmtr1_lag_store->size[0] * jac] =
                b0_m_data[b_i + c_input_sizes_idx_1 * jac];
            }
          }
        }

        if (o_smoothing == 1.0) {
          unsigned int u;
          unsigned int u1;
          if (k < 1) {
            b_loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &rd_emlrtBCI);
            }

            if (k > betag->size[0]) {
              rtDynamicBoundsError(k, 1, betag->size[0], &sd_emlrtBCI);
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
              rtDynamicBoundsError((int)u, 1, loop_ub, &pd_emlrtBCI);
            }

            input_sizes_idx_1 = (int)u - 1;
            if (((int)u1 < 1) || ((int)u1 > loop_ub)) {
              rtDynamicBoundsError((int)u1, 1, loop_ub, &qd_emlrtBCI);
            }

            loop_ub = (int)u1;
          }

          loop_ub -= input_sizes_idx_1;
          if (loop_ub != b_loop_ub) {
            rtSizeEq1DError(loop_ub, b_loop_ub, &gb_emlrtECI);
          }

          for (jac = 0; jac < b_loop_ub; jac++) {
            irfdiffg_data[input_sizes_idx_1 + jac] =
              instrumented_variables_data[jac];
          }

          if (h > 0.0) {
            if (l < 1.0) {
              input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &ld_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &md_emlrtBCI);
              }

              input_sizes_idx_1 = (int)l;
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &nd_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &od_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(betag->size[0], result);
            loop_ub = (int)((double)N * (h - 1.0) + (double)c_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &bd_emlrtBCI);
            }

            input_sizes[1] = input_sizes_idx_1;
            for (jac = 0; jac < input_sizes_idx_1; jac++) {
              f_tmp_data[jac] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * jac) - 1];
            }

            if ((input_sizes_idx_1 != b_loop_ub) && ((input_sizes_idx_1 != 1) &&
                 (b_loop_ub != 1))) {
              emlrtDimSizeImpxCheckR2021b(input_sizes_idx_1, b_loop_ub,
                &hb_emlrtECI);
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &jd_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &kd_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            if (input_sizes_idx_1 == b_loop_ub) {
              for (jac = 0; jac < input_sizes_idx_1; jac++) {
                g_tmp_data[jac] = f_tmp_data[jac] +
                  instrumented_variables_data[jac];
              }
            } else {
              input_sizes_idx_1 = binary_expand_op_11(g_tmp_data, f_tmp_data,
                input_sizes, betag, b_loop_ub);
            }

            if (loop_ub != input_sizes_idx_1) {
              rtSizeEq1DError(loop_ub, input_sizes_idx_1, &ib_emlrtECI);
            }

            for (jac = 0; jac < loop_ub; jac++) {
              instrumented_variables_data[jac] = g_tmp_data[jac];
            }
          }

          if (betag->size[0] < 1) {
            loop_ub = 0;
          } else {
            if (prmtr_level_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                   &hd_emlrtBCI);
            }

            if (betag->size[0] > prmtr_level_store->size[1]) {
              rtDynamicBoundsError(betag->size[0], 1, prmtr_level_store->size[1],
                                   &id_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          if (((int)j < 1) || ((int)j > prmtr_level_store->size[0])) {
            rtDynamicBoundsError((int)j, 1, prmtr_level_store->size[0],
                                 &cd_emlrtBCI);
          }

          result[0] = 1;
          result[1] = loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = betag->size[0];
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &jb_emlrtECI);
          for (jac = 0; jac < loop_ub; jac++) {
            prmtr_level_store_data[((int)j + prmtr_level_store->size[0] * jac) -
              1] = instrumented_variables_data[jac];
          }
        }

        if (l < 1.0) {
          b_loop_ub = 0;
        } else {
          if (betag->size[0] < 1) {
            rtDynamicBoundsError(1, 1, betag->size[0], &fd_emlrtBCI);
          }

          if ((int)l > betag->size[0]) {
            rtDynamicBoundsError((int)l, 1, betag->size[0], &gd_emlrtBCI);
          }

          b_loop_ub = (int)l;
        }

        row = (j - 1.0) * l + 1.0;
        L_sc = j * l;
        if (row > L_sc) {
          input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (((int)row < 1) || ((int)row > e_loop_ub)) {
            rtDynamicBoundsError((int)row, 1, e_loop_ub, &dd_emlrtBCI);
          }

          input_sizes_idx_1 = (int)row - 1;
          if (((int)L_sc < 1) || ((int)L_sc > e_loop_ub)) {
            rtDynamicBoundsError((int)L_sc, 1, e_loop_ub, &ed_emlrtBCI);
          }

          loop_ub = (int)L_sc;
        }

        loop_ub -= input_sizes_idx_1;
        if (loop_ub != b_loop_ub) {
          rtSizeEq1DError(loop_ub, b_loop_ub, &kb_emlrtECI);
        }

        for (jac = 0; jac < b_loop_ub; jac++) {
          irfg_data[input_sizes_idx_1 + jac] = instrumented_variables_data[jac];
        }
      }

      if ((o_iv == 1.0) && (h == 0.0)) {
        if (N < 2) {
          b_loop_ub = 0;
          loop_ub = 0;
        } else {
          b_loop_ub = 1;
          loop_ub = N;
        }

        input_sizes_idx_1 = loop_ub - b_loop_ub;
        for (jac = 0; jac < input_sizes_idx_1; jac++) {
          for (b_i = 0; b_i < b_errors_hg; b_i++) {
            errors_hg_data[b_i + (int)d5 * jac] = errors_hg_data[b_i +
              errors_hg->size[0] * (b_loop_ub + jac)];
          }
        }

        loop_ub = errors_hg->size[0] * errors_hg->size[1];
        errors_hg->size[1] = input_sizes_idx_1;
        emxEnsureCapacity_real_T(errors_hg, loop_ub);

        /* leave out the instrumented variable at h = 0 (see above) */
      }

      corrcoef(errors_hg, c_tmp_data, input_sizes);
      b_abs(c_tmp_data, input_sizes, d_tmp_data, result);
      b_sum(d_tmp_data, result, e_tmp_data, input_sizes);
      if (((int)(h + 1.0) < 1) || ((int)(h + 1.0) > f_loop_ub)) {
        rtDynamicBoundsError((int)(h + 1.0), 1, f_loop_ub, &rk_emlrtBCI);
      }

      corrhg_data[(int)(h + 1.0) - 1] = (c_sum(e_tmp_data, input_sizes) -
        (double)errors_hg->size[1]) / ((double)(errors_hg->size[1] *
        errors_hg->size[1] - errors_hg->size[1]) + 2.220446049250313E-16);

      /* corrcoef (same column correlations as corr) because MATLAB Coder does not support corr */
    }

    if (g > o_N0) {
      row = g - o_N0;
      if (row != (int)floor(row)) {
        rtIntegerError(row, &he_emlrtDCI);
      }

      if (((int)row < 1) || ((int)row > out->irfmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->irfmm->size[0], &sk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->irfmm->size[1];
      result[1] = out->irfmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = e_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &bc_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->irfmm->data[((int)row + out->irfmm->size[0] * jac) - 1] =
          irfg_data[jac];
      }

      if (o_smoothing == 1.0) {
        if (((int)row < 1) || ((int)row > out->irfdiffmm->size[0])) {
          rtDynamicBoundsError((int)row, 1, out->irfdiffmm->size[0],
                               &tk_emlrtBCI);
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
        for (jac = 0; jac < input_sizes_idx_1; jac++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            b0_m_data[b_irfdiffg->size[0] * jac] = irfdiffg_data[jac];
          }
        }

        for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
          out->irfdiffmm->data[((int)row + out->irfdiffmm->size[0] * jac) - 1] =
            b0_m_data[jac];
        }
      }

      if (((int)row < 1) || ((int)row > out->corrmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corrmm->size[0], &uk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrmm->size[1];
      result[1] = out->corrmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &dc_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->corrmm->data[((int)row + out->corrmm->size[0] * jac) - 1] =
          corrg_data[jac];
      }

      if (((int)row < 1) || ((int)row > out->corr5mm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corr5mm->size[0], &vk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr5mm->size[1];
      result[1] = out->corr5mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &ec_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->corr5mm->data[((int)row + out->corr5mm->size[0] * jac) - 1] =
          corr5g_data[jac];
      }

      if (((int)row < 1) || ((int)row > out->corr2mm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corr2mm->size[0], &wk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr2mm->size[1];
      result[1] = out->corr2mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &fc_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->corr2mm->data[((int)row + out->corr2mm->size[0] * jac) - 1] =
          corr2g_data[jac];
      }

      if (((int)row < 1) || ((int)row > out->corrhmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corrhmm->size[0], &xk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrhmm->size[1];
      result[1] = out->corrhmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = f_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &gc_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->corrhmm->data[((int)row + out->corrhmm->size[0] * jac) - 1] =
          corrhg_data[jac];
      }

      if (((int)row < 1) || ((int)row > out->thetamm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->thetamm->size[0], &yk_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->thetamm->size[1];
      result[1] = out->thetamm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = g_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &hc_emlrtECI);
      for (jac = 0; jac < loop_ub; jac++) {
        out->thetamm->data[((int)row + out->thetamm->size[0] * jac) - 1] =
          thetag_data[jac];
      }
    }

    g++;
  }

  emxFree_real_T(&b_betag1);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_expl_temp);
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
  moments_fcn(out->irfmm, expl_temp.c_level, b_posterior_moments);
  b0_m_data = b_posterior_moments->data;
  Bayes_irfs->size[0] = 0;
  Bayes_irfs->size[1] = 0;
  Bayes_irfs_median->size[0] = 0;
  Bayes_irfs_median->size[1] = 0;
  Bayes_irfs_lower->size[0] = 0;
  Bayes_irfs_lower->size[1] = 0;
  Bayes_irfs_upper->size[0] = 0;
  Bayes_irfs_upper->size[1] = 0;
  if (expl_temp.h_max != expl_temp.h_max) {
    rtIntegerError(expl_temp.h_max, &ie_emlrtDCI);
  }

  for (m = 0; m < f_loop_ub; m++) {
    L_sc = d1 * (double)m;
    row = L_sc + d1;
    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &kl_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &ll_emlrtBCI);
      }

      input_sizes_idx_1 = (int)row;
    }

    if (b_posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, b_posterior_moments->size[1], &al_emlrtBCI);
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
    for (jac = 0; jac < loop_ub; jac++) {
      posterior_moments_data[jac] = b0_m_data[b_loop_ub + jac];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      for (jac = 0; jac < c_input_sizes_idx_1; jac++) {
        b_prmtr_lag_store_data[jac + b_prmtr_lag_store->size[0] * b_i] =
          Bayes_irfs_data[jac + c_input_sizes_idx_1 * b_i];
      }
    }

    for (jac = 0; jac < sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs->size[0] * Bayes_irfs->size[1];
    Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs, input_sizes_idx_1);
    Bayes_irfs_data = Bayes_irfs->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (jac = 0; jac < input_sizes_idx_1; jac++) {
      Bayes_irfs_data[jac] = b_prmtr_lag_store_data[jac];
    }

    if (L_sc + 1.0 > row) {
      loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &il_emlrtBCI);
      }

      loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &jl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)row;
    }

    if (b_posterior_moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, b_posterior_moments->size[1], &bl_emlrtBCI);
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
    for (jac = 0; jac < b_loop_ub; jac++) {
      posterior_moments_data[jac] = b0_m_data[(loop_ub + jac) +
        b_posterior_moments->size[0] * 2];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * jac] =
          Bayes_irfs_median_data[b_i + c_input_sizes_idx_1 * jac];
      }
    }

    for (jac = 0; jac < sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
    Bayes_irfs_median->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_median->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_median, input_sizes_idx_1);
    Bayes_irfs_median_data = Bayes_irfs_median->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (jac = 0; jac < input_sizes_idx_1; jac++) {
      Bayes_irfs_median_data[jac] = b_prmtr_lag_store_data[jac];
    }

    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &gl_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &hl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)row;
    }

    if (b_posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, b_posterior_moments->size[1], &cl_emlrtBCI);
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
    for (jac = 0; jac < loop_ub; jac++) {
      posterior_moments_data[jac] = b0_m_data[(b_loop_ub + jac) +
        b_posterior_moments->size[0] * 3];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * jac] =
          Bayes_irfs_lower_data[b_i + c_input_sizes_idx_1 * jac];
      }
    }

    for (jac = 0; jac < sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
    Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_lower->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_lower, input_sizes_idx_1);
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (jac = 0; jac < input_sizes_idx_1; jac++) {
      Bayes_irfs_lower_data[jac] = b_prmtr_lag_store_data[jac];
    }

    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      input_sizes_idx_1 = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &el_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &fl_emlrtBCI);
      }

      input_sizes_idx_1 = (int)row;
    }

    if (b_posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, b_posterior_moments->size[1], &dl_emlrtBCI);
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
    for (jac = 0; jac < loop_ub; jac++) {
      posterior_moments_data[jac] = b0_m_data[(b_loop_ub + jac) +
        b_posterior_moments->size[0] * 4];
    }

    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
    loop_ub = b_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, input_sizes_idx_1);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (jac = 0; jac < b_input_sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * jac] =
          Bayes_irfs_upper_data[b_i + c_input_sizes_idx_1 * jac];
      }
    }

    for (jac = 0; jac < sizes_idx_1; jac++) {
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          b_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    input_sizes_idx_1 = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
    Bayes_irfs_upper->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_upper->size[1] = loop_ub;
    emxEnsureCapacity_real_T(Bayes_irfs_upper, input_sizes_idx_1);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    input_sizes_idx_1 = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (jac = 0; jac < input_sizes_idx_1; jac++) {
      Bayes_irfs_upper_data[jac] = b_prmtr_lag_store_data[jac];
    }
  }

  emxFree_real_T(&posterior_moments);
  emxFree_real_T(&b_prmtr_lag_store);
  emxFree_real_T(&b_posterior_moments);
  if (!(expl_temp.smoothing == 1.0)) {
    out->irfdiffmm->size[0] = 0;
    out->irfdiffmm->size[1] = 0;
  }

  emxFreeStruct_struct_T2(&expl_temp);
  loop_ub = Bayes_irfs->size[1];
  input_sizes_idx_1 = out->Bayes_irfs->size[0] * out->Bayes_irfs->size[1];
  out->Bayes_irfs->size[0] = Bayes_irfs->size[1];
  b_loop_ub = Bayes_irfs->size[0];
  out->Bayes_irfs->size[1] = Bayes_irfs->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs, input_sizes_idx_1);
  for (jac = 0; jac < b_loop_ub; jac++) {
    for (b_i = 0; b_i < loop_ub; b_i++) {
      out->Bayes_irfs->data[b_i + out->Bayes_irfs->size[0] * jac] =
        Bayes_irfs_data[jac + Bayes_irfs->size[0] * b_i];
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
  for (jac = 0; jac < b_loop_ub; jac++) {
    for (b_i = 0; b_i < loop_ub; b_i++) {
      out->Bayes_irfs_median->data[b_i + out->Bayes_irfs_median->size[0] * jac] =
        Bayes_irfs_median_data[jac + Bayes_irfs_median->size[0] * b_i];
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
  for (jac = 0; jac < b_loop_ub; jac++) {
    for (b_i = 0; b_i < loop_ub; b_i++) {
      out->Bayes_irfs_lower->data[b_i + out->Bayes_irfs_lower->size[0] * jac] =
        Bayes_irfs_lower_data[jac + Bayes_irfs_lower->size[0] * b_i];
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
  for (jac = 0; jac < b_loop_ub; jac++) {
    for (b_i = 0; b_i < loop_ub; b_i++) {
      out->Bayes_irfs_upper->data[b_i + out->Bayes_irfs_upper->size[0] * jac] =
        Bayes_irfs_upper_data[jac + Bayes_irfs_upper->size[0] * b_i];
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
