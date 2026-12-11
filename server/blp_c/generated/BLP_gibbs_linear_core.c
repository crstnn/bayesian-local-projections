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
#include "dummy_setup_fcn.h"
#include "eml_mtimes_helper.h"
#include "eye.h"
#include "indexShapeCheck.h"
#include "isequal.h"
#include "ismember.h"
#include "length.h"
#include "mldivide.h"
#include "mod.h"
#include "moments_fcn.h"
#include "mtimes.h"
#include "nnz.h"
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
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static rtDoubleCheckInfo b_emlrtDCI = { 1380,/* lineNo */
  "BLP_gibbs_linear_core"              /* fName */
};

static rtDoubleCheckInfo c_emlrtDCI = { 1380,/* lineNo */
  "BLP_gibbs_linear_core"              /* fName */
};

/* Function Declarations */
static int binary_expand_op_11(double in1_data[], const double in2_data[], const
  int in2_size[2], const emxArray_real_T *in3, int in4);
static void binary_expand_op_12(emxArray_real_T *in1, double in2, double in3,
  bool in4, const emxArray_real_T *in5, const emxArray_real_T *in6);
static void binary_expand_op_14(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3);
static void binary_expand_op_15(emxArray_real_T *in1, const emxArray_real_T *in2,
  int in3);
static void binary_expand_op_17(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, double in4, const emxArray_real_T *in5, const
  emxArray_real_T *in6, const emxArray_real_T *in7, double in8, const f_struct_T
  *in9, double in10, bool in11, const double in12_data[], const int in12_size[2]);
static void binary_expand_op_7(emxArray_real_T *in1, const c_struct_T *in2, int
  in3, int in4, int in5, int in6);
static void q_rtErrorWithMessageID(const char *aFcnName, int aLineNum);
static double rt_roundd_snf(double u);

/* Function Definitions */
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

static void binary_expand_op_12(emxArray_real_T *in1, double in2, double in3,
  bool in4, const emxArray_real_T *in5, const emxArray_real_T *in6)
{
  emxArray_real_T *b_in5;
  const double *in5_data;
  const double *in6_data;
  double d;
  double *b_in5_data;
  double *in1_data;
  int i;
  int in2_idx_0;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in6_data = in6->data;
  in5_data = in5->data;
  d = (in2 + in3) + (double)in4;
  if (!(d >= 0.0)) {
    rtNonNegativeError(d, &c_emlrtDCI);
  }

  if (d != (int)floor(d)) {
    rtIntegerError(d, &b_emlrtDCI);
  }

  in2_idx_0 = (int)d;
  emxInit_real_T(&b_in5, 1);
  if (in6->size[0] == 1) {
    loop_ub = in5->size[0];
  } else {
    loop_ub = in6->size[0];
  }

  stride_0_0 = b_in5->size[0];
  b_in5->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in5, stride_0_0);
  b_in5_data = b_in5->data;
  stride_0_0 = (in5->size[0] != 1);
  stride_1_0 = (in6->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in5_data[i] = in5_data[i * stride_0_0] - in6_data[i * stride_1_0];
  }

  stride_0_0 = in1->size[0];
  in1->size[0] = (int)d + b_in5->size[0];
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < in2_idx_0; i++) {
    in1_data[i] = 0.0;
  }

  for (i = 0; i < loop_ub; i++) {
    in1_data[i + (int)d] = b_in5_data[i];
  }

  emxFree_real_T(&b_in5);
}

static void binary_expand_op_14(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3)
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
      in1_data[i1 + in1->size[0] * i] = in2_data[i1 * stride_0_0 + in2->size[0]]
        - in3_data[i1 * in2_idx_0 + in3->size[0] * i];
    }
  }
}

static void binary_expand_op_15(emxArray_real_T *in1, const emxArray_real_T *in2,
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

static void binary_expand_op_17(emxArray_real_T *in1, const emxArray_real_T *in2,
  const emxArray_real_T *in3, double in4, const emxArray_real_T *in5, const
  emxArray_real_T *in6, const emxArray_real_T *in7, double in8, const f_struct_T
  *in9, double in10, bool in11, const double in12_data[], const int in12_size[2])
{
  emxArray_real_T *b_in6;
  const double *in6_data;
  const double *in7_data;
  double *b_in6_data;
  int b_loop_ub;
  int i;
  int i1;
  int in6_idx_0;
  int loop_ub;
  int stride_1_0;
  in7_data = in7->data;
  in6_data = in6->data;
  in6_idx_0 = in6->size[0];
  emxInit_real_T(&b_in6, 2);
  if (in7->size[0] == 1) {
    loop_ub = in6_idx_0;
  } else {
    loop_ub = in7->size[0];
  }

  stride_1_0 = b_in6->size[0] * b_in6->size[1];
  b_in6->size[0] = loop_ub;
  b_loop_ub = in7->size[1];
  b_in6->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in6, stride_1_0);
  b_in6_data = b_in6->data;
  in6_idx_0 = (in6_idx_0 != 1);
  stride_1_0 = (in7->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in6_data[i1 + b_in6->size[0] * i] = in6_data[i1 * in6_idx_0] *
        in7_data[i1 * stride_1_0 + in7->size[0] * i];
    }
  }

  GEN_BETA(in2, in3, in4, in5, b_in6, 1.0, 0.0, in8, in9->norm_sign.data,
           in9->norm_sign.size[0], in10, in11, in12_data, in12_size, in1);
  emxFree_real_T(&b_in6);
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

