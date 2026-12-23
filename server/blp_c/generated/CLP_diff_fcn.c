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
#include "mtimes.h"
#include "neweywest_fcn.h"
#include "nnz.h"
#include "ols_fcn.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "tslscf_fcn.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_127(double in1_data[], int in1_size[2], const
  emxArray_real_T *in2, int in3, const emxArray_real_T *in4, int in5);

/* Function Definitions */
static void binary_expand_op_127(double in1_data[], int in1_size[2], const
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
                  emxArray_real_T *shock_series, double l, emxArray_real_T
                  *dummies_all, bool dummy_eq_data[], int dummy_eq_size[2],
                  const double norm_sign_data[], int norm_sign_size, double iv,
                  double h_max, double p, double ld, double leads, double ps,
                  double trend, emxArray_real_T *irf_diff_store, emxArray_real_T
                  *se_store, emxArray_real_T *prmtr_point_store, emxArray_real_T
                  *b1)
{
  static rtBoundsCheckInfo ad_emlrtBCI = { 111,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 272,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 144,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ag_emlrtBCI = { 93,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ah_emlrtBCI = { 231,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ai_emlrtBCI = { 206,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 272,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 144,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bg_emlrtBCI = { 93,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bh_emlrtBCI = { 236,/* lineNo */
    "has_dummies",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo bi_emlrtBCI = { 206,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 102,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 144,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo cg_emlrtBCI = { 91,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ch_emlrtBCI = { 237,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ci_emlrtBCI = { 206,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 102,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 144,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dg_emlrtBCI = { 91,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo dh_emlrtBCI = { 237,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo di_emlrtBCI = { 206,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 102,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 144,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo eg_emlrtBCI = { 91,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo eh_emlrtBCI = { 241,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ei_emlrtBCI = { 206,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 102,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 137,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fg_emlrtBCI = { 91,/* lineNo */
    "instrumented_variables",          /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fh_emlrtBCI = { 241,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo fi_emlrtBCI = { 206,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 102,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 270,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 137,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gg_emlrtBCI = { 169,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gh_emlrtBCI = { 241,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo gi_emlrtBCI = { 204,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 100,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 270,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 139,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hg_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hh_emlrtBCI = { 241,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo hi_emlrtBCI = { 204,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 100,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 268,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 139,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ig_emlrtBCI = { 185,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ih_emlrtBCI = { 241,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ii_emlrtBCI = { 199,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 122,/* lineNo */
    "has_dummies",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 268,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 139,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jg_emlrtBCI = { 182,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo jh_emlrtBCI = { 237,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ji_emlrtBCI = { 199,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 123,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 139,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kg_emlrtBCI = { 182,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo kh_emlrtBCI = { 237,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ki_emlrtBCI = { 199,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 123,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 267,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 139,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lg_emlrtBCI = { 173,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo lh_emlrtBCI = { 163,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo li_emlrtBCI = { 199,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 129,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 264,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 135,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mg_emlrtBCI = { 173,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mh_emlrtBCI = { 163,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo mi_emlrtBCI = { 199,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 129,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 264,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 135,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ng_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo nh_emlrtBCI = { 160,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ni_emlrtBCI = { 199,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 74,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 134,/* lineNo */
    "has_dummies",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 263,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 123,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo og_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oh_emlrtBCI = { 160,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo oi_emlrtBCI = { 197,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 81,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 135,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 263,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 123,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pg_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ph_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo pi_emlrtBCI = { 197,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 87,/* lineNo */
    "norm_sign",                       /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 135,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 259,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 119,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qg_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qh_emlrtBCI = { 221,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo qi_emlrtBCI = { 195,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 87,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 137,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 259,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 119,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rg_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo rh_emlrtBCI = { 217,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ri_emlrtBCI = { 195,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 113,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 137,/* lineNo */
    "dummies_all",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 258,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sf_emlrtBCI = { 119,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sg_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo sh_emlrtBCI = { 217,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo si_emlrtBCI = { 74,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 113,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 144,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 258,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tf_emlrtBCI = { 95,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo tg_emlrtBCI = { 175,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo th_emlrtBCI = { 217,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ti_emlrtBCI = { 74,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 113,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 257,/* lineNo */
    "has_dummies",                     /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 254,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo uf_emlrtBCI = { 95,/* lineNo */
    "x",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ug_emlrtBCI = { 169,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo uh_emlrtBCI = { 217,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ui_emlrtBCI = { 74,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 113,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 258,/* lineNo */
    "dummy_eq",                        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 254,/* lineNo */
    "se",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vf_emlrtBCI = { 95,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vg_emlrtBCI = { 169,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vh_emlrtBCI = { 217,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo vi_emlrtBCI = { 74,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 113,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 253,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wf_emlrtBCI = { 95,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wg_emlrtBCI = { 169,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wh_emlrtBCI = { 217,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo wi_emlrtBCI = { 76,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 113,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 270,/* lineNo */
    "bh_diff",                         /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 253,/* lineNo */
    "b",                               /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xf_emlrtBCI = { 95,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xg_emlrtBCI = { 169,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xh_emlrtBCI = { 215,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo xi_emlrtBCI = { 76,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 111,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 270,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 144,/* lineNo */
    "bh",                              /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yf_emlrtBCI = { 95,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yg_emlrtBCI = { 231,/* lineNo */
    "shock_series",                    /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yh_emlrtBCI = { 215,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtBoundsCheckInfo yi_emlrtBCI = { 76,/* lineNo */
    "endogenous_variables",            /* aName */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 119,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 217,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 95,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 215,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 95,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo cc_emlrtDCI = { 206,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 93,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo dc_emlrtDCI = { 206,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ec_emlrtDCI = { 204,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo fc_emlrtDCI = { 199,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 87,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 160,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo gc_emlrtDCI = { 199,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 160,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo hc_emlrtDCI = { 197,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 91,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 185,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ic_emlrtDCI = { 195,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 113,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 182,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo jc_emlrtDCI = { 74,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 113,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 173,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo kc_emlrtDCI = { 74,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 111,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 175,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo lc_emlrtDCI = { 76,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 175,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 102,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 169,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 100,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 169,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 129,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 231,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 129,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 231,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 264,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 241,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 263,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 237,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 144,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 163,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 144,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 160,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 137,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 195,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 139,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 195,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 135,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 221,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 123,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 217,/* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo cb_emlrtECI = { 1,/* nDims */
    74,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { 1,/* nDims */
    87,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { 1,/* nDims */
    91,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo fb_emlrtECI = { 1,/* nDims */
    95,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo gb_emlrtECI = { -1,/* nDims */
    95,                                /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo hb_emlrtECI = { 1,/* nDims */
    102,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo ib_emlrtECI = { -1,/* nDims */
    102,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo jb_emlrtECI = { 1,/* nDims */
    113,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo kb_emlrtECI = { -1,/* nDims */
    113,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo lb_emlrtECI = { 1,/* nDims */
    144,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo mb_emlrtECI = { 1,/* nDims */
    144,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo nb_emlrtECI = { 2,/* nDims */
    270,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo ob_emlrtECI = { -1,/* nDims */
    270,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo pb_emlrtECI = { 2,/* nDims */
    139,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo qb_emlrtECI = { 1,/* nDims */
    169,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo rb_emlrtECI = { 1,/* nDims */
    241,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo sb_emlrtECI = { 1,/* nDims */
    199,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo tb_emlrtECI = { -1,/* nDims */
    199,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo ub_emlrtECI = { 1,/* nDims */
    206,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo vb_emlrtECI = { -1,/* nDims */
    206,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo wb_emlrtECI = { 1,/* nDims */
    217,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  static rtEqualityCheckInfo xb_emlrtECI = { -1,/* nDims */
    217,                               /* lineNo */
    "CLP_diff_fcn"                     /* fName */
  };

  emxArray_boolean_T b_dummy_eq_data;
  emxArray_boolean_T *b_dummies_all;
  emxArray_boolean_T *b_shock_series;
  emxArray_real_T c_tmp_data;
  emxArray_real_T *b;
  emxArray_real_T *b_block_exogenous_controls;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_irf_diff_store;
  emxArray_real_T *b_x;
  emxArray_real_T *bh;
  emxArray_real_T *bh_diff;
  emxArray_real_T *c_shock_series;
  emxArray_real_T *c_x;
  emxArray_real_T *grp;
  emxArray_real_T *r;
  emxArray_real_T *se;
  emxArray_real_T *seh;
  emxArray_real_T *u;
  emxArray_real_T *varargin_3;
  emxArray_real_T *x;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *y;
  emxArray_real_T *z;
  emxArray_real_T *z11;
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
  double *c_x_data;
  double *dummies_all_data;
  double *grp_data;
  double *irf_diff_store_data;
  double *prmtr_point_store_data;
  double *se_store_data;
  double *seh_data;
  double *u_data;
  double *x_data;
  double *x_other_lags_data;
  double *y_data;
  double *z_data;
  int b_dummy_eq_size[2];
  int result[2];
  int tmp_size[2];
  int N;
  int T;
  int b_i;
  int b_loop_ub;
  int c_i;
  int i;
  int input_sizes_idx_1;
  int k;
  int loop_ub;
  int m;
  signed char b_tmp_data[14];
  signed char d_tmp_data[14];
  signed char e_tmp_data[14];
  signed char f_tmp_data[14];
  signed char g_tmp_data[14];
  bool has_dummies_data[5];
  bool guard1;
  bool *b_dummies_all_data;
  prmtr_point_store_data = prmtr_point_store->data;
  se_store_data = se_store->data;
  irf_diff_store_data = irf_diff_store->data;
  dummies_all_data = dummies_all->data;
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
  /* dummies_all              T x d dummies (see dummy_setup_fcn.m; 0 for none) */
  /* dummy_eq                 N x d 0/1: which equations each dummy enters */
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
  b_loop_ub = b_dummies_all->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    has_dummies_data[i] = b_dummies_all_data[i];
  }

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
  b_i = 1;

  /* indicator for LHS variable */
  emxInit_real_T(&bh, 2);
  bh_data = bh->data;
  emxInit_real_T(&bh_diff, 2);
  bh_diff_data = bh_diff->data;
  emxInit_real_T(&seh, 2);
  seh_data = seh->data;
  emxInit_real_T(&y, 1);
  emxInit_real_T(&grp, 2);
  grp_data = grp->data;
  emxInit_real_T(&x, 2);
  emxInit_real_T(&z, 2);
  emxInit_real_T(&z11, 2);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&u, 1);
  emxInit_real_T(&se, 1);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&varargin_3, 2);
  emxInit_real_T(&b_irf_diff_store, 2);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_real_T(&b_block_exogenous_controls, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&c_x, 2);
  while (b_i <= N) {
    int b_input_sizes_idx_1;
    int input_sizes_idx_0;
    int sizes_idx_1;
    signed char e_input_sizes_idx_1;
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
      double b_b_data[2];
      double a;
      double c_b;
      int b_sizes_idx_1;
      int c_input_sizes_idx_1;
      int d_input_sizes_idx_1;
      bool c_dummy_eq_data[14];
      p = p_max;

      /* reset back to original p if changed for long differences */
      if (ld == 1.0) {
        p = p_max + 1.0;
        a = ((p_max + 1.0) + 1.0) + h;
        if (a > T) {
          c_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (a != (int)floor(a)) {
            rtIntegerError(a, &kc_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &ui_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)a - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &vi_emlrtBCI);
          }

          loop_ub = T;
        }

        a = ((double)T - h) - 1.0;
        if (((p_max + 1.0) + 1.0) - 1.0 > a) {
          d_input_sizes_idx_1 = 0;
          input_sizes_idx_1 = 0;
        } else {
          if (((p_max + 1.0) + 1.0) - 1.0 != (int)floor(((p_max + 1.0) + 1.0) -
               1.0)) {
            rtIntegerError(((p_max + 1.0) + 1.0) - 1.0, &jc_emlrtDCI);
          }

          if (((int)(((p_max + 1.0) + 1.0) - 1.0) < 1) || ((int)(((p_max + 1.0)
                 + 1.0) - 1.0) > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)(((p_max + 1.0) + 1.0) - 1.0), 1,
                                 endogenous_variables->size[0], &si_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)(((p_max + 1.0) + 1.0) - 1.0) - 1;
          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &ti_emlrtBCI);
          }

          input_sizes_idx_1 = (int)a;
        }

        if (b_i > N) {
          rtDynamicBoundsError(b_i, 1, N, &oc_emlrtBCI);
        }

        input_sizes_idx_0 = loop_ub - c_input_sizes_idx_1;
        b_input_sizes_idx_1 = input_sizes_idx_1 - d_input_sizes_idx_1;
        if ((input_sizes_idx_0 != b_input_sizes_idx_1) && ((input_sizes_idx_0 !=
              1) && (b_input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(input_sizes_idx_0, b_input_sizes_idx_1,
            &cb_emlrtECI);
        }

        if (input_sizes_idx_0 == b_input_sizes_idx_1) {
          loop_ub = y->size[0];
          y->size[0] = input_sizes_idx_0;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (i = 0; i < input_sizes_idx_0; i++) {
            y_data[i] = endogenous_variables_data[(c_input_sizes_idx_1 + i) +
              endogenous_variables->size[0] * (b_i - 1)] -
              endogenous_variables_data[(d_input_sizes_idx_1 + i) +
              endogenous_variables->size[0] * (b_i - 1)];
          }
        } else {
          binary_expand_op_9(y, endogenous_variables, c_input_sizes_idx_1,
                             loop_ub, b_i, d_input_sizes_idx_1,
                             input_sizes_idx_1);
          y_data = y->data;
        }
      } else {
        a = (p_max + 1.0) + h;
        if (a > T) {
          b_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (a != (int)floor(a)) {
            rtIntegerError(a, &lc_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
            rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                 &xi_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)a - 1;
          if ((T < 1) || (T > endogenous_variables->size[0])) {
            rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                 &yi_emlrtBCI);
          }

          loop_ub = T;
        }

        if (b_i > N) {
          rtDynamicBoundsError(b_i, 1, N, &wi_emlrtBCI);
        }

        input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
        loop_ub = y->size[0];
        y->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_real_T(y, loop_ub);
        y_data = y->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          y_data[i] = endogenous_variables_data[(b_input_sizes_idx_1 + i) +
            endogenous_variables->size[0] * (b_i - 1)];
        }
      }

      if (iv == 1.0) {
        double d;
        int b_result;
        int c_loop_ub;
        int d_loop_ub;
        int g_input_sizes_idx_1;
        bool b_b1;
        if (N < 1) {
          rtDynamicBoundsError(1, 1, N, &pc_emlrtBCI);
        }

        c_loop_ub = endogenous_variables->size[0];
        input_sizes_idx_1 = b->size[0];
        b->size[0] = endogenous_variables->size[0];
        emxEnsureCapacity_real_T(b, input_sizes_idx_1);
        b_data = b->data;
        for (i = 0; i < c_loop_ub; i++) {
          b_data[i] = norm_sign_data[0] * endogenous_variables_data[i];
        }

        loop_ub = c_x->size[0] * c_x->size[1];
        c_x->size[0] = endogenous_variables->size[0];
        c_x->size[1] = 1;
        emxEnsureCapacity_real_T(c_x, loop_ub);
        x_data = c_x->data;
        for (i = 0; i < c_loop_ub; i++) {
          x_data[i] = b_data[i];
        }

        if (l > 1.0) {
          c_x->size[0] = 0;
          c_x->size[1] = 1;
          for (m = 0; m < 2; m++) {
            a = (((double)m + 1.0) - 1.0) * group_size + 1.0;
            c_b = ((double)m + 1.0) * group_size;
            if (rtIsNaN(a) || rtIsNaN(c_b)) {
              loop_ub = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, loop_ub);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (c_b < a) {
              grp->size[0] = 1;
              grp->size[1] = 0;
            } else if ((rtIsInf(a) || rtIsInf(c_b)) && (a == c_b)) {
              loop_ub = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              grp->size[1] = 1;
              emxEnsureCapacity_real_T(grp, loop_ub);
              grp_data = grp->data;
              grp_data[0] = rtNaN;
            } else if (floor(a) == a) {
              loop_ub = grp->size[0] * grp->size[1];
              grp->size[0] = 1;
              input_sizes_idx_1 = (int)(c_b - a);
              grp->size[1] = input_sizes_idx_1 + 1;
              emxEnsureCapacity_real_T(grp, loop_ub);
              grp_data = grp->data;
              for (i = 0; i <= input_sizes_idx_1; i++) {
                grp_data[i] = a + (double)i;
              }
            } else {
              eml_float_colon(a, c_b, grp);
              grp_data = grp->data;
            }

            /* side m's own group of instrument columns within shock_series */
            if (m + 1 > norm_sign_size) {
              rtDynamicBoundsError(2, 1, norm_sign_size, &qc_emlrtBCI);
            }

            loop_ub = b->size[0];
            b->size[0] = c_loop_ub;
            emxEnsureCapacity_real_T(b, loop_ub);
            b_data = b->data;
            for (i = 0; i < c_loop_ub; i++) {
              b_data[i] = norm_sign_data[m] * endogenous_variables_data[i];
            }

            input_sizes_idx_1 = shock_series->size[0];
            loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
            b_shock_series->size[0] = shock_series->size[0];
            b_input_sizes_idx_1 = grp->size[1];
            b_shock_series->size[1] = grp->size[1];
            emxEnsureCapacity_boolean_T(b_shock_series, loop_ub);
            b_dummies_all_data = b_shock_series->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                if (grp_data[i] != (int)floor(grp_data[i])) {
                  rtIntegerError(grp_data[i], &g_emlrtDCI);
                }

                loop_ub = (int)grp_data[i];
                if ((loop_ub < 1) || (loop_ub > k)) {
                  rtDynamicBoundsError(loop_ub, 1, k, &rc_emlrtBCI);
                }

                b_dummies_all_data[c_i + b_shock_series->size[0] * i] =
                  (shock_series_data[c_i + shock_series->size[0] * (loop_ub - 1)]
                   > 0.0);
              }
            }

            c_any(b_shock_series, b_dummies_all);
            b_dummies_all_data = b_dummies_all->data;
            if ((c_loop_ub != b_dummies_all->size[0]) && ((c_loop_ub != 1) &&
                 (b_dummies_all->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(c_loop_ub, b_dummies_all->size[0],
                &db_emlrtECI);
            }

            if (b->size[0] == b_dummies_all->size[0]) {
              for (i = 0; i < c_loop_ub; i++) {
                b_data[i] *= (double)b_dummies_all_data[i];
              }
            } else {
              binary_expand_op_6(b, b_dummies_all);
              b_data = b->data;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              input_sizes_idx_0 = c_x->size[0];
            } else if (b->size[0] != 0) {
              input_sizes_idx_0 = b->size[0];
            } else {
              input_sizes_idx_0 = c_x->size[0];
            }

            if ((c_x->size[0] != input_sizes_idx_0) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b->size[0] != input_sizes_idx_0) && (b->size[0] != 0)) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_0 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = c_x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || (b->size[0] != 0)) {
              input_sizes_idx_1 = 1;
            } else {
              input_sizes_idx_1 = 0;
            }

            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            c_input_sizes_idx_1 = b_input_sizes_idx_1 + input_sizes_idx_1;
            b_irf_diff_store->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                  x_data[c_i + input_sizes_idx_0 * i];
              }
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] *
                  b_input_sizes_idx_1] = b_data[c_i];
              }
            }

            loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_irf_diff_store->size[0];
            c_x->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(c_x, loop_ub);
            x_data = c_x->data;
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = b_irf_diff_store_data[i];
            }

            /* any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times */
          }
        }

        d = (double)T - h;
        if (p + 1.0 > d) {
          input_sizes_idx_1 = 0;
          input_sizes_idx_0 = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &fb_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > c_x->size[0])) {
            rtDynamicBoundsError((int)(p + 1.0), 1, c_x->size[0], &eg_emlrtBCI);
          }

          input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > c_x->size[0])) {
            rtDynamicBoundsError((int)d, 1, c_x->size[0], &fg_emlrtBCI);
          }

          input_sizes_idx_0 = (int)d;
        }

        if (p > d - 1.0) {
          d_input_sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
        } else {
          if (p != (int)floor(p)) {
            rtIntegerError(p, &eb_emlrtDCI);
          }

          if (((int)p < 1) || ((int)p > c_x->size[0])) {
            rtDynamicBoundsError((int)p, 1, c_x->size[0], &cg_emlrtBCI);
          }

          d_input_sizes_idx_1 = (int)p - 1;
          if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) > c_x->size[0])) {
            rtDynamicBoundsError((int)(d - 1.0), 1, c_x->size[0], &dg_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)(d - 1.0);
        }

        sizes_idx_1 = input_sizes_idx_0 - input_sizes_idx_1;
        c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
        if ((sizes_idx_1 != c_input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
             (c_input_sizes_idx_1 != 1))) {
          emlrtDimSizeImpxCheckR2021b(sizes_idx_1, c_input_sizes_idx_1,
            &eb_emlrtECI);
        }

        a = ((double)T - p) - h;
        if (a < 1.0) {
          grp->size[0] = 1;
          grp->size[1] = 0;
        } else {
          loop_ub = grp->size[0] * grp->size[1];
          grp->size[0] = 1;
          grp->size[1] = (int)(a - 1.0) + 1;
          emxEnsureCapacity_real_T(grp, loop_ub);
          grp_data = grp->data;
          loop_ub = (int)(a - 1.0);
          for (i = 0; i <= loop_ub; i++) {
            grp_data[i] = (double)i + 1.0;
          }
        }

        if (sizes_idx_1 == c_input_sizes_idx_1) {
          loop_ub = z->size[0] * z->size[1];
          z->size[0] = sizes_idx_1;
          c_input_sizes_idx_1 = c_x->size[1];
          z->size[1] = c_x->size[1];
          emxEnsureCapacity_real_T(z, loop_ub);
          z_data = z->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < sizes_idx_1; c_i++) {
              z_data[c_i + z->size[0] * i] = x_data[(input_sizes_idx_1 + c_i) +
                c_x->size[0] * i] - x_data[(d_input_sizes_idx_1 + c_i) +
                c_x->size[0] * i];
            }
          }
        } else {
          binary_expand_op_10(z, c_x, input_sizes_idx_1, input_sizes_idx_0,
                              d_input_sizes_idx_1, b_input_sizes_idx_1);
          z_data = z->data;
        }

        if (!(a >= 0.0)) {
          rtNonNegativeError(a, &h_emlrtDCI);
        }

        if (a != (int)floor(a)) {
          rtIntegerError(a, &i_emlrtDCI);
        }

        input_sizes_idx_1 = grp->size[1];
        loop_ub = u->size[0];
        u->size[0] = grp->size[1];
        emxEnsureCapacity_real_T(u, loop_ub);
        u_data = u->data;
        for (i = 0; i < input_sizes_idx_1; i++) {
          u_data[i] = grp_data[i];
        }

        repmat(u, trend, varargin_3);
        u_data = varargin_3->data;
        b_b = ((z->size[0] != 0) && (z->size[1] != 0));
        if (b_b) {
          b_input_sizes_idx_1 = z->size[0];
        } else if ((int)a != 0) {
          b_input_sizes_idx_1 = (int)a;
        } else if ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0)) {
          b_input_sizes_idx_1 = varargin_3->size[0];
        } else {
          b_input_sizes_idx_1 = z->size[0];
          if ((int)a > z->size[0]) {
            b_input_sizes_idx_1 = (int)a;
          }

          if (varargin_3->size[0] > b_input_sizes_idx_1) {
            b_input_sizes_idx_1 = varargin_3->size[0];
          }
        }

        if ((z->size[0] != b_input_sizes_idx_1) && ((z->size[0] != 0) &&
             (z->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if (((int)a != b_input_sizes_idx_1) && ((int)a != 0)) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        if ((varargin_3->size[0] != b_input_sizes_idx_1) && ((varargin_3->size[0]
              != 0) && (varargin_3->size[1] != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          c_input_sizes_idx_1 = z->size[1];
        } else {
          c_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((int)a != 0)) {
          e_input_sizes_idx_1 = 1;
        } else {
          e_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((varargin_3->size[0] != 0) &&
             (varargin_3->size[1] != 0))) {
          sizes_idx_1 = varargin_3->size[1];
        } else {
          sizes_idx_1 = 0;
        }

        loop_ub = x->size[0] * x->size[1];
        x->size[0] = b_input_sizes_idx_1;
        x->size[1] = (c_input_sizes_idx_1 + e_input_sizes_idx_1) + sizes_idx_1;
        emxEnsureCapacity_real_T(x, loop_ub);
        b_x_data = x->data;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            b_x_data[c_i + x->size[0] * i] = z_data[c_i + b_input_sizes_idx_1 *
              i];
          }
        }

        loop_ub = e_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            b_x_data[c_i + x->size[0] * c_input_sizes_idx_1] = 1.0;
          }
        }

        for (i = 0; i < sizes_idx_1; i++) {
          for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
            b_x_data[c_i + x->size[0] * ((i + c_input_sizes_idx_1) +
              e_input_sizes_idx_1)] = u_data[c_i + b_input_sizes_idx_1 * i];
          }
        }

        /* OCR, constant, time trend */
        b_b1 = !isequal(block_exogenous_controls);
        if (b_b1) {
          if (p + 1.0 > d) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &db_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   block_exogenous_controls->size[0],
                                   &ag_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0])) {
              rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                   &bg_emlrtBCI);
            }

            loop_ub = (int)d;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_1 != 0) && (block_exogenous_controls->size[1]
                 != 0)) {
              c_input_sizes_idx_1 = input_sizes_idx_1;
            } else {
              c_input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_1 > x->size[0]) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              }
            }
          }

          if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          if ((input_sizes_idx_0 != c_input_sizes_idx_1) && ((input_sizes_idx_0
                != 0) && (block_exogenous_controls->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            input_sizes_idx_1 = x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
               (block_exogenous_controls->size[1] != 0))) {
            e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          loop_ub = b_block_exogenous_controls->size[0] *
            b_block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[0] = input_sizes_idx_0;
          d_loop_ub = block_exogenous_controls->size[1];
          b_block_exogenous_controls->size[1] = block_exogenous_controls->size[1];
          emxEnsureCapacity_real_T(b_block_exogenous_controls, loop_ub);
          u_data = b_block_exogenous_controls->data;
          for (i = 0; i < d_loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              u_data[c_i + b_block_exogenous_controls->size[0] * i] =
                block_exogenous_controls_data[(b_input_sizes_idx_1 + c_i) +
                block_exogenous_controls->size[0] * i];
            }
          }

          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = c_input_sizes_idx_1;
          b_result = input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = b_result;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          c_x_data = b_x->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                c_input_sizes_idx_1 * i];
            }
          }

          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                u_data[c_i + c_input_sizes_idx_1 * i];
            }
          }

          g_input_sizes_idx_1 = b_x->size[0];
          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_result;
          emxEnsureCapacity_real_T(x, loop_ub);
          b_x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            b_x_data[i] = c_x_data[i];
          }

          if (ld == 1.0) {
            if (p + 1.0 > d) {
              d_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &cb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &xf_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &yf_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)d;
            }

            if (p > d - 1.0) {
              c_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &bb_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)p, 1, block_exogenous_controls->size[0],
                                     &vf_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)p - 1;
              if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(d - 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &wf_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(d - 1.0);
            }

            sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
            input_sizes_idx_0 = input_sizes_idx_1 - c_input_sizes_idx_1;
            if ((sizes_idx_1 != input_sizes_idx_0) && ((sizes_idx_1 != 1) &&
                 (input_sizes_idx_0 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_0,
                &fb_emlrtECI);
            }

            a = (double)(x->size[1] - block_exogenous_controls->size[1]) + 1.0;
            if (a > x->size[1]) {
              b_sizes_idx_1 = 0;
              b_result = 0;
            } else {
              loop_ub = (int)a;
              if ((a < 1.0) || (loop_ub > b_result)) {
                rtDynamicBoundsError(loop_ub, 1, b_result, &tf_emlrtBCI);
              }

              b_sizes_idx_1 = loop_ub - 1;
              if (b_result < 1) {
                rtDynamicBoundsError(b_result, 1, b_result, &uf_emlrtBCI);
              }
            }

            if (sizes_idx_1 == input_sizes_idx_0) {
              loop_ub = r->size[0] * r->size[1];
              r->size[0] = sizes_idx_1;
              r->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(r, loop_ub);
              u_data = r->data;
              for (i = 0; i < d_loop_ub; i++) {
                for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                  u_data[c_i + r->size[0] * i] = block_exogenous_controls_data
                    [(d_input_sizes_idx_1 + c_i) +
                    block_exogenous_controls->size[0] * i] -
                    block_exogenous_controls_data[(c_input_sizes_idx_1 + c_i) +
                    block_exogenous_controls->size[0] * i];
                }
              }
            } else {
              binary_expand_op_10(r, block_exogenous_controls,
                                  d_input_sizes_idx_1, b_input_sizes_idx_1,
                                  c_input_sizes_idx_1, input_sizes_idx_1);
              u_data = r->data;
            }

            result[0] = b_x->size[0];
            loop_ub = b_result - b_sizes_idx_1;
            result[1] = loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &r->size[0], 2, &gb_emlrtECI);
            result[0] = b_x->size[0];
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + x->size[0] * (b_sizes_idx_1 + i)] = u_data[c_i +
                  result[0] * i];
              }
            }
          }
        }

        for (j = 1.0; j <= p_max; j++) {
          a = (p + 1.0) - j;
          c_b = d - j;
          if (a > c_b) {
            input_sizes_idx_0 = 0;
            loop_ub = 0;
          } else {
            if (a != (int)floor(a)) {
              rtIntegerError(a, &o_emlrtDCI);
            }

            if (((int)a < 1) || ((int)a > c_loop_ub)) {
              rtDynamicBoundsError((int)a, 1, c_loop_ub, &hd_emlrtBCI);
            }

            input_sizes_idx_0 = (int)a - 1;
            if (((int)c_b < 1) || ((int)c_b > c_loop_ub)) {
              rtDynamicBoundsError((int)c_b, 1, c_loop_ub, &id_emlrtBCI);
            }

            loop_ub = (int)c_b;
          }

          b_b = ((x->size[0] != 0) && (x->size[1] != 0));
          if (b_b) {
            c_input_sizes_idx_1 = x->size[0];
          } else {
            input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
            if ((input_sizes_idx_1 != 0) && (endogenous_variables->size[1] != 0))
            {
              c_input_sizes_idx_1 = input_sizes_idx_1;
            } else {
              c_input_sizes_idx_1 = x->size[0];
              if (input_sizes_idx_1 > x->size[0]) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              }
            }
          }

          if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          d_input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
          if ((d_input_sizes_idx_1 != c_input_sizes_idx_1) &&
              ((d_input_sizes_idx_1 != 0) && (endogenous_variables->size[1] != 0)))
          {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            b_input_sizes_idx_1 = x->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
               (endogenous_variables->size[1] != 0))) {
            e_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
          } else {
            e_input_sizes_idx_1 = 0;
          }

          loop_ub = b_endogenous_variables->size[0] *
            b_endogenous_variables->size[1];
          b_endogenous_variables->size[0] = d_input_sizes_idx_1;
          b_endogenous_variables->size[1] = N;
          emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
          u_data = b_endogenous_variables->data;
          for (i = 0; i < N; i++) {
            for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
              u_data[c_i + b_endogenous_variables->size[0] * i] =
                endogenous_variables_data[(input_sizes_idx_0 + c_i) +
                endogenous_variables->size[0] * i];
            }
          }

          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = c_input_sizes_idx_1;
          b_result = b_input_sizes_idx_1 + e_input_sizes_idx_1;
          b_x->size[1] = b_result;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          c_x_data = b_x->data;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                c_input_sizes_idx_1 * i];
            }
          }

          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * (i + b_input_sizes_idx_1)] =
                u_data[c_i + c_input_sizes_idx_1 * i];
            }
          }

          g_input_sizes_idx_1 = b_x->size[0];
          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = b_result;
          emxEnsureCapacity_real_T(x, loop_ub);
          b_x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            b_x_data[i] = c_x_data[i];
          }

          /* lags of output, inflation, and OCR */
          if (ld == 1.0) {
            double d1;
            double d2;
            if (a > c_b) {
              d_input_sizes_idx_1 = 0;
              input_sizes_idx_0 = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &n_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > c_loop_ub)) {
                rtDynamicBoundsError((int)a, 1, c_loop_ub, &fd_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)a - 1;
              if (((int)c_b < 1) || ((int)c_b > c_loop_ub)) {
                rtDynamicBoundsError((int)c_b, 1, c_loop_ub, &gd_emlrtBCI);
              }

              input_sizes_idx_0 = (int)c_b;
            }

            d1 = p - j;
            d2 = (d - 1.0) - j;
            if (d1 > d2) {
              c_input_sizes_idx_1 = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &m_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > c_loop_ub)) {
                rtDynamicBoundsError((int)d1, 1, c_loop_ub, &dd_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > c_loop_ub)) {
                rtDynamicBoundsError((int)d2, 1, c_loop_ub, &ed_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)d2;
            }

            sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
            input_sizes_idx_1 = b_input_sizes_idx_1 - c_input_sizes_idx_1;
            if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                 (input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                &hb_emlrtECI);
            }

            loop_ub = (x->size[1] - N) + 1;
            if (loop_ub > x->size[1]) {
              b_sizes_idx_1 = 0;
              b_result = 0;
            } else {
              if ((loop_ub < 1) || (loop_ub > b_result)) {
                rtDynamicBoundsError(loop_ub, 1, b_result, &bd_emlrtBCI);
              }

              b_sizes_idx_1 = loop_ub - 1;
              if (b_result < 1) {
                rtDynamicBoundsError(b_result, 1, b_result, &cd_emlrtBCI);
              }
            }

            if (sizes_idx_1 == input_sizes_idx_1) {
              loop_ub = varargin_3->size[0] * varargin_3->size[1];
              varargin_3->size[0] = sizes_idx_1;
              varargin_3->size[1] = N;
              emxEnsureCapacity_real_T(varargin_3, loop_ub);
              u_data = varargin_3->data;
              for (i = 0; i < N; i++) {
                for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                  u_data[c_i + varargin_3->size[0] * i] =
                    endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * i] -
                    endogenous_variables_data[(c_input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * i];
                }
              }
            } else {
              binary_expand_op_10(varargin_3, endogenous_variables,
                                  d_input_sizes_idx_1, input_sizes_idx_0,
                                  c_input_sizes_idx_1, b_input_sizes_idx_1);
              u_data = varargin_3->data;
            }

            result[0] = b_x->size[0];
            loop_ub = b_result - b_sizes_idx_1;
            result[1] = loop_ub;
            rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                 &ib_emlrtECI);
            result[0] = b_x->size[0];
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                b_x_data[c_i + x->size[0] * (b_sizes_idx_1 + i)] = u_data[c_i +
                  result[0] * i];
              }
            }
          }

          if (b_b1) {
            if (a > c_b) {
              input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &l_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)a, 1, block_exogenous_controls->size[0],
                                     &yc_emlrtBCI);
              }

              input_sizes_idx_1 = (int)a - 1;
              if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)c_b, 1, block_exogenous_controls->
                                     size[0], &ad_emlrtBCI);
              }

              loop_ub = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = b_x->size[0];
            } else {
              b_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                   [1] != 0)) {
                c_input_sizes_idx_1 = b_input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = b_x->size[0];
                if (b_input_sizes_idx_1 > b_x->size[0]) {
                  c_input_sizes_idx_1 = b_input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = loop_ub - input_sizes_idx_1;
            if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              d_input_sizes_idx_1 = x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = input_sizes_idx_0;
            d_loop_ub = block_exogenous_controls->size[1];
            b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (i = 0; i < d_loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                  block_exogenous_controls_data[(input_sizes_idx_1 + c_i) +
                  block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            b_result = d_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * (i + d_input_sizes_idx_1)] =
                  b_irf_diff_store_data[c_i + c_input_sizes_idx_1 * i];
              }
            }

            g_input_sizes_idx_1 = b_x->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = b_result;
            emxEnsureCapacity_real_T(x, loop_ub);
            b_x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              b_x_data[i] = c_x_data[i];
            }

            if (ld == 1.0) {
              if (a > c_b) {
                d_input_sizes_idx_1 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &k_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &wc_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &xc_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)c_b;
              }

              a = p - j;
              c_b = (d - 1.0) - j;
              if (a > c_b) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &j_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &uc_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &vc_emlrtBCI);
                }

                input_sizes_idx_1 = (int)c_b;
              }

              sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
              input_sizes_idx_0 = input_sizes_idx_1 - c_input_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_0) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_0 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_0,
                  &jb_emlrtECI);
              }

              a = (double)(x->size[1] - block_exogenous_controls->size[1]) + 1.0;
              if (a > x->size[1]) {
                b_sizes_idx_1 = 0;
                b_result = 0;
              } else {
                loop_ub = (int)a;
                if ((a < 1.0) || (loop_ub > b_result)) {
                  rtDynamicBoundsError(loop_ub, 1, b_result, &sc_emlrtBCI);
                }

                b_sizes_idx_1 = loop_ub - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &tc_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_0) {
                loop_ub = varargin_3->size[0] * varargin_3->size[1];
                varargin_3->size[0] = sizes_idx_1;
                varargin_3->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(varargin_3, loop_ub);
                u_data = varargin_3->data;
                for (i = 0; i < d_loop_ub; i++) {
                  for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                    u_data[c_i + varargin_3->size[0] * i] =
                      block_exogenous_controls_data[(d_input_sizes_idx_1 + c_i)
                      + block_exogenous_controls->size[0] * i] -
                      block_exogenous_controls_data[(c_input_sizes_idx_1 + c_i)
                      + block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_10(varargin_3, block_exogenous_controls,
                                    d_input_sizes_idx_1, b_input_sizes_idx_1,
                                    c_input_sizes_idx_1, input_sizes_idx_1);
                u_data = varargin_3->data;
              }

              result[0] = b_x->size[0];
              loop_ub = b_result - b_sizes_idx_1;
              result[1] = loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                   &kb_emlrtECI);
              result[0] = b_x->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                  b_x_data[c_i + x->size[0] * (b_sizes_idx_1 + i)] = u_data[c_i
                    + result[0] * i];
                }
              }
            }
          }
        }

        if (p + 1.0 > d) {
          b_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (p + 1.0 != (int)floor(p + 1.0)) {
            rtIntegerError(p + 1.0, &ab_emlrtDCI);
          }

          if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
          {
            rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                 &rf_emlrtBCI);
          }

          b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
          if (((int)d < 1) || ((int)d > shock_series->size[0])) {
            rtDynamicBoundsError((int)d, 1, shock_series->size[0], &sf_emlrtBCI);
          }

          loop_ub = (int)d;
        }

        if (l + 1.0 > x->size[1]) {
          c_input_sizes_idx_1 = 0;
          d_input_sizes_idx_1 = 0;
        } else {
          if ((int)(l + 1.0) > x->size[1]) {
            rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &qf_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)(l + 1.0) - 1;
          d_input_sizes_idx_1 = x->size[1];
        }

        input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
        b_b = ((input_sizes_idx_0 != 0) && (shock_series->size[1] != 0));
        if (b_b) {
          sizes_idx_1 = input_sizes_idx_0;
        } else if ((x->size[0] != 0) && (d_input_sizes_idx_1 -
                    c_input_sizes_idx_1 != 0)) {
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
             (d_input_sizes_idx_1 - c_input_sizes_idx_1 != 0))) {
          rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }

        empty_non_axis_sizes = (sizes_idx_1 == 0);
        if (empty_non_axis_sizes || b_b) {
          e_input_sizes_idx_1 = (signed char)shock_series->size[1];
        } else {
          e_input_sizes_idx_1 = 0;
        }

        if (empty_non_axis_sizes || ((x->size[0] != 0) && (d_input_sizes_idx_1 -
              c_input_sizes_idx_1 != 0))) {
          b_sizes_idx_1 = d_input_sizes_idx_1 - c_input_sizes_idx_1;
        } else {
          b_sizes_idx_1 = 0;
        }

        loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
        c_shock_series->size[0] = input_sizes_idx_0;
        c_shock_series->size[1] = k;
        emxEnsureCapacity_real_T(c_shock_series, loop_ub);
        grp_data = c_shock_series->data;
        for (i = 0; i < k; i++) {
          for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
            grp_data[c_i + c_shock_series->size[0] * i] = shock_series_data
              [(b_input_sizes_idx_1 + c_i) + shock_series->size[0] * i];
          }
        }

        input_sizes_idx_1 = x->size[0];
        loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = x->size[0];
        input_sizes_idx_0 = d_input_sizes_idx_1 - c_input_sizes_idx_1;
        b_x->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(b_x, loop_ub);
        c_x_data = b_x->data;
        for (i = 0; i < input_sizes_idx_0; i++) {
          for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
            c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i + x->size[0] *
              (c_input_sizes_idx_1 + i)];
          }
        }

        loop_ub = z->size[0] * z->size[1];
        z->size[0] = sizes_idx_1;
        input_sizes_idx_0 = e_input_sizes_idx_1 + b_sizes_idx_1;
        z->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(z, loop_ub);
        z_data = z->data;
        loop_ub = e_input_sizes_idx_1;
        for (i = 0; i < loop_ub; i++) {
          for (c_i = 0; c_i < sizes_idx_1; c_i++) {
            z_data[c_i + z->size[0] * i] = grp_data[c_i + sizes_idx_1 * i];
          }
        }

        for (i = 0; i < b_sizes_idx_1; i++) {
          for (c_i = 0; c_i < sizes_idx_1; c_i++) {
            z_data[c_i + z->size[0] * (i + e_input_sizes_idx_1)] = c_x_data[c_i
              + sizes_idx_1 * i];
          }
        }

        loop_ub = z11->size[0] * z11->size[1];
        z11->size[0] = z->size[0];
        z11->size[1] = input_sizes_idx_0;
        emxEnsureCapacity_real_T(z11, loop_ub);
        b_data = z11->data;
        loop_ub = z->size[0] * z->size[1];
        for (i = 0; i < loop_ub; i++) {
          b_data[i] = z_data[i];
        }

        if (b_loop_ub < 1) {
          rtDynamicBoundsError(1, 1, b_loop_ub, &jd_emlrtBCI);
        }

        if (has_dummies_data[0]) {
          a = (p + 1.0) + h;
          if (a > T) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (a != (int)floor(a)) {
              rtIntegerError(a, &y_emlrtDCI);
            }

            if (((int)a < 1) || ((int)a > dummies_all->size[0])) {
              rtDynamicBoundsError((int)a, 1, dummies_all->size[0], &of_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)a - 1;
            if ((T < 1) || (T > dummies_all->size[0])) {
              rtDynamicBoundsError(T, 1, dummies_all->size[0], &pf_emlrtBCI);
            }

            loop_ub = T;
          }

          if (dummy_eq_size[0] < 1) {
            rtDynamicBoundsError(1, 1, dummy_eq_size[0], &kd_emlrtBCI);
          }

          input_sizes_idx_1 = dummy_eq_size[1];
          sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
          for (i = 0; i < input_sizes_idx_1; i++) {
            b_b = dummy_eq_data[dummy_eq_size[0] * i];
            if (b_b) {
              sizes_idx_1++;
              d_tmp_data[b_input_sizes_idx_1] = (signed char)i;
              b_input_sizes_idx_1++;
            }
          }

          input_sizes_idx_0 = loop_ub - c_input_sizes_idx_1;
          loop_ub = varargin_3->size[0] * varargin_3->size[1];
          varargin_3->size[0] = input_sizes_idx_0;
          varargin_3->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(varargin_3, loop_ub);
          u_data = varargin_3->data;
          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              e_input_sizes_idx_1 = d_tmp_data[i];
              if ((e_input_sizes_idx_1 < 0) || (e_input_sizes_idx_1 >
                   dummies_all->size[1] - 1)) {
                rtDynamicBoundsError(e_input_sizes_idx_1, 0, dummies_all->size[1]
                                     - 1, &ld_emlrtBCI);
              }

              u_data[c_i + varargin_3->size[0] * i] = dummies_all_data
                [(c_input_sizes_idx_1 + c_i) + dummies_all->size[0] *
                e_input_sizes_idx_1];
            }
          }

          b_b = ((z->size[0] != 0) && (z->size[1] != 0));
          if (b_b) {
            input_sizes_idx_1 = z->size[0];
          } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
            input_sizes_idx_1 = input_sizes_idx_0;
          } else {
            input_sizes_idx_1 = z->size[0];
            if (input_sizes_idx_0 > z->size[0]) {
              input_sizes_idx_1 = input_sizes_idx_0;
            }
          }

          if ((z->size[0] != input_sizes_idx_1) && ((z->size[0] != 0) &&
               (z->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((input_sizes_idx_0 != input_sizes_idx_1) && ((input_sizes_idx_0 !=
                0) && (sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            b_input_sizes_idx_1 = z->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (!empty_non_axis_sizes && ((input_sizes_idx_0 == 0) || (sizes_idx_1
                == 0))) {
            sizes_idx_1 = 0;
          }

          loop_ub = z11->size[0] * z11->size[1];
          z11->size[0] = input_sizes_idx_1;
          z11->size[1] = b_input_sizes_idx_1 + sizes_idx_1;
          emxEnsureCapacity_real_T(z11, loop_ub);
          b_data = z11->data;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              b_data[c_i + z11->size[0] * i] = z_data[c_i + input_sizes_idx_1 *
                i];
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              b_data[c_i + z11->size[0] * (i + b_input_sizes_idx_1)] =
                u_data[c_i + input_sizes_idx_1 * i];
            }
          }
        }

        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            a = (p + 1.0) + j;
            c_b = d + j;
            if (a > c_b) {
              input_sizes_idx_0 = 0;
              loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &p_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                     &md_emlrtBCI);
              }

              input_sizes_idx_0 = (int)a - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &q_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &nd_emlrtBCI);
              }

              loop_ub = (int)c_b;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              b_input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((b_input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                c_input_sizes_idx_1 = b_input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (b_input_sizes_idx_1 > x->size[0]) {
                  c_input_sizes_idx_1 = b_input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
            if ((input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                 (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = input_sizes_idx_1;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, loop_ub);
            grp_data = c_shock_series->data;
            for (c_i = 0; c_i < k; c_i++) {
              for (i = 0; i < input_sizes_idx_1; i++) {
                grp_data[i + c_shock_series->size[0] * c_i] = shock_series_data
                  [(input_sizes_idx_0 + i) + shock_series->size[0] * c_i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            input_sizes_idx_0 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (c_i = 0; c_i < loop_ub; c_i++) {
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                c_x_data[i + b_x->size[0] * (c_i + b_input_sizes_idx_1)] =
                  grp_data[i + c_input_sizes_idx_1 * c_i];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(x, loop_ub);
            b_x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              b_x_data[i] = c_x_data[i];
            }

            /* leads of MP shocks */
          }
        }

        if (b_i > b_loop_ub) {
          rtDynamicBoundsError(b_i, 1, b_loop_ub, &od_emlrtBCI);
        }

        if (has_dummies_data[b_i - 1]) {
          a = (p + 1.0) + h;
          if (a > T) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (a != (int)floor(a)) {
              rtIntegerError(a, &x_emlrtDCI);
            }

            if (((int)a < 1) || ((int)a > dummies_all->size[0])) {
              rtDynamicBoundsError((int)a, 1, dummies_all->size[0], &mf_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)a - 1;
            if ((T < 1) || (T > dummies_all->size[0])) {
              rtDynamicBoundsError(T, 1, dummies_all->size[0], &nf_emlrtBCI);
            }

            loop_ub = T;
          }

          if (b_i > dummy_eq_size[0]) {
            rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &pd_emlrtBCI);
          }

          c_input_sizes_idx_1 = dummy_eq_size[1];
          sizes_idx_1 = 0;
          input_sizes_idx_1 = 0;
          for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
            b_b = dummy_eq_data[(b_i + dummy_eq_size[0] * c_i) - 1];
            if (b_b) {
              sizes_idx_1++;
              e_tmp_data[input_sizes_idx_1] = (signed char)c_i;
              input_sizes_idx_1++;
            }
          }

          input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
          loop_ub = varargin_3->size[0] * varargin_3->size[1];
          varargin_3->size[0] = input_sizes_idx_0;
          varargin_3->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(varargin_3, loop_ub);
          u_data = varargin_3->data;
          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              e_input_sizes_idx_1 = e_tmp_data[i];
              if ((e_input_sizes_idx_1 < 0) || (e_input_sizes_idx_1 >
                   dummies_all->size[1] - 1)) {
                rtDynamicBoundsError(e_input_sizes_idx_1, 0, dummies_all->size[1]
                                     - 1, &qd_emlrtBCI);
              }

              u_data[c_i + varargin_3->size[0] * i] = dummies_all_data
                [(b_input_sizes_idx_1 + c_i) + dummies_all->size[0] *
                e_input_sizes_idx_1];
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

          if ((x->size[0] != b_input_sizes_idx_1) && ((x->size[0] != 0) &&
               (x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((input_sizes_idx_0 != b_input_sizes_idx_1) && ((input_sizes_idx_0
                != 0) && (sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            input_sizes_idx_1 = x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (!empty_non_axis_sizes && ((input_sizes_idx_0 == 0) || (sizes_idx_1
                == 0))) {
            sizes_idx_1 = 0;
          }

          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = b_input_sizes_idx_1;
          input_sizes_idx_0 = input_sizes_idx_1 + sizes_idx_1;
          b_x->size[1] = input_sizes_idx_0;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          c_x_data = b_x->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                b_input_sizes_idx_1 * i];
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                u_data[c_i + b_input_sizes_idx_1 * i];
            }
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_x->size[0];
          x->size[1] = input_sizes_idx_0;
          emxEnsureCapacity_real_T(x, loop_ub);
          b_x_data = x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            b_x_data[i] = c_x_data[i];
          }

          if (b_i == 1) {
            if (a > T) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &v_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > dummies_all->size[0])) {
                rtDynamicBoundsError((int)a, 1, dummies_all->size[0],
                                     &ff_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)a - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &gf_emlrtBCI);
              }

              loop_ub = T;
            }

            if (dummy_eq_size[0] < 1) {
              rtDynamicBoundsError(1, 1, dummy_eq_size[0], &rd_emlrtBCI);
            }

            sizes_idx_1 = 0;
            input_sizes_idx_1 = 0;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              b_b = dummy_eq_data[dummy_eq_size[0] * i];
              if (b_b) {
                sizes_idx_1++;
                f_tmp_data[input_sizes_idx_1] = (signed char)i;
                input_sizes_idx_1++;
              }
            }

            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            loop_ub = varargin_3->size[0] * varargin_3->size[1];
            varargin_3->size[0] = input_sizes_idx_0;
            varargin_3->size[1] = sizes_idx_1;
            emxEnsureCapacity_real_T(varargin_3, loop_ub);
            u_data = varargin_3->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                e_input_sizes_idx_1 = f_tmp_data[i];
                if ((e_input_sizes_idx_1 < 0) || (e_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(e_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &sd_emlrtBCI);
                }

                u_data[c_i + varargin_3->size[0] * i] = dummies_all_data
                  [(b_input_sizes_idx_1 + c_i) + dummies_all->size[0] *
                  e_input_sizes_idx_1];
              }
            }

            b_b = ((z->size[0] != 0) && (z->size[1] != 0));
            if (b_b) {
              b_input_sizes_idx_1 = z->size[0];
            } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
              b_input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              b_input_sizes_idx_1 = z->size[0];
              if (input_sizes_idx_0 > z->size[0]) {
                b_input_sizes_idx_1 = input_sizes_idx_0;
              }
            }

            if ((z->size[0] != b_input_sizes_idx_1) && ((z->size[0] != 0) &&
                 (z->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((input_sizes_idx_0 != b_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = z->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (!empty_non_axis_sizes && ((input_sizes_idx_0 == 0) ||
                 (sizes_idx_1 == 0))) {
              sizes_idx_1 = 0;
            }

            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            b_irf_diff_store->size[0] = b_input_sizes_idx_1;
            input_sizes_idx_0 = c_input_sizes_idx_1 + sizes_idx_1;
            b_irf_diff_store->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
            b_irf_diff_store_data = b_irf_diff_store->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                  z_data[c_i + b_input_sizes_idx_1 * i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * (i +
                  c_input_sizes_idx_1)] = u_data[c_i + b_input_sizes_idx_1 * i];
              }
            }

            loop_ub = z->size[0] * z->size[1];
            z->size[0] = b_irf_diff_store->size[0];
            z->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(z, loop_ub);
            z_data = z->data;
            loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
            for (i = 0; i < loop_ub; i++) {
              z_data[i] = b_irf_diff_store_data[i];
            }
          } else {
            if (a > T) {
              b_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &w_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > dummies_all->size[0])) {
                rtDynamicBoundsError((int)a, 1, dummies_all->size[0],
                                     &kf_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)a - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &lf_emlrtBCI);
              }

              input_sizes_idx_1 = T;
            }

            if (b_i > dummy_eq_size[0]) {
              rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &hf_emlrtBCI);
            }

            if (dummy_eq_size[0] < 1) {
              rtDynamicBoundsError(1, 1, dummy_eq_size[0], &if_emlrtBCI);
            }

            b_dummy_eq_size[0] = 1;
            b_dummy_eq_size[1] = dummy_eq_size[1];
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              c_dummy_eq_data[i] = !dummy_eq_data[dummy_eq_size[0] * i];
            }

            result[0] = 1;
            result[1] = dummy_eq_size[1];
            if (dummy_eq_size[1] != b_dummy_eq_size[1]) {
              rtSizeEqNDCheck(&result[0], &b_dummy_eq_size[0], &pb_emlrtECI);
            }

            sizes_idx_1 = 0;
            loop_ub = 0;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              b_b = (dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1] &&
                     c_dummy_eq_data[i]);
              c_dummy_eq_data[i] = b_b;
              if (b_b) {
                sizes_idx_1++;
                g_tmp_data[loop_ub] = (signed char)i;
                loop_ub++;
              }
            }

            input_sizes_idx_0 = input_sizes_idx_1 - b_input_sizes_idx_1;
            loop_ub = varargin_3->size[0] * varargin_3->size[1];
            varargin_3->size[0] = input_sizes_idx_0;
            varargin_3->size[1] = sizes_idx_1;
            emxEnsureCapacity_real_T(varargin_3, loop_ub);
            u_data = varargin_3->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                e_input_sizes_idx_1 = g_tmp_data[i];
                if ((e_input_sizes_idx_1 < 0) || (e_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(e_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &jf_emlrtBCI);
                }

                u_data[c_i + varargin_3->size[0] * i] = dummies_all_data
                  [(b_input_sizes_idx_1 + c_i) + dummies_all->size[0] *
                  e_input_sizes_idx_1];
              }
            }

            b_b = ((z11->size[0] != 0) && (z11->size[1] != 0));
            if (b_b) {
              input_sizes_idx_1 = z11->size[0];
            } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
              input_sizes_idx_1 = input_sizes_idx_0;
            } else {
              input_sizes_idx_1 = z11->size[0];
              if (input_sizes_idx_0 > z11->size[0]) {
                input_sizes_idx_1 = input_sizes_idx_0;
              }
            }

            if ((z11->size[0] != input_sizes_idx_1) && ((z11->size[0] != 0) &&
                 (z11->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((input_sizes_idx_0 != input_sizes_idx_1) && ((input_sizes_idx_0
                  != 0) && (sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              c_input_sizes_idx_1 = z11->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (!empty_non_axis_sizes && ((input_sizes_idx_0 == 0) ||
                 (sizes_idx_1 == 0))) {
              sizes_idx_1 = 0;
            }

            loop_ub = z->size[0] * z->size[1];
            z->size[0] = input_sizes_idx_1;
            z->size[1] = c_input_sizes_idx_1 + sizes_idx_1;
            emxEnsureCapacity_real_T(z, loop_ub);
            z_data = z->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                z_data[c_i + z->size[0] * i] = b_data[c_i + input_sizes_idx_1 *
                  i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                z_data[c_i + z->size[0] * (i + c_input_sizes_idx_1)] =
                  u_data[c_i + input_sizes_idx_1 * i];
              }
            }

            /* z11 already includes the first equation's dummies */
          }
        }

        if (h > 0.0) {
          if (p + 1.0 > d) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &u_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > c_x->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1, c_x->size[0], &df_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > c_x->size[0])) {
              rtDynamicBoundsError((int)d, 1, c_x->size[0], &ef_emlrtBCI);
            }

            loop_ub = (int)d;
          }

          if (p > d - 1.0) {
            d_input_sizes_idx_1 = 0;
            input_sizes_idx_0 = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &t_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > c_x->size[0])) {
              rtDynamicBoundsError((int)p, 1, c_x->size[0], &bf_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)p - 1;
            if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) > c_x->size[0])) {
              rtDynamicBoundsError((int)(d - 1.0), 1, c_x->size[0], &cf_emlrtBCI);
            }

            input_sizes_idx_0 = (int)(d - 1.0);
          }

          c_input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
          input_sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
          if ((c_input_sizes_idx_1 != input_sizes_idx_1) &&
              ((c_input_sizes_idx_1 != 1) && (input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1, input_sizes_idx_1,
              &lb_emlrtECI);
          }

          if (l < 1.0) {
            sizes_idx_1 = 0;
          } else {
            if (bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, bh->size[1], &ye_emlrtBCI);
            }

            if ((int)l > bh->size[1]) {
              rtDynamicBoundsError((int)l, 1, bh->size[1], &af_emlrtBCI);
            }

            sizes_idx_1 = (int)l;
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &td_emlrtBCI);
          }

          tmp_size[0] = 1;
          tmp_size[1] = sizes_idx_1;
          for (i = 0; i < sizes_idx_1; i++) {
            tmp_data[i] = bh_data[(bh->size[0] + bh->size[0] * i) - 1];
          }

          if (c_input_sizes_idx_1 == input_sizes_idx_1) {
            loop_ub = varargin_3->size[0] * varargin_3->size[1];
            varargin_3->size[0] = c_input_sizes_idx_1;
            input_sizes_idx_0 = c_x->size[1];
            varargin_3->size[1] = c_x->size[1];
            emxEnsureCapacity_real_T(varargin_3, loop_ub);
            u_data = varargin_3->data;
            for (i = 0; i < input_sizes_idx_0; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                u_data[c_i + varargin_3->size[0] * i] = x_data
                  [(b_input_sizes_idx_1 + c_i) + c_x->size[0] * i] - x_data
                  [(d_input_sizes_idx_1 + c_i) + c_x->size[0] * i];
              }
            }
          } else {
            binary_expand_op_10(varargin_3, c_x, b_input_sizes_idx_1, loop_ub,
                                d_input_sizes_idx_1, input_sizes_idx_0);
          }

          c_tmp_data.data = &tmp_data[0];
          c_tmp_data.size = &tmp_size[0];
          c_tmp_data.allocatedSize = 2;
          c_tmp_data.numDimensions = 2;
          c_tmp_data.canFreeData = false;
          d_dynamic_size_checks(varargin_3, &c_tmp_data, varargin_3->size[1],
                                sizes_idx_1);
          c_tmp_data.data = &tmp_data[0];
          c_tmp_data.size = &tmp_size[0];
          c_tmp_data.allocatedSize = 2;
          c_tmp_data.numDimensions = 2;
          c_tmp_data.canFreeData = false;
          g_mtimes(varargin_3, &c_tmp_data, b);
          b_data = b->data;
          loop_ub = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &mb_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            for (i = 0; i < loop_ub; i++) {
              y_data[i] -= b_data[i];
            }
          } else {
            b_minus(y, b);
          }

          /* subtract off level effect of MP shock to estimate change in parameter */
        }

        tslscf_fcn(y, x, z, b_i, h, b1, z11, l, k, b, u, se, c_x);
        b_data = b->data;

        /* use fitted x for Newey West correction with IV estimates */
      } else {
        if (ps == 1.0) {
          double d1;
          signed char f_input_sizes_idx_1;
          bool b_b1;
          d1 = (double)T - h;
          if (p + 1.0 > d1) {
            d_input_sizes_idx_1 = 0;
            input_sizes_idx_0 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ub_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &nh_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
              rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                   &oh_emlrtBCI);
            }

            input_sizes_idx_0 = (int)d1;
          }

          a = ((double)T - p) - h;
          if (rtIsNaN(a)) {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (a < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(a - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(a - 1.0);
            for (i = 0; i <= loop_ub; i++) {
              grp_data[i] = (double)i + 1.0;
            }
          }

          if (!(a >= 0.0)) {
            rtNonNegativeError(a, &gb_emlrtDCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &hb_emlrtDCI);
          }

          input_sizes_idx_1 = grp->size[1];
          loop_ub = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, loop_ub);
          u_data = u->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            u_data[i] = grp_data[i];
          }

          repmat(u, trend, varargin_3);
          u_data = varargin_3->data;
          input_sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
          b_b = ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            input_sizes_idx_0 = input_sizes_idx_1;
          } else if ((int)a != 0) {
            input_sizes_idx_0 = (int)a;
          } else if ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0)) {
            input_sizes_idx_0 = varargin_3->size[0];
          } else {
            if (input_sizes_idx_1 >= 0) {
              input_sizes_idx_0 = input_sizes_idx_1;
            } else {
              input_sizes_idx_0 = 0;
            }

            if ((int)a > input_sizes_idx_0) {
              input_sizes_idx_0 = (int)a;
            }

            if (varargin_3->size[0] > input_sizes_idx_0) {
              input_sizes_idx_0 = varargin_3->size[0];
            }
          }

          if ((input_sizes_idx_1 != input_sizes_idx_0) && ((input_sizes_idx_1 !=
                0) && (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)a != input_sizes_idx_0) && ((int)a != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((varargin_3->size[0] != input_sizes_idx_0) && ((varargin_3->size[0]
                != 0) && (varargin_3->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_0 == 0);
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

          if (empty_non_axis_sizes || ((varargin_3->size[0] != 0) &&
               (varargin_3->size[1] != 0))) {
            sizes_idx_1 = varargin_3->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = input_sizes_idx_1;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          grp_data = c_shock_series->data;
          for (i = 0; i < k; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              grp_data[c_i + c_shock_series->size[0] * i] = shock_series_data
                [(d_input_sizes_idx_1 + c_i) + shock_series->size[0] * i];
            }
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = input_sizes_idx_0;
          x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          b_x_data = x->data;
          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              b_x_data[c_i + x->size[0] * i] = grp_data[c_i + input_sizes_idx_0 *
                i];
            }
          }

          loop_ub = f_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              b_x_data[c_i + x->size[0] * e_input_sizes_idx_1] = 1.0;
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              b_x_data[c_i + x->size[0] * ((i + e_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = u_data[c_i + input_sizes_idx_0 * i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d1) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &tb_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &lh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d1, 1, block_exogenous_controls->size
                                     [0], &mh_emlrtBCI);
              }

              loop_ub = (int)d1;
            }

            b_b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_1 != 0) && (block_exogenous_controls->size[1]
                   != 0)) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (input_sizes_idx_1 > x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              d_input_sizes_idx_1 = x->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = input_sizes_idx_0;
            input_sizes_idx_1 = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, loop_ub);
            u_data = b_block_exogenous_controls->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                u_data[c_i + b_block_exogenous_controls->size[0] * i] =
                  block_exogenous_controls_data[(b_input_sizes_idx_1 + c_i) +
                  block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            input_sizes_idx_0 = d_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * (i + d_input_sizes_idx_1)] =
                  u_data[c_i + c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = x->size[0] * x->size[1];
            x->size[0] = b_x->size[0];
            x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(x, loop_ub);
            b_x_data = x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              b_x_data[i] = c_x_data[i];
            }

            /*  contemporaneous values of Block Exogenous controls in levels */
          }

          for (j = 1.0; j <= p_max; j++) {
            if (ld == 1.0) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                input_sizes_idx_0 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &ob_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &wg_emlrtBCI);
                }

                input_sizes_idx_0 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &xg_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              a = p - j;
              c_b = (d1 - 1.0) - j;
              if (a > c_b) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &nb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &ug_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &vg_emlrtBCI);
                }

                input_sizes_idx_1 = (int)c_b;
              }

              if (b_i > N) {
                rtDynamicBoundsError(b_i, 1, N, &gg_emlrtBCI);
              }

              d_input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              b_input_sizes_idx_1 = input_sizes_idx_1 - c_input_sizes_idx_1;
              if ((d_input_sizes_idx_1 != b_input_sizes_idx_1) &&
                  ((d_input_sizes_idx_1 != 1) && (b_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                  b_input_sizes_idx_1, &qb_emlrtECI);
              }

              if (d_input_sizes_idx_1 == b_input_sizes_idx_1) {
                loop_ub = b->size[0];
                b->size[0] = d_input_sizes_idx_1;
                emxEnsureCapacity_real_T(b, loop_ub);
                b_data = b->data;
                for (i = 0; i < d_input_sizes_idx_1; i++) {
                  b_data[i] = endogenous_variables_data[(input_sizes_idx_0 + i)
                    + endogenous_variables->size[0] * (b_i - 1)] -
                    endogenous_variables_data[(c_input_sizes_idx_1 + i) +
                    endogenous_variables->size[0] * (b_i - 1)];
                }
              } else {
                binary_expand_op_9(b, endogenous_variables, input_sizes_idx_0,
                                   loop_ub, b_i, c_input_sizes_idx_1,
                                   input_sizes_idx_1);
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
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b->size[0] != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = input_sizes_idx_0;
              b_input_sizes_idx_1 = input_sizes_idx_1 + sizes_idx_1;
              b_x->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_x, loop_ub);
              c_x_data = b_x->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                  c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                    input_sizes_idx_0 * i];
                }
              }

              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                  c_x_data[c_i + b_x->size[0] * input_sizes_idx_1] = b_data[c_i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(x, loop_ub);
              b_x_data = x->data;
              loop_ub = b_x->size[0] * b_x->size[1];
              for (i = 0; i < loop_ub; i++) {
                b_x_data[i] = c_x_data[i];
              }

              /*  for first difference of response variables */
            }

            if (b_i == 1) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                d_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &kb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &lg_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &mg_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              if (N < 2) {
                c_input_sizes_idx_1 = 0;
                input_sizes_idx_0 = 0;
              } else {
                c_input_sizes_idx_1 = 1;
                input_sizes_idx_0 = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                b_sizes_idx_1 = x_other_lags->size[0];
              } else {
                input_sizes_idx_1 = loop_ub - d_input_sizes_idx_1;
                if ((input_sizes_idx_1 != 0) && (input_sizes_idx_0 -
                     c_input_sizes_idx_1 != 0)) {
                  b_sizes_idx_1 = input_sizes_idx_1;
                } else {
                  b_sizes_idx_1 = x_other_lags->size[0];
                  if (input_sizes_idx_1 > x_other_lags->size[0]) {
                    b_sizes_idx_1 = input_sizes_idx_1;
                  }
                }
              }

              if ((x_other_lags->size[0] != b_sizes_idx_1) &&
                  ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0)))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_input_sizes_idx_1 = loop_ub - d_input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != b_sizes_idx_1) &&
                  ((b_input_sizes_idx_1 != 0) && (input_sizes_idx_0 -
                    c_input_sizes_idx_1 != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                sizes_idx_1 = x_other_lags->size[1];
              } else {
                sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_input_sizes_idx_1 != 0) &&
                   (input_sizes_idx_0 - c_input_sizes_idx_1 != 0))) {
                e_input_sizes_idx_1 = (signed char)(input_sizes_idx_0 -
                  c_input_sizes_idx_1);
              } else {
                e_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_input_sizes_idx_1;
              input_sizes_idx_0 -= c_input_sizes_idx_1;
              b_endogenous_variables->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              u_data = b_endogenous_variables->data;
              for (i = 0; i < input_sizes_idx_0; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  u_data[c_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * (c_input_sizes_idx_1 + i)];
                }
              }

              loop_ub = z11->size[0] * z11->size[1];
              z11->size[0] = b_sizes_idx_1;
              input_sizes_idx_0 = sizes_idx_1 + e_input_sizes_idx_1;
              z11->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(z11, loop_ub);
              b_data = z11->data;
              for (i = 0; i < sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
                  b_data[c_i + z11->size[0] * i] = x_other_lags_data[c_i +
                    b_sizes_idx_1 * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
                  b_data[c_i + z11->size[0] * (i + sizes_idx_1)] = u_data[c_i +
                    b_sizes_idx_1 * i];
                }
              }

              loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z11->size[0];
              x_other_lags->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x_other_lags, loop_ub);
              x_other_lags_data = x_other_lags->data;
              loop_ub = z11->size[0] * z11->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_other_lags_data[i] = b_data[i];
              }

              /*  for OCR, includes levels of all variables except OCR */
            } else {
              int b_result;
              int g_input_sizes_idx_1;
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &mb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &sg_emlrtBCI);
                }

                input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &tg_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              if (N < 1) {
                rtDynamicBoundsError(1, 1, N, &ng_emlrtBCI);
              }

              if (b_i - 1 > N) {
                rtDynamicBoundsError(b_i - 1, 1, N, &og_emlrtBCI);
              }

              if (a > c_b) {
                b_sizes_idx_1 = 0;
                d_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &lb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &qg_emlrtBCI);
                }

                b_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &rg_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)c_b;
              }

              if (b_i + 1 > N) {
                sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (b_i + 1 > N) {
                  rtDynamicBoundsError(b_i + 1, 1, N, &pg_emlrtBCI);
                }

                sizes_idx_1 = b_i;
                c_input_sizes_idx_1 = N;
              }

              b_b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
              if (b_b) {
                b_result = x_other_lags->size[0];
              } else {
                b_result = loop_ub - input_sizes_idx_1;
                if (b_result == 0) {
                  input_sizes_idx_0 = d_input_sizes_idx_1 - b_sizes_idx_1;
                  if ((input_sizes_idx_0 != 0) && (c_input_sizes_idx_1 -
                       sizes_idx_1 != 0)) {
                    b_result = input_sizes_idx_0;
                  } else {
                    b_result = x_other_lags->size[0];
                    if (x_other_lags->size[0] < 0) {
                      b_result = loop_ub - input_sizes_idx_1;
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

              b_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
              if ((b_input_sizes_idx_1 != b_result) && (b_input_sizes_idx_1 != 0))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              d_input_sizes_idx_1 -= b_sizes_idx_1;
              if ((d_input_sizes_idx_1 != b_result) && ((d_input_sizes_idx_1 !=
                    0) && (c_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_result == 0);
              if (empty_non_axis_sizes || b_b) {
                g_input_sizes_idx_1 = x_other_lags->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
                e_input_sizes_idx_1 = (signed char)(b_i - 1);
              } else {
                e_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((d_input_sizes_idx_1 != 0) &&
                   (c_input_sizes_idx_1 - sizes_idx_1 != 0))) {
                f_input_sizes_idx_1 = (signed char)(c_input_sizes_idx_1 -
                  sizes_idx_1);
              } else {
                f_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_input_sizes_idx_1;
              b_endogenous_variables->size[1] = b_i - 1;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              u_data = b_endogenous_variables->data;
              for (i = 0; i <= b_i - 2; i++) {
                for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
                  u_data[c_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(input_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * i];
                }
              }

              loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = d_input_sizes_idx_1;
              input_sizes_idx_0 = c_input_sizes_idx_1 - sizes_idx_1;
              b_irf_diff_store->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (i = 0; i < input_sizes_idx_0; i++) {
                for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
                  b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                    endogenous_variables_data[(b_sizes_idx_1 + c_i) +
                    endogenous_variables->size[0] * (sizes_idx_1 + i)];
                }
              }

              loop_ub = z11->size[0] * z11->size[1];
              z11->size[0] = b_result;
              b_input_sizes_idx_1 = (g_input_sizes_idx_1 + e_input_sizes_idx_1)
                + f_input_sizes_idx_1;
              z11->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(z11, loop_ub);
              b_data = z11->data;
              for (i = 0; i < g_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < b_result; c_i++) {
                  b_data[c_i + z11->size[0] * i] = x_other_lags_data[c_i +
                    b_result * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < b_result; c_i++) {
                  b_data[c_i + z11->size[0] * (i + g_input_sizes_idx_1)] =
                    u_data[c_i + b_result * i];
                }
              }

              loop_ub = f_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < b_result; c_i++) {
                  b_data[c_i + z11->size[0] * ((i + g_input_sizes_idx_1) +
                    e_input_sizes_idx_1)] = b_irf_diff_store_data[c_i + b_result
                    * i];
                }
              }

              loop_ub = x_other_lags->size[0] * x_other_lags->size[1];
              x_other_lags->size[0] = z11->size[0];
              x_other_lags->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(x_other_lags, loop_ub);
              x_other_lags_data = x_other_lags->data;
              loop_ub = z11->size[0] * z11->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_other_lags_data[i] = b_data[i];
              }

              /*  includes levels of all variables except the response variable (other than OCR) */
            }

            if (b_b1) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &jb_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)a, 1, block_exogenous_controls->
                                       size[0], &jg_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > block_exogenous_controls->
                                       size[0])) {
                  rtDynamicBoundsError((int)c_b, 1,
                                       block_exogenous_controls->size[0],
                                       &kg_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                c_input_sizes_idx_1 = x->size[0];
              } else {
                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                     [1] != 0)) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                } else {
                  c_input_sizes_idx_1 = x->size[0];
                  if (input_sizes_idx_1 > x->size[0]) {
                    c_input_sizes_idx_1 = input_sizes_idx_1;
                  }
                }
              }

              if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                  ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              input_sizes_idx_1 = block_exogenous_controls->size[1];
              b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                  b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                    block_exogenous_controls_data[(b_input_sizes_idx_1 + c_i) +
                    block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = c_input_sizes_idx_1;
              input_sizes_idx_0 = d_input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, loop_ub);
              c_x_data = b_x->data;
              for (i = 0; i < d_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * (i + d_input_sizes_idx_1)] =
                    b_irf_diff_store_data[c_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x, loop_ub);
              b_x_data = x->data;
              loop_ub = b_x->size[0] * b_x->size[1];
              for (i = 0; i < loop_ub; i++) {
                b_x_data[i] = c_x_data[i];
              }

              /* lags of Block Exogenous controls */
            }

            if (leads == 1.0) {
              a = (p + 1.0) - j;
              c_b = d1 - j;
              if (a > c_b) {
                input_sizes_idx_0 = 0;
                loop_ub = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &ib_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                  rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                       &hg_emlrtBCI);
                }

                input_sizes_idx_0 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                  rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                       &ig_emlrtBCI);
                }

                loop_ub = (int)c_b;
              }

              b_b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b_b) {
                c_input_sizes_idx_1 = x->size[0];
              } else {
                input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
                if ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                } else {
                  c_input_sizes_idx_1 = x->size[0];
                  if (input_sizes_idx_1 > x->size[0]) {
                    c_input_sizes_idx_1 = input_sizes_idx_1;
                  }
                }
              }

              if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((input_sizes_idx_1 != c_input_sizes_idx_1) &&
                  ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                   (shock_series->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_1;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (i = 0; i < k; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                    shock_series_data[(input_sizes_idx_0 + c_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = c_input_sizes_idx_1;
              input_sizes_idx_0 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, loop_ub);
              c_x_data = b_x->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * (i + b_input_sizes_idx_1)] =
                    b_irf_diff_store_data[c_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = x->size[0] * x->size[1];
              x->size[0] = b_x->size[0];
              x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(x, loop_ub);
              b_x_data = x->data;
              loop_ub = b_x->size[0] * b_x->size[1];
              for (i = 0; i < loop_ub; i++) {
                b_x_data[i] = c_x_data[i];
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
            d_input_sizes_idx_1 = x->size[1];
          } else {
            d_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
               (x_other_lags->size[1] != 0))) {
            b_input_sizes_idx_1 = x_other_lags->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = input_sizes_idx_0;
          input_sizes_idx_1 = d_input_sizes_idx_1 + b_input_sizes_idx_1;
          b_x->size[1] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          c_x_data = b_x->data;
          for (i = 0; i < d_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              c_x_data[c_i + b_x->size[0] * i] = b_x_data[c_i +
                input_sizes_idx_0 * i];
            }
          }

          for (i = 0; i < b_input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              c_x_data[c_i + b_x->size[0] * (i + d_input_sizes_idx_1)] =
                x_other_lags_data[c_i + input_sizes_idx_0 * i];
            }
          }

          loop_ub = c_x->size[0] * c_x->size[1];
          c_x->size[0] = b_x->size[0];
          c_x->size[1] = input_sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, loop_ub);
          x_data = c_x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = c_x_data[i];
          }

          x_other_lags->size[0] = 0;
          x_other_lags->size[1] = 0;
        } else {
          double d;
          int b_result;
          int d_loop_ub;
          int g_input_sizes_idx_1;
          signed char f_input_sizes_idx_1;
          bool b_b1;
          d = (double)T - h;
          if (p + 1.0 > d) {
            d_input_sizes_idx_1 = 0;
            input_sizes_idx_0 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ic_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &qi_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)d < 1) || ((int)d > shock_series->size[0])) {
              rtDynamicBoundsError((int)d, 1, shock_series->size[0],
                                   &ri_emlrtBCI);
            }

            input_sizes_idx_0 = (int)d;
          }

          a = ((double)T - p) - h;
          if (rtIsNaN(a)) {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            grp_data[0] = rtNaN;
          } else if (a < 1.0) {
            grp->size[0] = 1;
            grp->size[1] = 0;
          } else {
            loop_ub = grp->size[0] * grp->size[1];
            grp->size[0] = 1;
            grp->size[1] = (int)(a - 1.0) + 1;
            emxEnsureCapacity_real_T(grp, loop_ub);
            grp_data = grp->data;
            loop_ub = (int)(a - 1.0);
            for (i = 0; i <= loop_ub; i++) {
              grp_data[i] = (double)i + 1.0;
            }
          }

          if (!(a >= 0.0)) {
            rtNonNegativeError(a, &vb_emlrtDCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &wb_emlrtDCI);
          }

          input_sizes_idx_1 = grp->size[1];
          loop_ub = u->size[0];
          u->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(u, loop_ub);
          u_data = u->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            u_data[i] = grp_data[i];
          }

          repmat(u, trend, varargin_3);
          u_data = varargin_3->data;
          input_sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
          b_b = ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0));
          if (b_b) {
            input_sizes_idx_0 = input_sizes_idx_1;
          } else if ((int)a != 0) {
            input_sizes_idx_0 = (int)a;
          } else if ((varargin_3->size[0] != 0) && (varargin_3->size[1] != 0)) {
            input_sizes_idx_0 = varargin_3->size[0];
          } else {
            if (input_sizes_idx_1 >= 0) {
              input_sizes_idx_0 = input_sizes_idx_1;
            } else {
              input_sizes_idx_0 = 0;
            }

            if ((int)a > input_sizes_idx_0) {
              input_sizes_idx_0 = (int)a;
            }

            if (varargin_3->size[0] > input_sizes_idx_0) {
              input_sizes_idx_0 = varargin_3->size[0];
            }
          }

          if ((input_sizes_idx_1 != input_sizes_idx_0) && ((input_sizes_idx_1 !=
                0) && (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)a != input_sizes_idx_0) && ((int)a != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((varargin_3->size[0] != input_sizes_idx_0) && ((varargin_3->size[0]
                != 0) && (varargin_3->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_0 == 0);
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

          if (empty_non_axis_sizes || ((varargin_3->size[0] != 0) &&
               (varargin_3->size[1] != 0))) {
            sizes_idx_1 = varargin_3->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = input_sizes_idx_1;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          grp_data = c_shock_series->data;
          for (i = 0; i < k; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              grp_data[c_i + c_shock_series->size[0] * i] = shock_series_data
                [(d_input_sizes_idx_1 + c_i) + shock_series->size[0] * i];
            }
          }

          loop_ub = c_x->size[0] * c_x->size[1];
          c_x->size[0] = input_sizes_idx_0;
          c_x->size[1] = (e_input_sizes_idx_1 + f_input_sizes_idx_1) +
            sizes_idx_1;
          emxEnsureCapacity_real_T(c_x, loop_ub);
          x_data = c_x->data;
          loop_ub = e_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              x_data[c_i + c_x->size[0] * i] = grp_data[c_i + input_sizes_idx_0 *
                i];
            }
          }

          loop_ub = f_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              x_data[c_i + c_x->size[0] * e_input_sizes_idx_1] = 1.0;
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              x_data[c_i + c_x->size[0] * ((i + e_input_sizes_idx_1) +
                f_input_sizes_idx_1)] = u_data[c_i + input_sizes_idx_0 * i];
            }
          }

          /* mp shock, constant, time trend@ */
          b_b1 = !isequal(block_exogenous_controls);
          if (b_b1) {
            if (p + 1.0 > d) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &hc_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     block_exogenous_controls->size[0],
                                     &oi_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
              {
                rtDynamicBoundsError((int)d, 1, block_exogenous_controls->size[0],
                                     &pi_emlrtBCI);
              }

              loop_ub = (int)d;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_1 != 0) && (block_exogenous_controls->size[1]
                   != 0)) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_1 > c_x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }

            if ((c_x->size[0] != c_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
            if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                  != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              input_sizes_idx_1 = c_x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                 (block_exogenous_controls->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)block_exogenous_controls->size
                [1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = b_block_exogenous_controls->size[0] *
              b_block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[0] = input_sizes_idx_0;
            d_loop_ub = block_exogenous_controls->size[1];
            b_block_exogenous_controls->size[1] = block_exogenous_controls->
              size[1];
            emxEnsureCapacity_real_T(b_block_exogenous_controls, loop_ub);
            u_data = b_block_exogenous_controls->data;
            for (i = 0; i < d_loop_ub; i++) {
              for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                u_data[c_i + b_block_exogenous_controls->size[0] * i] =
                  block_exogenous_controls_data[(b_input_sizes_idx_1 + c_i) +
                  block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            b_result = input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                  u_data[c_i + c_input_sizes_idx_1 * i];
              }
            }

            g_input_sizes_idx_1 = b_x->size[0];
            loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = b_result;
            emxEnsureCapacity_real_T(c_x, loop_ub);
            x_data = c_x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = c_x_data[i];
            }

            if (ld == 1.0) {
              if (p + 1.0 > d) {
                input_sizes_idx_0 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &gc_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &mi_emlrtBCI);
                }

                input_sizes_idx_0 = (int)(p + 1.0) - 1;
                if (((int)d < 1) || ((int)d > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d, 1, block_exogenous_controls->
                                       size[0], &ni_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)d;
              }

              if (p > d - 1.0) {
                d_input_sizes_idx_1 = 0;
                c_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &fc_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1, block_exogenous_controls->
                                       size[0], &ki_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)p - 1;
                if (((int)(d - 1.0) < 1) || ((int)(d - 1.0) >
                     block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(d - 1.0), 1,
                                       block_exogenous_controls->size[0],
                                       &li_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)(d - 1.0);
              }

              sizes_idx_1 = b_input_sizes_idx_1 - input_sizes_idx_0;
              input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                  &sb_emlrtECI);
              }

              a = (double)(c_x->size[1] - block_exogenous_controls->size[1]) +
                1.0;
              if (a > c_x->size[1]) {
                b_sizes_idx_1 = 0;
                b_result = 0;
              } else {
                loop_ub = (int)a;
                if ((a < 1.0) || (loop_ub > b_result)) {
                  rtDynamicBoundsError(loop_ub, 1, b_result, &ii_emlrtBCI);
                }

                b_sizes_idx_1 = loop_ub - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &ji_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = r->size[0] * r->size[1];
                r->size[0] = sizes_idx_1;
                r->size[1] = block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r, loop_ub);
                u_data = r->data;
                for (i = 0; i < d_loop_ub; i++) {
                  for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                    u_data[c_i + r->size[0] * i] =
                      block_exogenous_controls_data[(input_sizes_idx_0 + c_i) +
                      block_exogenous_controls->size[0] * i] -
                      block_exogenous_controls_data[(d_input_sizes_idx_1 + c_i)
                      + block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_10(r, block_exogenous_controls,
                                    input_sizes_idx_0, b_input_sizes_idx_1,
                                    d_input_sizes_idx_1, c_input_sizes_idx_1);
                u_data = r->data;
              }

              result[0] = b_x->size[0];
              loop_ub = b_result - b_sizes_idx_1;
              result[1] = loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &r->size[0], 2, &tb_emlrtECI);
              result[0] = b_x->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                  x_data[c_i + c_x->size[0] * (b_sizes_idx_1 + i)] = u_data[c_i
                    + result[0] * i];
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
              input_sizes_idx_0 = 0;
              loop_ub = 0;
            } else {
              if (d1 != (int)floor(d1)) {
                rtIntegerError(d1, &ec_emlrtDCI);
              }

              if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                     &gi_emlrtBCI);
              }

              input_sizes_idx_0 = (int)d1 - 1;
              if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0])) {
                rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                     &hi_emlrtBCI);
              }

              loop_ub = (int)d2;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((input_sizes_idx_1 != 0) && (endogenous_variables->size[1] !=
                   0)) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_1 > c_x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }

            if ((c_x->size[0] != c_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
            if ((input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_1 != 0) && (endogenous_variables->size[1] != 0)))
            {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = c_x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                 (endogenous_variables->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = b_endogenous_variables->size[0] *
              b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = input_sizes_idx_1;
            b_endogenous_variables->size[1] = N;
            emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
            u_data = b_endogenous_variables->data;
            for (i = 0; i < N; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                u_data[c_i + b_endogenous_variables->size[0] * i] =
                  endogenous_variables_data[(input_sizes_idx_0 + c_i) +
                  endogenous_variables->size[0] * i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            b_result = b_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = b_result;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * (i + b_input_sizes_idx_1)] =
                  u_data[c_i + c_input_sizes_idx_1 * i];
              }
            }

            g_input_sizes_idx_1 = b_x->size[0];
            loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = b_result;
            emxEnsureCapacity_real_T(c_x, loop_ub);
            x_data = c_x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = c_x_data[i];
            }

            /* lags of output, inflation, and OCR */
            if (ld == 1.0) {
              if (d1 > d2) {
                d_input_sizes_idx_1 = 0;
                input_sizes_idx_0 = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &dc_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1, endogenous_variables->size[0],
                                       &ei_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1, endogenous_variables->size[0],
                                       &fi_emlrtBCI);
                }

                input_sizes_idx_0 = (int)d2;
              }

              a = p - j;
              c_b = (d - 1.0) - j;
              if (a > c_b) {
                c_input_sizes_idx_1 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (a != (int)floor(a)) {
                  rtIntegerError(a, &cc_emlrtDCI);
                }

                if (((int)a < 1) || ((int)a > endogenous_variables->size[0])) {
                  rtDynamicBoundsError((int)a, 1, endogenous_variables->size[0],
                                       &ci_emlrtBCI);
                }

                c_input_sizes_idx_1 = (int)a - 1;
                if (((int)c_b < 1) || ((int)c_b > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)c_b, 1, endogenous_variables->size[0],
                                       &di_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)c_b;
              }

              sizes_idx_1 = input_sizes_idx_0 - d_input_sizes_idx_1;
              input_sizes_idx_1 = b_input_sizes_idx_1 - c_input_sizes_idx_1;
              if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                   (input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                  &ub_emlrtECI);
              }

              loop_ub = (c_x->size[1] - N) + 1;
              if (loop_ub > c_x->size[1]) {
                b_sizes_idx_1 = 0;
                b_result = 0;
              } else {
                if ((loop_ub < 1) || (loop_ub > b_result)) {
                  rtDynamicBoundsError(loop_ub, 1, b_result, &ai_emlrtBCI);
                }

                b_sizes_idx_1 = loop_ub - 1;
                if (b_result < 1) {
                  rtDynamicBoundsError(b_result, 1, b_result, &bi_emlrtBCI);
                }
              }

              if (sizes_idx_1 == input_sizes_idx_1) {
                loop_ub = varargin_3->size[0] * varargin_3->size[1];
                varargin_3->size[0] = sizes_idx_1;
                varargin_3->size[1] = N;
                emxEnsureCapacity_real_T(varargin_3, loop_ub);
                u_data = varargin_3->data;
                for (i = 0; i < N; i++) {
                  for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                    u_data[c_i + varargin_3->size[0] * i] =
                      endogenous_variables_data[(d_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * i] -
                      endogenous_variables_data[(c_input_sizes_idx_1 + c_i) +
                      endogenous_variables->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_10(varargin_3, endogenous_variables,
                                    d_input_sizes_idx_1, input_sizes_idx_0,
                                    c_input_sizes_idx_1, b_input_sizes_idx_1);
                u_data = varargin_3->data;
              }

              result[0] = b_x->size[0];
              loop_ub = b_result - b_sizes_idx_1;
              result[1] = loop_ub;
              rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                   &vb_emlrtECI);
              result[0] = b_x->size[0];
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                  x_data[c_i + c_x->size[0] * (b_sizes_idx_1 + i)] = u_data[c_i
                    + result[0] * i];
                }
              }
            }

            if (b_b1) {
              if (d1 > d2) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &bc_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d1, 1,
                                       block_exogenous_controls->size[0],
                                       &xh_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)d2, 1,
                                       block_exogenous_controls->size[0],
                                       &yh_emlrtBCI);
                }

                loop_ub = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                c_input_sizes_idx_1 = b_x->size[0];
              } else {
                input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
                if ((input_sizes_idx_1 != 0) && (block_exogenous_controls->size
                     [1] != 0)) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                } else {
                  c_input_sizes_idx_1 = b_x->size[0];
                  if (input_sizes_idx_1 > b_x->size[0]) {
                    c_input_sizes_idx_1 = input_sizes_idx_1;
                  }
                }
              }

              if ((c_x->size[0] != c_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_0 = loop_ub - b_input_sizes_idx_1;
              if ((input_sizes_idx_0 != c_input_sizes_idx_1) &&
                  ((input_sizes_idx_0 != 0) && (block_exogenous_controls->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                input_sizes_idx_1 = c_x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_0 != 0) &&
                   (block_exogenous_controls->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)
                  block_exogenous_controls->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_0;
              d_loop_ub = block_exogenous_controls->size[1];
              b_irf_diff_store->size[1] = block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (i = 0; i < d_loop_ub; i++) {
                for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
                  b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                    block_exogenous_controls_data[(b_input_sizes_idx_1 + c_i) +
                    block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = c_input_sizes_idx_1;
              b_result = input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = b_result;
              emxEnsureCapacity_real_T(b_x, loop_ub);
              c_x_data = b_x->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                    b_irf_diff_store_data[c_i + c_input_sizes_idx_1 * i];
                }
              }

              g_input_sizes_idx_1 = b_x->size[0];
              loop_ub = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = b_result;
              emxEnsureCapacity_real_T(c_x, loop_ub);
              x_data = c_x->data;
              loop_ub = b_x->size[0] * b_x->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = c_x_data[i];
              }

              if (ld == 1.0) {
                if (d1 > d2) {
                  input_sizes_idx_0 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (d1 != (int)floor(d1)) {
                    rtIntegerError(d1, &ac_emlrtDCI);
                  }

                  if (((int)d1 < 1) || ((int)d1 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d1, 1,
                                         block_exogenous_controls->size[0],
                                         &vh_emlrtBCI);
                  }

                  input_sizes_idx_0 = (int)d1 - 1;
                  if (((int)d2 < 1) || ((int)d2 > block_exogenous_controls->
                                        size[0])) {
                    rtDynamicBoundsError((int)d2, 1,
                                         block_exogenous_controls->size[0],
                                         &wh_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)d2;
                }

                a = p - j;
                c_b = (d - 1.0) - j;
                if (a > c_b) {
                  d_input_sizes_idx_1 = 0;
                  c_input_sizes_idx_1 = 0;
                } else {
                  if (a != (int)floor(a)) {
                    rtIntegerError(a, &yb_emlrtDCI);
                  }

                  if (((int)a < 1) || ((int)a > block_exogenous_controls->size[0]))
                  {
                    rtDynamicBoundsError((int)a, 1,
                                         block_exogenous_controls->size[0],
                                         &th_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)a - 1;
                  if (((int)c_b < 1) || ((int)c_b >
                                         block_exogenous_controls->size[0])) {
                    rtDynamicBoundsError((int)c_b, 1,
                                         block_exogenous_controls->size[0],
                                         &uh_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)c_b;
                }

                sizes_idx_1 = b_input_sizes_idx_1 - input_sizes_idx_0;
                input_sizes_idx_1 = c_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((sizes_idx_1 != input_sizes_idx_1) && ((sizes_idx_1 != 1) &&
                     (input_sizes_idx_1 != 1))) {
                  emlrtDimSizeImpxCheckR2021b(sizes_idx_1, input_sizes_idx_1,
                    &wb_emlrtECI);
                }

                a = (double)(c_x->size[1] - block_exogenous_controls->size[1]) +
                  1.0;
                if (a > c_x->size[1]) {
                  b_sizes_idx_1 = 0;
                  b_result = 0;
                } else {
                  loop_ub = (int)a;
                  if ((a < 1.0) || (loop_ub > b_result)) {
                    rtDynamicBoundsError(loop_ub, 1, b_result, &rh_emlrtBCI);
                  }

                  b_sizes_idx_1 = loop_ub - 1;
                  if (b_result < 1) {
                    rtDynamicBoundsError(b_result, 1, b_result, &sh_emlrtBCI);
                  }
                }

                if (sizes_idx_1 == input_sizes_idx_1) {
                  loop_ub = varargin_3->size[0] * varargin_3->size[1];
                  varargin_3->size[0] = sizes_idx_1;
                  varargin_3->size[1] = block_exogenous_controls->size[1];
                  emxEnsureCapacity_real_T(varargin_3, loop_ub);
                  u_data = varargin_3->data;
                  for (i = 0; i < d_loop_ub; i++) {
                    for (c_i = 0; c_i < sizes_idx_1; c_i++) {
                      u_data[c_i + varargin_3->size[0] * i] =
                        block_exogenous_controls_data[(input_sizes_idx_0 + c_i)
                        + block_exogenous_controls->size[0] * i] -
                        block_exogenous_controls_data[(d_input_sizes_idx_1 + c_i)
                        + block_exogenous_controls->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_10(varargin_3, block_exogenous_controls,
                                      input_sizes_idx_0, b_input_sizes_idx_1,
                                      d_input_sizes_idx_1, c_input_sizes_idx_1);
                  u_data = varargin_3->data;
                }

                result[0] = b_x->size[0];
                loop_ub = b_result - b_sizes_idx_1;
                result[1] = loop_ub;
                rtSubAssignSizeCheck(&result[0], 2, &varargin_3->size[0], 2,
                                     &xb_emlrtECI);
                result[0] = b_x->size[0];
                for (i = 0; i < loop_ub; i++) {
                  for (c_i = 0; c_i < g_input_sizes_idx_1; c_i++) {
                    x_data[c_i + c_x->size[0] * (b_sizes_idx_1 + i)] =
                      u_data[c_i + result[0] * i];
                  }
                }
              }
            }

            if (leads == 1.0) {
              if (d1 > d2) {
                input_sizes_idx_0 = 0;
                loop_ub = 0;
              } else {
                if (d1 != (int)floor(d1)) {
                  rtIntegerError(d1, &xb_emlrtDCI);
                }

                if (((int)d1 < 1) || ((int)d1 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d1, 1, shock_series->size[0],
                                       &ph_emlrtBCI);
                }

                input_sizes_idx_0 = (int)d1 - 1;
                if (((int)d2 < 1) || ((int)d2 > shock_series->size[0])) {
                  rtDynamicBoundsError((int)d2, 1, shock_series->size[0],
                                       &qh_emlrtBCI);
                }

                loop_ub = (int)d2;
              }

              b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
              if (b_b) {
                c_input_sizes_idx_1 = c_x->size[0];
              } else {
                input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
                if ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                } else {
                  c_input_sizes_idx_1 = c_x->size[0];
                  if (input_sizes_idx_1 > c_x->size[0]) {
                    c_input_sizes_idx_1 = input_sizes_idx_1;
                  }
                }
              }

              if ((c_x->size[0] != c_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                   (c_x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((input_sizes_idx_1 != c_input_sizes_idx_1) &&
                  ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b_b) {
                b_input_sizes_idx_1 = c_x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                   (shock_series->size[1] != 0))) {
                e_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                e_input_sizes_idx_1 = 0;
              }

              loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
              b_irf_diff_store->size[0] = input_sizes_idx_1;
              b_irf_diff_store->size[1] = k;
              emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
              b_irf_diff_store_data = b_irf_diff_store->data;
              for (i = 0; i < k; i++) {
                for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                  b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
                    shock_series_data[(input_sizes_idx_0 + c_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = b_x->size[0] * b_x->size[1];
              b_x->size[0] = c_input_sizes_idx_1;
              input_sizes_idx_0 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
              b_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(b_x, loop_ub);
              c_x_data = b_x->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = e_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                  c_x_data[c_i + b_x->size[0] * (i + b_input_sizes_idx_1)] =
                    b_irf_diff_store_data[c_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = c_x->size[0] * c_x->size[1];
              c_x->size[0] = b_x->size[0];
              c_x->size[1] = input_sizes_idx_0;
              emxEnsureCapacity_real_T(c_x, loop_ub);
              x_data = c_x->data;
              loop_ub = b_x->size[0] * b_x->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_data[i] = c_x_data[i];
              }
            }
          }
        }

        if (leads == 1.0) {
          for (j = 1.0; j <= fmin(p_max, h); j++) {
            a = (p + 1.0) + j;
            c_b = ((double)T - h) + j;
            if (a > c_b) {
              input_sizes_idx_0 = 0;
              loop_ub = 0;
            } else {
              if (a != (int)floor(a)) {
                rtIntegerError(a, &pb_emlrtDCI);
              }

              if (((int)a < 1) || ((int)a > shock_series->size[0])) {
                rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                     &yg_emlrtBCI);
              }

              input_sizes_idx_0 = (int)a - 1;
              if (c_b != (int)c_b) {
                rtIntegerError(c_b, &qb_emlrtDCI);
              }

              if (((int)c_b < 1) || ((int)c_b > shock_series->size[0])) {
                rtDynamicBoundsError((int)c_b, 1, shock_series->size[0],
                                     &ah_emlrtBCI);
              }

              loop_ub = (int)c_b;
            }

            b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
            if (b_b) {
              c_input_sizes_idx_1 = c_x->size[0];
            } else {
              input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
              if ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0)) {
                c_input_sizes_idx_1 = input_sizes_idx_1;
              } else {
                c_input_sizes_idx_1 = c_x->size[0];
                if (input_sizes_idx_1 > c_x->size[0]) {
                  c_input_sizes_idx_1 = input_sizes_idx_1;
                }
              }
            }

            if ((c_x->size[0] != c_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
                 (c_x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
            if ((input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((input_sizes_idx_1 != 0) && (shock_series->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b_b) {
              b_input_sizes_idx_1 = c_x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((input_sizes_idx_1 != 0) &&
                 (shock_series->size[1] != 0))) {
              e_input_sizes_idx_1 = (signed char)shock_series->size[1];
            } else {
              e_input_sizes_idx_1 = 0;
            }

            loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
            c_shock_series->size[0] = input_sizes_idx_1;
            c_shock_series->size[1] = k;
            emxEnsureCapacity_real_T(c_shock_series, loop_ub);
            grp_data = c_shock_series->data;
            for (i = 0; i < k; i++) {
              for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
                grp_data[c_i + c_shock_series->size[0] * i] = shock_series_data
                  [(input_sizes_idx_0 + c_i) + shock_series->size[0] * i];
              }
            }

            loop_ub = b_x->size[0] * b_x->size[1];
            b_x->size[0] = c_input_sizes_idx_1;
            input_sizes_idx_0 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
            b_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(b_x, loop_ub);
            c_x_data = b_x->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = e_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (c_i = 0; c_i < c_input_sizes_idx_1; c_i++) {
                c_x_data[c_i + b_x->size[0] * (i + b_input_sizes_idx_1)] =
                  grp_data[c_i + c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = c_x->size[0] * c_x->size[1];
            c_x->size[0] = b_x->size[0];
            c_x->size[1] = input_sizes_idx_0;
            emxEnsureCapacity_real_T(c_x, loop_ub);
            x_data = c_x->data;
            loop_ub = b_x->size[0] * b_x->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_data[i] = c_x_data[i];
            }

            /* leads of MP shocks */
          }
        }

        if (b_i > b_loop_ub) {
          rtDynamicBoundsError(b_i, 1, b_loop_ub, &bh_emlrtBCI);
        }

        if (has_dummies_data[b_i - 1]) {
          a = (p + 1.0) + h;
          if (a > T) {
            d_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (a != (int)floor(a)) {
              rtIntegerError(a, &sb_emlrtDCI);
            }

            if (((int)a < 1) || ((int)a > dummies_all->size[0])) {
              rtDynamicBoundsError((int)a, 1, dummies_all->size[0], &jh_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)a - 1;
            if ((T < 1) || (T > dummies_all->size[0])) {
              rtDynamicBoundsError(T, 1, dummies_all->size[0], &kh_emlrtBCI);
            }

            loop_ub = T;
          }

          if (b_i > dummy_eq_size[0]) {
            rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &ch_emlrtBCI);
          }

          input_sizes_idx_1 = dummy_eq_size[1];
          sizes_idx_1 = 0;
          b_input_sizes_idx_1 = 0;
          for (i = 0; i < input_sizes_idx_1; i++) {
            b_b = dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1];
            if (b_b) {
              sizes_idx_1++;
              b_tmp_data[b_input_sizes_idx_1] = (signed char)i;
              b_input_sizes_idx_1++;
            }
          }

          input_sizes_idx_0 = loop_ub - d_input_sizes_idx_1;
          loop_ub = varargin_3->size[0] * varargin_3->size[1];
          varargin_3->size[0] = input_sizes_idx_0;
          varargin_3->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(varargin_3, loop_ub);
          u_data = varargin_3->data;
          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
              e_input_sizes_idx_1 = b_tmp_data[i];
              if ((e_input_sizes_idx_1 < 0) || (e_input_sizes_idx_1 >
                   dummies_all->size[1] - 1)) {
                rtDynamicBoundsError(e_input_sizes_idx_1, 0, dummies_all->size[1]
                                     - 1, &dh_emlrtBCI);
              }

              u_data[c_i + varargin_3->size[0] * i] = dummies_all_data
                [(d_input_sizes_idx_1 + c_i) + dummies_all->size[0] *
                e_input_sizes_idx_1];
            }
          }

          b_b = ((c_x->size[0] != 0) && (c_x->size[1] != 0));
          if (b_b) {
            b_input_sizes_idx_1 = c_x->size[0];
          } else if ((input_sizes_idx_0 != 0) && (sizes_idx_1 != 0)) {
            b_input_sizes_idx_1 = input_sizes_idx_0;
          } else {
            b_input_sizes_idx_1 = c_x->size[0];
            if (input_sizes_idx_0 > c_x->size[0]) {
              b_input_sizes_idx_1 = input_sizes_idx_0;
            }
          }

          if ((c_x->size[0] != b_input_sizes_idx_1) && ((c_x->size[0] != 0) &&
               (c_x->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((input_sizes_idx_0 != b_input_sizes_idx_1) && ((input_sizes_idx_0
                != 0) && (sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b_b) {
            input_sizes_idx_1 = c_x->size[1];
          } else {
            input_sizes_idx_1 = 0;
          }

          if (!empty_non_axis_sizes && ((input_sizes_idx_0 == 0) || (sizes_idx_1
                == 0))) {
            sizes_idx_1 = 0;
          }

          loop_ub = b_x->size[0] * b_x->size[1];
          b_x->size[0] = b_input_sizes_idx_1;
          input_sizes_idx_0 = input_sizes_idx_1 + sizes_idx_1;
          b_x->size[1] = input_sizes_idx_0;
          emxEnsureCapacity_real_T(b_x, loop_ub);
          c_x_data = b_x->data;
          for (i = 0; i < input_sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * i] = x_data[c_i +
                b_input_sizes_idx_1 * i];
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
              c_x_data[c_i + b_x->size[0] * (i + input_sizes_idx_1)] =
                u_data[c_i + b_input_sizes_idx_1 * i];
            }
          }

          loop_ub = c_x->size[0] * c_x->size[1];
          c_x->size[0] = b_x->size[0];
          c_x->size[1] = input_sizes_idx_0;
          emxEnsureCapacity_real_T(c_x, loop_ub);
          x_data = c_x->data;
          loop_ub = b_x->size[0] * b_x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = c_x_data[i];
          }
        }

        if (h > 0.0) {
          a = (double)T - h;
          if (p + 1.0 > a) {
            input_sizes_idx_0 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &rb_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &hh_emlrtBCI);
            }

            input_sizes_idx_0 = (int)(p + 1.0) - 1;
            if (((int)a < 1) || ((int)a > shock_series->size[0])) {
              rtDynamicBoundsError((int)a, 1, shock_series->size[0],
                                   &ih_emlrtBCI);
            }

            loop_ub = (int)a;
          }

          if (k < 1) {
            b_input_sizes_idx_1 = 0;
          } else {
            if (bh->size[1] < 1) {
              rtDynamicBoundsError(1, 1, bh->size[1], &fh_emlrtBCI);
            }

            if (k > bh->size[1]) {
              rtDynamicBoundsError(k, 1, bh->size[1], &gh_emlrtBCI);
            }

            b_input_sizes_idx_1 = k;
          }

          if (bh->size[0] < 1) {
            rtDynamicBoundsError(bh->size[0], 1, bh->size[0], &eh_emlrtBCI);
          }

          tmp_size[0] = 1;
          tmp_size[1] = b_input_sizes_idx_1;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            tmp_data[i] = bh_data[(bh->size[0] + bh->size[0] * i) - 1];
          }

          input_sizes_idx_1 = loop_ub - input_sizes_idx_0;
          loop_ub = varargin_3->size[0] * varargin_3->size[1];
          varargin_3->size[0] = input_sizes_idx_1;
          varargin_3->size[1] = k;
          emxEnsureCapacity_real_T(varargin_3, loop_ub);
          u_data = varargin_3->data;
          for (i = 0; i < k; i++) {
            for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
              u_data[c_i + varargin_3->size[0] * i] = shock_series_data
                [(input_sizes_idx_0 + c_i) + shock_series->size[0] * i];
            }
          }

          c_tmp_data.data = &tmp_data[0];
          c_tmp_data.size = &tmp_size[0];
          c_tmp_data.allocatedSize = 2;
          c_tmp_data.numDimensions = 2;
          c_tmp_data.canFreeData = false;
          d_dynamic_size_checks(varargin_3, &c_tmp_data, shock_series->size[1],
                                b_input_sizes_idx_1);
          c_tmp_data.data = &tmp_data[0];
          c_tmp_data.size = &tmp_size[0];
          c_tmp_data.allocatedSize = 2;
          c_tmp_data.numDimensions = 2;
          c_tmp_data.canFreeData = false;
          g_mtimes(varargin_3, &c_tmp_data, b);
          b_data = b->data;
          loop_ub = y->size[0];
          if ((y->size[0] != b->size[0]) && ((y->size[0] != 1) && (b->size[0] !=
                1))) {
            emlrtDimSizeImpxCheckR2021b(y->size[0], b->size[0], &rb_emlrtECI);
          }

          if (y->size[0] == b->size[0]) {
            for (i = 0; i < loop_ub; i++) {
              y_data[i] -= b_data[i];
            }
          } else {
            b_minus(y, b);
          }

          /* subtract off level effect of MP shock to estimate change in parameter */
        }

        ols_fcn(y, c_x, b, u, se);
        b_data = b->data;
      }

      neweywest_fcn(c_x, b, u, h, se);
      u_data = se->data;
      if (iv == 1.0) {
        a = (double)b->size[0] - l;
        if (a < 1.0) {
          loop_ub = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &we_emlrtBCI);
          }

          if ((int)a > b->size[0]) {
            rtDynamicBoundsError((int)a, 1, b->size[0], &xe_emlrtBCI);
          }

          loop_ub = (int)a;
        }

        result[1] = loop_ub;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_1 = b->size[0];
        b->size[0] = loop_ub;
        emxEnsureCapacity_real_T(b, input_sizes_idx_1);
        b_data = b->data;
        a = (double)se->size[0] - l;
        if (a < 1.0) {
          loop_ub = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &ue_emlrtBCI);
          }

          if ((int)a > se->size[0]) {
            rtDynamicBoundsError((int)a, 1, se->size[0], &ve_emlrtBCI);
          }

          loop_ub = (int)a;
        }

        result[1] = loop_ub;
        indexShapeCheck(se->size[0], result);
        input_sizes_idx_1 = se->size[0];
        se->size[0] = loop_ub;
        emxEnsureCapacity_real_T(se, input_sizes_idx_1);
        u_data = se->data;
      }

      if (b_i > b_loop_ub) {
        rtDynamicBoundsError(b_i, 1, b_loop_ub, &ud_emlrtBCI);
      }

      if (has_dummies_data[b_i - 1]) {
        if (b_i > dummy_eq_size[0]) {
          rtDynamicBoundsError(b_i, 1, dummy_eq_size[0], &vd_emlrtBCI);
        }

        loop_ub = dummy_eq_size[1];
        b_dummy_eq_size[1] = dummy_eq_size[1];
        for (i = 0; i < loop_ub; i++) {
          c_dummy_eq_data[i] = dummy_eq_data[(b_i + dummy_eq_size[0] * i) - 1];
        }

        loop_ub = intnnz(c_dummy_eq_data, b_dummy_eq_size);
        a = (double)b->size[0] - (double)loop_ub;
        if (a < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &se_emlrtBCI);
          }

          if ((int)a > b->size[0]) {
            rtDynamicBoundsError((int)a, 1, b->size[0], &te_emlrtBCI);
          }

          input_sizes_idx_1 = (int)a;
        }

        result[1] = input_sizes_idx_1;
        indexShapeCheck(b->size[0], result);
        b_input_sizes_idx_1 = b->size[0];
        b->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_real_T(b, b_input_sizes_idx_1);
        b_data = b->data;
        a = (double)se->size[0] - (double)loop_ub;
        if (a < 1.0) {
          loop_ub = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &qe_emlrtBCI);
          }

          if ((int)a > se->size[0]) {
            rtDynamicBoundsError((int)a, 1, se->size[0], &re_emlrtBCI);
          }

          loop_ub = (int)a;
        }

        result[1] = loop_ub;
        indexShapeCheck(se->size[0], result);
        input_sizes_idx_1 = se->size[0];
        se->size[0] = loop_ub;
        emxEnsureCapacity_real_T(se, input_sizes_idx_1);
        u_data = se->data;
      }

      if ((leads == 1.0) && (h > 0.0)) {
        a = (double)k * fmin(p_max, h);
        c_b = (double)b->size[0] - a;
        if (c_b < 1.0) {
          loop_ub = 0;
        } else {
          if (b->size[0] < 1) {
            rtDynamicBoundsError(1, 1, b->size[0], &oe_emlrtBCI);
          }

          if (c_b != (int)floor(c_b)) {
            rtIntegerError(c_b, &s_emlrtDCI);
          }

          if (((int)c_b < 1) || ((int)c_b > b->size[0])) {
            rtDynamicBoundsError((int)c_b, 1, b->size[0], &pe_emlrtBCI);
          }

          loop_ub = (int)c_b;
        }

        result[1] = loop_ub;
        indexShapeCheck(b->size[0], result);
        input_sizes_idx_1 = b->size[0];
        b->size[0] = loop_ub;
        emxEnsureCapacity_real_T(b, input_sizes_idx_1);
        b_data = b->data;
        a = (double)se->size[0] - a;
        if (a < 1.0) {
          loop_ub = 0;
        } else {
          if (se->size[0] < 1) {
            rtDynamicBoundsError(1, 1, se->size[0], &me_emlrtBCI);
          }

          if (a != (int)floor(a)) {
            rtIntegerError(a, &r_emlrtDCI);
          }

          if (((int)a < 1) || ((int)a > se->size[0])) {
            rtDynamicBoundsError((int)a, 1, se->size[0], &ne_emlrtBCI);
          }

          loop_ub = (int)a;
        }

        result[1] = loop_ub;
        indexShapeCheck(se->size[0], result);
        input_sizes_idx_1 = se->size[0];
        se->size[0] = loop_ub;
        emxEnsureCapacity_real_T(se, input_sizes_idx_1);
        u_data = se->data;
      }

      if (l < 1.0) {
        loop_ub = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &ke_emlrtBCI);
        }

        if ((int)l > b->size[0]) {
          rtDynamicBoundsError((int)l, 1, b->size[0], &le_emlrtBCI);
        }

        loop_ub = (int)l;
      }

      result[1] = loop_ub;
      indexShapeCheck(b->size[0], result);
      b_b = ((bh->size[0] != 0) && (bh->size[1] != 0));
      if (b_b) {
        d_input_sizes_idx_1 = bh->size[1];
      } else if (loop_ub != 0) {
        d_input_sizes_idx_1 = loop_ub;
      } else {
        d_input_sizes_idx_1 = bh->size[1];
      }

      if ((bh->size[1] != d_input_sizes_idx_1) && ((bh->size[0] != 0) &&
           (bh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((loop_ub != d_input_sizes_idx_1) && (loop_ub != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (d_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        input_sizes_idx_0 = bh->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }

      if (empty_non_axis_sizes || (loop_ub != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      sizes_idx_1 = input_sizes_idx_0 + b_sizes_idx_1;
      for (i = 0; i < loop_ub; i++) {
        b_b_data[i] = b_data[i];
      }

      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = sizes_idx_1;
      c_shock_series->size[1] = d_input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, loop_ub);
      grp_data = c_shock_series->data;
      for (i = 0; i < d_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
          grp_data[c_i + c_shock_series->size[0] * i] = bh_data[c_i +
            input_sizes_idx_0 * i];
        }
      }

      for (i = 0; i < d_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          grp_data[input_sizes_idx_0 + c_shock_series->size[0] * i] =
            b_b_data[b_sizes_idx_1 * i];
        }
      }

      loop_ub = bh->size[0] * bh->size[1];
      bh->size[0] = sizes_idx_1;
      bh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(bh, loop_ub);
      bh_data = bh->data;
      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      for (i = 0; i < loop_ub; i++) {
        bh_data[i] = grp_data[i];
      }

      if (l < 1.0) {
        loop_ub = 0;
      } else {
        if (b->size[0] < 1) {
          rtDynamicBoundsError(1, 1, b->size[0], &ie_emlrtBCI);
        }

        if ((int)l > b->size[0]) {
          rtDynamicBoundsError((int)l, 1, b->size[0], &je_emlrtBCI);
        }

        loop_ub = (int)l;
      }

      result[1] = loop_ub;
      indexShapeCheck(b->size[0], result);
      b_b = ((bh_diff->size[0] != 0) && (bh_diff->size[1] != 0));
      if (b_b) {
        c_input_sizes_idx_1 = bh_diff->size[1];
      } else if (loop_ub != 0) {
        c_input_sizes_idx_1 = loop_ub;
      } else {
        c_input_sizes_idx_1 = bh_diff->size[1];
      }

      if ((bh_diff->size[1] != c_input_sizes_idx_1) && ((bh_diff->size[0] != 0) &&
           (bh_diff->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((loop_ub != c_input_sizes_idx_1) && (loop_ub != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        b_input_sizes_idx_1 = bh_diff->size[0];
      } else {
        b_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (loop_ub != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      input_sizes_idx_1 = b_input_sizes_idx_1 + b_sizes_idx_1;
      for (i = 0; i < loop_ub; i++) {
        b_b_data[i] = b_data[i];
      }

      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = input_sizes_idx_1;
      c_shock_series->size[1] = c_input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, loop_ub);
      grp_data = c_shock_series->data;
      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < b_input_sizes_idx_1; c_i++) {
          grp_data[c_i + c_shock_series->size[0] * i] = bh_diff_data[c_i +
            b_input_sizes_idx_1 * i];
        }
      }

      for (i = 0; i < c_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          grp_data[b_input_sizes_idx_1 + c_shock_series->size[0] * i] =
            b_b_data[b_sizes_idx_1 * i];
        }
      }

      loop_ub = bh_diff->size[0] * bh_diff->size[1];
      bh_diff->size[0] = input_sizes_idx_1;
      bh_diff->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(bh_diff, loop_ub);
      bh_diff_data = bh_diff->data;
      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      for (i = 0; i < loop_ub; i++) {
        bh_diff_data[i] = grp_data[i];
      }

      if (h > 0.0) {
        if (l < 1.0) {
          input_sizes_idx_0 = 0;
          loop_ub = 0;
        } else {
          if (d_input_sizes_idx_1 < 1) {
            rtDynamicBoundsError(1, 1, d_input_sizes_idx_1, &ee_emlrtBCI);
          }

          if ((int)l > d_input_sizes_idx_1) {
            rtDynamicBoundsError(2, 1, d_input_sizes_idx_1, &fe_emlrtBCI);
          }

          input_sizes_idx_0 = (int)l;
          if (c_input_sizes_idx_1 < 1) {
            rtDynamicBoundsError(1, 1, c_input_sizes_idx_1, &ge_emlrtBCI);
          }

          if ((int)l > c_input_sizes_idx_1) {
            rtDynamicBoundsError(2, 1, c_input_sizes_idx_1, &he_emlrtBCI);
          }

          loop_ub = (int)l;
        }

        if ((sizes_idx_1 - 1 < 1) || (sizes_idx_1 - 1 > sizes_idx_1)) {
          rtDynamicBoundsError(sizes_idx_1 - 1, 1, sizes_idx_1, &wd_emlrtBCI);
        }

        if (input_sizes_idx_1 < 1) {
          rtDynamicBoundsError(input_sizes_idx_1, 1, input_sizes_idx_1,
                               &xd_emlrtBCI);
        }

        if ((input_sizes_idx_0 != loop_ub) && ((input_sizes_idx_0 != 1) &&
             (loop_ub != 1))) {
          emlrtDimSizeImpxCheckR2021b(input_sizes_idx_0, loop_ub, &nb_emlrtECI);
        }

        if (l < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (d_input_sizes_idx_1 < 1) {
            rtDynamicBoundsError(1, 1, d_input_sizes_idx_1, &ce_emlrtBCI);
          }

          if ((int)l > d_input_sizes_idx_1) {
            rtDynamicBoundsError(2, 1, d_input_sizes_idx_1, &de_emlrtBCI);
          }

          input_sizes_idx_1 = (int)l;
        }

        if (sizes_idx_1 < 1) {
          rtDynamicBoundsError(sizes_idx_1, 1, sizes_idx_1, &yd_emlrtBCI);
        }

        if (input_sizes_idx_0 == loop_ub) {
          tmp_size[0] = 1;
          tmp_size[1] = input_sizes_idx_0;
          for (i = 0; i < input_sizes_idx_0; i++) {
            tmp_data[i] = bh_data[(bh->size[0] + bh->size[0] * i) - 2] +
              bh_diff_data[(bh_diff->size[0] + bh_diff->size[0] * i) - 1];
          }
        } else {
          binary_expand_op_127(tmp_data, tmp_size, bh, input_sizes_idx_0,
                               bh_diff, loop_ub);
        }

        result[0] = 1;
        result[1] = input_sizes_idx_1;
        rtSubAssignSizeCheck(&result[0], 2, &tmp_size[0], 2, &ob_emlrtECI);
        for (i = 0; i < input_sizes_idx_1; i++) {
          bh_data[(bh->size[0] + bh->size[0] * i) - 1] = tmp_data[i];
        }
      }

      if (l < 1.0) {
        loop_ub = 0;
      } else {
        if (se->size[0] < 1) {
          rtDynamicBoundsError(1, 1, se->size[0], &ae_emlrtBCI);
        }

        if ((int)l > se->size[0]) {
          rtDynamicBoundsError((int)l, 1, se->size[0], &be_emlrtBCI);
        }

        loop_ub = (int)l;
      }

      result[1] = loop_ub;
      indexShapeCheck(se->size[0], result);
      b_b = ((seh->size[0] != 0) && (seh->size[1] != 0));
      if (b_b) {
        b_input_sizes_idx_1 = seh->size[1];
      } else if (loop_ub != 0) {
        b_input_sizes_idx_1 = loop_ub;
      } else {
        b_input_sizes_idx_1 = seh->size[1];
      }

      if ((seh->size[1] != b_input_sizes_idx_1) && ((seh->size[0] != 0) &&
           (seh->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((loop_ub != b_input_sizes_idx_1) && (loop_ub != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        d_input_sizes_idx_1 = seh->size[0];
      } else {
        d_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (loop_ub != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      for (i = 0; i < loop_ub; i++) {
        b_b_data[i] = u_data[i];
      }

      input_sizes_idx_0 = d_input_sizes_idx_1 + b_sizes_idx_1;
      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      c_shock_series->size[0] = input_sizes_idx_0;
      c_shock_series->size[1] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(c_shock_series, loop_ub);
      grp_data = c_shock_series->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
          grp_data[c_i + c_shock_series->size[0] * i] = seh_data[c_i +
            d_input_sizes_idx_1 * i];
        }
      }

      for (i = 0; i < b_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          grp_data[d_input_sizes_idx_1 + c_shock_series->size[0] * i] =
            b_b_data[b_sizes_idx_1 * i];
        }
      }

      loop_ub = seh->size[0] * seh->size[1];
      seh->size[0] = input_sizes_idx_0;
      seh->size[1] = c_shock_series->size[1];
      emxEnsureCapacity_real_T(seh, loop_ub);
      seh_data = seh->data;
      loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
      for (i = 0; i < loop_ub; i++) {
        seh_data[i] = grp_data[i];
      }

      b_b = ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] !=
              0));
      if (b_b) {
        b_input_sizes_idx_1 = prmtr_point_store->size[1];
      } else if (b->size[0] != 0) {
        b_input_sizes_idx_1 = b->size[0];
      } else {
        b_input_sizes_idx_1 = prmtr_point_store->size[1];
      }

      if ((prmtr_point_store->size[1] != b_input_sizes_idx_1) &&
          ((prmtr_point_store->size[0] != 0) && (prmtr_point_store->size[1] != 0)))
      {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      if ((b->size[0] != b_input_sizes_idx_1) && (b->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }

      empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        d_input_sizes_idx_1 = prmtr_point_store->size[0];
      } else {
        d_input_sizes_idx_1 = 0;
      }

      if (empty_non_axis_sizes || (b->size[0] != 0)) {
        b_sizes_idx_1 = 1;
      } else {
        b_sizes_idx_1 = 0;
      }

      loop_ub = grp->size[0] * grp->size[1];
      grp->size[0] = 1;
      input_sizes_idx_1 = b->size[0];
      grp->size[1] = b->size[0];
      emxEnsureCapacity_real_T(grp, loop_ub);
      grp_data = grp->data;
      for (i = 0; i < input_sizes_idx_1; i++) {
        grp_data[i] = b_data[i];
      }

      input_sizes_idx_0 = d_input_sizes_idx_1 + b_sizes_idx_1;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      b_irf_diff_store->size[0] = input_sizes_idx_0;
      b_irf_diff_store->size[1] = b_input_sizes_idx_1;
      emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
      b_irf_diff_store_data = b_irf_diff_store->data;
      for (i = 0; i < b_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < d_input_sizes_idx_1; c_i++) {
          b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
            prmtr_point_store_data[c_i + d_input_sizes_idx_1 * i];
        }
      }

      for (i = 0; i < b_input_sizes_idx_1; i++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          b_irf_diff_store_data[d_input_sizes_idx_1 + b_irf_diff_store->size[0] *
            i] = grp_data[b_sizes_idx_1 * i];
        }
      }

      loop_ub = prmtr_point_store->size[0] * prmtr_point_store->size[1];
      prmtr_point_store->size[0] = input_sizes_idx_0;
      prmtr_point_store->size[1] = b_irf_diff_store->size[1];
      emxEnsureCapacity_real_T(prmtr_point_store, loop_ub);
      prmtr_point_store_data = prmtr_point_store->data;
      loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
      for (i = 0; i < loop_ub; i++) {
        prmtr_point_store_data[i] = b_irf_diff_store_data[i];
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
      b_input_sizes_idx_1 = irf_diff_store->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || ((bh_diff->size[0] != 0) && (bh_diff->size[1] !=
          0))) {
      e_input_sizes_idx_1 = (signed char)bh_diff->size[1];
    } else {
      e_input_sizes_idx_1 = 0;
    }

    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = input_sizes_idx_0;
    input_sizes_idx_1 = b_input_sizes_idx_1 + e_input_sizes_idx_1;
    b_irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
        b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
          irf_diff_store_data[c_i + input_sizes_idx_0 * i];
      }
    }

    loop_ub = e_input_sizes_idx_1;
    for (i = 0; i < loop_ub; i++) {
      for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
        b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * (i +
          b_input_sizes_idx_1)] = bh_diff_data[c_i + input_sizes_idx_0 * i];
      }
    }

    loop_ub = irf_diff_store->size[0] * irf_diff_store->size[1];
    irf_diff_store->size[0] = b_irf_diff_store->size[0];
    irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(irf_diff_store, loop_ub);
    irf_diff_store_data = irf_diff_store->data;
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      irf_diff_store_data[i] = b_irf_diff_store_data[i];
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
      b_input_sizes_idx_1 = se_store->size[1];
    } else {
      b_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || ((seh->size[0] != 0) && (seh->size[1] != 0))) {
      sizes_idx_1 = seh->size[1];
    } else {
      sizes_idx_1 = 0;
    }

    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    b_irf_diff_store->size[0] = input_sizes_idx_0;
    input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
    b_irf_diff_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_irf_diff_store, loop_ub);
    b_irf_diff_store_data = b_irf_diff_store->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
        b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * i] =
          se_store_data[c_i + input_sizes_idx_0 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (c_i = 0; c_i < input_sizes_idx_0; c_i++) {
        b_irf_diff_store_data[c_i + b_irf_diff_store->size[0] * (i +
          b_input_sizes_idx_1)] = seh_data[c_i + input_sizes_idx_0 * i];
      }
    }

    loop_ub = se_store->size[0] * se_store->size[1];
    se_store->size[0] = b_irf_diff_store->size[0];
    se_store->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(se_store, loop_ub);
    se_store_data = se_store->data;
    loop_ub = b_irf_diff_store->size[0] * b_irf_diff_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      se_store_data[i] = b_irf_diff_store_data[i];
    }

    b_i++;
  }

  emxFree_real_T(&c_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_block_exogenous_controls);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irf_diff_store);
  emxFree_boolean_T(&b_dummies_all);
  emxFree_real_T(&varargin_3);
  emxFree_real_T(&r);
  emxFree_real_T(&se);
  emxFree_real_T(&u);
  emxFree_real_T(&b);
  emxFree_real_T(&z11);
  emxFree_real_T(&z);
  emxFree_real_T(&x);
  emxFree_real_T(&grp);
  emxFree_real_T(&y);
  emxFree_real_T(&seh);
  emxFree_real_T(&bh_diff);
  emxFree_real_T(&bh);
  emxFree_real_T(&x_other_lags);
}

/* End of code generation (CLP_diff_fcn.c) */
