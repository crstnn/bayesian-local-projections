/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * CLP_fcn.c
 *
 * Code generation for function 'CLP_fcn'
 *
 */

/* Include files */
#include "CLP_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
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
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_38(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7);

/* Function Definitions */
static void binary_expand_op_38(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3, int in4, int in5, int in6, int in7)
{
  const double *in2_data;
  double *in1_data;
  int i;
  int i1;
  int i2;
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

  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = in5;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_0_0 = (in4 - in3 != 1);
  stride_1_0 = (i != 1);
  for (i1 = 0; i1 < in5; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = in2_data[(in3 + i2 * stride_0_0) +
        in2->size[0] * i1] - in2_data[(in6 + i2 * stride_1_0) + in2->size[0] *
        i1];
    }
  }
}

void CLP_fcn(const emxArray_real_T *endogenous_variables, const emxArray_real_T *
             block_exogenous_controls, const emxArray_real_T *shock_series,
             double l, const emxArray_real_T *dummies1, const emxArray_real_T
             *dummies2, const double norm_sign_data[], int norm_sign_size,
             double iv, double h_max, double p, double ld, double leads, double
             ps, double trend, emxArray_real_T *irf_store, emxArray_real_T
             *se_store, emxArray_real_T *prmtr_point_store, emxArray_real_T *b1)
{
  static rtBoundsCheckInfo ab_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 155,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 192,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 155,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 192,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 155,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 190,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 155,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 190,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 91,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 84,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 217,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 185,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 217,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 185,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 89,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 82,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 149,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 185,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 149,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 185,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 118,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 146,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 185,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 259,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 146,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 185,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 259,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 80,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 190,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 183,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 258,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 155,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 207,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 183,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo m_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 258,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 171,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 207,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 181,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 70,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 255,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 171,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 203,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 181,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 76,/* lineNo */
    "norm_sign",                       /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 255,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 168,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 203,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 76,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 254,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 168,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 203,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 254,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 203,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 240,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 159,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 203,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 63,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 240,/* lineNo */
    "se",                              /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 203,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 239,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 201,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 239,/* lineNo */
    "b",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 201,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 65,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 102,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 108,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 192,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 192,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 100,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 108,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 192,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 91,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 84,/* lineNo */
    "x",                               /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 161,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 192,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 168,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 65,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 159,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 161,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 76,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 161,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 80,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 155,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 80,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 155,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 102,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 217,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 102,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 217,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 100,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 149,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 91,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 146,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 91,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 181,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 89,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 181,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 118,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 207,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 118,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 203,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 255,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 203,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 254,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 201,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 108,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 192,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 84,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 192,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 84,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 190,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 82,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 185,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 80,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 185,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 80,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 183,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 146,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 181,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 146,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 63,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 171,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 63,/* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo b_emlrtECI = { 1,/* nDims */
    63,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo c_emlrtECI = { 1,/* nDims */
    76,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo d_emlrtECI = { 1,/* nDims */
    80,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo e_emlrtECI = { 1,/* nDims */
    84,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo f_emlrtECI = { -1,/* nDims */
    84,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo g_emlrtECI = { 1,/* nDims */
    91,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo h_emlrtECI = { -1,/* nDims */
    91,                                /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo i_emlrtECI = { 1,/* nDims */
    102,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo j_emlrtECI = { -1,/* nDims */
    102,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo k_emlrtECI = { 1,/* nDims */
    155,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
    185,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo m_emlrtECI = { -1,/* nDims */
    185,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { 1,/* nDims */
    192,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { -1,/* nDims */
    192,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { 1,/* nDims */
    203,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { -1,/* nDims */
    203,                               /* lineNo */
    "CLP_fcn"                          /* fName */
  };

  emxArray_boolean_T *b_shock_series;
  emxArray_boolean_T *r;
  emxArray_real_T *b;
  emxArray_real_T *b_block_exogenous_controls;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irf_store;
  emxArray_real_T *b_x;
  emxArray_real_T *bh;
  emxArray_real_T *c_shock_series;
  emxArray_real_T *c_x;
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
  const double *block_exogenous_controls_data;
  const double *endogenous_variables_data;
  const double *shock_series_data;
  double group_size;
  double h;
  double j;
  double p_max;
  double *b_data;
  double *b_irf_store_data;
  double *bh_data;
  double *grp_data;
  double *irf_store_data;
  double *prmtr_point_store_data;
  double *se_store_data;
  double *seh_data;
  double *x_data;
  double *x_other_lags_data;
  double *y_data;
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
  irf_store_data = irf_store->data;
  shock_series_data = shock_series->data;
  block_exogenous_controls_data = block_exogenous_controls->data;
  endogenous_variables_data = endogenous_variables->data;

  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Calculates classical local projection estimates of IRFs */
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
  /* nw                       nw=1 means calculate Newey West standard errors,otherwise standard OLS or IV */
  /* ld                       ld=1 means long difference specification */
  /* leads                    leads=1 means include some min(h,p) leads, no longer SUR unless residuals uncorrelated */
  /* ps                       ps=1 selects the Piger-Stockwell (2025) specification for the non-IV/OLS regressors below: only the response variable's own lags are first-differenced when ld=1 (other variables' lags enter in levels, in a separate trailing block), and controls/block-exogenous-control lags are left in levels rather than differenced. Only the iv==0 branch differs by ps -- the iv==1 (control-function 2SLS) branch is identical either way, so it is shared/unconditional below. */
  /*  */
  /* trend                    (optional, default 1) 1 includes a linear time trend with the intercept; 0 drops it */
  /*  */
  /*  OUTPUTS */
  /* irf_store                Estimated impulse responses from horizon 0 to hmax */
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
  irf_store->size[0] = 0;
  irf_store->size[1] = 0;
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
  emxInit_real_T(&seh, 2);
  seh_data = seh->data;
  emxInit_real_T(&y, 1);
  emxInit_real_T(&instrumented_variables, 2);
  emxInit_real_T(&grp, 2);
  grp_data = grp->data;
  emxInit_real_T(&x, 2);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&u, 1);
  emxInit_real_T(&se, 1);
  emxInit_boolean_T(&r, 1);
  emxInit_real_T(&r1, 2);
  emxInit_real_T(&varargin_1, 2);
  emxInit_real_T(&b_irf_store, 2);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_real_T(&b_block_exogenous_controls, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&c_x, 2);
  while (i <= N) {
    int b_loop_ub;
    int c_input_sizes_idx_1;
    int d_input_sizes_idx_1;
    int input_sizes_idx_1;
    int loop_ub;
    int sizes_idx_1;
    signed char e_input_sizes_idx_1;
    bool b_b;
    bool empty_non_axis_sizes;
    bh->size[0] = 0;
    bh->size[1] = 0;
    seh->size[0] = 0;
    seh->size[1] = 0;

    /* horizon for LP */
    for (h = 0.0; h <= h_max; h++) {
      double b_b_data[2];
      double a;
      double c_b;
      int b_input_sizes_idx_1;
      int sizes_idx_0;
      p = p_max;

      /* reset back to original p if changed for long differences */
      if (ld == 1.0) {
        p = p_max + 1.0;
        a = ((p_max + 1.0) + 1.0) + h;
        if (a > T) {
          b_input_sizes_idx_1 = 0;
          b_loop_ub = 0;
        } else {
          if (a != (int)floor(a)) {
            rtIntegerError(a, &yb_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &qe_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)a - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &re_emlrtBCI);
          }

          b_loop_ub = T;
        }

        a = ((double)T - h) - 1.0;
        if (((p_max + 1.0) + 1.0) - 1.0 > a) {
          c_input_sizes_idx_1 = 0;
          d_input_sizes_idx_1 = 0;
        } else {
          if (((p_max + 1.0) + 1.0) - 1.0 != (int)floor(((p_max + 1.0) + 1.0) -
               1.0)) {
            rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &xb_emlrtDCI);
          }

          if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) || ((int)(((p_max + 1.0)
                 + 1.0) - 1.0) > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &oe_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &pe_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)a;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &m_emlrtBCI);
        }

        loop_ub = b_loop_ub - b_input_sizes_idx_1;
        input_sizes_idx_1 = d_input_sizes_idx_1 - c_input_sizes_idx_1;
        if ((loop_ub != input_sizes_idx_1) && ((loop_ub != 1) &&
             (input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(loop_ub, input_sizes_idx_1, &b_emlrtECI);
        }

        if (loop_ub == input_sizes_idx_1) {
          b_loop_ub = y->size[0];
          y->size[0] = loop_ub;
          emxEnsureCapacity_real_T(y, b_loop_ub);
          y_data = y->data;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            y_data[b_i] = endogenous_variables_data[(b_input_sizes_idx_1 + b_i)
              + endogenous_variables->size[0] * (i - 1)] -
              endogenous_variables_data[(c_input_sizes_idx_1 + b_i) +
              endogenous_variables->size[0] * (i - 1)];
          }
        } else {
          binary_expand_op_9(y, endogenous_variables, b_input_sizes_idx_1,
                             b_loop_ub, i, c_input_sizes_idx_1,
                             d_input_sizes_idx_1);
        }
      } else {
        a = (p_max + 1.0) + h;
        if (a > T) {
          input_sizes_idx_1 = 0;
          b_loop_ub = 0;
        } else {
          if (a != (int)floor(a)) {
            rtIntegerError(a, &ac_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &te_emlrtBCI);
          }

          input_sizes_idx_1 = (int)a - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &ue_emlrtBCI);
          }

          b_loop_ub = T;
        }

        if (i > N) {
          rtDynamicBoundsError(i, 1, N, &se_emlrtBCI);
        }

        d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
        b_loop_ub = y->size[0];
        y->size[0] = d_input_sizes_idx_1;
        emxEnsureCapacity_real_T(y, b_loop_ub);
        y_data = y->data;
        for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
          y_data[b_i] = endogenous_variables_data[(input_sizes_idx_1 + b_i) +
            endogenous_variables->size[0] * (i - 1)];
        }
      }

      if (iv == 1.0) {
        double d;
        int c_loop_ub;
        int d_loop_ub;
        int e_loop_ub;
        int i2;
        bool b_b1;
        if (N < 1) {
          rtDynamicBoundsError(1, 1, N, &n_emlrtBCI);
        }

        c_loop_ub = endogenous_variables->size[0];
        b_loop_ub = b->size[0];
        b->size[0] = endogenous_variables->size[0];
        emxEnsureCapacity_real_T(b, b_loop_ub);
        b_data = b->data;
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          b_data[b_i] = norm_sign_data[0] * endogenous_variables_data[b_i];
        }

        b_loop_ub = instrumented_variables->size[0] *
          instrumented_variables->size[1];
        instrumented_variables->size[0] = endogenous_variables->size[0];
        instrumented_variables->size[1] = 1;
        emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
        y_data = instrumented_variables->data;
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          y_data[b_i] = b_data[b_i];
        }

        if (l > 1.0) {
          instrumented_variables->size[0] = 0;
          instrumented_variables->size[1] = 1;
          for (m = 0; m < 2; m++) {
            a = (((double)m + 1.0) - 1.0) * group_size + 1.0;
            c_b = ((double)m + 1.0) * group_size;
            if (rtIsNaN(a) || rtIsNaN(c_b)) {
              b_loop_ub = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, b_loop_ub);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (c_b < a) {
              grp->size[0] = 1;
              grp->size[1] = 0;
            } else if ((rtIsInf(a) || rtIsInf(c_b)) && (a == c_b)) {
              b_loop_ub = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, b_loop_ub);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (floor(a) == a) {
              d_input_sizes_idx_1 = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              b_loop_ub = (int)(c_b - a);
              grp->size[1] = b_loop_ub + 1;
              emxEnsureCapacity_real_T(grp, d_input_sizes_idx_1);
              grp_data = grp->data;
              for (b_i = 0; b_i <= b_loop_ub; b_i++) {
                grp_data[b_i] = a + (double)b_i;
              }
            } else {
              eml_float_colon(a, c_b, grp);
              grp_data = grp->data;
            }

            /* side m's own group of instrument columns within shock_series */
            if (m + 1 > norm_sign_size) {
              rtDynamicBoundsError(2, 1, norm_sign_size, &o_emlrtBCI);
            }

            b_loop_ub = b->size[0];
            b->size[0] = c_loop_ub;
            emxEnsureCapacity_real_T(b, b_loop_ub);
            b_data = b->data;
            for (b_i = 0; b_i < c_loop_ub; b_i++) {
              b_data[b_i] = norm_sign_data[m] * endogenous_variables_data[b_i];
            }

            d_input_sizes_idx_1 = shock_series->size[0];
            b_loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
            b_shock_series->size[0] = shock_series->size[0];
            input_sizes_idx_1 = grp->size[1];
            b_shock_series->size[1] = grp->size[1];
            emxEnsureCapacity_boolean_T(b_shock_series, b_loop_ub);
            b_shock_series_data = b_shock_series->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                if (grp_data[b_i] != (int)floor(grp_data[b_i])) {
                  rtIntegerError(grp_data[b_i], &d_emlrtDCI);
                }

                b_loop_ub = (int)grp_data[b_i];
                if ((b_loop_ub < 1) || (b_loop_ub > k)) {
                  rtDynamicBoundsError(b_loop_ub, 1, k, &p_emlrtBCI);
                }

                b_shock_series_data[i1 + b_shock_series->size[0] * b_i] =
                  (shock_series_data[i1 + shock_series->size[0] * (b_loop_ub - 1)]
                   > 0.0);
              }
            }

            b_any(b_shock_series, r);
            b_shock_series_data = r->data;
            if ((c_loop_ub != r->size[0]) && ((c_loop_ub != 1) && (r->size[0] !=
                  1))) {
              emlrtDimSizeImpxCheckR2021b(c_loop_ub, r->size[0], &c_emlrtECI);
            }

            if (b->size[0] == r->size[0]) {
              for (b_i = 0; b_i < c_loop_ub; b_i++) {
                b_data[b_i] *= (double)b_shock_series_data[b_i];
              }
            } else {
              binary_expand_op_6(b, r);
              b_data = b->data;
            }

            b_b = ((instrumented_variables->size[0] != 0) &&
                   (instrumented_variables->size[1] != 0));
            if (b_b) {
              loop_ub = instrumented_variables->size[0];
            } else if (b->size[0] != 0) {
              loop_ub = b->size[0];
            } else {
              loop_ub = instrumented_variables->size[0];
            }

            if ((instrumented_variables->size[0] != loop_ub) &&
                ((instrumented_variables->size[0] != 0) &&
                 (instrumented_variables->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b->size[0] != loop_ub) && (b->size[0] != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (loop_ub == 0);
            if (empty_non_axis_sizes || b_b) {
              d_input_sizes_idx_1 = instrumented_variables->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || (b->size[0] != 0)) {
              input_sizes_idx_1 = 1;
            } else {
              input_sizes_idx_1 = 0;
            }

            b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
            b_irf_store->size[0] = loop_ub;
            c_input_sizes_idx_1 = d_input_sizes_idx_1 + input_sizes_idx_1;
            b_irf_store->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
            b_irf_store_data = b_irf_store->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                b_irf_store_data[i1 + b_irf_store->size[0] * b_i] = y_data[i1 +
                  loop_ub * b_i];
              }
            }

            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                b_irf_store_data[i1 + b_irf_store->size[0] * d_input_sizes_idx_1]
                  = b_data[i1];
              }
            }

            b_loop_ub = instrumented_variables->size[0] *
              instrumented_variables->size[1];
            instrumented_variables->size[0] = b_irf_store->size[0];
            instrumented_variables->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
            y_data = instrumented_variables->data;
            b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              y_data[b_i] = b_irf_store_data[b_i];
            }

            /* any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times */
          }
        }

        d = (double)T - h;
        if (p + 1.0 > d) {
          c_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &v_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, instrumented_variables->
                                 size[0], &jc_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)d, 1, instrumented_variables->size[0],
                                 &kc_emlrtBCI);
          }

          loop_ub = (int)d;
        }

        if (p > d - 1.0) {
          sizes_idx_0 = 0;
          d_input_sizes_idx_1 = 0;
        } else {
          if (p != (int)floor(p)) {
            rtIntegerError(p, &u_emlrtDCI);
          }

          if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                 &hc_emlrtBCI);
          }

          sizes_idx_0 = (int)p - 1;
          if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
               instrumented_variables->size[0])) {
            rtDynamicBoundsError((int)(d - 1.0), 1, instrumented_variables->
                                 size[0], &ic_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)(d - 1.0);
        }

        sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
        input_sizes_idx_1 = d_input_sizes_idx_1 - sizes_idx_0;
        if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
             (input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
            &d_emlrtECI);
        }

        a = ((double)T - p) - h;
        if (a < 1.0) {
          grp->size[0] = 1;
          grp->size[1] = 0;
        } else {
          b_loop_ub = grp->size[0] * grp->size[1];
          grp->size[0] = 1;
          grp->size[1] = (int)(a - 1.0) + 1;
          emxEnsureCapacity_real_T(grp, b_loop_ub);
          grp_data = grp->data;
          b_loop_ub = (int)(a - 1.0);
          for (b_i = 0; b_i <= b_loop_ub; b_i++) {
            grp_data[b_i] = (double)b_i + 1.0;
          }
        }

        if (sizes_idx_1 == input_sizes_idx_1) {
          b_loop_ub = varargin_1->size[0] * varargin_1->size[1];
          varargin_1->size[0] = sizes_idx_1;
          b_input_sizes_idx_1 = instrumented_variables->size[1];
          varargin_1->size[1] = instrumented_variables->size[1];
          emxEnsureCapacity_real_T(varargin_1, b_loop_ub);
          b_irf_store_data = varargin_1->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < sizes_idx_1; i1++) {
              b_irf_store_data[i1 + varargin_1->size[0] * b_i] = y_data
                [(c_input_sizes_idx_1 + i1) + instrumented_variables->size[0] *
                b_i] - y_data[(sizes_idx_0 + i1) + instrumented_variables->size
                [0] * b_i];
            }
          }
        } else {
          binary_expand_op_10(varargin_1, instrumented_variables,
                              c_input_sizes_idx_1, loop_ub, sizes_idx_0,
                              d_input_sizes_idx_1);
          b_irf_store_data = varargin_1->data;
        }

        if (!(a >= 0.0)) {
          rtNonNegativeError(a, &e_emlrtDCI);
        }

        if (a != (int)floor(a)) {
          rtIntegerError(a, &f_emlrtDCI);
        }

        d_input_sizes_idx_1 = grp->size[1];
        b_loop_ub = u->size[0];
        u->size[0] = grp->size[1];
        emxEnsureCapacity_real_T(u, b_loop_ub);
        y_data = u->data;
        for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
          y_data[b_i] = grp_data[b_i];
        }

        repmat(u, trend, instrumented_variables);
        y_data = instrumented_variables->data;
        b_b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
        if (b_b) {
          loop_ub = varargin_1->size[0];
        } else if ((int)a != 0) {
          loop_ub = (int)a;
        } else if ((instrumented_variables->size[0] != 0) &&
                   (instrumented_variables->size[1] != 0)) {
          loop_ub = instrumented_variables->size[0];
        } else {
          loop_ub = varargin_1->size[0];
          if ((int)a > varargin_1->size[0]) {
            loop_ub = (int)a;
          }

          if (instrumented_variables->size[0] > loop_ub) {
            loop_ub = instrumented_variables->size[0];
          }
        }

        if ((varargin_1->size[0] != loop_ub) && ((varargin_1->size[0] != 0) &&
             (varargin_1->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if (((int)a != loop_ub) && ((int)a != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((instrumented_variables->size[0] != loop_ub) &&
            ((instrumented_variables->size[0] != 0) &&
             (instrumented_variables->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (loop_ub == 0);
        if (empty_non_axis_sizes || b_b) {
          d_input_sizes_idx_1 = varargin_1->size[1];
        } else {
          d_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((int)a != 0)) {
          e_input_sizes_idx_1 = 1;
        } else {
          e_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((instrumented_variables->size[0] != 0) &&
             (instrumented_variables->size[1] != 0))) {
          sizes_idx_1 = instrumented_variables->size[1];
        } else {
          sizes_idx_1 = 0;
        }

        b_loop_ub = x->size[0] * x->size[1];
        x->size[0] = loop_ub;
        x->size[1] = (d_input_sizes_idx_1 + e_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, b_loop_ub);
        grp_data = x->data;
        for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < loop_ub; i1++) {
            grp_data[i1 + x->size[0] * b_i] = b_irf_store_data[i1 + loop_ub *
              b_i];
          }
        }

        b_loop_ub = e_input_sizes_idx_1;
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          for (i1 = 0; i1 < loop_ub; i1++) {
            grp_data[i1 + x->size[0] * d_input_sizes_idx_1] = 1.0;
          }
        }

        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < loop_ub; i1++) {
            grp_data[i1 + x->size[0] * ((b_i + d_input_sizes_idx_1) +
              e_input_sizes_idx_1)] = y_data[i1 + loop_ub * b_i];
          }
        }

        /* OCR, constant, time trend */
        b_b1 = !isequal(block_exogenous_controls);
        if (b_b1) {
          if (p + 1.0 > d) {
            input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &t_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &fc_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                   &gc_emlrtBCI);
            }

            b_loop_ub = (int)d;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            sizes_idx_0 = x->size[0];
          } else {
            d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
            if ((d_input_sizes_idx_1 != 0) && (block_exogenous_controls->size[1]
                 != 0)) {
              sizes_idx_0 = d_input_sizes_idx_1;
            } else {
              sizes_idx_0 = x->size[0];
              if (d_input_sizes_idx_1 > x->size[0]) {
                sizes_idx_0 = d_input_sizes_idx_1;
              }
            }
          }

          if ((x->size[0] != sizes_idx_0) && ((x->size[0] != 0) && (x->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          loop_ub = b_loop_ub - input_sizes_idx_1;
          if ((loop_ub != sizes_idx_0) && ((loop_ub != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (sizes_idx_0 == 0);
          if (empty_non_axis_sizes || b_b) {
            b_input_sizes_idx_1 = x->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((loop_ub != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          b_loop_ub = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = loop_ub;
          d_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_block_exogenous_controls, b_loop_ub);
          y_data = b_block_exogenous_controls->data;
          for (b_i = 0; b_i < d_loop_ub; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              y_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                block_exogenous_controls->size[0] * b_i];
            }
          }

          b_loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = sizes_idx_0;
          i2 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = i2;
          emxEnsureCapacity_real_T(b_x, b_loop_ub);
          x_data = b_x->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < sizes_idx_0; i1++) {
              x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_0 * b_i];
            }
          }

          b_loop_ub = e_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < sizes_idx_0; i1++) {
              x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                y_data[i1 + sizes_idx_0 * b_i];
            }
          }

          e_loop_ub = b_x->size[0];
          b_loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = i2;
          emxEnsureCapacity_real_T(x, b_loop_ub);
          grp_data = x->data;
          b_loop_ub = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            grp_data[b_i] = x_data[b_i];
          }

          if (ld == 1.0) {
            if (p + 1.0 > d) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &s_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &dc_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &ec_emlrtBCI);
              }

              loop_ub = (int)d;
            }

            if (p > d - 1.0) {
              d_input_sizes_idx_1 = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &r_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)p, 1, block_exogenous_controls->size[0],
                                     &bc_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)p - 1;
              if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(d - 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &cc_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)(d - 1.0);
            }

            sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
            input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
            if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                 (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                &e_emlrtECI);
            }

            a = (double)(x->size[1] - block_exogenous_controls->size[1]) + 1.0;
            if (a > x->size[1]) {
              sizes_idx_0 = 0;
              i2 = 0;
            } else {
              b_loop_ub = (int)a;
              if ((a < 1.0) || (b_loop_ub > i2)) {
                rtDynamicBoundsError(b_loop_ub, 1, i2, &yb_emlrtBCI);
              }

              sizes_idx_0 = b_loop_ub - 1;
              if (i2 < 1) {
                rtDynamicBoundsError(i2, 1, i2, &ac_emlrtBCI);
              }
            }

            if (sizes_idx_1 == input_sizes_idx_1) {
              b_loop_ub = r1->size[0] * r1->size[1];
              r1->size[0] = sizes_idx_1;
              r1->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(r1, b_loop_ub);
              y_data = r1->data;
              for (b_i = 0; b_i < d_loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  y_data[i1 + r1->size[0] * b_i] =
                    block_exogenous_controls_data[(b_input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i] -
                    block_exogenous_controls_data[(d_input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_10(r1, block_exogenous_controls,
                                  b_input_sizes_idx_1, loop_ub,
                                  d_input_sizes_idx_1, c_input_sizes_idx_1);
              y_data = r1->data;
            }

            result[0] = b_x->size[0];
            b_loop_ub = i2 - sizes_idx_0;
            result[1] = b_loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &f_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < e_loop_ub; i1++) {
                grp_data[i1 + x->size[0] * (sizes_idx_0 + b_i)] = y_data[i1 +
                  result[0] * b_i];
              }
            }
          }
        }

        for (j = 1.0; j <= p_max; j++) {
          a = (p + 1.0) - j;
          c_b = d - j;
          if (a > c_b) {
            loop_ub = 0;
            b_loop_ub = 0;
          } else {
            if (a != (int)floor(a)) {
              rtIntegerError(a, &l_emlrtDCI);
            }

            if (((int)a < 1) || ((int)a > c_loop_ub)) {
              rtDynamicBoundsError((int)a, 1, c_loop_ub, &fb_emlrtBCI);
            }

            loop_ub = (int)a - 1;
            if (((int)c_b < 1) || ((int)c_b > c_loop_ub)) {
              rtDynamicBoundsError((int)c_b, 1, c_loop_ub, &gb_emlrtBCI);
            }

            b_loop_ub = (int)c_b;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            sizes_idx_1 = x->size[0];
          } else {
            d_input_sizes_idx_1 = b_loop_ub - loop_ub;
            if ((d_input_sizes_idx_1 != 0) && (endogenous_variables->size[1] !=
                 0)) {
              sizes_idx_1 = d_input_sizes_idx_1;
            } else {
              sizes_idx_1 = x->size[0];
              if (d_input_sizes_idx_1 > x->size[0]) {
                sizes_idx_1 = d_input_sizes_idx_1;
              }
            }
          }

          if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          c_input_sizes_idx_1 = b_loop_ub - loop_ub;
          if ((c_input_sizes_idx_1 != sizes_idx_1) && ((c_input_sizes_idx_1 != 0)
               && (endogenous_variables->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            input_sizes_idx_1 = x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
               (endogenous_variables->size[1] != 0))) {
            e_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          b_loop_ub = b_endogenous_variables->size[0] *
            b_endogenous_variables->size[1];
          b_endogenous_variables->size[0] = c_input_sizes_idx_1;
          b_endogenous_variables->size[1] = N;
          emxEnsureCapacity_real_T(b_endogenous_variables, b_loop_ub);
          y_data = b_endogenous_variables->data;
          for (b_i = 0; b_i < N; b_i++) {
            for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
              y_data[i1 + b_endogenous_variables->size[0] * b_i] =
                endogenous_variables_data[(loop_ub + i1) +
                endogenous_variables->size[0] * b_i];
            }
          }

          b_loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = sizes_idx_1;
          i2 = input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = i2;
          emxEnsureCapacity_real_T(b_x, b_loop_ub);
          x_data = b_x->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < sizes_idx_1; i1++) {
              x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 * b_i];
            }
          }

          b_loop_ub = e_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < sizes_idx_1; i1++) {
              x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] = y_data[i1
                + sizes_idx_1 * b_i];
            }
          }

          e_loop_ub = b_x->size[0];
          b_loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = i2;
          emxEnsureCapacity_real_T(x, b_loop_ub);
          grp_data = x->data;
          b_loop_ub = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            grp_data[b_i] = x_data[b_i];
          }

          /* lags of output, inflation, and OCR */
          if (ld == 1.0) {
            double d1;
            double d2;
            if (a > c_b) {
              c_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &k_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > c_loop_ub)) {
                rtDynamicBoundsError((int)a, 1, c_loop_ub, &db_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)a - 1;
              if (((int)c_b < 1) || ((int)c_b > c_loop_ub)) {
                rtDynamicBoundsError((int)c_b, 1, c_loop_ub, &eb_emlrtBCI);
              }

              loop_ub = (int)c_b;
            }

            d1 = p - j;
            d2 = (d - 1.0) - j;
            if (d1 > d2) {
              b_input_sizes_idx_1 = 0;
              d_input_sizes_idx_1 = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &j_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > c_loop_ub)) {
                rtDynamicBoundsError((int)d1, 1, c_loop_ub, &bb_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > c_loop_ub)) {
                rtDynamicBoundsError((int)d2, 1, c_loop_ub, &cb_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)d2;
            }

            sizes_idx_0 = loop_ub - c_input_sizes_idx_1;
            input_sizes_idx_1 = d_input_sizes_idx_1 - b_input_sizes_idx_1;
            if ((sizes_idx_0 != input_sizes_idx_1) && ((sizes_idx_0 != 1) &&
                 (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_0, input_sizes_idx_1,
                &g_emlrtECI);
            }

            b_loop_ub = (x->size[1] - N) + 1;
            if (b_loop_ub > x->size[1]) {
              sizes_idx_1 = 0;
              i2 = 0;
            } else {
              if ((b_loop_ub < 1) || (b_loop_ub > i2)) {
                rtDynamicBoundsError(b_loop_ub, 1, i2, &y_emlrtBCI);
              }

              sizes_idx_1 = b_loop_ub - 1;
              if (i2 < 1) {
                rtDynamicBoundsError(i2, 1, i2, &ab_emlrtBCI);
              }
            }

            if (sizes_idx_0 == input_sizes_idx_1) {
              b_loop_ub = instrumented_variables->size[0] *
                instrumented_variables->size[1];
              instrumented_variables->size[0] = sizes_idx_0;
              instrumented_variables->size[1] = N;
              emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
              y_data = instrumented_variables->data;
              for (b_i = 0; b_i < N; b_i++) {
                for (i1 = 0; i1 < sizes_idx_0; i1++) {
                  y_data[i1 + instrumented_variables->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i] -
                    endogenous_variables_data[(b_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i];
                }
              }
            } else {
              binary_expand_op_10(instrumented_variables, endogenous_variables,
                                  c_input_sizes_idx_1, loop_ub,
                                  b_input_sizes_idx_1, d_input_sizes_idx_1);
              y_data = instrumented_variables->data;
            }

            result[0] = b_x->size[0];
            b_loop_ub = i2 - sizes_idx_1;
            result[1] = b_loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &instrumented_variables->size[0],
                                 2, &h_emlrtECI);
            result[0] = b_x->size[0];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < e_loop_ub; i1++) {
                grp_data[i1 + x->size[0] * (sizes_idx_1 + b_i)] = y_data[i1 +
                  result[0] * b_i];
              }
            }
          }

          if (b_b1) {
            if (a > c_b) {
              input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &i_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)a, 1, block_exogenous_controls->size[0],
                                     &w_emlrtBCI);
              }

              input_sizes_idx_1 = (int)a - 1;
              if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)c_b, 1, block_exogenous_controls->
                                     size[0], &x_emlrtBCI);
              }

              b_loop_ub = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = b_x->size[0];
            } else {
              d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                   [1] != 0)) {
                c_input_sizes_idx_1 = d_input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = b_x->size[0];
                if (d_input_sizes_idx_1 > b_x->size[0]) {
                  c_input_sizes_idx_1 = d_input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            loop_ub = b_loop_ub - input_sizes_idx_1;
            if ((loop_ub != c_input_sizes_idx_1) && ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              d_input_sizes_idx_1 = x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
            b_irf_store->size[0] = loop_ub;
            d_loop_ub = block_exogenous_controls->size[1];
            b_irf_store->size[1] = block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
            b_irf_store_data = b_irf_store->data;
            for (b_i = 0; b_i < d_loop_ub; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            i2 = d_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = i2;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 +
                  c_input_sizes_idx_1 * b_i];
              }
            }

            b_loop_ub = e_input_sizes_idx_1;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < c_input_sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + d_input_sizes_idx_1)] =
                  b_irf_store_data[i1 + c_input_sizes_idx_1 * b_i];
              }
            }

            e_loop_ub = b_x->size[0];
            b_loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = i2;
            emxEnsureCapacity_real_T(x, b_loop_ub);
            grp_data = x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            if (ld == 1.0) {
              if (a > c_b) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &h_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &u_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &v_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              a = p - j;
              c_b = (d - 1.0) - j;
              if (a > c_b) {
                d_input_sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &g_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &s_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &t_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)c_b;
              }

              sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
              input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                  &i_emlrtECI);
              }

              a = (double)(x->size[1] - block_exogenous_controls->size[1]) + 1.0;
              if (a > x->size[1]) {
                sizes_idx_0 = 0;
                i2 = 0;
              } else {
                b_loop_ub = (int)a;
                if ((a < 1.0) || (b_loop_ub > i2)) {
                  rtDynamicBoundsError(b_loop_ub, 1, i2, &q_emlrtBCI);
                }

                sizes_idx_0 = b_loop_ub - 1;
                if (i2 < 1) {
                  rtDynamicBoundsError(i2, 1, i2, &r_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_1) {
                b_loop_ub = instrumented_variables->size[0] *
                  instrumented_variables->size[1];
                instrumented_variables->size[0] = sizes_idx_1;
                instrumented_variables->size[1] = block_exogenous_controls->
                  size[1];
                emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
                y_data = instrumented_variables->data;
                for (b_i = 0; b_i < d_loop_ub; b_i++) {
                  for (i1 = 0; i1 < sizes_idx_1; i1++) {
                    y_data[i1 + instrumented_variables->size[0] * b_i] =
                      block_exogenous_controls_data[(b_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(d_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_10(instrumented_variables,
                                    block_exogenous_controls,
                                    b_input_sizes_idx_1, loop_ub,
                                    d_input_sizes_idx_1, c_input_sizes_idx_1);
                y_data = instrumented_variables->data;
              }

              result[0] = b_x->size[0];
              b_loop_ub = i2 - sizes_idx_0;
              result[1] = b_loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &instrumented_variables->size
                                   [0], 2, &j_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  grp_data[i1 + x->size[0] * (sizes_idx_0 + b_i)] = y_data[i1 +
                    result[0] * b_i];
                }
              }
            }
          }
        }

        if (p + 1.0 > d) {
          d_input_sizes_idx_1 = 0;
          b_loop_ub = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &q_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
          {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &wb_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > shock_series->size[0])) {
            rtDynamicBoundsError((int)d, 1, shock_series->size[0], &xb_emlrtBCI);
          }

          b_loop_ub = (int)d;
        }

        if (l + 1.0 > x->size[1]) {
          b_input_sizes_idx_1 = 0;
          c_input_sizes_idx_1 = 0;
        } else {
          if ((int)(l + 1.0) > x->size[1]) {
            rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &vb_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)(l + 1.0) - 1;
          c_input_sizes_idx_1 = x->size[1];
        }

        loop_ub = b_loop_ub - d_input_sizes_idx_1;
        b_b = ((loop_ub != 0) && (shock_series->size[1] != 0));
        if (b_b) {
          input_sizes_idx_1 = loop_ub;
        } else if ((x->size[0] != 0) && (c_input_sizes_idx_1 -
                    b_input_sizes_idx_1 != 0)) {
          input_sizes_idx_1 = x->size[0];
        } else {
          if (loop_ub >= 0) {
            input_sizes_idx_1 = loop_ub;
          } else {
            input_sizes_idx_1 = 0;
          }

          if (x->size[0] > input_sizes_idx_1) {
            input_sizes_idx_1 = x->size[0];
          }
        }

        if ((loop_ub != input_sizes_idx_1) && ((loop_ub != 0) &&
             (shock_series->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
             (c_input_sizes_idx_1 - b_input_sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          e_input_sizes_idx_1 = (signed char)shock_series->size[1];
        } else {
          e_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((x->size[0] != 0) && (c_input_sizes_idx_1 -
              b_input_sizes_idx_1 != 0))) {
          sizes_idx_1 = c_input_sizes_idx_1 - b_input_sizes_idx_1;
        } else {
          sizes_idx_1 = 0;
        }

        b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
        c_shock_series->size[0] = loop_ub;
        c_shock_series->size[1] = k;
        emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
        b_irf_store_data = c_shock_series->data;
        for (b_i = 0; b_i < k; b_i++) {
          for (i1 = 0; i1 < loop_ub; i1++) {
            b_irf_store_data[i1 + c_shock_series->size[0] * b_i] =
              shock_series_data[(d_input_sizes_idx_1 + i1) + shock_series->size
              [0] * b_i];
          }
        }

        d_input_sizes_idx_1 = x->size[0];
        b_loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        loop_ub = c_input_sizes_idx_1 - b_input_sizes_idx_1;
        b_x->size[1] = loop_ub;
        emxEnsureCapacity_real_T(b_x, b_loop_ub);
        x_data = b_x->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
            x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + x->size[0] *
              (b_input_sizes_idx_1 + b_i)];
          }
        }

        b_loop_ub = instrumented_variables->size[0] *
          instrumented_variables->size[1];
        instrumented_variables->size[0] = input_sizes_idx_1;
        instrumented_variables->size[1] = e_input_sizes_idx_1 + sizes_idx_1;
        emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
        y_data = instrumented_variables->data;
        b_loop_ub = e_input_sizes_idx_1;
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            y_data[i1 + instrumented_variables->size[0] * b_i] =
              b_irf_store_data[i1 + input_sizes_idx_1 * b_i];
          }
        }

        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            y_data[i1 + instrumented_variables->size[0] * (b_i +
              e_input_sizes_idx_1)] = x_data[i1 + input_sizes_idx_1 * b_i];
          }
        }

        sum(dummies1);
        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            a = (p + 1.0) + j;
            c_b = d + j;
            if (a > c_b) {
              loop_ub = 0;
              b_loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &m_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                     &hb_emlrtBCI);
              }

              loop_ub = (int)a - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &n_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &ib_emlrtBCI);
              }

              b_loop_ub = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              sizes_idx_1 = x->size[0];
            } else {
              d_input_sizes_idx_1 = b_loop_ub - loop_ub;
              if ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                sizes_idx_1 = d_input_sizes_idx_1;
              } else {
                sizes_idx_1 = x->size[0];
                if (d_input_sizes_idx_1 > x->size[0]) {
                  sizes_idx_1 = d_input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            d_input_sizes_idx_1 = b_loop_ub - loop_ub;
            if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1 !=
                  0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                 (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = d_input_sizes_idx_1;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
            b_irf_store_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                b_irf_store_data[i1 + c_shock_series->size[0] * b_i] =
                  shock_series_data[(loop_ub + i1) + shock_series->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_1;
            loop_ub = c_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 *
                  b_i];
              }
            }

            b_loop_ub = e_input_sizes_idx_1;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + c_input_sizes_idx_1)] =
                  b_irf_store_data[i1 + sizes_idx_1 * b_i];
              }
            }

            b_loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(x, b_loop_ub);
            grp_data = x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            /* leads of MP shocks */
          }
        }

        sum(dummies1);
        sum(dummies2);
        b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
        b_irf_store->size[0] = instrumented_variables->size[0];
        b_irf_store->size[1] = instrumented_variables->size[1];
        emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
        b_irf_store_data = b_irf_store->data;
        b_loop_ub = instrumented_variables->size[0] *
          instrumented_variables->size[1] - 1;
        for (b_i = 0; b_i <= b_loop_ub; b_i++) {
          b_irf_store_data[b_i] = y_data[b_i];
        }

        tslscf_fcn(y, x, instrumented_variables, i, h, b1, b_irf_store, l, k, b,
                   u, se, c_x);
        b_data = b->data;

        /* use fitted x for Newey West correction with IV estimates */
      } else {
        if (ps == 1.0) {
          double d1;
          signed char f_input_sizes_idx_1;
          bool b_b1;
          d1 = (double)T - h;
          if (p + 1.0 > d1) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &jb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &id_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
              rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                   &jd_emlrtBCI);
            }

            loop_ub = (int)d1;
          }

          a = ((double)T - p) - h;
          if (rtIsNaN(a)) {
            b_loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, b_loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (a < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            b_loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(a - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, b_loop_ub);
            grp_data = grp->data;
            b_loop_ub = (int)(a - 1.0);
            for (b_i = 0; b_i <= b_loop_ub; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(a >= 0.0)) {
            rtNonNegativeError(a, &w_emlrtDCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &x_emlrtDCI);
          }

          d_input_sizes_idx_1 = grp->size[1];
          b_loop_ub = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, b_loop_ub);
          y_data = u->data;
          for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
            y_data[b_i] = grp_data[b_i];
          }

          repmat(u, trend, instrumented_variables);
          y_data = instrumented_variables->data;
          d_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
          b_b = ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            loop_ub = d_input_sizes_idx_1;
          } else if ((int)a != 0) {
            loop_ub = (int)a;
          } else if ((instrumented_variables->size[0] != 0) &&
                     (instrumented_variables->size[1] != 0)) {
            loop_ub = instrumented_variables->size[0];
          } else {
            if (d_input_sizes_idx_1 >= 0) {
              loop_ub = d_input_sizes_idx_1;
            } else {
              loop_ub = 0;
            }

            if ((int)a > loop_ub) {
              loop_ub = (int)a;
            }

            if (instrumented_variables->size[0] > loop_ub) {
              loop_ub = instrumented_variables->size[0];
            }
          }

          if ((d_input_sizes_idx_1 != loop_ub) && ((d_input_sizes_idx_1 != 0) &&
               (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)a != loop_ub) && ((int)a != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((instrumented_variables->size[0] != loop_ub) &&
              ((instrumented_variables->size[0] != 0) &&
               (instrumented_variables->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (loop_ub == 0);
          if (empty_non_axis_sizes || b_b) {
            e_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)a != 0)) {
            f_input_sizes_idx_1 = 1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((instrumented_variables->size[0] != 0) &&
               (instrumented_variables->size[1] != 0))) {
            sizes_idx_1 = instrumented_variables->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = d_input_sizes_idx_1;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
          b_irf_store_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
              b_irf_store_data[i1 + c_shock_series->size[0] * b_i] =
                shock_series_data[(b_input_sizes_idx_1 + i1) +
                shock_series->size[0] * b_i];
            }
          }

          b_loop_ub = x->size[0] * x->size[1];
          x->size[0] = loop_ub;
          x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, b_loop_ub);
          grp_data = x->data;
          b_loop_ub = e_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + x->size[0] * b_i] = b_irf_store_data[i1 + loop_ub *
                b_i];
            }
          }

          b_loop_ub = f_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + x->size[0] * e_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + x->size[0] * ((b_i + e_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = y_data[i1 + loop_ub * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d1) {
              input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &ib_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &gd_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d1, 1, block_exogenous_controls->size
                                     [0], &hd_emlrtBCI);
              }

              b_loop_ub = (int)d1;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              sizes_idx_1 = x->size[0];
            } else {
              d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                   [1] != 0)) {
                sizes_idx_1 = d_input_sizes_idx_1;
              } else {
                sizes_idx_1 = x->size[0];
                if (d_input_sizes_idx_1 > x->size[0]) {
                  sizes_idx_1 = d_input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            loop_ub = b_loop_ub - input_sizes_idx_1;
            if ((loop_ub != sizes_idx_1) && ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            b_loop_ub = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = loop_ub;
            d_input_sizes_idx_1 = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, b_loop_ub);
            y_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                y_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_1;
            loop_ub = b_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 *
                  b_i];
              }
            }

            b_loop_ub = e_input_sizes_idx_1;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                  y_data[i1 + sizes_idx_1 * b_i];
              }
            }

            b_loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(x, b_loop_ub);
            grp_data = x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            /*  contemporaneous values of Block Exogenous controls in levels */
          }

          for (j = 1.0; j <= p_max; j++) {
            if (ld == 1.0) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                loop_ub = 0;
                b_loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &fb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &cd_emlrtBCI);
                }

                loop_ub = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &dd_emlrtBCI);
                }

                b_loop_ub = (int)c_b;
              }

              a = p - j;
              c_b = (d1 - 1.0) - j;
              if (a > c_b) {
                b_input_sizes_idx_1 = 0;
                d_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &eb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &ad_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &bd_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)c_b;
              }

              if (i > N) {
                rtDynamicBoundsError(i, 1, N, &lc_emlrtBCI);
              }

              c_input_sizes_idx_1 = b_loop_ub - loop_ub;
              input_sizes_idx_1 = d_input_sizes_idx_1 - b_input_sizes_idx_1;
              if ((c_input_sizes_idx_1 != input_sizes_idx_1) &&
                  ((c_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1,
                  input_sizes_idx_1, &k_emlrtECI);
              }

              if (c_input_sizes_idx_1 == input_sizes_idx_1) {
                b_loop_ub = b->size[0];
                b->size[0] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b, b_loop_ub);
                b_data = b->data;
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  b_data[b_i] = endogenous_variables_data[(loop_ub + b_i) +
                    endogenous_variables->size[0] * (i - 1)] -
                    endogenous_variables_data[(b_input_sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * (i - 1)];
                }
              } else {
                binary_expand_op_9(b, endogenous_variables, loop_ub, b_loop_ub,
                                   i, b_input_sizes_idx_1, d_input_sizes_idx_1);
                b_data = b->data;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                loop_ub = x->size[0];
              } else if (b->size[0] != 0) {
                loop_ub = b->size[0];
              } else {
                loop_ub = x->size[0];
              }

              if ((x->size[0] != loop_ub) && ((x->size[0] != 0) && (x->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b->size[0] != loop_ub) && (b->size[0] != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (loop_ub == 0);
              if (empty_non_axis_sizes || b_b) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b->size[0] != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = loop_ub;
              input_sizes_idx_1 = d_input_sizes_idx_1 + sizes_idx_1;
              b_x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < loop_ub; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + loop_ub * b_i];
                }
              }

              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < loop_ub; i1++) {
                  x_data[i1 + b_x->size[0] * d_input_sizes_idx_1] = b_data[i1];
                }
              }

              b_loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, b_loop_ub);
              grp_data = x->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                grp_data[b_i] = x_data[b_i];
              }

              /*  for first difference of response variables */
            }

            if (i == 1) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                c_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &bb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &qc_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &rc_emlrtBCI);
                }

                b_loop_ub = (int)c_b;
              }

              if (N < 2) {
                input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                input_sizes_idx_1 = 1;
                loop_ub = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                b_input_sizes_idx_1 = x_other_lags->size[0];
              } else {
                d_input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != 0) && (loop_ub - input_sizes_idx_1
                     != 0)) {
                  b_input_sizes_idx_1 = d_input_sizes_idx_1;
                } else {
                  b_input_sizes_idx_1 = x_other_lags->size[0];
                  if (d_input_sizes_idx_1 > x_other_lags->size[0]) {
                    b_input_sizes_idx_1 = d_input_sizes_idx_1;
                  }
                }
              }

              if ((x_other_lags->size[0] != b_input_sizes_idx_1) &&
                  ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              d_input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != b_input_sizes_idx_1) &&
                  ((d_input_sizes_idx_1 != 0) && (loop_ub - input_sizes_idx_1 !=
                    0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                sizes_idx_1 = x_other_lags->size[1];
              } else {
                sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                   (loop_ub - input_sizes_idx_1 != 0))) {
                e_input_sizes_idx_1 = (signed char)(loop_ub - input_sizes_idx_1);
              } else {
                e_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = d_input_sizes_idx_1;
              loop_ub -= input_sizes_idx_1;
              b_endogenous_variables->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_endogenous_variables, b_loop_ub);
              y_data = b_endogenous_variables->data;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  y_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (input_sizes_idx_1 + b_i)];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = b_input_sizes_idx_1;
              loop_ub = sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = x_other_lags_data[i1 +
                    b_input_sizes_idx_1 * b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + sizes_idx_1)] = y_data[i1 +
                    b_input_sizes_idx_1 * b_i];
                }
              }

              b_loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = b_x->size[0];
              x_other_lags->size[1] = loop_ub;
              emxEnsureCapacity_real_T(x_other_lags, b_loop_ub);
              x_other_lags_data = x_other_lags->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                x_other_lags_data[b_i] = x_data[b_i];
              }

              /*  for OCR, includes levels of all variables except OCR */
            } else {
              int e_loop_ub;
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                b_input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &db_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &xc_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &yc_emlrtBCI);
                }

                b_loop_ub = (int)c_b;
              }

              if (N < 1) {
                rtDynamicBoundsError(1, 1, N, &sc_emlrtBCI);
              }

              if (i - 1 > N) {
                rtDynamicBoundsError(i - 1, 1, N, &tc_emlrtBCI);
              }

              if (a > c_b) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &cb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &vc_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &wc_emlrtBCI);
                }

                input_sizes_idx_1 = (int)c_b;
              }

              if (i + 1 > N) {
                sizes_idx_0 = 0;
                d_input_sizes_idx_1 = 0;
              } else {
                if (i + 1 > N) {
                  rtDynamicBoundsError(i + 1, 1, N, &uc_emlrtBCI);
                }

                sizes_idx_0 = i;
                d_input_sizes_idx_1 = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                e_loop_ub = x_other_lags->size[0];
              } else {
                e_loop_ub = b_loop_ub - b_input_sizes_idx_1;
                if (e_loop_ub == 0) {
                  loop_ub = input_sizes_idx_1 - c_input_sizes_idx_1;
                  if ((loop_ub != 0) && (d_input_sizes_idx_1 - sizes_idx_0 != 0))
                  {
                    e_loop_ub = loop_ub;
                  } else {
                    e_loop_ub = x_other_lags->size[0];
                    if (x_other_lags->size[0] < 0) {
                      e_loop_ub = b_loop_ub - b_input_sizes_idx_1;
                    }

                    if (loop_ub > e_loop_ub) {
                      e_loop_ub = loop_ub;
                    }
                  }
                }
              }

              if ((x_other_lags->size[0] != e_loop_ub) && ((x_other_lags->size[0]
                    != 0) && (x_other_lags->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              loop_ub = b_loop_ub - b_input_sizes_idx_1;
              if ((loop_ub != e_loop_ub) && (loop_ub != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              sizes_idx_1 = input_sizes_idx_1 - c_input_sizes_idx_1;
              if ((sizes_idx_1 != e_loop_ub) && ((sizes_idx_1 != 0) &&
                   (d_input_sizes_idx_1 - sizes_idx_0 != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_loop_ub == 0);
              if (empty_non_axis_sizes || b_b) {
                input_sizes_idx_1 = x_other_lags->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (loop_ub != 0)) {
                e_input_sizes_idx_1 = (signed char)(i - 1);
              } else {
                e_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((sizes_idx_1 != 0) &&
                   (d_input_sizes_idx_1 - sizes_idx_0 != 0))) {
                f_input_sizes_idx_1 = (signed char)(d_input_sizes_idx_1 -
                  sizes_idx_0);
              } else {
                f_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = loop_ub;
              b_endogenous_variables->size[1] = i - 1;
              emxEnsureCapacity_real_T(b_endogenous_variables, b_loop_ub);
              y_data = b_endogenous_variables->data;
              for (b_i = 0; b_i <= i - 2; b_i++) {
                for (i1 = 0; i1 < loop_ub; i1++) {
                  y_data[i1 + b_endogenous_variables->size[0] * b_i] =
                    endogenous_variables_data[(b_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * b_i];
                }
              }

              b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
              b_irf_store->size[0] = sizes_idx_1;
              loop_ub = d_input_sizes_idx_1 - sizes_idx_0;
              b_irf_store->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
              b_irf_store_data = b_irf_store->data;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                    endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                    endogenous_variables->size[0] * (sizes_idx_0 + b_i)];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = e_loop_ub;
              loop_ub = (input_sizes_idx_1 + e_input_sizes_idx_1) +
                f_input_sizes_idx_1;
              b_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = x_other_lags_data[i1 +
                    e_loop_ub * b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                    y_data[i1 + e_loop_ub * b_i];
                }
              }

              b_loop_ub = f_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  x_data[i1 + b_x->size[0] * ((b_i + input_sizes_idx_1) +
                    e_input_sizes_idx_1)] = b_irf_store_data[i1 + e_loop_ub *
                    b_i];
                }
              }

              b_loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = b_x->size[0];
              x_other_lags->size[1] = loop_ub;
              emxEnsureCapacity_real_T(x_other_lags, b_loop_ub);
              x_other_lags_data = x_other_lags->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                x_other_lags_data[b_i] = x_data[b_i];
              }

              /*  includes levels of all variables except the response variable (other than OCR) */
            }

            if (b_b1) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &ab_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &oc_emlrtBCI);
                }

                input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &pc_emlrtBCI);
                }

                b_loop_ub = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                sizes_idx_0 = x->size[0];
              } else {
                d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != 0) &&
                    (block_exogenous_controls->size[1] != 0)) {
                  sizes_idx_0 = d_input_sizes_idx_1;
                } else {
                  sizes_idx_0 = x->size[0];
                  if (d_input_sizes_idx_1 > x->size[0]) {
                    sizes_idx_0 = d_input_sizes_idx_1;
                  }
                }
              }

              if ((x->size[0] != sizes_idx_0) && ((x->size[0] != 0) && (x->size
                    [1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              loop_ub = b_loop_ub - input_sizes_idx_1;
              if ((loop_ub != sizes_idx_0) && ((loop_ub != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (sizes_idx_0 == 0);
              if (empty_non_axis_sizes || b_b) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((loop_ub != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
              b_irf_store->size[0] = loop_ub;
              d_input_sizes_idx_1 = block_exogenous_controls->size[1];
              b_irf_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
              b_irf_store_data = b_irf_store->data;
              for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < loop_ub; i1++) {
                  b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                    block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = sizes_idx_0;
              loop_ub = b_input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < sizes_idx_0; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_0 *
                    b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_0; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                    b_irf_store_data[i1 + sizes_idx_0 * b_i];
                }
              }

              b_loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(x, b_loop_ub);
              grp_data = x->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                grp_data[b_i] = x_data[b_i];
              }

              /* lags of Block Exogenous controls */
            }

            if (leads == 1.0) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                loop_ub = 0;
                b_loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &y_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                  rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                       &mc_emlrtBCI);
                }

                loop_ub = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                  rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                       &nc_emlrtBCI);
                }

                b_loop_ub = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                sizes_idx_1 = x->size[0];
              } else {
                d_input_sizes_idx_1 = b_loop_ub - loop_ub;
                if ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))
                {
                  sizes_idx_1 = d_input_sizes_idx_1;
                } else {
                  sizes_idx_1 = x->size[0];
                  if (d_input_sizes_idx_1 > x->size[0]) {
                    sizes_idx_1 = d_input_sizes_idx_1;
                  }
                }
              }

              if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size
                    [1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              d_input_sizes_idx_1 = b_loop_ub - loop_ub;
              if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1
                    != 0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                   (shock_series->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
              b_irf_store->size[0] = d_input_sizes_idx_1;
              b_irf_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
              b_irf_store_data = b_irf_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                    shock_series_data[(loop_ub + i1) + shock_series->size[0] *
                    b_i];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = sizes_idx_1;
              loop_ub = input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 *
                    b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                    b_irf_store_data[i1 + sizes_idx_1 * b_i];
                }
              }

              b_loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(x, b_loop_ub);
              grp_data = x->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                grp_data[b_i] = x_data[b_i];
              }
            }
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            loop_ub = x->size[0];
          } else if ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0))
          {
            loop_ub = x_other_lags->size[0];
          } else {
            loop_ub = x->size[0];
            if (x_other_lags->size[0] > x->size[0]) {
              loop_ub = x_other_lags->size[0];
            }
          }

          if ((x->size[0] != loop_ub) && ((x->size[0] != 0) && (x->size[1] != 0)))
          {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((x_other_lags->size[0] != loop_ub) && ((x_other_lags->size[0] != 0)
               && (x_other_lags->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (loop_ub == 0);
          if (empty_non_axis_sizes || b_b) {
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

          b_loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = loop_ub;
          d_input_sizes_idx_1 = input_sizes_idx_1 + b_input_sizes_idx_1;
          b_x->size[1] = d_input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, b_loop_ub);
          x_data = b_x->data;
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + loop_ub * b_i];
            }
          }

          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                x_other_lags_data[i1 + loop_ub * b_i];
            }
          }

          b_loop_ub = c_x->size[0] * c_x->size[1];
          c_x->size[0] = b_x->size[0];
          c_x->size[1] = d_input_sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, b_loop_ub);
          grp_data = c_x->data;
          b_loop_ub = b_x->size[0] * b_x->size[1];
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            grp_data[b_i] = x_data[b_i];
          }

          x_other_lags->size[0] = 0;
          x_other_lags->size[1] = 0;
        } else {
          double d;
          int d_loop_ub;
          int e_loop_ub;
          int i2;
          signed char f_input_sizes_idx_1;
          bool b_b1;
          d = (double)T - h;
          if (p + 1.0 > d) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &wb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &me_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > shock_series->size[0])) {
              rtDynamicBoundsError((int)d, 1, shock_series->size[0],
                                   &ne_emlrtBCI);
            }

            loop_ub = (int)d;
          }

          a = ((double)T - p) - h;
          if (rtIsNaN(a)) {
            b_loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, b_loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (a < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            b_loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(a - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, b_loop_ub);
            grp_data = grp->data;
            b_loop_ub = (int)(a - 1.0);
            for (b_i = 0; b_i <= b_loop_ub; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(a >= 0.0)) {
            rtNonNegativeError(a, &kb_emlrtDCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &lb_emlrtDCI);
          }

          d_input_sizes_idx_1 = grp->size[1];
          b_loop_ub = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, b_loop_ub);
          y_data = u->data;
          for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
            y_data[b_i] = grp_data[b_i];
          }

          repmat(u, trend, instrumented_variables);
          y_data = instrumented_variables->data;
          d_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
          b_b = ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            loop_ub = d_input_sizes_idx_1;
          } else if ((int)a != 0) {
            loop_ub = (int)a;
          } else if ((instrumented_variables->size[0] != 0) &&
                     (instrumented_variables->size[1] != 0)) {
            loop_ub = instrumented_variables->size[0];
          } else {
            if (d_input_sizes_idx_1 >= 0) {
              loop_ub = d_input_sizes_idx_1;
            } else {
              loop_ub = 0;
            }

            if ((int)a > loop_ub) {
              loop_ub = (int)a;
            }

            if (instrumented_variables->size[0] > loop_ub) {
              loop_ub = instrumented_variables->size[0];
            }
          }

          if ((d_input_sizes_idx_1 != loop_ub) && ((d_input_sizes_idx_1 != 0) &&
               (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)a != loop_ub) && ((int)a != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((instrumented_variables->size[0] != loop_ub) &&
              ((instrumented_variables->size[0] != 0) &&
               (instrumented_variables->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (loop_ub == 0);
          if (empty_non_axis_sizes || b_b) {
            e_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)a != 0)) {
            f_input_sizes_idx_1 = 1;
          } else {
            f_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((instrumented_variables->size[0] != 0) &&
               (instrumented_variables->size[1] != 0))) {
            sizes_idx_1 = instrumented_variables->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = d_input_sizes_idx_1;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
          b_irf_store_data = c_shock_series->data;
          for (b_i = 0; b_i < k; b_i++) {
            for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
              b_irf_store_data[i1 + c_shock_series->size[0] * b_i] =
                shock_series_data[(b_input_sizes_idx_1 + i1) +
                shock_series->size[0] * b_i];
            }
          }

          b_loop_ub = c_x->size[0] * c_x->size[1];
          c_x->size[0] = loop_ub;
          c_x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) +
            sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, b_loop_ub);
          grp_data = c_x->data;
          b_loop_ub = e_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + c_x->size[0] * b_i] = b_irf_store_data[i1 + loop_ub *
                b_i];
            }
          }

          b_loop_ub = f_input_sizes_idx_1;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + c_x->size[0] * e_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              grp_data[i1 + c_x->size[0] * ((b_i + e_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = y_data[i1 + loop_ub * b_i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d) {
              input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &vb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &ke_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &le_emlrtBCI);
              }

              b_loop_ub = (int)d;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              sizes_idx_0 = c_x->size[0];
            } else {
              d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                   [1] != 0)) {
                sizes_idx_0 = d_input_sizes_idx_1;
              } else {
                sizes_idx_0 = c_x->size[0];
                if (d_input_sizes_idx_1 > c_x->size[0]) {
                  sizes_idx_0 = d_input_sizes_idx_1;
                }
              }
            }

            if ((c_x->size[0] != sizes_idx_0) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            loop_ub = b_loop_ub - input_sizes_idx_1;
            if ((loop_ub != sizes_idx_0) && ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_0 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = c_x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((loop_ub != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            b_loop_ub = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = loop_ub;
            d_loop_ub = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, b_loop_ub);
            y_data = b_block_exogenous_controls->data;
            for (b_i = 0; b_i < d_loop_ub; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                y_data[i1 + b_block_exogenous_controls->size[0] * b_i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                  block_exogenous_controls->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_0;
            i2 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = i2;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < sizes_idx_0; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_0 *
                  b_i];
              }
            }

            b_loop_ub = e_input_sizes_idx_1;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < sizes_idx_0; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                  y_data[i1 + sizes_idx_0 * b_i];
              }
            }

            e_loop_ub = b_x->size[0];
            b_loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = i2;
            emxEnsureCapacity_real_T(c_x, b_loop_ub);
            grp_data = c_x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            if (ld == 1.0) {
              if (p + 1.0 > d) {
                input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &ub_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &ie_emlrtBCI);
                }

                input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d, 1, block_exogenous_controls->
                                       size[0], &je_emlrtBCI);
                }

                loop_ub = (int)d;
              }

              if (p > d - 1.0) {
                b_input_sizes_idx_1 = 0;
                d_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &tb_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1, block_exogenous_controls->
                                       size[0], &ge_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)p - 1;
                if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(d - 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &he_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)(d - 1.0);
              }

              sizes_idx_1 = loop_ub - input_sizes_idx_1;
              c_input_sizes_idx_1 = d_input_sizes_idx_1 - b_input_sizes_idx_1;
              if ((sizes_idx_1 != c_input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                   (c_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
                  &l_emlrtECI);
              }

              a = (double)(c_x->size[1] - block_exogenous_controls->size[1]) +
                1.0;
              if (a > c_x->size[1]) {
                sizes_idx_0 = 0;
                i2 = 0;
              } else {
                b_loop_ub = (int)a;
                if ((a < 1.0) || (b_loop_ub > i2)) {
                  rtDynamicBoundsError(b_loop_ub, 1, i2, &ee_emlrtBCI);
                }

                sizes_idx_0 = b_loop_ub - 1;
                if (i2 < 1) {
                  rtDynamicBoundsError(i2, 1, i2, &fe_emlrtBCI);
                }
              }

              if (sizes_idx_1 == c_input_sizes_idx_1) {
                b_loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = sizes_idx_1;
                r1->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, b_loop_ub);
                y_data = r1->data;
                for (b_i = 0; b_i < d_loop_ub; b_i++) {
                  for (i1 = 0; i1 < sizes_idx_1; i1++) {
                    y_data[i1 + r1->size[0] * b_i] =
                      block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i] -
                      block_exogenous_controls_data[(b_input_sizes_idx_1 + i1) +
                      block_exogenous_controls->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_10(r1, block_exogenous_controls,
                                    input_sizes_idx_1, loop_ub,
                                    b_input_sizes_idx_1, d_input_sizes_idx_1);
                y_data = r1->data;
              }

              result[0] = b_x->size[0];
              b_loop_ub = i2 - sizes_idx_0;
              result[1] = b_loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &r1->size[0], 2, &m_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  grp_data[i1 + c_x->size[0] * (sizes_idx_0 + b_i)] = y_data[i1
                    + result[0] * b_i];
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
              c_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &sb_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                     &ce_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                     &de_emlrtBCI);
              }

              b_loop_ub = (int)d2;
            }

            if (N < 1) {
              rtDynamicBoundsError(1, 1, N, &kd_emlrtBCI);
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              b_input_sizes_idx_1 = c_x->size[0];
            } else {
              b_input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
              if (b_input_sizes_idx_1 == 0) {
                b_input_sizes_idx_1 = c_x->size[0];
                if (c_x->size[0] < 0) {
                  b_input_sizes_idx_1 = 0;
                }
              }
            }

            if ((c_x->size[0] != b_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            loop_ub = b_loop_ub - c_input_sizes_idx_1;
            if ((loop_ub != b_input_sizes_idx_1) && (loop_ub != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = c_x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || (loop_ub != 0)) {
              sizes_idx_1 = N;
            } else {
              sizes_idx_1 = 0;
            }

            b_loop_ub = b_endogenous_variables->size[0] *
              b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = loop_ub;
            b_endogenous_variables->size[1] = N;
            emxEnsureCapacity_real_T(b_endogenous_variables, b_loop_ub);
            y_data = b_endogenous_variables->data;
            for (b_i = 0; b_i < N; b_i++) {
              for (i1 = 0; i1 < loop_ub; i1++) {
                y_data[i1 + b_endogenous_variables->size[0] * b_i] =
                  endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                  endogenous_variables->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = b_input_sizes_idx_1;
            i2 = input_sizes_idx_1 + sizes_idx_1;
            b_x->size[1] = i2;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 +
                  b_input_sizes_idx_1 * b_i];
              }
            }

            for (b_i = 0; b_i < sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                  y_data[i1 + b_input_sizes_idx_1 * b_i];
              }
            }

            e_loop_ub = b_x->size[0];
            b_loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = i2;
            emxEnsureCapacity_real_T(c_x, b_loop_ub);
            grp_data = c_x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            /* lags of OCR, output, and inflation */
            if (ld == 1.0) {
              if (d1 > d2) {
                c_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &rb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                       &ae_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                       &be_emlrtBCI);
                }

                loop_ub = (int)d2;
              }

              a = p - j;
              c_b = (d - 1.0) - j;
              if (a > c_b) {
                b_input_sizes_idx_1 = 0;
                d_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &qb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &xd_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &yd_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)c_b;
              }

              sizes_idx_0 = loop_ub - c_input_sizes_idx_1;
              input_sizes_idx_1 = d_input_sizes_idx_1 - b_input_sizes_idx_1;
              if ((sizes_idx_0 != input_sizes_idx_1) && ((sizes_idx_0 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_0, input_sizes_idx_1,
                  &n_emlrtECI);
              }

              b_loop_ub = (c_x->size[1] - N) + 1;
              if (b_loop_ub > c_x->size[1]) {
                sizes_idx_1 = 0;
                i2 = 0;
              } else {
                if ((b_loop_ub < 1) || (b_loop_ub > i2)) {
                  rtDynamicBoundsError(b_loop_ub, 1, i2, &vd_emlrtBCI);
                }

                sizes_idx_1 = b_loop_ub - 1;
                if (i2 < 1) {
                  rtDynamicBoundsError(i2, 1, i2, &wd_emlrtBCI);
                }
              }

              if (sizes_idx_0 == input_sizes_idx_1) {
                b_loop_ub = instrumented_variables->size[0] *
                  instrumented_variables->size[1];
                instrumented_variables->size[0] = sizes_idx_0;
                instrumented_variables->size[1] = N;
                emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
                y_data = instrumented_variables->data;
                for (b_i = 0; b_i < N; b_i++) {
                  for (i1 = 0; i1 < sizes_idx_0; i1++) {
                    y_data[i1 + instrumented_variables->size[0] * b_i] =
                      endogenous_variables_data[(c_input_sizes_idx_1 + i1) +
                      endogenous_variables->size[0] * b_i] -
                      endogenous_variables_data[(b_input_sizes_idx_1 + i1) +
                      endogenous_variables->size[0] * b_i];
                  }
                }
              } else {
                binary_expand_op_38(instrumented_variables, endogenous_variables,
                                    c_input_sizes_idx_1, loop_ub, N,
                                    b_input_sizes_idx_1, d_input_sizes_idx_1);
                y_data = instrumented_variables->data;
              }

              result[0] = b_x->size[0];
              b_loop_ub = i2 - sizes_idx_1;
              result[1] = b_loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &instrumented_variables->size
                                   [0], 2, &o_emlrtECI);
              result[0] = b_x->size[0];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < e_loop_ub; i1++) {
                  grp_data[i1 + c_x->size[0] * (sizes_idx_1 + b_i)] = y_data[i1
                    + result[0] * b_i];
                }
              }
            }

            if (b_b1) {
              if (d1 > d2) {
                input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &pb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1,
                                       block_exogenous_controls->size[0],
                                       &td_emlrtBCI);
                }

                input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1,
                                       block_exogenous_controls->size[0],
                                       &ud_emlrtBCI);
                }

                b_loop_ub = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                sizes_idx_0 = b_x->size[0];
              } else {
                d_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != 0) &&
                    (block_exogenous_controls->size[1] != 0)) {
                  sizes_idx_0 = d_input_sizes_idx_1;
                } else {
                  sizes_idx_0 = b_x->size[0];
                  if (d_input_sizes_idx_1 > b_x->size[0]) {
                    sizes_idx_0 = d_input_sizes_idx_1;
                  }
                }
              }

              if ((c_x->size[0] != sizes_idx_0) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              loop_ub = b_loop_ub - input_sizes_idx_1;
              if ((loop_ub != sizes_idx_0) && ((loop_ub != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (sizes_idx_0 == 0);
              if (empty_non_axis_sizes || b_b) {
                b_input_sizes_idx_1 = c_x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((loop_ub != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
              b_irf_store->size[0] = loop_ub;
              d_loop_ub = block_exogenous_controls->size[1];
              b_irf_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
              b_irf_store_data = b_irf_store->data;
              for (b_i = 0; b_i < d_loop_ub; b_i++) {
                for (i1 = 0; i1 < loop_ub; i1++) {
                  b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                    block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                    block_exogenous_controls->size[0] * b_i];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = sizes_idx_0;
              i2 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = i2;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < sizes_idx_0; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_0 *
                    b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_0; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + b_input_sizes_idx_1)] =
                    b_irf_store_data[i1 + sizes_idx_0 * b_i];
                }
              }

              e_loop_ub = b_x->size[0];
              b_loop_ub = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = i2;
              emxEnsureCapacity_real_T(c_x, b_loop_ub);
              grp_data = c_x->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                grp_data[b_i] = x_data[b_i];
              }

              if (ld == 1.0) {
                if (d1 > d2) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (d1 != (int)floor(d1)) {
                    rtIntegerError(d1, &ob_emlrtDCI);
                  }

                  if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d1, 1,
                                         block_exogenous_controls->size[0],
                                         &rd_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)d1 - 1;
                  if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d2, 1,
                                         block_exogenous_controls->size[0],
                                         &sd_emlrtBCI);
                  }

                  loop_ub = (int)d2;
                }

                a = p - j;
                c_b = (d - 1.0) - j;
                if (a > c_b) {
                  b_input_sizes_idx_1 = 0;
                  d_input_sizes_idx_1 = 0;
                } else {
                  if (a != (int)floor(a)) {
                    rtIntegerError(a, &nb_emlrtDCI);
                  }

                  if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                  {
                    rtDynamicBoundsError((int)a, 1,
                                         block_exogenous_controls->size[0],
                                         &pd_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)a - 1;
                  if (((int)c_b < 1) || ((int)c_b >
                                         block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)c_b, 1,
                                         block_exogenous_controls->size[0],
                                         &qd_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)c_b;
                }

                sizes_idx_1 = loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = d_input_sizes_idx_1 - b_input_sizes_idx_1;
                if ((sizes_idx_1 != c_input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                     (c_input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
                    &p_emlrtECI);
                }

                a = (double)(c_x->size[1] - block_exogenous_controls->size[1]) +
                  1.0;
                if (a > c_x->size[1]) {
                  sizes_idx_0 = 0;
                  i2 = 0;
                } else {
                  b_loop_ub = (int)a;
                  if ((a < 1.0) || (b_loop_ub > i2)) {
                    rtDynamicBoundsError(b_loop_ub, 1, i2, &nd_emlrtBCI);
                  }

                  sizes_idx_0 = b_loop_ub - 1;
                  if (i2 < 1) {
                    rtDynamicBoundsError(i2, 1, i2, &od_emlrtBCI);
                  }
                }

                if (sizes_idx_1 == c_input_sizes_idx_1) {
                  b_loop_ub = instrumented_variables->size[0] *
                    instrumented_variables->size[1];
                  instrumented_variables->size[0] = sizes_idx_1;
                  instrumented_variables->size[1] =
                    block_exogenous_controls->size[1];
                  emxEnsureCapacity_real_T(instrumented_variables, b_loop_ub);
                  y_data = instrumented_variables->data;
                  for (b_i = 0; b_i < d_loop_ub; b_i++) {
                    for (i1 = 0; i1 < sizes_idx_1; i1++) {
                      y_data[i1 + instrumented_variables->size[0] * b_i] =
                        block_exogenous_controls_data[(input_sizes_idx_1 + i1) +
                        block_exogenous_controls->size[0] * b_i] -
                        block_exogenous_controls_data[(b_input_sizes_idx_1 + i1)
                        + block_exogenous_controls->size[0] * b_i];
                    }
                  }
                } else {
                  binary_expand_op_10(instrumented_variables,
                                      block_exogenous_controls,
                                      input_sizes_idx_1, loop_ub,
                                      b_input_sizes_idx_1, d_input_sizes_idx_1);
                  y_data = instrumented_variables->data;
                }

                result[0] = b_x->size[0];
                b_loop_ub = i2 - sizes_idx_0;
                result[1] = b_loop_ub;
                rtSubAssignSizeCheck(&result[0], 2,
                                     &instrumented_variables->size[0], 2,
                                     &q_emlrtECI);
                result[0] = b_x->size[0];
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  for (i1 = 0; i1 < e_loop_ub; i1++) {
                    grp_data[i1 + c_x->size[0] * (sizes_idx_0 + b_i)] =
                      y_data[i1 + result[0] * b_i];
                  }
                }
              }
            }

            if (leads == 1.0) {
              if (d1 > d2) {
                loop_ub = 0;
                b_loop_ub = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &mb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                       &ld_emlrtBCI);
                }

                loop_ub = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d2, 1, shock_series->size[0],
                                       &md_emlrtBCI);
                }

                b_loop_ub = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                sizes_idx_1 = c_x->size[0];
              } else {
                d_input_sizes_idx_1 = b_loop_ub - loop_ub;
                if ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))
                {
                  sizes_idx_1 = d_input_sizes_idx_1;
                } else {
                  sizes_idx_1 = c_x->size[0];
                  if (d_input_sizes_idx_1 > c_x->size[0]) {
                    sizes_idx_1 = d_input_sizes_idx_1;
                  }
                }
              }

              if ((c_x->size[0] != sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              d_input_sizes_idx_1 = b_loop_ub - loop_ub;
              if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1
                    != 0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                input_sizes_idx_1 = c_x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                   (shock_series->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
              b_irf_store->size[0] = d_input_sizes_idx_1;
              b_irf_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
              b_irf_store_data = b_irf_store->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                  b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
                    shock_series_data[(loop_ub + i1) + shock_series->size[0] *
                    b_i];
                }
              }

              b_loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = sizes_idx_1;
              loop_ub = input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(b_x, b_loop_ub);
              x_data = b_x->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 *
                    b_i];
                }
              }

              b_loop_ub = e_input_sizes_idx_1;
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                for (i1 = 0; i1 < sizes_idx_1; i1++) {
                  x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                    b_irf_store_data[i1 + sizes_idx_1 * b_i];
                }
              }

              b_loop_ub = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = loop_ub;
              emxEnsureCapacity_real_T(c_x, b_loop_ub);
              grp_data = c_x->data;
              b_loop_ub = b_x->size[0] * b_x->size[1];
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                grp_data[b_i] = x_data[b_i];
              }
            }
          }
        }

        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            a = (p + 1.0) + j;
            c_b = ((double)T - h) + j;
            if (a > c_b) {
              loop_ub = 0;
              b_loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &gb_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                     &ed_emlrtBCI);
              }

              loop_ub = (int)a - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &hb_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &fd_emlrtBCI);
              }

              b_loop_ub = (int)c_b;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              sizes_idx_1 = c_x->size[0];
            } else {
              d_input_sizes_idx_1 = b_loop_ub - loop_ub;
              if ((d_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                sizes_idx_1 = d_input_sizes_idx_1;
              } else {
                sizes_idx_1 = c_x->size[0];
                if (d_input_sizes_idx_1 > c_x->size[0]) {
                  sizes_idx_1 = d_input_sizes_idx_1;
                }
              }
            }

            if ((c_x->size[0] != sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            d_input_sizes_idx_1 = b_loop_ub - loop_ub;
            if ((d_input_sizes_idx_1 != sizes_idx_1) && ((d_input_sizes_idx_1 !=
                  0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = c_x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                 (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = d_input_sizes_idx_1;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
            b_irf_store_data = c_shock_series->data;
            for (b_i = 0; b_i < k; b_i++) {
              for (i1 = 0; i1 < d_input_sizes_idx_1; i1++) {
                b_irf_store_data[i1 + c_shock_series->size[0] * b_i] =
                  shock_series_data[(loop_ub + i1) + shock_series->size[0] * b_i];
              }
            }

            b_loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = sizes_idx_1;
            loop_ub = input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(b_x, b_loop_ub);
            x_data = b_x->data;
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * b_i] = grp_data[i1 + sizes_idx_1 *
                  b_i];
              }
            }

            b_loop_ub = e_input_sizes_idx_1;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              for (i1 = 0; i1 < sizes_idx_1; i1++) {
                x_data[i1 + b_x->size[0] * (b_i + input_sizes_idx_1)] =
                  b_irf_store_data[i1 + sizes_idx_1 * b_i];
              }
            }

            b_loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = loop_ub;
            emxEnsureCapacity_real_T(c_x, b_loop_ub);
            grp_data = c_x->data;
            b_loop_ub = b_x->size[0] * b_x->size[1];
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              grp_data[b_i] = x_data[b_i];
            }

            /* leads of MP shocks */
          }
        }

        sum(dummies1);
        sum(dummies2);
        ols_fcn(y, c_x, b, u, se);
        b_data = b->data;
      }

      neweywest_fcn(c_x, b, u, h, se);
      y_data = se->data;
      if (iv == 1.0) {
        a = (double)b->size[0] - l;
        if (a < 1.0) {
          b_loop_ub = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &tb_emlrtBCI);
          }

          if ((int)a > b->size[0]) {
            rtDynamicBoundsError((int)a, 1, b->size[0], &ub_emlrtBCI);
          }

          b_loop_ub = (int)a;
        }

        result[1] = b_loop_ub;
        indexShapeCheck(b->size[0], result);
        d_input_sizes_idx_1 = b->size[0];
        b->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(b, d_input_sizes_idx_1);
        b_data = b->data;
        a = (double)se->size[0] - l;
        if (a < 1.0) {
          b_loop_ub = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &rb_emlrtBCI);
          }

          if ((int)a > se->size[0]) {
            rtDynamicBoundsError((int)a, 1, se->size[0], &sb_emlrtBCI);
          }

          b_loop_ub = (int)a;
        }

        result[1] = b_loop_ub;
        indexShapeCheck(se->size[0], result);
        d_input_sizes_idx_1 = se->size[0];
        se->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(se, d_input_sizes_idx_1);
        y_data = se->data;
      }

      sum(dummies2);
      sum(dummies1);
      if ((leads == 1.0) && (h > 0.0)) {
        a = (double)k * fmin(p_max, h);
        c_b = (double)b->size[0] - a;
        if (c_b < 1.0) {
          b_loop_ub = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &pb_emlrtBCI);
          }

          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &p_emlrtDCI);
          }

          if (((int)c_b < 1) || ((int)c_b > b->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, b->size[0], &qb_emlrtBCI);
          }

          b_loop_ub = (int)c_b;
        }

        result[1] = b_loop_ub;
        indexShapeCheck(b->size[0], result);
        d_input_sizes_idx_1 = b->size[0];
        b->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(b, d_input_sizes_idx_1);
        b_data = b->data;
        a = (double)se->size[0] - a;
        if (a < 1.0) {
          b_loop_ub = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &nb_emlrtBCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &o_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > se->size[0])) {
            rtDynamicBoundsError((int)a, 1, se->size[0], &ob_emlrtBCI);
          }

          b_loop_ub = (int)a;
        }

        result[1] = b_loop_ub;
        indexShapeCheck(se->size[0], result);
        d_input_sizes_idx_1 = se->size[0];
        se->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(se, d_input_sizes_idx_1);
        y_data = se->data;
      }

      if (l < 1.0) {
        b_loop_ub = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &lb_emlrtBCI);
        }

        if ((int)l > b->size[0]) {
          rtDynamicBoundsError((int)l, 1, b->size[0], &mb_emlrtBCI);
        }

        b_loop_ub = (int)l;
      }

      result[1] = b_loop_ub;
      indexShapeCheck(b->size[0], result);
      b_b = ((bh->size[0] != 0) && (bh->size[1] != 0));
      if (b_b) {
        d_input_sizes_idx_1 = bh->size[1];
      } else if (b_loop_ub != 0) {
        d_input_sizes_idx_1 = b_loop_ub;
      } else {
        d_input_sizes_idx_1 = bh->size[1];
      }

      if ((bh->size[1] != d_input_sizes_idx_1) && ((bh->size[0] != 0) &&
           (bh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b_loop_ub != d_input_sizes_idx_1) && (b_loop_ub != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_1 = bh->size[0];
      } else {
        input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (b_loop_ub != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }

      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        b_b_data[b_i] = b_data[b_i];
      }

      loop_ub = input_sizes_idx_1 + sizes_idx_0;
      b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = loop_ub;
      c_shock_series->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
      b_irf_store_data = c_shock_series->data;
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          b_irf_store_data[i1 + c_shock_series->size[0] * b_i] = bh_data[i1 +
            input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < sizes_idx_0; i1++) {
          b_irf_store_data[input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
            b_b_data[sizes_idx_0 * b_i];
        }
      }

      b_loop_ub = bh->size[0] * bh->size[1];
      bh->size[0] = loop_ub;
      bh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(bh, b_loop_ub);
      bh_data = bh->data;
      b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        bh_data[b_i] = b_irf_store_data[b_i];
      }

      if (l < 1.0) {
        b_loop_ub = 0;
      } else {
        if (se->size[0] < 1) {
          rtDynamicBoundsError(1, 1, se->size[0], &jb_emlrtBCI);
        }

        if ((int)l > se->size[0]) {
          rtDynamicBoundsError((int)l, 1, se->size[0], &kb_emlrtBCI);
        }

        b_loop_ub = (int)l;
      }

      result[1] = b_loop_ub;
      indexShapeCheck(se->size[0], result);
      b_b = ((seh->size[0] != 0) && (seh->size[1] != 0));
      if (b_b) {
        d_input_sizes_idx_1 = seh->size[1];
      } else if (b_loop_ub != 0) {
        d_input_sizes_idx_1 = b_loop_ub;
      } else {
        d_input_sizes_idx_1 = seh->size[1];
      }

      if ((seh->size[1] != d_input_sizes_idx_1) && ((seh->size[0] != 0) &&
           (seh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b_loop_ub != d_input_sizes_idx_1) && (b_loop_ub != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        b_input_sizes_idx_1 = seh->size[0];
      } else {
        b_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (b_loop_ub != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }

      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        b_b_data[b_i] = y_data[b_i];
      }

      loop_ub = b_input_sizes_idx_1 + sizes_idx_0;
      b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = loop_ub;
      c_shock_series->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, b_loop_ub);
      b_irf_store_data = c_shock_series->data;
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < b_input_sizes_idx_1; i1++) {
          b_irf_store_data[i1 + c_shock_series->size[0] * b_i] = seh_data[i1 +
            b_input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < sizes_idx_0; i1++) {
          b_irf_store_data[b_input_sizes_idx_1 + c_shock_series->size[0] * b_i] =
            b_b_data[sizes_idx_0 * b_i];
        }
      }

      b_loop_ub = seh->size[0] * seh->size[1];
      seh->size[0] = loop_ub;
      seh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(seh, b_loop_ub);
      seh_data = seh->data;
      b_loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        seh_data[b_i] = b_irf_store_data[b_i];
      }

      b_b = ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] !=
              0));
      if (b_b) {
        c_input_sizes_idx_1 = prmtr_point_store->size[1];
      } else if (b->size[0] != 0) {
        c_input_sizes_idx_1 = b->size[0];
      } else {
        c_input_sizes_idx_1 = prmtr_point_store->size[1];
      }

      if ((prmtr_point_store->size[1] != c_input_sizes_idx_1) &&
          ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] != 0)))
      {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b->size[0] != c_input_sizes_idx_1) && (b->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_1 = prmtr_point_store->size[0];
      } else {
        input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (b->size[0] != 0)) {
        sizes_idx_0 = 1;
      } else {
        sizes_idx_0 = 0;
      }

      b_loop_ub = grp->size[0] * grp->size[1];
      grp->size[0] = 1;
      d_input_sizes_idx_1 = b->size[0];
      grp->size[1] = b->size[0];
      emxEnsureCapacity_real_T(grp, b_loop_ub);
      grp_data = grp->data;
      for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
        grp_data[b_i] = b_data[b_i];
      }

      loop_ub = input_sizes_idx_1 + sizes_idx_0;
      b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
      b_irf_store->size[0] = loop_ub;
      b_irf_store->size[1] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
      b_irf_store_data = b_irf_store->data;
      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          b_irf_store_data[i1 + b_irf_store->size[0] * b_i] =
            prmtr_point_store_data[i1 + input_sizes_idx_1 * b_i];
        }
      }

      for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
        for (i1 = 0; i1 < sizes_idx_0; i1++) {
          b_irf_store_data[input_sizes_idx_1 + b_irf_store->size[0] * b_i] =
            grp_data[sizes_idx_0 * b_i];
        }
      }

      b_loop_ub = prmtr_point_store->size[0] * prmtr_point_store->size[1];
      prmtr_point_store->size[0] = loop_ub;
      prmtr_point_store->size[1] = b_irf_store->size[1];
      emxEnsureCapacity_real_T(prmtr_point_store, b_loop_ub);
      prmtr_point_store_data = prmtr_point_store->data;
      b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        prmtr_point_store_data[b_i] = b_irf_store_data[b_i];
      }
    }

    b_b = ((irf_store->size[0] != 0) && (irf_store->size[1] != 0));
    if (b_b) {
      loop_ub = irf_store->size[0];
    } else if ((bh->size[0] != 0) && (bh->size[1] != 0)) {
      loop_ub = bh->size[0];
    } else {
      loop_ub = irf_store->size[0];
      if (bh->size[0] > irf_store->size[0]) {
        loop_ub = bh->size[0];
      }
    }

    if ((irf_store->size[0] != loop_ub) && ((irf_store->size[0] != 0) &&
         (irf_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((bh->size[0] != loop_ub) && ((bh->size[0] != 0) && (bh->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (loop_ub == 0);
    if (empty_non_axis_sizes || b_b) {
      c_input_sizes_idx_1 = irf_store->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || ((bh->size[0] != 0) && (bh->size[1] != 0))) {
      e_input_sizes_idx_1 = (signed char)bh->size[1];
    } else {
      e_input_sizes_idx_1 = 0;
    }

    b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
    b_irf_store->size[0] = loop_ub;
    d_input_sizes_idx_1 = c_input_sizes_idx_1 + e_input_sizes_idx_1;
    b_irf_store->size[1] = d_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
    b_irf_store_data = b_irf_store->data;
    for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < loop_ub; i1++) {
        b_irf_store_data[i1 + b_irf_store->size[0] * b_i] = irf_store_data[i1 +
          loop_ub * b_i];
      }
    }

    b_loop_ub = e_input_sizes_idx_1;
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
      for (i1 = 0; i1 < loop_ub; i1++) {
        b_irf_store_data[i1 + b_irf_store->size[0] * (b_i + c_input_sizes_idx_1)]
          = bh_data[i1 + loop_ub * b_i];
      }
    }

    b_loop_ub = irf_store->size[0] * irf_store->size[1];
    irf_store->size[0] = b_irf_store->size[0];
    irf_store->size[1] = d_input_sizes_idx_1;
    emxEnsureCapacity_real_T(irf_store, b_loop_ub);
    irf_store_data = irf_store->data;
    b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
      irf_store_data[b_i] = b_irf_store_data[b_i];
    }

    b_b = ((se_store->size[0] != 0) && (se_store->size[1] != 0));
    if (b_b) {
      loop_ub = se_store->size[0];
    } else if ((seh->size[0] != 0) && (seh->size[1] != 0)) {
      loop_ub = seh->size[0];
    } else {
      loop_ub = se_store->size[0];
      if (seh->size[0] > se_store->size[0]) {
        loop_ub = seh->size[0];
      }
    }

    if ((se_store->size[0] != loop_ub) && ((se_store->size[0] != 0) &&
         (se_store->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    if ((seh->size[0] != loop_ub) && ((seh->size[0] != 0) && (seh->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (loop_ub == 0);
    if (empty_non_axis_sizes || b_b) {
      d_input_sizes_idx_1 = se_store->size[1];
    } else {
      d_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || ((seh->size[0] != 0) && (seh->size[1] != 0))) {
      sizes_idx_1 = seh->size[1];
    } else {
      sizes_idx_1 = 0;
    }

    b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
    b_irf_store->size[0] = loop_ub;
    input_sizes_idx_1 = d_input_sizes_idx_1 + sizes_idx_1;
    b_irf_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_store, b_loop_ub);
    b_irf_store_data = b_irf_store->data;
    for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < loop_ub; i1++) {
        b_irf_store_data[i1 + b_irf_store->size[0] * b_i] = se_store_data[i1 +
          loop_ub * b_i];
      }
    }

    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      for (i1 = 0; i1 < loop_ub; i1++) {
        b_irf_store_data[i1 + b_irf_store->size[0] * (b_i + d_input_sizes_idx_1)]
          = seh_data[i1 + loop_ub * b_i];
      }
    }

    b_loop_ub = se_store->size[0] * se_store->size[1];
    se_store->size[0] = b_irf_store->size[0];
    se_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(se_store, b_loop_ub);
    se_store_data = se_store->data;
    b_loop_ub = b_irf_store->size[0] * b_irf_store->size[1];
    for (b_i = 0; b_i < b_loop_ub; b_i++) {
      se_store_data[b_i] = b_irf_store_data[b_i];
    }

    i++;
  }

  emxFree_real_T(&c_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_block_exogenous_controls);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irf_store);
  emxFree_real_T(&varargin_1);
  emxFree_real_T(&r1);
  emxFree_boolean_T(&r);
  emxFree_real_T(&se);
  emxFree_real_T(&u);
  emxFree_real_T(&b);
  emxFree_real_T(&x);
  emxFree_real_T(&grp);
  emxFree_real_T(&instrumented_variables);
  emxFree_real_T(&y);
  emxFree_real_T(&seh);
  emxFree_real_T(&bh);
  emxFree_real_T(&x_other_lags);
}

/* End of code generation (CLP_fcn.c) */
