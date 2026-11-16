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
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "eml_mtimes_helper.h"
#include "indexShapeCheck.h"
#include "isequal.h"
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

/* Function Declarations */
static void binary_expand_op_43(double in1_data[], int in1_size[2], const
  emxArray_real_T *in2, int in3, const emxArray_real_T *in4, int in5);

/* Function Definitions */
static void binary_expand_op_43(double in1_data[], int in1_size[2], const
  emxArray_real_T *in2, int in3, const emxArray_real_T *in4, int in5)
{
  const double *in2_data;
  const double *in4_data;
  int b_in2;
  int b_in4;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in4_data = in4->data;
  in2_data = in2->data;
  b_in2 = in2->size[0];
  b_in4 = in4->size[0];
  in1_size[0] = 1;
  if (in5 == 1) {
    loop_ub = in3;
  } else {
    loop_ub = in5;
  }

  in1_size[1] = loop_ub;
  stride_0_1 = (in3 != 1);
  stride_1_1 = (in5 != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[(b_in2 + in2->size[0] * (i * stride_0_1)) - 2] +
      in4_data[(b_in4 + in4->size[0] * (i * stride_1_1)) - 1];
  }
}

void CLP_diff_fcn(const emxArray_real_T *endogenous_variables, const
                  emxArray_real_T *block_exogenous_controls, const
                  emxArray_real_T *shock_series, double l, const emxArray_real_T
                  *dummies1, const emxArray_real_T *dummies2, const double
                  norm_sign_data[], int norm_sign_size, double iv, double h_max,
                  double p, double ld, double leads, double ps, double trend,
                  emxArray_real_T *irf_diff_store, emxArray_real_T *se_store,
                  emxArray_real_T *prmtr_point_store, emxArray_real_T *b1)
{
  static rtBoundsCheckInfo ab_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 263,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 194,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 263,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 189,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 262,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 235,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 189,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 262,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 235,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 248,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 153,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 248,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 175,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 153,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 247,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 175,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 150,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 189,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 247,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 172,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 150,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 187,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 172,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 211,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 187,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 134,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 163,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 211,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 163,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 207,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 269,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 207,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo m_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 70,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 271,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 134,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 76,/* lineNo */
    "norm_sign",                       /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 271,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 108,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 76,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 207,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 205,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 165,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 205,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 269,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 196,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 269,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 196,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 269,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 266,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 196,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 266,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 235,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 194,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 172,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 63,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo b_emlrtDCI = { 76,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 163,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 65,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo c_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 165,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 165,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 159,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 159,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 100,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 221,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 221,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 235,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 89,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 153,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 118,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 118,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 263,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 262,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 211,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 134,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 207,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 134,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 207,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 108,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 205,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 84,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 196,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 84,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 196,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 82,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 194,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 189,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 80,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 189,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 187,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 150,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 175,/* lineNo */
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

  static rtEqualityCheckInfo m_emlrtECI = { 2,/* nDims */
    269,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { -1,/* nDims */
    269,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { 1,/* nDims */
    159,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { 1,/* nDims */
    235,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { 1,/* nDims */
    189,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo r_emlrtECI = { -1,/* nDims */
    189,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo s_emlrtECI = { 1,/* nDims */
    196,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo t_emlrtECI = { -1,/* nDims */
    196,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo u_emlrtECI = { 1,/* nDims */
    207,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo v_emlrtECI = { -1,/* nDims */
    207,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  emxArray_boolean_T *b_shock_series;
  emxArray_boolean_T *r;
  emxArray_real_T *a;
  emxArray_real_T *b;
  emxArray_real_T *b_block_exogenous_controls;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irf_diff_store;
  emxArray_real_T *b_x;
  emxArray_real_T *bh;
  emxArray_real_T *bh_diff;
  emxArray_real_T *c_shock_series;
  emxArray_real_T *c_x;
  emxArray_real_T *d_shock_series;
  emxArray_real_T *grp;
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
  double tmp_data[2];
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
  double *bh_data;
  double *bh_diff_data;
  double *grp_data;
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
  int result[2];
  int tmp_size[2];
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
  emxInit_real_T(&grp, 2);
  grp_data = grp->data;
  emxInit_real_T(&x, 2);
  emxInit_real_T(&z, 2);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&u, 1);
  emxInit_real_T(&se, 1);
  emxInit_boolean_T(&r, 1);
  emxInit_real_T(&r1, 2);
  emxInit_real_T(&varargin_1, 2);
  emxInit_real_T(&a, 2);
  emxInit_real_T(&b_irf_diff_store, 2);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_real_T(&d_shock_series, 2);
  emxInit_real_T(&b_block_exogenous_controls, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&c_x, 2);
  while (i <= N) {
    int b_input_sizes_idx_0;
    int input_sizes_idx_0;
    int input_sizes_idx_1;
    int scalarLB;
    int sizes_idx_1;
    signed char b_input_sizes_idx_1;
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
      double b_bh_data[2];
      double c_b;
      double norm_sign;
      int b_sizes_idx_1;
      int c_input_sizes_idx_1;
      p = p_max;

      /* reset back to original p if changed for long differences */
      if (ld == 1.0) {
        p = p_max + 1.0;
        norm_sign = ((p_max + 1.0) + 1.0) + h;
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
                                 &nf_emlrtBCI);
          }

          input_sizes_idx_1 = (int)norm_sign - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &of_emlrtBCI);
          }

          scalarLB = T;
        }

        norm_sign = ((double)T - h) - 1.0;
        if (((p_max + 1.0) + 1.0) - 1.0 > norm_sign) {
          sizes_idx_1 = 0;
          input_sizes_idx_0 = 0;
        } else {
          if (((p_max + 1.0) + 1.0) - 1.0 != (int)floor(((p_max + 1.0) + 1.0) -
               1.0)) {
            rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &yb_emlrtDCI);
          }

          if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) || ((int)(((p_max + 1.0)
                 + 1.0) - 1.0) > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &lf_emlrtBCI);
          }

          sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
          if (((int)norm_sign < 1) || ((int)norm_sign >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, endogenous_variables->size[0],
                                 &mf_emlrtBCI);
          }

          input_sizes_idx_0 = (int)norm_sign;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &m_emlrtBCI);
        }

        c_input_sizes_idx_1 = scalarLB - input_sizes_idx_1;
        b_input_sizes_idx_0 = input_sizes_idx_0 - sizes_idx_1;
        if ((c_input_sizes_idx_1 != b_input_sizes_idx_0) &&
            ((c_input_sizes_idx_1 != 1) && (b_input_sizes_idx_0 != 1))) {
          emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1, b_input_sizes_idx_0,
            &b_emlrtECI);
        }

        if (c_input_sizes_idx_1 == b_input_sizes_idx_0) {
          scalarLB = y->size[0];
          y->size[0] = c_input_sizes_idx_1;
          emxEnsureCapacity_real_T(y, scalarLB);
          y_data = y->data;
          scalarLB = (c_input_sizes_idx_1 / 2) << 1;
          input_sizes_idx_0 = scalarLB - 2;
          for (b_i = 0; b_i <= input_sizes_idx_0; b_i += 2) {
            _mm_storeu_pd(&y_data[b_i], _mm_sub_pd(_mm_loadu_pd
              (&endogenous_variables_data[(input_sizes_idx_1 + b_i) +
               endogenous_variables->size[0] * (i - 1)]), _mm_loadu_pd
              (&endogenous_variables_data[(sizes_idx_1 + b_i) +
               endogenous_variables->size[0] * (i - 1)])));
          }

          for (b_i = scalarLB; b_i < c_input_sizes_idx_1; b_i++) {
            y_data[b_i] = endogenous_variables_data[(input_sizes_idx_1 + b_i) +
              endogenous_variables->size[0] * (i - 1)] -
              endogenous_variables_data[(sizes_idx_1 + b_i) +
              endogenous_variables->size[0] * (i - 1)];
          }
        } else {
          binary_expand_op_9(y, endogenous_variables, input_sizes_idx_1,
                             scalarLB, i, sizes_idx_1, input_sizes_idx_0);
          y_data = y->data;
        }
      } else {
        norm_sign = (p_max + 1.0) + h;
        if (norm_sign > T) {
          b_input_sizes_idx_0 = 0;
          scalarLB = 0;
        } else {
          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &bc_emlrtDCI);
          }

          if (((int)norm_sign < 1) || ((int)norm_sign >
               endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, endogenous_variables->size[0],
                                 &qf_emlrtBCI);
          }

          b_input_sizes_idx_0 = (int)norm_sign - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &rf_emlrtBCI);
          }

          scalarLB = T;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &pf_emlrtBCI);
        }

        input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
        scalarLB = y->size[0];
        y->size[0] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(y, scalarLB);
        y_data = y->data;
        for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
          y_data[b_i] = endogenous_variables_data[(b_input_sizes_idx_0 + b_i) +
            endogenous_variables->size[0] * (i - 1)];
        }
      }

      if (iv == 1.0) {
        __m128d r2;
        __m128d r3;
        double d;
        int b_loop_ub;
        int b_result;
        int b_scalarLB;
        int d_input_sizes_idx_1;
        int loop_ub;
        bool b_b1;
        if (N < 1) {
          rtDynamicBoundsError(1, 1, N, &n_emlrtBCI);
        }

        norm_sign = norm_sign_data[0];
        loop_ub = endogenous_variables->size[0];
        scalarLB = b->size[0];
        b->size[0] = endogenous_variables->size[0];
        emxEnsureCapacity_real_T(b, scalarLB);
        b_data = b->data;
        b_scalarLB = (endogenous_variables->size[0] / 2) << 1;
        scalarLB = b_scalarLB - 2;
        for (b_i = 0; b_i <= scalarLB; b_i += 2) {
          _mm_storeu_pd(&b_data[b_i], _mm_mul_pd(_mm_set1_pd(norm_sign),
            _mm_loadu_pd(&endogenous_variables_data[b_i])));
        }

        for (b_i = b_scalarLB; b_i < loop_ub; b_i++) {
          b_data[b_i] = norm_sign * endogenous_variables_data[b_i];
        }

        scalarLB = b->size[0];
        input_sizes_idx_0 = instrumented_variables->size[0] *
          instrumented_variables->size[1];
        instrumented_variables->size[0] = b->size[0];
        instrumented_variables->size[1] = 1;
        emxEnsureCapacity_real_T(instrumented_variables, input_sizes_idx_0);
        instrumented_variables_data = instrumented_variables->data;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          instrumented_variables_data[b_i] = b_data[b_i];
        }

        if (l > 1.0) {
          instrumented_variables->size[0] = 0;
          instrumented_variables->size[1] = 1;
          c_input_sizes_idx_1 = b_scalarLB - 2;
          for (m = 0; m < 2; m++) {
            norm_sign = (((double)m + 1.0) - 1.0) * group_size + 1.0;
            c_b = ((double)m + 1.0) * group_size;
            if (rtIsNaN(norm_sign) || rtIsNaN(c_b)) {
              scalarLB = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, scalarLB);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (c_b < norm_sign) {
              grp->size[0] = 1;
              grp->size[1] = 0;
            } else if ((rtIsInf(norm_sign) || rtIsInf(c_b)) && (norm_sign == c_b))
            {
              scalarLB = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, scalarLB);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (floor(norm_sign) == norm_sign) {
              scalarLB = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              b_input_sizes_idx_0 = (int)(c_b - norm_sign);
              grp->size[1] = b_input_sizes_idx_0 + 1;
              emxEnsureCapacity_real_T(grp, scalarLB);
              grp_data = grp->data;
              scalarLB = ((b_input_sizes_idx_0 + 1) / 2) << 1;
              input_sizes_idx_0 = scalarLB - 2;
              for (b_i = 0; b_i <= input_sizes_idx_0; b_i += 2) {
                dv[0] = b_i;
                dv[1] = b_i + 1;
                r2 = _mm_loadu_pd(&dv[0]);
                _mm_storeu_pd(&grp_data[b_i], _mm_add_pd(_mm_set1_pd(norm_sign),
                  r2));
              }

              for (b_i = scalarLB; b_i <= b_input_sizes_idx_0; b_i++) {
                grp_data[b_i] = norm_sign + (double)b_i;
              }
            } else {
              eml_float_colon(norm_sign, c_b, grp);
              grp_data = grp->data;
            }

            /* side m's own group of instrument columns within shock_series */
            if (m + 1 > norm_sign_size) {
              rtDynamicBoundsError(m + 1, 1, norm_sign_size, &o_emlrtBCI);
            }

            norm_sign = norm_sign_data[m];
            scalarLB = b->size[0];
            b->size[0] = loop_ub;
            emxEnsureCapacity_real_T(b, scalarLB);
            b_data = b->data;
            for (b_i = 0; b_i <= c_input_sizes_idx_1; b_i += 2) {
              _mm_storeu_pd(&b_data[b_i], _mm_mul_pd(_mm_set1_pd(norm_sign),
                _mm_loadu_pd(&endogenous_variables_data[b_i])));
            }

            for (b_i = b_scalarLB; b_i < loop_ub; b_i++) {
              b_data[b_i] = norm_sign * endogenous_variables_data[b_i];
            }

            input_sizes_idx_0 = shock_series->size[0];
            scalarLB = b_shock_series->size[0] * b_shock_series->size[1];
            b_shock_series->size[0] = shock_series->size[0];
            b_input_sizes_idx_0 = grp->size[1];
            b_shock_series->size[1] = grp->size[1];
            emxEnsureCapacity_boolean_T(b_shock_series, scalarLB);
            b_shock_series_data = b_shock_series->data;
            for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                if (grp_data[b_i] != (int)floor(grp_data[b_i])) {
                  rtIntegerError(grp_data[b_i], &b_emlrtDCI);
                }

                scalarLB = (int)grp_data[b_i];
                if ((scalarLB < 1) || (scalarLB > k)) {
                  rtDynamicBoundsError(scalarLB, 1, k, &p_emlrtBCI);
                }

                b_shock_series_data[i1 + b_shock_series->size[0] * b_i] =
                  (shock_series_data[i1 + shock_series->size[0] * (scalarLB - 1)]
                   > 0.0);
              }
            }

            b_any(b_shock_series, r);
            b_shock_series_data = r->data;
            b_input_sizes_idx_0 = b->size[0];
            if ((b->size[0] != r->size[0]) && ((b->size[0] != 1) && (r->size[0]
                  != 1))) {
              emlrtDimSizeImpxCheckR2021b(b->size[0], r->size[0], &c_emlrtECI);
            }

            if (b->size[0] == r->size[0]) {
              for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
                b_data[i1] *= (double)b_shock_series_data[i1];
              }
            } else {
              binary_expand_op_6(b, r);
              b_data = b->data;
            }

            b_b = ((instrumented_variables->size[0] != 0) &&
                   (instrumented_variables->size[1] != 0));
            if (b_b) {
              b_input_sizes_idx_0 = instrumented_variables->size[0];
            } else if (b->size[0] != 0) {
              b_input_sizes_idx_0 = b->size[0];
            } else {
              b_input_sizes_idx_0 = instrumented_variables->size[0];
            }

            if ((instrumented_variables->size[0] != b_input_sizes_idx_0) &&
                ((instrumented_variables->size[0] != 0) &&
                 (instrumented_variables->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b->size[0] != b_input_sizes_idx_0) && (b->size[0] != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_0 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_0 = instrumented_variables->size[1];
            } else {
              input_sizes_idx_0 = 0;
            }

            if (empty_non_axis_sizes || (b->size[0] != 0)) {
              input_sizes_idx_1 = 1;
            } else {
              input_sizes_idx_1 = 0;
            }

            scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = b_input_sizes_idx_0;
            sizes_idx_1 = input_sizes_idx_0 + input_sizes_idx_1;
            b_irf_diff_store->size[1] = sizes_idx_1;
            emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                  instrumented_variables_data[i1 + b_input_sizes_idx_0 * b_i];
              }
            }

            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] *
                  input_sizes_idx_0] = b_data[i1];
              }
            }

            scalarLB = instrumented_variables->size[0] *
              instrumented_variables->size[1];
            instrumented_variables->size[0] = b_irf_diff_store->size[0];
            instrumented_variables->size[1] = sizes_idx_1;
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
          b_sizes_idx_1 = 0;
          c_input_sizes_idx_1 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &v_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, instrumented_variables->
                                 size[0], &cd_emlrtBCI);
          }

          b_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)d, 1, instrumented_variables->size[0],
                                 &dd_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)d;
        }

        if (p > d - 1.0) {
          b_scalarLB = 0;
          input_sizes_idx_0 = 0;
        } else {
          if (p != (int)floor(p)) {
            rtIntegerError(p, &u_emlrtDCI);
          }

          if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                 &ad_emlrtBCI);
          }

          b_scalarLB = (int)p - 1;
          if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(d - 1.0), 1, instrumented_variables->
                                 size[0], &bd_emlrtBCI);
          }

          input_sizes_idx_0 = (int)(d - 1.0);
        }

        d_input_sizes_idx_1 = c_input_sizes_idx_1 - b_sizes_idx_1;
        input_sizes_idx_1 = input_sizes_idx_0 - b_scalarLB;
        if ((d_input_sizes_idx_1 != input_sizes_idx_1) && ((d_input_sizes_idx_1
              != 1) && (input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, input_sizes_idx_1,
            &d_emlrtECI);
        }

        norm_sign = ((double)T - p) - h;
        if (norm_sign < 1.0) {
          grp->size[0] = 1;
          grp->size[1] = 0;
        } else {
          scalarLB = grp->size[0] * grp->size[1];
          grp->size[0] = 1;
          grp->size[1] = (int)(norm_sign - 1.0) + 1;
          emxEnsureCapacity_real_T(grp, scalarLB);
          grp_data = grp->data;
          scalarLB = (int)(norm_sign - 1.0);
          b_input_sizes_idx_0 = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
          sizes_idx_1 = b_input_sizes_idx_0 - 2;
          for (b_i = 0; b_i <= sizes_idx_1; b_i += 2) {
            dv[0] = b_i;
            dv[1] = b_i + 1;
            r2 = _mm_loadu_pd(&dv[0]);
            _mm_storeu_pd(&grp_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
          }

          for (b_i = b_input_sizes_idx_0; b_i <= scalarLB; b_i++) {
            grp_data[b_i] = (double)b_i + 1.0;
          }
        }

        if (d_input_sizes_idx_1 == input_sizes_idx_1) {
          scalarLB = varargin_1->size[0] * varargin_1->size[1];
          varargin_1->size[0] = d_input_sizes_idx_1;
          b_input_sizes_idx_0 = instrumented_variables->size[1];
          varargin_1->size[1] = instrumented_variables->size[1];
          emxEnsureCapacity_real_T(varargin_1, scalarLB);
          b_data = varargin_1->data;
          for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
            scalarLB = (d_input_sizes_idx_1 / 2) << 1;
            input_sizes_idx_0 = scalarLB - 2;
            for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
              r2 = _mm_loadu_pd(&instrumented_variables_data[(b_sizes_idx_1 + i1)
                                + instrumented_variables->size[0] * b_i]);
              r3 = _mm_loadu_pd(&instrumented_variables_data[(b_scalarLB + i1) +
                                instrumented_variables->size[0] * b_i]);
              _mm_storeu_pd(&b_data[i1 + varargin_1->size[0] * b_i], _mm_sub_pd
                            (r2, r3));
            }

            for (i1 = scalarLB; i1 < d_input_sizes_idx_1; i1++) {
              b_data[i1 + varargin_1->size[0] * b_i] =
                instrumented_variables_data[(b_sizes_idx_1 + i1) +
                instrumented_variables->size[0] * b_i] -
                instrumented_variables_data[(b_scalarLB + i1) +
                instrumented_variables->size[0] * b_i];
            }
          }
        } else {
          binary_expand_op_10(varargin_1, instrumented_variables, b_sizes_idx_1,
                              c_input_sizes_idx_1, b_scalarLB, input_sizes_idx_0);
          b_data = varargin_1->data;
        }

        if (!(norm_sign >= 0.0)) {
          rtNonNegativeError(norm_sign, &c_emlrtDCI);
        }

        if (norm_sign != (int)floor(norm_sign)) {
          rtIntegerError(norm_sign, &d_emlrtDCI);
        }

        input_sizes_idx_0 = grp->size[1];
        scalarLB = u->size[0];
        u->size[0] = grp->size[1];
        emxEnsureCapacity_real_T(u, scalarLB);
        u_data = u->data;
        for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
          u_data[b_i] = grp_data[b_i];
        }

        repmat(u, trend, z);
        z_data = z->data;
        b_b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
        if (b_b) {
          b_input_sizes_idx_0 = varargin_1->size[0];
        } else if ((int)norm_sign != 0) {
          b_input_sizes_idx_0 = (int)norm_sign;
        } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
          b_input_sizes_idx_0 = z->size[0];
        } else {
          b_input_sizes_idx_0 = varargin_1->size[0];
          if ((int)norm_sign > varargin_1->size[0]) {
            b_input_sizes_idx_0 = (int)norm_sign;
          }

          if (z->size[0] > b_input_sizes_idx_0) {
            b_input_sizes_idx_0 = z->size[0];
          }
        }

        if ((varargin_1->size[0] != b_input_sizes_idx_0) && ((varargin_1->size[0]
              != 0) && (varargin_1->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if (((int)norm_sign != b_input_sizes_idx_0) && ((int)norm_sign != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((z->size[0] != b_input_sizes_idx_0) && ((z->size[0] != 0) &&
             (z->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (b_input_sizes_idx_0 == 0);
        if (empty_non_axis_sizes || b_b) {
          c_input_sizes_idx_1 = varargin_1->size[1];
        } else {
          c_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((int)norm_sign != 0)) {
          b_input_sizes_idx_1 = 1;
        } else {
          b_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0))) {
          sizes_idx_1 = z->size[1];
        } else {
          sizes_idx_1 = 0;
        }

        scalarLB = x->size[0] * x->size[1];
        x->size[0] = b_input_sizes_idx_0;
        x->size[1] = (c_input_sizes_idx_1 + b_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, scalarLB);
        x_data = x->data;
        for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
            x_data[i1 + x->size[0] * b_i] = b_data[i1 + b_input_sizes_idx_0 *
              b_i];
          }
        }

        scalarLB = b_input_sizes_idx_1;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
            x_data[i1 + x->size[0] * c_input_sizes_idx_1] = 1.0;
          }
        }

        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
            x_data[i1 + x->size[0] * ((b_i + c_input_sizes_idx_1) +
              b_input_sizes_idx_1)] = z_data[i1 + b_input_sizes_idx_0 * b_i];
          }
        }

        /* OCR, constant, time trend */
        b_b1 = !isequal(block_exogenous_controls);
        if (b_b1) {
          if (p + 1.0 > d) {
            b_input_sizes_idx_0 = 0;
            scalarLB = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &t_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &xc_emlrtBCI);
            }

            b_input_sizes_idx_0 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                   &yc_emlrtBCI);
            }

            scalarLB = (int)d;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                 != 0)) {
              input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_0 > x->size[0]) {
                input_sizes_idx_1 = input_sizes_idx_0;
              }
            }
          }

          if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
          if ((input_sizes_idx_0 != input_sizes_idx_1) && ((input_sizes_idx_0 !=
                0) && (block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            c_input_sizes_idx_1 = x->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            b_input_sizes_idx_1 = (signed char)block_exogenous_controls->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          scalarLB = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = input_sizes_idx_0;
          b_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_block_exogenous_controls, scalarLB);
          u_data = b_block_exogenous_controls->data;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              u_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                block_exogenous_controls_data[(b_input_sizes_idx_0 + i1) +
                block_exogenous_controls->size[0] * b_i];
            }
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = input_sizes_idx_1;
          b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
          b_x->size[1] = b_result;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + input_sizes_idx_1 *
                b_i];
            }
          }

          scalarLB = b_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                u_data[i1 + input_sizes_idx_1 * b_i];
            }
          }

          d_input_sizes_idx_1 = b_x->size[0];
          scalarLB = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_result;
          emxEnsureCapacity_real_T(x, scalarLB);
          x_data = x->data;
          scalarLB = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < scalarLB; b_i++) {
            x_data[b_i] = b_x_data[b_i];
          }

          if (ld == 1.0) {
            if (p + 1.0 > d) {
              c_input_sizes_idx_1 = 0;
              b_input_sizes_idx_0 = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &s_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &vc_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &wc_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)d;
            }

            if (p > d - 1.0) {
              b_sizes_idx_1 = 0;
              input_sizes_idx_0 = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &r_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)p, 1, block_exogenous_controls->size[0],
                                     &tc_emlrtBCI);
              }

              b_sizes_idx_1 = (int)p - 1;
              if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(d - 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &uc_emlrtBCI);
              }

              input_sizes_idx_0 = (int)(d - 1.0);
            }

            sizes_idx_1 = b_input_sizes_idx_0 - c_input_sizes_idx_1;
            input_sizes_idx_1 = input_sizes_idx_0 - b_sizes_idx_1;
            if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                 (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                &e_emlrtECI);
            }

            norm_sign = (double)(x->size[1] - block_exogenous_controls->size[1])
              + 1.0;
            if (norm_sign > x->size[1]) {
              b_scalarLB = 0;
              b_result = 0;
            } else {
              scalarLB = (int)norm_sign;
              if ((norm_sign < 1.0) || (scalarLB > b_result)) {
                rtDynamicBoundsError(scalarLB, 1, b_result, &rc_emlrtBCI);
              }

              b_scalarLB = scalarLB - 1;
              if (b_result < 1) {
                rtDynamicBoundsError(b_result, 1, b_result, &sc_emlrtBCI);
              }
            }

            if (sizes_idx_1 == input_sizes_idx_1) {
              scalarLB = r1->size[0] * r1->size[1];
              r1->size[0] = sizes_idx_1;
              r1->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(r1, scalarLB);
              u_data = r1->data;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                scalarLB = (sizes_idx_1 / 2) << 1;
                b_input_sizes_idx_0 = scalarLB - 2;
                for (i1 = 0; i1 <= b_input_sizes_idx_0; i1 += 2) {
                  _mm_storeu_pd(&u_data[i1 + r1->size[0] * b_i], _mm_sub_pd
                                (_mm_loadu_pd(&block_exogenous_controls_data
                    [(c_input_sizes_idx_1 + i1) + block_exogenous_controls->
                    size[0] * b_i]), _mm_loadu_pd
                                 (&block_exogenous_controls_data[(b_sizes_idx_1
                    + i1) + block_exogenous_controls->size[0] * b_i])));
                }

                for (i1 = scalarLB; i1 < sizes_idx_1; i1++) {
                  u_data[i1 + r1->size[0] * b_i] =
                    block_exogenous_controls_data[(c_input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i] -
                    block_exogenous_controls_data[(b_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_10(r1, block_exogenous_controls,
                                  c_input_sizes_idx_1, b_input_sizes_idx_0,
                                  b_sizes_idx_1, input_sizes_idx_0);
              u_data = r1->data;
            }

            result[0] = b_x->size[0];
            scalarLB = b_result - b_scalarLB;
            result[1] = scalarLB;
            rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &f_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                x_data[i1 + x->size[0] * (b_scalarLB + b_i)] = u_data[i1 +
                  result[0] * b_i];
              }
            }
          }
        }

        for (j = 1.0; j <= p_max; j++) {
          norm_sign = (p + 1.0) - j;
          c_b = d - j;
          if (norm_sign > c_b) {
            b_input_sizes_idx_0 = 0;
            scalarLB = 0;
          } else {
            if (norm_sign != (int)floor(norm_sign)) {
              rtIntegerError(norm_sign, &j_emlrtDCI);
            }

            if (((int)norm_sign < 1) || ((int)norm_sign > loop_ub)) {
              rtDynamicBoundsError((int)norm_sign, 1, loop_ub, &fb_emlrtBCI);
            }

            b_input_sizes_idx_0 = (int)norm_sign - 1;
            if (((int)c_b < 1) || ((int)c_b > loop_ub)) {
              rtDynamicBoundsError((int)c_b, 1, loop_ub, &gb_emlrtBCI);
            }

            scalarLB = (int)c_b;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            b_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != 0) && (endogenous_variables->size[1] != 0))
            {
              b_sizes_idx_1 = input_sizes_idx_0;
            } else {
              b_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_0 > x->size[0]) {
                b_sizes_idx_1 = input_sizes_idx_0;
              }
            }
          }

          if ((x->size[0] != b_sizes_idx_1) && ((x->size[0] != 0) && (x->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
          if ((input_sizes_idx_0 != b_sizes_idx_1) && ((input_sizes_idx_0 != 0) &&
               (endogenous_variables->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            c_input_sizes_idx_1 = x->size[1];
          } else {
            c_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
               (endogenous_variables->size[1] != 0))) {
            b_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          scalarLB = b_endogenous_variables->size[0] *
            b_endogenous_variables->size[1];
          b_endogenous_variables->size[0] = input_sizes_idx_0;
          b_endogenous_variables->size[1] = N;
          emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
          u_data = b_endogenous_variables->data;
          for (b_i = 0; b_i < N; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                endogenous_variables_data[(b_input_sizes_idx_0 + i1) +
                endogenous_variables->size[0] * b_i];
            }
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = b_sizes_idx_1;
          b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
          b_x->size[1] = b_result;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + b_sizes_idx_1 *
                b_i];
            }
          }

          scalarLB = b_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                u_data[i1 + b_sizes_idx_1 * b_i];
            }
          }

          d_input_sizes_idx_1 = b_x->size[0];
          scalarLB = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_result;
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
            if (norm_sign > c_b) {
              c_input_sizes_idx_1 = 0;
              input_sizes_idx_0 = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &i_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > loop_ub)) {
                rtDynamicBoundsError((int)norm_sign, 1, loop_ub, &db_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)norm_sign - 1;
              if (((int)c_b < 1) || ((int)c_b > loop_ub)) {
                rtDynamicBoundsError((int)c_b, 1, loop_ub, &eb_emlrtBCI);
              }

              input_sizes_idx_0 = (int)c_b;
            }

            d1 = p - j;
            d2 = (d - 1.0) - j;
            if (d1 > d2) {
              b_sizes_idx_1 = 0;
              b_input_sizes_idx_0 = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &h_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > loop_ub)) {
                rtDynamicBoundsError((int)d1, 1, loop_ub, &bb_emlrtBCI);
              }

              b_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > loop_ub)) {
                rtDynamicBoundsError((int)d2, 1, loop_ub, &cb_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)d2;
            }

            sizes_idx_1 = input_sizes_idx_0 - c_input_sizes_idx_1;
            input_sizes_idx_1 = b_input_sizes_idx_0 - b_sizes_idx_1;
            if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                 (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                &g_emlrtECI);
            }

            scalarLB = (x->size[1] - N) + 1;
            if (scalarLB > x->size[1]) {
              b_scalarLB = 0;
              b_result = 0;
            } else {
              if ((scalarLB < 1) || (scalarLB > b_result)) {
                rtDynamicBoundsError(scalarLB, 1, b_result, &y_emlrtBCI);
              }

              b_scalarLB = scalarLB - 1;
              if (b_result < 1) {
                rtDynamicBoundsError(b_result, 1, b_result, &ab_emlrtBCI);
              }
            }

            if (sizes_idx_1 == input_sizes_idx_1) {
              scalarLB = z->size[0] * z->size[1];
              z->size[0] = sizes_idx_1;
              z->size[1] = N;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              scalarLB = (sizes_idx_1 / 2) << 1;
              input_sizes_idx_0 = scalarLB - 2;
              for (b_i = 0; b_i < N; b_i++) {
                for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
                  _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                (_mm_loadu_pd(&endogenous_variables_data
                    [(c_input_sizes_idx_1 + i1) + endogenous_variables->size[0] *
                    b_i]), _mm_loadu_pd(&endogenous_variables_data
                                        [(b_sizes_idx_1 + i1) +
                                        endogenous_variables->size[0] * b_i])));
                }

                for (i1 = scalarLB; i1 < sizes_idx_1; i1++) {
                  z_data[i1 + z->size[0] * b_i] = endogenous_variables_data
                    [(c_input_sizes_idx_1 + i1) + endogenous_variables->size[0] *
                    b_i] - endogenous_variables_data[(b_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_10(z, endogenous_variables, c_input_sizes_idx_1,
                                  input_sizes_idx_0, b_sizes_idx_1,
                                  b_input_sizes_idx_0);
              z_data = z->data;
            }

            result[0] = b_x->size[0];
            scalarLB = b_result - b_scalarLB;
            result[1] = scalarLB;
            rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &h_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                x_data[i1 + x->size[0] * (b_scalarLB + b_i)] = z_data[i1 +
                  result[0] * b_i];
              }
            }
          }

          if (b_b1) {
            if (norm_sign > c_b) {
              b_input_sizes_idx_0 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &g_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)norm_sign, 1,
                                     block_exogenous_controls->size[0],
                                     &w_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)norm_sign - 1;
              if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)c_b, 1, block_exogenous_controls->
                                     size[0], &x_emlrtBCI);
              }

              scalarLB = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              input_sizes_idx_1 = b_x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                   != 0)) {
                input_sizes_idx_1 = input_sizes_idx_0;
              } else {
                input_sizes_idx_1 = b_x->size[0];
                if (input_sizes_idx_0 > b_x->size[0]) {
                  input_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != input_sizes_idx_1) && ((input_sizes_idx_0
                  != 0) && (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            b_loop_ub = block_exogenous_controls->size[1];
            b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                  block_exogenous_controls_data[(b_input_sizes_idx_0 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = input_sizes_idx_1;
            b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                  input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  b_irf_diff_store_data[i1 + input_sizes_idx_1 * b_i];
              }
            }

            d_input_sizes_idx_1 = b_x->size[0];
            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = b_result;
            emxEnsureCapacity_real_T(x, scalarLB);
            x_data = x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              x_data[b_i] = b_x_data[b_i];
            }

            if (ld == 1.0) {
              if (norm_sign > c_b) {
                c_input_sizes_idx_1 = 0;
                b_input_sizes_idx_0 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &f_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       block_exogenous_controls->size[0],
                                       &u_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &v_emlrtBCI);
                }

                b_input_sizes_idx_0 = (int)c_b;
              }

              norm_sign = p - j;
              c_b = (d - 1.0) - j;
              if (norm_sign > c_b) {
                sizes_idx_1 = 0;
                input_sizes_idx_0 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &e_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       block_exogenous_controls->size[0],
                                       &s_emlrtBCI);
                }

                sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &t_emlrtBCI);
                }

                input_sizes_idx_0 = (int)c_b;
              }

              b_sizes_idx_1 = b_input_sizes_idx_0 - c_input_sizes_idx_1;
              input_sizes_idx_1 = input_sizes_idx_0 - sizes_idx_1;
              if ((b_sizes_idx_1 != input_sizes_idx_1) && ((b_sizes_idx_1 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(b_sizes_idx_1, input_sizes_idx_1,
                  &i_emlrtECI);
              }

              norm_sign = (double)(x->size[1] - block_exogenous_controls->size[1])
                + 1.0;
              if (norm_sign > x->size[1]) {
                b_scalarLB = 0;
                b_result = 0;
              } else {
                scalarLB = (int)norm_sign;
                if ((norm_sign < 1.0) || (scalarLB > b_result)) {
                  rtDynamicBoundsError(scalarLB, 1, b_result, &q_emlrtBCI);
                }

                b_scalarLB = scalarLB - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &r_emlrtBCI);
                }
              }

              if (b_sizes_idx_1 == input_sizes_idx_1) {
                scalarLB = z->size[0] * z->size[1];
                z->size[0] = b_sizes_idx_1;
                z->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(z, scalarLB);
                z_data = z->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  scalarLB = (b_sizes_idx_1 / 2) << 1;
                  b_input_sizes_idx_0 = scalarLB - 2;
                  for (i1 = 0; i1 <= b_input_sizes_idx_0; i1 += 2) {
                    _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&block_exogenous_controls_data
                      [(c_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i]), _mm_loadu_pd
                                   (&block_exogenous_controls_data[(sizes_idx_1
                      + i1) + block_exogenous_controls->size[0] * b_i])));
                  }

                  for (i1 = scalarLB; i1 < b_sizes_idx_1; i1++) {
                    z_data[i1 + z->size[0] * b_i] =
                      block_exogenous_controls_data[(c_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_10(z, block_exogenous_controls,
                                    c_input_sizes_idx_1, b_input_sizes_idx_0,
                                    sizes_idx_1, input_sizes_idx_0);
                z_data = z->data;
              }

              result[0] = b_x->size[0];
              scalarLB = b_result - b_scalarLB;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &j_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  x_data[i1 + x->size[0] * (b_scalarLB + b_i)] = z_data[i1 +
                    result[0] * b_i];
                }
              }
            }
          }
        }

        if (p + 1.0 > d) {
          b_input_sizes_idx_0 = 0;
          scalarLB = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &q_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
          {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &pc_emlrtBCI);
          }

          b_input_sizes_idx_0 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > shock_series->size[0])) {
            rtDynamicBoundsError((int)d, 1, shock_series->size[0], &qc_emlrtBCI);
          }

          scalarLB = (int)d;
        }

        if (l + 1.0 > x->size[1]) {
          c_input_sizes_idx_1 = 0;
          input_sizes_idx_1 = 0;
        } else {
          if ((int)(l + 1.0) > x->size[1]) {
            rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &oc_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)(l + 1.0) - 1;
          input_sizes_idx_1 = x->size[1];
        }

        input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
        b_b = ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0));
        if (b_b) {
          sizes_idx_1 = input_sizes_idx_0;
        } else if ((x->size[0] != 0) && (input_sizes_idx_1 - c_input_sizes_idx_1
                    != 0)) {
          sizes_idx_1 = x->size[0];
        } else {
          if (input_sizes_idx_0 >= 0) {
            sizes_idx_1 = input_sizes_idx_0;
          } else {
            sizes_idx_1 = 0;
          }

          if (x->size[0] > sizes_idx_1) {
            sizes_idx_1 = x->size[0];
          }
        }

        if ((input_sizes_idx_0 != sizes_idx_1) && ((input_sizes_idx_0 != 0) &&
             (shock_series->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) &&
             (input_sizes_idx_1 - c_input_sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          b_input_sizes_idx_1 = (signed char)shock_series->size[1];
        } else {
          b_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((x->size[0] != 0) && (input_sizes_idx_1 -
              c_input_sizes_idx_1 != 0))) {
          b_sizes_idx_1 = input_sizes_idx_1 - c_input_sizes_idx_1;
        } else {
          b_sizes_idx_1 = 0;
        }

        scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
        c_shock_series->size[0] = input_sizes_idx_0;
        c_shock_series->size[1] = k;
        emxEnsureCapacity_real_T(c_shock_series, scalarLB);
        grp_data = c_shock_series->data;
        for (b_i = 0; b_i < k; b_i++) {
          for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
            grp_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
              [(b_input_sizes_idx_0 + i1) + shock_series->size[0] * b_i];
          }
        }

        b_input_sizes_idx_0 = x->size[0];
        scalarLB = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        input_sizes_idx_0 = input_sizes_idx_1 - c_input_sizes_idx_1;
        b_x->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(b_x, scalarLB);
        b_x_data = b_x->data;
        for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
          for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
            b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + x->size[0] *
              (c_input_sizes_idx_1 + b_i)];
          }
        }

        scalarLB = z->size[0] * z->size[1];
        z->size[0] = sizes_idx_1;
        z->size[1] = b_input_sizes_idx_1 + b_sizes_idx_1;
        emxEnsureCapacity_real_T(z, scalarLB);
        z_data = z->data;
        scalarLB = b_input_sizes_idx_1;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          for (i1 = 0; i1 < sizes_idx_1; i1++) {
            z_data[i1 + z->size[0] * b_i] = grp_data[i1 + sizes_idx_1 * b_i];
          }
        }

        for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < sizes_idx_1; i1++) {
            z_data[i1 + z->size[0] * (b_i + b_input_sizes_idx_1)] = b_x_data[i1
              + sizes_idx_1 * b_i];
          }
        }

        sum(dummies1);
        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            norm_sign = (p + 1.0) + j;
            c_b = d + j;
            if (norm_sign > c_b) {
              b_input_sizes_idx_0 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &k_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                     &hb_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)norm_sign - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &l_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &ib_emlrtBCI);
              }

              scalarLB = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
                c_input_sizes_idx_1 = input_sizes_idx_0;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (input_sizes_idx_0 > x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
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

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (shock_series->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = input_sizes_idx_0;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, scalarLB);
            grp_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                grp_data[i1 + c_shock_series->size[0] * b_i] =
                  shock_series_data[(b_input_sizes_idx_0 + i1) +
                  shock_series->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            input_sizes_idx_0 = input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                  c_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                  grp_data[i1 + c_input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = input_sizes_idx_0;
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
            input_sizes_idx_1 = 0;
            scalarLB = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &p_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   instrumented_variables->size[0], &mc_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)d, 1, instrumented_variables->size[0],
                                   &nc_emlrtBCI);
            }

            scalarLB = (int)d;
          }

          if (p > d - 1.0) {
            sizes_idx_1 = 0;
            input_sizes_idx_0 = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &o_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                   &kc_emlrtBCI);
            }

            sizes_idx_1 = (int)p - 1;
            if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(d - 1.0), 1,
                                   instrumented_variables->size[0], &lc_emlrtBCI);
            }

            input_sizes_idx_0 = (int)(d - 1.0);
          }

          c_input_sizes_idx_1 = scalarLB - input_sizes_idx_1;
          b_input_sizes_idx_0 = input_sizes_idx_0 - sizes_idx_1;
          if ((c_input_sizes_idx_1 != b_input_sizes_idx_0) &&
              ((c_input_sizes_idx_1 != 1) && (b_input_sizes_idx_0 != 1))) {
            emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1, b_input_sizes_idx_0,
              &k_emlrtECI);
          }

          if (l < 1.0) {
            b_sizes_idx_1 = 0;
          } else {
            if (bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, bh->size[1], &ic_emlrtBCI);
            }

            if ((int)l > bh->size[1]) {
              rtDynamicBoundsError((int)l, 1, bh->size[1], &jc_emlrtBCI);
            }

            b_sizes_idx_1 = (int)l;
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &jb_emlrtBCI);
          }

          if (c_input_sizes_idx_1 == b_input_sizes_idx_0) {
            scalarLB = a->size[0] * a->size[1];
            a->size[0] = c_input_sizes_idx_1;
            b_input_sizes_idx_0 = instrumented_variables->size[1];
            a->size[1] = instrumented_variables->size[1];
            emxEnsureCapacity_real_T(a, scalarLB);
            u_data = a->data;
            for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
              scalarLB = (c_input_sizes_idx_1 / 2) << 1;
              input_sizes_idx_0 = scalarLB - 2;
              for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
                r2 = _mm_loadu_pd(&instrumented_variables_data
                                  [(input_sizes_idx_1 + i1) +
                                  instrumented_variables->size[0] * b_i]);
                r3 = _mm_loadu_pd(&instrumented_variables_data[(sizes_idx_1 + i1)
                                  + instrumented_variables->size[0] * b_i]);
                _mm_storeu_pd(&u_data[i1 + a->size[0] * b_i], _mm_sub_pd(r2, r3));
              }

              for (i1 = scalarLB; i1 < c_input_sizes_idx_1; i1++) {
                u_data[i1 + a->size[0] * b_i] = instrumented_variables_data
                  [(input_sizes_idx_1 + i1) + instrumented_variables->size[0] *
                  b_i] - instrumented_variables_data[(sizes_idx_1 + i1) +
                  instrumented_variables->size[0] * b_i];
              }
            }
          } else {
            binary_expand_op_10(a, instrumented_variables, input_sizes_idx_1,
                                scalarLB, sizes_idx_1, input_sizes_idx_0);
            u_data = a->data;
          }

          result[1] = b_sizes_idx_1;
          d_dynamic_size_checks(a, result, a->size[1], b_sizes_idx_1);
          b_input_sizes_idx_0 = a->size[0];
          input_sizes_idx_1 = a->size[1];
          scalarLB = b->size[0];
          b->size[0] = a->size[0];
          emxEnsureCapacity_real_T(b, scalarLB);
          b_data = b->data;
          for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
            b_data[b_i] = 0.0;
          }

          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            norm_sign = bh_data[(bh->size[0] + bh->size[0] * b_i) - 1];
            scalarLB = (b_input_sizes_idx_0 / 2) << 1;
            input_sizes_idx_0 = scalarLB - 2;
            for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
              r2 = _mm_loadu_pd(&u_data[i1 + a->size[0] * b_i]);
              _mm_storeu_pd(&b_data[i1], _mm_add_pd(_mm_loadu_pd(&b_data[i1]),
                _mm_mul_pd(r2, _mm_set1_pd(norm_sign))));
            }

            for (i1 = scalarLB; i1 < b_input_sizes_idx_0; i1++) {
              b_data[i1] += u_data[i1 + a->size[0] * b_i] * norm_sign;
            }
          }

          scalarLB = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &l_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            input_sizes_idx_0 = (y->size[0] / 2) << 1;
            b_input_sizes_idx_0 = input_sizes_idx_0 - 2;
            for (b_i = 0; b_i <= b_input_sizes_idx_0; b_i += 2) {
              _mm_storeu_pd(&y_data[b_i], _mm_sub_pd(_mm_loadu_pd(&y_data[b_i]),
                _mm_loadu_pd(&b_data[b_i])));
            }

            for (b_i = input_sizes_idx_0; b_i < scalarLB; b_i++) {
              y_data[b_i] -= b_data[b_i];
            }
          } else {
            c_minus(y, b);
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
          signed char e_input_sizes_idx_1;
          bool b_b1;
          d1 = (double)T - h;
          if (p + 1.0 > d1) {
            input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &kb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &ge_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
              rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                   &he_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)d1;
          }

          norm_sign = ((double)T - p) - h;
          if (rtIsNaN(norm_sign)) {
            scalarLB = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, scalarLB);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (norm_sign < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            scalarLB = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(norm_sign - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, scalarLB);
            grp_data = grp->data;
            scalarLB = (int)(norm_sign - 1.0);
            input_sizes_idx_0 = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
            b_input_sizes_idx_0 = input_sizes_idx_0 - 2;
            for (b_i = 0; b_i <= b_input_sizes_idx_0; b_i += 2) {
              __m128d r2;
              dv[0] = b_i;
              dv[1] = b_i + 1;
              r2 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&grp_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
            }

            for (b_i = input_sizes_idx_0; b_i <= scalarLB; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(norm_sign >= 0.0)) {
            rtNonNegativeError(norm_sign, &w_emlrtDCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &x_emlrtDCI);
          }

          input_sizes_idx_0 = grp->size[1];
          scalarLB = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, scalarLB);
          u_data = u->data;
          for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
            u_data[b_i] = grp_data[b_i];
          }

          repmat(u, trend, z);
          z_data = z->data;
          input_sizes_idx_0 = c_input_sizes_idx_1 - input_sizes_idx_1;
          b_b = ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = input_sizes_idx_0;
          } else if ((int)norm_sign != 0) {
            c_input_sizes_idx_1 = (int)norm_sign;
          } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
            c_input_sizes_idx_1 = z->size[0];
          } else {
            if (input_sizes_idx_0 >= 0) {
              c_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if ((int)norm_sign > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = (int)norm_sign;
            }

            if (z->size[0] > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = z->size[0];
            }
          }

          if ((input_sizes_idx_0 != c_input_sizes_idx_1) && ((input_sizes_idx_0
                != 0) && (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)norm_sign != c_input_sizes_idx_1) && ((int)norm_sign != 0))
          {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
               (z->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            b_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)norm_sign != 0)) {
            e_input_sizes_idx_1 = 1;
          } else {
            e_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0)))
          {
            sizes_idx_1 = z->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = input_sizes_idx_0;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, scalarLB);
          grp_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              grp_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                [(input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
            }
          }

          scalarLB = x->size[0] * x->size[1];
          x->size[0] = c_input_sizes_idx_1;
          x->size[1] = (b_input_sizes_idx_1 + e_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, scalarLB);
          x_data = x->data;
          scalarLB = b_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * b_i] = grp_data[i1 + c_input_sizes_idx_1 *
                b_i];
            }
          }

          scalarLB = e_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * b_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              x_data[i1 + x->size[0] * ((b_i + b_input_sizes_idx_1) +
                e_input_sizes_idx_1)] = z_data[i1 + c_input_sizes_idx_1 * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d1) {
              input_sizes_idx_1 = 0;
              scalarLB = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &jb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &ee_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d1, 1, block_exogenous_controls->size
                                     [0], &fe_emlrtBCI);
              }

              scalarLB = (int)d1;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
              if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                   != 0)) {
                sizes_idx_1 = input_sizes_idx_0;
              } else {
                sizes_idx_1 = x->size[0];
                if (input_sizes_idx_0 > x->size[0]) {
                  sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
            if ((input_sizes_idx_0 != sizes_idx_1) && ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = input_sizes_idx_0;
            b_input_sizes_idx_0 = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, scalarLB);
            u_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                u_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_1;
            input_sizes_idx_0 = c_input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + sizes_idx_1 *
                  b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  u_data[i1 + sizes_idx_1 * b_i];
              }
            }

            scalarLB = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(x, scalarLB);
            x_data = x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              x_data[b_i] = b_x_data[b_i];
            }

            /*  contemporaneous values of Block Exogenous controls in levels */
          }

          for (j = 1.0; j <= p_max; j++) {
            if (ld == 1.0) {
              norm_sign = (p + 1.0) - j;
              c_b = d1 - j;
              if (norm_sign > c_b) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &fb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &ud_emlrtBCI);
                }

                input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &vd_emlrtBCI);
                }

                scalarLB = (int)c_b;
              }

              norm_sign = p - j;
              c_b = (d1 - 1.0) - j;
              if (norm_sign > c_b) {
                sizes_idx_1 = 0;
                input_sizes_idx_0 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &eb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &sd_emlrtBCI);
                }

                sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &td_emlrtBCI);
                }

                input_sizes_idx_0 = (int)c_b;
              }

              if (i > N) {
                rtDynamicBoundsError(i, 1, N, &ed_emlrtBCI);
              }

              c_input_sizes_idx_1 = scalarLB - input_sizes_idx_1;
              b_input_sizes_idx_0 = input_sizes_idx_0 - sizes_idx_1;
              if ((c_input_sizes_idx_1 != b_input_sizes_idx_0) &&
                  ((c_input_sizes_idx_1 != 1) && (b_input_sizes_idx_0 != 1))) {
                emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1,
                  b_input_sizes_idx_0, &o_emlrtECI);
              }

              if (c_input_sizes_idx_1 == b_input_sizes_idx_0) {
                scalarLB = b->size[0];
                b->size[0] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b, scalarLB);
                b_data = b->data;
                scalarLB = (c_input_sizes_idx_1 / 2) << 1;
                input_sizes_idx_0 = scalarLB - 2;
                for (b_i = 0; b_i <= input_sizes_idx_0; b_i += 2) {
                  _mm_storeu_pd(&b_data[b_i], _mm_sub_pd(_mm_loadu_pd
                    (&endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                     endogenous_variables->size[0] * (i - 1)]), _mm_loadu_pd
                    (&endogenous_variables_data[(sizes_idx_1 + b_i) +
                     endogenous_variables->size[0] * (i - 1)])));
                }

                for (b_i = scalarLB; b_i < c_input_sizes_idx_1; b_i++) {
                  b_data[b_i] = endogenous_variables_data[(input_sizes_idx_1 +
                    b_i) + endogenous_variables->size[0] * (i - 1)] -
                    endogenous_variables_data[(sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * (i - 1)];
                }
              } else {
                binary_expand_op_9(b, endogenous_variables, input_sizes_idx_1,
                                   scalarLB, i, sizes_idx_1, input_sizes_idx_0);
                b_data = b->data;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                input_sizes_idx_0 = x->size[0];
              } else if (b->size[0] != 0) {
                input_sizes_idx_0 = b->size[0];
              } else {
                input_sizes_idx_0 = x->size[0];
              }

              if ((x->size[0] != input_sizes_idx_0) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b->size[0] != input_sizes_idx_0) && (b->size[0] != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_0 == 0);
              if (empty_non_axis_sizes || b_b) {
                b_input_sizes_idx_0 = x->size[1];
              } else {
                b_input_sizes_idx_0 = 0;
              }

              if (empty_non_axis_sizes || (b->size[0] != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = input_sizes_idx_0;
              input_sizes_idx_1 = b_input_sizes_idx_0 + sizes_idx_1;
              b_x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                    input_sizes_idx_0 * b_i];
                }
              }

              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_input_sizes_idx_0] = b_data[i1];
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
              int b_scalarLB;
              norm_sign = (p + 1.0) - j;
              c_b = d1 - j;
              if (norm_sign > c_b) {
                sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &bb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &jd_emlrtBCI);
                }

                sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &kd_emlrtBCI);
                }

                scalarLB = (int)c_b;
              }

              if (N < 2) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                c_input_sizes_idx_1 = 1;
                input_sizes_idx_1 = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                b_scalarLB = x_other_lags->size[0];
              } else {
                input_sizes_idx_0 = scalarLB - sizes_idx_1;
                if ((input_sizes_idx_0 != 0) && (input_sizes_idx_1 -
                     c_input_sizes_idx_1 != 0)) {
                  b_scalarLB = input_sizes_idx_0;
                } else {
                  b_scalarLB = x_other_lags->size[0];
                  if (input_sizes_idx_0 > x_other_lags->size[0]) {
                    b_scalarLB = input_sizes_idx_0;
                  }
                }
              }

              if ((x_other_lags->size[0] != b_scalarLB) && ((x_other_lags->size
                    [0] != 0) && (x_other_lags->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_input_sizes_idx_0 = scalarLB - sizes_idx_1;
              if ((b_input_sizes_idx_0 != b_scalarLB) && ((b_input_sizes_idx_0
                    != 0) && (input_sizes_idx_1 - c_input_sizes_idx_1 != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_scalarLB == 0);
              if (empty_non_axis_sizes || b_b) {
                b_sizes_idx_1 = x_other_lags->size[1];
              } else {
                b_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_input_sizes_idx_0 != 0) &&
                   (input_sizes_idx_1 - c_input_sizes_idx_1 != 0))) {
                b_input_sizes_idx_1 = (signed char)(input_sizes_idx_1 -
                  c_input_sizes_idx_1);
              } else {
                b_input_sizes_idx_1 = 0;
              }

              scalarLB = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_input_sizes_idx_0;
              input_sizes_idx_0 = input_sizes_idx_1 - c_input_sizes_idx_1;
              b_endogenous_variables->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
              u_data = b_endogenous_variables->data;
              for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
                for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
                  u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (c_input_sizes_idx_1 + b_i)];
                }
              }

              scalarLB = z->size[0] * z->size[1];
              z->size[0] = b_scalarLB;
              input_sizes_idx_0 = b_sizes_idx_1 + b_input_sizes_idx_1;
              z->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              for (b_i = 0; b_i < b_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_scalarLB; i1++) {
                  z_data[i1 + z->size[0] * b_i] = x_other_lags_data[i1 +
                    b_scalarLB * b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_scalarLB; i1++) {
                  z_data[i1 + z->size[0] * (b_i + b_sizes_idx_1)] = u_data[i1 +
                    b_scalarLB * b_i];
                }
              }

              scalarLB = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z->size[0];
              x_other_lags->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x_other_lags, scalarLB);
              x_other_lags_data = x_other_lags->data;
              scalarLB = z->size[0] * z->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_other_lags_data[b_i] = z_data[b_i];
              }

              /*  for OCR, includes levels of all variables except OCR */
            } else {
              int b_result;
              int b_scalarLB;
              int d_input_sizes_idx_1;
              norm_sign = (p + 1.0) - j;
              c_b = d1 - j;
              if (norm_sign > c_b) {
                c_input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &db_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &qd_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &rd_emlrtBCI);
                }

                scalarLB = (int)c_b;
              }

              if (N < 1) {
                rtDynamicBoundsError(1, 1, N, &ld_emlrtBCI);
              }

              if (i - 1 > N) {
                rtDynamicBoundsError(i - 1, 1, N, &md_emlrtBCI);
              }

              if (norm_sign > c_b) {
                sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &cb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &od_emlrtBCI);
                }

                sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &pd_emlrtBCI);
                }

                input_sizes_idx_1 = (int)c_b;
              }

              if (i + 1 > N) {
                b_scalarLB = 0;
                b_sizes_idx_1 = 0;
              } else {
                if (i + 1 > N) {
                  rtDynamicBoundsError(i + 1, 1, N, &nd_emlrtBCI);
                }

                b_scalarLB = i;
                b_sizes_idx_1 = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                b_result = x_other_lags->size[0];
              } else {
                b_result = scalarLB - c_input_sizes_idx_1;
                if (b_result == 0) {
                  input_sizes_idx_0 = input_sizes_idx_1 - sizes_idx_1;
                  if ((input_sizes_idx_0 != 0) && (b_sizes_idx_1 - b_scalarLB !=
                       0)) {
                    b_result = input_sizes_idx_0;
                  } else {
                    b_result = x_other_lags->size[0];
                    if (x_other_lags->size[0] < 0) {
                      b_result = scalarLB - c_input_sizes_idx_1;
                    }

                    if (input_sizes_idx_0 > b_result) {
                      b_result = input_sizes_idx_0;
                    }
                  }
                }
              }

              if ((x_other_lags->size[0] != b_result) && ((x_other_lags->size[0]
                    != 0) && (x_other_lags->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_input_sizes_idx_0 = scalarLB - c_input_sizes_idx_1;
              if ((b_input_sizes_idx_0 != b_result) && (b_input_sizes_idx_0 != 0))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_1 -= sizes_idx_1;
              if ((input_sizes_idx_1 != b_result) && ((input_sizes_idx_1 != 0) &&
                   (b_sizes_idx_1 - b_scalarLB != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_result == 0);
              if (empty_non_axis_sizes || b_b) {
                d_input_sizes_idx_1 = x_other_lags->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b_input_sizes_idx_0 != 0)) {
                b_input_sizes_idx_1 = (signed char)(i - 1);
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                   (b_sizes_idx_1 - b_scalarLB != 0))) {
                e_input_sizes_idx_1 = (signed char)(b_sizes_idx_1 - b_scalarLB);
              } else {
                e_input_sizes_idx_1 = 0;
              }

              scalarLB = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_input_sizes_idx_0;
              b_endogenous_variables->size[1] = i - 1;
              emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
              u_data = b_endogenous_variables->data;
              for (b_i = 0; b_i <= i - 2; b_i++) {
                for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
                  u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i];
                }
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_1;
              input_sizes_idx_0 = b_sizes_idx_1 - b_scalarLB;
              b_irf_diff_store->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    endogenous_variables_data[(sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (b_scalarLB + b_i)];
                }
              }

              scalarLB = z->size[0] * z->size[1];
              z->size[0] = b_result;
              input_sizes_idx_0 = (d_input_sizes_idx_1 + b_input_sizes_idx_1) +
                e_input_sizes_idx_1;
              z->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(z, scalarLB);
              z_data = z->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * b_i] = x_other_lags_data[i1 +
                    b_result * b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * (b_i + d_input_sizes_idx_1)] =
                    u_data[i1 + b_result * b_i];
                }
              }

              scalarLB = e_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_result; i1++) {
                  z_data[i1 + z->size[0] * ((b_i + d_input_sizes_idx_1) +
                    b_input_sizes_idx_1)] = b_irf_diff_store_data[i1 + b_result *
                    b_i];
                }
              }

              scalarLB = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z->size[0];
              x_other_lags->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x_other_lags, scalarLB);
              x_other_lags_data = x_other_lags->data;
              scalarLB = z->size[0] * z->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_other_lags_data[b_i] = z_data[b_i];
              }

              /*  includes levels of all variables except the response variable (other than OCR) */
            }

            if (b_b1) {
              norm_sign = (p + 1.0) - j;
              c_b = d1 - j;
              if (norm_sign > c_b) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &ab_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       block_exogenous_controls->size[0],
                                       &hd_emlrtBCI);
                }

                input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &id_emlrtBCI);
                }

                scalarLB = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                sizes_idx_1 = x->size[0];
              } else {
                input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
                if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size
                     [1] != 0)) {
                  sizes_idx_1 = input_sizes_idx_0;
                } else {
                  sizes_idx_1 = x->size[0];
                  if (input_sizes_idx_0 > x->size[0]) {
                    sizes_idx_1 = input_sizes_idx_0;
                  }
                }
              }

              if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size
                    [1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
              if ((input_sizes_idx_0 != sizes_idx_1) && ((input_sizes_idx_0 != 0)
                   && (block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                b_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              b_input_sizes_idx_0 = block_exogenous_controls->size[1];
              b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = sizes_idx_1;
              input_sizes_idx_0 = c_input_sizes_idx_1 + b_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + sizes_idx_1 *
                    b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + sizes_idx_1 * b_i];
                }
              }

              scalarLB = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_0;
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
              c_b = d1 - j;
              if (norm_sign > c_b) {
                input_sizes_idx_1 = 0;
                scalarLB = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &y_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->
                     size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                       &fd_emlrtBCI);
                }

                input_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                  rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                       &gd_emlrtBCI);
                }

                scalarLB = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                c_input_sizes_idx_1 = x->size[0];
              } else {
                input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
                if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
                  c_input_sizes_idx_1 = input_sizes_idx_0;
                } else {
                  c_input_sizes_idx_1 = x->size[0];
                  if (input_sizes_idx_0 > x->size[0]) {
                    c_input_sizes_idx_1 = input_sizes_idx_0;
                  }
                }
              }

              if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
              if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                  ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                sizes_idx_1 = x->size[1];
              } else {
                sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (shock_series->size[1] != 0))) {
                b_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    shock_series_data[(input_sizes_idx_1 + i1) +
                    shock_series->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = c_input_sizes_idx_1;
              input_sizes_idx_0 = sizes_idx_1 + b_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 +
                    c_input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + c_input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x, scalarLB);
              x_data = x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                x_data[b_i] = b_x_data[b_i];
              }
            }
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            input_sizes_idx_0 = x->size[0];
          } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))
          {
            input_sizes_idx_0 = x_other_lags->size[0];
          } else {
            input_sizes_idx_0 = x->size[0];
            if (x_other_lags->size[0] > x->size[0]) {
              input_sizes_idx_0 = x_other_lags->size[0];
            }
          }

          if ((x->size[0] != input_sizes_idx_0) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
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

          if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
               (x_other_lags->size[1] != 0))) {
            b_input_sizes_idx_0 = x_other_lags->size[1];
          } else {
            b_input_sizes_idx_0 = 0;
          }

          scalarLB = b_x->size[0] * b_x->size[1];
          b_x->size[0] = input_sizes_idx_0;
          sizes_idx_1 = input_sizes_idx_1 + b_input_sizes_idx_0;
          b_x->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, scalarLB);
          b_x_data = b_x->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              b_x_data[i1 + b_x->size[0] * b_i] = x_data[i1 + input_sizes_idx_0 *
                b_i];
            }
          }

          for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              b_x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                x_other_lags_data[i1 + input_sizes_idx_0 * b_i];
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
          int b_scalarLB;
          int d_input_sizes_idx_1;
          signed char e_input_sizes_idx_1;
          bool b_b1;
          d = (double)T - h;
          if (p + 1.0 > d) {
            input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &xb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &jf_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > shock_series->size[0])) {
              rtDynamicBoundsError((int)d, 1, shock_series->size[0],
                                   &kf_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)d;
          }

          norm_sign = ((double)T - p) - h;
          if (rtIsNaN(norm_sign)) {
            scalarLB = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, scalarLB);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (norm_sign < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            scalarLB = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(norm_sign - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, scalarLB);
            grp_data = grp->data;
            scalarLB = (int)(norm_sign - 1.0);
            input_sizes_idx_0 = (((int)(norm_sign - 1.0) + 1) / 2) << 1;
            b_input_sizes_idx_0 = input_sizes_idx_0 - 2;
            for (b_i = 0; b_i <= b_input_sizes_idx_0; b_i += 2) {
              __m128d r2;
              dv[0] = b_i;
              dv[1] = b_i + 1;
              r2 = _mm_loadu_pd(&dv[0]);
              _mm_storeu_pd(&grp_data[b_i], _mm_add_pd(r2, _mm_set1_pd(1.0)));
            }

            for (b_i = input_sizes_idx_0; b_i <= scalarLB; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(norm_sign >= 0.0)) {
            rtNonNegativeError(norm_sign, &lb_emlrtDCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &mb_emlrtDCI);
          }

          input_sizes_idx_0 = grp->size[1];
          scalarLB = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, scalarLB);
          u_data = u->data;
          for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
            u_data[b_i] = grp_data[b_i];
          }

          repmat(u, trend, z);
          z_data = z->data;
          input_sizes_idx_0 = c_input_sizes_idx_1 - input_sizes_idx_1;
          b_b = ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = input_sizes_idx_0;
          } else if ((int)norm_sign != 0) {
            c_input_sizes_idx_1 = (int)norm_sign;
          } else if ((z->size[0] != 0) && (z->size[1] != 0)) {
            c_input_sizes_idx_1 = z->size[0];
          } else {
            if (input_sizes_idx_0 >= 0) {
              c_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if ((int)norm_sign > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = (int)norm_sign;
            }

            if (z->size[0] > c_input_sizes_idx_1) {
              c_input_sizes_idx_1 = z->size[0];
            }
          }

          if ((input_sizes_idx_0 != c_input_sizes_idx_1) && ((input_sizes_idx_0
                != 0) && (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)norm_sign != c_input_sizes_idx_1) && ((int)norm_sign != 0))
          {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
               (z->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            b_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)norm_sign != 0)) {
            e_input_sizes_idx_1 = 1;
          } else {
            e_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((z->size[0] != 0) && (z->size[1] != 0)))
          {
            sizes_idx_1 = z->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = input_sizes_idx_0;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, scalarLB);
          grp_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
              grp_data[i1 + c_shock_series->size[0] * b_i] = shock_series_data
                [(input_sizes_idx_1 + i1) + shock_series->size[0] * b_i];
            }
          }

          scalarLB = c_x->size[0] * c_x->size[1];
          c_x->size[0] = c_input_sizes_idx_1;
          c_x->size[1] = (b_input_sizes_idx_1 + e_input_sizes_idx_1) +
            sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, scalarLB);
          b_data = c_x->data;
          scalarLB = b_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * b_i] = grp_data[i1 +
                c_input_sizes_idx_1 * b_i];
            }
          }

          scalarLB = e_input_sizes_idx_1;
          for (b_i = 0; b_i < scalarLB; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * b_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              b_data[i1 + c_x->size[0] * ((b_i + b_input_sizes_idx_1) +
                e_input_sizes_idx_1)] = z_data[i1 + c_input_sizes_idx_1 * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d) {
              b_input_sizes_idx_0 = 0;
              scalarLB = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &wb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &hf_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &if_emlrtBCI);
              }

              scalarLB = (int)d;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              input_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                   != 0)) {
                input_sizes_idx_1 = input_sizes_idx_0;
              } else {
                input_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_0 > c_x->size[0]) {
                  input_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((c_x->size[0] != input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != input_sizes_idx_1) && ((input_sizes_idx_0
                  != 0) && (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = c_x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = input_sizes_idx_0;
            b_loop_ub = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, scalarLB);
            u_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                u_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(b_input_sizes_idx_0 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = input_sizes_idx_1;
            b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                  input_sizes_idx_1 * b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  u_data[i1 + input_sizes_idx_1 * b_i];
              }
            }

            d_input_sizes_idx_1 = b_x->size[0];
            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = b_result;
            emxEnsureCapacity_real_T(c_x, scalarLB);
            b_data = c_x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              b_data[b_i] = b_x_data[b_i];
            }

            if (ld == 1.0) {
              if (p + 1.0 > d) {
                b_sizes_idx_1 = 0;
                b_input_sizes_idx_0 = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &vb_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &ff_emlrtBCI);
                }

                b_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d, 1, block_exogenous_controls->
                                       size[0], &gf_emlrtBCI);
                }

                b_input_sizes_idx_0 = (int)d;
              }

              if (p > d - 1.0) {
                input_sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &ub_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1, block_exogenous_controls->
                                       size[0], &df_emlrtBCI);
                }

                input_sizes_idx_1 = (int)p - 1;
                if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(d - 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &ef_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(d - 1.0);
              }

              sizes_idx_1 = b_input_sizes_idx_0 - b_sizes_idx_1;
              input_sizes_idx_0 = c_input_sizes_idx_1 - input_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_0) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_0 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_0,
                  &q_emlrtECI);
              }

              norm_sign = (double)(c_x->size[1] - block_exogenous_controls->
                                   size[1]) + 1.0;
              if (norm_sign > c_x->size[1]) {
                b_scalarLB = 0;
                b_result = 0;
              } else {
                scalarLB = (int)norm_sign;
                if ((norm_sign < 1.0) || (scalarLB > b_result)) {
                  rtDynamicBoundsError(scalarLB, 1, b_result, &bf_emlrtBCI);
                }

                b_scalarLB = scalarLB - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &cf_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_0) {
                scalarLB = r1->size[0] * r1->size[1];
                r1->size[0] = sizes_idx_1;
                r1->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, scalarLB);
                u_data = r1->data;
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  scalarLB = (sizes_idx_1 / 2) << 1;
                  b_input_sizes_idx_0 = scalarLB - 2;
                  for (i1 = 0; i1 <= b_input_sizes_idx_0; i1 += 2) {
                    _mm_storeu_pd(&u_data[i1 + r1->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&block_exogenous_controls_data
                      [(b_sizes_idx_1 + i1) + block_exogenous_controls->size[0] *
                      b_i]), _mm_loadu_pd(&block_exogenous_controls_data
                                          [(input_sizes_idx_1 + i1) +
                                          block_exogenous_controls->size[0] *
                                          b_i])));
                  }

                  for (i1 = scalarLB; i1 < sizes_idx_1; i1++) {
                    u_data[i1 + r1->size[0] * b_i] =
                      block_exogenous_controls_data[(b_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_10(r1, block_exogenous_controls, b_sizes_idx_1,
                                    b_input_sizes_idx_0, input_sizes_idx_1,
                                    c_input_sizes_idx_1);
                u_data = r1->data;
              }

              result[0] = b_x->size[0];
              scalarLB = b_result - b_scalarLB;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &r_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  b_data[i1 + c_x->size[0] * (b_scalarLB + b_i)] = u_data[i1 +
                    result[0] * b_i];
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
              b_input_sizes_idx_0 = 0;
              scalarLB = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &tb_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                     &ye_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                     &af_emlrtBCI);
              }

              scalarLB = (int)d2;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              b_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != 0) && (endogenous_variables->size[1] !=
                   0)) {
                b_sizes_idx_1 = input_sizes_idx_0;
              } else {
                b_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_0 > c_x->size[0]) {
                  b_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((c_x->size[0] != b_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != b_sizes_idx_1) && ((input_sizes_idx_0 != 0)
                 && (endogenous_variables->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = c_x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (endogenous_variables->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = b_endogenous_variables->size[0] *
              b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = input_sizes_idx_0;
            b_endogenous_variables->size[1] = N;
            emxEnsureCapacity_real_T(b_endogenous_variables, scalarLB);
            u_data = b_endogenous_variables->data;
            for (b_i = 0; b_i < N; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                u_data[i1 + b_endogenous_variables->size[0] * b_i] =
                  endogenous_variables_data[(b_input_sizes_idx_0 + i1) +
                  endogenous_variables->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = b_sizes_idx_1;
            b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 + b_sizes_idx_1 *
                  b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  u_data[i1 + b_sizes_idx_1 * b_i];
              }
            }

            d_input_sizes_idx_1 = b_x->size[0];
            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = b_result;
            emxEnsureCapacity_real_T(c_x, scalarLB);
            b_data = c_x->data;
            scalarLB = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < scalarLB; b_i++) {
              b_data[b_i] = b_x_data[b_i];
            }

            /* lags of output, inflation, and OCR */
            if (ld == 1.0) {
              if (d1 > d2) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_0 = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &sb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                       &we_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                       &xe_emlrtBCI);
                }

                input_sizes_idx_0 = (int)d2;
              }

              norm_sign = p - j;
              c_b = (d - 1.0) - j;
              if (norm_sign > c_b) {
                b_sizes_idx_1 = 0;
                b_input_sizes_idx_0 = 0;
              } else {
                if (norm_sign != (int)floor(norm_sign)) {
                  rtIntegerError(norm_sign, &rb_emlrtDCI);
                }

                if (((int)norm_sign < 1) || ((int)norm_sign >
                     endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)norm_sign, 1,
                                       endogenous_variables->size[0],
                                       &ue_emlrtBCI);
                }

                b_sizes_idx_1 = (int)norm_sign - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &ve_emlrtBCI);
                }

                b_input_sizes_idx_0 = (int)c_b;
              }

              sizes_idx_1 = input_sizes_idx_0 - c_input_sizes_idx_1;
              input_sizes_idx_1 = b_input_sizes_idx_0 - b_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                  &s_emlrtECI);
              }

              scalarLB = (c_x->size[1] - N) + 1;
              if (scalarLB > c_x->size[1]) {
                b_scalarLB = 0;
                b_result = 0;
              } else {
                if ((scalarLB < 1) || (scalarLB > b_result)) {
                  rtDynamicBoundsError(scalarLB, 1, b_result, &se_emlrtBCI);
                }

                b_scalarLB = scalarLB - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &te_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_1) {
                scalarLB = z->size[0] * z->size[1];
                z->size[0] = sizes_idx_1;
                z->size[1] = N;
                emxEnsureCapacity_real_T(z, scalarLB);
                z_data = z->data;
                for (b_i = 0; b_i < N; b_i++) {
                  scalarLB = (sizes_idx_1 / 2) << 1;
                  input_sizes_idx_0 = scalarLB - 2;
                  for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
                    _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                  (_mm_loadu_pd(&endogenous_variables_data
                      [(c_input_sizes_idx_1 + i1) + endogenous_variables->size[0]
                      * b_i]), _mm_loadu_pd(&endogenous_variables_data
                      [(b_sizes_idx_1 + i1) + endogenous_variables->size[0] *
                      b_i])));
                  }

                  for (i1 = scalarLB; i1 < sizes_idx_1; i1++) {
                    z_data[i1 + z->size[0] * b_i] = endogenous_variables_data
                      [(c_input_sizes_idx_1 + i1) + endogenous_variables->size[0]
                      * b_i] - endogenous_variables_data[(b_sizes_idx_1 + i1) +
                      endogenous_variables->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_10(z, endogenous_variables, c_input_sizes_idx_1,
                                    input_sizes_idx_0, b_sizes_idx_1,
                                    b_input_sizes_idx_0);
                z_data = z->data;
              }

              result[0] = b_x->size[0];
              scalarLB = b_result - b_scalarLB;
              result[1] = scalarLB;
              rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &t_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  b_data[i1 + c_x->size[0] * (b_scalarLB + b_i)] = z_data[i1 +
                    result[0] * b_i];
                }
              }
            }

            if (b_b1) {
              if (d1 > d2) {
                b_input_sizes_idx_0 = 0;
                scalarLB = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &qb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1,
                                       block_exogenous_controls->size[0],
                                       &qe_emlrtBCI);
                }

                b_input_sizes_idx_0 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1,
                                       block_exogenous_controls->size[0],
                                       &re_emlrtBCI);
                }

                scalarLB = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                input_sizes_idx_1 = b_x->size[0];
              } else {
                input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
                if ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size
                     [1] != 0)) {
                  input_sizes_idx_1 = input_sizes_idx_0;
                } else {
                  input_sizes_idx_1 = b_x->size[0];
                  if (input_sizes_idx_0 > b_x->size[0]) {
                    input_sizes_idx_1 = input_sizes_idx_0;
                  }
                }
              }

              if ((c_x->size[0] != input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != input_sizes_idx_1) &&
                  ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                c_input_sizes_idx_1 = c_x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                b_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              b_loop_ub = block_exogenous_controls->size[1];
              b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    block_exogenous_controls_data[(b_input_sizes_idx_0 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = input_sizes_idx_1;
              b_result = c_input_sizes_idx_1 + b_input_sizes_idx_1;
              b_x->size[1] = b_result;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 +
                    input_sizes_idx_1 * b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + input_sizes_idx_1 * b_i];
                }
              }

              d_input_sizes_idx_1 = b_x->size[0];
              scalarLB = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = b_result;
              emxEnsureCapacity_real_T(c_x, scalarLB);
              b_data = c_x->data;
              scalarLB = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < scalarLB; b_i++) {
                b_data[b_i] = b_x_data[b_i];
              }

              if (ld == 1.0) {
                if (d1 > d2) {
                  b_sizes_idx_1 = 0;
                  b_input_sizes_idx_0 = 0;
                } else {
                  if (d1 != (int)floor(d1)) {
                    rtIntegerError(d1, &pb_emlrtDCI);
                  }

                  if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d1, 1,
                                         block_exogenous_controls->size[0],
                                         &oe_emlrtBCI);
                  }

                  b_sizes_idx_1 = (int)d1 - 1;
                  if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d2, 1,
                                         block_exogenous_controls->size[0],
                                         &pe_emlrtBCI);
                  }

                  b_input_sizes_idx_0 = (int)d2;
                }

                norm_sign = p - j;
                c_b = (d - 1.0) - j;
                if (norm_sign > c_b) {
                  input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (norm_sign != (int)floor(norm_sign)) {
                    rtIntegerError(norm_sign, &ob_emlrtDCI);
                  }

                  if (((int)norm_sign < 1) || ((int)norm_sign >
                       block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)norm_sign, 1,
                                         block_exogenous_controls->size[0],
                                         &me_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)norm_sign - 1;
                  if (((int)c_b < 1) || ((int)c_b >
                                         block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)c_b, 1,
                                         block_exogenous_controls->size[0],
                                         &ne_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)c_b;
                }

                sizes_idx_1 = b_input_sizes_idx_0 - b_sizes_idx_1;
                input_sizes_idx_0 = c_input_sizes_idx_1 - input_sizes_idx_1;
                if ((sizes_idx_1 != input_sizes_idx_0) && ((sizes_idx_1 != 1) &&
                     (input_sizes_idx_0 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_0,
                    &u_emlrtECI);
                }

                norm_sign = (double)(c_x->size[1] -
                                     block_exogenous_controls->size[1]) + 1.0;
                if (norm_sign > c_x->size[1]) {
                  b_scalarLB = 0;
                  b_result = 0;
                } else {
                  scalarLB = (int)norm_sign;
                  if ((norm_sign < 1.0) || (scalarLB > b_result)) {
                    rtDynamicBoundsError(scalarLB, 1, b_result, &ke_emlrtBCI);
                  }

                  b_scalarLB = scalarLB - 1;
                  if (b_result < 1) {
                    rtDynamicBoundsError(b_result, 1, b_result, &le_emlrtBCI);
                  }
                }

                if (sizes_idx_1 == input_sizes_idx_0) {
                  scalarLB = z->size[0] * z->size[1];
                  z->size[0] = sizes_idx_1;
                  z->size[1] = block_exogenous_controls->size[1];
                  emxEnsureCapacity_real_T(z, scalarLB);
                  z_data = z->data;
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    scalarLB = (sizes_idx_1 / 2) << 1;
                    b_input_sizes_idx_0 = scalarLB - 2;
                    for (i1 = 0; i1 <= b_input_sizes_idx_0; i1 += 2) {
                      _mm_storeu_pd(&z_data[i1 + z->size[0] * b_i], _mm_sub_pd
                                    (_mm_loadu_pd
                                     (&block_exogenous_controls_data
                                      [(b_sizes_idx_1 + i1) +
                                      block_exogenous_controls->size[0] * b_i]),
                                     _mm_loadu_pd
                                     (&block_exogenous_controls_data
                                      [(input_sizes_idx_1 + i1) +
                                      block_exogenous_controls->size[0] * b_i])));
                    }

                    for (i1 = scalarLB; i1 < sizes_idx_1; i1++) {
                      z_data[i1 + z->size[0] * b_i] =
                        block_exogenous_controls_data[(b_sizes_idx_1 + i1) +
                        block_exogenous_controls->size[0] * b_i] -
                        block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                        block_exogenous_controls->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_10(z, block_exogenous_controls, b_sizes_idx_1,
                                      b_input_sizes_idx_0, input_sizes_idx_1,
                                      c_input_sizes_idx_1);
                  z_data = z->data;
                }

                result[0] = b_x->size[0];
                scalarLB = b_result - b_scalarLB;
                result[1] = scalarLB;
                rtSubAssignSizeCheck(&result[0], 2, &z->size[0], 2, &v_emlrtECI);
                result[0] = b_x->size[0];
                for (b_i = 0; b_i < scalarLB; b_i++) {
                  for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                    b_data[i1 + c_x->size[0] * (b_scalarLB + b_i)] = z_data[i1 +
                      result[0] * b_i];
                  }
                }
              }
            }

            if (leads == 1.0) {
              if (d1 > d2) {
                b_input_sizes_idx_0 = 0;
                scalarLB = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &nb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                       &ie_emlrtBCI);
                }

                b_input_sizes_idx_0 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d2, 1, shock_series->size[0],
                                       &je_emlrtBCI);
                }

                scalarLB = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                b_sizes_idx_1 = c_x->size[0];
              } else {
                input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
                if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
                  b_sizes_idx_1 = input_sizes_idx_0;
                } else {
                  b_sizes_idx_1 = c_x->size[0];
                  if (input_sizes_idx_0 > c_x->size[0]) {
                    b_sizes_idx_1 = input_sizes_idx_0;
                  }
                }
              }

              if ((c_x->size[0] != b_sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != b_sizes_idx_1) && ((input_sizes_idx_0 !=
                    0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                c_input_sizes_idx_1 = c_x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (shock_series->size[1] != 0))) {
                b_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                  b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
                    shock_series_data[(b_input_sizes_idx_0 + i1) +
                    shock_series->size[0] * b_i];
                }
              }

              scalarLB = b_x->size[0] * b_x->size[1];
              b_x->size[0] = b_sizes_idx_1;
              input_sizes_idx_0 = c_input_sizes_idx_1 + b_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, scalarLB);
              b_x_data = b_x->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 + b_sizes_idx_1 *
                    b_i];
                }
              }

              scalarLB = b_input_sizes_idx_1;
              for (b_i = 0; b_i < scalarLB; b_i++) {
                for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                  b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                    b_irf_diff_store_data[i1 + b_sizes_idx_1 * b_i];
                }
              }

              scalarLB = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = input_sizes_idx_0;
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
            c_b = ((double)T - h) + j;
            if (norm_sign > c_b) {
              b_input_sizes_idx_0 = 0;
              scalarLB = 0;
            } else {
              if (norm_sign != (int)floor(norm_sign)) {
                rtIntegerError(norm_sign, &gb_emlrtDCI);
              }

              if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                     &wd_emlrtBCI);
              }

              b_input_sizes_idx_0 = (int)norm_sign - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &hb_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &xd_emlrtBCI);
              }

              scalarLB = (int)c_b;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              b_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
              if ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0)) {
                b_sizes_idx_1 = input_sizes_idx_0;
              } else {
                b_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_0 > c_x->size[0]) {
                  b_sizes_idx_1 = input_sizes_idx_0;
                }
              }
            }

            if ((c_x->size[0] != b_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = scalarLB - b_input_sizes_idx_0;
            if ((input_sizes_idx_0 != b_sizes_idx_1) && ((input_sizes_idx_0 != 0)
                 && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = c_x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (shock_series->size[1] != 0))) {
              b_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = input_sizes_idx_0;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, scalarLB);
            grp_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
                grp_data[i1 + c_shock_series->size[0] * b_i] =
                  shock_series_data[(b_input_sizes_idx_0 + i1) +
                  shock_series->size[0] * b_i];
              }
            }

            scalarLB = b_x->size[0] * b_x->size[1];
            b_x->size[0] = b_sizes_idx_1;
            input_sizes_idx_0 = c_input_sizes_idx_1 + b_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, scalarLB);
            b_x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * b_i] = b_data[i1 + b_sizes_idx_1 *
                  b_i];
              }
            }

            scalarLB = b_input_sizes_idx_1;
            for (b_i = 0; b_i < scalarLB; b_i++) {
              for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
                b_x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  grp_data[i1 + b_sizes_idx_1 * b_i];
              }
            }

            scalarLB = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = input_sizes_idx_0;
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
            input_sizes_idx_1 = -1;
            scalarLB = -1;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ib_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &ce_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 2;
            if (((int)norm_sign < 1) || ((int)norm_sign > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)norm_sign, 1, shock_series->size[0],
                                   &de_emlrtBCI);
            }

            scalarLB = (int)norm_sign - 1;
          }

          if (k < 1) {
            input_sizes_idx_0 = 0;
          } else {
            if (bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, bh->size[1], &ae_emlrtBCI);
            }

            if (k > bh->size[1]) {
              rtDynamicBoundsError(k, 1, bh->size[1], &be_emlrtBCI);
            }

            input_sizes_idx_0 = k;
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &yd_emlrtBCI);
          }

          b_input_sizes_idx_0 = scalarLB - input_sizes_idx_1;
          scalarLB = d_shock_series->size[0] * d_shock_series->size[1];
          d_shock_series->size[0] = b_input_sizes_idx_0;
          d_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(d_shock_series, scalarLB);
          u_data = d_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
              u_data[i1 + d_shock_series->size[0] * b_i] = shock_series_data
                [((input_sizes_idx_1 + i1) + shock_series->size[0] * b_i) + 1];
            }
          }

          result[1] = input_sizes_idx_0;
          d_dynamic_size_checks(d_shock_series, result, shock_series->size[1],
                                input_sizes_idx_0);
          scalarLB = b->size[0];
          b->size[0] = b_input_sizes_idx_0;
          emxEnsureCapacity_real_T(b, scalarLB);
          b_data = b->data;
          for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
            b_data[b_i] = 0.0;
          }

          for (b_i = 0; b_i < k; b_i++) {
            norm_sign = bh_data[(bh->size[0] + bh->size[0] * b_i) - 1];
            scalarLB = (b_input_sizes_idx_0 / 2) << 1;
            input_sizes_idx_0 = scalarLB - 2;
            for (i1 = 0; i1 <= input_sizes_idx_0; i1 += 2) {
              _mm_storeu_pd(&b_data[i1], _mm_add_pd(_mm_loadu_pd(&b_data[i1]),
                _mm_mul_pd(_mm_loadu_pd(&shock_series_data[((input_sizes_idx_1 +
                i1) + shock_series->size[0] * b_i) + 1]), _mm_set1_pd(norm_sign))));
            }

            for (i1 = scalarLB; i1 < b_input_sizes_idx_0; i1++) {
              b_data[i1] += shock_series_data[((input_sizes_idx_1 + i1) +
                shock_series->size[0] * b_i) + 1] * norm_sign;
            }
          }

          scalarLB = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &p_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            input_sizes_idx_0 = (y->size[0] / 2) << 1;
            b_input_sizes_idx_0 = input_sizes_idx_0 - 2;
            for (b_i = 0; b_i <= b_input_sizes_idx_0; b_i += 2) {
              _mm_storeu_pd(&y_data[b_i], _mm_sub_pd(_mm_loadu_pd(&y_data[b_i]),
                _mm_loadu_pd(&b_data[b_i])));
            }

            for (b_i = input_sizes_idx_0; b_i < scalarLB; b_i++) {
              y_data[b_i] -= b_data[b_i];
            }
          } else {
            c_minus(y, b);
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
            rtDynamicBoundsError(1, 1, b->size[0], &gc_emlrtBCI);
          }

          if ((int)norm_sign > b->size[0]) {
            rtDynamicBoundsError((int)norm_sign, 1, b->size[0], &hc_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_0 = b->size[0];
        b->size[0] = scalarLB;
        emxEnsureCapacity_real_T(b, input_sizes_idx_0);
        b_data = b->data;
        norm_sign = (double)se->size[0] - l;
        if (norm_sign < 1.0) {
          scalarLB = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &ec_emlrtBCI);
          }

          if ((int)norm_sign > se->size[0]) {
            rtDynamicBoundsError((int)norm_sign, 1, se->size[0], &fc_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(se->size[0], result);
        input_sizes_idx_0 = se->size[0];
        se->size[0] = scalarLB;
        emxEnsureCapacity_real_T(se, input_sizes_idx_0);
        u_data = se->data;
      }

      sum(dummies2);
      sum(dummies1);
      if ((leads == 1.0) && (h > 0.0)) {
        norm_sign = (double)k * fmin(p_max, h);
        c_b = (double)b->size[0] - norm_sign;
        if (c_b < 1.0) {
          scalarLB = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &cc_emlrtBCI);
          }

          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &n_emlrtDCI);
          }

          if (((int)c_b < 1) || ((int)c_b > b->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, b->size[0], &dc_emlrtBCI);
          }

          scalarLB = (int)c_b;
        }

        result[1] = scalarLB;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_0 = b->size[0];
        b->size[0] = scalarLB;
        emxEnsureCapacity_real_T(b, input_sizes_idx_0);
        b_data = b->data;
        norm_sign = (double)se->size[0] - norm_sign;
        if (norm_sign < 1.0) {
          scalarLB = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &ac_emlrtBCI);
          }

          if (norm_sign != (int)floor(norm_sign)) {
            rtIntegerError(norm_sign, &m_emlrtDCI);
          }

          if (((int)norm_sign < 1) || ((int)norm_sign > se->size[0])) {
            rtDynamicBoundsError((int)norm_sign, 1, se->size[0], &bc_emlrtBCI);
          }

          scalarLB = (int)norm_sign;
        }

        result[1] = scalarLB;
        indexShapeCheck(se->size[0], result);
        input_sizes_idx_0 = se->size[0];
        se->size[0] = scalarLB;
        emxEnsureCapacity_real_T(se, input_sizes_idx_0);
        u_data = se->data;
      }

      if (l < 1.0) {
        scalarLB = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &xb_emlrtBCI);
        }

        if ((int)l > b->size[0]) {
          rtDynamicBoundsError((int)l, 1, b->size[0], &yb_emlrtBCI);
        }

        scalarLB = (int)l;
      }

      result[1] = scalarLB;
      indexShapeCheck(b->size[0], result);
      b_b = ((bh->size[0] != 0) && (bh->size[1] != 0));
      if (b_b) {
        input_sizes_idx_1 = bh->size[1];
      } else if (scalarLB != 0) {
        input_sizes_idx_1 = scalarLB;
      } else {
        input_sizes_idx_1 = bh->size[1];
      }

      if ((bh->size[1] != input_sizes_idx_1) && ((bh->size[0] != 0) && (bh->
            size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((scalarLB != input_sizes_idx_1) && (scalarLB != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_0 = bh->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }

      if (empty_non_axis_sizes || (scalarLB != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      sizes_idx_1 = input_sizes_idx_0 + b_sizes_idx_1;
      for (b_i = 0; b_i < scalarLB; b_i++) {
        b_bh_data[b_i] = b_data[b_i];
      }

      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = sizes_idx_1;
      c_shock_series->size[1] = input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      grp_data = c_shock_series->data;
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
          grp_data[i1 + c_shock_series->size[0] * b_i] = bh_data[i1 +
            input_sizes_idx_0 * b_i];
        }
      }

      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
          grp_data[input_sizes_idx_0 + c_shock_series->size[0] * b_i] =
            b_bh_data[b_sizes_idx_1 * b_i];
        }
      }

      scalarLB = bh->size[0] * bh->size[1];
      bh->size[0] = sizes_idx_1;
      bh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(bh, scalarLB);
      bh_data = bh->data;
      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < scalarLB; b_i++) {
        bh_data[b_i] = grp_data[b_i];
      }

      if (l < 1.0) {
        scalarLB = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &vb_emlrtBCI);
        }

        if ((int)l > b->size[0]) {
          rtDynamicBoundsError((int)l, 1, b->size[0], &wb_emlrtBCI);
        }

        scalarLB = (int)l;
      }

      result[1] = scalarLB;
      indexShapeCheck(b->size[0], result);
      b_b = ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0));
      if (b_b) {
        input_sizes_idx_0 = bh_diff->size[1];
      } else if (scalarLB != 0) {
        input_sizes_idx_0 = scalarLB;
      } else {
        input_sizes_idx_0 = bh_diff->size[1];
      }

      if ((bh_diff->size[1] != input_sizes_idx_0) && ((bh_diff->size[0] != 0) &&
           (bh_diff->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((scalarLB != input_sizes_idx_0) && (scalarLB != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (input_sizes_idx_0 == 0);
      if (empty_non_axis_sizes || b_b) {
        b_input_sizes_idx_0 = bh_diff->size[0];
      } else {
        b_input_sizes_idx_0 = 0;
      }

      if (empty_non_axis_sizes || (scalarLB != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      c_input_sizes_idx_1 = b_input_sizes_idx_0 + b_sizes_idx_1;
      for (b_i = 0; b_i < scalarLB; b_i++) {
        b_bh_data[b_i] = b_data[b_i];
      }

      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = c_input_sizes_idx_1;
      c_shock_series->size[1] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      grp_data = c_shock_series->data;
      for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < b_input_sizes_idx_0; i1++) {
          grp_data[i1 + c_shock_series->size[0] * b_i] = bh_diff_data[i1 +
            b_input_sizes_idx_0 * b_i];
        }
      }

      for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
          grp_data[b_input_sizes_idx_0 + c_shock_series->size[0] * b_i] =
            b_bh_data[b_sizes_idx_1 * b_i];
        }
      }

      scalarLB = bh_diff->size[0] * bh_diff->size[1];
      bh_diff->size[0] = c_input_sizes_idx_1;
      bh_diff->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(bh_diff, scalarLB);
      bh_diff_data = bh_diff->data;
      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < scalarLB; b_i++) {
        bh_diff_data[b_i] = grp_data[b_i];
      }

      if (h > 0.0) {
        if (l < 1.0) {
          b_input_sizes_idx_0 = 0;
          scalarLB = 0;
        } else {
          if (input_sizes_idx_1 < 1) {
            rtDynamicBoundsError(1, 1, input_sizes_idx_1, &rb_emlrtBCI);
          }

          if ((int)l > input_sizes_idx_1) {
            rtDynamicBoundsError(2, 1, input_sizes_idx_1, &sb_emlrtBCI);
          }

          b_input_sizes_idx_0 = (int)l;
          if (input_sizes_idx_0 < 1) {
            rtDynamicBoundsError(1, 1, input_sizes_idx_0, &tb_emlrtBCI);
          }

          if ((int)l > input_sizes_idx_0) {
            rtDynamicBoundsError(2, 1, input_sizes_idx_0, &ub_emlrtBCI);
          }

          scalarLB = (int)l;
        }

        if ((sizes_idx_1 - 1 < 1) || (sizes_idx_1 - 1 > sizes_idx_1)) {
          rtDynamicBoundsError(sizes_idx_1 - 1, 1, sizes_idx_1, &kb_emlrtBCI);
        }

        if (c_input_sizes_idx_1 < 1) {
          rtDynamicBoundsError(c_input_sizes_idx_1, 1, c_input_sizes_idx_1,
                               &lb_emlrtBCI);
        }

        if ((b_input_sizes_idx_0 != scalarLB) && ((b_input_sizes_idx_0 != 1) &&
             (scalarLB != 1))) {
          emlrtDimSizeImpxCheckR2021b(b_input_sizes_idx_0, scalarLB, &m_emlrtECI);
        }

        if (l < 1.0) {
          input_sizes_idx_0 = 0;
        } else {
          if (input_sizes_idx_1 < 1) {
            rtDynamicBoundsError(1, 1, input_sizes_idx_1, &pb_emlrtBCI);
          }

          if ((int)l > input_sizes_idx_1) {
            rtDynamicBoundsError(2, 1, input_sizes_idx_1, &qb_emlrtBCI);
          }

          input_sizes_idx_0 = (int)l;
        }

        if (sizes_idx_1 < 1) {
          rtDynamicBoundsError(sizes_idx_1, 1, sizes_idx_1, &mb_emlrtBCI);
        }

        if (b_input_sizes_idx_0 == scalarLB) {
          tmp_size[0] = 1;
          tmp_size[1] = b_input_sizes_idx_0;
          for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
            tmp_data[b_i] = bh_data[(bh->size[0] + bh->size[0] * b_i) - 2] +
              bh_diff_data[(bh_diff->size[0] + bh_diff->size[0] * b_i) - 1];
          }
        } else {
          binary_expand_op_43(tmp_data, tmp_size, bh, b_input_sizes_idx_0,
                              bh_diff, scalarLB);
        }

        result[0] = 1;
        result[1] = input_sizes_idx_0;
        rtSubAssignSizeCheck(&result[0], 2, &tmp_size[0], 2, &n_emlrtECI);
        for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
          bh_data[(bh->size[0] + bh->size[0] * b_i) - 1] = tmp_data[b_i];
        }
      }

      if (l < 1.0) {
        scalarLB = 0;
      } else {
        if (se->size[0] < 1) {
          rtDynamicBoundsError(1, 1, se->size[0], &nb_emlrtBCI);
        }

        if ((int)l > se->size[0]) {
          rtDynamicBoundsError((int)l, 1, se->size[0], &ob_emlrtBCI);
        }

        scalarLB = (int)l;
      }

      result[1] = scalarLB;
      indexShapeCheck(se->size[0], result);
      b_b = ((seh->size[0] != 0) && (seh->size[1] != 0));
      if (b_b) {
        b_input_sizes_idx_0 = seh->size[1];
      } else if (scalarLB != 0) {
        b_input_sizes_idx_0 = scalarLB;
      } else {
        b_input_sizes_idx_0 = seh->size[1];
      }

      if ((seh->size[1] != b_input_sizes_idx_0) && ((seh->size[0] != 0) &&
           (seh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((scalarLB != b_input_sizes_idx_0) && (scalarLB != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (b_input_sizes_idx_0 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_1 = seh->size[0];
      } else {
        input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (scalarLB != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      for (b_i = 0; b_i < scalarLB; b_i++) {
        b_bh_data[b_i] = u_data[b_i];
      }

      input_sizes_idx_0 = input_sizes_idx_1 + b_sizes_idx_1;
      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = input_sizes_idx_0;
      c_shock_series->size[1] = b_input_sizes_idx_0;
      emxEnsureCapacity_real_T(c_shock_series, scalarLB);
      grp_data = c_shock_series->data;
      for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          grp_data[i1 + c_shock_series->size[0] * b_i] = seh_data[i1 +
            input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
          grp_data[input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
            b_bh_data[b_sizes_idx_1 * b_i];
        }
      }

      scalarLB = seh->size[0] * seh->size[1];
      seh->size[0] = input_sizes_idx_0;
      seh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(seh, scalarLB);
      seh_data = seh->data;
      scalarLB = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < scalarLB; b_i++) {
        seh_data[b_i] = grp_data[b_i];
      }

      b_b = ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] !=
              0));
      if (b_b) {
        b_input_sizes_idx_0 = prmtr_point_store->size[1];
      } else if (b->size[0] != 0) {
        b_input_sizes_idx_0 = b->size[0];
      } else {
        b_input_sizes_idx_0 = prmtr_point_store->size[1];
      }

      if ((prmtr_point_store->size[1] != b_input_sizes_idx_0) &&
          ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] != 0)))
      {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b->size[0] != b_input_sizes_idx_0) && (b->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (b_input_sizes_idx_0 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_1 = prmtr_point_store->size[0];
      } else {
        input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (b->size[0] != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      scalarLB = grp->size[0] * grp->size[1];
      grp->size[0] = 1;
      input_sizes_idx_0 = b->size[0];
      grp->size[1] = b->size[0];
      emxEnsureCapacity_real_T(grp, scalarLB);
      grp_data = grp->data;
      for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
        grp_data[b_i] = b_data[b_i];
      }

      input_sizes_idx_0 = input_sizes_idx_1 + b_sizes_idx_1;
      scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = input_sizes_idx_0;
      b_irf_diff_store->size[1] = b_input_sizes_idx_0;
      emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
      b_irf_diff_store_data = b_irf_diff_store->data;
      for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
            prmtr_point_store_data[i1 + input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
        for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
          b_irf_diff_store_data[input_sizes_idx_1 + b_irf_diff_store->size[0] *
            b_i] = grp_data[b_sizes_idx_1 * b_i];
        }
      }

      scalarLB = prmtr_point_store->size[0] * prmtr_point_store->size[1];
      prmtr_point_store->size[0] = input_sizes_idx_0;
      prmtr_point_store->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(prmtr_point_store, scalarLB);
      prmtr_point_store_data = prmtr_point_store->data;
      scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (b_i = 0; b_i < scalarLB; b_i++) {
        prmtr_point_store_data[b_i] = b_irf_diff_store_data[b_i];
      }
    }

    b_b = ((irf_diff_store->size[0] != 0) && (irf_diff_store->size[1] != 0));
    if (b_b) {
      input_sizes_idx_0 = irf_diff_store->size[0];
    } else if ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0)) {
      input_sizes_idx_0 = bh_diff->size[0];
    } else {
      input_sizes_idx_0 = irf_diff_store->size[0];
      if (bh_diff->size[0] > irf_diff_store->size[0]) {
        input_sizes_idx_0 = bh_diff->size[0];
      }
    }

    if ((irf_diff_store->size[0] != input_sizes_idx_0) && ((irf_diff_store->
          size[0] != 0) && (irf_diff_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((bh_diff->size[0] != input_sizes_idx_0) && ((bh_diff->size[0] != 0) &&
         (bh_diff->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_0 == 0);
    if (empty_non_axis_sizes || b_b) {
      b_input_sizes_idx_0 = irf_diff_store->size[1];
    } else {
      b_input_sizes_idx_0 = 0;
    }

    if (empty_non_axis_sizes || ((bh_diff->size[0] != 0) && (bh_diff->size[1] !=
          0))) {
      b_input_sizes_idx_1 = (signed char)bh_diff->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = input_sizes_idx_0;
    input_sizes_idx_1 = b_input_sizes_idx_0 + b_input_sizes_idx_1;
    b_irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
      for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
          irf_diff_store_data[i1 + input_sizes_idx_0 * b_i];
      }
    }

    scalarLB = b_input_sizes_idx_1;
    for (b_i = 0; b_i < scalarLB; b_i++) {
      for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * (b_i +
          b_input_sizes_idx_0)] = bh_diff_data[i1 + input_sizes_idx_0 * b_i];
      }
    }

    scalarLB = irf_diff_store->size[0] * irf_diff_store->size[1];
    irf_diff_store->size[0] = b_irf_diff_store->size[0];
    irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(irf_diff_store, scalarLB);
    irf_diff_store_data = irf_diff_store->data;
    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (b_i = 0; b_i < scalarLB; b_i++) {
      irf_diff_store_data[b_i] = b_irf_diff_store_data[b_i];
    }

    b_b = ((se_store->size[0] != 0) && (se_store->size[1] != 0));
    if (b_b) {
      input_sizes_idx_0 = se_store->size[0];
    } else if ((seh->size[0] != 0) && (seh->size[1] != 0)) {
      input_sizes_idx_0 = seh->size[0];
    } else {
      input_sizes_idx_0 = se_store->size[0];
      if (seh->size[0] > se_store->size[0]) {
        input_sizes_idx_0 = seh->size[0];
      }
    }

    if ((se_store->size[0] != input_sizes_idx_0) && ((se_store->size[0] != 0) &&
         (se_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((seh->size[0] != input_sizes_idx_0) && ((seh->size[0] != 0) &&
         (seh->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_0 == 0);
    if (empty_non_axis_sizes || b_b) {
      b_input_sizes_idx_0 = se_store->size[1];
    } else {
      b_input_sizes_idx_0 = 0;
    }

    if (empty_non_axis_sizes || ((seh->size[0] != 0) && (seh->size[1] != 0))) {
      sizes_idx_1 = seh->size[1];
    } else {
      sizes_idx_1 = 0;
    }

    scalarLB = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = input_sizes_idx_0;
    input_sizes_idx_1 = b_input_sizes_idx_0 + sizes_idx_1;
    b_irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, scalarLB);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (b_i = 0; b_i < b_input_sizes_idx_0; b_i++) {
      for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * b_i] =
          se_store_data[i1 + input_sizes_idx_0 * b_i];
      }
    }

    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
        b_irf_diff_store_data[i1 + b_irf_diff_store->size[0] * (b_i +
          b_input_sizes_idx_0)] = seh_data[i1 + input_sizes_idx_0 * b_i];
      }
    }

    scalarLB = se_store->size[0] * se_store->size[1];
    se_store->size[0] = b_irf_diff_store->size[0];
    se_store->size[1] = input_sizes_idx_1;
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
  emxFree_real_T(&b_block_exogenous_controls);
  emxFree_real_T(&d_shock_series);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irf_diff_store);
  emxFree_real_T(&a);
  emxFree_real_T(&varargin_1);
  emxFree_real_T(&r1);
  emxFree_boolean_T(&r);
  emxFree_real_T(&se);
  emxFree_real_T(&u);
  emxFree_real_T(&b);
  emxFree_real_T(&z);
  emxFree_real_T(&x);
  emxFree_real_T(&grp);
  emxFree_real_T(&instrumented_variables);
  emxFree_real_T(&y);
  emxFree_real_T(&seh);
  emxFree_real_T(&bh_diff);
  emxFree_real_T(&bh);
  emxFree_real_T(&x_other_lags);
}

/* End of code generation (CLP_diff_fcn.c) */
