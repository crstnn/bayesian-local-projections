/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * CLP_diff_fcn.c
 *
 * Code generation for function 'CLP_diff_fcn'
 *
 */

/* Include files */
#include "CLP_diff_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "CLP_fcn.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "eml_mtimes_helper.h"
#include "ifWhileCond.h"
#include "indexShapeCheck.h"
#include "length.h"
#include "neweywest_fcn.h"
#include "ols_fcn.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "tslscf_fcn.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Definitions */
void CLP_diff_fcn(const emxArray_real_T *endogenous_variables, const
                  emxArray_real_T *block_exogenous_controls, const
                  emxArray_real_T *shock_series, double l, const emxArray_real_T
                  *dummies1, const emxArray_real_T *dummies2, const double
                  norm_sign_data[], int norm_sign_size, double iv, double h_max,
                  double p, double ld, double leads, double ps, double trend,
                  emxArray_real_T *irf_diff_store, emxArray_real_T *se_store,
                  emxArray_real_T *prmtr_point_store, emxArray_real_T *b1)
{
  static rtBoundsCheckInfo ab_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 207,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 108,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 205,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo g_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 266,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 205,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo h_emlrtBCI = { 70,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 266,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 196,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo i_emlrtBCI = { 76,/* lineNo */
    "norm_sign",                       /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 196,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo j_emlrtBCI = { 76,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo k_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo l_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo m_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 269,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 194,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 271,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 194,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 271,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 189,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 263,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 235,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 189,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 263,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 235,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 262,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 153,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 262,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 175,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 153,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 248,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 175,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 150,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 248,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 172,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 150,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 187,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 247,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 172,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 211,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 187,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 247,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 163,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 211,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 163,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 207,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 163,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 65,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo b_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 165,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo c_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 165,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 159,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 159,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo emlrtDCI = { 76,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 100,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 221,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 221,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 235,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 89,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 153,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 118,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 118,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 263,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 262,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 211,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 134,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 207,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 134,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 207,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 108,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 205,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 84,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 196,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 84,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 196,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 82,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 194,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 189,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 189,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 187,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 175,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 63,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 172,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 63,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo b_emlrtECI = { 1,/* nDims */
    63,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo c_emlrtECI = { 1,/* nDims */
    76,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo d_emlrtECI = { 1,/* nDims */
    80,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo e_emlrtECI = { 1,/* nDims */
    84,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo f_emlrtECI = { -1,/* nDims */
    84,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo g_emlrtECI = { 1,/* nDims */
    91,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo h_emlrtECI = { -1,/* nDims */
    91,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo i_emlrtECI = { 1,/* nDims */
    102,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo j_emlrtECI = { -1,/* nDims */
    102,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo k_emlrtECI = { 1,/* nDims */
    134,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
    134,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo m_emlrtECI = { -1,/* nDims */
    269,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { 1,/* nDims */
    159,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { 1,/* nDims */
    235,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { 1,/* nDims */
    189,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { -1,/* nDims */
    189,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo r_emlrtECI = { 1,/* nDims */
    196,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo s_emlrtECI = { -1,/* nDims */
    196,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo t_emlrtECI = { 1,/* nDims */
    207,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo u_emlrtECI = { -1,/* nDims */
    207,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  emxArray_boolean_T *b_block_exogenous_controls;
  emxArray_boolean_T *b_shock_series;
  emxArray_boolean_T *r;
  emxArray_real_T *a;
  emxArray_real_T *b;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irf_diff_store;
  emxArray_real_T *b_x;
  emxArray_real_T *b_y;
  emxArray_real_T *bh;
  emxArray_real_T *bh_diff;
  emxArray_real_T *c_block_exogenous_controls;
  emxArray_real_T *c_shock_series;
  emxArray_real_T *c_x;
  emxArray_real_T *d_shock_series;
  emxArray_real_T *instrumented_variables;
  emxArray_real_T *r1;
  emxArray_real_T *se;
  emxArray_real_T *seh;
  emxArray_real_T *u;
  emxArray_real_T *varargin_1;
  emxArray_real_T *x;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *y;
  emxArray_real_T *z;
  double dv[2];
  const double *block_exogenous_controls_data;
  const double *endogenous_variables_data;
  const double *shock_series_data;
  double group_size;
  double h;
  double j;
  double p_max;
  double *b_data;
  double *b_irf_diff_store_data;
  double *b_x_data;
  double *b_y_data;
  double *bh_data;
  double *bh_diff_data;
  double *instrumented_variables_data;
  double *irf_diff_store_data;
  double *prmtr_point_store_data;
  double *se_store_data;
  double *seh_data;
  double *u_data;
  double *x_data;
  double *x_other_lags_data;
  double *y_data;
  double *z_data;
  int bh_size[2];
  int result[2];
  int N;
  int T;
  int b_i;
  int i;
  int i1;
  int k;
  int m;
  bool *b_shock_series_data;
  prmtr_point_store_data = prmtr_point_store->data;
  se_store_data = se_store->data;
  irf_diff_store_data = irf_diff_store->data;
  shock_series_data = shock_series->data;
  block_exogenous_controls_data = block_exogenous_controls->data;
  endogenous_variables_data = endogenous_variables->data;

  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Calculates classical local projection estimates of changes in IRFs */
  /*  */
  /*  INPUTS */
  /*  */
  /* endogenous_variables     Endogenous variables to project */
  /* controls                 Other variables to include as controls */
  /* block_exogenous_controls Other variables to include as controls, including contemporaneous */
  /* shock_series             Shock or instrument */
  /* l                        Number of shocks or instrumented series */
  /* dummies1                 Dummy variables for ZLB */
  /* dummies2                 Dummy variables for Covid */
  /* norm_sign                Normalization of sign of shock(s) */
  /* iv                       iv=1 means conduct IV instead of OLS */
  /* h_max                    maximum horizon to consider for IRFs */
  /* p                        # of lags of controls to include */
  /* ld                       ld=1 means long difference specification */
  /* nw                       nw=1 means calculate Newey West standard errors, otherwise standard OLS or IV */
  /* ps                       ps=1 selects the Piger-Stockwell (2025) specification for the non-IV/OLS regressors below: only the response variable's own lags are first-differenced when ld=1 (other variables' lags enter in levels, in a separate trailing block), and controls/block-exogenous-control lags are left in levels rather than differenced. Only the iv==0 branch differs by ps -- the iv==1 (control-function 2SLS) branch is identical either way, so it is shared/unconditional below. */
  /*  */
  /* trend                    (optional, default 1) 1 includes a linear time trend with the intercept; 0 drops it */
  /*  */
  /*  OUTPUTS */
  /* irf_diff_store           Estimated changes in impulse responses from horizon 0 to hmax */
  /* se_store                 Standard errors for estimated IRFs */
  /* pmrtr_point_store        vector of point estimates for all regression parameters */
  /* MATLAB Coder: arrays grown in loops (no effect in MATLAB) */
  /* 1=IV, 2=2SLS, 3=2SLSCF */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  N = endogenous_variables->size[1];

  /* number of endogenous variables */
  k = shock_series->size[1];

  /* number of shocks series */
  group_size = (double)shock_series->size[1] / l;

  /* number of instrument columns grouped per instrumented variable/side -- 1 unless l is set below k (e.g. l=2 with several instruments per sign); see the matching definition in BLP_gibbs_linear_core.m */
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

  /*  to store the lags of other variables (not the response variable) in levels following Piger and Stockwell(2025) -- only populated/used when ps==1 */
  b1->size[0] = 0;
  b1->size[1] = 0;
  i = 1;

  /* indicator for LHS variable */
  emxInit_real_T(&bh, 2);
  bh_data = bh->data;
  emxInit_real_T(&bh_diff, 2);
  bh_diff_data = bh_diff->data;
  emxInit_real_T(&seh, 2);
  seh_data = seh->data;
  emxInit_real_T(&y, 1);
  emxInit_real_T(&instrumented_variables, 2);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&z, 2);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&u, 1);
  emxInit_real_T(&se, 1);
  emxInit_boolean_T(&r, 1);
  emxInit_real_T(&r1, 2);
  emxInit_real_T(&b_y, 2);
  y_data = b_y->data;
  emxInit_real_T(&varargin_1, 2);
  emxInit_real_T(&a, 2);
  emxInit_real_T(&b_irf_diff_store, 2);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_boolean_T(&b_block_exogenous_controls, 2);
  emxInit_real_T(&d_shock_series, 2);
  emxInit_real_T(&c_block_exogenous_controls, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&c_x, 2);
  while (i <= N) {
    int b_input_sizes_idx_1;
    int input_sizes_idx_1;
    int scalarLB;
    int sizes_idx_1;
    int vectorUB;
    signed char c_input_sizes_idx_1;
    bool b_empty_non_axis_sizes;
    bool empty_non_axis_sizes;
    bh->size[0] = 0;
    bh->size[1] = 0;
    bh_diff->size[0] = 0;
    bh_diff->size[1] = 0;
    seh->size[0] = 0;
    seh->size[1] = 0;

    /* horizon for LP */
    for (h = 0.0; h <= h_max; h++) {
      double b_bh_data[2];
      double b_b;
      double norm_sign;
      int d_input_sizes_idx_1;
      int e_input_sizes_idx_1;
      p = p_max;

      /* reset back to original p if changed for long differences */
      if (ld == 1.0) {
        p = p_max + 1.0;
        norm_sign = ((p_max + 1.0) + 1.0) + h;
        if (norm_sign > T) {
          b_input_sizes_idx_1 = 0;
          scalarLB = 0;
        } else {
          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &yb_emlrtDCI);
          }

          if (((int)norm_sign < 1) || ((int)norm_sign >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, endogenous_variables->size[0],
                                 &cf_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)norm_sign - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &df_emlrtBCI);
          }

          scalarLB = T;
        }

        norm_sign = ((double)T - h) - 1.0;
        if (((p_max + 1.0) + 1.0) - 1.0 > norm_sign) {
          sizes_idx_1 = 0;
          vectorUB = 0;
        } else {
          if (((p_max + 1.0) + 1.0) - 1.0 != (int)floor(((p_max + 1.0) + 1.0) -
               1.0)) {
            rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &xb_emlrtDCI);
          }

          if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) || ((int)(((p_max + 1.0)
                 + 1.0) - 1.0) > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &af_emlrtBCI);
          }

          sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
          if (((int)norm_sign < 1) || ((int)norm_sign >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, endogenous_variables->size[0],
                                 &bf_emlrtBCI);
          }

          vectorUB = (int)norm_sign;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &g_emlrtBCI);
        }

        d_input_sizes_idx_1 = scalarLB - b_input_sizes_idx_1;
        input_sizes_idx_1 = vectorUB - sizes_idx_1;
        if ((d_input_sizes_idx_1 != input_sizes_idx_1) && ((d_input_sizes_idx_1
              != 1) && (input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, input_sizes_idx_1,
            &b_emlrtECI);
        }

        if (d_input_sizes_idx_1 == input_sizes_idx_1) {
          scalarLB = y->size[0];
          y->size[0] = d_input_sizes_idx_1;
          emxEnsureCapacity_real_T(y, scalarLB);
          b_y_data = y->data;
          scalarLB = (d_input_sizes_idx_1 / 2) << 1;
          vectorUB = scalarLB - 2;
          for (b_i = 0; b_i <= vectorUB; b_i += 2) {
            _mm_storeu_pd(&b_y_data[b_i], _mm_sub_pd(_mm_loadu_pd
              (&endogenous_variables_data[(b_input_sizes_idx_1 + b_i) +
               endogenous_variables->size[0] * (i - 1)]), _mm_loadu_pd
              (&endogenous_variables_data[(sizes_idx_1 + b_i) +
               endogenous_variables->size[0] * (i - 1)])));
          }

          for (b_i = scalarLB; b_i < d_input_sizes_idx_1; b_i++) {
            b_y_data[b_i] = endogenous_variables_data[(b_input_sizes_idx_1 + b_i)
              + endogenous_variables->size[0] * (i - 1)] -
              endogenous_variables_data[(sizes_idx_1 + b_i) +
              endogenous_variables->size[0] * (i - 1)];
          }
        } else {
          binary_expand_op_5(y, endogenous_variables, b_input_sizes_idx_1,
                             scalarLB, i, sizes_idx_1, vectorUB);
          b_y_data = y->data;
        }
      } else {
        norm_sign = (p_max + 1.0) + h;
        if (norm_sign > T) {
          input_sizes_idx_1 = 0;
          scalarLB = 0;
        } else {
          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &ac_emlrtDCI);
          }

          if (((int)norm_sign < 1) || ((int)norm_sign >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, endogenous_variables->size[0],
                                 &ff_emlrtBCI);
          }

          input_sizes_idx_1 = (int)norm_sign - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &gf_emlrtBCI);
          }

          scalarLB = T;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &ef_emlrtBCI);
        }

        vectorUB = scalarLB - input_sizes_idx_1;
        scalarLB = y->size[0];
        y->size[0] = vectorUB;
        emxEnsureCapacity_real_T(y, scalarLB);
        b_y_data = y->data;
        for (b_i = 0; b_i < vectorUB; b_i++) {
          b_y_data[b_i] = endogenous_variables_data[(input_sizes_idx_1 + b_i) +
            endogenous_variables->size[0] * (i - 1)];
        }
      }

      if (iv == 1.0) {
        __m128d r2;
        __m128d r3;
        double d;
        int b_loop_ub;
        int b_result;
        int c_loop_ub;
        int d_loop_ub;
        int e_loop_ub;
        int f_loop_ub;
        int loop_ub;
        if (N < 1) {
          rtDynamicBoundsError(1, 1, N, &h_emlrtBCI);
        }

        norm_sign = norm_sign_data[0];
        loop_ub = endogenous_variables->size[0];
        scalarLB = b->size[0];
        b->size[0] = endogenous_variables->size[0];
        emxEnsureCapacity_real_T(b, scalarLB);
        b_data = b->data;
        e_input_sizes_idx_1 = (endogenous_variables->size[0] / 2) << 1;
        scalarLB = e_input_sizes_idx_1 - 2;
        for (b_i = 0; b_i <= scalarLB; b_i += 2) {
          _mm_storeu_pd(&b_data[b_i], _mm_mul_pd(_mm_set1_pd(norm_sign),
            _mm_loadu_pd(&endogenous_variables_data[b_i])));
        }

        for (b_i = e_input_sizes_idx_1; b_i < loop_ub; b_i++) {
          b_data[b_i] = norm_sign * endogenous_variables_data[b_i];
        }

        scalarLB = b->size[0];
        vectorUB = instrumented_variables->size[0] *
          instrumented_variables->size[1];
        instrumented_variables->size[0] = b->size[0];
        instrumented_variables->size[1] = 1;
        emxEnsureCapacity_real_T(instrumented_variables, vectorUB);
        instrumented_variables_data = instrumented_variables->data;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          instrumented_variables_data[b_i] = b_data[b_i];
        }

        if (l > 1.0) {
          instrumented_variables->size[0] = 0;
          instrumented_variables->size[1] = 1;
          b_input_sizes_idx_1 = e_input_sizes_idx_1 - 2;
          for (m = 0; m < 2; m++) {
            norm_sign = (((double)m + 1.0) - 1.0) * group_size + 1.0;
            b_b = ((double)m + 1.0) * group_size;
            if (b_b < norm_sign) {
              b_y->size[0] = 1;
              b_y->size[1] = 0;
            } else if (floor(norm_sign) == norm_sign) {
              scalarLB = b_y->size[0] * b_y->size[1];
              b_y->size[0] = 1;
              input_sizes_idx_1 = (int)(b_b - norm_sign);
              b_y->size[1] = input_sizes_idx_1 + 1;
              emxEnsureCapacity_real_T(b_y, scalarLB);
              y_data = b_y->data;
              scalarLB = ((input_sizes_idx_1 + 1) / 2) << 1;
              vectorUB = scalarLB - 2;
              for (b_i = 0; b_i <= vectorUB; b_i += 2) {
                dv[0] = b_i;
                dv[1] = b_i + 1;
                r2 = _mm_loadu_pd(&dv[0]);
                _mm_storeu_pd(&y_data[b_i], _mm_add_pd(_mm_set1_pd(norm_sign),
                  r2));
              }

              for (b_i = scalarLB; b_i <= input_sizes_idx_1; b_i++) {
                y_data[b_i] = norm_sign + (double)b_i;
              }
            } else {
              eml_float_colon(norm_sign, b_b, b_y);
              y_data = b_y->data;
            }

            /* side m's own group of instrument columns within shock_series */
            if (m + 1 > norm_sign_size) {
              rtDynamicBoundsError(m + 1, 1, norm_sign_size, &i_emlrtBCI);
            }

            norm_sign = norm_sign_data[m];
            scalarLB = b->size[0];
            b->size[0] = loop_ub;
            emxEnsureCapacity_real_T(b, scalarLB);
            b_data = b->data;
            for (b_i = 0; b_i <= b_input_sizes_idx_1; b_i += 2) {
              _mm_storeu_pd(&b_data[b_i], _mm_mul_pd(_mm_set1_pd(norm_sign),
                _mm_loadu_pd(&endogenous_variables_data[b_i])));
            }

            for (b_i = e_input_sizes_idx_1; b_i < loop_ub; b_i++) {
              b_data[b_i] = norm_sign * endogenous_variables_data[b_i];
            }

            vectorUB = shock_series->size[0];
            scalarLB = b_shock_series->size[0] * b_shock_series->size[1];
            b_shock_series->size[0] = shock_series->size[0];
            input_sizes_idx_1 = b_y->size[1];
            b_shock_series->size[1] = b_y->size[1];
            emxEnsureCapacity_boolean_T(b_shock_series, scalarLB);
            b_shock_series_data = b_shock_series->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                if (y_data[b_i] != (int)floor(y_data[b_i])) {
                  rtIntegerError(y_data[b_i], &emlrtDCI);
                }

                scalarLB = (int)y_data[b_i];
                if ((scalarLB < 1) || (scalarLB > k)) {
                  rtDynamicBoundsError(scalarLB, 1, k, &j_emlrtBCI);
                }

                b_shock_series_data[i1 + b_shock_series->size[0] * b_i] =
                  (shock_series_data[i1 + shock_series->size[0] * (scalarLB - 1)]
                   > 0.0);
              }
            }

            b_any(b_shock_series, r);
            b_shock_series_data = r->data;
            input_sizes_idx_1 = b->size[0];
            if ((b->size[0] != r->size[0]) && ((b->size[0] != 1) && (r->size[0]
                  != 1))) {
              emlrtDimSizeImpxCheckR2021b(b->size[0], r->size[0], &c_emlrtECI);
            }

            if (b->size[0] == r->size[0]) {
              for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                b_data[i1] *= (double)b_shock_series_data[i1];
              }
            } else {
              binary_expand_op(b, r);
              b_data = b->data;
            }

            empty_non_axis_sizes = ((instrumented_variables->size[0] != 0) &&
              (instrumented_variables->size[1] != 0));
            if (empty_non_axis_sizes) {
              vectorUB = instrumented_variables->size[0];
            } else if (b->size[0] != 0) {
              vectorUB = b->size[0];
            } else {
              vectorUB = instrumented_variables->size[0];
            }

            if ((instrumented_variables->size[0] != vectorUB) &&
                ((instrumented_variables->size[0] != 0) &&
                 (instrumented_variables->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b->size[0] != vectorUB) && (b->size[0] != 0)) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (vectorUB == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              input_sizes_idx_1 = instrumented_variables->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || (b->size[0] != 0)) {
              sizes_idx_1 = 1;
            } else {
              sizes_idx_1 = 0;
            }

            scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = vectorUB;
            d_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
            b_irf_diff_store->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                  instrumented_variables_data[i1 + vectorUB * b_i];
              }
            }

            for (b_i = 0; b_i < sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] *
                  input_sizes_idx_1] = b_data[i1];
              }
            }

            scalarLB = instrumented_variables->size[0] *
              instrumented_variables->size[1];
            instrumented_variables->size[0] = b_irf_diff_store->size[0];
            instrumented_variables->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(instrumented_variables, scalarLB);
            instrumented_variables_data = instrumented_variables->data;
            scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              instrumented_variables_data[b_i] = b_irf_diff_store_data[b_i];
            }

            /* any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times */
          }
        }

        d = (double)T - h;
        if (p + 1.0 > d) {
          b_result = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &u_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, instrumented_variables->
                                 size[0], &qc_emlrtBCI);
          }

          b_result = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)d, 1, instrumented_variables->size[0],
                                 &rc_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)d;
        }

        if (p > d - 1.0) {
          b_loop_ub = 0;
          sizes_idx_1 = 0;
        } else {
          if (p != (int)floor(p)) {
            rtIntegerError(p, &t_emlrtDCI);
          }

          if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                 &oc_emlrtBCI);
          }

          b_loop_ub = (int)p - 1;
          if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(d - 1.0), 1, instrumented_variables->
                                 size[0], &pc_emlrtBCI);
          }

          sizes_idx_1 = (int)(d - 1.0);
        }

        e_input_sizes_idx_1 = b_input_sizes_idx_1 - b_result;
        d_input_sizes_idx_1 = sizes_idx_1 - b_loop_ub;
        if ((e_input_sizes_idx_1 != d_input_sizes_idx_1) &&
            ((e_input_sizes_idx_1 != 1) && (d_input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1, d_input_sizes_idx_1,
            &d_emlrtECI);
        }

        norm_sign = ((double)T - p) - h;
        if (norm_sign < 1.0) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else {
          scalarLB = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = (int)(norm_sign - 1.0) + 1;
          emxEnsureCapacity_real_T(b_y, scalarLB);
          y_data = b_y->data;
          scalarLB = (int)(norm_sign - 1.0);
          vectorUB = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
          input_sizes_idx_1 = vectorUB - 2;
          for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
            dv[0] = b_i;
            dv[1] = b_i + 1;
            r2 = _mm_loadu_pd(&dv[0]);
            _mm_storeu_pd(&y_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
          }

          for (b_i = vectorUB; b_i <= scalarLB; b_i++) {
            y_data[b_i] = (double)b_i + 1.0;
          }
        }

        if (e_input_sizes_idx_1 == d_input_sizes_idx_1) {
          scalarLB = varargin_1->size[0] * varargin_1->size[1];
          varargin_1->size[0] = e_input_sizes_idx_1;
          input_sizes_idx_1 = instrumented_variables->size[1];
          varargin_1->size[1] = instrumented_variables->size[1];
          emxEnsureCapacity_real_T(varargin_1, scalarLB);
          b_data = varargin_1->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            scalarLB = (e_input_sizes_idx_1 / 2) << 1;
            vectorUB = scalarLB - 2;
            for (i1 = 0; i1 <= vectorUB; i1 += 2) {
              r2 = _mm_loadu_pd(&instrumented_variables_data[(b_result + i1) +
                                instrumented_variables->size[0] * b_i]);
              r3 = _mm_loadu_pd(&instrumented_variables_data[(b_loop_ub + i1) +
                                instrumented_variables->size[0] * b_i]);
              _mm_storeu_pd(&b_data[i1 + varargin_1->size[0] * b_i], _mm_sub_pd
                            (r2, r3));
            }

            for (i1 = scalarLB; i1 < e_input_sizes_idx_1; i1++) {
              b_data[i1 + varargin_1->size[0] * b_i] =
                instrumented_variables_data[(b_result + i1) +
                instrumented_variables->size[0] * b_i] -
                instrumented_variables_data[(b_loop_ub + i1) +
                instrumented_variables->size[0] * b_i];
            }
          }
        } else {
          binary_expand_op_1(varargin_1, instrumented_variables, b_result,
                             b_input_sizes_idx_1, b_loop_ub, sizes_idx_1);
          b_data = varargin_1->data;
        }

        if (!(norm_sign >= 0.0)) {
          rtNonNegativeError(norm_sign, &b_emlrtDCI);
        }

        if (norm_sign != (int)floor(norm_sign)) {
          rtIntegerError(norm_sign, &c_emlrtDCI);
        }

        vectorUB = b_y->size[1];
        scalarLB = u->size[0];
        u->size[0] = b_y->size[1];
        emxEnsureCapacity_real_T(u, scalarLB);
        u_data = u->data;
        for (b_i = 0; b_i < vectorUB; b_i++) {
          u_data[b_i] = y_data[b_i];
        }

        repmat(u, trend, z);
        z_data = z->data;
        empty_non_axis_sizes = ((varargin_1->size[0] != 0) && (varargin_1->size
          [1] != 0));
        if (empty_non_axis_sizes) {
          vectorUB = varargin_1->size[0];
        } else if ((int)norm_sign != 0) {
          vectorUB = (int)norm_sign;
        } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
          vectorUB = z->size[0];
        } else {
          vectorUB = varargin_1->size[0];
          if ((int)norm_sign > varargin_1->size[0]) {
            vectorUB = (int)norm_sign;
          }

          if (z->size[0] > vectorUB) {
            vectorUB = z->size[0];
          }
        }

        if ((varargin_1->size[0] != vectorUB) && ((varargin_1->size[0] != 0) &&
             (varargin_1->size[1] != 0))) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if (((int)norm_sign != vectorUB) && ((int)norm_sign != 0)) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((z->size[0] != vectorUB) && ((z->size[0] != 0) && (z->size[1] != 0)))
        {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        b_empty_non_axis_sizes = (vectorUB == 0);
        if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
          input_sizes_idx_1 = varargin_1->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }

        if (b_empty_non_axis_sizes || ((int)norm_sign != 0)) {
          c_input_sizes_idx_1 = 1;
        } else {
          c_input_sizes_idx_1 = 0;
        }

        if (b_empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0)))
        {
          sizes_idx_1 = z->size[1];
        } else {
          sizes_idx_1 = 0;
        }

        scalarLB = x->size[0] * x->size[1];
        x->size[0] = vectorUB;
        x->size[1] = (input_sizes_idx_1 + c_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, scalarLB);
        x_data = x->data;
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < vectorUB; i1++) {
            x_data[i1 + x->size[0] * b_i] = b_data[i1 + vectorUB * b_i];
          }
        }

        scalarLB = c_input_sizes_idx_1;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          for (i1 = 0; i1 < vectorUB; i1++) {
            x_data[i1 + x->size[0] * input_sizes_idx_1] = 1.0;
          }
        }

        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < vectorUB; i1++) {
            x_data[i1 + x->size[0] * ((b_i + input_sizes_idx_1) +
              c_input_sizes_idx_1)] = z_data[i1 + vectorUB * b_i];
          }
        }

        /* OCR, constant, time trend */
        c_loop_ub = block_exogenous_controls->size[0];
        scalarLB = b_block_exogenous_controls->size[0] *
          b_block_exogenous_controls->size[1];
        b_block_exogenous_controls->size[0] = block_exogenous_controls->size[0];
        e_loop_ub = block_exogenous_controls->size[1];
        b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
        emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
        b_shock_series_data = b_block_exogenous_controls->data;
        d_loop_ub = block_exogenous_controls->size[0] *
          block_exogenous_controls->size[1];
        for (b_i = 0; b_i < d_loop_ub; b_i++) {
          b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] != 0.0);
        }

        if (ifWhileCond(b_block_exogenous_controls)) {
          if (p + 1.0 > d) {
            input_sizes_idx_1 = 0;
            scalarLB = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &s_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &mc_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                   &nc_emlrtBCI);
            }

            scalarLB = (int)d;
          }

          empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
          if (empty_non_axis_sizes) {
            e_input_sizes_idx_1 = x->size[0];
          } else {
            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0)) {
              e_input_sizes_idx_1 = vectorUB;
            } else {
              e_input_sizes_idx_1 = x->size[0];
              if (vectorUB > x->size[0]) {
                e_input_sizes_idx_1 = vectorUB;
              }
            }
          }

          if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          vectorUB = scalarLB - input_sizes_idx_1;
          if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
          if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
            d_input_sizes_idx_1 = x->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            c_input_sizes_idx_1 = (signed char)block_exogenous_controls->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          scalarLB = c_block_exogenous_controls->size[0] *
            c_block_exogenous_controls->size[1];
          c_block_exogenous_controls->size[0] = vectorUB;
          c_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(c_block_exogenous_controls, scalarLB);
          u_data = c_block_exogenous_controls->data;
          for (b_i = 0; b_i < e_loop_ub; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              u_data[i1 + c_block_exogenous_controls->size[0] * b_i] =
                block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                block_exogenous_controls->size[0] * b_i];
            }
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = e_input_sizes_idx_1;
          f_loop_ub = d_input_sizes_idx_1 + c_input_sizes_idx_1;
          b_x->size[1] = f_loop_ub;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                e_input_sizes_idx_1 * b_i];
            }
          }

          scalarLB = c_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                u_data[i1 + e_input_sizes_idx_1 * b_i];
            }
          }

          b_loop_ub = b_x->size[0];
          scalarLB = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = f_loop_ub;
          emxEnsureCapacity_real_T(x, scalarLB);
          x_data = x->data;
          scalarLB = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < scalarLB; b_i++) {
            x_data[b_i] = b_x_data[b_i];
          }

          if (ld == 1.0) {
            if (p + 1.0 > d) {
              e_input_sizes_idx_1 = 0;
              vectorUB = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &r_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &kc_emlrtBCI);
              }

              e_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &lc_emlrtBCI);
              }

              vectorUB = (int)d;
            }

            if (p > d - 1.0) {
              d_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &q_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)p, 1, block_exogenous_controls->size[0],
                                     &ic_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)p - 1;
              if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(d - 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &jc_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(d - 1.0);
            }

            b_input_sizes_idx_1 = vectorUB - e_input_sizes_idx_1;
            sizes_idx_1 = input_sizes_idx_1 - d_input_sizes_idx_1;
            if ((b_input_sizes_idx_1 != sizes_idx_1) && ((b_input_sizes_idx_1 !=
                  1) && (sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, sizes_idx_1,
                &e_emlrtECI);
            }

            norm_sign = (double)(x->size[1] - block_exogenous_controls->size[1])
              + 1.0;
            if (norm_sign > x->size[1]) {
              b_result = 0;
              f_loop_ub = 0;
            } else {
              scalarLB = (int)norm_sign;
              if ((norm_sign < 1.0) || (scalarLB > f_loop_ub)) {
                rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &gc_emlrtBCI);
              }

              b_result = scalarLB - 1;
              if (f_loop_ub < 1) {
                rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &hc_emlrtBCI);
              }
            }

            if (b_input_sizes_idx_1 == sizes_idx_1) {
              scalarLB = r1->size[0] * r1->size[1];
              r1->size[0] = b_input_sizes_idx_1;
              r1->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(r1, scalarLB);
              u_data = r1->data;
              for (b_i = 0; b_i < e_loop_ub; b_i++) {
                scalarLB = (b_input_sizes_idx_1 / 2) << 1;
                vectorUB = scalarLB - 2;
                for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                  _mm_storeu_pd(&u_data[i1 + r1->size[0] * b_i], _mm_sub_pd
                                (_mm_loadu_pd(&block_exogenous_controls_data
                    [(e_input_sizes_idx_1 + i1) + block_exogenous_controls->
                    size[0] * b_i]), _mm_loadu_pd
                                 (&block_exogenous_controls_data
                                  [(d_input_sizes_idx_1 + i1) +
                                  block_exogenous_controls->size[0] * b_i])));
                }

                for (i1 = scalarLB; i1 < b_input_sizes_idx_1; i1++) {
                  u_data[i1 + r1->size[0] * b_i] =
                    block_exogenous_controls_data[(e_input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i] -
                    block_exogenous_controls_data[(d_input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_1(r1, block_exogenous_controls,
                                 e_input_sizes_idx_1, vectorUB,
                                 d_input_sizes_idx_1, input_sizes_idx_1);
              u_data = r1->data;
            }

            result[0] = b_x->size[0];
            scalarLB = f_loop_ub - b_result;
            result[1] = scalarLB;
            rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &f_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < b_loop_ub; i1++) {
                x_data[i1 + x->size[0] * (b_result + b_i)] = u_data[i1 + result
                  [0] * b_i];
              }
            }
          }
        }

        for (j = 1.0; j <= p_max; j++) {
          norm_sign = (p + 1.0) - j;
          b_b = d - j;
          if (norm_sign > b_b) {
            input_sizes_idx_1 = 0;
            scalarLB = 0;
          } else {
            if (norm_sign != (int)floor(norm_sign)) {
              rtIntegerError(norm_sign, &i_emlrtDCI);
            }

            if (((int)norm_sign < 1) || ((int)norm_sign > loop_ub)) {
              rtDynamicBoundsError((int)norm_sign, 1, loop_ub, &y_emlrtBCI);
            }

            input_sizes_idx_1 = (int)norm_sign - 1;
            if (((int)b_b < 1) || ((int)b_b > loop_ub)) {
              rtDynamicBoundsError((int)b_b, 1, loop_ub, &ab_emlrtBCI);
            }

            scalarLB = (int)b_b;
          }

          empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
          if (empty_non_axis_sizes) {
            e_input_sizes_idx_1 = x->size[0];
          } else {
            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != 0) && (endogenous_variables->size[1] != 0)) {
              e_input_sizes_idx_1 = vectorUB;
            } else {
              e_input_sizes_idx_1 = x->size[0];
              if (vectorUB > x->size[0]) {
                e_input_sizes_idx_1 = vectorUB;
              }
            }
          }

          if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          vectorUB = scalarLB - input_sizes_idx_1;
          if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
               (endogenous_variables->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
          if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
            b_input_sizes_idx_1 = x->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
               (endogenous_variables->size[1] != 0))) {
            c_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          scalarLB = b_endogenous_variables->size[0] *
            b_endogenous_variables->size[1];
          b_endogenous_variables->size[0] = vectorUB;
          b_endogenous_variables->size[1] = N;
          emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
          u_data = b_endogenous_variables->data;
          for (b_i = 0; b_i < N; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                endogenous_variables_data[(input_sizes_idx_1 + i1) +
                endogenous_variables->size[0] * b_i];
            }
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = e_input_sizes_idx_1;
          f_loop_ub = b_input_sizes_idx_1 + c_input_sizes_idx_1;
          b_x->size[1] = f_loop_ub;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                e_input_sizes_idx_1 * b_i];
            }
          }

          scalarLB = c_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                u_data[i1 + e_input_sizes_idx_1 * b_i];
            }
          }

          b_loop_ub = b_x->size[0];
          scalarLB = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = f_loop_ub;
          emxEnsureCapacity_real_T(x, scalarLB);
          x_data = x->data;
          scalarLB = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < scalarLB; b_i++) {
            x_data[b_i] = b_x_data[b_i];
          }

          /* lags of output, inflation, and OCR */
          if (ld == 1.0) {
            double d1;
            double d2;
            if (norm_sign > b_b) {
              e_input_sizes_idx_1 = 0;
              vectorUB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &h_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > loop_ub)) {
                rtDynamicBoundsError((int)norm_sign, 1, loop_ub, &w_emlrtBCI);
              }

              e_input_sizes_idx_1 = (int)norm_sign - 1;
              if (((int)b_b < 1) || ((int)b_b > loop_ub)) {
                rtDynamicBoundsError((int)b_b, 1, loop_ub, &x_emlrtBCI);
              }

              vectorUB = (int)b_b;
            }

            d1 = p - j;
            d2 = (d - 1.0) - j;
            if (d1 > d2) {
              d_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &g_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > loop_ub)) {
                rtDynamicBoundsError((int)d1, 1, loop_ub, &u_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > loop_ub)) {
                rtDynamicBoundsError((int)d2, 1, loop_ub, &v_emlrtBCI);
              }

              input_sizes_idx_1 = (int)d2;
            }

            b_input_sizes_idx_1 = vectorUB - e_input_sizes_idx_1;
            sizes_idx_1 = input_sizes_idx_1 - d_input_sizes_idx_1;
            if ((b_input_sizes_idx_1 != sizes_idx_1) && ((b_input_sizes_idx_1 !=
                  1) && (sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, sizes_idx_1,
                &g_emlrtECI);
            }

            scalarLB = (x->size[1] - N) + 1;
            if (scalarLB > x->size[1]) {
              b_result = 0;
              f_loop_ub = 0;
            } else {
              if ((scalarLB < 1) || (scalarLB > f_loop_ub)) {
                rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &s_emlrtBCI);
              }

              b_result = scalarLB - 1;
              if (f_loop_ub < 1) {
                rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &t_emlrtBCI);
              }
            }

            if (b_input_sizes_idx_1 == sizes_idx_1) {
              scalarLB = z->size[0] * z->size[1];
              z->size[0] = b_input_sizes_idx_1;
              z->size[1] = N;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              scalarLB = (b_input_sizes_idx_1 / 2) << 1;
              vectorUB = scalarLB - 2;
              for (b_i = 0; b_i < N; b_i++) {
                for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                  _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                (_mm_loadu_pd(&endogenous_variables_data
                    [(e_input_sizes_idx_1 + i1) + endogenous_variables->size[0] *
                    b_i]), _mm_loadu_pd(&endogenous_variables_data
                                        [(d_input_sizes_idx_1 + i1) +
                                        endogenous_variables->size[0] * b_i])));
                }

                for (i1 = scalarLB; i1 < b_input_sizes_idx_1; i1++) {
                  z_data[i1 + z->size[0] * b_i] = endogenous_variables_data
                    [(e_input_sizes_idx_1 + i1) + endogenous_variables->size[0] *
                    b_i] - endogenous_variables_data[(d_input_sizes_idx_1 + i1)
                    + endogenous_variables->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_1(z, endogenous_variables, e_input_sizes_idx_1,
                                 vectorUB, d_input_sizes_idx_1,
                                 input_sizes_idx_1);
              z_data = z->data;
            }

            result[0] = b_x->size[0];
            scalarLB = f_loop_ub - b_result;
            result[1] = scalarLB;
            rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &h_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < b_loop_ub; i1++) {
                x_data[i1 + x->size[0] * (b_result + b_i)] = z_data[i1 + result
                  [0] * b_i];
              }
            }
          }

          scalarLB = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = c_loop_ub;
          b_block_exogenous_controls->size[1] = e_loop_ub;
          emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
          b_shock_series_data = b_block_exogenous_controls->data;
          for (b_i = 0; b_i < d_loop_ub; b_i++) {
            b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] !=
              0.0);
          }

          if (ifWhileCond(b_block_exogenous_controls)) {
            if (norm_sign > b_b) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &f_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > c_loop_ub)) {
                rtDynamicBoundsError((int)norm_sign, 1, c_loop_ub, &q_emlrtBCI);
              }

              input_sizes_idx_1 = (int)norm_sign - 1;
              if (((int)b_b < 1) || ((int)b_b > c_loop_ub)) {
                rtDynamicBoundsError((int)b_b, 1, c_loop_ub, &r_emlrtBCI);
              }

              scalarLB = (int)b_b;
            }

            empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
            if (empty_non_axis_sizes) {
              e_input_sizes_idx_1 = b_x->size[0];
            } else {
              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0)) {
                e_input_sizes_idx_1 = vectorUB;
              } else {
                e_input_sizes_idx_1 = b_x->size[0];
                if (vectorUB > b_x->size[0]) {
                  e_input_sizes_idx_1 = vectorUB;
                }
              }
            }

            if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              sizes_idx_1 = x->size[1];
            } else {
              sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              c_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = vectorUB;
            b_irf_diff_store->size[1] = e_loop_ub;
            emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (b_i = 0; b_i < e_loop_ub; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = e_input_sizes_idx_1;
            f_loop_ub = sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                  e_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + sizes_idx_1)] =
                  b_irf_diff_store_data[i1 + e_input_sizes_idx_1 * b_i];
              }
            }

            b_loop_ub = b_x->size[0];
            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(x, scalarLB);
            x_data = x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              x_data[b_i] = b_x_data[b_i];
            }

            if (ld == 1.0) {
              if (norm_sign > b_b) {
                e_input_sizes_idx_1 = 0;
                vectorUB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &e_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign > c_loop_ub)) {
                  rtDynamicBoundsError((int)norm_sign, 1, c_loop_ub, &o_emlrtBCI);
                }

                e_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > c_loop_ub)) {
                  rtDynamicBoundsError((int)b_b, 1, c_loop_ub, &p_emlrtBCI);
                }

                vectorUB = (int)b_b;
              }

              norm_sign = p - j;
              b_b = (d - 1.0) - j;
              if (norm_sign > b_b) {
                d_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &d_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign > c_loop_ub)) {
                  rtDynamicBoundsError((int)norm_sign, 1, c_loop_ub, &m_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > c_loop_ub)) {
                  rtDynamicBoundsError((int)b_b, 1, c_loop_ub, &n_emlrtBCI);
                }

                input_sizes_idx_1 = (int)b_b;
              }

              b_input_sizes_idx_1 = vectorUB - e_input_sizes_idx_1;
              sizes_idx_1 = input_sizes_idx_1 - d_input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != sizes_idx_1) && ((b_input_sizes_idx_1
                    != 1) && (sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1, sizes_idx_1,
                  &i_emlrtECI);
              }

              norm_sign = (double)(x->size[1] - block_exogenous_controls->size[1])
                + 1.0;
              if (norm_sign > x->size[1]) {
                b_result = 0;
                f_loop_ub = 0;
              } else {
                scalarLB = (int)norm_sign;
                if ((norm_sign < 1.0) || (scalarLB > f_loop_ub)) {
                  rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &k_emlrtBCI);
                }

                b_result = scalarLB - 1;
                if (f_loop_ub < 1) {
                  rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &l_emlrtBCI);
                }
              }

              if (b_input_sizes_idx_1 == sizes_idx_1) {
                scalarLB = z->size[0] * z->size[1];
                z->size[0] = b_input_sizes_idx_1;
                z->size[1] = e_loop_ub;
                emxEnsureCapacity_real_T(z, scalarLB);
                z_data = z->data;
                for (b_i = 0; b_i < e_loop_ub; b_i++) {
                  scalarLB = (b_input_sizes_idx_1 / 2) << 1;
                  vectorUB = scalarLB - 2;
                  for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                    _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&block_exogenous_controls_data
                      [(e_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i]), _mm_loadu_pd
                                   (&block_exogenous_controls_data
                                    [(d_input_sizes_idx_1 + i1) +
                                    block_exogenous_controls->size[0] * b_i])));
                  }

                  for (i1 = scalarLB; i1 < b_input_sizes_idx_1; i1++) {
                    z_data[i1 + z->size[0] * b_i] =
                      block_exogenous_controls_data[(e_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(d_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_1(z, block_exogenous_controls,
                                   e_input_sizes_idx_1, vectorUB,
                                   d_input_sizes_idx_1, input_sizes_idx_1);
                z_data = z->data;
              }

              result[0] = b_x->size[0];
              scalarLB = f_loop_ub - b_result;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &j_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_loop_ub; i1++) {
                  x_data[i1 + x->size[0] * (b_result + b_i)] = z_data[i1 +
                    result[0] * b_i];
                }
              }
            }
          }
        }

        if (p + 1.0 > d) {
          input_sizes_idx_1 = 0;
          scalarLB = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &p_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
          {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &ec_emlrtBCI);
          }

          input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > shock_series->size[0])) {
            rtDynamicBoundsError((int)d, 1, shock_series->size[0], &fc_emlrtBCI);
          }

          scalarLB = (int)d;
        }

        if (l + 1.0 > x->size[1]) {
          d_input_sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if ((int)(l + 1.0) > x->size[1]) {
            rtDynamicBoundsError(3, 1, x->size[1], &dc_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)(l + 1.0) - 1;
          b_input_sizes_idx_1 = x->size[1];
        }

        vectorUB = scalarLB - input_sizes_idx_1;
        if (vectorUB != 0) {
          e_input_sizes_idx_1 = vectorUB;
        } else if ((x->size[0] != 0) && (b_input_sizes_idx_1 -
                    d_input_sizes_idx_1 != 0)) {
          e_input_sizes_idx_1 = x->size[0];
        } else {
          e_input_sizes_idx_1 = 0;
          if (x->size[0] > 0) {
            e_input_sizes_idx_1 = x->size[0];
          }
        }

        if ((vectorUB != e_input_sizes_idx_1) && (vectorUB != 0)) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
             (b_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || (vectorUB != 0)) {
          c_input_sizes_idx_1 = (signed char)shock_series->size[1];
        } else {
          c_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((x->size[0] != 0) && (b_input_sizes_idx_1 -
              d_input_sizes_idx_1 != 0))) {
          sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
        } else {
          sizes_idx_1 = 0;
        }

        scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
        c_shock_series->size[0] = vectorUB;
        c_shock_series->size[1] = k;
        emxEnsureCapacity_real_T(c_shock_series, scalarLB);
        y_data = c_shock_series->data;
        for (b_i = 0; b_i < k; b_i++) {
          for (i1 = 0; i1 < vectorUB; i1++) {
            y_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
              [(input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
          }
        }

        input_sizes_idx_1 = x->size[0];
        scalarLB = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        vectorUB = b_input_sizes_idx_1 - d_input_sizes_idx_1;
        b_x->size[1] = vectorUB;
        emxEnsureCapacity_real_T(b_x, scalarLB);
        b_x_data = b_x->data;
        for (b_i = 0; b_i < vectorUB; b_i++) {
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + x->size[0] *
              (d_input_sizes_idx_1 + b_i)];
          }
        }

        scalarLB = z->size[0] * z->size[1];
        z->size[0] = e_input_sizes_idx_1;
        z->size[1] = c_input_sizes_idx_1 + sizes_idx_1;
        emxEnsureCapacity_real_T(z, scalarLB);
        z_data = z->data;
        scalarLB = c_input_sizes_idx_1;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
            z_data[i1 + z->size[0] * b_i] = y_data[i1 + e_input_sizes_idx_1 *
              b_i];
          }
        }

        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
            z_data[i1 + z->size[0] * (b_i + c_input_sizes_idx_1)] = b_x_data[i1
              + e_input_sizes_idx_1 * b_i];
          }
        }

        sum(dummies1);
        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            norm_sign = (p + 1.0) + j;
            b_b = d + j;
            if (norm_sign > b_b) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &j_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                     &bb_emlrtBCI);
              }

              input_sizes_idx_1 = (int)norm_sign - 1;
              if (b_b != (int)b_b) {
                rtIntegerError(b_b, &k_emlrtDCI);
              }

              if (((int)b_b < 1) || ((int)b_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)b_b, 1, shock_series->size[0],
                                     &cb_emlrtBCI);
              }

              scalarLB = (int)b_b;
            }

            empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
            if (empty_non_axis_sizes) {
              d_input_sizes_idx_1 = x->size[0];
            } else {
              d_input_sizes_idx_1 = scalarLB - input_sizes_idx_1;
              if (d_input_sizes_idx_1 == 0) {
                d_input_sizes_idx_1 = x->size[0];
                if (x->size[0] < 0) {
                  d_input_sizes_idx_1 = 0;
                }
              }
            }

            if ((x->size[0] != d_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != d_input_sizes_idx_1) && (vectorUB != 0)) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              sizes_idx_1 = x->size[1];
            } else {
              sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || (vectorUB != 0)) {
              c_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = vectorUB;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, scalarLB);
            y_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                y_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                  [(input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = d_input_sizes_idx_1;
            vectorUB = sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                  d_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + sizes_idx_1)] = y_data[i1 +
                  d_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(x, scalarLB);
            x_data = x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              x_data[b_i] = b_x_data[b_i];
            }

            /* leads of MP shocks */
          }
        }

        sum(dummies1);
        sum(dummies2);
        if (h > 0.0) {
          if (p + 1.0 > d) {
            b_input_sizes_idx_1 = 0;
            scalarLB = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &o_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   instrumented_variables->size[0], &bc_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)d, 1, instrumented_variables->size[0],
                                   &cc_emlrtBCI);
            }

            scalarLB = (int)d;
          }

          if (p > d - 1.0) {
            sizes_idx_1 = 0;
            vectorUB = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &n_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                   &yb_emlrtBCI);
            }

            sizes_idx_1 = (int)p - 1;
            if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(d - 1.0), 1,
                                   instrumented_variables->size[0], &ac_emlrtBCI);
            }

            vectorUB = (int)(d - 1.0);
          }

          d_input_sizes_idx_1 = scalarLB - b_input_sizes_idx_1;
          input_sizes_idx_1 = vectorUB - sizes_idx_1;
          if ((d_input_sizes_idx_1 != input_sizes_idx_1) &&
              ((d_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, input_sizes_idx_1,
              &k_emlrtECI);
          }

          if (bh->size[1] < 1) {
            rtDynamicBoundsError(1, 1, bh->size[1], &db_emlrtBCI);
          }

          if ((int)l > bh->size[1]) {
            rtDynamicBoundsError((int)l, 1, bh->size[1], &eb_emlrtBCI);
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &fb_emlrtBCI);
          }

          if (d_input_sizes_idx_1 == input_sizes_idx_1) {
            scalarLB = a->size[0] * a->size[1];
            a->size[0] = d_input_sizes_idx_1;
            input_sizes_idx_1 = instrumented_variables->size[1];
            a->size[1] = instrumented_variables->size[1];
            emxEnsureCapacity_real_T(a, scalarLB);
            u_data = a->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              scalarLB = (d_input_sizes_idx_1 / 2) << 1;
              vectorUB = scalarLB - 2;
              for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                r2 = _mm_loadu_pd(&instrumented_variables_data
                                  [(b_input_sizes_idx_1 + i1) +
                                  instrumented_variables->size[0] * b_i]);
                r3 = _mm_loadu_pd(&instrumented_variables_data[(sizes_idx_1 + i1)
                                  + instrumented_variables->size[0] * b_i]);
                _mm_storeu_pd(&u_data[i1 + a->size[0] * b_i], _mm_sub_pd(r2, r3));
              }

              for (i1 = scalarLB; i1 < d_input_sizes_idx_1; i1++) {
                u_data[i1 + a->size[0] * b_i] = instrumented_variables_data
                  [(b_input_sizes_idx_1 + i1) + instrumented_variables->size[0] *
                  b_i] - instrumented_variables_data[(sizes_idx_1 + i1) +
                  instrumented_variables->size[0] * b_i];
              }
            }
          } else {
            binary_expand_op_1(a, instrumented_variables, b_input_sizes_idx_1,
                               scalarLB, sizes_idx_1, vectorUB);
            u_data = a->data;
          }

          bh_size[1] = (int)l;
          d_dynamic_size_checks(a, bh_size, a->size[1], (int)l);
          input_sizes_idx_1 = a->size[0];
          b_input_sizes_idx_1 = a->size[1];
          scalarLB = b->size[0];
          b->size[0] = a->size[0];
          emxEnsureCapacity_real_T(b, scalarLB);
          b_data = b->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            b_data[b_i] = 0.0;
          }

          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            norm_sign = bh_data[(bh->size[0] + bh->size[0] * b_i) - 1];
            scalarLB = (input_sizes_idx_1 / 2) << 1;
            vectorUB = scalarLB - 2;
            for (i1 = 0; i1 <= vectorUB; i1 += 2) {
              r2 = _mm_loadu_pd(&u_data[i1 + a->size[0] * b_i]);
              _mm_storeu_pd(&b_data[i1], _mm_add_pd(_mm_loadu_pd(&b_data[i1]),
                _mm_mul_pd(r2, _mm_set1_pd(norm_sign))));
            }

            for (i1 = scalarLB; i1 < input_sizes_idx_1; i1++) {
              b_data[i1] += u_data[i1 + a->size[0] * b_i] * norm_sign;
            }
          }

          scalarLB = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &l_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            vectorUB = (y->size[0] / 2) << 1;
            input_sizes_idx_1 = vectorUB - 2;
            for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
              _mm_storeu_pd(&b_y_data[b_i], _mm_sub_pd(_mm_loadu_pd
                (&b_y_data[b_i]), _mm_loadu_pd(&b_data[b_i])));
            }

            for (b_i = vectorUB; b_i < scalarLB; b_i++) {
              b_y_data[b_i] -= b_data[b_i];
            }
          } else {
            d_minus(y, b);
          }

          /* subtract off level effect of MP shock to estimate change in parameter */
        }

        scalarLB = instrumented_variables->size[0] *
          instrumented_variables->size[1];
        instrumented_variables->size[0] = z->size[0];
        instrumented_variables->size[1] = z->size[1];
        emxEnsureCapacity_real_T(instrumented_variables, scalarLB);
        instrumented_variables_data = instrumented_variables->data;
        scalarLB = z->size[0] * z->size[1] - 1;
        for (b_i = 0; b_i <= scalarLB; b_i++) {
          instrumented_variables_data[b_i] = z_data[b_i];
        }

        tslscf_fcn(y, x, z, i, h, b1, instrumented_variables, l, k, b, u, se,
                   c_x);
        b_data = b->data;

        /* use fitted x for Newey West correction with IV estimates */
      } else {
        if (ps == 1.0) {
          double d1;
          int c_loop_ub;
          int d_loop_ub;
          int f_loop_ub;
          signed char f_input_sizes_idx_1;
          d1 = (double)T - h;
          if (p + 1.0 > d1) {
            d_input_sizes_idx_1 = 0;
            b_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &jb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &ud_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
              rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                   &vd_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)d1;
          }

          norm_sign = ((double)T - p) - h;
          if (rtIsNaN(norm_sign)) {
            scalarLB = b_y->size[0] * b_y->size[1];
            b_y->size[0] = 1;
            b_y->size[1] = 1;
            emxEnsureCapacity_real_T(b_y, scalarLB);
            y_data = b_y->data;
            y_data[0] = rtNaN;
          } else if (norm_sign < 1.0) {
            b_y->size[0] = 1;
            b_y->size[1] = 0;
          } else {
            scalarLB = b_y->size[0] * b_y->size[1];
            b_y->size[0] = 1;
            b_y->size[1] = (int)(norm_sign - 1.0) + 1;
            emxEnsureCapacity_real_T(b_y, scalarLB);
            y_data = b_y->data;
            scalarLB = (int)(norm_sign - 1.0);
            vectorUB = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
            input_sizes_idx_1 = vectorUB - 2;
            for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
              __m128d r2;
              dv[0] = b_i;
              dv[1] = b_i + 1;
              r2 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&y_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
            }

            for (b_i = vectorUB; b_i <= scalarLB; b_i++) {
              y_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(norm_sign >= 0.0)) {
            rtNonNegativeError(norm_sign, &v_emlrtDCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &w_emlrtDCI);
          }

          vectorUB = b_y->size[1];
          scalarLB = u->size[0];
          u->size[0] = b_y->size[1];
          emxEnsureCapacity_real_T(u, scalarLB);
          u_data = u->data;
          for (b_i = 0; b_i < vectorUB; b_i++) {
            u_data[b_i] = y_data[b_i];
          }

          repmat(u, trend, z);
          z_data = z->data;
          vectorUB = b_input_sizes_idx_1 - d_input_sizes_idx_1;
          if (vectorUB != 0) {
            input_sizes_idx_1 = vectorUB;
          } else if ((int)norm_sign != 0) {
            input_sizes_idx_1 = (int)norm_sign;
          } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
            input_sizes_idx_1 = z->size[0];
          } else {
            input_sizes_idx_1 = 0;
            if ((int)norm_sign > 0) {
              input_sizes_idx_1 = (int)norm_sign;
            }

            if (z->size[0] > input_sizes_idx_1) {
              input_sizes_idx_1 = z->size[0];
            }
          }

          if ((vectorUB != input_sizes_idx_1) && (vectorUB != 0)) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)norm_sign != input_sizes_idx_1) && ((int)norm_sign != 0)) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((z->size[0] != input_sizes_idx_1) && ((z->size[0] != 0) &&
               (z->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || (vectorUB != 0)) {
            c_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)norm_sign != 0)) {
            f_input_sizes_idx_1 = 1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0)))
          {
            sizes_idx_1 = z->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = vectorUB;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, scalarLB);
          y_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              y_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                [(d_input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
            }
          }

          scalarLB = x->size[0] * x->size[1];
          x->size[0] = input_sizes_idx_1;
          x->size[1] = (c_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, scalarLB);
          x_data = x->data;
          scalarLB = c_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * b_i] = y_data[i1 + input_sizes_idx_1 *
                b_i];
            }
          }

          scalarLB = f_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * c_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * ((b_i + c_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = z_data[i1 + input_sizes_idx_1 * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          d_loop_ub = block_exogenous_controls->size[0];
          scalarLB = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = block_exogenous_controls->size[0];
          c_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
          b_shock_series_data = b_block_exogenous_controls->data;
          f_loop_ub = block_exogenous_controls->size[0] *
            block_exogenous_controls->size[1];
          for (b_i = 0; b_i < f_loop_ub; b_i++) {
            b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] !=
              0.0);
          }

          if (ifWhileCond(b_block_exogenous_controls)) {
            if (p + 1.0 > d1) {
              b_input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &ib_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &sd_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d1, 1, block_exogenous_controls->size
                                     [0], &td_emlrtBCI);
              }

              scalarLB = (int)d1;
            }

            empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
            if (empty_non_axis_sizes) {
              e_input_sizes_idx_1 = x->size[0];
            } else {
              vectorUB = scalarLB - b_input_sizes_idx_1;
              if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0)) {
                e_input_sizes_idx_1 = vectorUB;
              } else {
                e_input_sizes_idx_1 = x->size[0];
                if (vectorUB > x->size[0]) {
                  e_input_sizes_idx_1 = vectorUB;
                }
              }
            }

            if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - b_input_sizes_idx_1;
            if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              c_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = c_block_exogenous_controls->size[0] *
              c_block_exogenous_controls->size[1];
            c_block_exogenous_controls->size[0] = vectorUB;
            c_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(c_block_exogenous_controls, scalarLB);
            u_data = c_block_exogenous_controls->data;
            for (b_i = 0; b_i < c_loop_ub; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                u_data[i1 + c_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(b_input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = e_input_sizes_idx_1;
            vectorUB = input_sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                  e_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                  u_data[i1 + e_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(x, scalarLB);
            x_data = x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              x_data[b_i] = b_x_data[b_i];
            }

            /*  contemporaneous values of Block Exogenous controls in levels */
          }

          for (j = 1.0; j <= p_max; j++) {
            int b_result;
            if (ld == 1.0) {
              norm_sign = (p + 1.0) - j;
              b_b = d1 - j;
              if (norm_sign > b_b) {
                sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &eb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &jd_emlrtBCI);
                }

                sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &kd_emlrtBCI);
                }

                scalarLB = (int)b_b;
              }

              norm_sign = p - j;
              b_b = (d1 - 1.0) - j;
              if (norm_sign > b_b) {
                d_input_sizes_idx_1 = 0;
                vectorUB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &db_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &hd_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &id_emlrtBCI);
                }

                vectorUB = (int)b_b;
              }

              if (i > N) {
                rtDynamicBoundsError(i, 1, N, &sc_emlrtBCI);
              }

              b_input_sizes_idx_1 = scalarLB - sizes_idx_1;
              input_sizes_idx_1 = vectorUB - d_input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((b_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_1,
                  input_sizes_idx_1, &n_emlrtECI);
              }

              if (b_input_sizes_idx_1 == input_sizes_idx_1) {
                scalarLB = b->size[0];
                b->size[0] = b_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b, scalarLB);
                b_data = b->data;
                scalarLB = (b_input_sizes_idx_1 / 2) << 1;
                vectorUB = scalarLB - 2;
                for (b_i = 0; b_i <= vectorUB; b_i += 2) {
                  _mm_storeu_pd(&b_data[b_i], _mm_sub_pd(_mm_loadu_pd
                    (&endogenous_variables_data[(sizes_idx_1 + b_i) +
                     endogenous_variables->size[0] * (i - 1)]), _mm_loadu_pd
                    (&endogenous_variables_data[(d_input_sizes_idx_1 + b_i) +
                     endogenous_variables->size[0] * (i - 1)])));
                }

                for (b_i = scalarLB; b_i < b_input_sizes_idx_1; b_i++) {
                  b_data[b_i] = endogenous_variables_data[(sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * (i - 1)] -
                    endogenous_variables_data[(d_input_sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * (i - 1)];
                }
              } else {
                binary_expand_op_5(b, endogenous_variables, sizes_idx_1,
                                   scalarLB, i, d_input_sizes_idx_1, vectorUB);
                b_data = b->data;
              }

              empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
              if (empty_non_axis_sizes) {
                vectorUB = x->size[0];
              } else if (b->size[0] != 0) {
                vectorUB = b->size[0];
              } else {
                vectorUB = x->size[0];
              }

              if ((x->size[0] != vectorUB) && ((x->size[0] != 0) && (x->size[1]
                    != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b->size[0] != vectorUB) && (b->size[0] != 0)) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (vectorUB == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || (b->size[0] != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = vectorUB;
              input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
              b_x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + vectorUB * b_i];
                }
              }

              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_input_sizes_idx_1] = b_data[i1];
                }
              }

              scalarLB = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, scalarLB);
              x_data = x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_data[b_i] = b_x_data[b_i];
              }

              /*  for first difference of response variables */
            }

            if (i == 1) {
              norm_sign = (p + 1.0) - j;
              b_b = d1 - j;
              if (norm_sign > b_b) {
                d_input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &ab_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &xc_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &yc_emlrtBCI);
                }

                scalarLB = (int)b_b;
              }

              if (N < 2) {
                b_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                b_input_sizes_idx_1 = 1;
                input_sizes_idx_1 = N;
              }

              empty_non_axis_sizes = ((x_other_lags->size[0] != 0) &&
                (x_other_lags->size[1] != 0));
              if (empty_non_axis_sizes) {
                b_result = x_other_lags->size[0];
              } else {
                vectorUB = scalarLB - d_input_sizes_idx_1;
                if ((vectorUB != 0) && (input_sizes_idx_1 - b_input_sizes_idx_1
                                        != 0)) {
                  b_result = vectorUB;
                } else {
                  b_result = x_other_lags->size[0];
                  if (vectorUB > x_other_lags->size[0]) {
                    b_result = vectorUB;
                  }
                }
              }

              if ((x_other_lags->size[0] != b_result) && ((x_other_lags->size[0]
                    != 0) && (x_other_lags->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              sizes_idx_1 = scalarLB - d_input_sizes_idx_1;
              if ((sizes_idx_1 != b_result) && ((sizes_idx_1 != 0) &&
                   (input_sizes_idx_1 - b_input_sizes_idx_1 != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (b_result == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                e_input_sizes_idx_1 = x_other_lags->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || ((sizes_idx_1 != 0) &&
                   (input_sizes_idx_1 - b_input_sizes_idx_1 != 0))) {
                c_input_sizes_idx_1 = (signed char)(input_sizes_idx_1 -
                  b_input_sizes_idx_1);
              } else {
                c_input_sizes_idx_1 = 0;
              }

              scalarLB = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = sizes_idx_1;
              vectorUB = input_sizes_idx_1 - b_input_sizes_idx_1;
              b_endogenous_variables->size[1] = vectorUB;
              emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
              u_data = b_endogenous_variables->data;
              for (b_i = 0; b_i < vectorUB; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(d_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (b_input_sizes_idx_1 + b_i)];
                }
              }

              scalarLB = z->size[0] * z->size[1];
              z->size[0] = b_result;
              vectorUB = e_input_sizes_idx_1 + c_input_sizes_idx_1;
              z->size[1] = vectorUB;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * b_i] = x_other_lags_data[i1 +
                    b_result * b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * (b_i + e_input_sizes_idx_1)] =
                    u_data[i1 + b_result * b_i];
                }
              }

              scalarLB = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z->size[0];
              x_other_lags->size[1] = vectorUB;
              emxEnsureCapacity_real_T(x_other_lags, scalarLB);
              x_other_lags_data = x_other_lags->data;
              scalarLB = z->size[0] * z->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_other_lags_data[b_i] = z_data[b_i];
              }

              /*  for OCR, includes levels of all variables except OCR */
            } else {
              int b_loop_ub;
              norm_sign = (p + 1.0) - j;
              b_b = d1 - j;
              if (norm_sign > b_b) {
                d_input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &cb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &fd_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &gd_emlrtBCI);
                }

                scalarLB = (int)b_b;
              }

              if (N < 1) {
                rtDynamicBoundsError(1, 1, N, &ad_emlrtBCI);
              }

              if (i - 1 > N) {
                rtDynamicBoundsError(i - 1, 1, N, &bd_emlrtBCI);
              }

              if (norm_sign > b_b) {
                b_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &bb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &dd_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &ed_emlrtBCI);
                }

                input_sizes_idx_1 = (int)b_b;
              }

              if (i + 1 > N) {
                sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (i + 1 > N) {
                  rtDynamicBoundsError(i + 1, 1, N, &cd_emlrtBCI);
                }

                sizes_idx_1 = i;
                b_loop_ub = N;
              }

              empty_non_axis_sizes = ((x_other_lags->size[0] != 0) &&
                (x_other_lags->size[1] != 0));
              if (empty_non_axis_sizes) {
                b_result = x_other_lags->size[0];
              } else {
                b_result = scalarLB - d_input_sizes_idx_1;
                if (b_result == 0) {
                  vectorUB = input_sizes_idx_1 - b_input_sizes_idx_1;
                  if ((vectorUB != 0) && (b_loop_ub - sizes_idx_1 != 0)) {
                    b_result = vectorUB;
                  } else {
                    b_result = x_other_lags->size[0];
                    if (x_other_lags->size[0] < 0) {
                      b_result = scalarLB - d_input_sizes_idx_1;
                    }

                    if (vectorUB > b_result) {
                      b_result = vectorUB;
                    }
                  }
                }
              }

              if ((x_other_lags->size[0] != b_result) && ((x_other_lags->size[0]
                    != 0) && (x_other_lags->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              vectorUB = scalarLB - d_input_sizes_idx_1;
              if ((vectorUB != b_result) && (vectorUB != 0)) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_1 -= b_input_sizes_idx_1;
              if ((input_sizes_idx_1 != b_result) && ((input_sizes_idx_1 != 0) &&
                   (b_loop_ub - sizes_idx_1 != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (b_result == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                e_input_sizes_idx_1 = x_other_lags->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || (vectorUB != 0)) {
                c_input_sizes_idx_1 = (signed char)(i - 1);
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                   (b_loop_ub - sizes_idx_1 != 0))) {
                f_input_sizes_idx_1 = (signed char)(b_loop_ub - sizes_idx_1);
              } else {
                f_input_sizes_idx_1 = 0;
              }

              scalarLB = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = vectorUB;
              b_endogenous_variables->size[1] = i - 1;
              emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
              u_data = b_endogenous_variables->data;
              for (b_i = 0; b_i <= i - 2; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(d_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i];
                }
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_1;
              vectorUB = b_loop_ub - sizes_idx_1;
              b_irf_diff_store->size[1] = vectorUB;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < vectorUB; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    endogenous_variables_data[(b_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (sizes_idx_1 + b_i)];
                }
              }

              scalarLB = z->size[0] * z->size[1];
              z->size[0] = b_result;
              vectorUB = (e_input_sizes_idx_1 + c_input_sizes_idx_1) +
                f_input_sizes_idx_1;
              z->size[1] = vectorUB;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * b_i] = x_other_lags_data[i1 +
                    b_result * b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * (b_i + e_input_sizes_idx_1)] =
                    u_data[i1 + b_result * b_i];
                }
              }

              scalarLB = f_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * ((b_i + e_input_sizes_idx_1) +
                    c_input_sizes_idx_1)] = b_irf_diff_store_data[i1 + b_result *
                    b_i];
                }
              }

              scalarLB = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z->size[0];
              x_other_lags->size[1] = vectorUB;
              emxEnsureCapacity_real_T(x_other_lags, scalarLB);
              x_other_lags_data = x_other_lags->data;
              scalarLB = z->size[0] * z->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_other_lags_data[b_i] = z_data[b_i];
              }

              /*  includes levels of all variables except the response variable (other than OCR) */
            }

            scalarLB = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = d_loop_ub;
            b_block_exogenous_controls->size[1] = c_loop_ub;
            emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
            b_shock_series_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < f_loop_ub; b_i++) {
              b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] !=
                0.0);
            }

            if (ifWhileCond(b_block_exogenous_controls)) {
              norm_sign = (p + 1.0) - j;
              b_b = d1 - j;
              if (norm_sign > b_b) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &y_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign > d_loop_ub)) {
                  rtDynamicBoundsError((int)norm_sign, 1, d_loop_ub,
                                       &vc_emlrtBCI);
                }

                input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > d_loop_ub)) {
                  rtDynamicBoundsError((int)b_b, 1, d_loop_ub, &wc_emlrtBCI);
                }

                scalarLB = (int)b_b;
              }

              empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
              if (empty_non_axis_sizes) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                vectorUB = scalarLB - input_sizes_idx_1;
                if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0))
                {
                  e_input_sizes_idx_1 = vectorUB;
                } else {
                  e_input_sizes_idx_1 = x->size[0];
                  if (vectorUB > x->size[0]) {
                    e_input_sizes_idx_1 = vectorUB;
                  }
                }
              }

              if ((x->size[0] != e_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                c_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = vectorUB;
              b_irf_diff_store->size[1] = c_loop_ub;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < c_loop_ub; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = e_input_sizes_idx_1;
              vectorUB = d_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                    e_input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + e_input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(x, scalarLB);
              x_data = x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_data[b_i] = b_x_data[b_i];
              }

              /* lags of Block Exogenous controls */
            }

            if (leads == 1.0) {
              norm_sign = (p + 1.0) - j;
              b_b = d1 - j;
              if (norm_sign > b_b) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &x_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->
                     size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                       &tc_emlrtBCI);
                }

                input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > shock_series->size[0])) {
                  rtDynamicBoundsError((int)b_b, 1, shock_series->size[0],
                                       &uc_emlrtBCI);
                }

                scalarLB = (int)b_b;
              }

              empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
              if (empty_non_axis_sizes) {
                b_result = x->size[0];
              } else {
                b_result = scalarLB - input_sizes_idx_1;
                if (b_result == 0) {
                  b_result = x->size[0];
                  if (x->size[0] < 0) {
                    b_result = 0;
                  }
                }
              }

              if ((x->size[0] != b_result) && ((x->size[0] != 0) && (x->size[1]
                    != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != b_result) && (vectorUB != 0)) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (b_result == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || (vectorUB != 0)) {
                c_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = vectorUB;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    shock_series_data[(input_sizes_idx_1 + i1) +
                    shock_series->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = b_result;
              vectorUB = d_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + b_result * b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + b_result * b_i];
                }
              }

              scalarLB = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(x, scalarLB);
              x_data = x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_data[b_i] = b_x_data[b_i];
              }
            }
          }

          empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
          if (empty_non_axis_sizes) {
            vectorUB = x->size[0];
          } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))
          {
            vectorUB = x_other_lags->size[0];
          } else {
            vectorUB = x->size[0];
            if (x_other_lags->size[0] > x->size[0]) {
              vectorUB = x_other_lags->size[0];
            }
          }

          if ((x->size[0] != vectorUB) && ((x->size[0] != 0) && (x->size[1] != 0)))
          {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((x_other_lags->size[0] != vectorUB) && ((x_other_lags->size[0] !=
                0) && (x_other_lags->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          b_empty_non_axis_sizes = (vectorUB == 0);
          if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
            input_sizes_idx_1 = x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (b_empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
               (x_other_lags->size[1] != 0))) {
            b_input_sizes_idx_1 = x_other_lags->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = vectorUB;
          sizes_idx_1 = input_sizes_idx_1 + b_input_sizes_idx_1;
          b_x->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + vectorUB * b_i];
            }
          }

          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                x_other_lags_data[i1 + vectorUB * b_i];
            }
          }

          scalarLB = c_x->size[0] * c_x->size[1];
          c_x->size[0] = b_x->size[0];
          c_x->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, scalarLB);
          b_data = c_x->data;
          scalarLB = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < scalarLB; b_i++) {
            b_data[b_i] = b_x_data[b_i];
          }

          x_other_lags->size[0] = 0;
          x_other_lags->size[1] = 0;
        } else {
          double d;
          int b_loop_ub;
          int b_result;
          int c_loop_ub;
          int d_loop_ub;
          int e_loop_ub;
          int f_loop_ub;
          signed char f_input_sizes_idx_1;
          d = (double)T - h;
          if (p + 1.0 > d) {
            d_input_sizes_idx_1 = 0;
            b_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &wb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &xe_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > shock_series->size[0])) {
              rtDynamicBoundsError((int)d, 1, shock_series->size[0],
                                   &ye_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)d;
          }

          norm_sign = ((double)T - p) - h;
          if (rtIsNaN(norm_sign)) {
            scalarLB = b_y->size[0] * b_y->size[1];
            b_y->size[0] = 1;
            b_y->size[1] = 1;
            emxEnsureCapacity_real_T(b_y, scalarLB);
            y_data = b_y->data;
            y_data[0] = rtNaN;
          } else if (norm_sign < 1.0) {
            b_y->size[0] = 1;
            b_y->size[1] = 0;
          } else {
            scalarLB = b_y->size[0] * b_y->size[1];
            b_y->size[0] = 1;
            b_y->size[1] = (int)(norm_sign - 1.0) + 1;
            emxEnsureCapacity_real_T(b_y, scalarLB);
            y_data = b_y->data;
            scalarLB = (int)(norm_sign - 1.0);
            vectorUB = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
            input_sizes_idx_1 = vectorUB - 2;
            for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
              __m128d r2;
              dv[0] = b_i;
              dv[1] = b_i + 1;
              r2 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&y_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
            }

            for (b_i = vectorUB; b_i <= scalarLB; b_i++) {
              y_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(norm_sign >= 0.0)) {
            rtNonNegativeError(norm_sign, &kb_emlrtDCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &lb_emlrtDCI);
          }

          vectorUB = b_y->size[1];
          scalarLB = u->size[0];
          u->size[0] = b_y->size[1];
          emxEnsureCapacity_real_T(u, scalarLB);
          u_data = u->data;
          for (b_i = 0; b_i < vectorUB; b_i++) {
            u_data[b_i] = y_data[b_i];
          }

          repmat(u, trend, z);
          z_data = z->data;
          vectorUB = b_input_sizes_idx_1 - d_input_sizes_idx_1;
          if (vectorUB != 0) {
            input_sizes_idx_1 = vectorUB;
          } else if ((int)norm_sign != 0) {
            input_sizes_idx_1 = (int)norm_sign;
          } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
            input_sizes_idx_1 = z->size[0];
          } else {
            input_sizes_idx_1 = 0;
            if ((int)norm_sign > 0) {
              input_sizes_idx_1 = (int)norm_sign;
            }

            if (z->size[0] > input_sizes_idx_1) {
              input_sizes_idx_1 = z->size[0];
            }
          }

          if ((vectorUB != input_sizes_idx_1) && (vectorUB != 0)) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)norm_sign != input_sizes_idx_1) && ((int)norm_sign != 0)) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((z->size[0] != input_sizes_idx_1) && ((z->size[0] != 0) &&
               (z->size[1] != 0))) {
            b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || (vectorUB != 0)) {
            c_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)norm_sign != 0)) {
            f_input_sizes_idx_1 = 1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0)))
          {
            sizes_idx_1 = z->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = vectorUB;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, scalarLB);
          y_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < vectorUB; i1++) {
              y_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                [(d_input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
            }
          }

          scalarLB = c_x->size[0] * c_x->size[1];
          c_x->size[0] = input_sizes_idx_1;
          c_x->size[1] = (c_input_sizes_idx_1 + f_input_sizes_idx_1) +
            sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, scalarLB);
          b_data = c_x->data;
          scalarLB = c_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * b_i] = y_data[i1 + input_sizes_idx_1 *
                b_i];
            }
          }

          scalarLB = f_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * c_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * ((b_i + c_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = z_data[i1 + input_sizes_idx_1 * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          c_loop_ub = block_exogenous_controls->size[0];
          scalarLB = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = block_exogenous_controls->size[0];
          e_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
          b_shock_series_data = b_block_exogenous_controls->data;
          d_loop_ub = block_exogenous_controls->size[0] *
            block_exogenous_controls->size[1];
          for (b_i = 0; b_i < d_loop_ub; b_i++) {
            b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] !=
              0.0);
          }

          if (ifWhileCond(b_block_exogenous_controls)) {
            if (p + 1.0 > d) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &vb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &ve_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &we_emlrtBCI);
              }

              scalarLB = (int)d;
            }

            empty_non_axis_sizes = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (empty_non_axis_sizes) {
              e_input_sizes_idx_1 = c_x->size[0];
            } else {
              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0)) {
                e_input_sizes_idx_1 = vectorUB;
              } else {
                e_input_sizes_idx_1 = c_x->size[0];
                if (vectorUB > c_x->size[0]) {
                  e_input_sizes_idx_1 = vectorUB;
                }
              }
            }

            if ((c_x->size[0] != e_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              d_input_sizes_idx_1 = c_x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              c_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = c_block_exogenous_controls->size[0] *
              c_block_exogenous_controls->size[1];
            c_block_exogenous_controls->size[0] = vectorUB;
            c_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(c_block_exogenous_controls, scalarLB);
            u_data = c_block_exogenous_controls->data;
            for (b_i = 0; b_i < e_loop_ub; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                u_data[i1 + c_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = e_input_sizes_idx_1;
            f_loop_ub = d_input_sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                  e_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                  u_data[i1 + e_input_sizes_idx_1 * b_i];
              }
            }

            b_result = b_x->size[0];
            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(c_x, scalarLB);
            b_data = c_x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              b_data[b_i] = b_x_data[b_i];
            }

            if (ld == 1.0) {
              if (p + 1.0 > d) {
                b_loop_ub = 0;
                vectorUB = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &ub_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &te_emlrtBCI);
                }

                b_loop_ub = (int)(p + 1.0) - 1;
                if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d, 1, block_exogenous_controls->
                                       size[0], &ue_emlrtBCI);
                }

                vectorUB = (int)d;
              }

              if (p > d - 1.0) {
                e_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &tb_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1, block_exogenous_controls->
                                       size[0], &re_emlrtBCI);
                }

                e_input_sizes_idx_1 = (int)p - 1;
                if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(d - 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &se_emlrtBCI);
                }

                input_sizes_idx_1 = (int)(d - 1.0);
              }

              d_input_sizes_idx_1 = vectorUB - b_loop_ub;
              sizes_idx_1 = input_sizes_idx_1 - e_input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1
                    != 1) && (sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, sizes_idx_1,
                  &p_emlrtECI);
              }

              norm_sign = (double)(c_x->size[1] - block_exogenous_controls->
                                   size[1]) + 1.0;
              if (norm_sign > c_x->size[1]) {
                b_input_sizes_idx_1 = 0;
                f_loop_ub = 0;
              } else {
                scalarLB = (int)norm_sign;
                if ((norm_sign < 1.0) || (scalarLB > f_loop_ub)) {
                  rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &pe_emlrtBCI);
                }

                b_input_sizes_idx_1 = scalarLB - 1;
                if (f_loop_ub < 1) {
                  rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &qe_emlrtBCI);
                }
              }

              if (d_input_sizes_idx_1 == sizes_idx_1) {
                scalarLB = r1->size[0] * r1->size[1];
                r1->size[0] = d_input_sizes_idx_1;
                r1->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, scalarLB);
                u_data = r1->data;
                for (b_i = 0; b_i < e_loop_ub; b_i++) {
                  scalarLB = (d_input_sizes_idx_1 / 2) << 1;
                  vectorUB = scalarLB - 2;
                  for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                    _mm_storeu_pd(&u_data[i1 + r1->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&block_exogenous_controls_data
                      [(b_loop_ub + i1) + block_exogenous_controls->size[0] *
                      b_i]), _mm_loadu_pd(&block_exogenous_controls_data
                                          [(e_input_sizes_idx_1 + i1) +
                                          block_exogenous_controls->size[0] *
                                          b_i])));
                  }

                  for (i1 = scalarLB; i1 < d_input_sizes_idx_1; i1++) {
                    u_data[i1 + r1->size[0] * b_i] =
                      block_exogenous_controls_data[(b_loop_ub + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(e_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_1(r1, block_exogenous_controls, b_loop_ub,
                                   vectorUB, e_input_sizes_idx_1,
                                   input_sizes_idx_1);
                u_data = r1->data;
              }

              result[0] = b_x->size[0];
              scalarLB = f_loop_ub - b_input_sizes_idx_1;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &q_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  b_data[i1 + c_x->size[0] * (b_input_sizes_idx_1 + b_i)] =
                    u_data[i1 + result[0] * b_i];
                }
              }
            }
          }

          for (j = 1.0; j <= p_max; j++) {
            double d1;
            double d2;
            d1 = (p + 1.0) - j;
            d2 = d - j;
            if (d1 > d2) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &sb_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                     &ne_emlrtBCI);
              }

              input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                     &oe_emlrtBCI);
              }

              scalarLB = (int)d2;
            }

            empty_non_axis_sizes = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (empty_non_axis_sizes) {
              e_input_sizes_idx_1 = c_x->size[0];
            } else {
              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != 0) && (endogenous_variables->size[1] != 0)) {
                e_input_sizes_idx_1 = vectorUB;
              } else {
                e_input_sizes_idx_1 = c_x->size[0];
                if (vectorUB > c_x->size[0]) {
                  e_input_sizes_idx_1 = vectorUB;
                }
              }
            }

            if ((c_x->size[0] != e_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                 (endogenous_variables->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              d_input_sizes_idx_1 = c_x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                 (endogenous_variables->size[1] != 0))) {
              c_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = b_endogenous_variables->size[0] *
              b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = vectorUB;
            b_endogenous_variables->size[1] = N;
            emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
            u_data = b_endogenous_variables->data;
            for (b_i = 0; b_i < N; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                  endogenous_variables_data[(input_sizes_idx_1 + i1) +
                  endogenous_variables->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = e_input_sizes_idx_1;
            f_loop_ub = d_input_sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                  e_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                  u_data[i1 + e_input_sizes_idx_1 * b_i];
              }
            }

            b_result = b_x->size[0];
            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = f_loop_ub;
            emxEnsureCapacity_real_T(c_x, scalarLB);
            b_data = c_x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              b_data[b_i] = b_x_data[b_i];
            }

            /* lags of output, inflation, and OCR */
            if (ld == 1.0) {
              if (d1 > d2) {
                b_loop_ub = 0;
                vectorUB = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &rb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                       &le_emlrtBCI);
                }

                b_loop_ub = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                       &me_emlrtBCI);
                }

                vectorUB = (int)d2;
              }

              norm_sign = p - j;
              b_b = (d - 1.0) - j;
              if (norm_sign > b_b) {
                e_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &qb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &je_emlrtBCI);
                }

                e_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)b_b < 1) || ((int)b_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)b_b, 1, endogenous_variables->size[0],
                                       &ke_emlrtBCI);
                }

                input_sizes_idx_1 = (int)b_b;
              }

              d_input_sizes_idx_1 = vectorUB - b_loop_ub;
              sizes_idx_1 = input_sizes_idx_1 - e_input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1
                    != 1) && (sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, sizes_idx_1,
                  &r_emlrtECI);
              }

              scalarLB = (c_x->size[1] - N) + 1;
              if (scalarLB > c_x->size[1]) {
                b_input_sizes_idx_1 = 0;
                f_loop_ub = 0;
              } else {
                if ((scalarLB < 1) || (scalarLB > f_loop_ub)) {
                  rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &he_emlrtBCI);
                }

                b_input_sizes_idx_1 = scalarLB - 1;
                if (f_loop_ub < 1) {
                  rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &ie_emlrtBCI);
                }
              }

              if (d_input_sizes_idx_1 == sizes_idx_1) {
                scalarLB = z->size[0] * z->size[1];
                z->size[0] = d_input_sizes_idx_1;
                z->size[1] = N;
                emxEnsureCapacity_real_T(z, scalarLB);
                z_data = z->data;
                for (b_i = 0; b_i < N; b_i++) {
                  scalarLB = (d_input_sizes_idx_1 / 2) << 1;
                  vectorUB = scalarLB - 2;
                  for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                    _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&endogenous_variables_data
                      [(b_loop_ub + i1) + endogenous_variables->size[0] * b_i]),
                                   _mm_loadu_pd(&endogenous_variables_data
                      [(e_input_sizes_idx_1 + i1) + endogenous_variables->size[0]
                      * b_i])));
                  }

                  for (i1 = scalarLB; i1 < d_input_sizes_idx_1; i1++) {
                    z_data[i1 + z->size[0] * b_i] = endogenous_variables_data
                      [(b_loop_ub + i1) + endogenous_variables->size[0] * b_i] -
                      endogenous_variables_data[(e_input_sizes_idx_1 + i1) +
                      endogenous_variables->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_1(z, endogenous_variables, b_loop_ub, vectorUB,
                                   e_input_sizes_idx_1, input_sizes_idx_1);
                z_data = z->data;
              }

              result[0] = b_x->size[0];
              scalarLB = f_loop_ub - b_input_sizes_idx_1;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &s_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  b_data[i1 + c_x->size[0] * (b_input_sizes_idx_1 + b_i)] =
                    z_data[i1 + result[0] * b_i];
                }
              }
            }

            scalarLB = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = c_loop_ub;
            b_block_exogenous_controls->size[1] = e_loop_ub;
            emxEnsureCapacity_boolean_T(b_block_exogenous_controls, scalarLB);
            b_shock_series_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < d_loop_ub; b_i++) {
              b_shock_series_data[b_i] = (block_exogenous_controls_data[b_i] !=
                0.0);
            }

            if (ifWhileCond(b_block_exogenous_controls)) {
              if (d1 > d2) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &pb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > c_loop_ub)) {
                  rtDynamicBoundsError((int)d1, 1, c_loop_ub, &fe_emlrtBCI);
                }

                input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > c_loop_ub)) {
                  rtDynamicBoundsError((int)d2, 1, c_loop_ub, &ge_emlrtBCI);
                }

                scalarLB = (int)d2;
              }

              empty_non_axis_sizes = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (empty_non_axis_sizes) {
                e_input_sizes_idx_1 = b_x->size[0];
              } else {
                vectorUB = scalarLB - input_sizes_idx_1;
                if ((vectorUB != 0) && (block_exogenous_controls->size[1] != 0))
                {
                  e_input_sizes_idx_1 = vectorUB;
                } else {
                  e_input_sizes_idx_1 = b_x->size[0];
                  if (vectorUB > b_x->size[0]) {
                    e_input_sizes_idx_1 = vectorUB;
                  }
                }
              }

              if ((c_x->size[0] != e_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != e_input_sizes_idx_1) && ((vectorUB != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                d_input_sizes_idx_1 = c_x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || ((vectorUB != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                c_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = vectorUB;
              b_irf_diff_store->size[1] = e_loop_ub;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < e_loop_ub; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = e_input_sizes_idx_1;
              f_loop_ub = d_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_x->size[1] = f_loop_ub;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                    e_input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < e_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + e_input_sizes_idx_1 * b_i];
                }
              }

              b_result = b_x->size[0];
              scalarLB = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = f_loop_ub;
              emxEnsureCapacity_real_T(c_x, scalarLB);
              b_data = c_x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                b_data[b_i] = b_x_data[b_i];
              }

              if (ld == 1.0) {
                if (d1 > d2) {
                  b_loop_ub = 0;
                  vectorUB = 0;
                } else {
                  if (d1 != (int)floor(d1)) {
                    rtIntegerError(d1, &ob_emlrtDCI);
                  }

                  if (((int)d1 < 1) || ((int)d1 > c_loop_ub)) {
                    rtDynamicBoundsError((int)d1, 1, c_loop_ub, &de_emlrtBCI);
                  }

                  b_loop_ub = (int)d1 - 1;
                  if (((int)d2 < 1) || ((int)d2 > c_loop_ub)) {
                    rtDynamicBoundsError((int)d2, 1, c_loop_ub, &ee_emlrtBCI);
                  }

                  vectorUB = (int)d2;
                }

                norm_sign = p - j;
                b_b = (d - 1.0) - j;
                if (norm_sign > b_b) {
                  e_input_sizes_idx_1 = 0;
                  input_sizes_idx_1 = 0;
                } else {
                  if (norm_sign != (int)floor(norm_sign)) {
                    rtIntegerError(norm_sign, &nb_emlrtDCI);
                  }

                  if (((int)norm_sign < 1) || ((int)norm_sign > c_loop_ub)) {
                    rtDynamicBoundsError((int)norm_sign, 1, c_loop_ub,
                                         &be_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = (int)norm_sign - 1;
                  if (((int)b_b < 1) || ((int)b_b > c_loop_ub)) {
                    rtDynamicBoundsError((int)b_b, 1, c_loop_ub, &ce_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)b_b;
                }

                d_input_sizes_idx_1 = vectorUB - b_loop_ub;
                sizes_idx_1 = input_sizes_idx_1 - e_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != sizes_idx_1) &&
                    ((d_input_sizes_idx_1 != 1) && (sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, sizes_idx_1,
                    &t_emlrtECI);
                }

                norm_sign = (double)(c_x->size[1] -
                                     block_exogenous_controls->size[1]) + 1.0;
                if (norm_sign > c_x->size[1]) {
                  b_input_sizes_idx_1 = 0;
                  f_loop_ub = 0;
                } else {
                  scalarLB = (int)norm_sign;
                  if ((norm_sign < 1.0) || (scalarLB > f_loop_ub)) {
                    rtDynamicBoundsError(scalarLB, 1, f_loop_ub, &yd_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = scalarLB - 1;
                  if (f_loop_ub < 1) {
                    rtDynamicBoundsError(f_loop_ub, 1, f_loop_ub, &ae_emlrtBCI);
                  }
                }

                if (d_input_sizes_idx_1 == sizes_idx_1) {
                  scalarLB = z->size[0] * z->size[1];
                  z->size[0] = d_input_sizes_idx_1;
                  z->size[1] = e_loop_ub;
                  emxEnsureCapacity_real_T(z, scalarLB);
                  z_data = z->data;
                  for (b_i = 0; b_i < e_loop_ub; b_i++) {
                    scalarLB = (d_input_sizes_idx_1 / 2) << 1;
                    vectorUB = scalarLB - 2;
                    for (i1 = 0; i1 <= vectorUB; i1 += 2) {
                      _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                    (_mm_loadu_pd
                                     (&block_exogenous_controls_data[(b_loop_ub
                        + i1) + block_exogenous_controls->size[0] * b_i]),
                                     _mm_loadu_pd
                                     (&block_exogenous_controls_data
                                      [(e_input_sizes_idx_1 + i1) +
                                      block_exogenous_controls->size[0] * b_i])));
                    }

                    for (i1 = scalarLB; i1 < d_input_sizes_idx_1; i1++) {
                      z_data[i1 + z->size[0] * b_i] =
                        block_exogenous_controls_data[(b_loop_ub + i1) +
                        block_exogenous_controls->size[0] * b_i] -
                        block_exogenous_controls_data[(e_input_sizes_idx_1 + i1)
                        + block_exogenous_controls->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_1(z, block_exogenous_controls, b_loop_ub,
                                     vectorUB, e_input_sizes_idx_1,
                                     input_sizes_idx_1);
                  z_data = z->data;
                }

                result[0] = b_x->size[0];
                scalarLB = f_loop_ub - b_input_sizes_idx_1;
                result[1] = scalarLB;
                rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &u_emlrtECI);
                result[0] = b_x->size[0];
                for (b_i = 0; b_i < scalarLB; b_i++) {
                  for (i1 = 0; i1 < b_result; i1++) {
                    b_data[i1 + c_x->size[0] * (b_input_sizes_idx_1 + b_i)] =
                      z_data[i1 + result[0] * b_i];
                  }
                }
              }
            }

            if (leads == 1.0) {
              if (d1 > d2) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &mb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                       &wd_emlrtBCI);
                }

                input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d2, 1, shock_series->size[0],
                                       &xd_emlrtBCI);
                }

                scalarLB = (int)d2;
              }

              empty_non_axis_sizes = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (empty_non_axis_sizes) {
                b_loop_ub = c_x->size[0];
              } else {
                b_loop_ub = scalarLB - input_sizes_idx_1;
                if (b_loop_ub == 0) {
                  b_loop_ub = c_x->size[0];
                  if (c_x->size[0] < 0) {
                    b_loop_ub = 0;
                  }
                }
              }

              if ((c_x->size[0] != b_loop_ub) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              vectorUB = scalarLB - input_sizes_idx_1;
              if ((vectorUB != b_loop_ub) && (vectorUB != 0)) {
                b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_empty_non_axis_sizes = (b_loop_ub == 0);
              if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
                d_input_sizes_idx_1 = c_x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (b_empty_non_axis_sizes || (vectorUB != 0)) {
                c_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = vectorUB;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < vectorUB; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    shock_series_data[(input_sizes_idx_1 + i1) +
                    shock_series->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = b_loop_ub;
              vectorUB = d_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_loop_ub; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 + b_loop_ub *
                    b_i];
                }
              }

              scalarLB = c_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_loop_ub; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + b_loop_ub * b_i];
                }
              }

              scalarLB = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = vectorUB;
              emxEnsureCapacity_real_T(c_x, scalarLB);
              b_data = c_x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                b_data[b_i] = b_x_data[b_i];
              }
            }
          }
        }

        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            norm_sign = (p + 1.0) + j;
            b_b = ((double)T - h) + j;
            if (norm_sign > b_b) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &fb_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                     &ld_emlrtBCI);
              }

              input_sizes_idx_1 = (int)norm_sign - 1;
              if (b_b != (int)b_b) {
                rtIntegerError(b_b, &gb_emlrtDCI);
              }

              if (((int)b_b < 1) || ((int)b_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)b_b, 1, shock_series->size[0],
                                     &md_emlrtBCI);
              }

              scalarLB = (int)b_b;
            }

            empty_non_axis_sizes = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (empty_non_axis_sizes) {
              b_input_sizes_idx_1 = c_x->size[0];
            } else {
              b_input_sizes_idx_1 = scalarLB - input_sizes_idx_1;
              if (b_input_sizes_idx_1 == 0) {
                b_input_sizes_idx_1 = c_x->size[0];
                if (c_x->size[0] < 0) {
                  b_input_sizes_idx_1 = 0;
                }
              }
            }

            if ((c_x->size[0] != b_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            vectorUB = scalarLB - input_sizes_idx_1;
            if ((vectorUB != b_input_sizes_idx_1) && (vectorUB != 0)) {
              b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
              d_input_sizes_idx_1 = c_x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (b_empty_non_axis_sizes || (vectorUB != 0)) {
              c_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = vectorUB;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, scalarLB);
            y_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < vectorUB; i1++) {
                y_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                  [(input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = b_input_sizes_idx_1;
            vectorUB = d_input_sizes_idx_1 + c_input_sizes_idx_1;
            b_x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                  b_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                  y_data[i1 + b_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = vectorUB;
            emxEnsureCapacity_real_T(c_x, scalarLB);
            b_data = c_x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              b_data[b_i] = b_x_data[b_i];
            }

            /* leads of MP shocks */
          }
        }

        sum(dummies1);
        sum(dummies2);
        if (h > 0.0) {
          norm_sign = (double)T - h;
          if (p + 1.0 > norm_sign) {
            sizes_idx_1 = -1;
            scalarLB = -1;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &hb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &qd_emlrtBCI);
            }

            sizes_idx_1 = (int)(p + 1.0) - 2;
            if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                   &rd_emlrtBCI);
            }

            scalarLB = (int)norm_sign - 1;
          }

          if (bh->size[1] < 1) {
            rtDynamicBoundsError(1, 1, bh->size[1], &nd_emlrtBCI);
          }

          if (k > bh->size[1]) {
            rtDynamicBoundsError(k, 1, bh->size[1], &od_emlrtBCI);
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &pd_emlrtBCI);
          }

          input_sizes_idx_1 = scalarLB - sizes_idx_1;
          scalarLB = d_shock_series->size[0] * d_shock_series->size[1];
          d_shock_series->size[0] = input_sizes_idx_1;
          d_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(d_shock_series, scalarLB);
          u_data = d_shock_series->data;
          bh_size[1] = k;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              u_data[i1 + d_shock_series->size[0] * b_i] = shock_series_data
                [((sizes_idx_1 + i1) + shock_series->size[0] * b_i) + 1];
            }
          }

          d_dynamic_size_checks(d_shock_series, bh_size, shock_series->size[1],
                                k);
          scalarLB = b->size[0];
          b->size[0] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(b, scalarLB);
          b_data = b->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            b_data[b_i] = 0.0;
          }

          scalarLB = (input_sizes_idx_1 / 2) << 1;
          vectorUB = scalarLB - 2;
          for (b_i = 0; b_i < k; b_i++) {
            norm_sign = bh_data[(bh->size[0] + bh->size[0] * b_i) - 1];
            for (i1 = 0; i1 <= vectorUB; i1 += 2) {
              _mm_storeu_pd(&b_data[i1], _mm_add_pd(_mm_loadu_pd(&b_data[i1]),
                _mm_mul_pd(_mm_loadu_pd(&shock_series_data[((sizes_idx_1 + i1) +
                shock_series->size[0] * b_i) + 1]), _mm_set1_pd(norm_sign))));
            }

            for (i1 = scalarLB; i1 < input_sizes_idx_1; i1++) {
              b_data[i1] += shock_series_data[((sizes_idx_1 + i1) +
                shock_series->size[0] * b_i) + 1] * norm_sign;
            }
          }

          scalarLB = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &o_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            vectorUB = (y->size[0] / 2) << 1;
            input_sizes_idx_1 = vectorUB - 2;
            for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
              _mm_storeu_pd(&b_y_data[b_i], _mm_sub_pd(_mm_loadu_pd
                (&b_y_data[b_i]), _mm_loadu_pd(&b_data[b_i])));
            }

            for (b_i = vectorUB; b_i < scalarLB; b_i++) {
              b_y_data[b_i] -= b_data[b_i];
            }
          } else {
            d_minus(y, b);
          }

          /* subtract off level effect of MP shock to estimate change in parameter */
        }

        ols_fcn(y, c_x, b, u, se);
        b_data = b->data;
      }

      neweywest_fcn(c_x, b, u, h, se);
      u_data = se->data;
      if (iv == 1.0) {
        norm_sign = (double)b->size[0] - l;
        if (norm_sign < 1.0) {
          scalarLB = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &wb_emlrtBCI);
          }

          if ((int)norm_sign > b->size[0]) {
            rtDynamicBoundsError((int)norm_sign, 1, b->size[0], &xb_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(b->size[0], result);
        vectorUB = b->size[0];
        b->size[0] = scalarLB;
        emxEnsureCapacity_real_T(b, vectorUB);
        b_data = b->data;
        norm_sign = (double)se->size[0] - l;
        if (norm_sign < 1.0) {
          scalarLB = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &ub_emlrtBCI);
          }

          if ((int)norm_sign > se->size[0]) {
            rtDynamicBoundsError((int)norm_sign, 1, se->size[0], &vb_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(se->size[0], result);
        vectorUB = se->size[0];
        se->size[0] = scalarLB;
        emxEnsureCapacity_real_T(se, vectorUB);
        u_data = se->data;
      }

      sum(dummies2);
      sum(dummies1);
      if ((leads == 1.0) && (h > 0.0)) {
        norm_sign = (double)k * fmin(p_max, h);
        b_b = (double)b->size[0] - norm_sign;
        if (b_b < 1.0) {
          scalarLB = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &sb_emlrtBCI);
          }

          if (b_b != (int)floor(b_b)) {
            rtIntegerError(b_b, &m_emlrtDCI);
          }

          if (((int)b_b < 1) || ((int)b_b > b->size[0])) {
            rtDynamicBoundsError((int)b_b, 1, b->size[0], &tb_emlrtBCI);
          }

          scalarLB = (int)b_b;
        }

        result[1] = scalarLB;
        indexShapeCheck(b->size[0], result);
        vectorUB = b->size[0];
        b->size[0] = scalarLB;
        emxEnsureCapacity_real_T(b, vectorUB);
        b_data = b->data;
        norm_sign = (double)se->size[0] - norm_sign;
        if (norm_sign < 1.0) {
          scalarLB = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &qb_emlrtBCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &l_emlrtDCI);
          }

          if (((int)norm_sign < 1) || ((int)norm_sign > se->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, se->size[0], &rb_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(se->size[0], result);
        vectorUB = se->size[0];
        se->size[0] = scalarLB;
        emxEnsureCapacity_real_T(se, vectorUB);
        u_data = se->data;
      }

      e_input_sizes_idx_1 = b->size[0];
      if (b->size[0] < 1) {
        rtDynamicBoundsError(1, 1, b->size[0], &gb_emlrtBCI);
      }

      vectorUB = (int)l;
      if ((int)l > b->size[0]) {
        rtDynamicBoundsError((int)l, 1, b->size[0], &hb_emlrtBCI);
      }

      result[1] = (int)l;
      indexShapeCheck(b->size[0], result);
      empty_non_axis_sizes = ((bh->size[0] != 0) && (bh->size[1] != 0));
      if (empty_non_axis_sizes) {
        sizes_idx_1 = bh->size[1];
      } else {
        sizes_idx_1 = (int)l;
      }

      if ((bh->size[1] != sizes_idx_1) && ((bh->size[0] != 0) && (bh->size[1] !=
            0))) {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((int)l != sizes_idx_1) {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if (empty_non_axis_sizes) {
        b_input_sizes_idx_1 = bh->size[0];
      } else {
        b_input_sizes_idx_1 = 0;
      }

      for (b_i = 0; b_i < vectorUB; b_i++) {
        b_bh_data[b_i] = b_data[b_i];
      }

      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = b_input_sizes_idx_1 + 1;
      c_shock_series->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      y_data = c_shock_series->data;
      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
          y_data[i1 + c_shock_series->size[0] * b_i] = bh_data[i1 +
            b_input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        y_data[b_input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
          b_bh_data[b_i];
      }

      input_sizes_idx_1 = c_shock_series->size[0];
      scalarLB = bh->size[0] * bh->size[1];
      bh->size[0] = c_shock_series->size[0];
      bh->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(bh, scalarLB);
      bh_data = bh->data;
      d_input_sizes_idx_1 = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        bh_data[b_i] = y_data[b_i];
      }

      if (b->size[0] < 1) {
        rtDynamicBoundsError(1, 1, b->size[0], &ib_emlrtBCI);
      }

      if ((int)l > b->size[0]) {
        rtDynamicBoundsError((int)l, 1, b->size[0], &jb_emlrtBCI);
      }

      result[1] = (int)l;
      indexShapeCheck(b->size[0], result);
      if ((bh_diff->size[1] != sizes_idx_1) && ((bh_diff->size[0] != 0) &&
           (bh_diff->size[1] != 0))) {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      for (b_i = 0; b_i < vectorUB; b_i++) {
        b_bh_data[b_i] = b_data[b_i];
      }

      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = b_input_sizes_idx_1 + 1;
      c_shock_series->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      y_data = c_shock_series->data;
      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
          y_data[i1 + c_shock_series->size[0] * b_i] = bh_diff_data[i1 +
            b_input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        y_data[b_input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
          b_bh_data[b_i];
      }

      scalarLB = bh_diff->size[0] * bh_diff->size[1];
      bh_diff->size[0] = input_sizes_idx_1;
      bh_diff->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(bh_diff, scalarLB);
      bh_diff_data = bh_diff->data;
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        bh_diff_data[b_i] = y_data[b_i];
      }

      if (h > 0.0) {
        if ((int)l > sizes_idx_1) {
          rtDynamicBoundsError((int)l, 1, sizes_idx_1, &kb_emlrtBCI);
        }

        if ((b_input_sizes_idx_1 < 1) || (b_input_sizes_idx_1 >
             b_input_sizes_idx_1 + 1)) {
          rtDynamicBoundsError(b_input_sizes_idx_1, 1, b_input_sizes_idx_1 + 1,
                               &lb_emlrtBCI);
        }

        if (b_input_sizes_idx_1 + 1 < 1) {
          rtDynamicBoundsError(b_input_sizes_idx_1 + 1, 1, b_input_sizes_idx_1 +
                               1, &mb_emlrtBCI);
        }

        if ((int)l > sizes_idx_1) {
          rtDynamicBoundsError(2, 1, sizes_idx_1, &nb_emlrtBCI);
        }

        bh_size[0] = 1;
        bh_size[1] = (int)l;
        for (b_i = 0; b_i < vectorUB; b_i++) {
          b_bh_data[b_i] = bh_data[(bh->size[0] + bh->size[0] * b_i) - 2] +
            bh_diff_data[(bh_diff->size[0] + bh_diff->size[0] * b_i) - 1];
        }

        result[0] = 1;
        result[1] = (int)l;
        rtSubAssignSizeCheck(&result[0], 2, &bh_size[0], 2, &m_emlrtECI);
        for (b_i = 0; b_i < vectorUB; b_i++) {
          bh_data[(bh->size[0] + bh->size[0] * b_i) - 1] = b_bh_data[b_i];
        }
      }

      if (se->size[0] < 1) {
        rtDynamicBoundsError(1, 1, se->size[0], &ob_emlrtBCI);
      }

      if ((int)l > se->size[0]) {
        rtDynamicBoundsError((int)l, 1, se->size[0], &pb_emlrtBCI);
      }

      result[1] = (int)l;
      indexShapeCheck(se->size[0], result);
      if ((seh->size[1] != sizes_idx_1) && ((seh->size[0] != 0) && (seh->size[1]
            != 0))) {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      for (b_i = 0; b_i < vectorUB; b_i++) {
        b_bh_data[b_i] = u_data[b_i];
      }

      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = input_sizes_idx_1;
      c_shock_series->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      y_data = c_shock_series->data;
      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
          y_data[i1 + c_shock_series->size[0] * b_i] = seh_data[i1 +
            b_input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        y_data[b_input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
          b_bh_data[b_i];
      }

      scalarLB = seh->size[0] * seh->size[1];
      seh->size[0] = input_sizes_idx_1;
      seh->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(seh, scalarLB);
      seh_data = seh->data;
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        seh_data[b_i] = y_data[b_i];
      }

      empty_non_axis_sizes = ((prmtr_point_store->size[0] != 0) &&
        (prmtr_point_store->size[1] != 0));
      if (empty_non_axis_sizes) {
        b_input_sizes_idx_1 = prmtr_point_store->size[1];
      } else if (b->size[0] != 0) {
        b_input_sizes_idx_1 = b->size[0];
      } else {
        b_input_sizes_idx_1 = prmtr_point_store->size[1];
      }

      if ((prmtr_point_store->size[1] != b_input_sizes_idx_1) &&
          ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] != 0)))
      {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b->size[0] != b_input_sizes_idx_1) && (b->size[0] != 0)) {
        b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      b_empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
      if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
        sizes_idx_1 = prmtr_point_store->size[0];
      } else {
        sizes_idx_1 = 0;
      }

      if (b_empty_non_axis_sizes || (b->size[0] != 0)) {
        d_input_sizes_idx_1 = 1;
      } else {
        d_input_sizes_idx_1 = 0;
      }

      scalarLB = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = b->size[0];
      emxEnsureCapacity_real_T(b_y, scalarLB);
      y_data = b_y->data;
      for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
        y_data[b_i] = b_data[b_i];
      }

      vectorUB = sizes_idx_1 + d_input_sizes_idx_1;
      scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = vectorUB;
      b_irf_diff_store->size[1] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
      b_irf_diff_store_data = b_irf_diff_store->data;
      for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
            prmtr_point_store_data[i1 + sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
          b_irf_diff_store_data[sizes_idx_1 + b_irf_diff_store->size[0] * b_i] =
            y_data[d_input_sizes_idx_1 * b_i];
        }
      }

      scalarLB = prmtr_point_store->size[0] * prmtr_point_store->size[1];
      prmtr_point_store->size[0] = vectorUB;
      prmtr_point_store->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(prmtr_point_store, scalarLB);
      prmtr_point_store_data = prmtr_point_store->data;
      scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (b_i = 0; b_i < scalarLB; b_i++) {
        prmtr_point_store_data[b_i] = b_irf_diff_store_data[b_i];
      }
    }

    empty_non_axis_sizes = ((irf_diff_store->size[0] != 0) &&
      (irf_diff_store->size[1] != 0));
    if (empty_non_axis_sizes) {
      vectorUB = irf_diff_store->size[0];
    } else if ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0)) {
      vectorUB = bh_diff->size[0];
    } else {
      vectorUB = irf_diff_store->size[0];
      if (bh_diff->size[0] > irf_diff_store->size[0]) {
        vectorUB = bh_diff->size[0];
      }
    }

    if ((irf_diff_store->size[0] != vectorUB) && ((irf_diff_store->size[0] != 0)
         && (irf_diff_store->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((bh_diff->size[0] != vectorUB) && ((bh_diff->size[0] != 0) &&
         (bh_diff->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_empty_non_axis_sizes = (vectorUB == 0);
    if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
      input_sizes_idx_1 = irf_diff_store->size[1];
    } else {
      input_sizes_idx_1 = 0;
    }

    if (b_empty_non_axis_sizes || ((bh_diff->size[0] != 0) && (bh_diff->size[1]
          != 0))) {
      c_input_sizes_idx_1 = (signed char)bh_diff->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = vectorUB;
    b_input_sizes_idx_1 = input_sizes_idx_1 + c_input_sizes_idx_1;
    b_irf_diff_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < vectorUB; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
          irf_diff_store_data[i1 + vectorUB * b_i];
      }
    }

    scalarLB = c_input_sizes_idx_1;
    for (b_i = 0; b_i < scalarLB; b_i++) {
      for (i1 = 0; i1 < vectorUB; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * (b_i +
          input_sizes_idx_1)] = bh_diff_data[i1 + vectorUB * b_i];
      }
    }

    scalarLB = irf_diff_store->size[0] * irf_diff_store->size[1];
    irf_diff_store->size[0] = b_irf_diff_store->size[0];
    irf_diff_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(irf_diff_store, scalarLB);
    irf_diff_store_data = irf_diff_store->data;
    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (b_i = 0; b_i < scalarLB; b_i++) {
      irf_diff_store_data[b_i] = b_irf_diff_store_data[b_i];
    }

    empty_non_axis_sizes = ((se_store->size[0] != 0) && (se_store->size[1] != 0));
    if (empty_non_axis_sizes) {
      vectorUB = se_store->size[0];
    } else if ((seh->size[0] != 0) && (seh->size[1] != 0)) {
      vectorUB = seh->size[0];
    } else {
      vectorUB = se_store->size[0];
      if (seh->size[0] > se_store->size[0]) {
        vectorUB = seh->size[0];
      }
    }

    if ((se_store->size[0] != vectorUB) && ((se_store->size[0] != 0) &&
         (se_store->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((seh->size[0] != vectorUB) && ((seh->size[0] != 0) && (seh->size[1] != 0)))
    {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_empty_non_axis_sizes = (vectorUB == 0);
    if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
      input_sizes_idx_1 = se_store->size[1];
    } else {
      input_sizes_idx_1 = 0;
    }

    if (b_empty_non_axis_sizes || ((seh->size[0] != 0) && (seh->size[1] != 0)))
    {
      sizes_idx_1 = seh->size[1];
    } else {
      sizes_idx_1 = 0;
    }

    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = vectorUB;
    b_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
    b_irf_diff_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < vectorUB; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
          se_store_data[i1 + vectorUB * b_i];
      }
    }

    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < vectorUB; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * (b_i +
          input_sizes_idx_1)] = seh_data[i1 + vectorUB * b_i];
      }
    }

    scalarLB = se_store->size[0] * se_store->size[1];
    se_store->size[0] = b_irf_diff_store->size[0];
    se_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(se_store, scalarLB);
    se_store_data = se_store->data;
    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (b_i = 0; b_i < scalarLB; b_i++) {
      se_store_data[b_i] = b_irf_diff_store_data[b_i];
    }

    i++;
  }

  emxFree_real_T(&c_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_x);
  emxFree_real_T(&c_block_exogenous_controls);
  emxFree_real_T(&d_shock_series);
  emxFree_boolean_T(&b_block_exogenous_controls);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irf_diff_store);
  emxFree_real_T(&a);
  emxFree_real_T(&varargin_1);
  emxFree_real_T(&b_y);
  emxFree_real_T(&r1);
  emxFree_boolean_T(&r);
  emxFree_real_T(&se);
  emxFree_real_T(&u);
  emxFree_real_T(&b);
  emxFree_real_T(&z);
  emxFree_real_T(&x);
  emxFree_real_T(&instrumented_variables);
  emxFree_real_T(&y);
  emxFree_real_T(&seh);
  emxFree_real_T(&bh_diff);
  emxFree_real_T(&bh);
  emxFree_real_T(&x_other_lags);
}

/* End of code generation (CLP_diff_fcn.c) */
