/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * CLP_logistic_smoothing_diff_fcn.c
 *
 * Code generation for function 'CLP_logistic_smoothing_diff_fcn'
 *
 */

/* Include files */
#include "CLP_logistic_smoothing_diff_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "BLP_gibbs_regimes_core.h"
#include "CLP_fcn.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_mtimes_helper.h"
#include "exp.h"
#include "indexShapeCheck.h"
#include "isequal.h"
#include "length.h"
#include "mldivide.h"
#include "mtimes.h"
#include "neweywest_fcn.h"
#include "nnz.h"
#include "ols_fcn.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_148(emxArray_real_T *in1,
                                 const emxArray_real_T *in2,
                                 const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_148(emxArray_real_T *in1,
                                 const emxArray_real_T *in2,
                                 const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_in2;
  int b_in3;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in3_data = in3->data;
  in2_data = in2->data;
  b_in2 = in2->size[0];
  b_in3 = in3->size[0];
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[0] = 1;
  emxEnsureCapacity_real_T(in1, stride_0_1);
  if (in3->size[1] == 1) {
    loop_ub = in2->size[1];
  } else {
    loop_ub = in3->size[1];
  }
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[1] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_1);
  in1_data = in1->data;
  stride_0_1 = (in2->size[1] != 1);
  stride_1_1 = (in3->size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[(b_in2 + in2->size[0] * (i * stride_0_1)) - 2] +
                  in3_data[(b_in3 + in3->size[0] * (i * stride_1_1)) - 1];
  }
}