static void q_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr,
          "To RESHAPE the number of elements must not change, and if the input is empty, the maximum dimension length cannot be increased u"
          "nless the output size is fixed.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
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
  static rtBoundsCheckInfo ab_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ac_emlrtBCI = { 949,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ad_emlrtBCI = { 1299,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ae_emlrtBCI = { 1401,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo af_emlrtBCI = { 1384,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ag_emlrtBCI = { 1318,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ah_emlrtBCI = { 1277,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ai_emlrtBCI = { 1188,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo aj_emlrtBCI = { 930,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ak_emlrtBCI = { 1055,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo al_emlrtBCI = { 1103,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo am_emlrtBCI = { 832,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bb_emlrtBCI = { 916,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bc_emlrtBCI = { 950,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bd_emlrtBCI = { 1300,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo be_emlrtBCI = { 1401,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bf_emlrtBCI = { 1342,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bg_emlrtBCI = { 1318,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bh_emlrtBCI = { 1277,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bi_emlrtBCI = { 1188,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bj_emlrtBCI = { 930,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bk_emlrtBCI = { 1055,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bl_emlrtBCI = { 1108,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo bm_emlrtBCI = { 832,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cb_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cc_emlrtBCI = { 950,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cd_emlrtBCI = { 1301,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ce_emlrtBCI = { 1401,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cf_emlrtBCI = { 1340,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cg_emlrtBCI = { 1317,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ch_emlrtBCI = { 1277,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ci_emlrtBCI = { 1188,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cj_emlrtBCI = { 887,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ck_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cl_emlrtBCI = { 1109,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo cm_emlrtBCI = { 832,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo db_emlrtBCI = { 904,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dc_emlrtBCI = { 956,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dd_emlrtBCI = { 1330,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo de_emlrtBCI = { 1401,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo df_emlrtBCI = { 1340,/* lineNo */
    "x_hat",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dg_emlrtBCI = { 1317,/* lineNo */
    "betag1j",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dh_emlrtBCI = { 1237,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo di_emlrtBCI = { 1188,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dj_emlrtBCI = { 887,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dk_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dl_emlrtBCI = { 1109,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo dm_emlrtBCI = { 1418,/* lineNo */
    "corrhg",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eb_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ec_emlrtBCI = { 956,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ed_emlrtBCI = { 1330,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ee_emlrtBCI = { 1401,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ef_emlrtBCI = { 1333,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eg_emlrtBCI = { 1311,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo eh_emlrtBCI = { 1237,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ei_emlrtBCI = { 1185,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ej_emlrtBCI = { 887,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ek_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo el_emlrtBCI = { 1114,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo em_emlrtBCI = { 1425,/* lineNo */
    "irfmm",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fb_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fc_emlrtBCI = { 961,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fd_emlrtBCI = { 1358,/* lineNo */
    "errors_hg",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fe_emlrtBCI = { 1401,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ff_emlrtBCI = { 1333,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fg_emlrtBCI = { 1308,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fh_emlrtBCI = { 1237,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fi_emlrtBCI = { 1185,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fj_emlrtBCI = { 887,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fk_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fl_emlrtBCI = { 1114,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo fm_emlrtBCI = { 1427,/* lineNo */
    "irfdiffmm",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gb_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gc_emlrtBCI = { 962,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gd_emlrtBCI = { 1366,/* lineNo */
    "corrg",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ge_emlrtBCI = { 1399,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gf_emlrtBCI = { 1335,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gg_emlrtBCI = { 1308,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gh_emlrtBCI = { 1237,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gi_emlrtBCI = { 1185,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gj_emlrtBCI = { 887,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gk_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gl_emlrtBCI = { 1114,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo gm_emlrtBCI = { 1429,/* lineNo */
    "corrmm",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hb_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hc_emlrtBCI = { 962,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hd_emlrtBCI = { 1374,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo he_emlrtBCI = { 1399,/* lineNo */
    "irfdiffg",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hf_emlrtBCI = { 1335,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hg_emlrtBCI = { 1307,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hh_emlrtBCI = { 1236,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hi_emlrtBCI = { 1185,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hj_emlrtBCI = { 887,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hk_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hl_emlrtBCI = { 1114,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo hm_emlrtBCI = { 1430,/* lineNo */
    "corr5mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ib_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ic_emlrtBCI = { 963,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo id_emlrtBCI = { 1374,/* lineNo */
    "thetag",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ie_emlrtBCI = { 1399,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo if_emlrtBCI = { 1306,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ig_emlrtBCI = { 1306,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ih_emlrtBCI = { 1236,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ii_emlrtBCI = { 1184,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ij_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ik_emlrtBCI = { 1057,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo il_emlrtBCI = { 1114,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo im_emlrtBCI = { 1431,/* lineNo */
    "corr2mm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jb_emlrtBCI = { 906,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jc_emlrtBCI = { 968,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jd_emlrtBCI = { 1383,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo je_emlrtBCI = { 1399,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jf_emlrtBCI = { 1306,/* lineNo */
    "betagl1",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jg_emlrtBCI = { 1291,/* lineNo */
    "sign_restrictions",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jh_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ji_emlrtBCI = { 1184,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jj_emlrtBCI = { 885,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jk_emlrtBCI = { 1048,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jl_emlrtBCI = { 1109,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo jm_emlrtBCI = { 1432,/* lineNo */
    "corrhmm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kc_emlrtBCI = { 1184,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kd_emlrtBCI = { 1384,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ke_emlrtBCI = { 1395,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kf_emlrtBCI = { 1307,/* lineNo */
    "b0s1_m",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kg_emlrtBCI = { 1258,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kh_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ki_emlrtBCI = { 1184,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kj_emlrtBCI = { 883,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kk_emlrtBCI = { 1048,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo kl_emlrtBCI = { 1109,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo km_emlrtBCI = { 1433,/* lineNo */
    "thetamm",                         /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lc_emlrtBCI = { 1185,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ld_emlrtBCI = { 1384,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo le_emlrtBCI = { 1395,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lf_emlrtBCI = { 1308,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lg_emlrtBCI = { 1258,/* lineNo */
    "prmtr1_point_store",              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lh_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo li_emlrtBCI = { 1184,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lj_emlrtBCI = { 883,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lk_emlrtBCI = { 1048,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ll_emlrtBCI = { 1038,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo lm_emlrtBCI = { 1445,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mc_emlrtBCI = { 1188,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo md_emlrtBCI = { 1384,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo me_emlrtBCI = { 1395,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mf_emlrtBCI = { 1308,/* lineNo */
    "b0s1_v",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mg_emlrtBCI = { 1275,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mh_emlrtBCI = { 1224,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mi_emlrtBCI = { 968,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mj_emlrtBCI = { 883,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mk_emlrtBCI = { 1048,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ml_emlrtBCI = { 1038,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo mm_emlrtBCI = { 1446,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo n_emlrtBCI = { 165,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nb_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nc_emlrtBCI = { 1189,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nd_emlrtBCI = { 1384,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ne_emlrtBCI = { 1395,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nf_emlrtBCI = { 1310,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ng_emlrtBCI = { 1280,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nh_emlrtBCI = { 1223,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ni_emlrtBCI = { 968,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nj_emlrtBCI = { 883,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nk_emlrtBCI = { 1050,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nl_emlrtBCI = { 1038,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo nm_emlrtBCI = { 1447,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo o_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ob_emlrtBCI = { 899,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oc_emlrtBCI = { 1213,/* lineNo */
    "m_ac",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo od_emlrtBCI = { 1384,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oe_emlrtBCI = { 1393,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo of_emlrtBCI = { 1311,/* lineNo */
    "z",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo og_emlrtBCI = { 1282,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oh_emlrtBCI = { 1223,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oi_emlrtBCI = { 968,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo oj_emlrtBCI = { 1048,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ok_emlrtBCI = { 1050,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ol_emlrtBCI = { 1038,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo om_emlrtBCI = { 1448,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo p_emlrtBCI = { 874,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pb_emlrtBCI = { 899,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pc_emlrtBCI = { 1213,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pd_emlrtBCI = { 1389,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pe_emlrtBCI = { 1393,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pf_emlrtBCI = { 1312,/* lineNo */
    "zj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pg_emlrtBCI = { 1283,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ph_emlrtBCI = { 1223,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pi_emlrtBCI = { 968,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pj_emlrtBCI = { 1073,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pk_emlrtBCI = { 1050,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pl_emlrtBCI = { 1038,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo pm_emlrtBCI = { 1448,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo q_emlrtBCI = { 879,/* lineNo */
    "norm_sign",                       /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qb_emlrtBCI = { 899,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qc_emlrtBCI = { 1214,/* lineNo */
    "sd_ac",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qd_emlrtBCI = { 1393,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qe_emlrtBCI = { 1390,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qf_emlrtBCI = { 1313,/* lineNo */
    "xj",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qg_emlrtBCI = { 1283,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qh_emlrtBCI = { 1226,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qi_emlrtBCI = { 968,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qj_emlrtBCI = { 1073,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qk_emlrtBCI = { 1050,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ql_emlrtBCI = { 1038,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo qm_emlrtBCI = { 1448,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo r_emlrtBCI = { 879,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rb_emlrtBCI = { 899,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rc_emlrtBCI = { 1214,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rd_emlrtBCI = { 1401,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo re_emlrtBCI = { 1390,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rf_emlrtBCI = { 1317,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rg_emlrtBCI = { 1283,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rh_emlrtBCI = { 1226,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ri_emlrtBCI = { 968,/* lineNo */
    "instrumented_variables",          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rj_emlrtBCI = { 1069,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rk_emlrtBCI = { 1050,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rl_emlrtBCI = { 1036,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo rm_emlrtBCI = { 1447,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo s_emlrtBCI = { 897,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sb_emlrtBCI = { 899,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sc_emlrtBCI = { 1214,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sd_emlrtBCI = { 1403,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo se_emlrtBCI = { 1389,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sf_emlrtBCI = { 1317,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sg_emlrtBCI = { 1283,/* lineNo */
    "dummies_lag_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sh_emlrtBCI = { 1226,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo si_emlrtBCI = { 963,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sj_emlrtBCI = { 1069,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sk_emlrtBCI = { 1050,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sl_emlrtBCI = { 1036,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo sm_emlrtBCI = { 1447,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo t_emlrtBCI = { 918,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tb_emlrtBCI = { 899,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tc_emlrtBCI = { 1224,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo td_emlrtBCI = { 1406,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo te_emlrtBCI = { 1389,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tf_emlrtBCI = { 1318,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tg_emlrtBCI = { 1280,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo th_emlrtBCI = { 1226,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ti_emlrtBCI = { 963,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tj_emlrtBCI = { 1069,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tk_emlrtBCI = { 1044,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tl_emlrtBCI = { 1034,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo tm_emlrtBCI = { 1446,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo u_emlrtBCI = { 918,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ub_emlrtBCI = { 893,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uc_emlrtBCI = { 1250,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ud_emlrtBCI = { 1406,/* lineNo */
    "irfg",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ue_emlrtBCI = { 1389,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uf_emlrtBCI = { 1319,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ug_emlrtBCI = { 1280,/* lineNo */
    "leads_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uh_emlrtBCI = { 1226,/* lineNo */
    "b0_v",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ui_emlrtBCI = { 962,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uj_emlrtBCI = { 1069,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo uk_emlrtBCI = { 1044,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ul_emlrtBCI = { 1034,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo um_emlrtBCI = { 1446,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo v_emlrtBCI = { 918,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vb_emlrtBCI = { 893,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vc_emlrtBCI = { 1251,/* lineNo */
    "sige2",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vd_emlrtBCI = { 1406,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ve_emlrtBCI = { 1389,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vf_emlrtBCI = { 1319,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vg_emlrtBCI = { 1275,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vh_emlrtBCI = { 1189,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vi_emlrtBCI = { 962,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vj_emlrtBCI = { 1069,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vk_emlrtBCI = { 1092,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vl_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo vm_emlrtBCI = { 1445,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo w_emlrtBCI = { 918,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wb_emlrtBCI = { 940,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wc_emlrtBCI = { 1256,/* lineNo */
    "prmtr_point_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wd_emlrtBCI = { 1406,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo we_emlrtBCI = { 1385,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wf_emlrtBCI = { 1322,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wg_emlrtBCI = { 1275,/* lineNo */
    "prmtr_lag_store",                 /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wh_emlrtBCI = { 1189,/* lineNo */
    "b0_m",                            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wi_emlrtBCI = { 950,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wj_emlrtBCI = { 1069,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wk_emlrtBCI = { 1092,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wl_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo wm_emlrtBCI = { 1445,/* lineNo */
    "posterior_moments",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo x_emlrtBCI = { 918,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xb_emlrtBCI = { 940,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xc_emlrtBCI = { 1269,/* lineNo */
    "has_dummies",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xd_emlrtBCI = { 1403,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xe_emlrtBCI = { 1385,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xf_emlrtBCI = { 1322,/* lineNo */
    "v",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xg_emlrtBCI = { 1274,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xh_emlrtBCI = { 1189,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xi_emlrtBCI = { 950,/* lineNo */
    "dummies_all",                     /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xj_emlrtBCI = { 1067,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xk_emlrtBCI = { 1092,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xl_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo xm_emlrtBCI = { 187,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo y_emlrtBCI = { 918,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yb_emlrtBCI = { 940,/* lineNo */
    "errors_g",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yc_emlrtBCI = { 1270,/* lineNo */
    "dummy_eq",                        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yd_emlrtBCI = { 1403,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ye_emlrtBCI = { 1384,/* lineNo */
    "betag",                           /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yf_emlrtBCI = { 1318,/* lineNo */
    "betag1",                          /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yg_emlrtBCI = { 1274,/* lineNo */
    "prmtr1_lag_store",                /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yh_emlrtBCI = { 1189,/* lineNo */
    "prmtr_level_store",               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yi_emlrtBCI = { 930,/* lineNo */
    "x",                               /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yj_emlrtBCI = { 1067,/* lineNo */
    "block_exogenous_controls",        /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yk_emlrtBCI = { 1103,/* lineNo */
    "shock_series",                    /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo yl_emlrtBCI = { 830,/* lineNo */
    "endogenous_variables",            /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtBoundsCheckInfo ym_emlrtBCI = { 187,/* lineNo */
    "b1",                              /* aName */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ab_emlrtDCI = { 233,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ac_emlrtDCI = { 897,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ad_emlrtDCI = { 968,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ae_emlrtDCI = { 1092,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bb_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bc_emlrtDCI = { 899,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo bd_emlrtDCI = { 963,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo be_emlrtDCI = { 1103,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cb_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cc_emlrtDCI = { 899,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo cd_emlrtDCI = { 962,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ce_emlrtDCI = { 1103,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo d_emlrtDCI = { 195,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo db_emlrtDCI = { 235,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dc_emlrtDCI = { 893,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo dd_emlrtDCI = { 950,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo de_emlrtDCI = { 1114,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo e_emlrtDCI = { 195,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo eb_emlrtDCI = { 794,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ec_emlrtDCI = { 940,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ed_emlrtDCI = { 930,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ee_emlrtDCI = { 1109,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo f_emlrtDCI = { 197,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fb_emlrtDCI = { 795,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fc_emlrtDCI = { 940,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fd_emlrtDCI = { 887,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo fe_emlrtDCI = { 1038,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo g_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gb_emlrtDCI = { 796,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gc_emlrtDCI = { 956,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo gd_emlrtDCI = { 887,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ge_emlrtDCI = { 1038,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo h_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hb_emlrtDCI = { 799,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hc_emlrtDCI = { 956,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo hd_emlrtDCI = { 885,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo he_emlrtDCI = { 1036,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo i_emlrtDCI = { 201,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ib_emlrtDCI = { 801,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ic_emlrtDCI = { 1256,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo id_emlrtDCI = { 883,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ie_emlrtDCI = { 1034,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo j_emlrtDCI = { 207,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jb_emlrtDCI = { 801,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jc_emlrtDCI = { 1263,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo jd_emlrtDCI = { 883,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo je_emlrtDCI = { 830,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo k_emlrtDCI = { 207,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kb_emlrtDCI = { 804,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kc_emlrtDCI = { 1263,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo kd_emlrtDCI = { 1034,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ke_emlrtDCI = { 830,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo l_emlrtDCI = { 207,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lb_emlrtDCI = { 804,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo lc_emlrtDCI = { 1267,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ld_emlrtDCI = { 1034,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo le_emlrtDCI = { 832,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo m_emlrtDCI = { 207,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mb_emlrtDCI = { 804,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo mc_emlrtDCI = { 1267,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo md_emlrtDCI = { 1073,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo me_emlrtDCI = { 1425,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo n_emlrtDCI = { 213,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nb_emlrtDCI = { 811,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nc_emlrtDCI = { 1267,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo nd_emlrtDCI = { 1069,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ne_emlrtDCI = { 1444,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo o_emlrtDCI = { 213,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ob_emlrtDCI = { 811,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo oc_emlrtDCI = { 1342,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo od_emlrtDCI = { 1069,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo p_emlrtDCI = { 215,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pb_emlrtDCI = { 879,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pc_emlrtDCI = { 1389,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo pd_emlrtDCI = { 1067,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo q_emlrtDCI = { 215,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qb_emlrtDCI = { 883,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qc_emlrtDCI = { 1390,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo qd_emlrtDCI = { 1055,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo r_emlrtDCI = { 215,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rb_emlrtDCI = { 883,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rc_emlrtDCI = { 1389,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo rd_emlrtDCI = { 1057,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo s_emlrtDCI = { 215,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sb_emlrtDCI = { 918,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sc_emlrtDCI = { 1389,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo sd_emlrtDCI = { 1057,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo t_emlrtDCI = { 229,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tb_emlrtDCI = { 918,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo tc_emlrtDCI = { 1306,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo td_emlrtDCI = { 1048,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo u_emlrtDCI = { 229,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ub_emlrtDCI = { 916,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo uc_emlrtDCI = { 1318,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo ud_emlrtDCI = { 1048,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo v_emlrtDCI = { 232,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vb_emlrtDCI = { 904,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vc_emlrtDCI = { 1317,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo vd_emlrtDCI = { 1050,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo w_emlrtDCI = { 232,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wb_emlrtDCI = { 906,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wc_emlrtDCI = { 1280,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo wd_emlrtDCI = { 1050,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo x_emlrtDCI = { 233,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xb_emlrtDCI = { 906,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xc_emlrtDCI = { 1280,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo xd_emlrtDCI = { 1044,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo y_emlrtDCI = { 233,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yb_emlrtDCI = { 897,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yc_emlrtDCI = { 968,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtDoubleCheckInfo yd_emlrtDCI = { 1092,/* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ab_emlrtECI = { -1,/* nDims */
    1358,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ac_emlrtECI = { 1,/* nDims */
    1050,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo b_emlrtECI = { 1,/* nDims */
    830,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bb_emlrtECI = { 1,/* nDims */
    1371,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo bc_emlrtECI = { -1,/* nDims */
    1050,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo c_emlrtECI = { 1,/* nDims */
    879,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cb_emlrtECI = { -1,/* nDims */
    1380,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo cc_emlrtECI = { 1,/* nDims */
    1114,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo d_emlrtECI = { 1,/* nDims */
    883,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo db_emlrtECI = { -1,/* nDims */
    1384,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo dc_emlrtECI = { -1,/* nDims */
    1425,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo e_emlrtECI = { 1,/* nDims */
    887,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo eb_emlrtECI = { -1,/* nDims */
    1389,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ec_emlrtECI = { -1,/* nDims */
    1427,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo f_emlrtECI = { -1,/* nDims */
    887,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fb_emlrtECI = { -1,/* nDims */
    1393,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo fc_emlrtECI = { -1,/* nDims */
    1429,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo g_emlrtECI = { 1,/* nDims */
    897,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gb_emlrtECI = { -1,/* nDims */
    1395,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo gc_emlrtECI = { -1,/* nDims */
    1430,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo h_emlrtECI = { 1,/* nDims */
    918,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hb_emlrtECI = { -1,/* nDims */
    1399,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo hc_emlrtECI = { -1,/* nDims */
    1431,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo i_emlrtECI = { -1,/* nDims */
    918,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ib_emlrtECI = { 1,/* nDims */
    1401,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ic_emlrtECI = { -1,/* nDims */
    1432,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo j_emlrtECI = { 1,/* nDims */
    899,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo jb_emlrtECI = { -1,/* nDims */
    1401,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo jc_emlrtECI = { -1,/* nDims */
    1433,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo k_emlrtECI = { -1,/* nDims */
    899,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo kb_emlrtECI = { -1,/* nDims */
    1403,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo l_emlrtECI = { 1,/* nDims */
    968,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo lb_emlrtECI = { -1,/* nDims */
    1406,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo m_emlrtECI = { 1,/* nDims */
    968,                               /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo mb_emlrtECI = { 1,/* nDims */
    1333,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo n_emlrtECI = { -1,/* nDims */
    1184,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo nb_emlrtECI = { 1,/* nDims */
    1335,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo o_emlrtECI = { -1,/* nDims */
    1185,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ob_emlrtECI = { -1,/* nDims */
    1335,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo p_emlrtECI = { -1,/* nDims */
    1188,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo pb_emlrtECI = { 1,/* nDims */
    1308,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo q_emlrtECI = { -1,/* nDims */
    1189,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo qb_emlrtECI = { -1,/* nDims */
    1317,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo r_emlrtECI = { -1,/* nDims */
    1223,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo rb_emlrtECI = { -1,/* nDims */
    1318,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo s_emlrtECI = { -1,/* nDims */
    1224,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo sb_emlrtECI = { 1,/* nDims */
    1319,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo t_emlrtECI = { -1,/* nDims */
    1236,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo tb_emlrtECI = { -1,/* nDims */
    1226,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo u_emlrtECI = { -1,/* nDims */
    1237,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo ub_emlrtECI = { 1,/* nDims */
    1038,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo v_emlrtECI = { 1,/* nDims */
    1301,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo vb_emlrtECI = { -1,/* nDims */
    1038,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo w_emlrtECI = { 1,/* nDims */
    1330,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo wb_emlrtECI = { 1,/* nDims */
    1048,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo x_emlrtECI = { -1,/* nDims */
    1340,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo xb_emlrtECI = { 1,/* nDims */
    1069,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo y_emlrtECI = { 1,/* nDims */
    1356,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtEqualityCheckInfo yb_emlrtECI = { -1,/* nDims */
    1069,                              /* lineNo */
    "BLP_gibbs_linear_core"            /* fName */
  };

  static rtRunTimeErrorInfo n_emlrtRTEI = { 81,/* lineNo */
    "reshapeSizeChecks"                /* fName */
  };

  c_struct_T expl_temp;
  emxArray_boolean_T dummy_eq_data;
  emxArray_boolean_T *b_shock_series;
  emxArray_boolean_T *r;
  emxArray_int32_T *r3;
  emxArray_int32_T *r6;
  emxArray_real_T *Bayes_irfs;
  emxArray_real_T *Bayes_irfs_lower;
  emxArray_real_T *Bayes_irfs_median;
  emxArray_real_T *Bayes_irfs_upper;
  emxArray_real_T *a;
  emxArray_real_T *b0_m;
  emxArray_real_T *b0s1_m;
  emxArray_real_T *b0s1_mj;
  emxArray_real_T *b0s1_v;
  emxArray_real_T *b_a;
  emxArray_real_T *b_betag1;
  emxArray_real_T *b_dummies_all;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_expl_temp;
  emxArray_real_T *b_irfdiffg;
  emxArray_real_T *b_posterior_moments;
  emxArray_real_T *b_prmtr_lag_store;
  emxArray_real_T *b_vjb;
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
  emxArray_real_T *dummies_all;
  emxArray_real_T *dummies_lag_store;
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
  emxArray_real_T *r2;
  emxArray_real_T *r4;
  emxArray_real_T *r5;
  emxArray_real_T *sige2;
  emxArray_real_T *thetag;
  emxArray_real_T *vjb;
  emxArray_real_T *x;
  emxArray_real_T *x_hat;
  emxArray_real_T *x_other_lags;
  emxArray_real_T *y;
  emxArray_real_T *z;
  emxArray_real_T *z11;
  double b_tmp_data[25];
  double tmp_data[25];
  double c_tmp_data[5];
  double f_tmp_data[2];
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
  double o_lambda_smooth;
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
  double *dummies_all_data;
  double *dummies_lag_store_data;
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
  double *vjb_data;
  double *x_data;
  double *x_hat_data;
  double *x_other_lags_data;
  double *y_data;
  double *z11_data;
  double *z_data;
  int b_dummy_eq_size[2];
  int c_dummy_eq_size[2];
  int dummy_eq_size[2];
  int input_sizes[2];
  int result[2];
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
  int d_i;
  int d_loop_ub;
  int e_loop_ub;
  int errors_rows_tmp;
  int f_loop_ub;
  int g_loop_ub;
  int h_loop_ub;
  int has_dummies_size;
  int i;
  int i1;
  int i10;
  int i11;
  int i12;
  int i13;
  int i14;
  int i15;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int i7;
  int i8;
  int i9;
  int i_loop_ub;
  int input_sizes_idx_1;
  int k;
  int l_loop_ub;
  int loop_ub;
  int m;
  int m_loop_ub;
  int n_loop_ub;
  int o_loop_ub;
  int sizes_idx_1;
  int *r7;
  signed char e_tmp_data[14];
  signed char g_tmp_data[14];
  signed char i_tmp_data[14];
  signed char j_tmp_data[14];
  signed char k_tmp_data[14];
  bool b_dummy_eq_data[70];
  bool c_dummy_eq_data[70];
  bool has_dummies_data[5];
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
  o_lambda_smooth = expl_temp.lambda_smooth;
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
      has_dummies_size = isMember(expl_temp.sign_restrictions.data,
        expl_temp.sign_restrictions.size[0], has_dummies_data);
      input_sizes_idx_1 = has_dummies_size;
      for (i = 0; i < input_sizes_idx_1; i++) {
        has_dummies_data[i] = !has_dummies_data[i];
      }

      dummy_eq_data.data = &has_dummies_data[0];
      dummy_eq_data.size = &has_dummies_size;
      dummy_eq_data.allocatedSize = 5;
      dummy_eq_data.numDimensions = 1;
      dummy_eq_data.canFreeData = false;
      if (any(&dummy_eq_data)) {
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
      rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &n_emlrtBCI);
    }

    result[1] = 2;
    indexShapeCheck(opts->norm_sign.size[0], result);
    repelem(opts->norm_sign.data, group_size, norm_sign_z);
    norm_sign_z_data = norm_sign_z->data;

    /* expands the per-side sign (length l) to one entry per raw instrument column (length k) for the IV prior mean below, which is indexed by instrument column rather than by side */
  } else {
    b_input_sizes_idx_1 = opts->norm_sign.size[0];
    loop_ub = norm_sign_z->size[0];
    norm_sign_z->size[0] = opts->norm_sign.size[0];
    emxEnsureCapacity_real_T(norm_sign_z, loop_ub);
    norm_sign_z_data = norm_sign_z->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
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
  emxInit_real_T(&vjb, 2);
  vjb_data = vjb->data;
  vjb->size[0] = 0;
  vjb->size[1] = 0;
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
  emxInit_real_T(&dummies_all, 2);
  dummy_setup_fcn(expl_temp.dummies, expl_temp.dummy_equations.data,
                  expl_temp.dummy_equations.size, expl_temp.dummies1,
                  expl_temp.dummies2, T, endogenous_variables->size[1],
                  dummies_all, b_dummy_eq_data, dummy_eq_size);
  dummies_all_data = dummies_all->data;

  /* dummies and which equations they enter */
  emxInit_real_T(&b_dummies_all, 2);
  loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
  b_dummies_all->size[0] = dummies_all->size[0];
  b_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(b_dummies_all, loop_ub);
  b0_m_data = b_dummies_all->data;
  input_sizes_idx_1 = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= input_sizes_idx_1; i++) {
    b0_m_data[i] = dummies_all_data[i];
  }

  input_sizes[0] = dummy_eq_size[0];
  input_sizes[1] = dummy_eq_size[1];
  loop_ub = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (loop_ub >= 0) {
    memcpy(&c_dummy_eq_data[0], &b_dummy_eq_data[0], (unsigned int)(loop_ub + 1)
           * sizeof(bool));
  }

  emxInit_real_T(&prmtr_point_store, 2);
  emxInit_real_T(&Bayes_irfs, 2);
  emxInit_real_T(&Bayes_irfs_median, 2);
  emxInit_real_T(&Bayes_irfs_lower, 2);
  CLP_fcn(endogenous_variables, expl_temp.block_exogenous_controls, shock_series,
          opts->l, b_dummies_all, c_dummy_eq_data, input_sizes,
          opts->norm_sign.data, opts->norm_sign.size[0], expl_temp.iv,
          expl_temp.h_max, expl_temp.p, expl_temp.ld, expl_temp.leads,
          expl_temp.ps, expl_temp.trend, Bayes_irfs, Bayes_irfs_median,
          prmtr_point_store, Bayes_irfs_lower);
  Bayes_irfs_lower_data = Bayes_irfs_lower->data;
  prmtr_point_store_data = prmtr_point_store->data;
  Bayes_irfs_median_data = Bayes_irfs_median->data;
  if (expl_temp.smoothing == 1.0) {
    b_input_sizes_idx_1 = b_dummies_all->size[0] * b_dummies_all->size[1];
    b_dummies_all->size[0] = dummies_all->size[0];
    b_dummies_all->size[1] = dummies_all->size[1];
    emxEnsureCapacity_real_T(b_dummies_all, b_input_sizes_idx_1);
    b0_m_data = b_dummies_all->data;
    loop_ub = dummies_all->size[0] * dummies_all->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      b0_m_data[b_i] = dummies_all_data[b_i];
    }

    result[0] = dummy_eq_size[0];
    result[1] = dummy_eq_size[1];
    b_input_sizes_idx_1 = dummy_eq_size[0] * dummy_eq_size[1] - 1;
    if (b_input_sizes_idx_1 >= 0) {
      memcpy(&c_dummy_eq_data[0], &b_dummy_eq_data[0], (unsigned int)
             (b_input_sizes_idx_1 + 1) * sizeof(bool));
    }

    CLP_diff_fcn(endogenous_variables, expl_temp.block_exogenous_controls,
                 shock_series, opts->l, b_dummies_all, c_dummy_eq_data, result,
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
    b_loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
    b_dummies_all->size[0] = dummies_all->size[0];
    b_dummies_all->size[1] = dummies_all->size[1];
    emxEnsureCapacity_real_T(b_dummies_all, b_loop_ub);
    b0_m_data = b_dummies_all->data;
    loop_ub = dummies_all->size[0] * dummies_all->size[1] - 1;
    for (i = 0; i <= loop_ub; i++) {
      b0_m_data[i] = dummies_all_data[i];
    }

    b_dummy_eq_size[0] = dummy_eq_size[0];
    b_dummy_eq_size[1] = dummy_eq_size[1];
    b_loop_ub = dummy_eq_size[0] * dummy_eq_size[1] - 1;
    if (b_loop_ub >= 0) {
      memcpy(&c_dummy_eq_data[0], &b_dummy_eq_data[0], (unsigned int)(b_loop_ub
              + 1) * sizeof(bool));
    }

    CLP_fcn(endogenous_variables, expl_temp.block_exogenous_controls,
            shock_series, opts->l, b_dummies_all, c_dummy_eq_data,
            b_dummy_eq_size, opts->norm_sign.data, opts->norm_sign.size[0], 1.0,
            expl_temp.h_max, expl_temp.p, expl_temp.ld, expl_temp.leads,
            expl_temp.ps, expl_temp.trend, Bayes_irfs, Bayes_irfs_median,
            Bayes_irfs_lower, Bayes_irfs_upper);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    Bayes_irfs_median_data = Bayes_irfs_median->data;

    /* ps only affects the iv==0 branch of CLP_fcn, so this call's result (used only for the iv==1 first-stage seed b1) is unaffected by which ps is passed here */
    if (opts->l < 1.0) {
      b_input_sizes_idx_1 = 0;
    } else {
      if (Bayes_irfs_upper->size[1] < 1) {
        rtDynamicBoundsError(1, 1, Bayes_irfs_upper->size[1], &xm_emlrtBCI);
      }

      if ((int)opts->l > Bayes_irfs_upper->size[1]) {
        rtDynamicBoundsError((int)opts->l, 1, Bayes_irfs_upper->size[1],
                             &ym_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)opts->l;
    }

    loop_ub = prmtr1_point_store->size[0] * prmtr1_point_store->size[1];
    prmtr1_point_store->size[0] = b_input_sizes_idx_1;
    b_loop_ub = Bayes_irfs_upper->size[0];
    prmtr1_point_store->size[1] = Bayes_irfs_upper->size[0];
    emxEnsureCapacity_real_T(prmtr1_point_store, loop_ub);
    prmtr1_point_store_data = prmtr1_point_store->data;
    for (i = 0; i < b_loop_ub; i++) {
      for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
        prmtr1_point_store_data[b_i + prmtr1_point_store->size[0] * i] =
          Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * b_i];
      }
    }
  }

  c_input_sizes_idx_1 = b_dummies_all->size[0] * b_dummies_all->size[1];
  b_dummies_all->size[0] = dummies_all->size[0];
  b_dummies_all->size[1] = dummies_all->size[1];
  emxEnsureCapacity_real_T(b_dummies_all, c_input_sizes_idx_1);
  b0_m_data = b_dummies_all->data;
  loop_ub = dummies_all->size[0] * dummies_all->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b0_m_data[i] = dummies_all_data[i];
  }

  c_dummy_eq_size[0] = dummy_eq_size[0];
  c_dummy_eq_size[1] = dummy_eq_size[1];
  c_input_sizes_idx_1 = dummy_eq_size[0] * dummy_eq_size[1] - 1;
  if (c_input_sizes_idx_1 >= 0) {
    memcpy(&c_dummy_eq_data[0], &b_dummy_eq_data[0], (unsigned int)
           (c_input_sizes_idx_1 + 1) * sizeof(bool));
  }

  emxInit_real_T(&sige2, 2);
  b_ARp_fcn(endogenous_variables, b_dummies_all, c_dummy_eq_data,
            c_dummy_eq_size, expl_temp.ld, sige2, Bayes_irfs);
  Bayes_irfs_data = Bayes_irfs->data;
  sige2_data = sige2->data;
  emxFree_real_T(&b_dummies_all);

  /*  Storage */
  d = (double)endogenous_variables->size[1] * (expl_temp.h_max + 1.0);
  if (!(d >= 0.0)) {
    rtNonNegativeError(d, &d_emlrtDCI);
  }

  c_i = (int)floor(d);
  if (d != c_i) {
    rtIntegerError(d, &e_emlrtDCI);
  }

  emxInit_real_T(&prmtr_lag_store, 2);
  c_loop_ub = (int)d;
  loop_ub = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = c_loop_ub;
  d_loop_ub = prmtr_point_store->size[1];
  prmtr_lag_store->size[1] = prmtr_point_store->size[1];
  emxEnsureCapacity_real_T(prmtr_lag_store, loop_ub);
  if (expl_temp.iv == 1.0) {
    if (c_loop_ub != c_i) {
      rtIntegerError(d, &f_emlrtDCI);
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

    loop_ub = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
    prmtr_lag_store->size[0] = c_loop_ub;
    prmtr_lag_store->size[1] = input_sizes[1] + sizes_idx_1;
    emxEnsureCapacity_real_T(prmtr_lag_store, loop_ub);
    loop_ub = prmtr1_lag_store->size[0] * prmtr1_lag_store->size[1];
    prmtr1_lag_store->size[0] = (int)opts->l;
    prmtr1_lag_store->size[1] = prmtr1_point_store->size[1];
    emxEnsureCapacity_real_T(prmtr1_lag_store, loop_ub);
    prmtr1_lag_store_data = prmtr1_lag_store->data;
    loop_ub = (int)opts->l * prmtr1_point_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      prmtr1_lag_store_data[i] = 0.0;
    }
  }

  if (c_loop_ub != c_i) {
    rtIntegerError(d, &g_emlrtDCI);
  }

  if (!(expl_temp.scc_lags >= 0.0)) {
    rtNonNegativeError(expl_temp.scc_lags, &h_emlrtDCI);
  }

  if (expl_temp.scc_lags != (int)floor(expl_temp.scc_lags)) {
    rtIntegerError(expl_temp.scc_lags, &i_emlrtDCI);
  }

  b = ((prmtr_lag_store->size[0] != 0) && (prmtr_lag_store->size[1] != 0));
  if (b) {
    loop_ub = prmtr_lag_store->size[0];
  } else if ((d != 0.0) && ((int)expl_temp.scc_lags != 0)) {
    loop_ub = c_loop_ub;
  } else {
    loop_ub = prmtr_lag_store->size[0];
    if (c_loop_ub > prmtr_lag_store->size[0]) {
      loop_ub = c_loop_ub;
    }
  }

  if ((prmtr_lag_store->size[0] != loop_ub) && ((prmtr_lag_store->size[0] != 0) &&
       (prmtr_lag_store->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  if ((c_loop_ub != loop_ub) && (!(d == 0.0) && ((int)expl_temp.scc_lags != 0)))
  {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }

  empty_non_axis_sizes = (loop_ub == 0);
  if (empty_non_axis_sizes || b) {
    b_input_sizes_idx_1 = prmtr_lag_store->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }

  if (empty_non_axis_sizes || ((d != 0.0) && ((int)expl_temp.scc_lags != 0))) {
    sizes_idx_1 = (int)expl_temp.scc_lags;
  } else {
    sizes_idx_1 = 0;
  }

  emxInit_real_T(&b_prmtr_lag_store, 2);
  b_loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
  b_prmtr_lag_store->size[0] = loop_ub;
  i1 = b_input_sizes_idx_1 + sizes_idx_1;
  b_prmtr_lag_store->size[1] = i1;
  emxEnsureCapacity_real_T(b_prmtr_lag_store, b_loop_ub);
  i2 = b_prmtr_lag_store->size[0];
  loop_ub = prmtr_lag_store->size[0] * prmtr_lag_store->size[1];
  prmtr_lag_store->size[0] = b_prmtr_lag_store->size[0];
  prmtr_lag_store->size[1] = i1;
  emxEnsureCapacity_real_T(prmtr_lag_store, loop_ub);
  prmtr_lag_store_data = prmtr_lag_store->data;
  b_loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    prmtr_lag_store_data[i] = 0.0;
  }

  if (expl_temp.smoothing == 1.0) {
    loop_ub = prmtr_level_store->size[0] * prmtr_level_store->size[1];
    prmtr_level_store->size[0] = b_prmtr_lag_store->size[0];
    prmtr_level_store->size[1] = i1;
    emxEnsureCapacity_real_T(prmtr_level_store, loop_ub);
    prmtr_level_store_data = prmtr_level_store->data;
    for (i = 0; i < b_loop_ub; i++) {
      prmtr_level_store_data[i] = 0.0;
    }
  }

  if (expl_temp.leads == 1.0) {
    L_sc = d * (double)shock_series->size[1];
    if (!(L_sc >= 0.0)) {
      rtNonNegativeError(L_sc, &j_emlrtDCI);
    }

    if (L_sc != (int)L_sc) {
      rtIntegerError(L_sc, &k_emlrtDCI);
    }

    row = (double)shock_series->size[1] * expl_temp.p;
    if (!(row >= 0.0)) {
      rtNonNegativeError(row, &l_emlrtDCI);
    }

    if (row != (int)floor(row)) {
      rtIntegerError(row, &m_emlrtDCI);
    }

    loop_ub = leads_lag_store->size[0] * leads_lag_store->size[1];
    leads_lag_store->size[0] = (int)L_sc;
    leads_lag_store->size[1] = (int)row;
    emxEnsureCapacity_real_T(leads_lag_store, loop_ub);
    leads_lag_store_data = leads_lag_store->data;
    loop_ub = (int)L_sc * (int)row;
    for (i = 0; i < loop_ub; i++) {
      leads_lag_store_data[i] = 0.0;
    }
  }

  /* Dummies: dummies_all (T x d) and dummy_eq (N x d logical, which equations */
  /* each dummy enters) from dummy_setup_fcn.m above; draws of their */
  /* coefficients are kept by horizon and equation for the next sweep */
  dummy_eq_data.data = &b_dummy_eq_data[0];
  dummy_eq_data.size = &dummy_eq_size[0];
  dummy_eq_data.allocatedSize = 70;
  dummy_eq_data.numDimensions = 2;
  dummy_eq_data.canFreeData = false;
  emxInit_boolean_T(&r, 1);
  c_any(&dummy_eq_data, r);
  b_shock_series_data = r->data;
  e_loop_ub = r->size[0];
  has_dummies_size = r->size[0];
  for (i = 0; i < e_loop_ub; i++) {
    has_dummies_data[i] = b_shock_series_data[i];
  }

  /* N x 1 */
  d1 = expl_temp.h_max + 1.0;
  if (!(expl_temp.h_max + 1.0 >= 0.0)) {
    rtNonNegativeError(expl_temp.h_max + 1.0, &n_emlrtDCI);
  }

  i3 = (int)floor(expl_temp.h_max + 1.0);
  if (expl_temp.h_max + 1.0 != i3) {
    rtIntegerError(expl_temp.h_max + 1.0, &o_emlrtDCI);
  }

  emxInit_real_T(&dummies_lag_store, 3);
  f_loop_ub = (int)(expl_temp.h_max + 1.0);
  loop_ub = dummies_lag_store->size[0] * dummies_lag_store->size[1] *
    dummies_lag_store->size[2];
  dummies_lag_store->size[0] = (int)(expl_temp.h_max + 1.0);
  dummies_lag_store->size[1] = dummies_all->size[1];
  dummies_lag_store->size[2] = endogenous_variables->size[1];
  emxEnsureCapacity_real_T(dummies_lag_store, loop_ub);
  dummies_lag_store_data = dummies_lag_store->data;
  loop_ub = (int)(expl_temp.h_max + 1.0) * dummies_all->size[1] *
    endogenous_variables->size[1];
  for (i = 0; i < loop_ub; i++) {
    dummies_lag_store_data[i] = 0.0;
  }

  if (!(expl_temp.MM >= 0.0)) {
    rtNonNegativeError(expl_temp.MM, &p_emlrtDCI);
  }

  b_input_sizes_idx_1 = (int)floor(expl_temp.MM);
  if (expl_temp.MM != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &q_emlrtDCI);
  }

  d2 = opts->l * (double)endogenous_variables->size[1];
  d3 = d2 * (expl_temp.h_max + 1.0);
  if (!(d3 >= 0.0)) {
    rtNonNegativeError(d3, &r_emlrtDCI);
  }

  i4 = (int)floor(d3);
  if (d3 != i4) {
    rtIntegerError(d3, &s_emlrtDCI);
  }

  loop_ub = out->irfmm->size[0] * out->irfmm->size[1];
  c_input_sizes_idx_1 = (int)expl_temp.MM;
  out->irfmm->size[0] = c_input_sizes_idx_1;
  g_loop_ub = (int)d3;
  out->irfmm->size[1] = g_loop_ub;
  emxEnsureCapacity_real_T(out->irfmm, loop_ub);
  loop_ub = c_input_sizes_idx_1 * g_loop_ub;
  for (i = 0; i < loop_ub; i++) {
    out->irfmm->data[i] = 0.0;
  }

  /* Orders of serial correlation reported: 1st, plus L+1 and L+4 for L lagged */
  /* previous-horizon disturbances ([1 2 5] in the baseline with L = 1) */
  L_sc = fmin(expl_temp.scc_lags, expl_temp.h_max);
  out->sc_orders[0] = 1.0;
  out->sc_orders[1] = L_sc + 1.0;
  out->sc_orders[2] = L_sc + 4.0;

  /* MATLAB Coder (no effect in MATLAB) */
  if (c_input_sizes_idx_1 != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &t_emlrtDCI);
  }

  if (c_loop_ub != c_i) {
    rtIntegerError(d, &u_emlrtDCI);
  }

  loop_ub = out->corrmm->size[0] * out->corrmm->size[1];
  out->corrmm->size[0] = c_input_sizes_idx_1;
  out->corrmm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corrmm, loop_ub);
  b_loop_ub = c_input_sizes_idx_1 * c_loop_ub;
  for (i = 0; i < b_loop_ub; i++) {
    out->corrmm->data[i] = 0.0;
  }

  loop_ub = out->corr5mm->size[0] * out->corr5mm->size[1];
  out->corr5mm->size[0] = c_input_sizes_idx_1;
  out->corr5mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr5mm, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    out->corr5mm->data[i] = 0.0;
  }

  loop_ub = out->corr2mm->size[0] * out->corr2mm->size[1];
  out->corr2mm->size[0] = c_input_sizes_idx_1;
  out->corr2mm->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(out->corr2mm, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    out->corr2mm->data[i] = 0.0;
  }

  if (c_input_sizes_idx_1 != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &v_emlrtDCI);
  }

  if (expl_temp.h_max + 1.0 != i3) {
    rtIntegerError(expl_temp.h_max + 1.0, &w_emlrtDCI);
  }

  loop_ub = out->corrhmm->size[0] * out->corrhmm->size[1];
  out->corrhmm->size[0] = c_input_sizes_idx_1;
  out->corrhmm->size[1] = (int)(expl_temp.h_max + 1.0);
  emxEnsureCapacity_real_T(out->corrhmm, loop_ub);
  loop_ub = c_input_sizes_idx_1 * (int)(expl_temp.h_max + 1.0);
  for (i = 0; i < loop_ub; i++) {
    out->corrhmm->data[i] = 0.0;
  }

  if (c_input_sizes_idx_1 != b_input_sizes_idx_1) {
    rtIntegerError(expl_temp.MM, &x_emlrtDCI);
  }

  d4 = (double)endogenous_variables->size[1] * expl_temp.h_max;
  if (!(d4 >= 0.0)) {
    rtNonNegativeError(d4, &y_emlrtDCI);
  }

  i5 = (int)floor(d4);
  if (d4 != i5) {
    rtIntegerError(d4, &ab_emlrtDCI);
  }

  loop_ub = out->thetamm->size[0] * out->thetamm->size[1];
  out->thetamm->size[0] = c_input_sizes_idx_1;
  h_loop_ub = (int)d4;
  out->thetamm->size[1] = h_loop_ub;
  emxEnsureCapacity_real_T(out->thetamm, loop_ub);
  loop_ub = c_input_sizes_idx_1 * h_loop_ub;
  for (i = 0; i < loop_ub; i++) {
    out->thetamm->data[i] = 0.0;
  }

  /*  draws of theta_h (coefficient on the previous-horizon control), h=1..h_max, ac=1 */
  if (expl_temp.smoothing == 1.0) {
    if (c_input_sizes_idx_1 != b_input_sizes_idx_1) {
      rtIntegerError(expl_temp.MM, &bb_emlrtDCI);
    }

    row = (double)(shock_series->size[1] * endogenous_variables->size[1]) *
      (expl_temp.h_max + 1.0);
    if (!(row >= 0.0)) {
      rtNonNegativeError(row, &cb_emlrtDCI);
    }

    if (row != (int)floor(row)) {
      rtIntegerError(row, &db_emlrtDCI);
    }

    loop_ub = out->irfdiffmm->size[0] * out->irfdiffmm->size[1];
    out->irfdiffmm->size[0] = c_input_sizes_idx_1;
    out->irfdiffmm->size[1] = (int)row;
    emxEnsureCapacity_real_T(out->irfdiffmm, loop_ub);
    loop_ub = c_input_sizes_idx_1 * (int)row;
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
  b_strcmp(bv);
  if (!d_any(bv)) {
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
  if (!d_any(bv)) {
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
  emxInit_real_T(&x_hat, 2);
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
  emxInit_real_T(&r1, 2);
  emxInit_real_T(&r2, 1);
  emxInit_int32_T(&r3, 1);
  emxInit_real_T(&r4, 2);
  emxInit_real_T(&r5, 2);
  emxInit_int32_T(&r6, 1);
  emxInit_real_T(&a, 2);
  emxInit_real_T(&betagl1j_tmp, 1);
  emxInit_real_T(&b_irfdiffg, 2);
  emxInit_real_T(&posterior_moments, 1);
  emxInit_boolean_T(&b_shock_series, 2);
  emxInit_real_T(&c_shock_series, 2);
  emxInit_real_T(&b_expl_temp, 2);
  emxInit_real_T(&b_endogenous_variables, 2);
  emxInit_real_T(&b_betag1, 2);
  emxInit_real_T(&b_vjb, 2);
  emxInit_real_T(&b_a, 2);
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
    if (g_loop_ub != i4) {
      rtIntegerError(d3, &eb_emlrtDCI);
    }

    loop_ub = irfg->size[0];
    irfg->size[0] = g_loop_ub;
    emxEnsureCapacity_real_T(irfg, loop_ub);
    irfg_data = irfg->data;
    if (g_loop_ub != i4) {
      rtIntegerError(d3, &eb_emlrtDCI);
    }

    for (i = 0; i < g_loop_ub; i++) {
      irfg_data[i] = 0.0;
    }

    if (c_loop_ub != c_i) {
      rtIntegerError(d, &fb_emlrtDCI);
    }

    loop_ub = corrg->size[0];
    corrg->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(corrg, loop_ub);
    corrg_data = corrg->data;
    if (c_loop_ub != c_i) {
      rtIntegerError(d, &fb_emlrtDCI);
    }

    for (i = 0; i < c_loop_ub; i++) {
      corrg_data[i] = 0.0;
    }

    if (h_loop_ub != i5) {
      rtIntegerError(d4, &gb_emlrtDCI);
    }

    loop_ub = thetag->size[0];
    thetag->size[0] = h_loop_ub;
    emxEnsureCapacity_real_T(thetag, loop_ub);
    thetag_data = thetag->data;
    if (h_loop_ub != i5) {
      rtIntegerError(d4, &gb_emlrtDCI);
    }

    for (i = 0; i < h_loop_ub; i++) {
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

    if (d1 != i3) {
      rtIntegerError(d1, &hb_emlrtDCI);
    }

    loop_ub = corrhg->size[0];
    corrhg->size[0] = f_loop_ub;
    emxEnsureCapacity_real_T(corrhg, loop_ub);
    corrhg_data = corrhg->data;
    if ((int)d1 != i3) {
      rtIntegerError(d1, &hb_emlrtDCI);
    }

    for (i = 0; i < f_loop_ub; i++) {
      corrhg_data[i] = 0.0;
    }

    if (o_smoothing == 1.0) {
      row = (double)(k * N) * (o_h_max + 1.0);
      if (!(row >= 0.0)) {
        rtNonNegativeError(row, &ib_emlrtDCI);
      }

      if (row != (int)floor(row)) {
        rtIntegerError(row, &jb_emlrtDCI);
      }

      b_loop_ub = (int)row;
      loop_ub = irfdiffg->size[0] * irfdiffg->size[1];
      irfdiffg->size[0] = (int)row;
      irfdiffg->size[1] = 1;
      emxEnsureCapacity_real_T(irfdiffg, loop_ub);
      irfdiffg_data = irfdiffg->data;
      for (i = 0; i < b_loop_ub; i++) {
        irfdiffg_data[i] = 0.0;
      }
    }

    if (!(errors_rows >= 0.0)) {
      rtNonNegativeError(-1.0, &kb_emlrtDCI);
    }

    if (errors_rows != (int)errors_rows) {
      rtIntegerError(errors_rows, &lb_emlrtDCI);
    }

    if (c_loop_ub != c_i) {
      rtIntegerError(d, &mb_emlrtDCI);
    }

    i_loop_ub = (int)errors_rows;
    loop_ub = errors_g->size[0] * errors_g->size[1];
    errors_g->size[0] = (int)errors_rows;
    errors_g->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(errors_g, loop_ub);
    errors_g_data = errors_g->data;
    loop_ub = (int)errors_rows * c_loop_ub;
    for (i = 0; i < loop_ub; i++) {
      errors_g_data[i] = 0.0;
    }

    for (h = 0.0; h <= o_h_max; h++) {
      double d5;
      d5 = ((double)T - (o_p + (double)errors_rows_tmp)) - h;
      if (!(d5 >= 0.0)) {
        rtNonNegativeError(d5, &nb_emlrtDCI);
      }

      if (d5 != (int)floor(d5)) {
        rtIntegerError(d5, &ob_emlrtDCI);
      }

      b_errors_hg = (int)d5;
      loop_ub = errors_hg->size[0] * errors_hg->size[1];
      errors_hg->size[0] = (int)d5;
      errors_hg->size[1] = N;
      emxEnsureCapacity_real_T(errors_hg, loop_ub);
      errors_hg_data = errors_hg->data;
      loop_ub = (int)d5 * N;
      for (i = 0; i < loop_ub; i++) {
        errors_hg_data[i] = 0.0;
      }

      for (d_i = 1; d_i <= N; d_i++) {
        double corr_pair[3];
        double d_tmp_data[2];
        double d0;
        double p;
        double sr_first_data;
        int b_b;
        int d_input_sizes_idx_1;
        int e_input_sizes_idx_1;
        int f_input_sizes_idx_1;
        int j_loop_ub;
        int k_loop_ub;
        int n_xnd;
        signed char g_input_sizes_idx_1;
        bool d_dummy_eq_data[14];
        p = o_p;
        if (o_ld == 1.0) {
          p = o_p + 1.0;
          L_sc = ((o_p + 1.0) + 1.0) + h;
          if (L_sc > T) {
            input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &ke_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &xl_emlrtBCI);
            }

            input_sizes_idx_1 = (int)L_sc - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &yl_emlrtBCI);
            }

            loop_ub = T;
          }

          L_sc = ((double)T - h) - 1.0;
          if (((o_p + 1.0) + 1.0) - 1.0 > L_sc) {
            b_input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (((o_p + 1.0) + 1.0) - 1.0 != (int)floor(((o_p + 1.0) + 1.0) -
                 1.0)) {
              rtIntegerError(((o_p + 1.0) + 1.0) - 1.0, &je_emlrtDCI);
            }

            if (((int)(((o_p + 1.0) + 1.0) - 1.0) < 1) || ((int)(((o_p + 1.0) +
                   1.0) - 1.0) > endogenous_variables->size[0])) {
              rtDynamicBoundsError((int)(((o_p + 1.0) + 1.0) - 1.0), 1,
                                   endogenous_variables->size[0], &vl_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(((o_p + 1.0) + 1.0) - 1.0) - 1;
            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &wl_emlrtBCI);
            }

            b_loop_ub = (int)L_sc;
          }

          if (d_i > N) {
            rtDynamicBoundsError(d_i, 1, N, &o_emlrtBCI);
          }

          d_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
          c_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
          if ((d_input_sizes_idx_1 != c_input_sizes_idx_1) &&
              ((d_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1, c_input_sizes_idx_1,
              &b_emlrtECI);
          }

          if (d_input_sizes_idx_1 == c_input_sizes_idx_1) {
            loop_ub = y->size[0];
            y->size[0] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(y, loop_ub);
            y_data = y->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              y_data[i] = endogenous_variables_data[(input_sizes_idx_1 + i) +
                endogenous_variables->size[0] * (d_i - 1)] -
                endogenous_variables_data[(b_input_sizes_idx_1 + i) +
                endogenous_variables->size[0] * (d_i - 1)];
            }
          } else {
            binary_expand_op_9(y, endogenous_variables, input_sizes_idx_1,
                               loop_ub, d_i, b_input_sizes_idx_1, b_loop_ub);
            y_data = y->data;
          }
        } else {
          L_sc = (o_p + 1.0) + h;
          if (L_sc > T) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &le_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
            {
              rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size[0],
                                   &bm_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)L_sc - 1;
            if ((T < 1) || (T > endogenous_variables->size[0])) {
              rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                                   &cm_emlrtBCI);
            }

            loop_ub = T;
          }

          if (d_i > N) {
            rtDynamicBoundsError(d_i, 1, N, &am_emlrtBCI);
          }

          b_loop_ub = loop_ub - c_input_sizes_idx_1;
          loop_ub = y->size[0];
          y->size[0] = b_loop_ub;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (i = 0; i < b_loop_ub; i++) {
            y_data[i] = endogenous_variables_data[(c_input_sizes_idx_1 + i) +
              endogenous_variables->size[0] * (d_i - 1)];
          }
        }

        if (o_iv == 1.0) {
          bool b2;
          if (N < 1) {
            rtDynamicBoundsError(1, 1, N, &p_emlrtBCI);
          }

          n_xnd = endogenous_variables->size[0];
          loop_ub = betag1j->size[0];
          betag1j->size[0] = endogenous_variables->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          for (i = 0; i < n_xnd; i++) {
            betag1j_data[i] = opts->norm_sign.data[0] *
              endogenous_variables_data[i];
          }

          loop_ub = instrumented_variables->size[0] *
            instrumented_variables->size[1];
          instrumented_variables->size[0] = endogenous_variables->size[0];
          instrumented_variables->size[1] = 1;
          emxEnsureCapacity_real_T(instrumented_variables, loop_ub);
          instrumented_variables_data = instrumented_variables->data;
          for (i = 0; i < n_xnd; i++) {
            instrumented_variables_data[i] = betag1j_data[i];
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
                for (i = 0; i <= b_loop_ub; i++) {
                  grp_data[i] = L_sc + (double)i;
                }
              } else {
                eml_float_colon(L_sc, row, grp);
                grp_data = grp->data;
              }

              /* side m's own group of instrument columns within shock_series */
              if (m + 1 > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &q_emlrtBCI);
              }

              loop_ub = betag1j->size[0];
              betag1j->size[0] = n_xnd;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (i = 0; i < n_xnd; i++) {
                betag1j_data[i] = opts->norm_sign.data[m] *
                  endogenous_variables_data[i];
              }

              b_loop_ub = shock_series->size[0];
              loop_ub = b_shock_series->size[0] * b_shock_series->size[1];
              b_shock_series->size[0] = shock_series->size[0];
              c_input_sizes_idx_1 = grp->size[1];
              b_shock_series->size[1] = grp->size[1];
              emxEnsureCapacity_boolean_T(b_shock_series, loop_ub);
              b_shock_series_data = b_shock_series->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  if (grp_data[i] != (int)floor(grp_data[i])) {
                    rtIntegerError(grp_data[i], &pb_emlrtDCI);
                  }

                  loop_ub = (int)grp_data[i];
                  if ((loop_ub < 1) || (loop_ub > k)) {
                    rtDynamicBoundsError(loop_ub, 1, k, &r_emlrtBCI);
                  }

                  b_shock_series_data[b_i + b_shock_series->size[0] * i] =
                    (shock_series_data[b_i + shock_series->size[0] * (loop_ub -
                      1)] > 0.0);
                }
              }

              c_any(b_shock_series, r);
              b_shock_series_data = r->data;
              if ((n_xnd != r->size[0]) && ((n_xnd != 1) && (r->size[0] != 1)))
              {
                emlrtDimSizeImpxCheckR2021b(n_xnd, r->size[0], &c_emlrtECI);
              }

              if (betag1j->size[0] == r->size[0]) {
                for (i = 0; i < n_xnd; i++) {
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
                b_input_sizes_idx_1 = instrumented_variables->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                c_input_sizes_idx_1 = 1;
              } else {
                c_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              input_sizes_idx_1 = b_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    instrumented_variables_data[b_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                    b_input_sizes_idx_1] = betag1j_data[b_i];
                }
              }

              loop_ub = instrumented_variables->size[0] *
                instrumented_variables->size[1];
              instrumented_variables->size[0] = b_prmtr_lag_store->size[0];
              instrumented_variables->size[1] = input_sizes_idx_1;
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
            input_sizes_idx_1 = 0;
            b_loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &jd_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(p + 1.0), 1,
                                   instrumented_variables->size[0], &mj_emlrtBCI);
            }

            input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1,
                                   instrumented_variables->size[0], &nj_emlrtBCI);
            }

            b_loop_ub = (int)sr_first_data;
          }

          if (p > sr_first_data - 1.0) {
            d_input_sizes_idx_1 = 0;
            b_input_sizes_idx_1 = 0;
          } else {
            if (p != (int)floor(p)) {
              rtIntegerError(p, &id_emlrtDCI);
            }

            if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                   &kj_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)p - 1;
            if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0) >
                 instrumented_variables->size[0])) {
              rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                   instrumented_variables->size[0], &lj_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
          }

          f_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
          c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
          if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
              ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
            emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1, c_input_sizes_idx_1,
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
            for (i = 0; i <= loop_ub; i++) {
              grp_data[i] = (double)i + 1.0;
            }
          }

          if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = f_input_sizes_idx_1;
            b_loop_ub = instrumented_variables->size[1];
            Bayes_irfs->size[1] = instrumented_variables->size[1];
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < b_loop_ub; i++) {
              for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                  instrumented_variables_data[(input_sizes_idx_1 + b_i) +
                  instrumented_variables->size[0] * i] -
                  instrumented_variables_data[(d_input_sizes_idx_1 + b_i) +
                  instrumented_variables->size[0] * i];
              }
            }
          } else {
            binary_expand_op_10(Bayes_irfs, instrumented_variables,
                                input_sizes_idx_1, b_loop_ub,
                                d_input_sizes_idx_1, b_input_sizes_idx_1);
            Bayes_irfs_data = Bayes_irfs->data;
          }

          if (!(L_sc >= 0.0)) {
            rtNonNegativeError(L_sc, &qb_emlrtDCI);
          }

          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &rb_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (i = 0; i < b_loop_ub; i++) {
            posterior_moments_data[i] = grp_data[i];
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
            b_input_sizes_idx_1 = Bayes_irfs->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((int)L_sc != 0)) {
            g_input_sizes_idx_1 = 1;
          } else {
            g_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((Bayes_irfs_median->size[0] != 0) &&
               (Bayes_irfs_median->size[1] != 0))) {
            sizes_idx_1 = Bayes_irfs_median->size[1];
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_loop_ub;
          x->size[1] = (b_input_sizes_idx_1 + g_input_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i = 0; i < b_loop_ub; i++) {
              x_data[i + x->size[0] * b_i] = Bayes_irfs_data[i + b_loop_ub * b_i];
            }
          }

          loop_ub = g_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              x_data[b_i + x->size[0] * b_input_sizes_idx_1] = 1.0;
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i = 0; i < b_loop_ub; i++) {
              x_data[i + x->size[0] * ((b_i + b_input_sizes_idx_1) +
                g_input_sizes_idx_1)] = Bayes_irfs_median_data[i + b_loop_ub *
                b_i];
            }
          }

          b2 = !isequal(expl_temp.block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &hd_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &ij_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &jj_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (expl_temp.block_exogenous_controls->size
                   [1] != 0)) {
                c_input_sizes_idx_1 = b_loop_ub;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (b_loop_ub > x->size[0]) {
                  c_input_sizes_idx_1 = b_loop_ub;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              g_input_sizes_idx_1 = (signed char)
                expl_temp.block_exogenous_controls->size[1];
            } else {
              g_input_sizes_idx_1 = 0;
            }

            loop_ub = b_expl_temp->size[0] * b_expl_temp->size[1];
            b_expl_temp->size[0] = b_loop_ub;
            sizes_idx_1 = expl_temp.block_exogenous_controls->size[1];
            b_expl_temp->size[1] = expl_temp.block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_expl_temp, loop_ub);
            b0_m_data = b_expl_temp->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                b0_m_data[b_i + b_expl_temp->size[0] * i] =
                  expl_temp.block_exogenous_controls->data[(b_input_sizes_idx_1
                  + b_i) + expl_temp.block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
            k_loop_ub = input_sizes_idx_1 + g_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = k_loop_ub;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                  x_data[b_i + c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = g_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                  input_sizes_idx_1)] = b0_m_data[b_i + c_input_sizes_idx_1 * i];
              }
            }

            j_loop_ub = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = k_loop_ub;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              x_data[b_i] = Bayes_irfs_median_data[b_i];
            }

            if ((o_ld == 1.0) && (o_ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &gd_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &gj_emlrtBCI);
                }

                input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &hj_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                d_input_sizes_idx_1 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &fd_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p >
                                     expl_temp.block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ej_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &fj_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              f_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
              c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
              if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                  ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                  c_input_sizes_idx_1, &e_emlrtECI);
              }

              L_sc = (double)(x->size[1] -
                              expl_temp.block_exogenous_controls->size[1]) + 1.0;
              if (L_sc > x->size[1]) {
                e_input_sizes_idx_1 = 0;
                k_loop_ub = 0;
              } else {
                loop_ub = (int)L_sc;
                if ((L_sc < 1.0) || (loop_ub > k_loop_ub)) {
                  rtDynamicBoundsError(loop_ub, 1, k_loop_ub, &cj_emlrtBCI);
                }

                e_input_sizes_idx_1 = loop_ub - 1;
                if (k_loop_ub < 1) {
                  rtDynamicBoundsError(k_loop_ub, 1, k_loop_ub, &dj_emlrtBCI);
                }
              }

              if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = f_input_sizes_idx_1;
                r1->size[1] = expl_temp.block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (i = 0; i < sizes_idx_1; i++) {
                  for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                    b0_m_data[b_i + r1->size[0] * i] =
                      expl_temp.block_exogenous_controls->data
                      [(input_sizes_idx_1 + b_i) +
                      expl_temp.block_exogenous_controls->size[0] * i] -
                      expl_temp.block_exogenous_controls->data
                      [(d_input_sizes_idx_1 + b_i) +
                      expl_temp.block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_7(r1, &expl_temp, input_sizes_idx_1, b_loop_ub,
                                   d_input_sizes_idx_1, b_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = k_loop_ub - e_input_sizes_idx_1;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &f_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (i = 0; i < j_loop_ub; i++) {
                  x_data[i + x->size[0] * (e_input_sizes_idx_1 + b_i)] =
                    b0_m_data[i + input_sizes[0] * b_i];
                }
              }
            }
          }

          for (j = 1.0; j <= o_p; j++) {
            if (o_ps == 0.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &dc_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                  rtDynamicBoundsError((int)L_sc, 1, n_xnd, &ub_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > n_xnd)) {
                  rtDynamicBoundsError((int)row, 1, n_xnd, &vb_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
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

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              betag1j_data = b_endogenous_variables->data;
              for (i = 0; i < N; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(b_input_sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = c_input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i] =
                    x_data[i + e_input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    c_input_sizes_idx_1)] = betag1j_data[b_i +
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

            if (o_ld == 1.0) {
              if (o_ps == 1.0) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &ac_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &mb_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &nb_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &yb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &kb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &lb_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                if (d_i > N) {
                  rtDynamicBoundsError(d_i, 1, N, &s_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                    ((d_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                    c_input_sizes_idx_1, &g_emlrtECI);
                }

                if (d_input_sizes_idx_1 == c_input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = d_input_sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (i = 0; i < d_input_sizes_idx_1; i++) {
                    betag1j_data[i] = endogenous_variables_data
                      [(input_sizes_idx_1 + i) + endogenous_variables->size[0] *
                      (d_i - 1)] - endogenous_variables_data
                      [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     input_sizes_idx_1, loop_ub, d_i,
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
                  b_input_sizes_idx_1 = x->size[1];
                } else {
                  b_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  sizes_idx_1 = 1;
                } else {
                  sizes_idx_1 = 0;
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = b_loop_ub;
                c_input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i]
                      = x_data[b_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      b_input_sizes_idx_1] = betag1j_data[b_i];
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
              } else {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &cc_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &sb_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &tb_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &bc_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &qb_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &rb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                f_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                    ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    c_input_sizes_idx_1, &j_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  j_loop_ub = 0;
                  e_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &ob_emlrtBCI);
                  }

                  j_loop_ub = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &pb_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = x->size[1];
                }

                if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = f_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < N; i++) {
                    for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                      Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                        endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                        endogenous_variables->size[0] * i] -
                        endogenous_variables_data[(d_input_sizes_idx_1 + b_i) +
                        endogenous_variables->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      input_sizes_idx_1, b_loop_ub,
                                      d_input_sizes_idx_1, b_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = e_input_sizes_idx_1 - j_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &k_emlrtECI);
                input_sizes[0] = x->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (i = 0; i < b_loop_ub; i++) {
                    x_data[i + x->size[0] * (j_loop_ub + b_i)] =
                      Bayes_irfs_data[i + input_sizes[0] * b_i];
                  }
                }
              }
            }

            if (o_ps == 1.0) {
              if (d_i == 1) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &vb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &cb_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &db_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 2) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  d_input_sizes_idx_1 = 1;
                  b_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  e_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (b_input_sizes_idx_1 -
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

                c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                if ((c_input_sizes_idx_1 != e_input_sizes_idx_1) &&
                    ((c_input_sizes_idx_1 != 0) && (b_input_sizes_idx_1 -
                      d_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  f_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (b_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  g_input_sizes_idx_1 = (signed char)(b_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  g_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = c_input_sizes_idx_1;
                b_loop_ub = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
                b_loop_ub = f_input_sizes_idx_1 + g_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                  for (i = 0; i < e_input_sizes_idx_1; i++) {
                    Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i]
                      = x_other_lags_data[i + e_input_sizes_idx_1 * b_i];
                  }
                }

                loop_ub = g_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i
                      + f_input_sizes_idx_1)] = betag1j_data[b_i +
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
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &xb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &ib_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &jb_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (d_i - 1 > N) {
                  rtDynamicBoundsError(d_i - 1, 1, N, &eb_emlrtBCI);
                }

                if (L_sc > row) {
                  c_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &wb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > n_xnd)) {
                    rtDynamicBoundsError((int)L_sc, 1, n_xnd, &gb_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > n_xnd)) {
                    rtDynamicBoundsError((int)row, 1, n_xnd, &hb_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                if (d_i + 1 > N) {
                  d_input_sizes_idx_1 = 0;
                  f_input_sizes_idx_1 = 0;
                } else {
                  if (d_i + 1 > N) {
                    rtDynamicBoundsError(d_i + 1, 1, N, &fb_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = d_i;
                  f_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  j_loop_ub = x_other_lags->size[0];
                } else {
                  j_loop_ub = loop_ub - input_sizes_idx_1;
                  if (j_loop_ub == 0) {
                    b_loop_ub = b_input_sizes_idx_1 - c_input_sizes_idx_1;
                    if ((b_loop_ub != 0) && (f_input_sizes_idx_1 -
                         d_input_sizes_idx_1 != 0)) {
                      j_loop_ub = b_loop_ub;
                    } else {
                      j_loop_ub = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        j_loop_ub = loop_ub - input_sizes_idx_1;
                      }

                      if (b_loop_ub > j_loop_ub) {
                        j_loop_ub = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != j_loop_ub) && ((x_other_lags->
                      size[0] != 0) && (x_other_lags->size[1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - input_sizes_idx_1;
                if ((b_loop_ub != j_loop_ub) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_input_sizes_idx_1 -= c_input_sizes_idx_1;
                if ((b_input_sizes_idx_1 != j_loop_ub) && ((b_input_sizes_idx_1
                      != 0) && (f_input_sizes_idx_1 - d_input_sizes_idx_1 != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (j_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  e_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  e_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  g_input_sizes_idx_1 = (signed char)(d_i - 1);
                } else {
                  g_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((b_input_sizes_idx_1 != 0) &&
                     (f_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  b_sizes_idx_1 = (signed char)(f_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  b_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = b_loop_ub;
                b_endogenous_variables->size[1] = d_i - 1;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                for (i = 0; i <= d_i - 2; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = b_input_sizes_idx_1;
                b_loop_ub = f_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = endogenous_variables_data[(c_input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = j_loop_ub;
                b_loop_ub = (e_input_sizes_idx_1 + g_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                  for (i = 0; i < j_loop_ub; i++) {
                    Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i]
                      = x_other_lags_data[i + j_loop_ub * b_i];
                  }
                }

                loop_ub = g_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < j_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i
                      + e_input_sizes_idx_1)] = betag1j_data[b_i + j_loop_ub * i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < j_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      ((i + e_input_sizes_idx_1) + g_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[b_i + j_loop_ub * i];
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
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &ub_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc >
                                        expl_temp.block_exogenous_controls->
                                        size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ab_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row >
                                       expl_temp.block_exogenous_controls->size
                                       [0])) {
                  rtDynamicBoundsError((int)row, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &bb_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                c_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != 0) &&
                    (expl_temp.block_exogenous_controls->size[1] != 0)) {
                  c_input_sizes_idx_1 = b_loop_ub;
                } else {
                  c_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    c_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                d_input_sizes_idx_1 = x->size[1];
              } else {
                d_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)
                  expl_temp.block_exogenous_controls->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              sizes_idx_1 = expl_temp.block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] =
                expl_temp.block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    expl_temp.block_exogenous_controls->data
                    [(b_input_sizes_idx_1 + b_i) +
                    expl_temp.block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
              k_loop_ub = d_input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = k_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < d_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                    x_data[b_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    d_input_sizes_idx_1)] = b_prmtr_lag_store_data[b_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              e_input_sizes_idx_1 = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = k_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (b_i = 0; b_i < loop_ub; b_i++) {
                x_data[b_i] = Bayes_irfs_median_data[b_i];
              }

              if ((o_ld == 1.0) && (o_ps == 0.0)) {
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &tb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &x_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &y_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &sb_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &v_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &w_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                f_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                    ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    c_input_sizes_idx_1, &h_emlrtECI);
                }

                L_sc = (double)(x->size[1] -
                                expl_temp.block_exogenous_controls->size[1]) +
                  1.0;
                if (L_sc > x->size[1]) {
                  j_loop_ub = 0;
                  k_loop_ub = 0;
                } else {
                  loop_ub = (int)L_sc;
                  if ((L_sc < 1.0) || (loop_ub > k_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, k_loop_ub, &t_emlrtBCI);
                  }

                  j_loop_ub = loop_ub - 1;
                  if (k_loop_ub < 1) {
                    rtDynamicBoundsError(k_loop_ub, 1, k_loop_ub, &u_emlrtBCI);
                  }
                }

                if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = f_input_sizes_idx_1;
                  Bayes_irfs->size[1] = expl_temp.block_exogenous_controls->
                    size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < sizes_idx_1; i++) {
                    for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                      Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                        expl_temp.block_exogenous_controls->data
                        [(input_sizes_idx_1 + b_i) +
                        expl_temp.block_exogenous_controls->size[0] * i] -
                        expl_temp.block_exogenous_controls->data
                        [(d_input_sizes_idx_1 + b_i) +
                        expl_temp.block_exogenous_controls->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, &expl_temp, input_sizes_idx_1,
                                     b_loop_ub, d_input_sizes_idx_1,
                                     b_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = k_loop_ub - j_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &i_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (i = 0; i < e_input_sizes_idx_1; i++) {
                    x_data[i + x->size[0] * (j_loop_ub + b_i)] =
                      Bayes_irfs_data[i + input_sizes[0] * b_i];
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
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              for (i = 0; i < b_loop_ub; i++) {
                Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i] =
                  x_data[i + b_loop_ub * b_i];
              }
            }

            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              for (i = 0; i < b_loop_ub; i++) {
                Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * (b_i +
                  c_input_sizes_idx_1)] = x_other_lags_data[i + b_loop_ub * b_i];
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
            b_input_sizes_idx_1 = x->size[1];
          } else {
            b_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((loop_ub != 0) && (l != 0.0))) {
            sizes_idx_1 = (int)l;
          } else {
            sizes_idx_1 = 0;
          }

          loop_ub = x_hat->size[0] * x_hat->size[1];
          x_hat->size[0] = b_loop_ub;
          b_b = b_input_sizes_idx_1 + sizes_idx_1;
          x_hat->size[1] = b_b;
          emxEnsureCapacity_real_T(x_hat, loop_ub);
          x_hat_data = x_hat->data;
          for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
            for (i = 0; i < b_loop_ub; i++) {
              x_hat_data[i + x_hat->size[0] * b_i] = x_data[i + b_loop_ub * b_i];
            }
          }

          for (b_i = 0; b_i < sizes_idx_1; b_i++) {
            for (i = 0; i < b_loop_ub; i++) {
              x_hat_data[i + x_hat->size[0] * (b_i + b_input_sizes_idx_1)] = 0.0;
            }
          }

          if (p + 1.0 > sr_first_data) {
            b_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ed_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &aj_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &bj_emlrtBCI);
            }

            loop_ub = (int)sr_first_data;
          }

          if (l + 1.0 > x->size[1]) {
            f_input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
          } else {
            if ((int)(l + 1.0) > x->size[1]) {
              rtDynamicBoundsError((int)(l + 1.0), 1, x->size[1], &yi_emlrtBCI);
            }

            f_input_sizes_idx_1 = (int)(l + 1.0) - 1;
            c_input_sizes_idx_1 = x->size[1];
          }

          b_loop_ub = loop_ub - b_input_sizes_idx_1;
          b = ((b_loop_ub != 0) && (shock_series->size[1] != 0));
          if (b) {
            input_sizes_idx_1 = b_loop_ub;
          } else if ((x->size[0] != 0) && (c_input_sizes_idx_1 -
                      f_input_sizes_idx_1 != 0)) {
            input_sizes_idx_1 = x->size[0];
          } else {
            if (b_loop_ub >= 0) {
              input_sizes_idx_1 = b_loop_ub;
            } else {
              input_sizes_idx_1 = 0;
            }

            if (x->size[0] > input_sizes_idx_1) {
              input_sizes_idx_1 = x->size[0];
            }
          }

          if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
               (shock_series->size[1] != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((x->size[0] != input_sizes_idx_1) && ((x->size[0] != 0) &&
               (c_input_sizes_idx_1 - f_input_sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b) {
            g_input_sizes_idx_1 = (signed char)shock_series->size[1];
          } else {
            g_input_sizes_idx_1 = 0;
          }

          if (empty_non_axis_sizes || ((x->size[0] != 0) && (c_input_sizes_idx_1
                - f_input_sizes_idx_1 != 0))) {
            d_input_sizes_idx_1 = c_input_sizes_idx_1 - f_input_sizes_idx_1;
          } else {
            d_input_sizes_idx_1 = 0;
          }

          loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
          c_shock_series->size[0] = b_loop_ub;
          c_shock_series->size[1] = k;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          b0_m_data = c_shock_series->data;
          for (i = 0; i < k; i++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[b_i + c_shock_series->size[0] * i] = shock_series_data
                [(b_input_sizes_idx_1 + b_i) + shock_series->size[0] * i];
            }
          }

          b_input_sizes_idx_1 = x->size[0];
          loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
          Bayes_irfs_median->size[0] = x->size[0];
          b_loop_ub = c_input_sizes_idx_1 - f_input_sizes_idx_1;
          Bayes_irfs_median->size[1] = b_loop_ub;
          emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          for (i = 0; i < b_loop_ub; i++) {
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                x_data[b_i + x->size[0] * (f_input_sizes_idx_1 + i)];
            }
          }

          loop_ub = z->size[0] * z->size[1];
          z->size[0] = input_sizes_idx_1;
          f_input_sizes_idx_1 = g_input_sizes_idx_1 + d_input_sizes_idx_1;
          z->size[1] = f_input_sizes_idx_1;
          emxEnsureCapacity_real_T(z, loop_ub);
          z_data = z->data;
          loop_ub = g_input_sizes_idx_1;
          for (i = 0; i < loop_ub; i++) {
            for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
              z_data[b_i + z->size[0] * i] = b0_m_data[b_i + input_sizes_idx_1 *
                i];
            }
          }

          for (b_i = 0; b_i < d_input_sizes_idx_1; b_i++) {
            for (i = 0; i < input_sizes_idx_1; i++) {
              z_data[i + z->size[0] * (b_i + g_input_sizes_idx_1)] =
                Bayes_irfs_median_data[i + input_sizes_idx_1 * b_i];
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
                  rtIntegerError(L_sc, &ec_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &xb_emlrtBCI);
                }

                b_loop_ub = (int)L_sc - 1;
                if (row != (int)floor(row)) {
                  rtIntegerError(row, &fc_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > (int)errors_rows)) {
                  rtDynamicBoundsError((int)row, 1, (int)errors_rows,
                                       &yb_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              c_input_sizes_idx_1 = (int)((double)N * j + (double)d_i);
              if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > c_loop_ub))
              {
                rtDynamicBoundsError(c_input_sizes_idx_1, 1, c_loop_ub,
                                     &wb_emlrtBCI);
              }

              b_input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                betag1j_data[b_i] = errors_g_data[(b_loop_ub + b_i) +
                  errors_g->size[0] * (c_input_sizes_idx_1 - 1)];
              }

              b = ((x_hat->size[0] != 0) && (x_hat->size[1] != 0));
              if (b) {
                b_loop_ub = x_hat->size[0];
              } else if (b_input_sizes_idx_1 != 0) {
                b_loop_ub = b_input_sizes_idx_1;
              } else {
                b_loop_ub = x_hat->size[0];
                if (x_hat->size[0] < 0) {
                  b_loop_ub = 0;
                }
              }

              if ((x_hat->size[0] != b_loop_ub) && ((x_hat->size[0] != 0) &&
                   (x_hat->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((b_input_sizes_idx_1 != b_loop_ub) && (b_input_sizes_idx_1 !=
                   0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x_hat->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    x_hat_data[b_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                    c_input_sizes_idx_1] = betag1j_data[b_i];
                }
              }

              loop_ub = x_hat->size[0] * x_hat->size[1];
              x_hat->size[0] = b_prmtr_lag_store->size[0];
              x_hat->size[1] = b_input_sizes_idx_1;
              emxEnsureCapacity_real_T(x_hat, loop_ub);
              x_hat_data = x_hat->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_hat_data[i] = b_prmtr_lag_store_data[i];
              }

              j++;
            }
          }

          n_xnd = x_hat->size[1];
          loop_ub = z11->size[0] * z11->size[1];
          z11->size[0] = z->size[0];
          z11->size[1] = f_input_sizes_idx_1;
          emxEnsureCapacity_real_T(z11, loop_ub);
          z11_data = z11->data;
          loop_ub = z->size[0] * z->size[1];
          for (i = 0; i < loop_ub; i++) {
            z11_data[i] = z_data[i];
          }

          if (e_loop_ub < 1) {
            rtDynamicBoundsError(1, 1, e_loop_ub, &ac_emlrtBCI);
          }

          if (has_dummies_data[0]) {
            L_sc = (p + 1.0) + h;
            if (L_sc > T) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &dd_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > dummies_all->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, dummies_all->size[0],
                                     &wi_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)L_sc - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &xi_emlrtBCI);
              }

              loop_ub = T;
            }

            if (dummy_eq_size[0] < 1) {
              rtDynamicBoundsError(1, 1, dummy_eq_size[0], &bc_emlrtBCI);
            }

            b_loop_ub = dummy_eq_size[1];
            sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
            for (i = 0; i < b_loop_ub; i++) {
              b = b_dummy_eq_data[dummy_eq_size[0] * i];
              if (b) {
                sizes_idx_1++;
                i_tmp_data[c_input_sizes_idx_1] = (signed char)i;
                c_input_sizes_idx_1++;
              }
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = b_loop_ub;
            Bayes_irfs->size[1] = sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                g_input_sizes_idx_1 = i_tmp_data[i];
                if ((g_input_sizes_idx_1 < 0) || (g_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(g_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &cc_emlrtBCI);
                }

                Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                  dummies_all_data[(b_input_sizes_idx_1 + b_i) +
                  dummies_all->size[0] * g_input_sizes_idx_1];
              }
            }

            b = ((z->size[0] != 0) && (z->size[1] != 0));
            if (b) {
              b_input_sizes_idx_1 = z->size[0];
            } else if ((b_loop_ub != 0) && (sizes_idx_1 != 0)) {
              b_input_sizes_idx_1 = b_loop_ub;
            } else {
              b_input_sizes_idx_1 = z->size[0];
              if (b_loop_ub > z->size[0]) {
                b_input_sizes_idx_1 = b_loop_ub;
              }
            }

            if ((z->size[0] != b_input_sizes_idx_1) && ((z->size[0] != 0) &&
                 (z->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              c_input_sizes_idx_1 = z->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (!empty_non_axis_sizes && ((b_loop_ub == 0) || (sizes_idx_1 == 0)))
            {
              sizes_idx_1 = 0;
            }

            loop_ub = z11->size[0] * z11->size[1];
            z11->size[0] = b_input_sizes_idx_1;
            z11->size[1] = c_input_sizes_idx_1 + sizes_idx_1;
            emxEnsureCapacity_real_T(z11, loop_ub);
            z11_data = z11->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                z11_data[b_i + z11->size[0] * i] = z_data[b_i +
                  b_input_sizes_idx_1 * i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                z11_data[b_i + z11->size[0] * (i + c_input_sizes_idx_1)] =
                  Bayes_irfs_data[b_i + b_input_sizes_idx_1 * i];
              }
            }
          }

          if (o_leads == 1.0) {
            for (j = 1.0; j <= fmin(o_p, h); j++) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &gc_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &dc_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (row != (int)row) {
                  rtIntegerError(row, &hc_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &ec_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x_hat->size[0] != 0) && (x_hat->size[1] != 0));
              if (b) {
                c_input_sizes_idx_1 = x_hat->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
                  c_input_sizes_idx_1 = b_loop_ub;
                } else {
                  c_input_sizes_idx_1 = x_hat->size[0];
                  if (b_loop_ub > x_hat->size[0]) {
                    c_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x_hat->size[0] != c_input_sizes_idx_1) && ((x_hat->size[0] !=
                    0) && (x_hat->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                f_input_sizes_idx_1 = x_hat->size[1];
              } else {
                f_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (b_i = 0; b_i < k; b_i++) {
                for (i = 0; i < b_loop_ub; i++) {
                  b0_m_data[i + c_shock_series->size[0] * b_i] =
                    shock_series_data[(b_input_sizes_idx_1 + i) +
                    shock_series->size[0] * b_i];
                }
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
              b_loop_ub = f_input_sizes_idx_1 + g_input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < f_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    x_hat_data[b_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  b_prmtr_lag_store_data[i + b_prmtr_lag_store->size[0] * (b_i +
                    f_input_sizes_idx_1)] = b0_m_data[i + c_input_sizes_idx_1 *
                    b_i];
                }
              }

              loop_ub = x_hat->size[0] * x_hat->size[1];
              x_hat->size[0] = b_prmtr_lag_store->size[0];
              x_hat->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(x_hat, loop_ub);
              x_hat_data = x_hat->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                x_hat_data[i] = b_prmtr_lag_store_data[i];
              }
            }
          }

          if (d_i > e_loop_ub) {
            rtDynamicBoundsError(d_i, 1, e_loop_ub, &fc_emlrtBCI);
          }

          if (has_dummies_data[d_i - 1]) {
            L_sc = (p + 1.0) + h;
            if (L_sc > T) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &cd_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > dummies_all->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, dummies_all->size[0],
                                     &ui_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)L_sc - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &vi_emlrtBCI);
              }

              loop_ub = T;
            }

            if (d_i > dummy_eq_size[0]) {
              rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &gc_emlrtBCI);
            }

            b_loop_ub = dummy_eq_size[1];
            d_input_sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b = b_dummy_eq_data[(d_i + dummy_eq_size[0] * b_i) - 1];
              if (b) {
                d_input_sizes_idx_1++;
                j_tmp_data[c_input_sizes_idx_1] = (signed char)b_i;
                c_input_sizes_idx_1++;
              }
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = b_loop_ub;
            Bayes_irfs->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                g_input_sizes_idx_1 = j_tmp_data[i];
                if ((g_input_sizes_idx_1 < 0) || (g_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(g_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &hc_emlrtBCI);
                }

                Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                  dummies_all_data[(b_input_sizes_idx_1 + b_i) +
                  dummies_all->size[0] * g_input_sizes_idx_1];
              }
            }

            b = ((x_hat->size[0] != 0) && (x_hat->size[1] != 0));
            if (b) {
              b_input_sizes_idx_1 = x_hat->size[0];
            } else if ((b_loop_ub != 0) && (d_input_sizes_idx_1 != 0)) {
              b_input_sizes_idx_1 = b_loop_ub;
            } else {
              b_input_sizes_idx_1 = x_hat->size[0];
              if (b_loop_ub > x_hat->size[0]) {
                b_input_sizes_idx_1 = b_loop_ub;
              }
            }

            if ((x_hat->size[0] != b_input_sizes_idx_1) && ((x_hat->size[0] != 0)
                 && (x_hat->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (d_input_sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              c_input_sizes_idx_1 = x_hat->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (d_input_sizes_idx_1 != 0))) {
              sizes_idx_1 = d_input_sizes_idx_1;
            } else {
              sizes_idx_1 = 0;
            }

            loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
            b_prmtr_lag_store->size[0] = b_input_sizes_idx_1;
            b_loop_ub = c_input_sizes_idx_1 + sizes_idx_1;
            b_prmtr_lag_store->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
            b_prmtr_lag_store_data = b_prmtr_lag_store->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                  x_hat_data[b_i + b_input_sizes_idx_1 * i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * (i +
                  c_input_sizes_idx_1)] = Bayes_irfs_data[b_i +
                  b_input_sizes_idx_1 * i];
              }
            }

            loop_ub = x_hat->size[0] * x_hat->size[1];
            x_hat->size[0] = b_prmtr_lag_store->size[0];
            x_hat->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(x_hat, loop_ub);
            x_hat_data = x_hat->data;
            loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
            for (i = 0; i < loop_ub; i++) {
              x_hat_data[i] = b_prmtr_lag_store_data[i];
            }

            if (L_sc > T) {
              b_loop_ub = 0;
              loop_ub = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &bd_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > dummies_all->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, dummies_all->size[0],
                                     &si_emlrtBCI);
              }

              b_loop_ub = (int)L_sc - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &ti_emlrtBCI);
              }

              loop_ub = T;
            }

            b_input_sizes_idx_1 = loop_ub - b_loop_ub;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = b_input_sizes_idx_1;
            Bayes_irfs->size[1] = d_input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                g_input_sizes_idx_1 = j_tmp_data[i];
                if ((g_input_sizes_idx_1 < 0) || (g_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(g_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &ic_emlrtBCI);
                }

                Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                  dummies_all_data[(b_loop_ub + b_i) + dummies_all->size[0] *
                  g_input_sizes_idx_1];
              }
            }

            b = ((z->size[0] != 0) && (z->size[1] != 0));
            if (b) {
              c_input_sizes_idx_1 = z->size[0];
            } else if ((b_input_sizes_idx_1 != 0) && (d_input_sizes_idx_1 != 0))
            {
              c_input_sizes_idx_1 = b_input_sizes_idx_1;
            } else {
              c_input_sizes_idx_1 = z->size[0];
              if (b_input_sizes_idx_1 > z->size[0]) {
                c_input_sizes_idx_1 = b_input_sizes_idx_1;
              }
            }

            if ((z->size[0] != c_input_sizes_idx_1) && ((z->size[0] != 0) &&
                 (z->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                ((b_input_sizes_idx_1 != 0) && (d_input_sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              input_sizes_idx_1 = z->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_input_sizes_idx_1 != 0) &&
                 (d_input_sizes_idx_1 != 0))) {
              sizes_idx_1 = d_input_sizes_idx_1;
            } else {
              sizes_idx_1 = 0;
            }

            loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
            b_prmtr_lag_store->size[0] = c_input_sizes_idx_1;
            b_loop_ub = input_sizes_idx_1 + sizes_idx_1;
            b_prmtr_lag_store->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
            b_prmtr_lag_store_data = b_prmtr_lag_store->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                  z_data[b_i + c_input_sizes_idx_1 * i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * (i +
                  input_sizes_idx_1)] = Bayes_irfs_data[b_i +
                  c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = z->size[0] * z->size[1];
            z->size[0] = b_prmtr_lag_store->size[0];
            z->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(z, loop_ub);
            z_data = z->data;
            loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
            for (i = 0; i < loop_ub; i++) {
              z_data[i] = b_prmtr_lag_store_data[i];
            }
          }

          if ((o_smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &ad_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     instrumented_variables->size[0],
                                     &qi_emlrtBCI);
              }

              input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     instrumented_variables->size[0],
                                     &ri_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            if (p > sr_first_data - 1.0) {
              d_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (p != (int)floor(p)) {
                rtIntegerError(p, &yc_emlrtDCI);
              }

              if (((int)p < 1) || ((int)p > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)p, 1, instrumented_variables->size[0],
                                     &oi_emlrtBCI);
              }

              d_input_sizes_idx_1 = (int)p - 1;
              if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data - 1.0)
                   > instrumented_variables->size[0])) {
                rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                     instrumented_variables->size[0],
                                     &pi_emlrtBCI);
              }

              b_loop_ub = (int)(sr_first_data - 1.0);
            }

            f_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
            b_input_sizes_idx_1 = b_loop_ub - d_input_sizes_idx_1;
            if ((f_input_sizes_idx_1 != b_input_sizes_idx_1) &&
                ((f_input_sizes_idx_1 != 1) && (b_input_sizes_idx_1 != 1))) {
              emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                b_input_sizes_idx_1, &l_emlrtECI);
            }

            if (l < 1.0) {
              e_input_sizes_idx_1 = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &mi_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &ni_emlrtBCI);
              }

              e_input_sizes_idx_1 = (int)l;
            }

            c_input_sizes_idx_1 = (int)((h - 1.0) * (double)N + (double)d_i);
            if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 >
                 prmtr_level_store->size[0])) {
              rtDynamicBoundsError(c_input_sizes_idx_1, 1,
                                   prmtr_level_store->size[0], &jc_emlrtBCI);
            }

            input_sizes[1] = e_input_sizes_idx_1;
            for (i = 0; i < e_input_sizes_idx_1; i++) {
              d_tmp_data[i] = prmtr_level_store_data[(c_input_sizes_idx_1 +
                prmtr_level_store->size[0] * i) - 1];
            }

            if (f_input_sizes_idx_1 == b_input_sizes_idx_1) {
              loop_ub = a->size[0] * a->size[1];
              a->size[0] = f_input_sizes_idx_1;
              b_loop_ub = instrumented_variables->size[1];
              a->size[1] = instrumented_variables->size[1];
              emxEnsureCapacity_real_T(a, loop_ub);
              betag1j_data = a->data;
              for (i = 0; i < b_loop_ub; i++) {
                for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                  betag1j_data[b_i + a->size[0] * i] =
                    instrumented_variables_data[(input_sizes_idx_1 + b_i) +
                    instrumented_variables->size[0] * i] -
                    instrumented_variables_data[(d_input_sizes_idx_1 + b_i) +
                    instrumented_variables->size[0] * i];
                }
              }
            } else {
              binary_expand_op_10(a, instrumented_variables, input_sizes_idx_1,
                                  loop_ub, d_input_sizes_idx_1, b_loop_ub);
              betag1j_data = a->data;
            }

            d_dynamic_size_checks(a, input_sizes, a->size[1],
                                  e_input_sizes_idx_1);
            loop_ub = b_a->size[0] * b_a->size[1];
            b_a->size[0] = a->size[0];
            b_a->size[1] = a->size[1];
            emxEnsureCapacity_real_T(b_a, loop_ub);
            b0_m_data = b_a->data;
            loop_ub = a->size[0] * a->size[1] - 1;
            for (i = 0; i <= loop_ub; i++) {
              b0_m_data[i] = betag1j_data[i];
            }

            g_mtimes(b_a, d_tmp_data, input_sizes, posterior_moments);
            posterior_moments_data = posterior_moments->data;
            loop_ub = y->size[0];
            if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1)
                 && (posterior_moments->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
                &m_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              for (i = 0; i < loop_ub; i++) {
                y_data[i] -= posterior_moments_data[i];
              }
            } else {
              b_minus(y, posterior_moments);
              y_data = y->data;
            }
          }
        } else {
          signed char b_sizes_idx_1;
          bool b2;
          sr_first_data = (double)T - h;
          if (p + 1.0 > sr_first_data) {
            c_input_sizes_idx_1 = 0;
            b_input_sizes_idx_1 = 0;
          } else {
            if (p + 1.0 != (int)floor(p + 1.0)) {
              rtIntegerError(p + 1.0, &ie_emlrtDCI);
            }

            if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
            {
              rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                   &tl_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(p + 1.0) - 1;
            if (((int)sr_first_data < 1) || ((int)sr_first_data >
                 shock_series->size[0])) {
              rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                   &ul_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)sr_first_data;
          }

          if (k < 1) {
            e_input_sizes_idx_1 = 0;
          } else {
            e_input_sizes_idx_1 = k;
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
            for (b_i = 0; b_i <= loop_ub; b_i++) {
              grp_data[b_i] = (double)b_i + 1.0;
            }
          }

          if (!(L_sc >= 0.0)) {
            rtNonNegativeError(L_sc, &kd_emlrtDCI);
          }

          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &ld_emlrtDCI);
          }

          b_loop_ub = grp->size[1];
          loop_ub = posterior_moments->size[0];
          posterior_moments->size[0] = grp->size[1];
          emxEnsureCapacity_real_T(posterior_moments, loop_ub);
          posterior_moments_data = posterior_moments->data;
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            posterior_moments_data[b_i] = grp_data[b_i];
          }

          repmat(posterior_moments, o_trend, Bayes_irfs_median);
          Bayes_irfs_median_data = Bayes_irfs_median->data;
          b_loop_ub = b_input_sizes_idx_1 - c_input_sizes_idx_1;
          b = ((b_loop_ub != 0) && (e_input_sizes_idx_1 != 0));
          if (b) {
            b_input_sizes_idx_1 = b_loop_ub;
          } else if ((int)L_sc != 0) {
            b_input_sizes_idx_1 = (int)L_sc;
          } else if ((Bayes_irfs_median->size[0] != 0) &&
                     (Bayes_irfs_median->size[1] != 0)) {
            b_input_sizes_idx_1 = Bayes_irfs_median->size[0];
          } else {
            if (b_loop_ub >= 0) {
              b_input_sizes_idx_1 = b_loop_ub;
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if ((int)L_sc > b_input_sizes_idx_1) {
              b_input_sizes_idx_1 = (int)L_sc;
            }

            if (Bayes_irfs_median->size[0] > b_input_sizes_idx_1) {
              b_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            }
          }

          if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
               (e_input_sizes_idx_1 != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if (((int)L_sc != b_input_sizes_idx_1) && ((int)L_sc != 0)) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          if ((Bayes_irfs_median->size[0] != b_input_sizes_idx_1) &&
              ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1]
                != 0))) {
            rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
          }

          empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
          if (empty_non_axis_sizes || b) {
            g_input_sizes_idx_1 = (signed char)e_input_sizes_idx_1;
          } else {
            g_input_sizes_idx_1 = 0;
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
          c_shock_series->size[1] = e_input_sizes_idx_1;
          emxEnsureCapacity_real_T(c_shock_series, loop_ub);
          b0_m_data = c_shock_series->data;
          for (i = 0; i < e_input_sizes_idx_1; i++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[b_i + c_shock_series->size[0] * i] = shock_series_data
                [(c_input_sizes_idx_1 + b_i) + shock_series->size[0] * i];
            }
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = b_input_sizes_idx_1;
          x->size[1] = (g_input_sizes_idx_1 + b_sizes_idx_1) + sizes_idx_1;
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = g_input_sizes_idx_1;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              x_data[i + x->size[0] * b_i] = b0_m_data[i + b_input_sizes_idx_1 *
                b_i];
            }
          }

          loop_ub = b_sizes_idx_1;
          for (b_i = 0; b_i < loop_ub; b_i++) {
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              x_data[i + x->size[0] * g_input_sizes_idx_1] = 1.0;
            }
          }

          for (i = 0; i < sizes_idx_1; i++) {
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              x_data[b_i + x->size[0] * ((i + g_input_sizes_idx_1) +
                b_sizes_idx_1)] = Bayes_irfs_median_data[b_i +
                b_input_sizes_idx_1 * i];
            }
          }

          b2 = !isequal(expl_temp.block_exogenous_controls);
          if (b2) {
            if (p + 1.0 > sr_first_data) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &he_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)(p + 1.0), 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &rl_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   expl_temp.block_exogenous_controls->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1,
                                     expl_temp.block_exogenous_controls->size[0],
                                     &sl_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              c_input_sizes_idx_1 = x->size[0];
            } else {
              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != 0) && (expl_temp.block_exogenous_controls->size
                   [1] != 0)) {
                c_input_sizes_idx_1 = b_loop_ub;
              } else {
                c_input_sizes_idx_1 = x->size[0];
                if (b_loop_ub > x->size[0]) {
                  c_input_sizes_idx_1 = b_loop_ub;
                }
              }
            }

            if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              input_sizes_idx_1 = x->size[1];
            } else {
              input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                 (expl_temp.block_exogenous_controls->size[1] != 0))) {
              g_input_sizes_idx_1 = (signed char)
                expl_temp.block_exogenous_controls->size[1];
            } else {
              g_input_sizes_idx_1 = 0;
            }

            loop_ub = b_expl_temp->size[0] * b_expl_temp->size[1];
            b_expl_temp->size[0] = b_loop_ub;
            sizes_idx_1 = expl_temp.block_exogenous_controls->size[1];
            b_expl_temp->size[1] = expl_temp.block_exogenous_controls->size[1];
            emxEnsureCapacity_real_T(b_expl_temp, loop_ub);
            b0_m_data = b_expl_temp->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                b0_m_data[b_i + b_expl_temp->size[0] * i] =
                  expl_temp.block_exogenous_controls->data[(b_input_sizes_idx_1
                  + b_i) + expl_temp.block_exogenous_controls->size[0] * i];
              }
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
            k_loop_ub = input_sizes_idx_1 + g_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = k_loop_ub;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                  x_data[b_i + c_input_sizes_idx_1 * i];
              }
            }

            loop_ub = g_input_sizes_idx_1;
            for (i = 0; i < loop_ub; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                  input_sizes_idx_1)] = b0_m_data[b_i + c_input_sizes_idx_1 * i];
              }
            }

            f_input_sizes_idx_1 = Bayes_irfs_median->size[0];
            loop_ub = x->size[0] * x->size[1];
            x->size[0] = Bayes_irfs_median->size[0];
            x->size[1] = k_loop_ub;
            emxEnsureCapacity_real_T(x, loop_ub);
            x_data = x->data;
            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            for (b_i = 0; b_i < loop_ub; b_i++) {
              x_data[b_i] = Bayes_irfs_median_data[b_i];
            }

            if ((o_ld == 1.0) && (o_ps == 0.0)) {
              if (p + 1.0 > sr_first_data) {
                input_sizes_idx_1 = 0;
                b_loop_ub = 0;
              } else {
                if (p + 1.0 != (int)floor(p + 1.0)) {
                  rtIntegerError(p + 1.0, &ge_emlrtDCI);
                }

                if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(p + 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &pl_emlrtBCI);
                }

                input_sizes_idx_1 = (int)(p + 1.0) - 1;
                if (((int)sr_first_data < 1) || ((int)sr_first_data >
                     expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)sr_first_data, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ql_emlrtBCI);
                }

                b_loop_ub = (int)sr_first_data;
              }

              if (p > sr_first_data - 1.0) {
                d_input_sizes_idx_1 = 0;
                b_input_sizes_idx_1 = 0;
              } else {
                if (p != (int)floor(p)) {
                  rtIntegerError(p, &fe_emlrtDCI);
                }

                if (((int)p < 1) || ((int)p >
                                     expl_temp.block_exogenous_controls->size[0]))
                {
                  rtDynamicBoundsError((int)p, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &nl_emlrtBCI);
                }

                d_input_sizes_idx_1 = (int)p - 1;
                if (((int)(sr_first_data - 1.0) < 1) || ((int)(sr_first_data -
                      1.0) > expl_temp.block_exogenous_controls->size[0])) {
                  rtDynamicBoundsError((int)(sr_first_data - 1.0), 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &ol_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)(sr_first_data - 1.0);
              }

              e_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
              c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
              if ((e_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                  ((e_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1))) {
                emlrtDimSizeImpxCheckR2021b(e_input_sizes_idx_1,
                  c_input_sizes_idx_1, &ub_emlrtECI);
              }

              L_sc = (double)(x->size[1] -
                              expl_temp.block_exogenous_controls->size[1]) + 1.0;
              if (L_sc > x->size[1]) {
                j_loop_ub = 0;
                k_loop_ub = 0;
              } else {
                loop_ub = (int)L_sc;
                if ((L_sc < 1.0) || (loop_ub > k_loop_ub)) {
                  rtDynamicBoundsError(loop_ub, 1, k_loop_ub, &ll_emlrtBCI);
                }

                j_loop_ub = loop_ub - 1;
                if (k_loop_ub < 1) {
                  rtDynamicBoundsError(k_loop_ub, 1, k_loop_ub, &ml_emlrtBCI);
                }
              }

              if (e_input_sizes_idx_1 == c_input_sizes_idx_1) {
                loop_ub = r1->size[0] * r1->size[1];
                r1->size[0] = e_input_sizes_idx_1;
                r1->size[1] = expl_temp.block_exogenous_controls->size[1];
                emxEnsureCapacity_real_T(r1, loop_ub);
                b0_m_data = r1->data;
                for (i = 0; i < sizes_idx_1; i++) {
                  for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                    b0_m_data[b_i + r1->size[0] * i] =
                      expl_temp.block_exogenous_controls->data
                      [(input_sizes_idx_1 + b_i) +
                      expl_temp.block_exogenous_controls->size[0] * i] -
                      expl_temp.block_exogenous_controls->data
                      [(d_input_sizes_idx_1 + b_i) +
                      expl_temp.block_exogenous_controls->size[0] * i];
                  }
                }
              } else {
                binary_expand_op_7(r1, &expl_temp, input_sizes_idx_1, b_loop_ub,
                                   d_input_sizes_idx_1, b_input_sizes_idx_1);
                b0_m_data = r1->data;
              }

              input_sizes[0] = Bayes_irfs_median->size[0];
              loop_ub = k_loop_ub - j_loop_ub;
              input_sizes[1] = loop_ub;
              rtSubAssignSizeCheck(&input_sizes[0], 2, &r1->size[0], 2,
                                   &vb_emlrtECI);
              input_sizes[0] = Bayes_irfs_median->size[0];
              for (b_i = 0; b_i < loop_ub; b_i++) {
                for (i = 0; i < f_input_sizes_idx_1; i++) {
                  x_data[i + x->size[0] * (j_loop_ub + b_i)] = b0_m_data[i +
                    input_sizes[0] * b_i];
                }
              }
            }
          }

          for (j = 1.0; j <= o_p; j++) {
            if (o_ps == 0.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &xd_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)L_sc, 1, endogenous_variables->size
                                       [0], &tk_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                {
                  rtDynamicBoundsError((int)row, 1, endogenous_variables->size[0],
                                       &uk_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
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

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (endogenous_variables->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)endogenous_variables->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = b_loop_ub;
              b_endogenous_variables->size[1] = N;
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              betag1j_data = b_endogenous_variables->data;
              for (i = 0; i < N; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                    endogenous_variables_data[(b_input_sizes_idx_1 + b_i) +
                    endogenous_variables->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = c_input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i] =
                    x_data[i + e_input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    c_input_sizes_idx_1)] = betag1j_data[b_i +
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

            if (o_ld == 1.0) {
              if (o_ps == 1.0) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &ud_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &lk_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &mk_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  b_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &td_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &jk_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &kk_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                if (d_i > N) {
                  rtDynamicBoundsError(d_i, 1, N, &oj_emlrtBCI);
                }

                d_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = b_loop_ub - b_input_sizes_idx_1;
                if ((d_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                    ((d_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(d_input_sizes_idx_1,
                    c_input_sizes_idx_1, &wb_emlrtECI);
                }

                if (d_input_sizes_idx_1 == c_input_sizes_idx_1) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = d_input_sizes_idx_1;
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (i = 0; i < d_input_sizes_idx_1; i++) {
                    betag1j_data[i] = endogenous_variables_data
                      [(input_sizes_idx_1 + i) + endogenous_variables->size[0] *
                      (d_i - 1)] - endogenous_variables_data
                      [(b_input_sizes_idx_1 + i) + endogenous_variables->size[0]
                      * (d_i - 1)];
                  }
                } else {
                  binary_expand_op_9(betag1j, endogenous_variables,
                                     input_sizes_idx_1, loop_ub, d_i,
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
                  b_input_sizes_idx_1 = x->size[1];
                } else {
                  b_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  sizes_idx_1 = 1;
                } else {
                  sizes_idx_1 = 0;
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = b_loop_ub;
                c_input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = c_input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i]
                      = x_data[b_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      b_input_sizes_idx_1] = betag1j_data[b_i];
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
              } else {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  c_input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &wd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &rk_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &sk_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &vd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &pk_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &qk_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                f_input_sizes_idx_1 = b_loop_ub - c_input_sizes_idx_1;
                d_input_sizes_idx_1 = b_input_sizes_idx_1 - input_sizes_idx_1;
                if ((f_input_sizes_idx_1 != d_input_sizes_idx_1) &&
                    ((f_input_sizes_idx_1 != 1) && (d_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    d_input_sizes_idx_1, &ac_emlrtECI);
                }

                loop_ub = (x->size[1] - N) + 1;
                if (loop_ub > x->size[1]) {
                  j_loop_ub = 0;
                  e_input_sizes_idx_1 = 0;
                } else {
                  if ((loop_ub < 1) || (loop_ub > x->size[1])) {
                    rtDynamicBoundsError(loop_ub, 1, x->size[1], &nk_emlrtBCI);
                  }

                  j_loop_ub = loop_ub - 1;
                  if (x->size[1] < 1) {
                    rtDynamicBoundsError(x->size[1], 1, x->size[1], &ok_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = x->size[1];
                }

                if (f_input_sizes_idx_1 == d_input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = f_input_sizes_idx_1;
                  Bayes_irfs->size[1] = N;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < N; i++) {
                    for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                      Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                        endogenous_variables_data[(c_input_sizes_idx_1 + b_i) +
                        endogenous_variables->size[0] * i] -
                        endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                        endogenous_variables->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_10(Bayes_irfs, endogenous_variables,
                                      c_input_sizes_idx_1, b_loop_ub,
                                      input_sizes_idx_1, b_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                b_loop_ub = x->size[0];
                input_sizes[0] = x->size[0];
                loop_ub = e_input_sizes_idx_1 - j_loop_ub;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &bc_emlrtECI);
                input_sizes[0] = x->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (i = 0; i < b_loop_ub; i++) {
                    x_data[i + x->size[0] * (j_loop_ub + b_i)] =
                      Bayes_irfs_data[i + input_sizes[0] * b_i];
                  }
                }
              }
            }

            if (o_ps == 1.0) {
              if (d_i == 1) {
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &qd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &ak_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &bk_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 2) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  d_input_sizes_idx_1 = 1;
                  b_input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  e_input_sizes_idx_1 = x_other_lags->size[0];
                } else {
                  b_loop_ub = loop_ub - input_sizes_idx_1;
                  if ((b_loop_ub != 0) && (b_input_sizes_idx_1 -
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

                c_input_sizes_idx_1 = loop_ub - input_sizes_idx_1;
                if ((c_input_sizes_idx_1 != e_input_sizes_idx_1) &&
                    ((c_input_sizes_idx_1 != 0) && (b_input_sizes_idx_1 -
                      d_input_sizes_idx_1 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  f_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((c_input_sizes_idx_1 != 0) &&
                     (b_input_sizes_idx_1 - d_input_sizes_idx_1 != 0))) {
                  g_input_sizes_idx_1 = (signed char)(b_input_sizes_idx_1 -
                    d_input_sizes_idx_1);
                } else {
                  g_input_sizes_idx_1 = 0;
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = c_input_sizes_idx_1;
                b_loop_ub = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                b_endogenous_variables->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                    betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * (d_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
                b_loop_ub = f_input_sizes_idx_1 + g_input_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                  for (i = 0; i < e_input_sizes_idx_1; i++) {
                    Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i]
                      = x_other_lags_data[i + e_input_sizes_idx_1 * b_i];
                  }
                }

                loop_ub = g_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i
                      + f_input_sizes_idx_1)] = betag1j_data[b_i +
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
                L_sc = (p + 1.0) - j;
                row = sr_first_data - j;
                if (L_sc > row) {
                  c_input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &sd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &hk_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &ik_emlrtBCI);
                  }

                  loop_ub = (int)row;
                }

                if (N < 1) {
                  rtDynamicBoundsError(1, 1, N, &ck_emlrtBCI);
                }

                if (d_i - 1 > N) {
                  rtDynamicBoundsError(d_i - 1, 1, N, &dk_emlrtBCI);
                }

                if (L_sc > row) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &rd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc > endogenous_variables->
                                          size[0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         endogenous_variables->size[0],
                                         &fk_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row > endogenous_variables->size[0]))
                  {
                    rtDynamicBoundsError((int)row, 1, endogenous_variables->
                                         size[0], &gk_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                if (d_i + 1 > N) {
                  e_input_sizes_idx_1 = 0;
                  input_sizes_idx_1 = 0;
                } else {
                  if (d_i + 1 > N) {
                    rtDynamicBoundsError(d_i + 1, 1, N, &ek_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = d_i;
                  input_sizes_idx_1 = N;
                }

                b = ((x_other_lags->size[0] != 0) && (x_other_lags->size[1] != 0));
                if (b) {
                  j_loop_ub = x_other_lags->size[0];
                } else {
                  j_loop_ub = loop_ub - c_input_sizes_idx_1;
                  if (j_loop_ub == 0) {
                    b_loop_ub = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                    if ((b_loop_ub != 0) && (input_sizes_idx_1 -
                         e_input_sizes_idx_1 != 0)) {
                      j_loop_ub = b_loop_ub;
                    } else {
                      j_loop_ub = x_other_lags->size[0];
                      if (x_other_lags->size[0] < 0) {
                        j_loop_ub = loop_ub - c_input_sizes_idx_1;
                      }

                      if (b_loop_ub > j_loop_ub) {
                        j_loop_ub = b_loop_ub;
                      }
                    }
                  }
                }

                if ((x_other_lags->size[0] != j_loop_ub) && ((x_other_lags->
                      size[0] != 0) && (x_other_lags->size[1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_loop_ub = loop_ub - c_input_sizes_idx_1;
                if ((b_loop_ub != j_loop_ub) && (b_loop_ub != 0)) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                b_input_sizes_idx_1 -= d_input_sizes_idx_1;
                if ((b_input_sizes_idx_1 != j_loop_ub) && ((b_input_sizes_idx_1
                      != 0) && (input_sizes_idx_1 - e_input_sizes_idx_1 != 0)))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (j_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  f_input_sizes_idx_1 = x_other_lags->size[1];
                } else {
                  f_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (b_loop_ub != 0)) {
                  g_input_sizes_idx_1 = (signed char)(d_i - 1);
                } else {
                  g_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || ((b_input_sizes_idx_1 != 0) &&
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
                betag1j_data = b_endogenous_variables->data;
                for (i = 0; i <= d_i - 2; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                      endogenous_variables_data[(c_input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * i];
                  }
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = b_input_sizes_idx_1;
                b_loop_ub = input_sizes_idx_1 - e_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_loop_ub; i++) {
                  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = endogenous_variables_data[(d_input_sizes_idx_1 + b_i) +
                      endogenous_variables->size[0] * (e_input_sizes_idx_1 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = j_loop_ub;
                b_loop_ub = (f_input_sizes_idx_1 + g_input_sizes_idx_1) +
                  b_sizes_idx_1;
                Bayes_irfs_median->size[1] = b_loop_ub;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                  for (i = 0; i < j_loop_ub; i++) {
                    Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i]
                      = x_other_lags_data[i + j_loop_ub * b_i];
                  }
                }

                loop_ub = g_input_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < j_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i
                      + f_input_sizes_idx_1)] = betag1j_data[b_i + j_loop_ub * i];
                  }
                }

                loop_ub = b_sizes_idx_1;
                for (i = 0; i < loop_ub; i++) {
                  for (b_i = 0; b_i < j_loop_ub; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                      ((i + f_input_sizes_idx_1) + g_input_sizes_idx_1)] =
                      b_prmtr_lag_store_data[b_i + j_loop_ub * i];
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
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &pd_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc >
                                        expl_temp.block_exogenous_controls->
                                        size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &xj_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row >
                                       expl_temp.block_exogenous_controls->size
                                       [0])) {
                  rtDynamicBoundsError((int)row, 1,
                                       expl_temp.block_exogenous_controls->size
                                       [0], &yj_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                c_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != 0) &&
                    (expl_temp.block_exogenous_controls->size[1] != 0)) {
                  c_input_sizes_idx_1 = b_loop_ub;
                } else {
                  c_input_sizes_idx_1 = x->size[0];
                  if (b_loop_ub > x->size[0]) {
                    c_input_sizes_idx_1 = b_loop_ub;
                  }
                }
              }

              if ((x->size[0] != c_input_sizes_idx_1) && ((x->size[0] != 0) &&
                   (x->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != c_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (c_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                input_sizes_idx_1 = x->size[1];
              } else {
                input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (expl_temp.block_exogenous_controls->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)
                  expl_temp.block_exogenous_controls->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              sizes_idx_1 = expl_temp.block_exogenous_controls->size[1];
              b_prmtr_lag_store->size[1] =
                expl_temp.block_exogenous_controls->size[1];
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    expl_temp.block_exogenous_controls->data
                    [(b_input_sizes_idx_1 + b_i) +
                    expl_temp.block_exogenous_controls->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = c_input_sizes_idx_1;
              k_loop_ub = input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = k_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                    x_data[b_i + c_input_sizes_idx_1 * i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    input_sizes_idx_1)] = b_prmtr_lag_store_data[b_i +
                    c_input_sizes_idx_1 * i];
                }
              }

              j_loop_ub = Bayes_irfs_median->size[0];
              loop_ub = x->size[0] * x->size[1];
              x->size[0] = Bayes_irfs_median->size[0];
              x->size[1] = k_loop_ub;
              emxEnsureCapacity_real_T(x, loop_ub);
              x_data = x->data;
              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              for (b_i = 0; b_i < loop_ub; b_i++) {
                x_data[b_i] = Bayes_irfs_median_data[b_i];
              }

              if ((o_ld == 1.0) && (o_ps == 0.0)) {
                if (L_sc > row) {
                  input_sizes_idx_1 = 0;
                  b_loop_ub = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &od_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &vj_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &wj_emlrtBCI);
                  }

                  b_loop_ub = (int)row;
                }

                L_sc = p - j;
                row = (sr_first_data - 1.0) - j;
                if (L_sc > row) {
                  d_input_sizes_idx_1 = 0;
                  b_input_sizes_idx_1 = 0;
                } else {
                  if (L_sc != (int)floor(L_sc)) {
                    rtIntegerError(L_sc, &nd_emlrtDCI);
                  }

                  if (((int)L_sc < 1) || ((int)L_sc >
                                          expl_temp.block_exogenous_controls->size
                                          [0])) {
                    rtDynamicBoundsError((int)L_sc, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &tj_emlrtBCI);
                  }

                  d_input_sizes_idx_1 = (int)L_sc - 1;
                  if (((int)row < 1) || ((int)row >
                                         expl_temp.block_exogenous_controls->size
                                         [0])) {
                    rtDynamicBoundsError((int)row, 1,
                                         expl_temp.block_exogenous_controls->size
                                         [0], &uj_emlrtBCI);
                  }

                  b_input_sizes_idx_1 = (int)row;
                }

                f_input_sizes_idx_1 = b_loop_ub - input_sizes_idx_1;
                c_input_sizes_idx_1 = b_input_sizes_idx_1 - d_input_sizes_idx_1;
                if ((f_input_sizes_idx_1 != c_input_sizes_idx_1) &&
                    ((f_input_sizes_idx_1 != 1) && (c_input_sizes_idx_1 != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    c_input_sizes_idx_1, &xb_emlrtECI);
                }

                L_sc = (double)(x->size[1] -
                                expl_temp.block_exogenous_controls->size[1]) +
                  1.0;
                if (L_sc > x->size[1]) {
                  e_input_sizes_idx_1 = 0;
                  k_loop_ub = 0;
                } else {
                  loop_ub = (int)L_sc;
                  if ((L_sc < 1.0) || (loop_ub > k_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, k_loop_ub, &rj_emlrtBCI);
                  }

                  e_input_sizes_idx_1 = loop_ub - 1;
                  if (k_loop_ub < 1) {
                    rtDynamicBoundsError(k_loop_ub, 1, k_loop_ub, &sj_emlrtBCI);
                  }
                }

                if (f_input_sizes_idx_1 == c_input_sizes_idx_1) {
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = f_input_sizes_idx_1;
                  Bayes_irfs->size[1] = expl_temp.block_exogenous_controls->
                    size[1];
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < sizes_idx_1; i++) {
                    for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                      Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                        expl_temp.block_exogenous_controls->data
                        [(input_sizes_idx_1 + b_i) +
                        expl_temp.block_exogenous_controls->size[0] * i] -
                        expl_temp.block_exogenous_controls->data
                        [(d_input_sizes_idx_1 + b_i) +
                        expl_temp.block_exogenous_controls->size[0] * i];
                    }
                  }
                } else {
                  binary_expand_op_7(Bayes_irfs, &expl_temp, input_sizes_idx_1,
                                     b_loop_ub, d_input_sizes_idx_1,
                                     b_input_sizes_idx_1);
                  Bayes_irfs_data = Bayes_irfs->data;
                }

                input_sizes[0] = Bayes_irfs_median->size[0];
                loop_ub = k_loop_ub - e_input_sizes_idx_1;
                input_sizes[1] = loop_ub;
                rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs->size[0], 2,
                                     &yb_emlrtECI);
                input_sizes[0] = Bayes_irfs_median->size[0];
                for (b_i = 0; b_i < loop_ub; b_i++) {
                  for (i = 0; i < j_loop_ub; i++) {
                    x_data[i + x->size[0] * (e_input_sizes_idx_1 + b_i)] =
                      Bayes_irfs_data[i + input_sizes[0] * b_i];
                  }
                }
              }
            }

            if (o_leads == 1.0) {
              L_sc = (p + 1.0) - j;
              row = sr_first_data - j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &md_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &pj_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &qj_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                e_input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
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

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != e_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (e_input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              b_prmtr_lag_store->size[1] = k;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < k; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    shock_series_data[(b_input_sizes_idx_1 + b_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = e_input_sizes_idx_1;
              b_loop_ub = c_input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                for (i = 0; i < e_input_sizes_idx_1; i++) {
                  Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i] =
                    x_data[i + e_input_sizes_idx_1 * b_i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < e_input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    c_input_sizes_idx_1)] = b_prmtr_lag_store_data[b_i +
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
              b_input_sizes_idx_1 = x->size[1];
            } else {
              b_input_sizes_idx_1 = 0;
            }

            if (empty_non_axis_sizes || ((x_other_lags->size[0] != 0) &&
                 (x_other_lags->size[1] != 0))) {
              d_input_sizes_idx_1 = x_other_lags->size[1];
            } else {
              d_input_sizes_idx_1 = 0;
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = b_loop_ub;
            c_input_sizes_idx_1 = b_input_sizes_idx_1 + d_input_sizes_idx_1;
            Bayes_irfs_median->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                  x_data[b_i + b_loop_ub * i];
              }
            }

            for (i = 0; i < d_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                  b_input_sizes_idx_1)] = x_other_lags_data[b_i + b_loop_ub * i];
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
                  rtIntegerError(L_sc, &yd_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > (int)errors_rows)) {
                  rtDynamicBoundsError((int)L_sc, 1, (int)errors_rows,
                                       &wk_emlrtBCI);
                }

                b_loop_ub = (int)L_sc - 1;
                if (row != (int)floor(row)) {
                  rtIntegerError(row, &ae_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > (int)errors_rows)) {
                  rtDynamicBoundsError((int)row, 1, (int)errors_rows,
                                       &xk_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              c_input_sizes_idx_1 = (int)((double)N * j + (double)d_i);
              if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > c_loop_ub))
              {
                rtDynamicBoundsError(c_input_sizes_idx_1, 1, c_loop_ub,
                                     &vk_emlrtBCI);
              }

              input_sizes_idx_1 = loop_ub - b_loop_ub;
              loop_ub = betag1j->size[0];
              betag1j->size[0] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(betag1j, loop_ub);
              betag1j_data = betag1j->data;
              for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                betag1j_data[b_i] = errors_g_data[(b_loop_ub + b_i) +
                  errors_g->size[0] * (c_input_sizes_idx_1 - 1)];
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                b_loop_ub = x->size[0];
              } else if (input_sizes_idx_1 != 0) {
                b_loop_ub = input_sizes_idx_1;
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

              if ((input_sizes_idx_1 != b_loop_ub) && (input_sizes_idx_1 != 0))
              {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                b_input_sizes_idx_1 = x->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (input_sizes_idx_1 != 0)) {
                sizes_idx_1 = 1;
              } else {
                sizes_idx_1 = 0;
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = b_loop_ub;
              c_input_sizes_idx_1 = b_input_sizes_idx_1 + sizes_idx_1;
              Bayes_irfs_median->size[1] = c_input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                    x_data[b_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] *
                    b_input_sizes_idx_1] = betag1j_data[b_i];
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

              j++;
            }
          }

          n_xnd = x->size[1];
          if (o_leads == 1.0) {
            for (j = 1.0; j <= fmin(o_p, h); j++) {
              L_sc = (p + 1.0) + j;
              row = sr_first_data + j;
              if (L_sc > row) {
                b_input_sizes_idx_1 = 0;
                loop_ub = 0;
              } else {
                if (L_sc != (int)floor(L_sc)) {
                  rtIntegerError(L_sc, &be_emlrtDCI);
                }

                if (((int)L_sc < 1) || ((int)L_sc > shock_series->size[0])) {
                  rtDynamicBoundsError((int)L_sc, 1, shock_series->size[0],
                                       &yk_emlrtBCI);
                }

                b_input_sizes_idx_1 = (int)L_sc - 1;
                if (row != (int)row) {
                  rtIntegerError(row, &ce_emlrtDCI);
                }

                if (((int)row < 1) || ((int)row > shock_series->size[0])) {
                  rtDynamicBoundsError((int)row, 1, shock_series->size[0],
                                       &al_emlrtBCI);
                }

                loop_ub = (int)row;
              }

              b = ((x->size[0] != 0) && (x->size[1] != 0));
              if (b) {
                input_sizes_idx_1 = x->size[0];
              } else {
                b_loop_ub = loop_ub - b_input_sizes_idx_1;
                if ((b_loop_ub != 0) && (shock_series->size[1] != 0)) {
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

              b_loop_ub = loop_ub - b_input_sizes_idx_1;
              if ((b_loop_ub != input_sizes_idx_1) && ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (input_sizes_idx_1 == 0);
              if (empty_non_axis_sizes || b) {
                c_input_sizes_idx_1 = x->size[1];
              } else {
                c_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || ((b_loop_ub != 0) &&
                   (shock_series->size[1] != 0))) {
                g_input_sizes_idx_1 = (signed char)shock_series->size[1];
              } else {
                g_input_sizes_idx_1 = 0;
              }

              loop_ub = c_shock_series->size[0] * c_shock_series->size[1];
              c_shock_series->size[0] = b_loop_ub;
              c_shock_series->size[1] = k;
              emxEnsureCapacity_real_T(c_shock_series, loop_ub);
              b0_m_data = c_shock_series->data;
              for (i = 0; i < k; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b0_m_data[b_i + c_shock_series->size[0] * i] =
                    shock_series_data[(b_input_sizes_idx_1 + b_i) +
                    shock_series->size[0] * i];
                }
              }

              loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
              Bayes_irfs_median->size[0] = input_sizes_idx_1;
              b_loop_ub = c_input_sizes_idx_1 + g_input_sizes_idx_1;
              Bayes_irfs_median->size[1] = b_loop_ub;
              emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
              Bayes_irfs_median_data = Bayes_irfs_median->data;
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                    x_data[b_i + input_sizes_idx_1 * i];
                }
              }

              loop_ub = g_input_sizes_idx_1;
              for (i = 0; i < loop_ub; i++) {
                for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
                  Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                    c_input_sizes_idx_1)] = b0_m_data[b_i + input_sizes_idx_1 *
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

          if (d_i > e_loop_ub) {
            rtDynamicBoundsError(d_i, 1, e_loop_ub, &bl_emlrtBCI);
          }

          if (has_dummies_data[d_i - 1]) {
            L_sc = (p + 1.0) + h;
            if (L_sc > T) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &ee_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > dummies_all->size[0])) {
                rtDynamicBoundsError((int)L_sc, 1, dummies_all->size[0],
                                     &jl_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)L_sc - 1;
              if ((T < 1) || (T > dummies_all->size[0])) {
                rtDynamicBoundsError(T, 1, dummies_all->size[0], &kl_emlrtBCI);
              }

              loop_ub = T;
            }

            if (d_i > dummy_eq_size[0]) {
              rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &cl_emlrtBCI);
            }

            b_loop_ub = dummy_eq_size[1];
            sizes_idx_1 = 0;
            c_input_sizes_idx_1 = 0;
            for (i = 0; i < b_loop_ub; i++) {
              b = b_dummy_eq_data[(d_i + dummy_eq_size[0] * i) - 1];
              if (b) {
                sizes_idx_1++;
                e_tmp_data[c_input_sizes_idx_1] = (signed char)i;
                c_input_sizes_idx_1++;
              }
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            Bayes_irfs->size[0] = b_loop_ub;
            Bayes_irfs->size[1] = sizes_idx_1;
            emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
            Bayes_irfs_data = Bayes_irfs->data;
            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                g_input_sizes_idx_1 = e_tmp_data[i];
                if ((g_input_sizes_idx_1 < 0) || (g_input_sizes_idx_1 >
                     dummies_all->size[1] - 1)) {
                  rtDynamicBoundsError(g_input_sizes_idx_1, 0, dummies_all->
                                       size[1] - 1, &dl_emlrtBCI);
                }

                Bayes_irfs_data[b_i + Bayes_irfs->size[0] * i] =
                  dummies_all_data[(b_input_sizes_idx_1 + b_i) +
                  dummies_all->size[0] * g_input_sizes_idx_1];
              }
            }

            b = ((x->size[0] != 0) && (x->size[1] != 0));
            if (b) {
              b_input_sizes_idx_1 = x->size[0];
            } else if ((b_loop_ub != 0) && (sizes_idx_1 != 0)) {
              b_input_sizes_idx_1 = b_loop_ub;
            } else {
              b_input_sizes_idx_1 = x->size[0];
              if (b_loop_ub > x->size[0]) {
                b_input_sizes_idx_1 = b_loop_ub;
              }
            }

            if ((x->size[0] != b_input_sizes_idx_1) && ((x->size[0] != 0) &&
                 (x->size[1] != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            if ((b_loop_ub != b_input_sizes_idx_1) && ((b_loop_ub != 0) &&
                 (sizes_idx_1 != 0))) {
              rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
            }

            empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
            if (empty_non_axis_sizes || b) {
              c_input_sizes_idx_1 = x->size[1];
            } else {
              c_input_sizes_idx_1 = 0;
            }

            if (!empty_non_axis_sizes && ((b_loop_ub == 0) || (sizes_idx_1 == 0)))
            {
              sizes_idx_1 = 0;
            }

            loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
            Bayes_irfs_median->size[0] = b_input_sizes_idx_1;
            b_loop_ub = c_input_sizes_idx_1 + sizes_idx_1;
            Bayes_irfs_median->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
            Bayes_irfs_median_data = Bayes_irfs_median->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i] =
                  x_data[b_i + b_input_sizes_idx_1 * i];
              }
            }

            for (i = 0; i < sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i +
                  c_input_sizes_idx_1)] = Bayes_irfs_data[b_i +
                  b_input_sizes_idx_1 * i];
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

          if ((o_smoothing == 1.0) && (h > 0.0)) {
            if (p + 1.0 > sr_first_data) {
              b_input_sizes_idx_1 = 0;
              loop_ub = 0;
            } else {
              if (p + 1.0 != (int)floor(p + 1.0)) {
                rtIntegerError(p + 1.0, &de_emlrtDCI);
              }

              if (((int)(p + 1.0) < 1) || ((int)(p + 1.0) > shock_series->size[0]))
              {
                rtDynamicBoundsError((int)(p + 1.0), 1, shock_series->size[0],
                                     &hl_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)(p + 1.0) - 1;
              if (((int)sr_first_data < 1) || ((int)sr_first_data >
                   shock_series->size[0])) {
                rtDynamicBoundsError((int)sr_first_data, 1, shock_series->size[0],
                                     &il_emlrtBCI);
              }

              loop_ub = (int)sr_first_data;
            }

            if (k < 1) {
              c_input_sizes_idx_1 = 0;
              input_sizes_idx_1 = 0;
            } else {
              c_input_sizes_idx_1 = k;
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &fl_emlrtBCI);
              }

              if (k > prmtr_level_store->size[1]) {
                rtDynamicBoundsError(k, 1, prmtr_level_store->size[1],
                                     &gl_emlrtBCI);
              }

              input_sizes_idx_1 = k;
            }

            b_loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((b_loop_ub < 1) || (b_loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(b_loop_ub, 1, prmtr_level_store->size[0],
                                   &el_emlrtBCI);
            }

            input_sizes[1] = input_sizes_idx_1;
            for (i = 0; i < input_sizes_idx_1; i++) {
              d_tmp_data[i] = prmtr_level_store_data[(b_loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            b_loop_ub = loop_ub - b_input_sizes_idx_1;
            loop_ub = a->size[0] * a->size[1];
            a->size[0] = b_loop_ub;
            a->size[1] = c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(a, loop_ub);
            betag1j_data = a->data;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                betag1j_data[b_i + a->size[0] * i] = shock_series_data
                  [(b_input_sizes_idx_1 + b_i) + shock_series->size[0] * i];
              }
            }

            d_dynamic_size_checks(a, input_sizes, c_input_sizes_idx_1,
                                  input_sizes_idx_1);
            loop_ub = b_a->size[0] * b_a->size[1];
            b_a->size[0] = a->size[0];
            b_a->size[1] = a->size[1];
            emxEnsureCapacity_real_T(b_a, loop_ub);
            b0_m_data = b_a->data;
            loop_ub = a->size[0] * a->size[1] - 1;
            for (i = 0; i <= loop_ub; i++) {
              b0_m_data[i] = betag1j_data[i];
            }

            g_mtimes(b_a, d_tmp_data, input_sizes, posterior_moments);
            posterior_moments_data = posterior_moments->data;
            loop_ub = y->size[0];
            if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1)
                 && (posterior_moments->size[0] != 1))) {
              emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
                &cc_emlrtECI);
            }

            if (y->size[0] == posterior_moments->size[0]) {
              for (i = 0; i < loop_ub; i++) {
                y_data[i] -= posterior_moments_data[i];
              }
            } else {
              b_minus(y, posterior_moments);
              y_data = y->data;
            }
          }

          loop_ub = x_hat->size[0] * x_hat->size[1];
          x_hat->size[0] = x->size[0];
          x_hat->size[1] = x->size[1];
          emxEnsureCapacity_real_T(x_hat, loop_ub);
          x_hat_data = x_hat->data;
          loop_ub = x->size[0] * x->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_hat_data[i] = x_data[i];
          }
        }

        /* =================  PRIOR PARAMETERS ==================== */
        c_input_sizes_idx_1 = x_hat->size[1];
        loop_ub = b0_m->size[0];
        b0_m->size[0] = x_hat->size[1];
        emxEnsureCapacity_real_T(b0_m, loop_ub);
        b0_m_data = b0_m->data;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          b0_m_data[i] = 0.0;
        }

        eye(x_hat->size[1], Bayes_irfs_lower);
        Bayes_irfs_lower_data = Bayes_irfs_lower->data;
        loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
        for (i = 0; i < loop_ub; i++) {
          Bayes_irfs_lower_data[i] *= 1.0E+10;
        }

        if (o_smoothing == 1.0) {
          if ((h < o_peak) && (h > 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[0],
                                     &ii_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[0],
                                     &ji_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &ki_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &li_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            L_sc = o_lambda_smooth / ((o_base + o_peak) - h);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &kc_emlrtBCI);
            }

            L_sc = sige2_data[d_i - 1] * (L_sc * L_sc);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (i = 0; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &n_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * i] =
                  Bayes_irfs_data[b_i + b_loop_ub * i];
              }
            }

            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &gi_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &hi_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &lc_emlrtBCI);
            }

            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              d_tmp_data[b_i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * b_i) - 1];
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (x_hat->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x_hat->size[1], &ei_emlrtBCI);
              }

              if ((int)l > x_hat->size[1]) {
                rtDynamicBoundsError((int)l, 1, x_hat->size[1], &fi_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            L_sc = rt_powd_snf(o_gamma_lr, o_peak - h);
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              f_tmp_data[b_i] = (1.0 - L_sc) * d_tmp_data[b_i];
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &o_emlrtECI);
            }

            for (i = 0; i < loop_ub; i++) {
              b0_m_data[i] = f_tmp_data[i];
            }
          }

          if ((h >= o_peak) && (h > 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[0],
                                     &ai_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[0],
                                     &bi_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &ci_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &di_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            L_sc = o_lambda_smooth / ((o_base + h) - o_peak);
            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &mc_emlrtBCI);
            }

            L_sc = sige2_data[d_i - 1] * (L_sc * L_sc);
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (i = 0; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &p_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * i] =
                  Bayes_irfs_data[b_i + b_loop_ub * i];
              }
            }

            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &xh_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &yh_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &nc_emlrtBCI);
            }

            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              d_tmp_data[b_i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * b_i) - 1];
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (x_hat->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x_hat->size[1], &vh_emlrtBCI);
              }

              if ((int)l > x_hat->size[1]) {
                rtDynamicBoundsError((int)l, 1, x_hat->size[1], &wh_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            L_sc = rt_powd_snf(o_gamma_lr, h - o_peak);
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              f_tmp_data[b_i] = (L_sc - 1.0) * d_tmp_data[b_i];
            }

            if (loop_ub != b_loop_ub) {
              rtSizeEq1DError(loop_ub, b_loop_ub, &q_emlrtECI);
            }

            for (i = 0; i < loop_ub; i++) {
              b0_m_data[i] = f_tmp_data[i];
            }
          }
        }

        if (h > 0.0) {
          scc_prior_fcn(h, o_scc_lags, expl_temp.mean_decay,
                        expl_temp.scc_offset, betag1j, betag);
          instrumented_variables_data = betag->data;
          betag1j_data = betag1j->data;
          loop_ub = betag1j->size[0];
          for (b_i = 0; b_i < loop_ub; b_i++) {
            if (b_i + 1 > loop_ub) {
              rtDynamicBoundsError(b_i + 1, 1, loop_ub, &oc_emlrtBCI);
            }

            b_loop_ub = (int)(((unsigned int)b_b + (unsigned int)b_i) + 1U);
            if ((b_loop_ub < 1) || (b_loop_ub > c_input_sizes_idx_1)) {
              rtDynamicBoundsError(b_loop_ub, 1, c_input_sizes_idx_1,
                                   &pc_emlrtBCI);
            }

            b0_m_data[b_loop_ub - 1] = betag1j_data[b_i];
            if (b_i + 1 > betag->size[0]) {
              rtDynamicBoundsError(b_i + 1, 1, betag->size[0], &qc_emlrtBCI);
            }

            if (b_loop_ub > Bayes_irfs_lower->size[0]) {
              rtDynamicBoundsError(b_loop_ub, 1, Bayes_irfs_lower->size[0],
                                   &rc_emlrtBCI);
            }

            if (b_loop_ub > Bayes_irfs_lower->size[1]) {
              rtDynamicBoundsError(b_loop_ub, 1, Bayes_irfs_lower->size[1],
                                   &sc_emlrtBCI);
            }

            Bayes_irfs_lower_data[(b_loop_ub + Bayes_irfs_lower->size[0] *
              (b_loop_ub - 1)) - 1] = instrumented_variables_data[b_i] *
              instrumented_variables_data[b_i];
          }
        }

        if ((expl_temp.impact_prior == 1.0) && (h == 0.0)) {
          if ((d_i == 1) && (expl_temp.proxy_first == 1.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
              loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &nh_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (x_hat->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x_hat->size[1], &oh_emlrtBCI);
              }

              if ((int)l > x_hat->size[1]) {
                rtDynamicBoundsError((int)l, 1, x_hat->size[1], &ph_emlrtBCI);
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
              b_loop_ub = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[0],
                                     &jh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[0],
                                     &kh_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &lh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &mh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (loop_ub < 1) {
              rtDynamicBoundsError(1, 1, loop_ub, &tc_emlrtBCI);
            }

            L_sc = sige2_data[0] * 0.25;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (i = 0; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &s_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * i] =
                  Bayes_irfs_data[b_i + b_loop_ub * i];
              }
            }
          } else {
            if (l < 1.0) {
              b_loop_ub = 0;
              b_input_sizes_idx_1 = 0;
            } else {
              if (Bayes_irfs_lower->size[0] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[0],
                                     &rh_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[0]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[0],
                                     &sh_emlrtBCI);
              }

              b_loop_ub = (int)l;
              if (Bayes_irfs_lower->size[1] < 1) {
                rtDynamicBoundsError(1, 1, Bayes_irfs_lower->size[1],
                                     &th_emlrtBCI);
              }

              if ((int)l > Bayes_irfs_lower->size[1]) {
                rtDynamicBoundsError((int)l, 1, Bayes_irfs_lower->size[1],
                                     &uh_emlrtBCI);
              }

              b_input_sizes_idx_1 = (int)l;
            }

            loop_ub = sige2->size[0] * sige2->size[1];
            if (d_i > loop_ub) {
              rtDynamicBoundsError(d_i, 1, loop_ub, &qh_emlrtBCI);
            }

            L_sc = sige2_data[d_i - 1] * 225.0;
            eye(l, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (i = 0; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= L_sc;
            }

            result[0] = b_loop_ub;
            result[1] = b_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &tb_emlrtECI);
            for (i = 0; i < b_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                Bayes_irfs_lower_data[b_i + Bayes_irfs_lower->size[0] * i] =
                  Bayes_irfs_data[b_i + b_loop_ub * i];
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
          for (i = 0; i < b_loop_ub; i++) {
            b0s1_m_data[i] = 0.0;
          }

          eye(z->size[1], b0s1_v);
          b0s1_v_data = b0s1_v->data;
          loop_ub = b0s1_v->size[0] * b0s1_v->size[1];
          for (i = 0; i < loop_ub; i++) {
            b0s1_v_data[i] *= 1.0E+10;
          }

          if (expl_temp.prior_iv == 1.0) {
            if (k < 1) {
              loop_ub = 0;
            } else {
              if (z->size[1] < 1) {
                rtDynamicBoundsError(1, 1, z->size[1], &hh_emlrtBCI);
              }

              if (k > z->size[1]) {
                rtDynamicBoundsError(k, 1, z->size[1], &ih_emlrtBCI);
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
              b_loop_ub = 0;
              c_input_sizes_idx_1 = 0;
            } else {
              if (b0s1_v->size[0] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[0], &dh_emlrtBCI);
              }

              if (k > b0s1_v->size[0]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[0], &eh_emlrtBCI);
              }

              b_loop_ub = k;
              if (b0s1_v->size[1] < 1) {
                rtDynamicBoundsError(1, 1, b0s1_v->size[1], &fh_emlrtBCI);
              }

              if (k > b0s1_v->size[1]) {
                rtDynamicBoundsError(k, 1, b0s1_v->size[1], &gh_emlrtBCI);
              }

              c_input_sizes_idx_1 = k;
            }

            eye(k, Bayes_irfs);
            Bayes_irfs_data = Bayes_irfs->data;
            loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
            for (i = 0; i < loop_ub; i++) {
              Bayes_irfs_data[i] *= 0.25;
            }

            result[0] = b_loop_ub;
            result[1] = c_input_sizes_idx_1;
            rtSubAssignSizeCheck(&result[0], 2, &Bayes_irfs->size[0], 2,
                                 &u_emlrtECI);
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              for (b_i = 0; b_i < b_loop_ub; b_i++) {
                b0s1_v_data[b_i + b0s1_v->size[0] * i] = Bayes_irfs_data[b_i +
                  b_loop_ub * i];
              }
            }
          }
        }

        loop_ub = sige2->size[0] * sige2->size[1];
        if (d_i > loop_ub) {
          rtDynamicBoundsError(d_i, 1, loop_ub, &uc_emlrtBCI);
        }

        d0 = 52.0 * sige2_data[d_i - 1];
        if (loop_ub < 1) {
          rtDynamicBoundsError(1, 1, loop_ub, &vc_emlrtBCI);
        }

        p = 52.0 * sige2_data[0];
        if (g == 1.0) {
          L_sc = (((double)d_i - 1.0) * (o_h_max + 1.0) + h) + 1.0;
          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &ic_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > prmtr_point_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, prmtr_point_store->size[0],
                                 &wc_emlrtBCI);
          }

          loop_ub = betagl->size[0];
          betagl->size[0] = d_loop_ub;
          emxEnsureCapacity_real_T(betagl, loop_ub);
          b0_m_data = betagl->data;
          for (i = 0; i < d_loop_ub; i++) {
            b0_m_data[i] = prmtr_point_store_data[((int)L_sc +
              prmtr_point_store->size[0] * i) - 1];
          }

          if (o_iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_point_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_point_store->size[0],
                                     &kg_emlrtBCI);
              }

              if ((int)l > prmtr1_point_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_point_store->size[0],
                                     &lg_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            c_input_sizes_idx_1 = prmtr1_point_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_point_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (i = 0; i < b_loop_ub; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                betagl1_data[b_i + betagl1->size[0] * i] =
                  prmtr1_point_store_data[i + prmtr1_point_store->size[0] * b_i];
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
            L_sc = fmin(h, o_scc_lags);
            c_input_sizes_idx_1 = betagl->size[0];
            loop_ub = (int)floor(L_sc);
            if (L_sc != loop_ub) {
              rtIntegerError(L_sc, &jc_emlrtDCI);
            }

            b_loop_ub = betagl->size[0];
            input_sizes_idx_1 = (int)L_sc;
            betagl->size[0] += input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            if (input_sizes_idx_1 != loop_ub) {
              rtIntegerError(L_sc, &kc_emlrtDCI);
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              b0_m_data[c_input_sizes_idx_1 + i] = 0.0;
            }
          }

          if ((o_leads == 1.0) && (h > 0.0)) {
            c_input_sizes_idx_1 = betagl->size[0];
            L_sc = (double)k * fmin(h, o_p);
            if (!(L_sc >= 0.0)) {
              rtNonNegativeError(L_sc, &lc_emlrtDCI);
            }

            loop_ub = (int)floor(L_sc);
            if (L_sc != loop_ub) {
              rtIntegerError(L_sc, &mc_emlrtDCI);
            }

            b_loop_ub = betagl->size[0];
            input_sizes_idx_1 = (int)L_sc;
            betagl->size[0] += input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, b_loop_ub);
            b0_m_data = betagl->data;
            if (input_sizes_idx_1 != loop_ub) {
              rtIntegerError(L_sc, &nc_emlrtDCI);
            }

            for (i = 0; i < input_sizes_idx_1; i++) {
              b0_m_data[c_input_sizes_idx_1 + i] = 0.0;
            }
          }

          if (d_i > e_loop_ub) {
            rtDynamicBoundsError(d_i, 1, e_loop_ub, &xc_emlrtBCI);
          }

          if (has_dummies_data[d_i - 1]) {
            if (d_i > dummy_eq_size[0]) {
              rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &yc_emlrtBCI);
            }

            loop_ub = dummy_eq_size[1];
            input_sizes[1] = dummy_eq_size[1];
            for (i = 0; i < loop_ub; i++) {
              d_dummy_eq_data[i] = b_dummy_eq_data[(d_i + dummy_eq_size[0] * i)
                - 1];
            }

            b_loop_ub = intnnz(d_dummy_eq_data, input_sizes);
            c_input_sizes_idx_1 = betagl->size[0];
            loop_ub = betagl->size[0];
            betagl->size[0] += b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (i = 0; i < b_loop_ub; i++) {
              b0_m_data[c_input_sizes_idx_1 + i] = 0.0;
            }
          }
        } else {
          if (o_iv == 1.0) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if (prmtr1_lag_store->size[0] < 1) {
                rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0],
                                     &xg_emlrtBCI);
              }

              if ((int)l > prmtr1_lag_store->size[0]) {
                rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                     &yg_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            c_input_sizes_idx_1 = prmtr1_lag_store->size[1];
            loop_ub = betagl1->size[0] * betagl1->size[1];
            betagl1->size[0] = prmtr1_lag_store->size[1];
            betagl1->size[1] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl1, loop_ub);
            betagl1_data = betagl1->data;
            for (i = 0; i < b_loop_ub; i++) {
              for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
                betagl1_data[b_i + betagl1->size[0] * i] =
                  prmtr1_lag_store_data[i + prmtr1_lag_store->size[0] * b_i];
              }
            }

            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &vg_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &wg_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            c_input_sizes_idx_1 = (int)((double)N * h + (double)d_i);
            if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(c_input_sizes_idx_1, 1, i2, &mg_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[b_i] = prmtr_lag_store_data[(c_input_sizes_idx_1 +
                prmtr_lag_store->size[0] * b_i) - 1];
            }
          } else {
            if (n_xnd < 1) {
              b_loop_ub = 0;
            } else {
              if (i1 < 1) {
                rtDynamicBoundsError(1, 1, i1, &bh_emlrtBCI);
              }

              if (n_xnd > i1) {
                rtDynamicBoundsError(n_xnd, 1, i1, &ch_emlrtBCI);
              }

              b_loop_ub = n_xnd;
            }

            c_input_sizes_idx_1 = (int)((double)N * h + (double)d_i);
            if ((c_input_sizes_idx_1 < 1) || (c_input_sizes_idx_1 > i2)) {
              rtDynamicBoundsError(c_input_sizes_idx_1, 1, i2, &ah_emlrtBCI);
            }

            loop_ub = betagl->size[0];
            betagl->size[0] = b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[b_i] = prmtr_lag_store_data[(c_input_sizes_idx_1 +
                prmtr_lag_store->size[0] * b_i) - 1];
            }
          }

          if ((o_leads == 1.0) && (h > 0.0)) {
            L_sc = (double)k * fmin(o_p, h);
            if (L_sc < 1.0) {
              b_loop_ub = 0;
            } else {
              if (leads_lag_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, leads_lag_store->size[1],
                                     &tg_emlrtBCI);
              }

              if (L_sc != (int)floor(L_sc)) {
                rtIntegerError(L_sc, &xc_emlrtDCI);
              }

              if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
                rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                     &ug_emlrtBCI);
              }

              b_loop_ub = (int)L_sc;
            }

            c_input_sizes_idx_1 = betagl->size[0];
            loop_ub = betagl->size[0];
            betagl->size[0] += b_loop_ub;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            L_sc = (double)N * h * (double)k + (double)d_i;
            if (L_sc != (int)L_sc) {
              rtIntegerError(L_sc, &wc_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                   &ng_emlrtBCI);
            }

            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[c_input_sizes_idx_1 + b_i] = leads_lag_store_data[((int)
                L_sc + leads_lag_store->size[0] * b_i) - 1];
            }
          }

          if (d_i > e_loop_ub) {
            rtDynamicBoundsError(d_i, 1, e_loop_ub, &og_emlrtBCI);
          }

          if (has_dummies_data[d_i - 1]) {
            double h_tmp_data[14];
            if (d_i > dummy_eq_size[0]) {
              rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &pg_emlrtBCI);
            }

            loop_ub = dummy_eq_size[1];
            b_input_sizes_idx_1 = 0;
            b_loop_ub = 0;
            for (i = 0; i < loop_ub; i++) {
              b = b_dummy_eq_data[(d_i + dummy_eq_size[0] * i) - 1];
              if (b) {
                b_input_sizes_idx_1++;
                g_tmp_data[b_loop_ub] = (signed char)i;
                b_loop_ub++;
              }
            }

            if (((int)(h + 1.0) < 1) || ((int)(h + 1.0) > f_loop_ub)) {
              rtDynamicBoundsError((int)(h + 1.0), 1, f_loop_ub, &qg_emlrtBCI);
            }

            if (d_i > N) {
              rtDynamicBoundsError(d_i, 1, N, &rg_emlrtBCI);
            }

            for (i = 0; i < b_input_sizes_idx_1; i++) {
              g_input_sizes_idx_1 = g_tmp_data[i];
              if ((g_input_sizes_idx_1 < 0) || (g_input_sizes_idx_1 >
                   dummies_lag_store->size[1] - 1)) {
                rtDynamicBoundsError(g_input_sizes_idx_1, 0,
                                     dummies_lag_store->size[1] - 1,
                                     &sg_emlrtBCI);
              }

              h_tmp_data[i] = dummies_lag_store_data[(((int)(h + 1.0) +
                dummies_lag_store->size[0] * g_input_sizes_idx_1) +
                dummies_lag_store->size[0] * dummies_lag_store->size[1] * (d_i -
                1)) - 1];
            }

            loop_ub = 1;
            if (b_input_sizes_idx_1 > 1) {
              loop_ub = b_input_sizes_idx_1;
            }

            if (b_input_sizes_idx_1 >= loop_ub) {
              loop_ub = b_input_sizes_idx_1;
            }

            if (b_input_sizes_idx_1 > loop_ub) {
              q_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
            }

            b_loop_ub = betagl->size[0];
            loop_ub = betagl->size[0];
            betagl->size[0] += b_input_sizes_idx_1;
            emxEnsureCapacity_real_T(betagl, loop_ub);
            b0_m_data = betagl->data;
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              b0_m_data[b_loop_ub + b_i] = h_tmp_data[b_i];
            }
          }
        }

        /* sign restriction for this equation (see opts.sign_restrictions): [] keeps GEN_BETA's legacy hard-coded NZ restrictions; first-stage (IV) draws are never sign-restricted */
        if (expl_temp.sign_restrictions.size[0] == 0) {
          b_dummy_eq_size[0] = 0;
          b_dummy_eq_size[1] = 0;
          input_sizes[0] = 0;
          input_sizes[1] = 0;
        } else {
          b_dummy_eq_size[0] = 1;
          b_dummy_eq_size[1] = 1;
          if (d_i > expl_temp.sign_restrictions.size[0]) {
            rtDynamicBoundsError(d_i, 1, expl_temp.sign_restrictions.size[0],
                                 &jg_emlrtBCI);
          }

          j = expl_temp.sign_restrictions.data[d_i - 1];
          input_sizes[0] = 1;
          input_sizes[1] = 1;
          sr_first_data = 0.0;
        }

        /* =================START SAMPLING================ */
        if (o_iv == 1.0) {
          if ((d_i == 1) && (h == 0.0)) {
            Bayes_irfs_upper->size[0] = 0;
            Bayes_irfs_upper->size[1] = 0;
            if (l == 1.0) {
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &ad_emlrtBCI);
              }

              b_loop_ub = x->size[0];
              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = x_data[i];
              }

              L_sc = GEN_SIG(posterior_moments, z, betagl1, p, o_prior_only);
              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &bd_emlrtBCI);
              }

              loop_ub = posterior_moments->size[0];
              posterior_moments->size[0] = x->size[0];
              emxEnsureCapacity_real_T(posterior_moments, loop_ub);
              posterior_moments_data = posterior_moments->data;
              for (i = 0; i < b_loop_ub; i++) {
                posterior_moments_data[i] = x_data[i];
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
              for (i = 0; i < b_loop_ub; i++) {
                betag1_data[i] = betag1j_data[i];
              }

              if (x->size[1] < 1) {
                rtDynamicBoundsError(1, 1, x->size[1], &cd_emlrtBCI);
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
              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = z->size[0];
              b_endogenous_variables->size[1] = z->size[1];
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              betag1j_data = b_endogenous_variables->data;
              loop_ub = z->size[0] * z->size[1] - 1;
              for (i = 0; i <= loop_ub; i++) {
                betag1j_data[i] = z_data[i];
              }

              c_mtimes(b_endogenous_variables, betag1j, posterior_moments);
              if ((x->size[0] != posterior_moments->size[0]) && ((x->size[0] !=
                    1) && (posterior_moments->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], posterior_moments->size
                  [0], &v_emlrtECI);
              }
            } else {
              k_loop_ub = z->size[1];
              loop_ub = betag1->size[0] * betag1->size[1];
              betag1->size[0] = z->size[1];
              e_input_sizes_idx_1 = (int)l;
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
                  i6 = 0;
                  i7 = 0;
                } else {
                  if (k + 1 > betagl1->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, betagl1->size[0],
                                         &ig_emlrtBCI);
                  }

                  i6 = k;
                  i7 = betagl1->size[0];
                }

                b_betagl1 = betagl1->size[0];
                if (k + 1 > b0s1_m->size[0]) {
                  i8 = 0;
                  i9 = 0;
                } else {
                  if (k + 1 > b0s1_m->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_m->size[0], &hg_emlrtBCI);
                  }

                  i8 = k;
                  i9 = b0s1_m->size[0];
                }

                b_b0s1_m = b0s1_m->size[0];
                l_loop_ub = i9 - i8;
                if (k + 1 > b0s1_v->size[0]) {
                  i10 = 0;
                  i11 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[0]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[0], &gg_emlrtBCI);
                  }

                  i10 = k;
                  i11 = b0s1_v->size[0];
                }

                if (k + 1 > b0s1_v->size[1]) {
                  i12 = 0;
                  i13 = 0;
                } else {
                  if (k + 1 > b0s1_v->size[1]) {
                    rtDynamicBoundsError(k + 1, 1, b0s1_v->size[1], &fg_emlrtBCI);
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
                    rtDynamicBoundsError(k + 1, 1, z->size[1], &eg_emlrtBCI);
                  }

                  i14 = k;
                  i15 = z->size[1];
                }

                b_z = z->size[1];
                n_loop_ub = i15 - i14;
                o_loop_ub = i7 - i6;
              }

              for (m = 0; m < e_input_sizes_idx_1; m++) {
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
                  for (i = 0; i <= b_loop_ub; i++) {
                    grp_data[i] = L_sc + (double)i;
                  }
                } else {
                  eml_float_colon(L_sc, row, grp);
                  grp_data = grp->data;
                }

                /* side j's own group of instrument columns (rows of betagl1/b0s1_m/b0s1_v, columns of z) -- group_size==1 reduces this exactly to the original single-column-j design */
                j_loop_ub = grp->size[1];
                loop_ub = betagl1j_tmp->size[0];
                betagl1j_tmp->size[0] = grp->size[1];
                emxEnsureCapacity_real_T(betagl1j_tmp, loop_ub);
                betagl1j_tmp_data = betagl1j_tmp->data;
                for (i = 0; i < j_loop_ub; i++) {
                  betagl1j_tmp_data[i] = grp_data[i];
                }

                for (i = 0; i < j_loop_ub; i++) {
                  if (betagl1j_tmp_data[i] != (int)floor(betagl1j_tmp_data[i]))
                  {
                    rtIntegerError(betagl1j_tmp_data[i], &tc_emlrtDCI);
                  }

                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_betagl1)) {
                    rtDynamicBoundsError(loop_ub, 1, b_betagl1, &if_emlrtBCI);
                  }
                }

                if (m + 1 > betagl1->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, betagl1->size[1], &jf_emlrtBCI);
                }

                /* k+1 (not l+1): z's shared/control block starts after all k instrument columns, which only coincided with l+1 when k==l */
                indexShapeCheck(b0s1_m->size[0], grp->size);
                result[1] = i9 - i8;
                indexShapeCheck(b0s1_m->size[0], result);
                loop_ub = b0s1_mj->size[0];
                b0s1_mj->size[0] = (grp->size[1] + i9) - i8;
                emxEnsureCapacity_real_T(b0s1_mj, loop_ub);
                b0_m_data = b0s1_mj->data;
                for (i = 0; i < j_loop_ub; i++) {
                  loop_ub = (int)grp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_b0s1_m)) {
                    rtDynamicBoundsError(loop_ub, 1, b_b0s1_m, &kf_emlrtBCI);
                  }

                  b0_m_data[i] = b0s1_m_data[loop_ub - 1];
                }

                for (i = 0; i < l_loop_ub; i++) {
                  b0_m_data[i + grp->size[1]] = b0s1_m_data[i8 + i];
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = grp->size[1];
                b_prmtr_lag_store->size[1] = grp->size[1];
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < j_loop_ub; i++) {
                  for (b_i = 0; b_i < j_loop_ub; b_i++) {
                    loop_ub = (int)betagl1j_tmp_data[b_i];
                    if ((loop_ub < 1) || (loop_ub > b_b0s1_v)) {
                      rtDynamicBoundsError(loop_ub, 1, b_b0s1_v, &lf_emlrtBCI);
                    }

                    b_loop_ub = (int)betagl1j_tmp_data[i];
                    if ((b_loop_ub < 1) || (b_loop_ub > c_b0s1_v)) {
                      rtDynamicBoundsError(b_loop_ub, 1, c_b0s1_v, &mf_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = b0s1_v_data[(loop_ub + b0s1_v->size[0] * (b_loop_ub - 1))
                      - 1];
                  }
                }

                diag(b_prmtr_lag_store, posterior_moments);
                posterior_moments_data = posterior_moments->data;
                b_loop_ub = i11 - i10;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = b_loop_ub;
                b_prmtr_lag_store->size[1] = i13 - i12;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < m_loop_ub; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = b0s1_v_data[(i10 + b_i) + b0s1_v->size[0] * (i12 + i)];
                  }
                }

                diag(b_prmtr_lag_store, betag1j);
                betag1j_data = betag1j->data;
                f_input_sizes_idx_1 = posterior_moments->size[0] + betag1j->
                  size[0];
                loop_ub = r2->size[0];
                r2->size[0] = f_input_sizes_idx_1;
                emxEnsureCapacity_real_T(r2, loop_ub);
                b0_m_data = r2->data;
                loop_ub = posterior_moments->size[0];
                for (i = 0; i < loop_ub; i++) {
                  b0_m_data[i] = posterior_moments_data[i];
                }

                loop_ub = betag1j->size[0];
                for (i = 0; i < loop_ub; i++) {
                  b0_m_data[i + posterior_moments->size[0]] = betag1j_data[i];
                }

                eye(b0s1_mj->size[0], Bayes_irfs);
                Bayes_irfs_data = Bayes_irfs->data;
                if ((f_input_sizes_idx_1 != Bayes_irfs->size[0]) &&
                    ((f_input_sizes_idx_1 != 1) && (Bayes_irfs->size[0] != 1)))
                {
                  emlrtDimSizeImpxCheckR2021b(f_input_sizes_idx_1,
                    Bayes_irfs->size[0], &pb_emlrtECI);
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &nf_emlrtBCI);
                }

                for (i = 0; i < j_loop_ub; i++) {
                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > b_z)) {
                    rtDynamicBoundsError(loop_ub, 1, b_z, &of_emlrtBCI);
                  }
                }

                b = ((z->size[0] != 0) && (betagl1j_tmp->size[0] != 0));
                if (b) {
                  b_input_sizes_idx_1 = z->size[0];
                } else if ((z->size[0] != 0) && (i15 - i14 != 0)) {
                  b_input_sizes_idx_1 = z->size[0];
                } else {
                  b_input_sizes_idx_1 = z->size[0];
                }

                if ((z->size[0] != b_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (betagl1j_tmp->size[0] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((z->size[0] != b_input_sizes_idx_1) && ((z->size[0] != 0) &&
                     (i15 - i14 != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (b_input_sizes_idx_1 == 0);
                if (empty_non_axis_sizes || b) {
                  c_input_sizes_idx_1 = betagl1j_tmp->size[0];
                } else {
                  c_input_sizes_idx_1 = 0;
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
                for (i = 0; i < j_loop_ub; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = z_data[b_i + z->size[0] * ((int)betagl1j_tmp_data[i] - 1)];
                  }
                }

                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = z->size[0];
                b_endogenous_variables->size[1] = i15 - i14;
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                for (i = 0; i < n_loop_ub; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    betag1j_data[b_i + b_endogenous_variables->size[0] * i] =
                      z_data[b_i + z->size[0] * (i14 + i)];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = b_input_sizes_idx_1;
                input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
                Bayes_irfs_median->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * i]
                      = b_prmtr_lag_store_data[b_i + b_input_sizes_idx_1 * i];
                  }
                }

                for (i = 0; i < sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                    Bayes_irfs_median_data[b_i + Bayes_irfs_median->size[0] * (i
                      + c_input_sizes_idx_1)] = betag1j_data[b_i +
                      b_input_sizes_idx_1 * i];
                  }
                }

                /* this side's own instrument group plus the shared/control columns -- excludes the OTHER sides' instrument groups, same exclusion-restriction logic as the original single-column design */
                d_input_sizes_idx_1 = x->size[0];
                loop_ub = r->size[0];
                r->size[0] = x->size[0];
                emxEnsureCapacity_boolean_T(r, loop_ub);
                b_shock_series_data = r->data;
                for (i = 0; i < d_input_sizes_idx_1; i++) {
                  b_shock_series_data[i] = (x_data[i + x->size[0] * m] != 0.0);
                }

                b_loop_ub = 0;
                for (i = 0; i < d_input_sizes_idx_1; i++) {
                  if (b_shock_series_data[i]) {
                    b_loop_ub++;
                  }
                }

                loop_ub = r6->size[0];
                r6->size[0] = b_loop_ub;
                emxEnsureCapacity_int32_T(r6, loop_ub);
                r7 = r6->data;
                loop_ub = 0;
                for (i = 0; i < d_input_sizes_idx_1; i++) {
                  if (b_shock_series_data[i]) {
                    r7[loop_ub] = i;
                    loop_ub++;
                  }
                }

                b_loop_ub = r6->size[0];
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = r6->size[0];
                b_prmtr_lag_store->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    if (r7[b_i] > Bayes_irfs_median->size[0] - 1) {
                      rtDynamicBoundsError(r7[b_i], 0, Bayes_irfs_median->size[0]
                                           - 1, &pf_emlrtBCI);
                    }

                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = Bayes_irfs_median_data[r7[b_i] + Bayes_irfs_median->
                      size[0] * i];
                  }
                }

                loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
                Bayes_irfs_median->size[0] = r6->size[0];
                Bayes_irfs_median->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (i = 0; i < loop_ub; i++) {
                  Bayes_irfs_median_data[i] = b_prmtr_lag_store_data[i];
                }

                loop_ub = betag->size[0];
                betag->size[0] = r6->size[0];
                emxEnsureCapacity_real_T(betag, loop_ub);
                instrumented_variables_data = betag->data;
                for (i = 0; i < b_loop_ub; i++) {
                  if (r7[i] > x->size[0] - 1) {
                    rtDynamicBoundsError(r7[i], 0, x->size[0] - 1, &qf_emlrtBCI);
                  }

                  instrumented_variables_data[i] = x_data[r7[i] + x->size[0] * m];
                }

                loop_ub = posterior_moments->size[0];
                posterior_moments->size[0] = (betagl1j_tmp->size[0] + i7) - i6;
                emxEnsureCapacity_real_T(posterior_moments, loop_ub);
                posterior_moments_data = posterior_moments->data;
                for (i = 0; i < j_loop_ub; i++) {
                  posterior_moments_data[i] = betagl1_data[((int)
                    betagl1j_tmp_data[i] + betagl1->size[0] * m) - 1];
                }

                for (i = 0; i < o_loop_ub; i++) {
                  posterior_moments_data[i + betagl1j_tmp->size[0]] =
                    betagl1_data[(i6 + i) + betagl1->size[0] * m];
                }

                L_sc = b_GEN_SIG(betag, Bayes_irfs_median, posterior_moments, p,
                                 o_prior_only);
                if (r2->size[0] == Bayes_irfs->size[0]) {
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = f_input_sizes_idx_1;
                  b_loop_ub = Bayes_irfs->size[1];
                  b_prmtr_lag_store->size[1] = Bayes_irfs->size[1];
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    for (b_i = 0; b_i < f_input_sizes_idx_1; b_i++) {
                      b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                        i] = b0_m_data[b_i] * Bayes_irfs_data[b_i +
                        Bayes_irfs->size[0] * i];
                    }
                  }

                  GEN_BETA(betag, Bayes_irfs_median, L_sc, b0s1_mj,
                           b_prmtr_lag_store, 1.0, 0.0, l, opts->norm_sign.data,
                           opts->norm_sign.size[0], o_sign_lag, o_prior_only,
                           &sr_first_data, input_sizes, betag1j);
                  betag1j_data = betag1j->data;
                } else {
                  binary_expand_op_17(betag1j, betag, Bayes_irfs_median, L_sc,
                                      b0s1_mj, r2, Bayes_irfs, l, opts,
                                      o_sign_lag, o_prior_only, &sr_first_data,
                                      input_sizes);
                  betag1j_data = betag1j->data;
                }

                if (group_size < 1.0) {
                  b_loop_ub = 0;
                } else {
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(1, 1, betag1j->size[0], &cg_emlrtBCI);
                  }

                  if (group_size != (int)floor(group_size)) {
                    rtIntegerError(group_size, &vc_emlrtDCI);
                  }

                  if (((int)group_size < 1) || ((int)group_size > betag1j->size
                       [0])) {
                    rtDynamicBoundsError((int)group_size, 1, betag1j->size[0],
                                         &dg_emlrtBCI);
                  }

                  b_loop_ub = (int)group_size;
                }

                result[1] = b_loop_ub;
                indexShapeCheck(betag1j->size[0], result);
                loop_ub = r3->size[0];
                r3->size[0] = grp->size[1];
                emxEnsureCapacity_int32_T(r3, loop_ub);
                r7 = r3->data;
                for (i = 0; i < j_loop_ub; i++) {
                  loop_ub = (int)betagl1j_tmp_data[i];
                  if ((loop_ub < 1) || (loop_ub > k_loop_ub)) {
                    rtDynamicBoundsError(loop_ub, 1, k_loop_ub, &rf_emlrtBCI);
                  }

                  r7[i] = loop_ub - 1;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &sf_emlrtBCI);
                }

                rtSubAssignSizeCheck(&grp->size[1], 1, &b_loop_ub, 1,
                                     &qb_emlrtECI);
                for (i = 0; i < j_loop_ub; i++) {
                  betag1_data[r7[i] + betag1->size[0] * m] = betag1j_data[i];
                }

                if (group_size + 1.0 > betag1j->size[0]) {
                  input_sizes_idx_1 = 0;
                  loop_ub = 0;
                } else {
                  if (group_size + 1.0 != (int)floor(group_size + 1.0)) {
                    rtIntegerError(group_size + 1.0, &uc_emlrtDCI);
                  }

                  if (((int)(group_size + 1.0) < 1) || ((int)(group_size + 1.0) >
                       betag1j->size[0])) {
                    rtDynamicBoundsError((int)(group_size + 1.0), 1,
                                         betag1j->size[0], &ag_emlrtBCI);
                  }

                  input_sizes_idx_1 = (int)(group_size + 1.0) - 1;
                  if (betag1j->size[0] < 1) {
                    rtDynamicBoundsError(betag1j->size[0], 1, betag1j->size[0],
                                         &bg_emlrtBCI);
                  }

                  loop_ub = betag1j->size[0];
                }

                b_loop_ub = loop_ub - input_sizes_idx_1;
                result[1] = b_loop_ub;
                indexShapeCheck(betag1j->size[0], result);
                if (k + 1 > betag1->size[0]) {
                  c_input_sizes_idx_1 = 1;
                  loop_ub = 0;
                } else {
                  if (k + 1 > k_loop_ub) {
                    rtDynamicBoundsError(k + 1, 1, k_loop_ub, &yf_emlrtBCI);
                  }

                  c_input_sizes_idx_1 = k + 1;
                  loop_ub = k_loop_ub;
                }

                if (m + 1 > (int)l) {
                  rtDynamicBoundsError(m + 1, 1, (int)l, &tf_emlrtBCI);
                }

                b_input_sizes_idx_1 = loop_ub - c_input_sizes_idx_1;
                loop_ub = b_input_sizes_idx_1 + 1;
                rtSubAssignSizeCheck(&loop_ub, 1, &b_loop_ub, 1, &rb_emlrtECI);
                for (i = 0; i <= b_input_sizes_idx_1; i++) {
                  betag1_data[((c_input_sizes_idx_1 + i) + betag1->size[0] * m)
                    - 1] = betag1j_data[input_sizes_idx_1 + i];
                }

                if (m + 1 > x->size[1]) {
                  rtDynamicBoundsError(m + 1, 1, x->size[1], &uf_emlrtBCI);
                }

                if ((int)((unsigned int)m + 1U) > (int)l) {
                  rtDynamicBoundsError((int)((unsigned int)m + 1U), 1, (int)l,
                                       &vf_emlrtBCI);
                }

                loop_ub = betag->size[0];
                betag->size[0] = k_loop_ub;
                emxEnsureCapacity_real_T(betag, loop_ub);
                instrumented_variables_data = betag->data;
                for (i = 0; i < k_loop_ub; i++) {
                  instrumented_variables_data[i] = betag1_data[i + betag1->size
                    [0] * m];
                }

                b_dynamic_size_checks(z, betag, z->size[1], betag1->size[0]);
                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = z->size[0];
                b_endogenous_variables->size[1] = z->size[1];
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                loop_ub = z->size[0] * z->size[1] - 1;
                for (i = 0; i <= loop_ub; i++) {
                  betag1j_data[i] = z_data[i];
                }

                c_mtimes(b_endogenous_variables, betag, betag1j);
                if ((x->size[0] != betag1j->size[0]) && ((x->size[0] != 1) &&
                     (betag1j->size[0] != 1))) {
                  emlrtDimSizeImpxCheckR2021b(x->size[0], betag1j->size[0],
                    &sb_emlrtECI);
                }

                if (x->size[0] == betag1j->size[0]) {
                  loop_ub = betag1j->size[0];
                  betag1j->size[0] = x->size[0];
                  emxEnsureCapacity_real_T(betag1j, loop_ub);
                  betag1j_data = betag1j->data;
                  for (i = 0; i < d_input_sizes_idx_1; i++) {
                    betag1j_data[i] = x_data[i + x->size[0] * m] -
                      betag1j_data[i];
                  }
                } else {
                  binary_expand_op_15(betag1j, x, m);
                  betag1j_data = betag1j->data;
                }

                b = ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->
                      size[1] != 0));
                if (b) {
                  b_loop_ub = Bayes_irfs_upper->size[0];
                } else if (betag1j->size[0] != 0) {
                  b_loop_ub = betag1j->size[0];
                } else {
                  b_loop_ub = Bayes_irfs_upper->size[0];
                }

                if ((Bayes_irfs_upper->size[0] != b_loop_ub) &&
                    ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->
                      size[1] != 0))) {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0))
                {
                  rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
                }

                empty_non_axis_sizes = (b_loop_ub == 0);
                if (empty_non_axis_sizes || b) {
                  b_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
                } else {
                  b_input_sizes_idx_1 = 0;
                }

                if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                  c_input_sizes_idx_1 = 1;
                } else {
                  c_input_sizes_idx_1 = 0;
                }

                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                b_prmtr_lag_store->size[0] = b_loop_ub;
                input_sizes_idx_1 = b_input_sizes_idx_1 + c_input_sizes_idx_1;
                b_prmtr_lag_store->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i]
                      = Bayes_irfs_upper_data[b_i + b_loop_ub * i];
                  }
                }

                for (i = 0; i < c_input_sizes_idx_1; i++) {
                  for (b_i = 0; b_i < b_loop_ub; b_i++) {
                    b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                      b_input_sizes_idx_1] = betag1j_data[b_i];
                  }
                }

                b_loop_ub = b_prmtr_lag_store->size[0];
                loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
                Bayes_irfs_upper->size[0] = b_prmtr_lag_store->size[0];
                Bayes_irfs_upper->size[1] = input_sizes_idx_1;
                emxEnsureCapacity_real_T(Bayes_irfs_upper, loop_ub);
                Bayes_irfs_upper_data = Bayes_irfs_upper->data;
                loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
                for (i = 0; i < loop_ub; i++) {
                  Bayes_irfs_upper_data[i] = b_prmtr_lag_store_data[i];
                }

                if (m > 0) {
                  if (input_sizes_idx_1 < 1) {
                    rtDynamicBoundsError(1, 1, input_sizes_idx_1, &wf_emlrtBCI);
                  }

                  loop_ub = r4->size[0] * r4->size[1];
                  r4->size[0] = b_prmtr_lag_store->size[0];
                  r4->size[1] = 1;
                  emxEnsureCapacity_real_T(r4, loop_ub);
                  b0_m_data = r4->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    b0_m_data[i] = Bayes_irfs_upper_data[i];
                  }

                  if (input_sizes_idx_1 < 2) {
                    rtDynamicBoundsError(2, 1, 1, &xf_emlrtBCI);
                  }

                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                  Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
                  Bayes_irfs->size[1] = 1;
                  emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                  Bayes_irfs_data = Bayes_irfs->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    Bayes_irfs_data[i] = Bayes_irfs_upper_data[i];
                  }

                  dynamic_size_checks(r4, Bayes_irfs, Bayes_irfs_upper->size[0],
                                      Bayes_irfs_upper->size[0]);
                  mtimes(r4, Bayes_irfs, Bayes_irfs_median);
                  Bayes_irfs_median_data = Bayes_irfs_median->data;
                  loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->
                    size[1];
                  b_prmtr_lag_store->size[0] = 1;
                  b_prmtr_lag_store->size[1] = b_loop_ub;
                  emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
                  b_prmtr_lag_store_data = b_prmtr_lag_store->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    b_prmtr_lag_store_data[b_prmtr_lag_store->size[0] * i] =
                      Bayes_irfs_upper_data[i];
                  }

                  b_mldivide(Bayes_irfs_median, b_prmtr_lag_store, Bayes_irfs);
                  Bayes_irfs_data = Bayes_irfs->data;
                  loop_ub = betag->size[0];
                  betag->size[0] = b_loop_ub;
                  emxEnsureCapacity_real_T(betag, loop_ub);
                  instrumented_variables_data = betag->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    instrumented_variables_data[i] = Bayes_irfs_upper_data[i +
                      Bayes_irfs_upper->size[0]];
                  }

                  b_dynamic_size_checks(Bayes_irfs, betag, Bayes_irfs->size[1],
                                        Bayes_irfs_upper->size[0]);
                  loop_ub = b_endogenous_variables->size[0] *
                    b_endogenous_variables->size[1];
                  b_endogenous_variables->size[0] = Bayes_irfs->size[0];
                  b_endogenous_variables->size[1] = Bayes_irfs->size[1];
                  emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                  betag1j_data = b_endogenous_variables->data;
                  loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1] - 1;
                  for (i = 0; i <= loop_ub; i++) {
                    betag1j_data[i] = Bayes_irfs_data[i];
                  }

                  c_mtimes(b_endogenous_variables, betag, betag1j);
                  betag1j_data = betag1j->data;
                  loop_ub = vjb->size[0] * vjb->size[1];
                  vjb->size[0] = 1;
                  vjb->size[1] = 1;
                  emxEnsureCapacity_real_T(vjb, loop_ub);
                  vjb_data = vjb->data;
                  vjb_data[0] = betag1j_data[0];
                }
              }
            }
          }

          Bayes_irfs_upper->size[0] = 0;
          Bayes_irfs_upper->size[1] = 0;
          if (l == 1.0) {
            if (x->size[1] < 1) {
              rtDynamicBoundsError(1, 1, x->size[1], &dd_emlrtBCI);
            }

            if (betag1->size[1] < 1) {
              rtDynamicBoundsError(1, 1, betag1->size[1], &ed_emlrtBCI);
            }

            b_loop_ub = betag1->size[0];
            loop_ub = betag->size[0];
            betag->size[0] = betag1->size[0];
            emxEnsureCapacity_real_T(betag, loop_ub);
            instrumented_variables_data = betag->data;
            for (i = 0; i < b_loop_ub; i++) {
              instrumented_variables_data[i] = betag1_data[i];
            }

            b_dynamic_size_checks(z11, betag, z11->size[1], betag1->size[0]);
            loop_ub = b_endogenous_variables->size[0] *
              b_endogenous_variables->size[1];
            b_endogenous_variables->size[0] = z11->size[0];
            b_endogenous_variables->size[1] = z11->size[1];
            emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
            betag1j_data = b_endogenous_variables->data;
            loop_ub = z11->size[0] * z11->size[1] - 1;
            for (i = 0; i <= loop_ub; i++) {
              betag1j_data[i] = z11_data[i];
            }

            c_mtimes(b_endogenous_variables, betag, betag1j);
            b_loop_ub = x->size[0];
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
              for (i = 0; i < b_loop_ub; i++) {
                betag1j_data[i] = x_data[i] - betag1j_data[i];
              }
            } else {
              minus(betag1j, x);
              betag1j_data = betag1j->data;
            }

            b_loop_ub = betag1j->size[0];
            loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
            Bayes_irfs_upper->size[0] = betag1j->size[0];
            Bayes_irfs_upper->size[1] = 1;
            emxEnsureCapacity_real_T(Bayes_irfs_upper, loop_ub);
            Bayes_irfs_upper_data = Bayes_irfs_upper->data;
            for (i = 0; i < b_loop_ub; i++) {
              Bayes_irfs_upper_data[i] = betag1j_data[i];
            }
          } else {
            d_input_sizes_idx_1 = (int)l;
            for (m = 0; m < d_input_sizes_idx_1; m++) {
              if (m + 1 > x->size[1]) {
                rtDynamicBoundsError(m + 1, 1, x->size[1], &ef_emlrtBCI);
              }

              if ((int)((unsigned int)m + 1U) > betag1->size[1]) {
                rtDynamicBoundsError((int)((unsigned int)m + 1U), 1,
                                     betag1->size[1], &ff_emlrtBCI);
              }

              b_loop_ub = betag1->size[0];
              loop_ub = betag->size[0];
              betag->size[0] = betag1->size[0];
              emxEnsureCapacity_real_T(betag, loop_ub);
              instrumented_variables_data = betag->data;
              for (i = 0; i < b_loop_ub; i++) {
                instrumented_variables_data[i] = betag1_data[i + betag1->size[0]
                  * m];
              }

              b_dynamic_size_checks(z11, betag, z11->size[1], betag1->size[0]);
              loop_ub = b_endogenous_variables->size[0] *
                b_endogenous_variables->size[1];
              b_endogenous_variables->size[0] = z11->size[0];
              b_endogenous_variables->size[1] = z11->size[1];
              emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
              betag1j_data = b_endogenous_variables->data;
              loop_ub = z11->size[0] * z11->size[1] - 1;
              for (i = 0; i <= loop_ub; i++) {
                betag1j_data[i] = z11_data[i];
              }

              c_mtimes(b_endogenous_variables, betag, betag1j);
              b_loop_ub = x->size[0];
              if ((x->size[0] != betag1j->size[0]) && ((x->size[0] != 1) &&
                   (betag1j->size[0] != 1))) {
                emlrtDimSizeImpxCheckR2021b(x->size[0], betag1j->size[0],
                  &mb_emlrtECI);
              }

              if (x->size[0] == betag1j->size[0]) {
                loop_ub = betag1j->size[0];
                betag1j->size[0] = x->size[0];
                emxEnsureCapacity_real_T(betag1j, loop_ub);
                betag1j_data = betag1j->data;
                for (i = 0; i < b_loop_ub; i++) {
                  betag1j_data[i] = x_data[i + x->size[0] * m] - betag1j_data[i];
                }
              } else {
                binary_expand_op_15(betag1j, x, m);
                betag1j_data = betag1j->data;
              }

              b = ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1]
                    != 0));
              if (b) {
                b_loop_ub = Bayes_irfs_upper->size[0];
              } else if (betag1j->size[0] != 0) {
                b_loop_ub = betag1j->size[0];
              } else {
                b_loop_ub = Bayes_irfs_upper->size[0];
              }

              if ((Bayes_irfs_upper->size[0] != b_loop_ub) &&
                  ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1]
                    != 0))) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              if ((betag1j->size[0] != b_loop_ub) && (betag1j->size[0] != 0)) {
                rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
              }

              empty_non_axis_sizes = (b_loop_ub == 0);
              if (empty_non_axis_sizes || b) {
                b_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
              } else {
                b_input_sizes_idx_1 = 0;
              }

              if (empty_non_axis_sizes || (betag1j->size[0] != 0)) {
                c_input_sizes_idx_1 = 1;
              } else {
                c_input_sizes_idx_1 = 0;
              }

              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              b_prmtr_lag_store->size[0] = b_loop_ub;
              input_sizes_idx_1 = b_input_sizes_idx_1 + c_input_sizes_idx_1;
              b_prmtr_lag_store->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
              b_prmtr_lag_store_data = b_prmtr_lag_store->data;
              for (i = 0; i < b_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
                    Bayes_irfs_upper_data[b_i + b_loop_ub * i];
                }
              }

              for (i = 0; i < c_input_sizes_idx_1; i++) {
                for (b_i = 0; b_i < b_loop_ub; b_i++) {
                  b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
                    b_input_sizes_idx_1] = betag1j_data[b_i];
                }
              }

              b_input_sizes_idx_1 = b_prmtr_lag_store->size[0];
              loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
              Bayes_irfs_upper->size[0] = b_prmtr_lag_store->size[0];
              Bayes_irfs_upper->size[1] = input_sizes_idx_1;
              emxEnsureCapacity_real_T(Bayes_irfs_upper, loop_ub);
              Bayes_irfs_upper_data = Bayes_irfs_upper->data;
              loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
              for (i = 0; i < loop_ub; i++) {
                Bayes_irfs_upper_data[i] = b_prmtr_lag_store_data[i];
              }

              if (m > 0) {
                if (input_sizes_idx_1 < 1) {
                  rtDynamicBoundsError(1, 1, input_sizes_idx_1, &gf_emlrtBCI);
                }

                if (input_sizes_idx_1 < 2) {
                  rtDynamicBoundsError(2, 1, 1, &hf_emlrtBCI);
                }

                loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
                Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
                Bayes_irfs->size[1] = 1;
                emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
                Bayes_irfs_data = Bayes_irfs->data;
                for (i = 0; i < b_input_sizes_idx_1; i++) {
                  Bayes_irfs_data[i] = Bayes_irfs_upper_data[i];
                }

                dynamic_size_checks(Bayes_irfs, vjb, 1, vjb->size[0]);
                loop_ub = b_endogenous_variables->size[0] *
                  b_endogenous_variables->size[1];
                b_endogenous_variables->size[0] = Bayes_irfs->size[0];
                b_endogenous_variables->size[1] = Bayes_irfs->size[1];
                emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
                betag1j_data = b_endogenous_variables->data;
                loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1] - 1;
                for (i = 0; i <= loop_ub; i++) {
                  betag1j_data[i] = Bayes_irfs_data[i];
                }

                loop_ub = b_vjb->size[0] * b_vjb->size[1];
                b_vjb->size[0] = vjb->size[0];
                b_vjb->size[1] = vjb->size[1];
                emxEnsureCapacity_real_T(b_vjb, loop_ub);
                b0_m_data = b_vjb->data;
                loop_ub = vjb->size[0] * vjb->size[1] - 1;
                for (i = 0; i <= loop_ub; i++) {
                  b0_m_data[i] = vjb_data[i];
                }

                f_mtimes(b_endogenous_variables, b_vjb, Bayes_irfs_median);
                Bayes_irfs_median_data = Bayes_irfs_median->data;
                if ((b_prmtr_lag_store->size[0] != Bayes_irfs_median->size[0]) &&
                    ((b_prmtr_lag_store->size[0] != 1) &&
                     (Bayes_irfs_median->size[0] != 1))) {
                  emlrtDimSizeImpxCheckR2021b(b_prmtr_lag_store->size[0],
                    Bayes_irfs_median->size[0], &nb_emlrtECI);
                }

                if (Bayes_irfs_upper->size[0] == Bayes_irfs_median->size[0]) {
                  loop_ub = r5->size[0] * r5->size[1];
                  r5->size[0] = b_prmtr_lag_store->size[0];
                  b_loop_ub = Bayes_irfs_median->size[1];
                  r5->size[1] = Bayes_irfs_median->size[1];
                  emxEnsureCapacity_real_T(r5, loop_ub);
                  b0_m_data = r5->data;
                  for (i = 0; i < b_loop_ub; i++) {
                    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
                      b0_m_data[b_i] = Bayes_irfs_upper_data[b_i +
                        Bayes_irfs_upper->size[0]] - Bayes_irfs_median_data[b_i];
                    }
                  }
                } else {
                  binary_expand_op_14(r5, Bayes_irfs_upper, Bayes_irfs_median);
                  b0_m_data = r5->data;
                }

                loop_ub = Bayes_irfs_upper->size[0];
                rtSubAssignSizeCheck(&Bayes_irfs_upper->size[0], 1, &r5->size[0],
                                     2, &ob_emlrtECI);
                for (i = 0; i < loop_ub; i++) {
                  Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0]] =
                    b0_m_data[i];
                }
              }
            }
          }

          L_sc = ((double)b_b - l) + 1.0;
          if (L_sc > b_b) {
            b_loop_ub = 0;
            b_b = 0;
          } else {
            if (((int)L_sc < 1) || ((int)L_sc > x_hat->size[1])) {
              rtDynamicBoundsError((int)L_sc, 1, x_hat->size[1], &cf_emlrtBCI);
            }

            b_loop_ub = (int)L_sc - 1;
            if ((b_b < 1) || (b_b > x_hat->size[1])) {
              rtDynamicBoundsError(b_b, 1, x_hat->size[1], &df_emlrtBCI);
            }
          }

          c_input_sizes_idx_1 = x_hat->size[0];
          input_sizes[0] = x_hat->size[0];
          loop_ub = b_b - b_loop_ub;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&input_sizes[0], 2, &Bayes_irfs_upper->size[0], 2,
                               &x_emlrtECI);
          input_sizes[0] = x_hat->size[0];
          for (i = 0; i < loop_ub; i++) {
            for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
              x_hat_data[b_i + x_hat->size[0] * (b_loop_ub + i)] =
                Bayes_irfs_upper_data[b_i + input_sizes[0] * i];
            }
          }

          if ((d_i == 1) && (h == 0.0)) {
            if (l < 1.0) {
              b_loop_ub = 0;
            } else {
              if ((int)l > opts->norm_sign.size[0]) {
                rtDynamicBoundsError(2, 1, opts->norm_sign.size[0], &bf_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(opts->norm_sign.size[0], result);
            c_input_sizes_idx_1 = x_hat->size[1] - instrumented_variables->size
              [1];
            if (c_input_sizes_idx_1 < 0) {
              rtNonNegativeError(c_input_sizes_idx_1, &oc_emlrtDCI);
            }

            loop_ub = betag->size[0];
            betag->size[0] = b_loop_ub + c_input_sizes_idx_1;
            emxEnsureCapacity_real_T(betag, loop_ub);
            instrumented_variables_data = betag->data;
            for (i = 0; i < b_loop_ub; i++) {
              instrumented_variables_data[i] = opts->norm_sign.data[i];
            }

            for (i = 0; i < c_input_sizes_idx_1; i++) {
              instrumented_variables_data[i + b_loop_ub] = 0.0;
            }
          } else {
            L_sc = b_GEN_SIG(y, x_hat, betagl, d0, o_prior_only);
            GEN_BETA(y, x_hat, L_sc, b0_m, Bayes_irfs_lower, d_i, h, l,
                     opts->norm_sign.data, opts->norm_sign.size[0], o_sign_lag,
                     o_prior_only, &j, b_dummy_eq_size, betag);
            instrumented_variables_data = betag->data;
          }

          loop_ub = x->size[0] * x->size[1];
          x->size[0] = x_hat->size[0];
          x->size[1] = x_hat->size[1];
          emxEnsureCapacity_real_T(x, loop_ub);
          x_data = x->data;
          loop_ub = x_hat->size[0] * x_hat->size[1];
          for (i = 0; i < loop_ub; i++) {
            x_data[i] = x_hat_data[i];
          }
        } else {
          L_sc = b_GEN_SIG(y, x, betagl, d0, o_prior_only);
          GEN_BETA(y, x, L_sc, b0_m, Bayes_irfs_lower, d_i, h, l,
                   opts->norm_sign.data, opts->norm_sign.size[0], o_sign_lag,
                   o_prior_only, &j, b_dummy_eq_size, betag);
          instrumented_variables_data = betag->data;
        }

        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        loop_ub = b_endogenous_variables->size[0] * b_endogenous_variables->
          size[1];
        b_endogenous_variables->size[0] = x->size[0];
        b_endogenous_variables->size[1] = x->size[1];
        emxEnsureCapacity_real_T(b_endogenous_variables, loop_ub);
        betag1j_data = b_endogenous_variables->data;
        loop_ub = x->size[0] * x->size[1] - 1;
        for (i = 0; i <= loop_ub; i++) {
          betag1j_data[i] = x_data[i];
        }

        loop_ub = b0_m->size[0];
        b0_m->size[0] = betag->size[0];
        emxEnsureCapacity_real_T(b0_m, loop_ub);
        b0_m_data = b0_m->data;
        loop_ub = betag->size[0] - 1;
        for (i = 0; i <= loop_ub; i++) {
          b0_m_data[i] = instrumented_variables_data[i];
        }

        c_mtimes(b_endogenous_variables, b0_m, betag1j);
        b_loop_ub = y->size[0];
        if ((y->size[0] != betag1j->size[0]) && ((y->size[0] != 1) &&
             (betag1j->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], betag1j->size[0], &y_emlrtECI);
        }

        if (y->size[0] == betag1j->size[0]) {
          loop_ub = betag1j->size[0];
          betag1j->size[0] = y->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          for (i = 0; i < b_loop_ub; i++) {
            betag1j_data[i] = y_data[i] - betag1j_data[i];
          }
        } else {
          minus(betag1j, y);
          betag1j_data = betag1j->data;
        }

        sr_first_data = (double)N * h;
        j = sr_first_data + (double)d_i;
        if (d_i > N) {
          rtDynamicBoundsError(d_i, 1, N, &fd_emlrtBCI);
        }

        rtSubAssignSizeCheck(&b_errors_hg, 1, &betag1j->size[0], 1, &ab_emlrtECI);
        for (i = 0; i < b_errors_hg; i++) {
          errors_hg_data[i + errors_hg->size[0] * (d_i - 1)] = betag1j_data[i];
        }

        serial_correlation_pair_fcn(betag1j, out->sc_orders, corr_pair);
        if ((o_iv == 1.0) && (d_i == 1) && (h == 0.0)) {
          corr_pair[0] = rtNaN;
          corr_pair[1] = rtNaN;
          corr_pair[2] = rtNaN;

          /* the first stage fixes the h = 0 fit for the instrumented variable, so its "errors" are not regression errors */
        }

        if (((int)j < 1) || ((int)j > c_loop_ub)) {
          rtDynamicBoundsError((int)j, 1, c_loop_ub, &gd_emlrtBCI);
        }

        corrg_data[(int)j - 1] = corr_pair[0];
        corr2g_data[(int)j - 1] = corr_pair[1];
        corr5g_data[(int)j - 1] = corr_pair[2];
        b_dynamic_size_checks(x, betag, x->size[1], betag->size[0]);
        loop_ub = b0_m->size[0];
        b0_m->size[0] = betag->size[0];
        emxEnsureCapacity_real_T(b0_m, loop_ub);
        b0_m_data = b0_m->data;
        loop_ub = betag->size[0] - 1;
        for (i = 0; i <= loop_ub; i++) {
          b0_m_data[i] = instrumented_variables_data[i];
        }

        c_mtimes(x, b0_m, posterior_moments);
        posterior_moments_data = posterior_moments->data;
        b_loop_ub = y->size[0];
        if ((y->size[0] != posterior_moments->size[0]) && ((y->size[0] != 1) &&
             (posterior_moments->size[0] != 1))) {
          emlrtDimSizeImpxCheckR2021b(y->size[0], posterior_moments->size[0],
            &bb_emlrtECI);
        }

        if (h > 0.0) {
          /*  control columns sit just before the AC/leads/dummies tail, ending at n_xnd */
          if ((n_xnd < 1) || (n_xnd > betag->size[0])) {
            rtDynamicBoundsError(n_xnd, 1, betag->size[0], &hd_emlrtBCI);
          }

          loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
          if ((loop_ub < 1) || (loop_ub > h_loop_ub)) {
            rtDynamicBoundsError(loop_ub, 1, h_loop_ub, &id_emlrtBCI);
          }

          thetag_data[loop_ub - 1] = instrumented_variables_data[n_xnd - 1];

          /*  coefficient on the previous-horizon (h-1) control */
        }

        if (y->size[0] == posterior_moments->size[0]) {
          L_sc = (o_p + h) + (double)b1;
          if (!(L_sc >= 0.0)) {
            rtNonNegativeError(L_sc, &c_emlrtDCI);
          }

          if (L_sc != (int)floor(L_sc)) {
            rtIntegerError(L_sc, &b_emlrtDCI);
          }

          loop_ub = betag1j->size[0];
          betag1j->size[0] = (int)L_sc + y->size[0];
          emxEnsureCapacity_real_T(betag1j, loop_ub);
          betag1j_data = betag1j->data;
          loop_ub = (int)L_sc;
          for (i = 0; i < loop_ub; i++) {
            betag1j_data[i] = 0.0;
          }

          for (i = 0; i < b_loop_ub; i++) {
            betag1j_data[i + (int)L_sc] = y_data[i] - posterior_moments_data[i];
          }
        } else {
          binary_expand_op_12(betag1j, o_p, h, b1, y, posterior_moments);
          betag1j_data = betag1j->data;
        }

        rtSubAssignSizeCheck(&i_loop_ub, 1, &betag1j->size[0], 1, &cb_emlrtECI);
        for (i = 0; i < i_loop_ub; i++) {
          errors_g_data[i + errors_g->size[0] * ((int)j - 1)] = betag1j_data[i];
        }

        if (d_i > e_loop_ub) {
          rtDynamicBoundsError(d_i, 1, e_loop_ub, &jd_emlrtBCI);
        }

        if (has_dummies_data[d_i - 1]) {
          if (d_i > dummy_eq_size[0]) {
            rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &kd_emlrtBCI);
          }

          b_input_sizes_idx_1 = dummy_eq_size[1];
          input_sizes[1] = dummy_eq_size[1];
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            d_dummy_eq_data[i] = b_dummy_eq_data[(d_i + dummy_eq_size[0] * i) -
              1];
          }

          L_sc = (double)betag->size[0] - (double)intnnz(d_dummy_eq_data,
            input_sizes);
          if (L_sc + 1.0 > betag->size[0]) {
            d_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) > betag->size[0]))
            {
              rtDynamicBoundsError((int)(L_sc + 1.0), 1, betag->size[0],
                                   &ye_emlrtBCI);
            }

            d_input_sizes_idx_1 = (int)(L_sc + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &af_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          b_loop_ub = loop_ub - d_input_sizes_idx_1;
          result[1] = b_loop_ub;
          indexShapeCheck(betag->size[0], result);
          if (((int)(h + 1.0) < 1) || ((int)(h + 1.0) > f_loop_ub)) {
            rtDynamicBoundsError((int)(h + 1.0), 1, f_loop_ub, &ld_emlrtBCI);
          }

          if (d_i > dummy_eq_size[0]) {
            rtDynamicBoundsError(d_i, 1, dummy_eq_size[0], &md_emlrtBCI);
          }

          c_input_sizes_idx_1 = 0;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            b = b_dummy_eq_data[(d_i + dummy_eq_size[0] * i) - 1];
            d_dummy_eq_data[i] = b;
            if (b) {
              c_input_sizes_idx_1++;
            }
          }

          loop_ub = 0;
          for (i = 0; i < b_input_sizes_idx_1; i++) {
            if (d_dummy_eq_data[i]) {
              if (i > dummies_lag_store->size[1] - 1) {
                rtDynamicBoundsError(i, 0, dummies_lag_store->size[1] - 1,
                                     &nd_emlrtBCI);
              }

              k_tmp_data[loop_ub] = (signed char)i;
              loop_ub++;
            }
          }

          if (d_i > N) {
            rtDynamicBoundsError(d_i, 1, N, &od_emlrtBCI);
          }

          result[0] = 1;
          result[1] = c_input_sizes_idx_1;
          input_sizes[0] = 1;
          input_sizes[1] = b_loop_ub;
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &db_emlrtECI);
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            dummies_lag_store_data[(((int)(h + 1.0) + dummies_lag_store->size[0]
              * k_tmp_data[i]) + dummies_lag_store->size[0] *
              dummies_lag_store->size[1] * (d_i - 1)) - 1] =
              instrumented_variables_data[d_input_sizes_idx_1 + i];
          }

          if (L_sc < 1.0) {
            loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &we_emlrtBCI);
            }

            if ((int)L_sc > betag->size[0]) {
              rtDynamicBoundsError((int)L_sc, 1, betag->size[0], &xe_emlrtBCI);
            }

            loop_ub = (int)L_sc;
          }

          result[1] = loop_ub;
          indexShapeCheck(betag->size[0], result);
          b_loop_ub = betag->size[0];
          betag->size[0] = loop_ub;
          emxEnsureCapacity_real_T(betag, b_loop_ub);
          instrumented_variables_data = betag->data;
        }

        if ((o_leads == 1.0) && (h > 0.0)) {
          L_sc = (double)k * fmin(o_p, h);
          row = (double)betag->size[0] - L_sc;
          if (row + 1.0 > betag->size[0]) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            if (row + 1.0 != (int)floor(row + 1.0)) {
              rtIntegerError(row + 1.0, &sc_emlrtDCI);
            }

            if (((int)(row + 1.0) < 1) || ((int)(row + 1.0) > betag->size[0])) {
              rtDynamicBoundsError((int)(row + 1.0), 1, betag->size[0],
                                   &ue_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)(row + 1.0) - 1;
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(betag->size[0], 1, betag->size[0],
                                   &ve_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          loop_ub -= c_input_sizes_idx_1;
          result[1] = loop_ub;
          indexShapeCheck(betag->size[0], result);
          if (L_sc < 1.0) {
            b_loop_ub = 0;
          } else {
            if (leads_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, leads_lag_store->size[1], &se_emlrtBCI);
            }

            if (L_sc != (int)floor(L_sc)) {
              rtIntegerError(L_sc, &rc_emlrtDCI);
            }

            if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[1])) {
              rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[1],
                                   &te_emlrtBCI);
            }

            b_loop_ub = (int)L_sc;
          }

          L_sc = sr_first_data * (double)k + (double)d_i;
          if (L_sc != (int)L_sc) {
            rtIntegerError(L_sc, &pc_emlrtDCI);
          }

          if (((int)L_sc < 1) || ((int)L_sc > leads_lag_store->size[0])) {
            rtDynamicBoundsError((int)L_sc, 1, leads_lag_store->size[0],
                                 &pd_emlrtBCI);
          }

          result[0] = 1;
          result[1] = b_loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = loop_ub;
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &eb_emlrtECI);
          for (i = 0; i < b_loop_ub; i++) {
            leads_lag_store_data[((int)L_sc + leads_lag_store->size[0] * i) - 1]
              = instrumented_variables_data[c_input_sizes_idx_1 + i];
          }

          if (row < 1.0) {
            loop_ub = 0;
          } else {
            if (betag->size[0] < 1) {
              rtDynamicBoundsError(1, 1, betag->size[0], &qe_emlrtBCI);
            }

            if (row != (int)floor(row)) {
              rtIntegerError(row, &qc_emlrtDCI);
            }

            if (((int)row < 1) || ((int)row > betag->size[0])) {
              rtDynamicBoundsError((int)row, 1, betag->size[0], &re_emlrtBCI);
            }

            loop_ub = (int)row;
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
            rtDynamicBoundsError(1, 1, i1, &oe_emlrtBCI);
          }

          if (betag->size[0] > i1) {
            rtDynamicBoundsError(betag->size[0], 1, i1, &pe_emlrtBCI);
          }

          loop_ub = betag->size[0];
        }

        if (((int)j < 1) || ((int)j > i2)) {
          rtDynamicBoundsError((int)j, 1, i2, &qd_emlrtBCI);
        }

        result[0] = 1;
        result[1] = loop_ub;
        input_sizes[0] = 1;
        input_sizes[1] = betag->size[0];
        rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &fb_emlrtECI);
        for (i = 0; i < loop_ub; i++) {
          prmtr_lag_store_data[((int)j + prmtr_lag_store->size[0] * i) - 1] =
            instrumented_variables_data[i];
        }

        if (o_iv == 1.0) {
          if (l < 1.0) {
            b_input_sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[0] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[0], &me_emlrtBCI);
            }

            if ((int)l > prmtr1_lag_store->size[0]) {
              rtDynamicBoundsError((int)l, 1, prmtr1_lag_store->size[0],
                                   &ne_emlrtBCI);
            }

            b_input_sizes_idx_1 = (int)l;
          }

          d_input_sizes_idx_1 = intlength(betag1->size[0], betag1->size[1]);
          if (d_input_sizes_idx_1 < 1) {
            d_input_sizes_idx_1 = 0;
          } else {
            if (prmtr1_lag_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr1_lag_store->size[1], &ke_emlrtBCI);
            }

            if (d_input_sizes_idx_1 > prmtr1_lag_store->size[1]) {
              rtDynamicBoundsError(d_input_sizes_idx_1, 1,
                                   prmtr1_lag_store->size[1], &le_emlrtBCI);
            }
          }

          result[0] = b_input_sizes_idx_1;
          result[1] = d_input_sizes_idx_1;
          b_loop_ub = betag1->size[1];
          input_sizes[0] = betag1->size[1];
          c_input_sizes_idx_1 = betag1->size[0];
          input_sizes[1] = betag1->size[0];
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &gb_emlrtECI);
          loop_ub = b_betag1->size[0] * b_betag1->size[1];
          b_betag1->size[0] = betag1->size[1];
          b_betag1->size[1] = betag1->size[0];
          emxEnsureCapacity_real_T(b_betag1, loop_ub);
          b0_m_data = b_betag1->data;
          for (i = 0; i < c_input_sizes_idx_1; i++) {
            for (b_i = 0; b_i < b_loop_ub; b_i++) {
              b0_m_data[b_i + b_betag1->size[0] * i] = betag1_data[i +
                betag1->size[0] * b_i];
            }
          }

          for (i = 0; i < d_input_sizes_idx_1; i++) {
            for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
              prmtr1_lag_store_data[b_i + prmtr1_lag_store->size[0] * i] =
                b0_m_data[b_i + b_input_sizes_idx_1 * i];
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
              rtDynamicBoundsError(1, 1, betag->size[0], &ie_emlrtBCI);
            }

            if (k > betag->size[0]) {
              rtDynamicBoundsError(k, 1, betag->size[0], &je_emlrtBCI);
            }

            b_loop_ub = k;
          }

          u = (unsigned int)((int)j - 1) * (unsigned int)k + 1U;
          u1 = (unsigned int)j * (unsigned int)k;
          if (u > u1) {
            c_input_sizes_idx_1 = 0;
            loop_ub = 0;
          } else {
            loop_ub = irfdiffg->size[0] * irfdiffg->size[1];
            if (((int)u < 1) || ((int)u > loop_ub)) {
              rtDynamicBoundsError((int)u, 1, loop_ub, &ge_emlrtBCI);
            }

            c_input_sizes_idx_1 = (int)u - 1;
            if (((int)u1 < 1) || ((int)u1 > loop_ub)) {
              rtDynamicBoundsError((int)u1, 1, loop_ub, &he_emlrtBCI);
            }

            loop_ub = (int)u1;
          }

          loop_ub -= c_input_sizes_idx_1;
          if (loop_ub != b_loop_ub) {
            rtSizeEq1DError(loop_ub, b_loop_ub, &hb_emlrtECI);
          }

          for (i = 0; i < b_loop_ub; i++) {
            irfdiffg_data[c_input_sizes_idx_1 + i] =
              instrumented_variables_data[i];
          }

          if (h > 0.0) {
            if (l < 1.0) {
              c_input_sizes_idx_1 = 0;
              b_loop_ub = 0;
            } else {
              if (prmtr_level_store->size[1] < 1) {
                rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                     &ce_emlrtBCI);
              }

              if ((int)l > prmtr_level_store->size[1]) {
                rtDynamicBoundsError((int)l, 1, prmtr_level_store->size[1],
                                     &de_emlrtBCI);
              }

              c_input_sizes_idx_1 = (int)l;
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &ee_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &fe_emlrtBCI);
              }

              b_loop_ub = (int)l;
            }

            result[1] = b_loop_ub;
            indexShapeCheck(betag->size[0], result);
            loop_ub = (int)((double)N * (h - 1.0) + (double)d_i);
            if ((loop_ub < 1) || (loop_ub > prmtr_level_store->size[0])) {
              rtDynamicBoundsError(loop_ub, 1, prmtr_level_store->size[0],
                                   &rd_emlrtBCI);
            }

            input_sizes[1] = c_input_sizes_idx_1;
            for (i = 0; i < c_input_sizes_idx_1; i++) {
              d_tmp_data[i] = prmtr_level_store_data[(loop_ub +
                prmtr_level_store->size[0] * i) - 1];
            }

            if ((c_input_sizes_idx_1 != b_loop_ub) && ((c_input_sizes_idx_1 != 1)
                 && (b_loop_ub != 1))) {
              emlrtDimSizeImpxCheckR2021b(c_input_sizes_idx_1, b_loop_ub,
                &ib_emlrtECI);
            }

            if (l < 1.0) {
              loop_ub = 0;
            } else {
              if (betag->size[0] < 1) {
                rtDynamicBoundsError(1, 1, betag->size[0], &ae_emlrtBCI);
              }

              if ((int)l > betag->size[0]) {
                rtDynamicBoundsError((int)l, 1, betag->size[0], &be_emlrtBCI);
              }

              loop_ub = (int)l;
            }

            if (c_input_sizes_idx_1 == b_loop_ub) {
              for (i = 0; i < c_input_sizes_idx_1; i++) {
                f_tmp_data[i] = d_tmp_data[i] + instrumented_variables_data[i];
              }
            } else {
              c_input_sizes_idx_1 = binary_expand_op_11(f_tmp_data, d_tmp_data,
                input_sizes, betag, b_loop_ub);
            }

            if (loop_ub != c_input_sizes_idx_1) {
              rtSizeEq1DError(loop_ub, c_input_sizes_idx_1, &jb_emlrtECI);
            }

            for (i = 0; i < loop_ub; i++) {
              instrumented_variables_data[i] = f_tmp_data[i];
            }
          }

          if (betag->size[0] < 1) {
            loop_ub = 0;
          } else {
            if (prmtr_level_store->size[1] < 1) {
              rtDynamicBoundsError(1, 1, prmtr_level_store->size[1],
                                   &xd_emlrtBCI);
            }

            if (betag->size[0] > prmtr_level_store->size[1]) {
              rtDynamicBoundsError(betag->size[0], 1, prmtr_level_store->size[1],
                                   &yd_emlrtBCI);
            }

            loop_ub = betag->size[0];
          }

          if (((int)j < 1) || ((int)j > prmtr_level_store->size[0])) {
            rtDynamicBoundsError((int)j, 1, prmtr_level_store->size[0],
                                 &sd_emlrtBCI);
          }

          result[0] = 1;
          result[1] = loop_ub;
          input_sizes[0] = 1;
          input_sizes[1] = betag->size[0];
          rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &kb_emlrtECI);
          for (i = 0; i < loop_ub; i++) {
            prmtr_level_store_data[((int)j + prmtr_level_store->size[0] * i) - 1]
              = instrumented_variables_data[i];
          }
        }

        if (l < 1.0) {
          b_loop_ub = 0;
        } else {
          if (betag->size[0] < 1) {
            rtDynamicBoundsError(1, 1, betag->size[0], &vd_emlrtBCI);
          }

          if ((int)l > betag->size[0]) {
            rtDynamicBoundsError((int)l, 1, betag->size[0], &wd_emlrtBCI);
          }

          b_loop_ub = (int)l;
        }

        row = (j - 1.0) * l + 1.0;
        L_sc = j * l;
        if (row > L_sc) {
          c_input_sizes_idx_1 = 0;
          loop_ub = 0;
        } else {
          if (((int)row < 1) || ((int)row > g_loop_ub)) {
            rtDynamicBoundsError((int)row, 1, g_loop_ub, &td_emlrtBCI);
          }

          c_input_sizes_idx_1 = (int)row - 1;
          if (((int)L_sc < 1) || ((int)L_sc > g_loop_ub)) {
            rtDynamicBoundsError((int)L_sc, 1, g_loop_ub, &ud_emlrtBCI);
          }

          loop_ub = (int)L_sc;
        }

        loop_ub -= c_input_sizes_idx_1;
        if (loop_ub != b_loop_ub) {
          rtSizeEq1DError(loop_ub, b_loop_ub, &lb_emlrtECI);
        }

        for (i = 0; i < b_loop_ub; i++) {
          irfg_data[c_input_sizes_idx_1 + i] = instrumented_variables_data[i];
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

        c_input_sizes_idx_1 = loop_ub - b_loop_ub;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          for (b_i = 0; b_i < b_errors_hg; b_i++) {
            errors_hg_data[b_i + (int)d5 * i] = errors_hg_data[b_i +
              errors_hg->size[0] * (b_loop_ub + i)];
          }
        }

        loop_ub = errors_hg->size[0] * errors_hg->size[1];
        errors_hg->size[1] = c_input_sizes_idx_1;
        emxEnsureCapacity_real_T(errors_hg, loop_ub);

        /* leave out the instrumented variable at h = 0 (see above) */
      }

      corrcoef(errors_hg, tmp_data, input_sizes);
      b_abs(tmp_data, input_sizes, b_tmp_data, result);
      b_sum(b_tmp_data, result, c_tmp_data, input_sizes);
      if (((int)(h + 1.0) < 1) || ((int)(h + 1.0) > f_loop_ub)) {
        rtDynamicBoundsError((int)(h + 1.0), 1, f_loop_ub, &dm_emlrtBCI);
      }

      corrhg_data[(int)(h + 1.0) - 1] = (c_sum(c_tmp_data, input_sizes) -
        (double)errors_hg->size[1]) / ((double)(errors_hg->size[1] *
        errors_hg->size[1] - errors_hg->size[1]) + 2.220446049250313E-16);

      /* corrcoef (same column correlations as corr) because MATLAB Coder does not support corr */
    }

    if (g > o_N0) {
      row = g - o_N0;
      if (row != (int)floor(row)) {
        rtIntegerError(row, &me_emlrtDCI);
      }

      if (((int)row < 1) || ((int)row > out->irfmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->irfmm->size[0], &em_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->irfmm->size[1];
      result[1] = out->irfmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = g_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &dc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->irfmm->data[((int)row + out->irfmm->size[0] * i) - 1] = irfg_data[i];
      }

      if (o_smoothing == 1.0) {
        if (((int)row < 1) || ((int)row > out->irfdiffmm->size[0])) {
          rtDynamicBoundsError((int)row, 1, out->irfdiffmm->size[0],
                               &fm_emlrtBCI);
        }

        result[0] = 1;
        input_sizes_idx_1 = out->irfdiffmm->size[1];
        result[1] = out->irfdiffmm->size[1];
        b_loop_ub = irfdiffg->size[1];
        input_sizes[0] = irfdiffg->size[1];
        c_input_sizes_idx_1 = irfdiffg->size[0];
        input_sizes[1] = irfdiffg->size[0];
        rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &ec_emlrtECI);
        loop_ub = b_irfdiffg->size[0] * b_irfdiffg->size[1];
        b_irfdiffg->size[0] = irfdiffg->size[1];
        b_irfdiffg->size[1] = irfdiffg->size[0];
        emxEnsureCapacity_real_T(b_irfdiffg, loop_ub);
        b0_m_data = b_irfdiffg->data;
        for (i = 0; i < c_input_sizes_idx_1; i++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            b0_m_data[b_irfdiffg->size[0] * i] = irfdiffg_data[i];
          }
        }

        for (i = 0; i < input_sizes_idx_1; i++) {
          out->irfdiffmm->data[((int)row + out->irfdiffmm->size[0] * i) - 1] =
            b0_m_data[i];
        }
      }

      if (((int)row < 1) || ((int)row > out->corrmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corrmm->size[0], &gm_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrmm->size[1];
      result[1] = out->corrmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &fc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corrmm->data[((int)row + out->corrmm->size[0] * i) - 1] =
          corrg_data[i];
      }

      if (((int)row < 1) || ((int)row > out->corr5mm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corr5mm->size[0], &hm_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr5mm->size[1];
      result[1] = out->corr5mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &gc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corr5mm->data[((int)row + out->corr5mm->size[0] * i) - 1] =
          corr5g_data[i];
      }

      if (((int)row < 1) || ((int)row > out->corr2mm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corr2mm->size[0], &im_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corr2mm->size[1];
      result[1] = out->corr2mm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = c_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &hc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corr2mm->data[((int)row + out->corr2mm->size[0] * i) - 1] =
          corr2g_data[i];
      }

      if (((int)row < 1) || ((int)row > out->corrhmm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->corrhmm->size[0], &jm_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->corrhmm->size[1];
      result[1] = out->corrhmm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = f_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &ic_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->corrhmm->data[((int)row + out->corrhmm->size[0] * i) - 1] =
          corrhg_data[i];
      }

      if (((int)row < 1) || ((int)row > out->thetamm->size[0])) {
        rtDynamicBoundsError((int)row, 1, out->thetamm->size[0], &km_emlrtBCI);
      }

      result[0] = 1;
      loop_ub = out->thetamm->size[1];
      result[1] = out->thetamm->size[1];
      input_sizes[0] = 1;
      input_sizes[1] = h_loop_ub;
      rtSubAssignSizeCheck(&result[0], 2, &input_sizes[0], 2, &jc_emlrtECI);
      for (i = 0; i < loop_ub; i++) {
        out->thetamm->data[((int)row + out->thetamm->size[0] * i) - 1] =
          thetag_data[i];
      }
    }

    g++;
  }

  emxFree_real_T(&b_a);
  emxFree_real_T(&b_vjb);
  emxFree_real_T(&b_betag1);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&b_expl_temp);
  emxFree_real_T(&c_shock_series);
  emxFree_boolean_T(&b_shock_series);
  emxFree_real_T(&b_irfdiffg);
  emxFree_boolean_T(&r);
  emxFree_real_T(&betagl1j_tmp);
  emxFree_real_T(&a);
  emxFree_int32_T(&r6);
  emxFree_real_T(&r5);
  emxFree_real_T(&r4);
  emxFree_int32_T(&r3);
  emxFree_real_T(&r2);
  emxFree_real_T(&r1);
  emxFree_real_T(&sige2);
  emxFree_real_T(&dummies_all);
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
  emxFree_real_T(&dummies_lag_store);
  emxFree_real_T(&prmtr_lag_store);
  emxFree_real_T(&prmtr_point_store);
  emxFree_real_T(&instrumented_variables);
  emxFree_real_T(&b0s1_v);
  emxFree_real_T(&b0s1_m);
  emxFree_real_T(&x_hat);
  emxFree_real_T(&z11);
  emxFree_real_T(&z);
  emxFree_real_T(&vjb);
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
    rtIntegerError(expl_temp.h_max, &ne_emlrtDCI);
  }

  for (m = 0; m < f_loop_ub; m++) {
    L_sc = d2 * (double)m;
    row = L_sc + d2;
    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      loop_ub = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &vm_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &wm_emlrtBCI);
      }

      loop_ub = (int)row;
    }

    if (b_posterior_moments->size[1] < 1) {
      rtDynamicBoundsError(1, 1, b_posterior_moments->size[1], &lm_emlrtBCI);
    }

    b = ((Bayes_irfs->size[0] != 0) && (Bayes_irfs->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = Bayes_irfs->size[0];
    } else {
      input_sizes_idx_1 = loop_ub - b_loop_ub;
      if (input_sizes_idx_1 == 0) {
        input_sizes_idx_1 = Bayes_irfs->size[0];
        if (Bayes_irfs->size[0] < 0) {
          input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs->size[0] != input_sizes_idx_1) && ((Bayes_irfs->size[0] != 0)
         && (Bayes_irfs->size[1] != 0))) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_input_sizes_idx_1 = loop_ub - b_loop_ub;
    if ((b_input_sizes_idx_1 != input_sizes_idx_1) && (b_input_sizes_idx_1 != 0))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      c_input_sizes_idx_1 = Bayes_irfs->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    loop_ub = posterior_moments->size[0];
    posterior_moments->size[0] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(posterior_moments, loop_ub);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      posterior_moments_data[i] = b0_m_data[b_loop_ub + i];
    }

    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = input_sizes_idx_1;
    b_input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (b_i = 0; b_i < c_input_sizes_idx_1; b_i++) {
      for (i = 0; i < input_sizes_idx_1; i++) {
        b_prmtr_lag_store_data[i + b_prmtr_lag_store->size[0] * b_i] =
          Bayes_irfs_data[i + input_sizes_idx_1 * b_i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          c_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    loop_ub = Bayes_irfs->size[0] * Bayes_irfs->size[1];
    Bayes_irfs->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(Bayes_irfs, loop_ub);
    Bayes_irfs_data = Bayes_irfs->data;
    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      Bayes_irfs_data[i] = b_prmtr_lag_store_data[i];
    }

    if (L_sc + 1.0 > row) {
      b_input_sizes_idx_1 = 0;
      loop_ub = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &tm_emlrtBCI);
      }

      b_input_sizes_idx_1 = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &um_emlrtBCI);
      }

      loop_ub = (int)row;
    }

    if (b_posterior_moments->size[1] < 3) {
      rtDynamicBoundsError(3, 1, b_posterior_moments->size[1], &mm_emlrtBCI);
    }

    b = ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = Bayes_irfs_median->size[0];
    } else {
      input_sizes_idx_1 = loop_ub - b_input_sizes_idx_1;
      if (input_sizes_idx_1 == 0) {
        input_sizes_idx_1 = Bayes_irfs_median->size[0];
        if (Bayes_irfs_median->size[0] < 0) {
          input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_median->size[0] != input_sizes_idx_1) &&
        ((Bayes_irfs_median->size[0] != 0) && (Bayes_irfs_median->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_loop_ub = loop_ub - b_input_sizes_idx_1;
    if ((b_loop_ub != input_sizes_idx_1) && (b_loop_ub != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      c_input_sizes_idx_1 = Bayes_irfs_median->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (b_loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    loop_ub = posterior_moments->size[0];
    posterior_moments->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(posterior_moments, loop_ub);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < b_loop_ub; i++) {
      posterior_moments_data[i] = b0_m_data[(b_input_sizes_idx_1 + i) +
        b_posterior_moments->size[0] * 2];
    }

    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = input_sizes_idx_1;
    b_input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_median_data[b_i + input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          c_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    loop_ub = Bayes_irfs_median->size[0] * Bayes_irfs_median->size[1];
    Bayes_irfs_median->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_median->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(Bayes_irfs_median, loop_ub);
    Bayes_irfs_median_data = Bayes_irfs_median->data;
    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      Bayes_irfs_median_data[i] = b_prmtr_lag_store_data[i];
    }

    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      loop_ub = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &rm_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &sm_emlrtBCI);
      }

      loop_ub = (int)row;
    }

    if (b_posterior_moments->size[1] < 4) {
      rtDynamicBoundsError(4, 1, b_posterior_moments->size[1], &nm_emlrtBCI);
    }

    b = ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = Bayes_irfs_lower->size[0];
    } else {
      input_sizes_idx_1 = loop_ub - b_loop_ub;
      if (input_sizes_idx_1 == 0) {
        input_sizes_idx_1 = Bayes_irfs_lower->size[0];
        if (Bayes_irfs_lower->size[0] < 0) {
          input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_lower->size[0] != input_sizes_idx_1) &&
        ((Bayes_irfs_lower->size[0] != 0) && (Bayes_irfs_lower->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_input_sizes_idx_1 = loop_ub - b_loop_ub;
    if ((b_input_sizes_idx_1 != input_sizes_idx_1) && (b_input_sizes_idx_1 != 0))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      c_input_sizes_idx_1 = Bayes_irfs_lower->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    loop_ub = posterior_moments->size[0];
    posterior_moments->size[0] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(posterior_moments, loop_ub);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      posterior_moments_data[i] = b0_m_data[(b_loop_ub + i) +
        b_posterior_moments->size[0] * 3];
    }

    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = input_sizes_idx_1;
    b_input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_lower_data[b_i + input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          c_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    loop_ub = Bayes_irfs_lower->size[0] * Bayes_irfs_lower->size[1];
    Bayes_irfs_lower->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_lower->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(Bayes_irfs_lower, loop_ub);
    Bayes_irfs_lower_data = Bayes_irfs_lower->data;
    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      Bayes_irfs_lower_data[i] = b_prmtr_lag_store_data[i];
    }

    if (L_sc + 1.0 > row) {
      b_loop_ub = 0;
      loop_ub = 0;
    } else {
      if (((int)(L_sc + 1.0) < 1) || ((int)(L_sc + 1.0) >
           b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)(L_sc + 1.0), 1, b_posterior_moments->size[0],
                             &pm_emlrtBCI);
      }

      b_loop_ub = (int)(L_sc + 1.0) - 1;
      if (((int)row < 1) || ((int)row > b_posterior_moments->size[0])) {
        rtDynamicBoundsError((int)row, 1, b_posterior_moments->size[0],
                             &qm_emlrtBCI);
      }

      loop_ub = (int)row;
    }

    if (b_posterior_moments->size[1] < 5) {
      rtDynamicBoundsError(5, 1, b_posterior_moments->size[1], &om_emlrtBCI);
    }

    b = ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1] != 0));
    if (b) {
      input_sizes_idx_1 = Bayes_irfs_upper->size[0];
    } else {
      input_sizes_idx_1 = loop_ub - b_loop_ub;
      if (input_sizes_idx_1 == 0) {
        input_sizes_idx_1 = Bayes_irfs_upper->size[0];
        if (Bayes_irfs_upper->size[0] < 0) {
          input_sizes_idx_1 = 0;
        }
      }
    }

    if ((Bayes_irfs_upper->size[0] != input_sizes_idx_1) &&
        ((Bayes_irfs_upper->size[0] != 0) && (Bayes_irfs_upper->size[1] != 0)))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    b_input_sizes_idx_1 = loop_ub - b_loop_ub;
    if ((b_input_sizes_idx_1 != input_sizes_idx_1) && (b_input_sizes_idx_1 != 0))
    {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }

    empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (empty_non_axis_sizes || b) {
      c_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
    } else {
      c_input_sizes_idx_1 = 0;
    }

    if (empty_non_axis_sizes || (b_input_sizes_idx_1 != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }

    loop_ub = posterior_moments->size[0];
    posterior_moments->size[0] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(posterior_moments, loop_ub);
    posterior_moments_data = posterior_moments->data;
    for (i = 0; i < b_input_sizes_idx_1; i++) {
      posterior_moments_data[i] = b0_m_data[(b_loop_ub + i) +
        b_posterior_moments->size[0] * 4];
    }

    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    b_prmtr_lag_store->size[0] = input_sizes_idx_1;
    b_input_sizes_idx_1 = c_input_sizes_idx_1 + sizes_idx_1;
    b_prmtr_lag_store->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(b_prmtr_lag_store, loop_ub);
    b_prmtr_lag_store_data = b_prmtr_lag_store->data;
    for (i = 0; i < c_input_sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] * i] =
          Bayes_irfs_upper_data[b_i + input_sizes_idx_1 * i];
      }
    }

    for (i = 0; i < sizes_idx_1; i++) {
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_prmtr_lag_store_data[b_i + b_prmtr_lag_store->size[0] *
          c_input_sizes_idx_1] = posterior_moments_data[b_i];
      }
    }

    loop_ub = Bayes_irfs_upper->size[0] * Bayes_irfs_upper->size[1];
    Bayes_irfs_upper->size[0] = b_prmtr_lag_store->size[0];
    Bayes_irfs_upper->size[1] = b_input_sizes_idx_1;
    emxEnsureCapacity_real_T(Bayes_irfs_upper, loop_ub);
    Bayes_irfs_upper_data = Bayes_irfs_upper->data;
    loop_ub = b_prmtr_lag_store->size[0] * b_prmtr_lag_store->size[1];
    for (i = 0; i < loop_ub; i++) {
      Bayes_irfs_upper_data[i] = b_prmtr_lag_store_data[i];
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
  b_input_sizes_idx_1 = Bayes_irfs->size[1];
  loop_ub = out->Bayes_irfs->size[0] * out->Bayes_irfs->size[1];
  out->Bayes_irfs->size[0] = Bayes_irfs->size[1];
  b_loop_ub = Bayes_irfs->size[0];
  out->Bayes_irfs->size[1] = Bayes_irfs->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      out->Bayes_irfs->data[b_i + out->Bayes_irfs->size[0] * i] =
        Bayes_irfs_data[i + Bayes_irfs->size[0] * b_i];
    }
  }

  emxFree_real_T(&Bayes_irfs);
  b_input_sizes_idx_1 = Bayes_irfs_median->size[1];
  loop_ub = out->Bayes_irfs_median->size[0] * out->Bayes_irfs_median->size[1];
  out->Bayes_irfs_median->size[0] = Bayes_irfs_median->size[1];
  b_loop_ub = Bayes_irfs_median->size[0];
  out->Bayes_irfs_median->size[1] = Bayes_irfs_median->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_median, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      out->Bayes_irfs_median->data[b_i + out->Bayes_irfs_median->size[0] * i] =
        Bayes_irfs_median_data[i + Bayes_irfs_median->size[0] * b_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_median);
  b_input_sizes_idx_1 = Bayes_irfs_lower->size[1];
  loop_ub = out->Bayes_irfs_lower->size[0] * out->Bayes_irfs_lower->size[1];
  out->Bayes_irfs_lower->size[0] = Bayes_irfs_lower->size[1];
  b_loop_ub = Bayes_irfs_lower->size[0];
  out->Bayes_irfs_lower->size[1] = Bayes_irfs_lower->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_lower, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      out->Bayes_irfs_lower->data[b_i + out->Bayes_irfs_lower->size[0] * i] =
        Bayes_irfs_lower_data[i + Bayes_irfs_lower->size[0] * b_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_lower);
  b_input_sizes_idx_1 = Bayes_irfs_upper->size[1];
  loop_ub = out->Bayes_irfs_upper->size[0] * out->Bayes_irfs_upper->size[1];
  out->Bayes_irfs_upper->size[0] = Bayes_irfs_upper->size[1];
  b_loop_ub = Bayes_irfs_upper->size[0];
  out->Bayes_irfs_upper->size[1] = Bayes_irfs_upper->size[0];
  emxEnsureCapacity_real_T(out->Bayes_irfs_upper, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    for (b_i = 0; b_i < b_input_sizes_idx_1; b_i++) {
      out->Bayes_irfs_upper->data[b_i + out->Bayes_irfs_upper->size[0] * i] =
        Bayes_irfs_upper_data[i + Bayes_irfs_upper->size[0] * b_i];
    }
  }

  emxFree_real_T(&Bayes_irfs_upper);

  /*  Serial-correlation diagnostics (1st- and 5th-order correlation of */
  /*  residuals across draws, and cross-equation correlation at each */
  /*  horizon), computed during the loop above -- surfaced here so a wrapper */
  /*  can reproduce the serial-correlation diagnostic plots. */
  /*  MM x N*h_max draws of theta_h, ordered h=1 (all variables), h=2, ... */
}

void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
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

/* End of code generation (BLP_gibbs_linear_core.c) */
