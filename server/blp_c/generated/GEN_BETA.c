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
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "chol.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "indexShapeCheck.h"
#include "inv.h"
#include "mldivide.h"
#include "randn.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <emmintrin.h>
#include <stdio.h>
#include <string.h>

/* Variable Definitions */
static bool warned_fallback;

static bool warned_fallback_not_empty;

/* Function Declarations */
static void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_54(emxArray_real_T *in1,
                                const emxArray_real_T *in2, int in3, int in4,
                                const emxArray_real_T *in5);

static void c_plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static int div_s32(int numerator, int denominator);

static void rtDivisionByZeroErrorN(void);

static void times(emxArray_real_T *in1, const emxArray_real_T *in2);

static void v_rtErrorWithMessageID(const char *aFcnName, int aLineNum);

/* Function Definitions */
static void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2)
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

static void binary_expand_op_54(emxArray_real_T *in1,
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

static void c_plus(emxArray_real_T *in1, const emxArray_real_T *in2)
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
    b_in1_data[i] = in1_data[i * stride_0_0] + in2_data[i * stride_1_0];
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

static void rtDivisionByZeroErrorN(void)
{
  fprintf(
      stderr,
      "Division by zero detected.\nEarly termination due to division by zero.");
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

static void times(emxArray_real_T *in1, const emxArray_real_T *in2)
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

static void v_rtErrorWithMessageID(const char *aFcnName, int aLineNum)
{
  fprintf(stderr, "Assertion failed.");
  fprintf(stderr, "\n");
  fprintf(stderr, "Error in %s (line %d)", aFcnName, aLineNum);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
}

void GEN_BETA(const emxArray_real_T *y, const emxArray_real_T *x, double sig2g,
              const emxArray_real_T *b0_m, const emxArray_real_T *b0_v,
              double i, double h, double k, const double norm_sign_data[],
              int norm_sign_size, double sign_lag, bool prior_only,
              const double sign_restr_data[], const int sign_restr_size[2],
              emxArray_real_T *beta_draw)
{
  static rtBoundsCheckInfo m_emlrtBCI = {
      135,         /* lineNo */
      "norm_sign", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      135,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      158,         /* lineNo */
      "norm_sign", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      158,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      162,         /* lineNo */
      "norm_sign", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      162,         /* lineNo */
      "beta_draw", /* aName */
      "GEN_BETA"   /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      95,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      95,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      1,         /* nDims */
      124,       /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      1,         /* nDims */
      126,       /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      2,         /* nDims */
      95,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      -1,        /* nDims */
      95,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      1,         /* nDims */
      96,        /* lineNo */
      "GEN_BETA" /* fName */
  };
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      16,    /* lineNo */
      "chol" /* fName */
  };
  emxArray_real_T *A;
  emxArray_real_T *R;
  emxArray_real_T *b0_v_diag_inv;
  emxArray_real_T *b1_m;
  emxArray_real_T *b1_v;
  emxArray_real_T *r;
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
  double *xstar_data;
  double *ystar_data;
  int accept;
  int i2;
  int i4;
  int j;
  int loop_ub;
  int n;
  int vectorUB;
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
  accept = (b0_v_diag_inv->size[0] / 2) << 1;
  vectorUB = accept - 2;
  for (j = 0; j <= vectorUB; j += 2) {
    _mm_storeu_pd(
        &b0_v_diag_inv_data[j],
        _mm_div_pd(_mm_set1_pd(1.0), _mm_loadu_pd(&b0_v_diag_inv_data[j])));
  }
  for (j = accept; j < loop_ub; j++) {
    b0_v_diag_inv_data[j] = 1.0 / b0_v_diag_inv_data[j];
  }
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
    int i3;
    int i5;
    d = sig2g;
    b_sqrt(&d);
    vectorUB = y->size[0];
    loop_ub = ystar->size[0];
    ystar->size[0] = y->size[0];
    emxEnsureCapacity_real_T(ystar, loop_ub);
    ystar_data = ystar->data;
    loop_ub = (y->size[0] / 2) << 1;
    accept = loop_ub - 2;
    for (j = 0; j <= accept; j += 2) {
      _mm_storeu_pd(&ystar_data[j],
                    _mm_div_pd(_mm_loadu_pd(&y_data[j]), _mm_set1_pd(d)));
    }
    for (j = loop_ub; j < vectorUB; j++) {
      ystar_data[j] = y_data[j] / d;
    }
    d = sig2g;
    b_sqrt(&d);
    emxInit_real_T(&xstar, 2);
    loop_ub = xstar->size[0] * xstar->size[1];
    xstar->size[0] = x->size[0];
    xstar->size[1] = x->size[1];
    emxEnsureCapacity_real_T(xstar, loop_ub);
    xstar_data = xstar->data;
    loop_ub = x->size[0] * x->size[1];
    accept = (loop_ub / 2) << 1;
    vectorUB = accept - 2;
    for (j = 0; j <= vectorUB; j += 2) {
      _mm_storeu_pd(&xstar_data[j],
                    _mm_div_pd(_mm_loadu_pd(&x_data[j]), _mm_set1_pd(d)));
    }
    for (j = accept; j < loop_ub; j++) {
      xstar_data[j] = x_data[j] / d;
    }
    dynamic_size_checks(xstar, xstar, xstar->size[0], xstar->size[0]);
    b_i = xstar->size[1];
    i1 = xstar->size[0];
    emxInit_real_T(&A, 2);
    loop_ub = A->size[0] * A->size[1];
    A->size[0] = xstar->size[1];
    A->size[1] = xstar->size[1];
    emxEnsureCapacity_real_T(A, loop_ub);
    A_data = A->data;
    for (j = 0; j < b_i; j++) {
      for (i2 = 0; i2 < b_i; i2++) {
        d = 0.0;
        for (i4 = 0; i4 < i1; i4++) {
          d += xstar_data[i4 + xstar->size[0] * i2] *
               xstar_data[i4 + xstar->size[0] * j];
        }
        A_data[i2 + A->size[0] * j] = d;
      }
    }
    accept = A->size[0] * A->size[1];
    if (accept < 1) {
      i3 = 1;
      vectorUB = -1;
    } else {
      if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
        rtIntegerError((double)x->size[1] + 1.0, &b_emlrtDCI);
      }
      i3 = x->size[1] + 1;
      vectorUB = accept - 1;
    }
    iv[1] = div_s32(vectorUB, i3) + 1;
    b_indexShapeCheck(A->size, iv);
    loop_ub = div_s32(vectorUB, i3) + 1;
    if ((loop_ub != b0_v_diag_inv->size[0]) &&
        ((loop_ub != 1) && (b0_v_diag_inv->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(loop_ub, b0_v_diag_inv->size[0], &d_emlrtECI);
    }
    if (accept < 1) {
      i5 = 1;
      accept = 0;
    } else {
      if ((double)x->size[1] + 1.0 != x->size[1] + 1) {
        rtIntegerError((double)x->size[1] + 1.0, &c_emlrtDCI);
      }
      i5 = x->size[1] + 1;
    }
    emxInit_real_T(&r, 2);
    if (div_s32(vectorUB, i3) + 1 == b0_v_diag_inv->size[0]) {
      loop_ub = r->size[0] * r->size[1];
      r->size[0] = 1;
      r->size[1] = div_s32(vectorUB, i3) + 1;
      emxEnsureCapacity_real_T(r, loop_ub);
      beta_draw_data = r->data;
      loop_ub = div_s32(vectorUB, i3);
      for (j = 0; j <= loop_ub; j++) {
        beta_draw_data[j] = A_data[i3 * j] + b0_v_diag_inv_data[j];
      }
    } else {
      binary_expand_op_54(r, A, i3, vectorUB, b0_v_diag_inv);
      beta_draw_data = r->data;
    }
    loop_ub = div_s32(accept - 1, i5) + 1;
    vectorUB = r->size[1];
    if (loop_ub != r->size[1]) {
      rtSizeEq1DError(loop_ub, r->size[1], &e_emlrtECI);
    }
    for (j = 0; j < vectorUB; j++) {
      A_data[i5 * j] = beta_draw_data[j];
    }
    emxFree_real_T(&r);
    /*  posterior precision */
    loop_ub = b0_v_diag_inv->size[0];
    if ((b0_v_diag_inv->size[0] != b0_m->size[0]) &&
        ((b0_v_diag_inv->size[0] != 1) && (b0_m->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], b0_m->size[0],
                                  &f_emlrtECI);
    }
    if (b0_v_diag_inv->size[0] == b0_m->size[0]) {
      vectorUB = (b0_v_diag_inv->size[0] / 2) << 1;
      accept = vectorUB - 2;
      for (j = 0; j <= accept; j += 2) {
        _mm_storeu_pd(&b0_v_diag_inv_data[j],
                      _mm_mul_pd(_mm_loadu_pd(&b0_v_diag_inv_data[j]),
                                 _mm_loadu_pd(&b0_m_data[j])));
      }
      for (j = vectorUB; j < loop_ub; j++) {
        b0_v_diag_inv_data[j] *= b0_m_data[j];
      }
    } else {
      times(b0_v_diag_inv, b0_m);
      b0_v_diag_inv_data = b0_v_diag_inv->data;
    }
    b_dynamic_size_checks(xstar, ystar, xstar->size[0], ystar->size[0]);
    loop_ub = b1_m->size[0];
    b1_m->size[0] = xstar->size[1];
    emxEnsureCapacity_real_T(b1_m, loop_ub);
    b1_m_data = b1_m->data;
    for (j = 0; j < b_i; j++) {
      d = 0.0;
      for (i2 = 0; i2 < i1; i2++) {
        d += xstar_data[i2 + xstar->size[0] * j] * ystar_data[i2];
      }
      b1_m_data[j] = d;
    }
    loop_ub = b0_v_diag_inv->size[0];
    if ((b0_v_diag_inv->size[0] != xstar->size[1]) &&
        ((b0_v_diag_inv->size[0] != 1) && (xstar->size[1] != 1))) {
      emlrtDimSizeImpxCheckR2021b(b0_v_diag_inv->size[0], xstar->size[1],
                                  &f_emlrtECI);
    }
    if (b0_v_diag_inv->size[0] == b1_m->size[0]) {
      accept = (b0_v_diag_inv->size[0] / 2) << 1;
      vectorUB = accept - 2;
      for (j = 0; j <= vectorUB; j += 2) {
        _mm_storeu_pd(&b0_v_diag_inv_data[j],
                      _mm_add_pd(_mm_loadu_pd(&b0_v_diag_inv_data[j]),
                                 _mm_loadu_pd(&b1_m_data[j])));
      }
      for (j = accept; j < loop_ub; j++) {
        b0_v_diag_inv_data[j] += b1_m_data[j];
      }
    } else {
      c_plus(b0_v_diag_inv, b1_m);
      b0_v_diag_inv_data = b0_v_diag_inv->data;
    }
    loop_ub = xstar->size[0] * xstar->size[1];
    xstar->size[0] = A->size[0];
    xstar->size[1] = A->size[1];
    emxEnsureCapacity_real_T(xstar, loop_ub);
    xstar_data = xstar->data;
    loop_ub = A->size[0] * A->size[1];
    for (j = 0; j < loop_ub; j++) {
      xstar_data[j] = A_data[j];
    }
    vectorUB = chol(xstar, &accept);
    xstar_data = xstar->data;
    if ((accept > xstar->size[0]) || (accept > xstar->size[1])) {
      v_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
    }
    if (accept < 1) {
      accept = 0;
    }
    loop_ub = R->size[0] * R->size[1];
    R->size[0] = accept;
    R->size[1] = accept;
    emxEnsureCapacity_real_T(R, loop_ub);
    beta_draw_data = R->data;
    for (j = 0; j < accept; j++) {
      for (i2 = 0; i2 < accept; i2++) {
        beta_draw_data[i2 + R->size[0] * j] =
            xstar_data[i2 + xstar->size[0] * j];
      }
    }
    /*  A = R'*R, R upper triangular. MATLAB Coder: flag form replaces
     * try/catch, which code generation does not support */
    if (vectorUB == 0) {
      loop_ub = A->size[0] * A->size[1];
      A->size[0] = accept;
      A->size[1] = accept;
      emxEnsureCapacity_real_T(A, loop_ub);
      A_data = A->data;
      for (j = 0; j < accept; j++) {
        for (i2 = 0; i2 < accept; i2++) {
          A_data[i2 + A->size[0] * j] = xstar_data[j + xstar->size[0] * i2];
        }
      }
      b_mldivide(A, b0_v_diag_inv);
      b0_v_diag_inv_data = b0_v_diag_inv->data;
      accept = b0_v_diag_inv->size[0];
      loop_ub = b1_m->size[0];
      b1_m->size[0] = b0_v_diag_inv->size[0];
      emxEnsureCapacity_real_T(b1_m, loop_ub);
      b1_m_data = b1_m->data;
      for (j = 0; j < accept; j++) {
        b1_m_data[j] = b0_v_diag_inv_data[j];
      }
      b_mldivide(R, b1_m);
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
      accept = b1_v->size[0];
      i3 = b1_v->size[1];
      loop_ub = b1_m->size[0];
      b1_m->size[0] = b1_v->size[0];
      emxEnsureCapacity_real_T(b1_m, loop_ub);
      b1_m_data = b1_m->data;
      for (j = 0; j < accept; j++) {
        b1_m_data[j] = 0.0;
      }
      for (j = 0; j < i3; j++) {
        d = b0_v_diag_inv_data[j];
        loop_ub = (accept / 2) << 1;
        vectorUB = loop_ub - 2;
        for (i2 = 0; i2 <= vectorUB; i2 += 2) {
          __m128d r1;
          r1 = _mm_loadu_pd(&b1_v_data[i2 + b1_v->size[0] * j]);
          _mm_storeu_pd(&b1_m_data[i2],
                        _mm_add_pd(_mm_loadu_pd(&b1_m_data[i2]),
                                   _mm_mul_pd(r1, _mm_set1_pd(d))));
        }
        for (i2 = loop_ub; i2 < accept; i2++) {
          b1_m_data[i2] += b1_v_data[i2 + b1_v->size[0] * j] * d;
        }
      }
      b_chol(b1_v);
      b1_v_data = b1_v->data;
    }
    emxFree_real_T(&A);
    emxFree_real_T(&xstar);
  }
  emxFree_real_T(&b0_v_diag_inv);
  accept = 0;
  while (accept == 0) {
    if (draw_precision) {
      randn(n, beta_draw);
      b_mldivide(R, beta_draw);
      vectorUB = b1_m->size[0];
      if ((b1_m->size[0] != beta_draw->size[0]) &&
          ((b1_m->size[0] != 1) && (beta_draw->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b1_m->size[0], beta_draw->size[0],
                                    &b_emlrtECI);
      }
      if (b1_m->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = b1_m->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        loop_ub = (b1_m->size[0] / 2) << 1;
        accept = loop_ub - 2;
        for (j = 0; j <= accept; j += 2) {
          _mm_storeu_pd(&beta_draw_data[j],
                        _mm_add_pd(_mm_loadu_pd(&b1_m_data[j]),
                                   _mm_loadu_pd(&beta_draw_data[j])));
        }
        for (j = loop_ub; j < vectorUB; j++) {
          beta_draw_data[j] += b1_m_data[j];
        }
      } else {
        b_plus(beta_draw, b1_m);
        beta_draw_data = beta_draw->data;
      }
    } else {
      randn(n, ystar);
      ystar_data = ystar->data;
      b_dynamic_size_checks(b1_v, ystar, b1_v->size[0], ystar->size[0]);
      vectorUB = b1_v->size[1];
      accept = b1_v->size[0];
      loop_ub = beta_draw->size[0];
      beta_draw->size[0] = b1_v->size[1];
      emxEnsureCapacity_real_T(beta_draw, loop_ub);
      beta_draw_data = beta_draw->data;
      for (j = 0; j < vectorUB; j++) {
        d = 0.0;
        for (i2 = 0; i2 < accept; i2++) {
          d += b1_v_data[i2 + b1_v->size[0] * j] * ystar_data[i2];
        }
        beta_draw_data[j] = d;
      }
      vectorUB = b1_m->size[0];
      if ((b1_m->size[0] != b1_v->size[1]) &&
          ((b1_m->size[0] != 1) && (b1_v->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b1_m->size[0], b1_v->size[1], &c_emlrtECI);
      }
      if (b1_m->size[0] == beta_draw->size[0]) {
        loop_ub = beta_draw->size[0];
        beta_draw->size[0] = b1_m->size[0];
        emxEnsureCapacity_real_T(beta_draw, loop_ub);
        beta_draw_data = beta_draw->data;
        loop_ub = (b1_m->size[0] / 2) << 1;
        accept = loop_ub - 2;
        for (j = 0; j <= accept; j += 2) {
          _mm_storeu_pd(&beta_draw_data[j],
                        _mm_add_pd(_mm_loadu_pd(&b1_m_data[j]),
                                   _mm_loadu_pd(&beta_draw_data[j])));
        }
        for (j = loop_ub; j < vectorUB; j++) {
          beta_draw_data[j] += b1_m_data[j];
        }
      } else {
        b_plus(beta_draw, b1_m);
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
                                 &m_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &n_emlrtBCI);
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
                                 &o_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &p_emlrtBCI);
          }
          if (norm_sign_data[j] * beta_draw_data[j] > 0.0) {
            /* sign restriction that GDP and inflation falls */
            accept = 0;
          }
        }
        if (i == 4.0) {
          if ((int)((unsigned int)j + 1U) > norm_sign_size) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1, norm_sign_size,
                                 &q_emlrtBCI);
          }
          if ((int)((unsigned int)j + 1U) > beta_draw->size[0]) {
            rtDynamicBoundsError((int)((unsigned int)j + 1U), 1,
                                 beta_draw->size[0], &r_emlrtBCI);
          }
          if (norm_sign_data[j] * beta_draw_data[j] < 0.0) {
            /* sign restriction to remove exchange rate puzzle */
            accept = 0;
          }
        }
      }
    }
  }
  emxFree_real_T(&b1_v);
  emxFree_real_T(&ystar);
  emxFree_real_T(&b1_m);
  emxFree_real_T(&R);
}

void GEN_BETA_init(void)
{
  warned_fallback = false;
  warned_fallback_not_empty = true;
}

/* End of code generation (GEN_BETA.c) */