void CLP_logistic_smoothing_diff_fcn(
    const emxArray_real_T *endogenous_variables,
    const emxArray_real_T *block_exogenous_controls,
    const emxArray_real_T *shock_series, emxArray_real_T *dummies_all,
    bool dummy_eq_data[], int dummy_eq_size[2],
    const emxArray_real_T *regime_indicator, double logistic_gamma,
    double threshold_level, double h_max, double p, double ld, double leads,
    double ps, double trend, emxArray_real_T *irf_diff_store,
    emxArray_real_T *se_store, emxArray_real_T *prmtr_point_store)
{
  static rtBoundsCheckInfo ad_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ae_emlrtBCI = {
      189,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo af_emlrtBCI = {
      144,                              /* lineNo */
      "regime_indicator",               /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ag_emlrtBCI = {
      113,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo bd_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo be_emlrtBCI = {
      189,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo bf_emlrtBCI = {
      78,                               /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo bg_emlrtBCI = {
      113,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo cd_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ce_emlrtBCI = {
      188,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo cf_emlrtBCI = {
      78,                               /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo cg_emlrtBCI = {
      113,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo dd_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo de_emlrtBCI = {
      188,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo df_emlrtBCI = {
      76,                               /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo dg_emlrtBCI = {
      113,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ed_emlrtBCI = {
      83,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ee_emlrtBCI = {
      188,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ef_emlrtBCI = {
      76,                               /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo eg_emlrtBCI = {
      113,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo fd_emlrtBCI = {
      83,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo fe_emlrtBCI = {
      188,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ff_emlrtBCI = {
      118,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo fg_emlrtBCI = {
      111,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo gd_emlrtBCI = {
      83,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ge_emlrtBCI = {
      185,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo gf_emlrtBCI = {
      135,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo gg_emlrtBCI = {
      111,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo hd_emlrtBCI = {
      83,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo he_emlrtBCI = {
      185,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo hf_emlrtBCI = {
      135,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo hg_emlrtBCI = {
      109,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo id_emlrtBCI = {
      153,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ie_emlrtBCI = {
      184,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo if_emlrtBCI = {
      131,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ig_emlrtBCI = {
      109,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo jd_emlrtBCI = {
      153,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo je_emlrtBCI = {
      184,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo jf_emlrtBCI = {
      131,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo jg_emlrtBCI = {
      69,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo kd_emlrtBCI = {
      158,                              /* lineNo */
      "has_dummies",                    /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ke_emlrtBCI = {
      180,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo kf_emlrtBCI = {
      131,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo kg_emlrtBCI = {
      69,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ld_emlrtBCI = {
      159,                              /* lineNo */
      "dummy_eq",                       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo le_emlrtBCI = {
      180,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo lf_emlrtBCI = {
      131,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo lg_emlrtBCI = {
      69,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo md_emlrtBCI = {
      159,                              /* lineNo */
      "dummies_all",                    /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo me_emlrtBCI = {
      179,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo mf_emlrtBCI = {
      131,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo mg_emlrtBCI = {
      69,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo nd_emlrtBCI = {
      163,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ne_emlrtBCI = {
      179,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo nf_emlrtBCI = {
      131,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ng_emlrtBCI = {
      71,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo oc_emlrtBCI = {
      69,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo od_emlrtBCI = {
      178,                              /* lineNo */
      "has_dummies",                    /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo oe_emlrtBCI = {
      164,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo of_emlrtBCI = {
      129,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo og_emlrtBCI = {
      71,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      83,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo pd_emlrtBCI = {
      179,                              /* lineNo */
      "dummy_eq",                       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo pe_emlrtBCI = {
      164,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo pf_emlrtBCI = {
      129,                              /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo pg_emlrtBCI = {
      71,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      99,                               /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo qd_emlrtBCI = {
      191,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo qe_emlrtBCI = {
      164,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo qf_emlrtBCI = {
      120,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      99,                               /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo rd_emlrtBCI = {
      191,                              /* lineNo */
      "bh_diff",                        /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo re_emlrtBCI = {
      164,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo rf_emlrtBCI = {
      120,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      96,                               /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo sd_emlrtBCI = {
      191,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo se_emlrtBCI = {
      163,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo sf_emlrtBCI = {
      120,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      96,                               /* lineNo */
      "block_exogenous_controls",       /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo td_emlrtBCI = {
      193,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo te_emlrtBCI = {
      163,                              /* lineNo */
      "bh",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo tf_emlrtBCI = {
      120,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      87,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ud_emlrtBCI = {
      193,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ue_emlrtBCI = {
      163,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo uf_emlrtBCI = {
      120,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      87,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo vd_emlrtBCI = {
      193,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ve_emlrtBCI = {
      163,                              /* lineNo */
      "shock_series",                   /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo vf_emlrtBCI = {
      120,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo wd_emlrtBCI = {
      193,                              /* lineNo */
      "se",                             /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo we_emlrtBCI = {
      159,                              /* lineNo */
      "dummies_all",                    /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo wf_emlrtBCI = {
      118,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo xd_emlrtBCI = {
      189,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo xe_emlrtBCI = {
      159,                              /* lineNo */
      "dummies_all",                    /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo xf_emlrtBCI = {
      118,                              /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      89,                               /* lineNo */
      "endogenous_variables",           /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo yd_emlrtBCI = {
      189,                              /* lineNo */
      "b",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo ye_emlrtBCI = {
      144,                              /* lineNo */
      "regime_indicator",               /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtBoundsCheckInfo yf_emlrtBCI = {
      113,                              /* lineNo */
      "x",                              /* aName */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo ab_emlrtDCI = {
      109,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo bb_emlrtDCI = {
      109,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo cb_emlrtDCI = {
      135,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo db_emlrtDCI = {
      131,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo eb_emlrtDCI = {
      131,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo fb_emlrtDCI = {
      129,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      76,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo gb_emlrtDCI = {
      120,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      76,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo hb_emlrtDCI = {
      120,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      99,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo ib_emlrtDCI = {
      118,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo j_emlrtDCI = {
      96,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo jb_emlrtDCI = {
      113,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo k_emlrtDCI = {
      87,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo kb_emlrtDCI = {
      113,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo l_emlrtDCI = {
      89,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo lb_emlrtDCI = {
      111,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo m_emlrtDCI = {
      89,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo mb_emlrtDCI = {
      109,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo n_emlrtDCI = {
      83,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo nb_emlrtDCI = {
      69,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo o_emlrtDCI = {
      83,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo ob_emlrtDCI = {
      69,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo p_emlrtDCI = {
      153,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo pb_emlrtDCI = {
      71,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo q_emlrtDCI = {
      153,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo r_emlrtDCI = {
      185,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo s_emlrtDCI = {
      184,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo t_emlrtDCI = {
      164,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo u_emlrtDCI = {
      163,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo v_emlrtDCI = {
      159,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo w_emlrtDCI = {
      144,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo x_emlrtDCI = {
      78,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtDoubleCheckInfo y_emlrtDCI = {
      76,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      1,                                /* nDims */
      69,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      1,                                /* nDims */
      83,                               /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo eb_emlrtECI = {
      1,                                /* nDims */
      148,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo fb_emlrtECI = {
      1,                                /* nDims */
      163,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo gb_emlrtECI = {
      1,                                /* nDims */
      164,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo hb_emlrtECI = {
      2,                                /* nDims */
      191,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo ib_emlrtECI = {
      -1,                               /* nDims */
      191,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo jb_emlrtECI = {
      1,                                /* nDims */
      113,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo kb_emlrtECI = {
      -1,                               /* nDims */
      113,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo lb_emlrtECI = {
      1,                                /* nDims */
      120,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo mb_emlrtECI = {
      -1,                               /* nDims */
      120,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo nb_emlrtECI = {
      1,                                /* nDims */
      131,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  static rtEqualityCheckInfo ob_emlrtECI = {
      -1,                               /* nDims */
      131,                              /* lineNo */
      "CLP_logistic_smoothing_diff_fcn" /* fName */
  };
  emxArray_boolean_T b_dummy_eq_data;
  emxArray_boolean_T *b_dummies_all;
  emxArray_real_T c_tmp_data;
  emxArray_real_T *F_0;
  emxArray_real_T *F_1;
  emxArray_real_T *b;
  emxArray_real_T *b_block_exogenous_controls;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irf_diff_store;
  emxArray_real_T *b_shock_series;
  emxArray_real_T *b_x;
  emxArray_real_T *b_y;
  emxArray_real_T *bh;
  emxArray_real_T *bh_diff;
  emxArray_real_T *r;
  emxArray_real_T *seh;
  emxArray_real_T *varargin_2;
  emxArray_real_T *varargin_3;
  emxArray_real_T *x;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *y;
  double d_tmp_data[4];
  double tmp_data[2];
  const double *block_exogenous_controls_data;
  const double *endogenous_variables_data;
  const double *regime_indicator_data;
  const double *shock_series_data;
  double h;
  double j;
  double p_max;
  double *F_0_data;
  double *F_1_data;
  double *b_x_data;
  double *b_y_data;
  double *bh_data;
  double *bh_diff_data;
  double *dummies_all_data;
  double *irf_diff_store_data;
  double *prmtr_point_store_data;
  double *se_store_data;
  double *seh_data;
  double *varargin_3_data;
  double *x_data;
  double *x_other_lags_data;
  double *y_data;
  int b_tmp_size[2];
  int result[2];
  int tmp_size[2];
  int N;
  int T;
  int b_i;
  int c_i;
  int i;
  int input_sizes_idx_1;
  int k;
  int loop_ub;
  signed char b_tmp_data[14];
  bool guard1;
  bool *b_dummies_all_data;
  prmtr_point_store_data = prmtr_point_store->data;
  se_store_data = se_store->data;
  irf_diff_store_data = irf_diff_store->data;
  regime_indicator_data = regime_indicator->data;
  dummies_all_data = dummies_all->data;
  shock_series_data = shock_series->data;
  block_exogenous_controls_data = block_exogenous_controls->data;
  endogenous_variables_data = endogenous_variables->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Calculates classical local projection estimates of changes in IRFs with
   * logistic smoothing */
  /*  */
  /*  INPUTS */
  /*  */
  /* endogenous_variables     Endogenous variables to project */
  /* controls                 Other variables to include as controls */
  /* shock_series             Shock or instrument */
  /* dummies_all              T x d dummies (see dummy_setup_fcn.m; 0 for none)
   */
  /* dummy_eq                 N x d 0/1: which equations each dummy enters */
  /* norm_sign                Normalization of sign of shock(s) */
  /* regime_indicator         Variable that drives transition of parameters
   * between regimes */
  /* logistic_gamma           smoothing parameter */
  /* threshold_level          threshold parameter%h_max maximum horizon to
   * consider for IRFs */
  /* p                        # of lags of controls to include */
  /* nw                       nw=1 means calculate Newey West standard
   * errors,otherwise standard OLS or IV */
  /* ld                       ld=1 means long difference specification */
  /* leads                    leads=1 means include some min(h,p) leads, no
   * longer SUR unless residuals uncorrelated */
  /* ps                       ps=1 selects the Piger-Stockwell (2025)
   * specification for the regressors below: only the response variable's own
   * lags are first-differenced when ld=1 (other variables' lags enter in
   * levels, in a separate trailing block), and controls/block-exogenous-control
   * lags are left in levels rather than differenced. */
  /*  */
  /* trend                    (optional, default 1) 1 includes a linear time
   * trend with the intercept; 0 drops it */
  /*  OUTPUTS */
  /* irf_diff_store           Estimated changes in impulse responses from
   * horizon 0 to hmax */
  /* se_store                 Standard errors for estimated IRFs */
  /* pmrtr_point_store        vector of point estimates for all regression
   * parameters */
  /* MATLAB Coder: arrays grown in loops (no effect in MATLAB) */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];
  /* number of endogenous variables */
  /* Dummies (see dummy_setup_fcn.m): dummies_all is T x d and dummy_eq N x d */
  /* (which equations each dummy enters); 0 or all-zero dummies = none */
  loop_ub = dummies_all->size[0] * dummies_all->size[1];
  emxInit_boolean_T(&b_dummies_all, 1);
  guard1 = false;
  if (loop_ub <= 1) {
    guard1 = true;
  } else {
    input_sizes_idx_1 = b_dummies_all->size[0];
    b_dummies_all->size[0] = loop_ub;
    emxEnsureCapacity_boolean_T(b_dummies_all, input_sizes_idx_1);
    b_dummies_all_data = b_dummies_all->data;
    for (i = 0; i < loop_ub; i++) {
      b_dummies_all_data[i] = (dummies_all_data[i] != 0.0);
    }
    if (!any(b_dummies_all)) {
      guard1 = true;
    } else if ((dummy_eq_size[0] != endogenous_variables->size[1]) ||
               (dummy_eq_size[1] != dummies_all->size[1])) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }
  }
  if (guard1) {
    dummies_all->size[0] = T;
    dummies_all->size[1] = 0;
    dummy_eq_size[0] = endogenous_variables->size[1];
    dummy_eq_size[1] = 0;
  }
  b_dummy_eq_data.data = &dummy_eq_data[0];
  b_dummy_eq_data.size = &dummy_eq_size[0];
  b_dummy_eq_data.allocatedSize = -1;
  b_dummy_eq_data.numDimensions = 2;
  b_dummy_eq_data.canFreeData = false;
  c_any(&b_dummy_eq_data, b_dummies_all);
  b_dummies_all_data = b_dummies_all->data;
  k = shock_series->size[1];
  /* number of shocks series */
  p_max = p;
  irf_diff_store->size[0] = 0;
  irf_diff_store->size[1] = 0;
  se_store->size[0] = 0;
  se_store->size[1] = 0;
  prmtr_point_store->size[0] = 0;
  prmtr_point_store->size[1] = 0;
  emxInit_real_T(&x_other_lags, 2);
  x_other_lags_data = x_other_lags->data;
  x_other_lags->size[0] = 0;
  x_other_lags->size[1] = 0;
  /*  to store the lags of other variables (not the response variable) in levels
   * following Piger and Stockwell(2025) -- only populated/used when ps==1 */
  b_i = 1;
  /* indicator for LHS variable */
  emxInit_real_T(&bh, 2);
  bh_data = bh->data;
  emxInit_real_T(&bh_diff, 2);
  bh_diff_data = bh_diff->data;
  emxInit_real_T(&seh, 2);
  seh_data = seh->data;
  emxInit_real_T(&y, 1);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&F_0, 1);
  emxInit_real_T(&F_1, 1);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&b_y, 2);
  y_data = b_y->data;
  emxInit_real_T(&varargin_3, 2);
  emxInit_real_T(&varargin_2, 2);
  emxInit_real_T(&b_irf_diff_store, 2);
  emxInit_real_T(&b_shock_series, 2);
  emxInit_real_T(&b_block_exogenous_controls, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  while (b_i <= N) {
    int b_input_sizes_idx_1;
    int c_input_sizes_idx_1;
    int d_input_sizes_idx_1;
    int sizes_idx_1;
    bool b_b;
    bool empty_non_axis_sizes;
    bh->size[0] = 0;
    bh->size[1] = 0;
    bh_diff->size[0] = 0;
    bh_diff->size[1] = 0;
    seh->size[0] = 0;
    seh->size[1] = 0;
    /* horizon for LP */
    for (h = 0.0; h <= h_max; h++) {
      double c_b;
      double d1;
      double d3;
      int b_loop_ub;
      int input_sizes_idx_0;
      int n_x;
      int sizes_idx_0;
      unsigned int u;
      signed char e_input_sizes_idx_1;
      bool b1;
      p = p_max;
      /* reset back to original p if changed for long differences */
      if (ld == 1.0) {
        p = p_max + 1.0;
        c_b = ((p_max + 1.0) + 1.0) + h;
        if (c_b > T) {
          c_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &ob_emlrtDCI);
          }
          if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                 &lg_emlrtBCI);
          }
          c_input_sizes_idx_1 = (int)c_b - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &mg_emlrtBCI);
          }
          loop_ub = T;
        }
        c_b = ((double)T - h) - 1.0;
        if (((p_max + 1.0) + 1.0) - 1.0 > c_b) {
          d_input_sizes_idx_1 = 0;
          input_sizes_idx_0 = 0;
        } else {
          if (((p_max + 1.0) + 1.0) - 1.0 !=
              (int)floor(((p_max + 1.0) + 1.0) - 1.0)) {
            rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &nb_emlrtDCI);
          }
          if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) ||
              ((int)(((p_max + 1.0) + 1.0) - 1.0) >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &jg_emlrtBCI);
          }
          d_input_sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
          if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                 &kg_emlrtBCI);
          }
          input_sizes_idx_0 = (int)c_b;
        }
        if (b_i > N) {
          rtDynamicBoundsError(b_i, 1, N, &oc_emlrtBCI);
        }
        b_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
        input_sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
        if ((b_input_sizes_idx_1 != input_sizes_idx_1) &&
            ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, input_sizes_idx_1,
                                      &cb_emlrtECI);
        }
        if (b_input_sizes_idx_1 == input_sizes_idx_1) {
          loop_ub = y->size[0];
          y->size[0] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(y, loop_ub);
          b_y_data = y->data;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            b_y_data[i] =
                endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                                          endogenous_variables->size[0] *
                                              (b_i - 1)] -
                endogenous_variables_data[(d_input_sizes_idx_1 + i) +
                                          endogenous_variables->size[0] *
                                              (b_i - 1)];
          }
        } else {
          binary_expand_op_9(y, endogenous_variables, c_input_sizes_idx_1,
                             loop_ub, b_i, d_input_sizes_idx_1,
                             input_sizes_idx_0);
          b_y_data = y->data;
        }
      } else {
        c_b = (p_max + 1.0) + h;
        if (c_b > T) {
          input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &pb_emlrtDCI);
          }
          if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                 &og_emlrtBCI);
          }
          input_sizes_idx_1 = (int)c_b - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &pg_emlrtBCI);
          }
          loop_ub = T;
        }
        if (b_i > N) {
          rtDynamicBoundsError(b_i, 1, N, &ng_emlrtBCI);
        }
        input_sizes_idx_0 = loop_ub - input_sizes_idx_1;
        loop_ub = y->size[0];
        y->size[0] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(y, loop_ub);
        b_y_data = y->data;
        for (i = 0; i < input_sizes_idx_0; i++) {
          b_y_data[i] =
              endogenous_variables_data[(input_sizes_idx_1 + i) +
                                        endogenous_variables->size[0] *
                                            (b_i - 1)];
        }
      }
      if (ps == 1.0) {
        signed char f_input_sizes_idx_1;
        d1 = (double)T - h;
        if (p + 1.0 > d1) {
          c_input_sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &y_emlrtDCI);
          }
          if (((int)(p + 1.0) < 1) ||
              ((int)(p + 1.0) > shock_series->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &df_emlrtBCI);
          }
          c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
            rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                 &ef_emlrtBCI);
          }
          b_input_sizes_idx_1 = (int)d1;
        }
        if (k < 1) {
          d_input_sizes_idx_1 = 0;
        } else {
          d_input_sizes_idx_1 = k;
        }
        c_b = ((double)T - p) - h;
        if (rtIsNaN(c_b)) {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          y_data = b_y->data;
          y_data[0] = rtNaN;
        } else if (c_b < 1.0) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = (int)(c_b - 1.0) + 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          y_data = b_y->data;
          loop_ub = (int)(c_b - 1.0);
          for (i = 0; i <= loop_ub; i++) {
            y_data[i] = (double)i + 1.0;
          }
        }
        if (!(c_b >= 0.0)) {
          rtNonNegativeError(c_b, &g_emlrtDCI);
        }
        if (c_b != (int)floor(c_b)) {
          rtIntegerError(c_b, &h_emlrtDCI);
        }
        input_sizes_idx_0 = b_y->size[1];
        loop_ub = F_0->size[0];
        F_0->size[0] = b_y->size[1];
        emxEnsureCapacity_real_T(F_0, loop_ub);
        F_0_data = F_0->data;
        for (i = 0; i < input_sizes_idx_0; i++) {
          F_0_data[i] = y_data[i];
        }
        repmat(F_0, trend, varargin_3);
        varargin_3_data = varargin_3->data;
        input_sizes_idx_0 = b_input_sizes_idx_1 - c_input_sizes_idx_1;
        b_b = ((input_sizes_idx_0 != 0) && (d_input_sizes_idx_1 != 0));
        if (b_b) {
          b_input_sizes_idx_1 = input_sizes_idx_0;
        } else if ((int)c_b != 0) {
          b_input_sizes_idx_1 = (int)c_b;
        } else if ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0)) {
          b_input_sizes_idx_1 = varargin_3->size[0];
        } else {
          if (input_sizes_idx_0 >= 0) {
            b_input_sizes_idx_1 = input_sizes_idx_0;
          } else {
            b_input_sizes_idx_1 = 0;
          }
          if ((int)c_b > b_input_sizes_idx_1) {
            b_input_sizes_idx_1 = (int)c_b;
          }
          if (varargin_3->size[0] > b_input_sizes_idx_1) {
            b_input_sizes_idx_1 = varargin_3->size[0];
          }
        }
        if ((input_sizes_idx_0 != b_input_sizes_idx_1) &&
            ((input_sizes_idx_0 != 0) && (d_input_sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if (((int)c_b != b_input_sizes_idx_1) && ((int)c_b != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((varargin_3->size[0] != b_input_sizes_idx_1) &&
            ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          e_input_sizes_idx_1 = (signed char)d_input_sizes_idx_1;
        } else {
          e_input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes || ((int)c_b != 0)) {
          f_input_sizes_idx_1 = 1;
        } else {
          f_input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes ||
            ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
          sizes_idx_1 = varargin_3->size[1];
        } else {
          sizes_idx_1 = 0;
        }
        loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
        b_shock_series->size[0] = input_sizes_idx_0;
        b_shock_series->size[1] = d_input_sizes_idx_1;
        emxEnsureCapacity_real_T(b_shock_series, loop_ub);
        F_0_data = b_shock_series->data;
        for (i = 0; i < d_input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
            F_0_data[c_i + b_shock_series->size[0] * i] =
                shock_series_data[(c_input_sizes_idx_1 + c_i) +
                                  shock_series->size[0] * i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_input_sizes_idx_1;
        x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = e_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * i] =
                F_0_data[c_i + b_input_sizes_idx_1 * i];
          }
        }
        loop_ub = f_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * e_input_sizes_idx_1] = 1.0;
          }
        }
        for (i = 0; i < sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * ((i + e_input_sizes_idx_1) +
                                       f_input_sizes_idx_1)] =
                varargin_3_data[c_i + b_input_sizes_idx_1 * i];
          }
        }
        /* mp shock, constant, time trend@ */
        b1 = !isequal(block_exogenous_controls);
        if (b1) {
          if (p + 1.0 > d1) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &x_emlrtDCI);
            }
            if (((int)(p + 1.0) < 1) ||
                ((int)(p + 1.0) > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &bf_emlrtBCI);
            }
            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d1 < 1) ||
                ((int)d1 > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError(
                  (int)d1, 1, block_exogenous_controls->size[0], &cf_emlrtBCI);
            }
            loop_ub = (int)d1;
          }
          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != 0) &&
                (block_exogenous_controls->size[1] != 0)) {
              c_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              c_input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_0 > x->size[0]) {
                c_input_sizes_idx_1 = input_sizes_idx_0;
              }
            }
          }
          if ((x->size[0] != c_input_sizes_idx_1) &&
              ((x->size[0] != 0) && (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
              ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            d_input_sizes_idx_1 = x->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }
          if (empty_non_axis_sizes ||
              ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            e_input_sizes_idx_1 =
                (signed char)block_exogenous_controls->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }
          loop_ub = b_block_exogenous_controls->size[0] *
                    b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = input_sizes_idx_0;
          input_sizes_idx_1 = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] =
              block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_block_exogenous_controls, loop_ub);
          F_0_data = b_block_exogenous_controls->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              F_0_data[c_i + b_block_exogenous_controls->size[0] * i] =
                  block_exogenous_controls_data
                      [(b_input_sizes_idx_1 + c_i) +
                       block_exogenous_controls->size[0] * i];
            }
          }
          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = c_input_sizes_idx_1;
          b_input_sizes_idx_1 = d_input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          b_x_data = b_x->data;
          for (i = 0; i < d_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * i] =
                  x_data[c_i + c_input_sizes_idx_1 * i];
            }
          }
          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * (i + d_input_sizes_idx_1)] =
                  F_0_data[c_i + c_input_sizes_idx_1 * i];
            }
          }
          input_sizes_idx_1 = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(x, input_sizes_idx_1);
          x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = b_x_data[i];
          }
        }
        for (j = 1.0; j <= p_max; j++) {
          if (ld == 1.0) {
            c_b = (p + 1.0) - j;
            d3 = d1 - j;
            if (c_b > d3) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &o_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &gd_emlrtBCI);
              }
              c_input_sizes_idx_1 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &hd_emlrtBCI);
              }
              loop_ub = (int)d3;
            }
            c_b = p - j;
            d3 = (d1 - 1.0) - j;
            if (c_b > d3) {
              d_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &n_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &ed_emlrtBCI);
              }
              d_input_sizes_idx_1 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &fd_emlrtBCI);
              }
              input_sizes_idx_1 = (int)d3;
            }
            if (b_i > N) {
              rtDynamicBoundsError(b_i, 1, N, &pc_emlrtBCI);
            }
            b_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
            input_sizes_idx_0 = input_sizes_idx_1 - d_input_sizes_idx_1;
            if ((b_input_sizes_idx_1 != input_sizes_idx_0) &&
                ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_0 != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1,
                                          input_sizes_idx_0, &db_emlrtECI);
            }
            if (b_input_sizes_idx_1 == input_sizes_idx_0) {
              loop_ub = F_1->size[0];
              F_1->size[0] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(F_1, loop_ub);
              F_1_data = F_1->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                F_1_data[i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                                              endogenous_variables->size[0] *
                                                  (b_i - 1)] -
                    endogenous_variables_data[(d_input_sizes_idx_1 + i) +
                                              endogenous_variables->size[0] *
                                                  (b_i - 1)];
              }
            } else {
              binary_expand_op_9(F_1, endogenous_variables, c_input_sizes_idx_1,
                                 loop_ub, b_i, d_input_sizes_idx_1,
                                 input_sizes_idx_1);
              F_1_data = F_1->data;
            }
            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              input_sizes_idx_0 = x->size[0];
            } else if (F_1->size[0] != 0) {
              input_sizes_idx_0 = F_1->size[0];
            } else {
              input_sizes_idx_0 = x->size[0];
            }
            if ((x->size[0] != input_sizes_idx_0) &&
                ((x->size[0] != 0) && (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            if ((F_1->size[0] != input_sizes_idx_0) && (F_1->size[0] != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (input_sizes_idx_0 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes || (F_1->size[0] != 0)) {
              sizes_idx_1 = 1;
            } else {
              sizes_idx_1 = 0;
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = input_sizes_idx_0;
            input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
            b_x->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_data[c_i + input_sizes_idx_0 * i];
              }
            }
            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                b_x_data[c_i + b_x->size[0] * b_input_sizes_idx_1] =
                    F_1_data[c_i];
              }
            }
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_x_data[i];
            }
            /*  for first difference of response variables */
          }
          if (b_i == 1) {
            c_b = (p + 1.0) - j;
            d3 = d1 - j;
            if (c_b > d3) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &k_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &uc_emlrtBCI);
              }
              c_input_sizes_idx_1 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &vc_emlrtBCI);
              }
              loop_ub = (int)d3;
            }
            if (N < 2) {
              d_input_sizes_idx_1 = 0;
              input_sizes_idx_0 = 0;
            } else {
              d_input_sizes_idx_1 = 1;
              input_sizes_idx_0 = N;
            }
            b_b =
                ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
            if (b_b) {
              sizes_idx_1 = x_other_lags->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
              if ((input_sizes_idx_1 != 0) &&
                  (input_sizes_idx_0 - d_input_sizes_idx_1 != 0)) {
                sizes_idx_1 = input_sizes_idx_1;
              } else {
                sizes_idx_1 = x_other_lags->size[0];
                if (input_sizes_idx_1 > x_other_lags->size[0]) {
                  sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }
            if ((x_other_lags->size[0] != sizes_idx_1) &&
                ((x_other_lags->size[0] != 0) &&
                 (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            b_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
            if ((b_input_sizes_idx_1 != sizes_idx_1) &&
                ((b_input_sizes_idx_1 != 0) &&
                 (input_sizes_idx_0 - d_input_sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((b_input_sizes_idx_1 != 0) &&
                 (input_sizes_idx_0 - d_input_sizes_idx_1 != 0))) {
              e_input_sizes_idx_1 =
                  (signed char)(input_sizes_idx_0 - d_input_sizes_idx_1);
            } else {
              e_input_sizes_idx_1 = 0;
            }
            loop_ub = b_endogenous_variables->size[0] *
                      b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = b_input_sizes_idx_1;
            input_sizes_idx_0 -= d_input_sizes_idx_1;
            b_endogenous_variables->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
            F_0_data = b_endogenous_variables->data;
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                F_0_data[i + b_endogenous_variables->size[0] * c_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                                              endogenous_variables->size[0] *
                                                  (d_input_sizes_idx_1 + c_i)];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_1;
            b_input_sizes_idx_1 = input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_other_lags_data[c_i + sizes_idx_1 * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                    F_0_data[c_i + sizes_idx_1 * i];
              }
            }
            loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = b_x->size[0];
            x_other_lags->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x_other_lags, loop_ub);
            x_other_lags_data = x_other_lags->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_other_lags_data[i] = b_x_data[i];
            }
            /*  for OCR, includes levels of all variables except OCR */
          } else {
            c_b = (p + 1.0) - j;
            d3 = d1 - j;
            if (c_b > d3) {
              d_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &m_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &cd_emlrtBCI);
              }
              d_input_sizes_idx_1 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &dd_emlrtBCI);
              }
              loop_ub = (int)d3;
            }
            if (N < 1) {
              rtDynamicBoundsError(1, 1, N, &wc_emlrtBCI);
            }
            if (b_i - 1 > N) {
              rtDynamicBoundsError(b_i - 1, 1, N, &xc_emlrtBCI);
            }
            if (c_b > d3) {
              b_loop_ub = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &l_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &ad_emlrtBCI);
              }
              b_loop_ub = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &bd_emlrtBCI);
              }
              input_sizes_idx_1 = (int)d3;
            }
            if (b_i + 1 > N) {
              sizes_idx_0 = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (b_i + 1 > N) {
                rtDynamicBoundsError(b_i + 1, 1, N, &yc_emlrtBCI);
              }
              sizes_idx_0 = b_i;
              c_input_sizes_idx_1 = N;
            }
            b_b =
                ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
            if (b_b) {
              n_x = x_other_lags->size[0];
            } else {
              n_x = loop_ub - d_input_sizes_idx_1;
              if (n_x == 0) {
                input_sizes_idx_0 = input_sizes_idx_1 - b_loop_ub;
                if ((input_sizes_idx_0 != 0) &&
                    (c_input_sizes_idx_1 - sizes_idx_0 != 0)) {
                  n_x = input_sizes_idx_0;
                } else {
                  n_x = x_other_lags->size[0];
                  if (x_other_lags->size[0] < 0) {
                    n_x = loop_ub - d_input_sizes_idx_1;
                  }
                  if (input_sizes_idx_0 > n_x) {
                    n_x = input_sizes_idx_0;
                  }
                }
              }
            }
            if ((x_other_lags->size[0] != n_x) &&
                ((x_other_lags->size[0] != 0) &&
                 (x_other_lags->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            b_input_sizes_idx_1 = loop_ub - d_input_sizes_idx_1;
            if ((b_input_sizes_idx_1 != n_x) && (b_input_sizes_idx_1 != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            sizes_idx_1 = input_sizes_idx_1 - b_loop_ub;
            if ((sizes_idx_1 != n_x) &&
                ((sizes_idx_1 != 0) &&
                 (c_input_sizes_idx_1 - sizes_idx_0 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (n_x == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
              e_input_sizes_idx_1 = (signed char)(b_i - 1);
            } else {
              e_input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((sizes_idx_1 != 0) &&
                 (c_input_sizes_idx_1 - sizes_idx_0 != 0))) {
              f_input_sizes_idx_1 =
                  (signed char)(c_input_sizes_idx_1 - sizes_idx_0);
            } else {
              f_input_sizes_idx_1 = 0;
            }
            loop_ub = b_endogenous_variables->size[0] *
                      b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = b_input_sizes_idx_1;
            b_endogenous_variables->size[1] = b_i - 1;
            emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
            F_0_data = b_endogenous_variables->data;
            for (c_i = 0; c_i <= b_i - 2; c_i++) {
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                F_0_data[i + b_endogenous_variables->size[0] * c_i] =
                    endogenous_variables_data[(d_input_sizes_idx_1 + i) +
                                              endogenous_variables->size[0] *
                                                  c_i];
              }
            }
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = sizes_idx_1;
            input_sizes_idx_0 = c_input_sizes_idx_1 - sizes_idx_0;
            b_irf_diff_store->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            varargin_3_data = b_irf_diff_store->data;
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              for (i = 0; i < sizes_idx_1; i++) {
                varargin_3_data[i + b_irf_diff_store->size[0] * c_i] =
                    endogenous_variables_data[(b_loop_ub + i) +
                                              endogenous_variables->size[0] *
                                                  (sizes_idx_0 + c_i)];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = n_x;
            b_input_sizes_idx_1 =
                (input_sizes_idx_1 + e_input_sizes_idx_1) + f_input_sizes_idx_1;
            b_x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < n_x; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_other_lags_data[c_i + n_x * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < n_x; c_i++) {
                b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                    F_0_data[c_i + n_x * i];
              }
            }
            loop_ub = f_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < n_x; c_i++) {
                b_x_data[c_i + b_x->size[0] * ((i + input_sizes_idx_1) +
                                               e_input_sizes_idx_1)] =
                    varargin_3_data[c_i + n_x * i];
              }
            }
            loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
            x_other_lags->size[0] = b_x->size[0];
            x_other_lags->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x_other_lags, loop_ub);
            x_other_lags_data = x_other_lags->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_other_lags_data[i] = b_x_data[i];
            }
            /*  includes levels of all variables except the response variable
             * (other than OCR) */
          }
          if (b1) {
            c_b = (p + 1.0) - j;
            d3 = d1 - j;
            if (c_b > d3) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &j_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)c_b, 1,
                                     block_exogenous_controls->size[0],
                                     &sc_emlrtBCI);
              }
              b_input_sizes_idx_1 = (int)c_b - 1;
              if (((int)d3 < 1) ||
                  ((int)d3 > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)d3, 1,
                                     block_exogenous_controls->size[0],
                                     &tc_emlrtBCI);
              }
              loop_ub = (int)d3;
            }
            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              d_input_sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_1 != 0) &&
                  (block_exogenous_controls->size[1] != 0)) {
                d_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                d_input_sizes_idx_1 = x->size[0];
                if (input_sizes_idx_1 > x->size[0]) {
                  d_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }
            if ((x->size[0] != d_input_sizes_idx_1) &&
                ((x->size[0] != 0) && (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != d_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 =
                  (signed char)block_exogenous_controls->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            c_input_sizes_idx_1 = block_exogenous_controls->size[1];
            b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            varargin_3_data = b_irf_diff_store->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
                    block_exogenous_controls_data
                        [(b_input_sizes_idx_1 + c_i) +
                         block_exogenous_controls->size[0] * i];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = d_input_sizes_idx_1;
            b_input_sizes_idx_1 = input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_data[c_i + d_input_sizes_idx_1 * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                    varargin_3_data[c_i + d_input_sizes_idx_1 * i];
              }
            }
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_x_data[i];
            }
          }
          if (leads == 1.0) {
            c_b = (p + 1.0) - j;
            d3 = d1 - j;
            if (c_b > d3) {
              input_sizes_idx_0 = 0;
              loop_ub = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &i_emlrtDCI);
              }
              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &qc_emlrtBCI);
              }
              input_sizes_idx_0 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > shock_series->size[0])) {
                rtDynamicBoundsError((int)d3, 1, shock_series->size[0],
                                     &rc_emlrtBCI);
              }
              loop_ub = (int)d3;
            }
            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              d_input_sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                d_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                d_input_sizes_idx_1 = x->size[0];
                if (input_sizes_idx_1 > x->size[0]) {
                  d_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }
            if ((x->size[0] != d_input_sizes_idx_1) &&
                ((x->size[0] != 0) && (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
            if ((input_sizes_idx_1 != d_input_sizes_idx_1) &&
                ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_1;
            b_irf_diff_store->size[1] = k;
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            varargin_3_data = b_irf_diff_store->data;
            for (i = 0; i < k; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
                    shock_series_data[(input_sizes_idx_0 + c_i) +
                                      shock_series->size[0] * i];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = d_input_sizes_idx_1;
            b_input_sizes_idx_1 = c_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_data[c_i + d_input_sizes_idx_1 * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * (i + c_input_sizes_idx_1)] =
                    varargin_3_data[c_i + d_input_sizes_idx_1 * i];
              }
            }
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_x_data[i];
            }
          }
        }
        b_b = ((x->size[0] != 0) && (x->size[1] != 0));
        if (b_b) {
          input_sizes_idx_0 = x->size[0];
        } else if ((x_other_lags->size[0] != 0) &&
                   (x_other_lags->size[1] != 0)) {
          input_sizes_idx_0 = x_other_lags->size[0];
        } else {
          input_sizes_idx_0 = x->size[0];
          if (x_other_lags->size[0] > x->size[0]) {
            input_sizes_idx_0 = x_other_lags->size[0];
          }
        }
        if ((x->size[0] != input_sizes_idx_0) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((x_other_lags->size[0] != input_sizes_idx_0) &&
            ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (input_sizes_idx_0 == 0);
        if (empty_non_axis_sizes || b_b) {
          input_sizes_idx_1 = x->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes ||
            ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))) {
          c_input_sizes_idx_1 = x_other_lags->size[1];
        } else {
          c_input_sizes_idx_1 = 0;
        }
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = input_sizes_idx_0;
        b_input_sizes_idx_1 = input_sizes_idx_1 + c_input_sizes_idx_1;
        b_x->size[1] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
            b_x_data[c_i + b_x->size[0] * i] =
                x_data[c_i + input_sizes_idx_0 * i];
          }
        }
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
            b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                x_other_lags_data[c_i + input_sizes_idx_0 * i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = b_input_sizes_idx_1;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = b_x->size[0] * b_x->size[1];
        for (i = 0; i < loop_ub; i++) {
          x_data[i] = b_x_data[i];
        }
        x_other_lags->size[0] = 0;
        x_other_lags->size[1] = 0;
      } else {
        double d;
        int c_loop_ub;
        signed char f_input_sizes_idx_1;
        d = (double)T - h;
        if (p + 1.0 > d) {
          c_input_sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &mb_emlrtDCI);
          }
          if (((int)(p + 1.0) < 1) ||
              ((int)(p + 1.0) > shock_series->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &hg_emlrtBCI);
          }
          c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > shock_series->size[0])) {
            rtDynamicBoundsError((int)d, 1, shock_series->size[0],
                                 &ig_emlrtBCI);
          }
          b_input_sizes_idx_1 = (int)d;
        }
        if (k < 1) {
          d_input_sizes_idx_1 = 0;
        } else {
          d_input_sizes_idx_1 = k;
        }
        c_b = ((double)T - p) - h;
        if (rtIsNaN(c_b)) {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          y_data = b_y->data;
          y_data[0] = rtNaN;
        } else if (c_b < 1.0) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = (int)(c_b - 1.0) + 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          y_data = b_y->data;
          loop_ub = (int)(c_b - 1.0);
          for (i = 0; i <= loop_ub; i++) {
            y_data[i] = (double)i + 1.0;
          }
        }
        if (!(c_b >= 0.0)) {
          rtNonNegativeError(c_b, &ab_emlrtDCI);
        }
        if (c_b != (int)floor(c_b)) {
          rtIntegerError(c_b, &bb_emlrtDCI);
        }
        input_sizes_idx_1 = b_y->size[1];
        loop_ub = F_0->size[0];
        F_0->size[0] = b_y->size[1];
        emxEnsureCapacity_real_T(F_0, loop_ub);
        F_0_data = F_0->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          F_0_data[i] = y_data[i];
        }
        repmat(F_0, trend, varargin_3);
        varargin_3_data = varargin_3->data;
        input_sizes_idx_0 = b_input_sizes_idx_1 - c_input_sizes_idx_1;
        b_b = ((input_sizes_idx_0 != 0) && (d_input_sizes_idx_1 != 0));
        if (b_b) {
          b_input_sizes_idx_1 = input_sizes_idx_0;
        } else if ((int)c_b != 0) {
          b_input_sizes_idx_1 = (int)c_b;
        } else if ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0)) {
          b_input_sizes_idx_1 = varargin_3->size[0];
        } else {
          if (input_sizes_idx_0 >= 0) {
            b_input_sizes_idx_1 = input_sizes_idx_0;
          } else {
            b_input_sizes_idx_1 = 0;
          }
          if ((int)c_b > b_input_sizes_idx_1) {
            b_input_sizes_idx_1 = (int)c_b;
          }
          if (varargin_3->size[0] > b_input_sizes_idx_1) {
            b_input_sizes_idx_1 = varargin_3->size[0];
          }
        }
        if ((input_sizes_idx_0 != b_input_sizes_idx_1) &&
            ((input_sizes_idx_0 != 0) && (d_input_sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if (((int)c_b != b_input_sizes_idx_1) && ((int)c_b != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((varargin_3->size[0] != b_input_sizes_idx_1) &&
            ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          e_input_sizes_idx_1 = (signed char)d_input_sizes_idx_1;
        } else {
          e_input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes || ((int)c_b != 0)) {
          f_input_sizes_idx_1 = 1;
        } else {
          f_input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes ||
            ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
          sizes_idx_1 = varargin_3->size[1];
        } else {
          sizes_idx_1 = 0;
        }
        loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
        b_shock_series->size[0] = input_sizes_idx_0;
        b_shock_series->size[1] = d_input_sizes_idx_1;
        emxEnsureCapacity_real_T(b_shock_series, loop_ub);
        F_0_data = b_shock_series->data;
        for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
          for (i = 0; i < input_sizes_idx_0; i++) {
            F_0_data[i + b_shock_series->size[0] * c_i] =
                shock_series_data[(c_input_sizes_idx_1 + i) +
                                  shock_series->size[0] * c_i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_input_sizes_idx_1;
        x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = e_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * i] =
                F_0_data[c_i + b_input_sizes_idx_1 * i];
          }
        }
        loop_ub = f_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * e_input_sizes_idx_1] = 1.0;
          }
        }
        for (i = 0; i < sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            x_data[c_i + x->size[0] * ((i + e_input_sizes_idx_1) +
                                       f_input_sizes_idx_1)] =
                varargin_3_data[c_i + b_input_sizes_idx_1 * i];
          }
        }
        /* mp shock, constant, time trend@ */
        b1 = !isequal(block_exogenous_controls);
        if (b1) {
          if (p + 1.0 > d) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &lb_emlrtDCI);
            }
            if (((int)(p + 1.0) < 1) ||
                ((int)(p + 1.0) > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &fg_emlrtBCI);
            }
            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                   &gg_emlrtBCI);
            }
            loop_ub = (int)d;
          }
          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            d_input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != 0) &&
                (block_exogenous_controls->size[1] != 0)) {
              d_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              d_input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_0 > x->size[0]) {
                d_input_sizes_idx_1 = input_sizes_idx_0;
              }
            }
          }
          if ((x->size[0] != d_input_sizes_idx_1) &&
              ((x->size[0] != 0) && (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          if ((input_sizes_idx_0 != d_input_sizes_idx_1) &&
              ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            c_input_sizes_idx_1 = x->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }
          if (empty_non_axis_sizes ||
              ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            e_input_sizes_idx_1 =
                (signed char)block_exogenous_controls->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }
          loop_ub = b_block_exogenous_controls->size[0] *
                    b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = input_sizes_idx_0;
          c_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] =
              block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_block_exogenous_controls, loop_ub);
          F_0_data = b_block_exogenous_controls->data;
          for (c_i = 0; c_i < c_loop_ub; c_i++) {
            for (i = 0; i < input_sizes_idx_0; i++) {
              F_0_data[i + b_block_exogenous_controls->size[0] * c_i] =
                  block_exogenous_controls_data
                      [(b_input_sizes_idx_1 + i) +
                       block_exogenous_controls->size[0] * c_i];
            }
          }
          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = d_input_sizes_idx_1;
          n_x = c_input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = n_x;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          b_x_data = b_x->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * i] =
                  x_data[c_i + d_input_sizes_idx_1 * i];
            }
          }
          loop_ub = e_input_sizes_idx_1;
          for (c_i = 0; c_i < loop_ub; c_i++) {
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              b_x_data[i + b_x->size[0] * (c_i + c_input_sizes_idx_1)] =
                  F_0_data[i + d_input_sizes_idx_1 * c_i];
            }
          }
          sizes_idx_0 = b_x->size[0];
          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = n_x;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = b_x_data[i];
          }
          if (ld == 1.0) {
            if (p + 1.0 > d) {
              d_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &kb_emlrtDCI);
              }
              if (((int)(p + 1.0) < 1) ||
                  ((int)(p + 1.0) > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &dg_emlrtBCI);
              }
              d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) ||
                  ((int)d > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError(
                    (int)d, 1, block_exogenous_controls->size[0], &eg_emlrtBCI);
              }
              b_input_sizes_idx_1 = (int)d;
            }
            if (p > d - 1.0) {
              input_sizes_idx_0 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &jb_emlrtDCI);
              }
              if (((int)p < 1) ||
                  ((int)p > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError(
                    (int)p, 1, block_exogenous_controls->size[0], &bg_emlrtBCI);
              }
              input_sizes_idx_0 = (int)p - 1;
              if (((int)(d - 1.0) < 1) ||
                  ((int)(d - 1.0) > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(d - 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &cg_emlrtBCI);
              }
              input_sizes_idx_1 = (int)(d - 1.0);
            }
            sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
            c_input_sizes_idx_1 = input_sizes_idx_1 - input_sizes_idx_0;
            if ((sizes_idx_1 != c_input_sizes_idx_1) &&
                ((sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
                                          &jb_emlrtECI);
            }
            c_b =
                (double)(x->size[1] - block_exogenous_controls->size[1]) + 1.0;
            if (c_b > x->size[1]) {
              b_loop_ub = 0;
              n_x = 0;
            } else {
              loop_ub = (int)c_b;
              if ((c_b < 1.0) || (loop_ub > n_x)) {
                rtDynamicBoundsError(loop_ub, 1, n_x, &yf_emlrtBCI);
              }
              b_loop_ub = loop_ub - 1;
              if (n_x < 1) {
                rtDynamicBoundsError(n_x, 1, n_x, &ag_emlrtBCI);
              }
            }
            if (sizes_idx_1 == c_input_sizes_idx_1) {
              loop_ub = r->size[0] * r->size[1];
              r->size[0] = sizes_idx_1;
              r->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(r, loop_ub);
              F_0_data = r->data;
              for (c_i = 0; c_i < c_loop_ub; c_i++) {
                for (i = 0; i < sizes_idx_1; i++) {
                  F_0_data[i + r->size[0] * c_i] =
                      block_exogenous_controls_data
                          [(d_input_sizes_idx_1 + i) +
                           block_exogenous_controls->size[0] * c_i] -
                      block_exogenous_controls_data
                          [(input_sizes_idx_0 + i) +
                           block_exogenous_controls->size[0] * c_i];
                }
              }
            } else {
              binary_expand_op_10(r, block_exogenous_controls,
                                  d_input_sizes_idx_1, b_input_sizes_idx_1,
                                  input_sizes_idx_0, input_sizes_idx_1);
              F_0_data = r->data;
            }
            result[0] = b_x->size[0];
            loop_ub = n_x - b_loop_ub;
            result[1] = loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &r->size[0], 2, &kb_emlrtECI);
            result[0] = b_x->size[0];
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < sizes_idx_0; c_i++) {
                x_data[c_i + x->size[0] * (b_loop_ub + i)] =
                    F_0_data[c_i + result[0] * i];
              }
            }
          }
        }
        for (j = 1.0; j <= p_max; j++) {
          double d2;
          d1 = (p + 1.0) - j;
          d2 = d - j;
          if (d1 > d2) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (d1 != (int)floor(d1)) {
              rtIntegerError(d1, &ib_emlrtDCI);
            }
            if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                   &wf_emlrtBCI);
            }
            b_input_sizes_idx_1 = (int)d1 - 1;
            if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                   &xf_emlrtBCI);
            }
            loop_ub = (int)d2;
          }
          if (N < 1) {
            rtDynamicBoundsError(1, 1, N, &ff_emlrtBCI);
          }
          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = x->size[0];
          } else {
            c_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
            if (c_input_sizes_idx_1 == 0) {
              c_input_sizes_idx_1 = x->size[0];
              if (x->size[0] < 0) {
                c_input_sizes_idx_1 = 0;
              }
            }
          }
          if ((x->size[0] != c_input_sizes_idx_1) &&
              ((x->size[0] != 0) && (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
              (input_sizes_idx_0 != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            input_sizes_idx_1 = x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }
          if (empty_non_axis_sizes || (input_sizes_idx_0 != 0)) {
            sizes_idx_1 = N;
          } else {
            sizes_idx_1 = 0;
          }
          loop_ub =
              b_endogenous_variables->size[0] * b_endogenous_variables->size[1];
          b_endogenous_variables->size[0] = input_sizes_idx_0;
          b_endogenous_variables->size[1] = N;
          emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
          F_0_data = b_endogenous_variables->data;
          for (c_i = 0; c_i < N; c_i++) {
            for (i = 0; i < input_sizes_idx_0; i++) {
              F_0_data[i + b_endogenous_variables->size[0] * c_i] =
                  endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                                            endogenous_variables->size[0] *
                                                c_i];
            }
          }
          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = c_input_sizes_idx_1;
          n_x = input_sizes_idx_1 + sizes_idx_1;
          b_x->size[1] = n_x;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          b_x_data = b_x->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * i] =
                  x_data[c_i + c_input_sizes_idx_1 * i];
            }
          }
          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                  F_0_data[c_i + c_input_sizes_idx_1 * i];
            }
          }
          sizes_idx_0 = b_x->size[0];
          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = n_x;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = b_x_data[i];
          }
          /* lags of output, inflation, and OCR */
          if (ld == 1.0) {
            if (d1 > d2) {
              d_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &hb_emlrtDCI);
              }
              if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                     &uf_emlrtBCI);
              }
              d_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                     &vf_emlrtBCI);
              }
              b_input_sizes_idx_1 = (int)d2;
            }
            c_b = p - j;
            d3 = (d - 1.0) - j;
            if (c_b > d3) {
              input_sizes_idx_0 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (c_b != (int)floor(c_b)) {
                rtIntegerError(c_b, &gb_emlrtDCI);
              }
              if (((int)c_b < 1) ||
                  ((int)c_b > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                     &sf_emlrtBCI);
              }
              input_sizes_idx_0 = (int)c_b - 1;
              if (((int)d3 < 1) || ((int)d3 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d3, 1, endogenous_variables->size[0],
                                     &tf_emlrtBCI);
              }
              input_sizes_idx_1 = (int)d3;
            }
            sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
            c_input_sizes_idx_1 = input_sizes_idx_1 - input_sizes_idx_0;
            if ((sizes_idx_1 != c_input_sizes_idx_1) &&
                ((sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
                                          &lb_emlrtECI);
            }
            loop_ub = (x->size[1] - N) + 1;
            if (loop_ub > x->size[1]) {
              b_loop_ub = 0;
              n_x = 0;
            } else {
              if ((loop_ub < 1) || (loop_ub > n_x)) {
                rtDynamicBoundsError(loop_ub, 1, n_x, &qf_emlrtBCI);
              }
              b_loop_ub = loop_ub - 1;
              if (n_x < 1) {
                rtDynamicBoundsError(n_x, 1, n_x, &rf_emlrtBCI);
              }
            }
            if (sizes_idx_1 == c_input_sizes_idx_1) {
              loop_ub = varargin_3->size[0] * varargin_3->size[1];
              varargin_3->size[0] = sizes_idx_1;
              varargin_3->size[1] = N;
              emxEnsureCapacity_real_T(varargin_3, loop_ub);
              varargin_3_data = varargin_3->data;
              for (c_i = 0; c_i < N; c_i++) {
                for (i = 0; i < sizes_idx_1; i++) {
                  varargin_3_data[i + varargin_3->size[0] * c_i] =
                      endogenous_variables_data[(d_input_sizes_idx_1 + i) +
                                                endogenous_variables->size[0] *
                                                    c_i] -
                      endogenous_variables_data[(input_sizes_idx_0 + i) +
                                                endogenous_variables->size[0] *
                                                    c_i];
                }
              }
            } else {
              binary_expand_op_120(varargin_3, endogenous_variables,
                                   d_input_sizes_idx_1, b_input_sizes_idx_1, N,
                                   input_sizes_idx_0, input_sizes_idx_1);
              varargin_3_data = varargin_3->data;
            }
            result[0] = b_x->size[0];
            loop_ub = n_x - b_loop_ub;
            result[1] = loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                 &mb_emlrtECI);
            result[0] = b_x->size[0];
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < sizes_idx_0; c_i++) {
                x_data[c_i + x->size[0] * (b_loop_ub + i)] =
                    varargin_3_data[c_i + result[0] * i];
              }
            }
          }
          if (b1) {
            if (d1 > d2) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &fb_emlrtDCI);
              }
              if (((int)d1 < 1) ||
                  ((int)d1 > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)d1, 1,
                                     block_exogenous_controls->size[0],
                                     &of_emlrtBCI);
              }
              b_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) ||
                  ((int)d2 > block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)d2, 1,
                                     block_exogenous_controls->size[0],
                                     &pf_emlrtBCI);
              }
              loop_ub = (int)d2;
            }
            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              d_input_sizes_idx_1 = b_x->size[0];
            } else {
              input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_0 != 0) &&
                  (block_exogenous_controls->size[1] != 0)) {
                d_input_sizes_idx_1 = input_sizes_idx_0;
              } else {
                d_input_sizes_idx_1 = b_x->size[0];
                if (input_sizes_idx_0 > b_x->size[0]) {
                  d_input_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }
            if ((x->size[0] != d_input_sizes_idx_1) &&
                ((x->size[0] != 0) && (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != d_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 =
                  (signed char)block_exogenous_controls->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            c_loop_ub = block_exogenous_controls->size[1];
            b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            varargin_3_data = b_irf_diff_store->data;
            for (c_i = 0; c_i < c_loop_ub; c_i++) {
              for (i = 0; i < input_sizes_idx_0; i++) {
                varargin_3_data[i + b_irf_diff_store->size[0] * c_i] =
                    block_exogenous_controls_data
                        [(b_input_sizes_idx_1 + i) +
                         block_exogenous_controls->size[0] * c_i];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = d_input_sizes_idx_1;
            n_x = c_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = n_x;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_data[c_i + d_input_sizes_idx_1 * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (c_i = 0; c_i < loop_ub; c_i++) {
              for (i = 0; i < d_input_sizes_idx_1; i++) {
                b_x_data[i + b_x->size[0] * (c_i + c_input_sizes_idx_1)] =
                    varargin_3_data[i + d_input_sizes_idx_1 * c_i];
              }
            }
            sizes_idx_0 = b_x->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = n_x;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_x_data[i];
            }
            if (ld == 1.0) {
              if (d1 > d2) {
                d_input_sizes_idx_1 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &eb_emlrtDCI);
                }
                if (((int)d1 < 1) ||
                    ((int)d1 > block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)d1, 1,
                                       block_exogenous_controls->size[0],
                                       &mf_emlrtBCI);
                }
                d_input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) ||
                    ((int)d2 > block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)d2, 1,
                                       block_exogenous_controls->size[0],
                                       &nf_emlrtBCI);
                }
                b_input_sizes_idx_1 = (int)d2;
              }
              c_b = p - j;
              d3 = (d - 1.0) - j;
              if (c_b > d3) {
                input_sizes_idx_0 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (c_b != (int)floor(c_b)) {
                  rtIntegerError(c_b, &db_emlrtDCI);
                }
                if (((int)c_b < 1) ||
                    ((int)c_b > block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &kf_emlrtBCI);
                }
                input_sizes_idx_0 = (int)c_b - 1;
                if (((int)d3 < 1) ||
                    ((int)d3 > block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)d3, 1,
                                       block_exogenous_controls->size[0],
                                       &lf_emlrtBCI);
                }
                input_sizes_idx_1 = (int)d3;
              }
              sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
              c_input_sizes_idx_1 = input_sizes_idx_1 - input_sizes_idx_0;
              if ((sizes_idx_1 != c_input_sizes_idx_1) &&
                  ((sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
                                            &nb_emlrtECI);
              }
              c_b = (double)(x->size[1] - block_exogenous_controls->size[1]) +
                    1.0;
              if (c_b > x->size[1]) {
                b_loop_ub = 0;
                n_x = 0;
              } else {
                loop_ub = (int)c_b;
                if ((c_b < 1.0) || (loop_ub > n_x)) {
                  rtDynamicBoundsError(loop_ub, 1, n_x, &if_emlrtBCI);
                }
                b_loop_ub = loop_ub - 1;
                if (n_x < 1) {
                  rtDynamicBoundsError(n_x, 1, n_x, &jf_emlrtBCI);
                }
              }
              if (sizes_idx_1 == c_input_sizes_idx_1) {
                loop_ub = varargin_3->size[0] * varargin_3->size[1];
                varargin_3->size[0] = sizes_idx_1;
                varargin_3->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(varargin_3, loop_ub);
                varargin_3_data = varargin_3->data;
                for (c_i = 0; c_i < c_loop_ub; c_i++) {
                  for (i = 0; i < sizes_idx_1; i++) {
                    varargin_3_data[i + varargin_3->size[0] * c_i] =
                        block_exogenous_controls_data
                            [(d_input_sizes_idx_1 + i) +
                             block_exogenous_controls->size[0] * c_i] -
                        block_exogenous_controls_data
                            [(input_sizes_idx_0 + i) +
                             block_exogenous_controls->size[0] * c_i];
                  }
                }
              } else {
                binary_expand_op_10(varargin_3, block_exogenous_controls,
                                    d_input_sizes_idx_1, b_input_sizes_idx_1,
                                    input_sizes_idx_0, input_sizes_idx_1);
                varargin_3_data = varargin_3->data;
              }
              result[0] = b_x->size[0];
              loop_ub = n_x - b_loop_ub;
              result[1] = loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                   &ob_emlrtECI);
              result[0] = b_x->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < sizes_idx_0; c_i++) {
                  x_data[c_i + x->size[0] * (b_loop_ub + i)] =
                      varargin_3_data[c_i + result[0] * i];
                }
              }
              /* was duplicated in a nested if ld==1 block here (harmless --
               * same value assigned twice) in the pre-merge file; collapsed to
               * a single assignment */
            }
          }
          if (leads == 1.0) {
            if (d1 > d2) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &cb_emlrtDCI);
              }
              if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
                rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                     &gf_emlrtBCI);
              }
              b_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > shock_series->size[0])) {
                rtDynamicBoundsError((int)d2, 1, shock_series->size[0],
                                     &hf_emlrtBCI);
              }
              loop_ub = (int)d2;
            }
            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
                c_input_sizes_idx_1 = input_sizes_idx_0;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (input_sizes_idx_0 > x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }
            if ((x->size[0] != c_input_sizes_idx_1) &&
                ((x->size[0] != 0) && (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }
            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }
            if (empty_non_axis_sizes ||
                ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            b_irf_diff_store->size[1] = k;
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            varargin_3_data = b_irf_diff_store->data;
            for (i = 0; i < k; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
                    shock_series_data[(b_input_sizes_idx_1 + c_i) +
                                      shock_series->size[0] * i];
              }
            }
            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            b_input_sizes_idx_1 = input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            b_x_data = b_x->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * i] =
                    x_data[c_i + c_input_sizes_idx_1 * i];
              }
            }
            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                    varargin_3_data[c_i + c_input_sizes_idx_1 * i];
              }
            }
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_x_data[i];
            }
          }
        }
      }
      n_x = x->size[1];
      d1 = (double)T - h;
      if (p + 1.0 > d1) {
        input_sizes_idx_0 = 0;
        loop_ub = 0;
      } else {
        if (p + 1.0 != (int)floor(p + 1.0)) {
          rtIntegerError(p + 1.0, &w_emlrtDCI);
        }
        if (((int)(p + 1.0) < 1) ||
            ((int)(p + 1.0) > regime_indicator->size[0])) {
          rtDynamicBoundsError((int)(p + 1.0), 1, regime_indicator->size[0],
                               &ye_emlrtBCI);
        }
        input_sizes_idx_0 = (int)(p + 1.0) - 1;
        if (((int)d1 < 1) || ((int)d1 > regime_indicator->size[0])) {
          rtDynamicBoundsError((int)d1, 1, regime_indicator->size[0],
                               &af_emlrtBCI);
        }
        loop_ub = (int)d1;
      }
      input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
      result[1] = input_sizes_idx_1;
      indexShapeCheck(regime_indicator->size[0], result);
      loop_ub = F_0->size[0];
      F_0->size[0] = input_sizes_idx_1;
      emxEnsureCapacity_real_T(F_0, loop_ub);
      F_0_data = F_0->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        F_0_data[i] =
            -logistic_gamma *
            (regime_indicator_data[input_sizes_idx_0 + i] - threshold_level);
      }
      b_exp(F_0);
      F_0_data = F_0->data;
      b_input_sizes_idx_1 = F_0->size[0];
      loop_ub = F_1->size[0];
      F_1->size[0] = F_0->size[0];
      emxEnsureCapacity_real_T(F_1, loop_ub);
      F_1_data = F_1->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        F_1_data[i] = F_0_data[i] + 1.0;
      }
      if (F_0->size[0] != F_1->size[0]) {
        g_rtErrorWithMessageID(r_emlrtRTEI.fName, r_emlrtRTEI.lineNo);
      }
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        F_0_data[i] /= F_1_data[i];
      }
      loop_ub = F_1->size[0];
      F_1->size[0] = F_0->size[0];
      emxEnsureCapacity_real_T(F_1, loop_ub);
      F_1_data = F_1->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        F_1_data[i] = 1.0 - F_0_data[i];
      }
      b_b = ((F_0->size[0] != x->size[0]) &&
             ((F_0->size[0] != 1) && (x->size[0] != 1)));
      if (b_b) {
        emlrtDimSizeImpxCheckR2021b(F_0->size[0], x->size[0], &eb_emlrtECI);
      }
      if (F_0->size[0] == x->size[0]) {
        loop_ub = varargin_3->size[0] * varargin_3->size[1];
        varargin_3->size[0] = F_0->size[0];
        varargin_3->size[1] = x->size[1];
        emxEnsureCapacity_real_T(varargin_3, loop_ub);
        varargin_3_data = varargin_3->data;
        for (i = 0; i < n_x; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            varargin_3_data[c_i + varargin_3->size[0] * i] =
                F_0_data[c_i] * x_data[c_i + x->size[0] * i];
          }
        }
      } else {
        binary_expand_op_44(varargin_3, F_0, x);
        varargin_3_data = varargin_3->data;
      }
      if (F_1->size[0] == x->size[0]) {
        loop_ub = varargin_2->size[0] * varargin_2->size[1];
        varargin_2->size[0] = F_0->size[0];
        input_sizes_idx_1 = x->size[1];
        varargin_2->size[1] = x->size[1];
        emxEnsureCapacity_real_T(varargin_2, loop_ub);
        y_data = varargin_2->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            y_data[c_i + varargin_2->size[0] * i] =
                F_1_data[c_i] * x_data[c_i + x->size[0] * i];
          }
        }
      } else {
        binary_expand_op_44(varargin_2, F_1, x);
        y_data = varargin_2->data;
      }
      b_b = ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0));
      if (b_b) {
        input_sizes_idx_0 = varargin_3->size[0];
      } else if ((varargin_2->size[0] != 0) && (varargin_2->size[1] != 0)) {
        input_sizes_idx_0 = varargin_2->size[0];
      } else {
        input_sizes_idx_0 = varargin_3->size[0];
        if (varargin_2->size[0] > varargin_3->size[0]) {
          input_sizes_idx_0 = varargin_2->size[0];
        }
      }
      if ((varargin_3->size[0] != input_sizes_idx_0) &&
          ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((varargin_2->size[0] != input_sizes_idx_0) &&
          ((varargin_2->size[0] != 0) && (varargin_2->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (input_sizes_idx_0 == 0);
      if (empty_non_axis_sizes || b_b) {
        d_input_sizes_idx_1 = varargin_3->size[1];
      } else {
        d_input_sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes ||
          ((varargin_2->size[0] != 0) && (varargin_2->size[1] != 0))) {
        sizes_idx_1 = varargin_2->size[1];
      } else {
        sizes_idx_1 = 0;
      }
      loop_ub = x->size[0] * x->size[1];
      x->size[0] = input_sizes_idx_0;
      x->size[1] = d_input_sizes_idx_1 + sizes_idx_1;
      emxEnsureCapacity_real_T(x, loop_ub);
      x_data = x->data;
      for (i = 0; i < d_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          x_data[c_i + x->size[0] * i] =
              varargin_3_data[c_i + input_sizes_idx_0 * i];
        }
      }
      for (i = 0; i < sizes_idx_1; i++) {
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          x_data[c_i + x->size[0] * (i + d_input_sizes_idx_1)] =
              y_data[c_i + input_sizes_idx_0 * i];
        }
      }
      if (leads == 1.0) {
        for (j = 1.0; j <= fmin(p_max, h); j++) {
          c_b = (p + 1.0) + j;
          d3 = d1 + j;
          if (c_b > d3) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (c_b != (int)floor(c_b)) {
              rtIntegerError(c_b, &p_emlrtDCI);
            }
            if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
              rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                   &id_emlrtBCI);
            }
            b_input_sizes_idx_1 = (int)c_b - 1;
            if (d3 != (int)d3) {
              rtIntegerError(d3, &q_emlrtDCI);
            }
            if (((int)d3 < 1) || ((int)d3 > shock_series->size[0])) {
              rtDynamicBoundsError((int)d3, 1, shock_series->size[0],
                                   &jd_emlrtBCI);
            }
            loop_ub = (int)d3;
          }
          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            d_input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
              d_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              d_input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_0 > x->size[0]) {
                d_input_sizes_idx_1 = input_sizes_idx_0;
              }
            }
          }
          if ((x->size[0] != d_input_sizes_idx_1) &&
              ((x->size[0] != 0) && (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          if ((input_sizes_idx_0 != d_input_sizes_idx_1) &&
              ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }
          empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            c_input_sizes_idx_1 = x->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }
          if (empty_non_axis_sizes ||
              ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0))) {
            e_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }
          loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
          b_shock_series->size[0] = input_sizes_idx_0;
          b_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(b_shock_series, loop_ub);
          F_0_data = b_shock_series->data;
          for (i = 0; i < k; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              F_0_data[c_i + b_shock_series->size[0] * i] =
                  shock_series_data[(b_input_sizes_idx_1 + c_i) +
                                    shock_series->size[0] * i];
            }
          }
          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = d_input_sizes_idx_1;
          b_input_sizes_idx_1 = c_input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          b_x_data = b_x->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * i] =
                  x_data[c_i + d_input_sizes_idx_1 * i];
            }
          }
          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
              b_x_data[c_i + b_x->size[0] * (i + c_input_sizes_idx_1)] =
                  F_0_data[c_i + d_input_sizes_idx_1 * i];
            }
          }
          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_input_sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = b_x_data[i];
          }
          /* leads of MP shocks */
        }
      }
      if (b_i > b_dummies_all->size[0]) {
        rtDynamicBoundsError(b_i, 1, b_dummies_all->size[0], &kd_emlrtBCI);
      }
      b1 = b_dummies_all_data[b_i - 1];
      if (b1) {
        d3 = (p + 1.0) + h;
        if (d3 > T) {
          b_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (d3 != (int)floor(d3)) {
            rtIntegerError(d3, &v_emlrtDCI);
          }
          if (((int)d3 < 1) || ((int)d3 > dummies_all->size[0])) {
            rtDynamicBoundsError((int)d3, 1, dummies_all->size[0],
                                 &we_emlrtBCI);
          }
          b_input_sizes_idx_1 = (int)d3 - 1;
          if ((T < 1) || (T > dummies_all->size[0])) {
            rtDynamicBoundsError(T, 1, dummies_all->size[0], &xe_emlrtBCI);
          }
          loop_ub = T;
        }
        if (b_i > dummy_eq_size[0]) {
          rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &ld_emlrtBCI);
        }
        input_sizes_idx_0 = dummy_eq_size[1];
        sizes_idx_1 = 0;
        input_sizes_idx_1 = 0;
        for (i = 0; i < input_sizes_idx_0; i++) {
          b_b = dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1];
          if (b_b) {
            sizes_idx_1++;
            b_tmp_data[input_sizes_idx_1] = (signed char)i;
            input_sizes_idx_1++;
          }
        }
        input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
        loop_ub = varargin_2->size[0] * varargin_2->size[1];
        varargin_2->size[0] = input_sizes_idx_0;
        varargin_2->size[1] = sizes_idx_1;
        emxEnsureCapacity_real_T(varargin_2, loop_ub);
        y_data = varargin_2->data;
        for (i = 0; i < sizes_idx_1; i++) {
          for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
            e_input_sizes_idx_1 = b_tmp_data[i];
            if ((e_input_sizes_idx_1 < 0) ||
                (e_input_sizes_idx_1 > dummies_all->size[1] - 1)) {
              rtDynamicBoundsError(e_input_sizes_idx_1, 0,
                                   dummies_all->size[1] - 1, &md_emlrtBCI);
            }
            y_data[c_i + varargin_2->size[0] * i] =
                dummies_all_data[(b_input_sizes_idx_1 + c_i) +
                                 dummies_all->size[0] * e_input_sizes_idx_1];
          }
        }
        b_b = ((x->size[0] != 0) && (x->size[1] != 0));
        if (b_b) {
          b_input_sizes_idx_1 = x->size[0];
        } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
          b_input_sizes_idx_1 = input_sizes_idx_0;
        } else {
          b_input_sizes_idx_1 = x->size[0];
          if (input_sizes_idx_0 > x->size[0]) {
            b_input_sizes_idx_1 = input_sizes_idx_0;
          }
        }
        if ((x->size[0] != b_input_sizes_idx_1) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((input_sizes_idx_0 != b_input_sizes_idx_1) &&
            ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          input_sizes_idx_1 = x->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }
        if (!empty_non_axis_sizes &&
            ((input_sizes_idx_0 == 0) || (sizes_idx_1 == 0))) {
          sizes_idx_1 = 0;
        }
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = b_input_sizes_idx_1;
        c_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
        b_x->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            b_x_data[i + b_x->size[0] * c_i] =
                x_data[i + b_input_sizes_idx_1 * c_i];
          }
        }
        for (c_i = 0; c_i < sizes_idx_1; c_i++) {
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            b_x_data[i + b_x->size[0] * (c_i + input_sizes_idx_1)] =
                y_data[i + b_input_sizes_idx_1 * c_i];
          }
        }
        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(x, loop_ub);
        x_data = x->data;
        loop_ub = b_x->size[0] * b_x->size[1];
        for (i = 0; i < loop_ub; i++) {
          x_data[i] = b_x_data[i];
        }
      }
      if (h > 0.0) {
        if (p + 1.0 > d1) {
          b_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &u_emlrtDCI);
          }
          if (((int)(p + 1.0) < 1) ||
              ((int)(p + 1.0) > shock_series->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &ue_emlrtBCI);
          }
          b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
            rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                 &ve_emlrtBCI);
          }
          loop_ub = (int)d1;
        }
        if (k < 1) {
          input_sizes_idx_1 = 0;
          c_input_sizes_idx_1 = 0;
        } else {
          input_sizes_idx_1 = k;
          if (bh->size[1] < 1) {
            rtDynamicBoundsError(1, 1, bh->size[1], &se_emlrtBCI);
          }
          if (k > bh->size[1]) {
            rtDynamicBoundsError(k, 1, bh->size[1], &te_emlrtBCI);
          }
          c_input_sizes_idx_1 = k;
        }
        b_b = (bh->size[0] < 1);
        if (b_b) {
          rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &nd_emlrtBCI);
        }
        tmp_size[0] = 1;
        tmp_size[1] = c_input_sizes_idx_1;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          tmp_data[i] = bh_data[(bh->size[0] + bh->size[0] * i) - 1];
        }
        input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
        loop_ub = varargin_3->size[0] * varargin_3->size[1];
        varargin_3->size[0] = input_sizes_idx_0;
        varargin_3->size[1] = input_sizes_idx_1;
        emxEnsureCapacity_real_T(varargin_3, loop_ub);
        varargin_3_data = varargin_3->data;
        for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
          for (i = 0; i < input_sizes_idx_0; i++) {
            varargin_3_data[i + varargin_3->size[0] * c_i] =
                shock_series_data[(b_input_sizes_idx_1 + i) +
                                  shock_series->size[0] * c_i];
          }
        }
        c_tmp_data.data = &tmp_data[0];
        c_tmp_data.size = &tmp_size[0];
        c_tmp_data.allocatedSize = 2;
        c_tmp_data.numDimensions = 2;
        c_tmp_data.canFreeData = false;
        d_dynamic_size_checks(varargin_3, &c_tmp_data, input_sizes_idx_1,
                              c_input_sizes_idx_1);
        c_tmp_data.data = &tmp_data[0];
        c_tmp_data.size = &tmp_size[0];
        c_tmp_data.allocatedSize = 2;
        c_tmp_data.numDimensions = 2;
        c_tmp_data.canFreeData = false;
        g_mtimes(varargin_3, &c_tmp_data, F_1);
        F_1_data = F_1->data;
        loop_ub = y->size[0];
        if ((y->size[0] != F_1->size[0]) &&
            ((y->size[0] != 1) && (F_1->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], F_1->size[0], &fb_emlrtECI);
        }
        if (y->size[0] == F_1->size[0]) {
          for (i = 0; i < loop_ub; i++) {
            b_y_data[i] -= F_1_data[i];
          }
        } else {
          b_minus(y, F_1);
          b_y_data = y->data;
        }
        /* subtract off level effect of MP shock to estimate change in parameter
         */
        if (p + 1.0 > d1) {
          input_sizes_idx_1 = 0;
          input_sizes_idx_0 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &t_emlrtDCI);
          }
          if (((int)(p + 1.0) < 1) ||
              ((int)(p + 1.0) > shock_series->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &qe_emlrtBCI);
          }
          input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
            rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                 &re_emlrtBCI);
          }
          input_sizes_idx_0 = (int)d1;
        }
        if (k < 1) {
          c_input_sizes_idx_1 = 0;
        } else {
          c_input_sizes_idx_1 = k;
        }
        loop_ub = k + k;
        if (k + 1 > loop_ub) {
          d_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (k + 1 > bh->size[1]) {
            rtDynamicBoundsError(k + 1, 1, bh->size[1], &oe_emlrtBCI);
          }
          d_input_sizes_idx_1 = k;
          if (loop_ub > bh->size[1]) {
            rtDynamicBoundsError(loop_ub, 1, bh->size[1], &pe_emlrtBCI);
          }
        }
        b_tmp_size[0] = 1;
        b_input_sizes_idx_1 = loop_ub - d_input_sizes_idx_1;
        b_tmp_size[1] = b_input_sizes_idx_1;
        for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
          d_tmp_data[c_i] = bh_data
              [(bh->size[0] + bh->size[0] * (d_input_sizes_idx_1 + c_i)) - 1];
        }
        input_sizes_idx_0 -= input_sizes_idx_1;
        loop_ub = varargin_3->size[0] * varargin_3->size[1];
        varargin_3->size[0] = input_sizes_idx_0;
        varargin_3->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(varargin_3, loop_ub);
        varargin_3_data = varargin_3->data;
        for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
          for (i = 0; i < input_sizes_idx_0; i++) {
            varargin_3_data[i + varargin_3->size[0] * c_i] =
                shock_series_data[(input_sizes_idx_1 + i) +
                                  shock_series->size[0] * c_i];
          }
        }
        c_tmp_data.data = &d_tmp_data[0];
        c_tmp_data.size = &b_tmp_size[0];
        c_tmp_data.allocatedSize = 4;
        c_tmp_data.numDimensions = 2;
        c_tmp_data.canFreeData = false;
        d_dynamic_size_checks(varargin_3, &c_tmp_data, c_input_sizes_idx_1,
                              b_input_sizes_idx_1);
        c_tmp_data.data = &d_tmp_data[0];
        c_tmp_data.size = &b_tmp_size[0];
        c_tmp_data.allocatedSize = 4;
        c_tmp_data.numDimensions = 2;
        c_tmp_data.canFreeData = false;
        g_mtimes(varargin_3, &c_tmp_data, F_1);
        F_1_data = F_1->data;
        loop_ub = y->size[0];
        if ((y->size[0] != F_1->size[0]) &&
            ((y->size[0] != 1) && (F_1->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], F_1->size[0], &gb_emlrtECI);
        }
        if (y->size[0] == F_1->size[0]) {
          for (i = 0; i < loop_ub; i++) {
            b_y_data[i] -= F_1_data[i];
          }
        } else {
          b_minus(y, F_1);
          b_y_data = y->data;
        }
      }
      if (x->size[0] > x->size[1]) {
        ols_fcn(y, x, b, F_0, F_1);
        F_0_data = b->data;
        neweywest_fcn(x, b, F_0, h, F_1);
        F_1_data = F_1->data;
      } else {
        /* more regressors than observations: coefficients as in ols_fcn,
         * standard errors undefined (MATLAB Coder: avoids the square root of a
         * negative variance) */
        dynamic_size_checks(x, x, x->size[0], x->size[0]);
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        b_x->size[1] = x->size[1];
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        loop_ub = x->size[0] * x->size[1] - 1;
        for (i = 0; i <= loop_ub; i++) {
          b_x_data[i] = x_data[i];
        }
        loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
        b_irf_diff_store->size[0] = x->size[0];
        b_irf_diff_store->size[1] = x->size[1];
        emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
        varargin_3_data = b_irf_diff_store->data;
        loop_ub = x->size[0] * x->size[1] - 1;
        for (i = 0; i <= loop_ub; i++) {
          varargin_3_data[i] = x_data[i];
        }
        mtimes(b_x, b_irf_diff_store, varargin_3);
        b_dynamic_size_checks(x, y, x->size[0], y->size[0]);
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        b_x->size[1] = x->size[1];
        emxEnsureCapacity_real_T(b_x, loop_ub);
        b_x_data = b_x->data;
        loop_ub = x->size[0] * x->size[1] - 1;
        for (i = 0; i <= loop_ub; i++) {
          b_x_data[i] = x_data[i];
        }
        loop_ub = F_0->size[0];
        F_0->size[0] = y->size[0];
        emxEnsureCapacity_real_T(F_0, loop_ub);
        F_0_data = F_0->data;
        loop_ub = y->size[0] - 1;
        for (i = 0; i <= loop_ub; i++) {
          F_0_data[i] = b_y_data[i];
        }
        b_mtimes(b_x, F_0, F_1);
        mldivide(varargin_3, F_1, b);
        F_0_data = b->data;
        input_sizes_idx_1 = x->size[1];
        loop_ub = F_1->size[0];
        F_1->size[0] = x->size[1];
        emxEnsureCapacity_real_T(F_1, loop_ub);
        F_1_data = F_1->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          F_1_data[i] = rtNaN;
        }
      }
      if (b_i > b_dummies_all->size[0]) {
        rtDynamicBoundsError(b_i, 1, b_dummies_all->size[0], &od_emlrtBCI);
      }
      if (b1) {
        bool c_dummy_eq_data[14];
        if (b_i > dummy_eq_size[0]) {
          rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &pd_emlrtBCI);
        }
        loop_ub = dummy_eq_size[1];
        result[1] = dummy_eq_size[1];
        for (i = 0; i < loop_ub; i++) {
          c_dummy_eq_data[i] = dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1];
        }
        loop_ub = intnnz(c_dummy_eq_data, result);
        c_b = (double)b->size[0] - (double)loop_ub;
        if (c_b < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &me_emlrtBCI);
          }
          if ((int)c_b > b->size[0]) {
            rtDynamicBoundsError((int)c_b, 1, b->size[0], &ne_emlrtBCI);
          }
          input_sizes_idx_1 = (int)c_b;
        }
        result[1] = input_sizes_idx_1;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_0 = b->size[0];
        b->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_real_T(b, input_sizes_idx_0);
        F_0_data = b->data;
        c_b = (double)F_1->size[0] - (double)loop_ub;
        if (c_b < 1.0) {
          loop_ub = 0;
        } else {
          if (F_1->size[0] < 1) {
            rtDynamicBoundsError(1, 1, F_1->size[0], &ke_emlrtBCI);
          }
          if ((int)c_b > F_1->size[0]) {
            rtDynamicBoundsError((int)c_b, 1, F_1->size[0], &le_emlrtBCI);
          }
          loop_ub = (int)c_b;
        }
        result[1] = loop_ub;
        indexShapeCheck(F_1->size[0], result);
        input_sizes_idx_1 = F_1->size[0];
        F_1->size[0] = loop_ub;
        emxEnsureCapacity_real_T(F_1, input_sizes_idx_1);
        F_1_data = F_1->data;
      }
      if ((leads == 1.0) && (h > 0.0)) {
        c_b = (double)k * fmin(p_max, h);
        d3 = (double)b->size[0] - c_b;
        if (d3 < 1.0) {
          loop_ub = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &ie_emlrtBCI);
          }
          if (d3 != (int)floor(d3)) {
            rtIntegerError(d3, &s_emlrtDCI);
          }
          if (((int)d3 < 1) || ((int)d3 > b->size[0])) {
            rtDynamicBoundsError((int)d3, 1, b->size[0], &je_emlrtBCI);
          }
          loop_ub = (int)d3;
        }
        result[1] = loop_ub;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_1 = b->size[0];
        b->size[0] = loop_ub;
        emxEnsureCapacity_real_T(b, input_sizes_idx_1);
        F_0_data = b->data;
        c_b = (double)F_1->size[0] - c_b;
        if (c_b < 1.0) {
          loop_ub = 0;
        } else {
          if (F_1->size[0] < 1) {
            rtDynamicBoundsError(1, 1, F_1->size[0], &ge_emlrtBCI);
          }
          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &r_emlrtDCI);
          }
          if (((int)c_b < 1) || ((int)c_b > F_1->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, F_1->size[0], &he_emlrtBCI);
          }
          loop_ub = (int)c_b;
        }
        result[1] = loop_ub;
        indexShapeCheck(F_1->size[0], result);
        input_sizes_idx_1 = F_1->size[0];
        F_1->size[0] = loop_ub;
        emxEnsureCapacity_real_T(F_1, input_sizes_idx_1);
        F_1_data = F_1->data;
      }
      if (k < 1) {
        b_input_sizes_idx_1 = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &ee_emlrtBCI);
        }
        if (k > b->size[0]) {
          rtDynamicBoundsError(k, 1, b->size[0], &fe_emlrtBCI);
        }
        b_input_sizes_idx_1 = k;
      }
      result[1] = b_input_sizes_idx_1;
      indexShapeCheck(b->size[0], result);
      u = (unsigned int)n_x + (unsigned int)k;
      if ((unsigned int)n_x + 1U > u) {
        input_sizes_idx_1 = 0;
        loop_ub = 0;
      } else {
        if (((int)((unsigned int)n_x + 1U) < 1) ||
            ((int)((unsigned int)n_x + 1U) > b->size[0])) {
          rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, b->size[0],
                               &ce_emlrtBCI);
        }
        input_sizes_idx_1 = n_x;
        if (((int)u < 1) || ((int)u > b->size[0])) {
          rtDynamicBoundsError((int)u, 1, b->size[0], &de_emlrtBCI);
        }
        loop_ub = (int)u;
      }
      c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
      result[1] = c_input_sizes_idx_1;
      indexShapeCheck(b->size[0], result);
      input_sizes_idx_0 = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      d_input_sizes_idx_1 = (b_input_sizes_idx_1 + loop_ub) - input_sizes_idx_1;
      b_y->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_y, input_sizes_idx_0);
      y_data = b_y->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        y_data[i] = F_0_data[i];
      }
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        y_data[i + b_input_sizes_idx_1] = F_0_data[input_sizes_idx_1 + i];
      }
      b_b = ((bh->size[0] != 0) && (bh->size[1] != 0));
      if (b_b) {
        d_input_sizes_idx_1 = bh->size[1];
      } else if (b_y->size[1] == 0) {
        d_input_sizes_idx_1 = bh->size[1];
      }
      if ((bh->size[1] != d_input_sizes_idx_1) &&
          ((bh->size[0] != 0) && (bh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((b_y->size[1] != d_input_sizes_idx_1) && (b_y->size[1] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        b_input_sizes_idx_1 = bh->size[0];
      } else {
        b_input_sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes || (b_y->size[1] != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }
      sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_0;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = sizes_idx_1;
      b_irf_diff_store->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
      varargin_3_data = b_irf_diff_store->data;
      for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          varargin_3_data[i + b_irf_diff_store->size[0] * c_i] =
              bh_data[i + b_input_sizes_idx_1 * c_i];
        }
      }
      for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
        for (i = 0; i < sizes_idx_0; i++) {
          varargin_3_data[b_input_sizes_idx_1 +
                          b_irf_diff_store->size[0] * c_i] =
              y_data[sizes_idx_0 * c_i];
        }
      }
      loop_ub = bh->size[0] * bh->size[1];
      bh->size[0] = sizes_idx_1;
      b_loop_ub = b_irf_diff_store->size[1];
      bh->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(bh, loop_ub);
      bh_data = bh->data;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (i = 0; i < loop_ub; i++) {
        bh_data[i] = varargin_3_data[i];
      }
      if (k < 1) {
        b_input_sizes_idx_1 = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &ae_emlrtBCI);
        }
        if (k > b->size[0]) {
          rtDynamicBoundsError(k, 1, b->size[0], &be_emlrtBCI);
        }
        b_input_sizes_idx_1 = k;
      }
      result[1] = b_input_sizes_idx_1;
      indexShapeCheck(b->size[0], result);
      if ((unsigned int)n_x + 1U > u) {
        input_sizes_idx_1 = 0;
        loop_ub = 0;
      } else {
        if (((int)((unsigned int)n_x + 1U) < 1) ||
            ((int)((unsigned int)n_x + 1U) > b->size[0])) {
          rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, b->size[0],
                               &xd_emlrtBCI);
        }
        input_sizes_idx_1 = n_x;
        if (((int)u < 1) || ((int)u > b->size[0])) {
          rtDynamicBoundsError((int)u, 1, b->size[0], &yd_emlrtBCI);
        }
        loop_ub = (int)u;
      }
      c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
      result[1] = c_input_sizes_idx_1;
      indexShapeCheck(b->size[0], result);
      input_sizes_idx_0 = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      d_input_sizes_idx_1 = (b_input_sizes_idx_1 + loop_ub) - input_sizes_idx_1;
      b_y->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_y, input_sizes_idx_0);
      y_data = b_y->data;
      for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
        y_data[c_i] = F_0_data[c_i];
      }
      for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
        y_data[c_i + b_input_sizes_idx_1] = F_0_data[input_sizes_idx_1 + c_i];
      }
      b_b = ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0));
      if (b_b) {
        d_input_sizes_idx_1 = bh_diff->size[1];
      } else if (b_y->size[1] == 0) {
        d_input_sizes_idx_1 = bh_diff->size[1];
      }
      if ((bh_diff->size[1] != d_input_sizes_idx_1) &&
          ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((b_y->size[1] != d_input_sizes_idx_1) && (b_y->size[1] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        b_input_sizes_idx_1 = bh_diff->size[0];
      } else {
        b_input_sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes || (b_y->size[1] != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }
      input_sizes_idx_0 = b_input_sizes_idx_1 + sizes_idx_0;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = input_sizes_idx_0;
      b_irf_diff_store->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
      varargin_3_data = b_irf_diff_store->data;
      for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
        for (i = 0; i < b_input_sizes_idx_1; i++) {
          varargin_3_data[i + b_irf_diff_store->size[0] * c_i] =
              bh_diff_data[i + b_input_sizes_idx_1 * c_i];
        }
      }
      for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
        for (i = 0; i < sizes_idx_0; i++) {
          varargin_3_data[b_input_sizes_idx_1 +
                          b_irf_diff_store->size[0] * c_i] =
              y_data[sizes_idx_0 * c_i];
        }
      }
      loop_ub = bh_diff->size[0] * bh_diff->size[1];
      bh_diff->size[0] = input_sizes_idx_0;
      bh_diff->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(bh_diff, loop_ub);
      bh_diff_data = bh_diff->data;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (i = 0; i < loop_ub; i++) {
        bh_diff_data[i] = varargin_3_data[i];
      }
      if (h > 0.0) {
        if ((bh->size[0] - 1 < 1) || (bh->size[0] - 1 > sizes_idx_1)) {
          rtDynamicBoundsError(bh->size[0] - 1, 1, sizes_idx_1, &qd_emlrtBCI);
        }
        if (input_sizes_idx_0 < 1) {
          rtDynamicBoundsError(input_sizes_idx_0, 1, input_sizes_idx_0,
                               &rd_emlrtBCI);
        }
        if ((b_loop_ub != b_irf_diff_store->size[1]) &&
            ((b_loop_ub != 1) && (b_irf_diff_store->size[1] != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_loop_ub, b_irf_diff_store->size[1],
                                      &hb_emlrtECI);
        }
        if (sizes_idx_1 < 1) {
          rtDynamicBoundsError(sizes_idx_1, 1, sizes_idx_1, &sd_emlrtBCI);
        }
        if (bh->size[1] == bh_diff->size[1]) {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = b_loop_ub;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          y_data = b_y->data;
          for (i = 0; i < b_loop_ub; i++) {
            y_data[i] =
                bh_data[(bh->size[0] + bh->size[0] * i) - 2] +
                bh_diff_data[(bh_diff->size[0] + bh_diff->size[0] * i) - 1];
          }
        } else {
          binary_expand_op_148(b_y, bh, bh_diff);
          y_data = b_y->data;
        }
        result[0] = 1;
        loop_ub = bh->size[1];
        result[1] = bh->size[1];
        rtSubAssignSizeCheck(&result[0], 2, &b_y->size[0], 2, &ib_emlrtECI);
        for (i = 0; i < loop_ub; i++) {
          bh_data[(bh->size[0] + bh->size[0] * i) - 1] = y_data[i];
        }
      }
      if (k < 1) {
        input_sizes_idx_0 = 0;
      } else {
        if (F_1->size[0] < 1) {
          rtDynamicBoundsError(1, 1, F_1->size[0], &vd_emlrtBCI);
        }
        if (k > F_1->size[0]) {
          rtDynamicBoundsError(k, 1, F_1->size[0], &wd_emlrtBCI);
        }
        input_sizes_idx_0 = k;
      }
      result[1] = input_sizes_idx_0;
      indexShapeCheck(F_1->size[0], result);
      if ((unsigned int)n_x + 1U > u) {
        n_x = 0;
        loop_ub = 0;
      } else {
        if (((int)((unsigned int)n_x + 1U) < 1) ||
            ((int)((unsigned int)n_x + 1U) > F_1->size[0])) {
          rtDynamicBoundsError((int)((unsigned int)n_x + 1U), 1, F_1->size[0],
                               &td_emlrtBCI);
        }
        if (((int)u < 1) || ((int)u > F_1->size[0])) {
          rtDynamicBoundsError((int)u, 1, F_1->size[0], &ud_emlrtBCI);
        }
        loop_ub = (int)u;
      }
      d_input_sizes_idx_1 = loop_ub - n_x;
      result[1] = d_input_sizes_idx_1;
      indexShapeCheck(F_1->size[0], result);
      input_sizes_idx_1 = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      c_input_sizes_idx_1 = (input_sizes_idx_0 + loop_ub) - n_x;
      b_y->size[1] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_y, input_sizes_idx_1);
      y_data = b_y->data;
      for (i = 0; i < input_sizes_idx_0; i++) {
        y_data[i] = F_1_data[i];
      }
      for (i = 0; i < d_input_sizes_idx_1; i++) {
        y_data[i + input_sizes_idx_0] = F_1_data[n_x + i];
      }
      b_b = ((seh->size[0] != 0) && (seh->size[1] != 0));
      if (b_b) {
        c_input_sizes_idx_1 = seh->size[1];
      } else if (b_y->size[1] == 0) {
        c_input_sizes_idx_1 = seh->size[1];
      }
      if ((seh->size[1] != c_input_sizes_idx_1) &&
          ((seh->size[0] != 0) && (seh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((b_y->size[1] != c_input_sizes_idx_1) && (b_y->size[1] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_0 = seh->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }
      if (empty_non_axis_sizes || (b_y->size[1] != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }
      b_input_sizes_idx_1 = input_sizes_idx_0 + sizes_idx_0;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = b_input_sizes_idx_1;
      b_irf_diff_store->size[1] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
      varargin_3_data = b_irf_diff_store->data;
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
              seh_data[c_i + input_sizes_idx_0 * i];
        }
      }
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < sizes_idx_0; c_i++) {
          varargin_3_data[input_sizes_idx_0 + b_irf_diff_store->size[0] * i] =
              y_data[sizes_idx_0 * i];
        }
      }
      loop_ub = seh->size[0] * seh->size[1];
      seh->size[0] = b_input_sizes_idx_1;
      seh->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(seh, loop_ub);
      seh_data = seh->data;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (i = 0; i < loop_ub; i++) {
        seh_data[i] = varargin_3_data[i];
      }
      b_b = ((prmtr_point_store->size[0] != 0) &&
             (prmtr_point_store->size[1] != 0));
      if (b_b) {
        c_input_sizes_idx_1 = prmtr_point_store->size[1];
      } else if (b->size[0] != 0) {
        c_input_sizes_idx_1 = b->size[0];
      } else {
        c_input_sizes_idx_1 = prmtr_point_store->size[1];
      }
      if ((prmtr_point_store->size[1] != c_input_sizes_idx_1) &&
          ((prmtr_point_store->size[0] != 0) &&
           (prmtr_point_store->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((b->size[0] != c_input_sizes_idx_1) && (b->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        d_input_sizes_idx_1 = prmtr_point_store->size[0];
      } else {
        d_input_sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes || (b->size[0] != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }
      loop_ub = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      input_sizes_idx_1 = b->size[0];
      b_y->size[1] = b->size[0];
      emxEnsureCapacity_real_T(b_y, loop_ub);
      y_data = b_y->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        y_data[i] = F_0_data[i];
      }
      b_input_sizes_idx_1 = d_input_sizes_idx_1 + sizes_idx_0;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = b_input_sizes_idx_1;
      b_irf_diff_store->size[1] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
      varargin_3_data = b_irf_diff_store->data;
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
          varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
              prmtr_point_store_data[c_i + d_input_sizes_idx_1 * i];
        }
      }
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < sizes_idx_0; c_i++) {
          varargin_3_data[d_input_sizes_idx_1 + b_irf_diff_store->size[0] * i] =
              y_data[sizes_idx_0 * i];
        }
      }
      loop_ub = prmtr_point_store->size[0] * prmtr_point_store->size[1];
      prmtr_point_store->size[0] = b_input_sizes_idx_1;
      prmtr_point_store->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(prmtr_point_store, loop_ub);
      prmtr_point_store_data = prmtr_point_store->data;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (i = 0; i < loop_ub; i++) {
        prmtr_point_store_data[i] = varargin_3_data[i];
      }
    }
    b_b = ((irf_diff_store->size[0] != 0) && (irf_diff_store->size[1] != 0));
    if (b_b) {
      b_input_sizes_idx_1 = irf_diff_store->size[0];
    } else if ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0)) {
      b_input_sizes_idx_1 = bh_diff->size[0];
    } else {
      b_input_sizes_idx_1 = irf_diff_store->size[0];
      if (bh_diff->size[0] > irf_diff_store->size[0]) {
        b_input_sizes_idx_1 = bh_diff->size[0];
      }
    }
    if ((irf_diff_store->size[0] != b_input_sizes_idx_1) &&
        ((irf_diff_store->size[0] != 0) && (irf_diff_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((bh_diff->size[0] != b_input_sizes_idx_1) &&
        ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b_b) {
      input_sizes_idx_1 = irf_diff_store->size[1];
    } else {
      input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes ||
        ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0))) {
      c_input_sizes_idx_1 = bh_diff->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = b_input_sizes_idx_1;
    d_input_sizes_idx_1 = input_sizes_idx_1 + c_input_sizes_idx_1;
    b_irf_diff_store->size[1] = d_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
    varargin_3_data = b_irf_diff_store->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
        varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
            irf_diff_store_data[c_i + b_input_sizes_idx_1 * i];
      }
    }
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
        varargin_3_data[c_i +
                        b_irf_diff_store->size[0] * (i + input_sizes_idx_1)] =
            bh_diff_data[c_i + b_input_sizes_idx_1 * i];
      }
    }
    loop_ub = irf_diff_store->size[0] * irf_diff_store->size[1];
    irf_diff_store->size[0] = b_irf_diff_store->size[0];
    irf_diff_store->size[1] = d_input_sizes_idx_1;
    emxEnsureCapacity_real_T(irf_diff_store, loop_ub);
    irf_diff_store_data = irf_diff_store->data;
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      irf_diff_store_data[i] = varargin_3_data[i];
    }
    b_b = ((se_store->size[0] != 0) && (se_store->size[1] != 0));
    if (b_b) {
      b_input_sizes_idx_1 = se_store->size[0];
    } else if ((seh->size[0] != 0) && (seh->size[1] != 0)) {
      b_input_sizes_idx_1 = seh->size[0];
    } else {
      b_input_sizes_idx_1 = se_store->size[0];
      if (seh->size[0] > se_store->size[0]) {
        b_input_sizes_idx_1 = seh->size[0];
      }
    }
    if ((se_store->size[0] != b_input_sizes_idx_1) &&
        ((se_store->size[0] != 0) && (se_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((seh->size[0] != b_input_sizes_idx_1) &&
        ((seh->size[0] != 0) && (seh->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b_b) {
      input_sizes_idx_1 = se_store->size[1];
    } else {
      input_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes || ((seh->size[0] != 0) && (seh->size[1] != 0))) {
      sizes_idx_1 = seh->size[1];
    } else {
      sizes_idx_1 = 0;
    }
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = b_input_sizes_idx_1;
    c_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
    b_irf_diff_store->size[1] = c_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
    varargin_3_data = b_irf_diff_store->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
        varargin_3_data[c_i + b_irf_diff_store->size[0] * i] =
            se_store_data[c_i + b_input_sizes_idx_1 * i];
      }
    }
    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
        varargin_3_data[c_i +
                        b_irf_diff_store->size[0] * (i + input_sizes_idx_1)] =
            seh_data[c_i + b_input_sizes_idx_1 * i];
      }
    }
    loop_ub = se_store->size[0] * se_store->size[1];
    se_store->size[0] = b_irf_diff_store->size[0];
    se_store->size[1] = c_input_sizes_idx_1;
    emxEnsureCapacity_real_T(se_store, loop_ub);
    se_store_data = se_store->data;
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      se_store_data[i] = varargin_3_data[i];
    }
    b_i++;
  }
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_block_exogenous_controls);
  emxFree_real_T(&b_shock_series);
  emxFree_real_T(&b_irf_diff_store);
  emxFree_boolean_T(&b_dummies_all);
  emxFree_real_T(&varargin_2);
  emxFree_real_T(&varargin_3);
  emxFree_real_T(&b_y);
  emxFree_real_T(&r);
  emxFree_real_T(&b);
  emxFree_real_T(&F_1);
  emxFree_real_T(&F_0);
  emxFree_real_T(&x);
  emxFree_real_T(&y);
  emxFree_real_T(&seh);
  emxFree_real_T(&bh_diff);
  emxFree_real_T(&bh);
  emxFree_real_T(&x_other_lags);
}

/* End of code generation (CLP_logistic_smoothing_diff_fcn.c) */
