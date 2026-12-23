/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * GEN_BETA.c
 *
 * Code generation for function 'GEN_BETA'
 *
 */

/* Include files */
#include "GEN_BETA.h"
#include "any.h"
#include "blp_regimes_estimate.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "chol.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "findHelper.h"
#include "indexShapeCheck.h"
#include "inv.h"
#include "mldivide.h"
#include "mtimes.h"
#include "neweywest_fcn.h"
#include "randn.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include "sub2ind.h"
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static bool warned_fallback;

static bool warned_fallback_not_empty;

static rtDoubleCheckInfo e_emlrtDCI = {
    96,        /* lineNo */
    "GEN_BETA" /* fName */
};

static rtEqualityCheckInfo c_emlrtECI = {
    2,         /* nDims */
    96,        /* lineNo */
    "GEN_BETA" /* fName */
};

static rtDoubleCheckInfo f_emlrtDCI = {
    96,        /* lineNo */
    "GEN_BETA" /* fName */
};

static rtEqualityCheckInfo d_emlrtECI = {
    -1,        /* nDims */
    96,        /* lineNo */
    "GEN_BETA" /* fName */
};

static rtEqualityCheckInfo e_emlrtECI = {
    1,         /* nDims */
    97,        /* lineNo */
    "GEN_BETA" /* fName */
};

static rtEqualityCheckInfo f_emlrtECI = {
    1,         /* nDims */
    125,       /* lineNo */
    "GEN_BETA" /* fName */
};

static rtEqualityCheckInfo g_emlrtECI = {
    1,         /* nDims */
    127,       /* lineNo */
    "GEN_BETA" /* fName */
};

static rtBoundsCheckInfo fb_emlrtBCI = {
    136,         /* lineNo */
    "norm_sign", /* aName */
    "GEN_BETA"   /* fName */
};

static rtBoundsCheckInfo gb_emlrtBCI = {
    136,         /* lineNo */
    "beta_draw", /* aName */
    "GEN_BETA"   /* fName */
};

static rtBoundsCheckInfo hb_emlrtBCI = {
    159,         /* lineNo */
    "norm_sign", /* aName */
    "GEN_BETA"   /* fName */
};

static rtBoundsCheckInfo ib_emlrtBCI = {
    159,         /* lineNo */
    "beta_draw", /* aName */
    "GEN_BETA"   /* fName */
};

static rtBoundsCheckInfo jb_emlrtBCI = {
    163,         /* lineNo */
    "norm_sign", /* aName */
    "GEN_BETA"   /* fName */
};

static rtBoundsCheckInfo kb_emlrtBCI = {
    163,         /* lineNo */
    "beta_draw", /* aName */
    "GEN_BETA"   /* fName */
};

/* Function Declarations */
static void b_times(emxArray_real_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_77(emxArray_real_T *in1,
                                const emxArray_real_T *in2, int in3, int in4,
                                const emxArray_real_T *in5);

static void binary_expand_op_78(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3,
                                const emxArray_real_T *in4);

static void binary_expand_op_80(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3,
                                const emxArray_real_T *in4);

static int div_s32(int numerator, int denominator);

static void e_plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void rtDivisionByZeroErrorN(void);

/* Function Definitions */
static void b_times(emxArray_real_T *in1, const emxArray_real_T *in2)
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
    b_in1_data[i] = in1_data[i * stride_0_0] * in2_data[i * stride_1_0];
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

static void binary_expand_op_77(emxArray_real_T *in1,
                                const emxArray_real_T *in2, int in3, int in4,
                                const emxArray_real_T *in5)
{
  const double *in2_data;
  const double *in5_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in5_data = in5->data;
  in2_data = in2->data;
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[0] = 1;
  if (in5->size[0] == 1) {
    in1->size[1] = div_s32(in4, in3) + 1;
  } else {
    in1->size[1] = in5->size[0];
  }
  emxEnsureCapacity_real_T(in1, stride_0_1);
  in1_data = in1->data;
  stride_0_1 = (div_s32(in4, in3) + 1 != 1);
  stride_1_1 = (in5->size[0] != 1);
  if (in5->size[0] == 1) {
    loop_ub = div_s32(in4, in3) + 1;
  } else {
    loop_ub = in5->size[0];
  }
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[in3 * (i * stride_0_1)] + in5_data[i * stride_1_1];
  }
}

static void binary_expand_op_78(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3,
                                const emxArray_real_T *in4)
{
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in4->size[0] == 1) {
    loop_ub = in3->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in3->size[0] != 1);
  stride_1_0 = (in4->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] =
        in2_data[(int)in3_data[i * stride_0_0] - 1] - in4_data[i * stride_1_0];
  }
}

static void binary_expand_op_80(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3,
                                const emxArray_real_T *in4)
{
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in4->size[0] == 1) {
    loop_ub = in3->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in3->size[0] != 1);
  stride_1_0 = (in4->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] =
        in2_data[(int)in3_data[i * stride_0_0] - 1] + in4_data[i * stride_1_0];
  }
}

static int div_s32(int numerator, int denominator)
{
  int quotient;
  if (denominator == 0) {
    rtDivisionByZeroErrorN();
  } else {
    unsigned int tempAbsQuotient;
    unsigned int u;
    if (numerator < 0) {
      tempAbsQuotient = ~(unsigned int)numerator + 1U;
    } else {
      tempAbsQuotient = (unsigned int)numerator;
    }
    if (denominator < 0) {
      u = ~(unsigned int)denominator + 1U;
    } else {
      u = (unsigned int)denominator;
    }
    tempAbsQuotient /= u;
    if ((numerator < 0) != (denominator < 0)) {
      quotient = -(int)tempAbsQuotient;
    } else {
      quotient = (int)tempAbsQuotient;
    }
  }
  return quotient;
}

static void e_plus(emxArray_real_T *in1, const emxArray_real_T *in2)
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
    b_in2_data[i] = in2_data[i * stride_0_0] + in1_data[i * stride_1_0];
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

static void rtDivisionByZeroErrorN(void)
{
  fprintf(
      stderr,
      "Division by zero detected.\nEarly termination due to division by zero.");
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void GEN_BETA(const emxArray_real_T *y, const emxArray_real_T *x, double sig2g,
              const emxArray_real_T *b0_m, const emxArray_real_T *b0_v,
              double i, double h, double k, double n_x, double sign_lag,
              bool prior_only, const emxArray_real_T *fus,
              const double sign_restr_data[], const int sign_restr_size[2],
              emxArray_real_T *beta_draw)
{
  static rtBoundsCheckInfo ad_emlrtBCI = {
      147,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo bd_emlrtBCI = {
      151,         /* lineNo */
      "norm_sign", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo cd_emlrtBCI = {
      151,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo dd_emlrtBCI = {
      151,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo ed_emlrtBCI = {
      147,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo oc_emlrtBCI = {
      65,        /* lineNo */
      "fus",     /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      66,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      66,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      67,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      67,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      68,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      68,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      69,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      69,        /* lineNo */
      "P0",      /* aName */
      "GEN_BETA" /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      139,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      147,         /* lineNo */
      "norm_sign", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      1,         /* nDims */
      66,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      -1,        /* nDims */
      66,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo eb_emlrtECI = {
      1,         /* nDims */
      67,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo fb_emlrtECI = {
      -1,        /* nDims */
      67,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo gb_emlrtECI = {
      1,         /* nDims */
      68,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo hb_emlrtECI = {
      -1,        /* nDims */
      68,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo ib_emlrtECI = {
      1,         /* nDims */
      69,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo jb_emlrtECI = {
      -1,        /* nDims */
      69,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo kb_emlrtECI = {
      1,         /* nDims */
      93,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo lb_emlrtECI = {
      2,         /* nDims */
      93,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo mb_emlrtECI = {
      1,         /* nDims */
      94,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  emxArray_boolean_T *b_fus;
  emxArray_int32_T *ii;
  emxArray_real_T *A;
  emxArray_real_T *P0;
  emxArray_real_T *b0_v_diag_inv;
  emxArray_real_T *b1_v;
  emxArray_real_T *b_xstar;
  emxArray_real_T *c_xstar;
  emxArray_real_T *f;
  emxArray_real_T *jj;
  emxArray_real_T *r;
  emxArray_real_T *r2;
  emxArray_real_T *r3;
  emxArray_real_T *xstar;
  emxArray_real_T *ystar;
  const double *b0_m_data;
  const double *fus_data;
  const double *x_data;
  const double *y_data;
  double sr;
  double *P0_data;
  double *b0_v_diag_inv_data;
  double *b1_v_data;
  double *beta_draw_data;
  double *f_data;
  double *jj_data;
  double *r1;
  double *ystar_data;
  int iv[2];
  int accept;
  int b_i;
  int b_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int j;
  int loop_ub;
  int n;
  int *ii_data;
  bool draw_precision;
  bool use_fusion;
  bool *b_fus_data;
  fus_data = fus->data;
  b0_m_data = b0_m->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated November 2026 (general sign restrictions via sign_restr) */
  /*  Draws regression coefficients from conditional posterior, or from the */
  /*  prior itself when prior_only is true (see NOTE ON PRIOR_ONLY below) */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* sig2g    Previous draw of residual variance */
  /* v0       prior mean */
  /* d0       prior variance */
  /* prior_only  (optional, default false) simulate from the prior N(b0_m,b0_v)
   */
  /*             instead of the data-conditioned posterior -- see note below */
  /* fus      (optional, default [] = none) n_x-by-1 vector of extra prior */
  /*          precision on the regime DIFFERENCE beta(j)-beta(n_x+j) of each */
  /*          regime-split regressor j (0 = no shrinkage for that j). Adds the
   */
  /*          penalty fus(j)*(beta(j)-beta(n_x+j))^2/2 to the prior on top of */
  /*          the independent N(b0_m,b0_v) prior, so the prior precision is no
   */
  /*          longer diagonal for those coefficients. Used only by the */
  /*          regime-switching core (opts.lambda_regime_diff); the linear code
   */
  /*          never passes it, so its behavior is unchanged. */
  /* sign_restr (optional, default [] = legacy NZ restrictions) scalar sign */
  /*          restriction for THIS equation's response to the shock(s) at */
  /*          horizons h<=sign_lag: +1 = non-negative, -1 = non-positive, */
  /*          0 = unrestricted. Stated for a shock with norm_sign=+1 and */
  /*          flipped automatically for a shock with norm_sign=-1. When empty */
  /*          or omitted, the original hard-coded restrictions apply (variables
   */
  /*          2 and 3 non-positive, variable 4 non-negative, variable 1 */
  /*          unrestricted), so existing callers behave exactly as before. */
  /*  */
  /*  OUTPUTS */
  /* beta_draw     Draw of regression coefficients from multivariate normal */
  /*  */
  /*  NOTE ON THE FALLBACK FOR ILL-CONDITIONED DRAWS */
  /*  A is symmetric positive definite in exact arithmetic (xstar'*xstar is */
  /*  positive semi-definite, and the prior contributes a strictly positive */
  /*  diagonal), but chol() can still throw "Matrix must be positive */
  /*  definite" on a matrix that is only *numerically* borderline -- e.g. */
  /*  when a regime split leaves one regime with very few/collinear */
  /*  observations, xstar'*xstar becomes severely ill-conditioned and */
  /*  rounding error can push its smallest computed eigenvalue just below */
  /*  zero. chol() fails hard on that; MATLAB's inv() (LU-based, no */
  /*  positive-definiteness check) does not. */
  /*  MATLAB Coder: initialise before use */
  n = x->size[1];
  emxInit_real_T(&b0_v_diag_inv, 1);
  diag(b0_v, b0_v_diag_inv);
  b0_v_diag_inv_data = b0_v_diag_inv->data;
  loop_ub = b0_v_diag_inv->size[0];
  for (j = 0; j < loop_ub; j++) {
    b0_v_diag_inv_data[j] = 1.0 / b0_v_diag_inv_data[j];
  }
  emxInit_boolean_T(&b_fus, 1);
  if (fus->size[0] != 0) {
    accept = fus->size[0];
    loop_ub = b_fus->size[0];
    b_fus->size[0] = fus->size[0];
    emxEnsureCapacity_boolean_T(b_fus, loop_ub);
    b_fus_data = b_fus->data;
    for (j = 0; j < accept; j++) {
      b_fus_data[j] = (fus_data[j] != 0.0);
    }
    if (any(b_fus)) {
      use_fusion = true;
    } else {
      use_fusion = false;
    }
  } else {
    use_fusion = false;
  }
  emxInit_real_T(&P0, 2);
  loop_ub = P0->size[0] * P0->size[1];
  P0->size[0] = x->size[1];
  P0->size[1] = x->size[1];
  emxEnsureCapacity_real_T(P0, loop_ub);
  P0_data = P0->data;
  b_loop_ub = x->size[1] * x->size[1];
  for (j = 0; j < b_loop_ub; j++) {
    P0_data[j] = 0.0;
  }
  /*  MATLAB Coder: defined on every path (only used with fusion) */
  emxInit_real_T(&jj, 1);
  emxInit_real_T(&f, 1);
  emxInit_real_T(&ystar, 1);
  emxInit_real_T(&r, 1);
  if (use_fusion) {
    int c_loop_ub;
    /* Full prior precision: the diagonal one plus the regime-difference */
    /* penalty for each j with fus(j)>0 (see the fus input above) */
    b_diag(b0_v_diag_inv, P0);
    P0_data = P0->data;
    accept = fus->size[0];
    loop_ub = b_fus->size[0];
    b_fus->size[0] = fus->size[0];
    emxEnsureCapacity_boolean_T(b_fus, loop_ub);
    b_fus_data = b_fus->data;
    for (j = 0; j < accept; j++) {
      b_fus_data[j] = (fus_data[j] != 0.0);
    }
    emxInit_int32_T(&ii, 1);
    b_findHelper(b_fus, ii);
    ii_data = ii->data;
    c_loop_ub = ii->size[0];
    loop_ub = jj->size[0];
    jj->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(jj, loop_ub);
    jj_data = jj->data;
    for (j = 0; j < c_loop_ub; j++) {
      jj_data[j] = ii_data[j];
    }
    loop_ub = f->size[0];
    f->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(f, loop_ub);
    f_data = f->data;
    for (j = 0; j < c_loop_ub; j++) {
      loop_ub = (int)jj_data[j];
      if (loop_ub > accept) {
        rtDynamicBoundsError(loop_ub, 1, accept, &oc_emlrtBCI);
      }
      f_data[j] = fus_data[loop_ub - 1];
    }
    iv[0] = x->size[1];
    iv[1] = x->size[1];
    sub2ind(iv, jj, jj, ii);
    ii_data = ii->data;
    d_loop_ub = ii->size[0];
    loop_ub = r->size[0];
    r->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(r, loop_ub);
    r1 = r->data;
    for (j = 0; j < d_loop_ub; j++) {
      r1[j] = ii_data[j];
    }
    c_indexShapeCheck(P0->size, r->size[0]);
    accept = P0->size[0] * P0->size[1];
    for (j = 0; j < d_loop_ub; j++) {
      loop_ub = (int)r1[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &pc_emlrtBCI);
      }
    }
    if ((ii->size[0] != c_loop_ub) &&
        ((ii->size[0] != 1) && (c_loop_ub != 1))) {
      emlrtDimSizeImpxCheckR2021b(ii->size[0], c_loop_ub, &cb_emlrtECI);
    }
    sub2ind(iv, jj, jj, ii);
    ii_data = ii->data;
    e_loop_ub = ii->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    for (j = 0; j < e_loop_ub; j++) {
      ystar_data[j] = ii_data[j];
    }
    loop_ub = ii->size[0];
    ii->size[0] = e_loop_ub;
    emxEnsureCapacity_int32_T(ii, loop_ub);
    ii_data = ii->data;
    for (j = 0; j < e_loop_ub; j++) {
      loop_ub = (int)ystar_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &qc_emlrtBCI);
      }
      ii_data[j] = loop_ub;
    }
    emxInit_real_T(&r2, 1);
    if (r->size[0] == f->size[0]) {
      loop_ub = r2->size[0];
      r2->size[0] = d_loop_ub;
      emxEnsureCapacity_real_T(r2, loop_ub);
      beta_draw_data = r2->data;
      for (j = 0; j < d_loop_ub; j++) {
        beta_draw_data[j] = P0_data[(int)r1[j] - 1] + f_data[j];
      }
    } else {
      binary_expand_op_80(r2, P0, r, f);
      beta_draw_data = r2->data;
    }
    loop_ub = r2->size[0];
    if (e_loop_ub != r2->size[0]) {
      rtSizeEq1DError(e_loop_ub, r2->size[0], &db_emlrtECI);
    }
    for (j = 0; j < loop_ub; j++) {
      P0_data[ii_data[j] - 1] = beta_draw_data[j];
    }
    loop_ub = r->size[0];
    r->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(r, loop_ub);
    r1 = r->data;
    for (j = 0; j < c_loop_ub; j++) {
      r1[j] = n_x + jj_data[j];
    }
    sub2ind(iv, r, r, ii);
    ii_data = ii->data;
    e_loop_ub = ii->size[0];
    loop_ub = r2->size[0];
    r2->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(r2, loop_ub);
    beta_draw_data = r2->data;
    for (j = 0; j < e_loop_ub; j++) {
      beta_draw_data[j] = ii_data[j];
    }
    c_indexShapeCheck(P0->size, r2->size[0]);
    accept = P0->size[0] * P0->size[1];
    for (j = 0; j < e_loop_ub; j++) {
      loop_ub = (int)beta_draw_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &rc_emlrtBCI);
      }
    }
    if ((ii->size[0] != c_loop_ub) &&
        ((ii->size[0] != 1) && (c_loop_ub != 1))) {
      emlrtDimSizeImpxCheckR2021b(ii->size[0], c_loop_ub, &eb_emlrtECI);
    }
    sub2ind(iv, r, r, ii);
    ii_data = ii->data;
    d_loop_ub = ii->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    for (j = 0; j < d_loop_ub; j++) {
      ystar_data[j] = ii_data[j];
    }
    loop_ub = ii->size[0];
    ii->size[0] = d_loop_ub;
    emxEnsureCapacity_int32_T(ii, loop_ub);
    ii_data = ii->data;
    for (j = 0; j < d_loop_ub; j++) {
      loop_ub = (int)ystar_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &sc_emlrtBCI);
      }
      ii_data[j] = loop_ub;
    }
    if (r2->size[0] == f->size[0]) {
      loop_ub = ystar->size[0];
      ystar->size[0] = e_loop_ub;
      emxEnsureCapacity_real_T(ystar, loop_ub);
      ystar_data = ystar->data;
      for (j = 0; j < e_loop_ub; j++) {
        ystar_data[j] = P0_data[(int)beta_draw_data[j] - 1] + f_data[j];
      }
    } else {
      binary_expand_op_80(ystar, P0, r2, f);
      ystar_data = ystar->data;
    }
    loop_ub = ystar->size[0];
    if (d_loop_ub != ystar->size[0]) {
      rtSizeEq1DError(d_loop_ub, ystar->size[0], &fb_emlrtECI);
    }
    for (j = 0; j < loop_ub; j++) {
      P0_data[ii_data[j] - 1] = ystar_data[j];
    }
    sub2ind(iv, jj, r, ii);
    ii_data = ii->data;
    e_loop_ub = ii->size[0];
    loop_ub = r2->size[0];
    r2->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(r2, loop_ub);
    beta_draw_data = r2->data;
    for (j = 0; j < e_loop_ub; j++) {
      beta_draw_data[j] = ii_data[j];
    }
    c_indexShapeCheck(P0->size, r2->size[0]);
    accept = P0->size[0] * P0->size[1];
    for (j = 0; j < e_loop_ub; j++) {
      loop_ub = (int)beta_draw_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &tc_emlrtBCI);
      }
    }
    if ((ii->size[0] != c_loop_ub) &&
        ((ii->size[0] != 1) && (c_loop_ub != 1))) {
      emlrtDimSizeImpxCheckR2021b(ii->size[0], c_loop_ub, &gb_emlrtECI);
    }
    sub2ind(iv, jj, r, ii);
    ii_data = ii->data;
    f_loop_ub = ii->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    for (j = 0; j < f_loop_ub; j++) {
      ystar_data[j] = ii_data[j];
    }
    loop_ub = ii->size[0];
    ii->size[0] = f_loop_ub;
    emxEnsureCapacity_int32_T(ii, loop_ub);
    ii_data = ii->data;
    for (j = 0; j < f_loop_ub; j++) {
      loop_ub = (int)ystar_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &uc_emlrtBCI);
      }
      ii_data[j] = loop_ub;
    }
    if (r2->size[0] == f->size[0]) {
      loop_ub = ystar->size[0];
      ystar->size[0] = e_loop_ub;
      emxEnsureCapacity_real_T(ystar, loop_ub);
      ystar_data = ystar->data;
      for (j = 0; j < e_loop_ub; j++) {
        ystar_data[j] = P0_data[(int)beta_draw_data[j] - 1] - f_data[j];
      }
    } else {
      binary_expand_op_78(ystar, P0, r2, f);
      ystar_data = ystar->data;
    }
    loop_ub = ystar->size[0];
    if (f_loop_ub != ystar->size[0]) {
      rtSizeEq1DError(f_loop_ub, ystar->size[0], &hb_emlrtECI);
    }
    for (j = 0; j < loop_ub; j++) {
      P0_data[ii_data[j] - 1] = ystar_data[j];
    }
    sub2ind(iv, r, jj, ii);
    ii_data = ii->data;
    e_loop_ub = ii->size[0];
    loop_ub = r2->size[0];
    r2->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(r2, loop_ub);
    beta_draw_data = r2->data;
    for (j = 0; j < e_loop_ub; j++) {
      beta_draw_data[j] = ii_data[j];
    }
    c_indexShapeCheck(P0->size, r2->size[0]);
    accept = P0->size[0] * P0->size[1];
    for (j = 0; j < e_loop_ub; j++) {
      loop_ub = (int)beta_draw_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &vc_emlrtBCI);
      }
    }
    if ((ii->size[0] != c_loop_ub) &&
        ((ii->size[0] != 1) && (c_loop_ub != 1))) {
      emlrtDimSizeImpxCheckR2021b(ii->size[0], c_loop_ub, &ib_emlrtECI);
    }
    sub2ind(iv, r, jj, ii);
    ii_data = ii->data;
    f_loop_ub = ii->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    for (j = 0; j < f_loop_ub; j++) {
      ystar_data[j] = ii_data[j];
    }
    loop_ub = ii->size[0];
    ii->size[0] = f_loop_ub;
    emxEnsureCapacity_int32_T(ii, loop_ub);
    ii_data = ii->data;
    for (j = 0; j < f_loop_ub; j++) {
      loop_ub = (int)ystar_data[j];
      if ((loop_ub < 1) || (loop_ub > accept)) {
        rtDynamicBoundsError(loop_ub, 1, accept, &wc_emlrtBCI);
      }
      ii_data[j] = loop_ub;
    }
    if (r2->size[0] == f->size[0]) {
      loop_ub = r->size[0];
      r->size[0] = e_loop_ub;
      emxEnsureCapacity_real_T(r, loop_ub);
      r1 = r->data;
      for (j = 0; j < e_loop_ub; j++) {
        r1[j] = P0_data[(int)beta_draw_data[j] - 1] - f_data[j];
      }
    } else {
      binary_expand_op_78(r, P0, r2, f);
      r1 = r->data;
    }
    emxFree_real_T(&r2);
    loop_ub = r->size[0];
    if (f_loop_ub != r->size[0]) {
      rtSizeEq1DError(f_loop_ub, r->size[0], &jb_emlrtECI);
    }
    for (j = 0; j < loop_ub; j++) {
      P0_data[ii_data[j] - 1] = r1[j];
    }
    emxFree_int32_T(&ii);
  }
  emxFree_boolean_T(&b_fus);
  draw_precision = true;
  /*  true -> R is chol(A); false -> c is chol(b1_v) (fallback, see note above).
   * MATLAB Coder: logical instead of 'precision'/'covariance' strings */
  emxInit_real_T(&b1_v, 2);
  loop_ub = b1_v->size[0] * b1_v->size[1];
  b1_v->size[0] = x->size[1];
  b1_v->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b1_v, loop_ub);
  b1_v_data = b1_v->data;
  for (j = 0; j < b_loop_ub; j++) {
    b1_v_data[j] = 0.0;
  }
  /*  MATLAB Coder: defined on every path (only used by the fallback) */
  loop_ub = beta_draw->size[0];
  beta_draw->size[0] = x->size[1];
  emxEnsureCapacity_real_T(beta_draw, loop_ub);
  beta_draw_data = beta_draw->data;
  for (j = 0; j < n; j++) {
    beta_draw_data[j] = 0.0;
  }
  /*  MATLAB Coder: defined before the sampling loop (always overwritten) */
  emxInit_real_T(&xstar, 2);
  if (prior_only) {
    /*  Simulate from the prior: skip the data (y,x,sig2g go unused */
    /*  below) and just use the prior mean/precision directly. b0_v is */
    /*  assumed diagonal (as elsewhere in this file), so its Cholesky */
    /*  factor is just the elementwise sqrt -- no need to form/factor an */
    /*  n-by-n matrix for something this simple. */
    if (use_fusion) {
      b_chol(P0);
    } else {
      c_sqrt(b0_v_diag_inv);
      b_diag(b0_v_diag_inv, P0);
    }
    accept = b0_m->size[0];
    loop_ub = jj->size[0];
    jj->size[0] = b0_m->size[0];
    emxEnsureCapacity_real_T(jj, loop_ub);
    jj_data = jj->data;
    for (j = 0; j < accept; j++) {
      jj_data[j] = b0_m_data[j];
    }
  } else {
    sr = sig2g;
    b_sqrt(&sr);
    accept = y->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = y->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    for (j = 0; j < accept; j++) {
      ystar_data[j] = y_data[j] / sr;
    }
    sr = sig2g;
    b_sqrt(&sr);
    loop_ub = xstar->size[0] * xstar->size[1];
    xstar->size[0] = x->size[0];
    xstar->size[1] = x->size[1];
    emxEnsureCapacity_real_T(xstar, loop_ub);
    ystar_data = xstar->data;
    loop_ub = x->size[0] * x->size[1];
    for (j = 0; j < loop_ub; j++) {
      ystar_data[j] = x_data[j] / sr;
    }
    dynamic_size_checks(xstar, xstar, xstar->size[0], xstar->size[0]);
    emxInit_real_T(&b_xstar, 2);
    loop_ub = b_xstar->size[0] * b_xstar->size[1];
    b_xstar->size[0] = xstar->size[0];
    b_xstar->size[1] = xstar->size[1];
    emxEnsureCapacity_real_T(b_xstar, loop_ub);
    beta_draw_data = b_xstar->data;
    loop_ub = xstar->size[0] * xstar->size[1] - 1;
    for (j = 0; j <= loop_ub; j++) {
      beta_draw_data[j] = ystar_data[j];
    }
    emxInit_real_T(&c_xstar, 2);
    loop_ub = c_xstar->size[0] * c_xstar->size[1];
    c_xstar->size[0] = xstar->size[0];
    c_xstar->size[1] = xstar->size[1];
    emxEnsureCapacity_real_T(c_xstar, loop_ub);
    beta_draw_data = c_xstar->data;
    loop_ub = xstar->size[0] * xstar->size[1] - 1;
    for (j = 0; j <= loop_ub; j++) {
      beta_draw_data[j] = ystar_data[j];
    }
    emxInit_real_T(&A, 2);
    mtimes(b_xstar, c_xstar, A);
    jj_data = A->data;
    emxFree_real_T(&c_xstar);
    emxFree_real_T(&b_xstar);
    if (use_fusion) {
      if ((A->size[0] != P0->size[0]) &&
          ((A->size[0] != 1) && (P0->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(A->size[0], P0->size[0], &kb_emlrtECI);
      }
      if ((A->size[1] != P0->size[1]) &&
          ((A->size[1] != 1) && (P0->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(A->size[1], P0->size[1], &lb_emlrtECI);
      }
      if ((A->size[0] == P0->size[0]) && (A->size[1] == P0->size[1])) {
        loop_ub = A->size[0] * A->size[1];
        for (j = 0; j < loop_ub; j++) {
          jj_data[j] += P0_data[j];
        }
      } else {
        plus(A, P0);
        jj_data = A->data;
      }
      /*  posterior precision */
      b_dynamic_size_checks(P0, b0_m, P0->size[1], b0_m->size[0]);
      loop_ub = f->size[0];
      f->size[0] = b0_m->size[0];
      emxEnsureCapacity_real_T(f, loop_ub);
      f_data = f->data;
      loop_ub = b0_m->size[0] - 1;
      for (j = 0; j <= loop_ub; j++) {
        f_data[j] = b0_m_data[j];
      }
      c_mtimes(P0, f, b0_v_diag_inv);
      b0_v_diag_inv_data = b0_v_diag_inv->data;
      b_dynamic_size_checks(xstar, ystar, xstar->size[0], ystar->size[0]);
      b_mtimes(xstar, ystar, r);
      r1 = r->data;
      loop_ub = b0_v_diag_inv->size[0];
      if ((b0_v_diag_inv->size[0] != r->size[0]) &&
          ((b0_v_diag_inv->size[0] != 1) && (r->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], r->size[0],
                                    &mb_emlrtECI);
      }
      if (b0_v_diag_inv->size[0] == r->size[0]) {
        for (j = 0; j < loop_ub; j++) {
          b0_v_diag_inv_data[j] += r1[j];
        }
      } else {
        b_plus(b0_v_diag_inv, r);
      }
    } else {
      e_loop_ub = A->size[0] * A->size[1];
      if (e_loop_ub < 1) {
        f_loop_ub = 1;
        accept = -1;
      } else {
        if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
          rtIntegerError((double)x->size[1] + 1.0, &e_emlrtDCI);
        }
        f_loop_ub = x->size[1] + 1;
        accept = e_loop_ub - 1;
      }
      iv[1] = div_s32(accept, f_loop_ub) + 1;
      b_indexShapeCheck(A->size, iv);
      loop_ub = div_s32(accept, f_loop_ub) + 1;
      if ((loop_ub != b0_v_diag_inv->size[0]) &&
          ((loop_ub != 1) && (b0_v_diag_inv->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(loop_ub, b0_v_diag_inv->size[0],
                                    &c_emlrtECI);
      }
      if (e_loop_ub < 1) {
        d_loop_ub = 1;
        e_loop_ub = 0;
      } else {
        if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
          rtIntegerError((double)x->size[1] + 1.0, &f_emlrtDCI);
        }
        d_loop_ub = x->size[1] + 1;
      }
      emxInit_real_T(&r3, 2);
      if (div_s32(accept, f_loop_ub) + 1 == b0_v_diag_inv->size[0]) {
        loop_ub = r3->size[0] * r3->size[1];
        r3->size[0] = 1;
        r3->size[1] = div_s32(accept, f_loop_ub) + 1;
        emxEnsureCapacity_real_T(r3, loop_ub);
        beta_draw_data = r3->data;
        loop_ub = div_s32(accept, f_loop_ub);
        for (j = 0; j <= loop_ub; j++) {
          beta_draw_data[j] = jj_data[f_loop_ub * j] + b0_v_diag_inv_data[j];
        }
      } else {
        binary_expand_op_77(r3, A, f_loop_ub, accept, b0_v_diag_inv);
        beta_draw_data = r3->data;
      }
      loop_ub = div_s32(e_loop_ub - 1, d_loop_ub) + 1;
      accept = r3->size[1];
      if (loop_ub != r3->size[1]) {
        rtSizeEq1DError(loop_ub, r3->size[1], &d_emlrtECI);
      }
      for (j = 0; j < accept; j++) {
        jj_data[d_loop_ub * j] = beta_draw_data[j];
      }
      emxFree_real_T(&r3);
      /*  posterior precision */
      loop_ub = b0_v_diag_inv->size[0];
      if ((b0_v_diag_inv->size[0] != b0_m->size[0]) &&
          ((b0_v_diag_inv->size[0] != 1) && (b0_m->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], b0_m->size[0],
                                    &e_emlrtECI);
      }
      if (b0_v_diag_inv->size[0] == b0_m->size[0]) {
        for (j = 0; j < loop_ub; j++) {
          b0_v_diag_inv_data[j] *= b0_m_data[j];
        }
      } else {
        b_times(b0_v_diag_inv, b0_m);
        b0_v_diag_inv_data = b0_v_diag_inv->data;
      }
      b_dynamic_size_checks(xstar, ystar, xstar->size[0], ystar->size[0]);
      b_mtimes(xstar, ystar, r);
      r1 = r->data;
      loop_ub = b0_v_diag_inv->size[0];
      if ((b0_v_diag_inv->size[0] != r->size[0]) &&
          ((b0_v_diag_inv->size[0] != 1) && (r->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], r->size[0],
                                    &e_emlrtECI);
      }
      if (b0_v_diag_inv->size[0] == r->size[0]) {
        for (j = 0; j < loop_ub; j++) {
          b0_v_diag_inv_data[j] += r1[j];
        }
      } else {
        b_plus(b0_v_diag_inv, r);
      }
    }
    loop_ub = xstar->size[0] * xstar->size[1];
    xstar->size[0] = A->size[0];
    xstar->size[1] = A->size[1];
    emxEnsureCapacity_real_T(xstar, loop_ub);
    ystar_data = xstar->data;
    loop_ub = A->size[0] * A->size[1];
    for (j = 0; j < loop_ub; j++) {
      ystar_data[j] = jj_data[j];
    }
    accept = chol(xstar, &e_loop_ub);
    ystar_data = xstar->data;
    if ((e_loop_ub > xstar->size[0]) || (e_loop_ub > xstar->size[1])) {
      eb_rtErrorWithMessageID(bb_emlrtRTEI.fName, bb_emlrtRTEI.lineNo);
    }
    if (e_loop_ub < 1) {
      e_loop_ub = 0;
    }
    loop_ub = P0->size[0] * P0->size[1];
    P0->size[0] = e_loop_ub;
    P0->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(P0, loop_ub);
    P0_data = P0->data;
    for (j = 0; j < e_loop_ub; j++) {
      for (b_i = 0; b_i < e_loop_ub; b_i++) {
        P0_data[b_i + P0->size[0] * j] = ystar_data[b_i + xstar->size[0] * j];
      }
    }
    /*  A = R'*R, R upper triangular. MATLAB Coder: flag form replaces
     * try/catch, which code generation does not support */
    if (accept == 0) {
      loop_ub = A->size[0] * A->size[1];
      A->size[0] = e_loop_ub;
      A->size[1] = e_loop_ub;
      emxEnsureCapacity_real_T(A, loop_ub);
      jj_data = A->data;
      for (j = 0; j < e_loop_ub; j++) {
        for (b_i = 0; b_i < e_loop_ub; b_i++) {
          jj_data[b_i + A->size[0] * j] = ystar_data[j + xstar->size[0] * b_i];
        }
      }
      mldivide(A, b0_v_diag_inv, r);
      mldivide(P0, r, jj);
      jj_data = jj->data;
    } else {
      /*  A was not numerically positive definite (near-degenerate */
      /*  regime split or similar ill-conditioning) -- fall back to */
      /*  the old, more forgiving inv(A)/chol(b1_v) approach instead */
      /*  of erroring out. See "NOTE ON THE FALLBACK" above. */
      if (!warned_fallback_not_empty || !warned_fallback) {
        warned_fallback = true;
      }
      draw_precision = false;
      inv(A, b1_v);
      b1_v_data = b1_v->data;
      b_dynamic_size_checks(b1_v, b0_v_diag_inv, b1_v->size[1],
                            b0_v_diag_inv->size[0]);
      loop_ub = xstar->size[0] * xstar->size[1];
      xstar->size[0] = b1_v->size[0];
      xstar->size[1] = b1_v->size[1];
      emxEnsureCapacity_real_T(xstar, loop_ub);
      ystar_data = xstar->data;
      loop_ub = b1_v->size[0] * b1_v->size[1] - 1;
      for (j = 0; j <= loop_ub; j++) {
        ystar_data[j] = b1_v_data[j];
      }
      c_mtimes(xstar, b0_v_diag_inv, jj);
      jj_data = jj->data;
      b_chol(b1_v);
      b1_v_data = b1_v->data;
    }
    emxFree_real_T(&A);
  }
  emxFree_real_T(&f);
  emxFree_real_T(&b0_v_diag_inv);
  accept = 0;
  while (accept == 0) {
    if (draw_precision) {
      randn(n, r);
      mldivide(P0, r, beta_draw);
      accept = jj->size[0];
      if ((jj->size[0] != beta_draw->size[0]) &&
          ((jj->size[0] != 1) && (beta_draw->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(jj->size[0], beta_draw->size[0],
                                    &f_emlrtECI);
      }
      if (jj->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = jj->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        for (j = 0; j < accept; j++) {
          beta_draw_data[j] += jj_data[j];
        }
      } else {
        e_plus(beta_draw, jj);
        beta_draw_data = beta_draw->data;
      }
    } else {
      randn(n, ystar);
      b_dynamic_size_checks(b1_v, ystar, b1_v->size[0], ystar->size[0]);
      loop_ub = xstar->size[0] * xstar->size[1];
      xstar->size[0] = b1_v->size[0];
      xstar->size[1] = b1_v->size[1];
      emxEnsureCapacity_real_T(xstar, loop_ub);
      ystar_data = xstar->data;
      loop_ub = b1_v->size[0] * b1_v->size[1] - 1;
      for (j = 0; j <= loop_ub; j++) {
        ystar_data[j] = b1_v_data[j];
      }
      b_mtimes(xstar, ystar, beta_draw);
      accept = jj->size[0];
      if ((jj->size[0] != beta_draw->size[0]) &&
          ((jj->size[0] != 1) && (beta_draw->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(jj->size[0], beta_draw->size[0],
                                    &g_emlrtECI);
      }
      if (jj->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = jj->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        for (j = 0; j < accept; j++) {
          beta_draw_data[j] += jj_data[j];
        }
      } else {
        e_plus(beta_draw, jj);
        beta_draw_data = beta_draw->data;
      }
    }
    accept = 1;
    if ((sign_restr_size[0] != 0) && (sign_restr_size[1] != 0)) {
      /*  General sign restrictions (see sign_restr above) */
      sr = sign_restr_data[0];
      /*  MATLAB Coder: scalar copy (sign_restr is a scalar here) */
      if ((sign_restr_data[0] != 0.0) && (h <= sign_lag)) {
        loop_ub = (int)k;
        for (j = 0; j < loop_ub; j++) {
          if (j + 1 > 1) {
            rtDynamicBoundsError(2, 1, 1, &fb_emlrtBCI);
          }
          if (beta_draw->size[0] < 1) {
            rtDynamicBoundsError(1, 1, beta_draw->size[0], &gb_emlrtBCI);
          }
          if (sr * beta_draw_data[0] < 0.0) {
            accept = 0;
          }
          if (n_x > 0.0) {
            if (((int)n_x + 1 < 1) || ((int)n_x + 1 > beta_draw->size[0])) {
              rtDynamicBoundsError((int)n_x + 1, 1, beta_draw->size[0],
                                   &xc_emlrtBCI);
            }
            if (sr * beta_draw_data[(int)n_x] < 0.0) {
              /*  also restrict the second regime's response when regime
               * switching */
              accept = 0;
            }
          }
        }
      }
    } else if ((i > 1.0) && (h <= sign_lag)) {
      /*  legacy hard-coded NZ restrictions (unchanged) */
      loop_ub = (int)k;
      for (j = 0; j < loop_ub; j++) {
        if (n_x > 0.0) {
          /*  for varying fiscal regimes with/without sign-asymmetry */
          if ((i == 2.0) || (i == 3.0)) {
            if (j + 1 > 1) {
              rtDynamicBoundsError(2, 1, 1, &yc_emlrtBCI);
            }
            if (beta_draw->size[0] < 1) {
              rtDynamicBoundsError(1, 1, beta_draw->size[0], &ad_emlrtBCI);
            }
            if (beta_draw_data[0] > 0.0) {
              /* sign restriction that GDP and inflation fall in first sign_lag
               * quarters */
              accept = 0;
            } else {
              if (((int)n_x + 1 < 1) || ((int)n_x + 1 > beta_draw->size[0])) {
                rtDynamicBoundsError((int)n_x + 1, 1, beta_draw->size[0],
                                     &ed_emlrtBCI);
              }
              if (beta_draw_data[(int)n_x] > 0.0) {
                /* sign restriction that GDP and inflation fall in first
                 * sign_lag quarters */
                accept = 0;
              }
            }
          }
          if (i == 4.0) {
            if (j + 1 > 1) {
              rtDynamicBoundsError(2, 1, 1, &bd_emlrtBCI);
            }
            if (beta_draw->size[0] < 1) {
              rtDynamicBoundsError(1, 1, beta_draw->size[0], &cd_emlrtBCI);
            }
            if (beta_draw_data[0] < 0.0) {
              /* sign restrictions on the first sign_lag quarters to remove
               * exchange rate puzzle by construction */
              accept = 0;
            } else {
              if (((int)n_x + 1 < 1) || ((int)n_x + 1 > beta_draw->size[0])) {
                rtDynamicBoundsError((int)n_x + 1, 1, beta_draw->size[0],
                                     &dd_emlrtBCI);
              }
              if (beta_draw_data[(int)n_x] < 0.0) {
                /* sign restrictions on the first sign_lag quarters to remove
                 * exchange rate puzzle by construction */
                accept = 0;
              }
            }
          }
        } else {
          /*  for the linear and sign-asymmetry cases     */
          if ((i == 2.0) || (i == 3.0)) {
            if (j + 1 > 1) {
              rtDynamicBoundsError(2, 1, 1, &hb_emlrtBCI);
            }
            if (beta_draw->size[0] < 1) {
              rtDynamicBoundsError(1, 1, beta_draw->size[0], &ib_emlrtBCI);
            }
            if (beta_draw_data[0] > 0.0) {
              /* sign restriction that GDP and inflation falls */
              accept = 0;
            }
          }
          if (i == 4.0) {
            if (j + 1 > 1) {
              rtDynamicBoundsError(2, 1, 1, &jb_emlrtBCI);
            }
            if (beta_draw->size[0] < 1) {
              rtDynamicBoundsError(1, 1, beta_draw->size[0], &kb_emlrtBCI);
            }
            if (beta_draw_data[0] < 0.0) {
              /* sign restriction to remove exchange rate puzzle */
              accept = 0;
            }
          }
        }
      }
    }
  }
  emxFree_real_T(&r);
  emxFree_real_T(&b1_v);
  emxFree_real_T(&xstar);
  emxFree_real_T(&ystar);
  emxFree_real_T(&jj);
  emxFree_real_T(&P0);
}

void GEN_BETA_init(void)
{
  warned_fallback = false;
  warned_fallback_not_empty = true;
}

void b_GEN_BETA(const emxArray_real_T *y, const emxArray_real_T *x,
                double sig2g, const emxArray_real_T *b0_m,
                const emxArray_real_T *b0_v, double i, double h, double k,
                const double norm_sign_data[], int norm_sign_size,
                double sign_lag, bool prior_only,
                const double sign_restr_data[], const int sign_restr_size[2],
                emxArray_real_T *beta_draw)
{
  emxArray_real_T *A;
  emxArray_real_T *R;
  emxArray_real_T *b0_v_diag_inv;
  emxArray_real_T *b1_m;
  emxArray_real_T *b1_v;
  emxArray_real_T *b_xstar;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *xstar;
  emxArray_real_T *ystar;
  const double *b0_m_data;
  const double *x_data;
  const double *y_data;
  double d;
  double *A_data;
  double *b0_v_diag_inv_data;
  double *b1_m_data;
  double *b1_v_data;
  double *beta_draw_data;
  int accept;
  int b_n;
  int i2;
  int j;
  int loop_ub;
  int n;
  bool draw_precision;
  b0_m_data = b0_m->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated November 2026 (general sign restrictions via sign_restr) */
  /*  Draws regression coefficients from conditional posterior, or from the */
  /*  prior itself when prior_only is true (see NOTE ON PRIOR_ONLY below) */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* sig2g    Previous draw of residual variance */
  /* v0       prior mean */
  /* d0       prior variance */
  /* prior_only  (optional, default false) simulate from the prior N(b0_m,b0_v)
   */
  /*             instead of the data-conditioned posterior -- see note below */
  /* fus      (optional, default [] = none) n_x-by-1 vector of extra prior */
  /*          precision on the regime DIFFERENCE beta(j)-beta(n_x+j) of each */
  /*          regime-split regressor j (0 = no shrinkage for that j). Adds the
   */
  /*          penalty fus(j)*(beta(j)-beta(n_x+j))^2/2 to the prior on top of */
  /*          the independent N(b0_m,b0_v) prior, so the prior precision is no
   */
  /*          longer diagonal for those coefficients. Used only by the */
  /*          regime-switching core (opts.lambda_regime_diff); the linear code
   */
  /*          never passes it, so its behavior is unchanged. */
  /* sign_restr (optional, default [] = legacy NZ restrictions) scalar sign */
  /*          restriction for THIS equation's response to the shock(s) at */
  /*          horizons h<=sign_lag: +1 = non-negative, -1 = non-positive, */
  /*          0 = unrestricted. Stated for a shock with norm_sign=+1 and */
  /*          flipped automatically for a shock with norm_sign=-1. When empty */
  /*          or omitted, the original hard-coded restrictions apply (variables
   */
  /*          2 and 3 non-positive, variable 4 non-negative, variable 1 */
  /*          unrestricted), so existing callers behave exactly as before. */
  /*  */
  /*  OUTPUTS */
  /* beta_draw     Draw of regression coefficients from multivariate normal */
  /*  */
  /*  NOTE ON THE FALLBACK FOR ILL-CONDITIONED DRAWS */
  /*  A is symmetric positive definite in exact arithmetic (xstar'*xstar is */
  /*  positive semi-definite, and the prior contributes a strictly positive */
  /*  diagonal), but chol() can still throw "Matrix must be positive */
  /*  definite" on a matrix that is only *numerically* borderline -- e.g. */
  /*  when a regime split leaves one regime with very few/collinear */
  /*  observations, xstar'*xstar becomes severely ill-conditioned and */
  /*  rounding error can push its smallest computed eigenvalue just below */
  /*  zero. chol() fails hard on that; MATLAB's inv() (LU-based, no */
  /*  positive-definiteness check) does not. */
  /*  MATLAB Coder: initialise before use */
  n = x->size[1];
  emxInit_real_T(&b0_v_diag_inv, 1);
  diag(b0_v, b0_v_diag_inv);
  b0_v_diag_inv_data = b0_v_diag_inv->data;
  loop_ub = b0_v_diag_inv->size[0];
  for (j = 0; j < loop_ub; j++) {
    b0_v_diag_inv_data[j] = 1.0 / b0_v_diag_inv_data[j];
  }
  /*  MATLAB Coder: defined on every path (only used with fusion) */
  draw_precision = true;
  /*  true -> R is chol(A); false -> c is chol(b1_v) (fallback, see note above).
   * MATLAB Coder: logical instead of 'precision'/'covariance' strings */
  emxInit_real_T(&b1_v, 2);
  loop_ub = b1_v->size[0] * b1_v->size[1];
  b1_v->size[0] = x->size[1];
  b1_v->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b1_v, loop_ub);
  b1_v_data = b1_v->data;
  loop_ub = x->size[1] * x->size[1];
  for (j = 0; j < loop_ub; j++) {
    b1_v_data[j] = 0.0;
  }
  /*  MATLAB Coder: defined on every path (only used by the fallback) */
  loop_ub = beta_draw->size[0];
  beta_draw->size[0] = x->size[1];
  emxEnsureCapacity_real_T(beta_draw, loop_ub);
  beta_draw_data = beta_draw->data;
  for (j = 0; j < n; j++) {
    beta_draw_data[j] = 0.0;
  }
  /*  MATLAB Coder: defined before the sampling loop (always overwritten) */
  emxInit_real_T(&R, 2);
  emxInit_real_T(&b1_m, 1);
  emxInit_real_T(&ystar, 1);
  emxInit_real_T(&r, 1);
  emxInit_real_T(&xstar, 2);
  if (prior_only) {
    /*  Simulate from the prior: skip the data (y,x,sig2g go unused */
    /*  below) and just use the prior mean/precision directly. b0_v is */
    /*  assumed diagonal (as elsewhere in this file), so its Cholesky */
    /*  factor is just the elementwise sqrt -- no need to form/factor an */
    /*  n-by-n matrix for something this simple. */
    c_sqrt(b0_v_diag_inv);
    b_diag(b0_v_diag_inv, R);
    accept = b0_m->size[0];
    loop_ub = b1_m->size[0];
    b1_m->size[0] = b0_m->size[0];
    emxEnsureCapacity_real_T(b1_m, loop_ub);
    b1_m_data = b1_m->data;
    for (j = 0; j < accept; j++) {
      b1_m_data[j] = b0_m_data[j];
    }
  } else {
    int iv[2];
    int b_i;
    int i1;
    d = sig2g;
    b_sqrt(&d);
    accept = y->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = y->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    beta_draw_data = ystar->data;
    for (j = 0; j < accept; j++) {
      beta_draw_data[j] = y_data[j] / d;
    }
    d = sig2g;
    b_sqrt(&d);
    emxInit_real_T(&b_xstar, 2);
    loop_ub = b_xstar->size[0] * b_xstar->size[1];
    b_xstar->size[0] = x->size[0];
    b_xstar->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_xstar, loop_ub);
    b1_m_data = b_xstar->data;
    loop_ub = x->size[0] * x->size[1];
    for (j = 0; j < loop_ub; j++) {
      b1_m_data[j] = x_data[j] / d;
    }
    dynamic_size_checks(b_xstar, b_xstar, b_xstar->size[0], b_xstar->size[0]);
    loop_ub = xstar->size[0] * xstar->size[1];
    xstar->size[0] = b_xstar->size[0];
    xstar->size[1] = b_xstar->size[1];
    emxEnsureCapacity_real_T(xstar, loop_ub);
    beta_draw_data = xstar->data;
    loop_ub = b_xstar->size[0] * b_xstar->size[1] - 1;
    for (j = 0; j <= loop_ub; j++) {
      beta_draw_data[j] = b1_m_data[j];
    }
    loop_ub = R->size[0] * R->size[1];
    R->size[0] = b_xstar->size[0];
    R->size[1] = b_xstar->size[1];
    emxEnsureCapacity_real_T(R, loop_ub);
    beta_draw_data = R->data;
    loop_ub = b_xstar->size[0] * b_xstar->size[1] - 1;
    for (j = 0; j <= loop_ub; j++) {
      beta_draw_data[j] = b1_m_data[j];
    }
    emxInit_real_T(&A, 2);
    mtimes(xstar, R, A);
    A_data = A->data;
    b_n = A->size[0] * A->size[1];
    if (b_n < 1) {
      b_i = 1;
      accept = -1;
    } else {
      if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
        rtIntegerError((double)x->size[1] + 1.0, &e_emlrtDCI);
      }
      b_i = x->size[1] + 1;
      accept = b_n - 1;
    }
    iv[1] = div_s32(accept, b_i) + 1;
    b_indexShapeCheck(A->size, iv);
    loop_ub = div_s32(accept, b_i) + 1;
    if ((loop_ub != b0_v_diag_inv->size[0]) &&
        ((loop_ub != 1) && (b0_v_diag_inv->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(loop_ub, b0_v_diag_inv->size[0], &c_emlrtECI);
    }
    if (b_n < 1) {
      i1 = 1;
      b_n = 0;
    } else {
      if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
        rtIntegerError((double)x->size[1] + 1.0, &f_emlrtDCI);
      }
      i1 = x->size[1] + 1;
    }
    emxInit_real_T(&r1, 2);
    if (div_s32(accept, b_i) + 1 == b0_v_diag_inv->size[0]) {
      loop_ub = r1->size[0] * r1->size[1];
      r1->size[0] = 1;
      r1->size[1] = div_s32(accept, b_i) + 1;
      emxEnsureCapacity_real_T(r1, loop_ub);
      beta_draw_data = r1->data;
      loop_ub = div_s32(accept, b_i);
      for (j = 0; j <= loop_ub; j++) {
        beta_draw_data[j] = A_data[b_i * j] + b0_v_diag_inv_data[j];
      }
    } else {
      binary_expand_op_77(r1, A, b_i, accept, b0_v_diag_inv);
      beta_draw_data = r1->data;
    }
    loop_ub = div_s32(b_n - 1, i1) + 1;
    accept = r1->size[1];
    if (loop_ub != r1->size[1]) {
      rtSizeEq1DError(loop_ub, r1->size[1], &d_emlrtECI);
    }
    for (j = 0; j < accept; j++) {
      A_data[i1 * j] = beta_draw_data[j];
    }
    emxFree_real_T(&r1);
    /*  posterior precision */
    loop_ub = b0_v_diag_inv->size[0];
    if ((b0_v_diag_inv->size[0] != b0_m->size[0]) &&
        ((b0_v_diag_inv->size[0] != 1) && (b0_m->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], b0_m->size[0],
                                  &e_emlrtECI);
    }
    if (b0_v_diag_inv->size[0] == b0_m->size[0]) {
      for (j = 0; j < loop_ub; j++) {
        b0_v_diag_inv_data[j] *= b0_m_data[j];
      }
    } else {
      b_times(b0_v_diag_inv, b0_m);
      b0_v_diag_inv_data = b0_v_diag_inv->data;
    }
    b_dynamic_size_checks(b_xstar, ystar, b_xstar->size[0], ystar->size[0]);
    b_mtimes(b_xstar, ystar, r);
    beta_draw_data = r->data;
    loop_ub = b0_v_diag_inv->size[0];
    if ((b0_v_diag_inv->size[0] != r->size[0]) &&
        ((b0_v_diag_inv->size[0] != 1) && (r->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], r->size[0],
                                  &e_emlrtECI);
    }
    if (b0_v_diag_inv->size[0] == r->size[0]) {
      for (j = 0; j < loop_ub; j++) {
        b0_v_diag_inv_data[j] += beta_draw_data[j];
      }
    } else {
      b_plus(b0_v_diag_inv, r);
    }
    loop_ub = b_xstar->size[0] * b_xstar->size[1];
    b_xstar->size[0] = A->size[0];
    b_xstar->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_xstar, loop_ub);
    b1_m_data = b_xstar->data;
    loop_ub = A->size[0] * A->size[1];
    for (j = 0; j < loop_ub; j++) {
      b1_m_data[j] = A_data[j];
    }
    accept = chol(b_xstar, &b_n);
    b1_m_data = b_xstar->data;
    if ((b_n > b_xstar->size[0]) || (b_n > b_xstar->size[1])) {
      eb_rtErrorWithMessageID(bb_emlrtRTEI.fName, bb_emlrtRTEI.lineNo);
    }
    if (b_n < 1) {
      b_n = 0;
    }
    loop_ub = R->size[0] * R->size[1];
    R->size[0] = b_n;
    R->size[1] = b_n;
    emxEnsureCapacity_real_T(R, loop_ub);
    beta_draw_data = R->data;
    for (j = 0; j < b_n; j++) {
      for (i2 = 0; i2 < b_n; i2++) {
        beta_draw_data[i2 + R->size[0] * j] =
            b1_m_data[i2 + b_xstar->size[0] * j];
      }
    }
    /*  A = R'*R, R upper triangular. MATLAB Coder: flag form replaces
     * try/catch, which code generation does not support */
    if (accept == 0) {
      loop_ub = A->size[0] * A->size[1];
      A->size[0] = b_n;
      A->size[1] = b_n;
      emxEnsureCapacity_real_T(A, loop_ub);
      A_data = A->data;
      for (j = 0; j < b_n; j++) {
        for (i2 = 0; i2 < b_n; i2++) {
          A_data[i2 + A->size[0] * j] = b1_m_data[j + b_xstar->size[0] * i2];
        }
      }
      mldivide(A, b0_v_diag_inv, r);
      mldivide(R, r, b1_m);
      b1_m_data = b1_m->data;
    } else {
      /*  A was not numerically positive definite (near-degenerate */
      /*  regime split or similar ill-conditioning) -- fall back to */
      /*  the old, more forgiving inv(A)/chol(b1_v) approach instead */
      /*  of erroring out. See "NOTE ON THE FALLBACK" above. */
      if (!warned_fallback_not_empty || !warned_fallback) {
        warned_fallback = true;
      }
      draw_precision = false;
      inv(A, b1_v);
      b1_v_data = b1_v->data;
      b_dynamic_size_checks(b1_v, b0_v_diag_inv, b1_v->size[1],
                            b0_v_diag_inv->size[0]);
      loop_ub = xstar->size[0] * xstar->size[1];
      xstar->size[0] = b1_v->size[0];
      xstar->size[1] = b1_v->size[1];
      emxEnsureCapacity_real_T(xstar, loop_ub);
      beta_draw_data = xstar->data;
      loop_ub = b1_v->size[0] * b1_v->size[1] - 1;
      for (j = 0; j <= loop_ub; j++) {
        beta_draw_data[j] = b1_v_data[j];
      }
      c_mtimes(xstar, b0_v_diag_inv, b1_m);
      b1_m_data = b1_m->data;
      b_chol(b1_v);
      b1_v_data = b1_v->data;
    }
    emxFree_real_T(&A);
    emxFree_real_T(&b_xstar);
  }
  emxFree_real_T(&b0_v_diag_inv);
  accept = 0;
  while (accept == 0) {
    if (draw_precision) {
      randn(n, r);
      mldivide(R, r, beta_draw);
      accept = b1_m->size[0];
      if ((b1_m->size[0] != beta_draw->size[0]) &&
          ((b1_m->size[0] != 1) && (beta_draw->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b1_m->size[0], beta_draw->size[0],
                                    &f_emlrtECI);
      }
      if (b1_m->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = b1_m->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        for (j = 0; j < accept; j++) {
          beta_draw_data[j] += b1_m_data[j];
        }
      } else {
        e_plus(beta_draw, b1_m);
        beta_draw_data = beta_draw->data;
      }
    } else {
      randn(n, ystar);
      b_dynamic_size_checks(b1_v, ystar, b1_v->size[0], ystar->size[0]);
      loop_ub = xstar->size[0] * xstar->size[1];
      xstar->size[0] = b1_v->size[0];
      xstar->size[1] = b1_v->size[1];
      emxEnsureCapacity_real_T(xstar, loop_ub);
      beta_draw_data = xstar->data;
      loop_ub = b1_v->size[0] * b1_v->size[1] - 1;
      for (j = 0; j <= loop_ub; j++) {
        beta_draw_data[j] = b1_v_data[j];
      }
      b_mtimes(xstar, ystar, beta_draw);
      accept = b1_m->size[0];
      if ((b1_m->size[0] != beta_draw->size[0]) &&
          ((b1_m->size[0] != 1) && (beta_draw->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b1_m->size[0], beta_draw->size[0],
                                    &g_emlrtECI);
      }
      if (b1_m->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = b1_m->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        for (j = 0; j < accept; j++) {
          beta_draw_data[j] += b1_m_data[j];
        }
      } else {
        e_plus(beta_draw, b1_m);
        beta_draw_data = beta_draw->data;
      }
    }
    accept = 1;
    if ((sign_restr_size[0] != 0) && (sign_restr_size[1] != 0)) {
      /*  General sign restrictions (see sign_restr above) */
      /*  MATLAB Coder: scalar copy (sign_restr is a scalar here) */
      if ((sign_restr_data[0] != 0.0) && (h <= sign_lag)) {
        loop_ub = (int)k;
        for (j = 0; j < loop_ub; j++) {
          if ((int)((unsigned int)j + 1U) > norm_sign_size) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1, norm_sign_size,
                                 &fb_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &gb_emlrtBCI);
          }
          if (sign_restr_data[0] * norm_sign_data[j] * beta_draw_data[j] <
              0.0) {
            accept = 0;
          }
        }
      }
    } else if ((i > 1.0) && (h <= sign_lag)) {
      /*  legacy hard-coded NZ restrictions (unchanged) */
      loop_ub = (int)k;
      for (j = 0; j < loop_ub; j++) {
        /*  for the linear and sign-asymmetry cases     */
        if ((i == 2.0) || (i == 3.0)) {
          if ((int)((unsigned int)j + 1U) > norm_sign_size) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1, norm_sign_size,
                                 &hb_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &ib_emlrtBCI);
          }
          if (norm_sign_data[j] * beta_draw_data[j] > 0.0) {
            /* sign restriction that GDP and inflation falls */
            accept = 0;
          }
        }
        if (i == 4.0) {
          if ((int)((unsigned int)j + 1U) > norm_sign_size) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1, norm_sign_size,
                                 &jb_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &kb_emlrtBCI);
          }
          if (norm_sign_data[j] * beta_draw_data[j] < 0.0) {
            /* sign restriction to remove exchange rate puzzle */
            accept = 0;
          }
        }
      }
    }
  }
  emxFree_real_T(&xstar);
  emxFree_real_T(&r);
  emxFree_real_T(&b1_v);
  emxFree_real_T(&ystar);
  emxFree_real_T(&b1_m);
  emxFree_real_T(&R);
}

/* End of code generation (GEN_BETA.c) */
