/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * GEN_SIG.c
 *
 * Code generation for function 'GEN_SIG'
 *
 */

/* Include files */
#include "GEN_SIG.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_mtimes_helper.h"
#include "length.h"
#include "mrdivide_helper.h"
#include "ols_fcn.h"
#include "rg2.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <string.h>

/* Variable Definitions */
static rtEqualityCheckInfo emlrtECI = {
    1,        /* nDims */
    32,       /* lineNo */
    "GEN_SIG" /* fName */
};

/* Function Declarations */
static void binary_expand_op_44(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_44(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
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
      in1_data[i1 + in1->size[0] * i] =
          in2_data[i1 * stride_0_0] -
          in3_data[i1 * in2_idx_0 + in3->size[0] * i];
    }
  }
}

double GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
               const emxArray_real_T *betagl, double d0, bool prior_only)
{
  static rtRunTimeErrorInfo n_emlrtRTEI = {
      16,               /* lineNo */
      "mrdivide_helper" /* fName */
  };
  emxArray_real_T *b_y;
  emxArray_real_T *e_mat;
  double t2_data[11];
  double d1_data[4];
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double var_draw;
  double *b_y_data;
  double *e_mat_data;
  int d1_size[2];
  int t2_size[2];
  int i1;
  int i2;
  int i3;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  if (prior_only) {
    var_draw = 50.0;
    d1_size[0] = 1;
    d1_size[1] = 1;
    d1_data[0] = d0;
  } else {
    __m128d r;
    int i;
    int loop_ub;
    int scalarLB;
    int vectorUB;
    int y_idx_0;
    emxInit_real_T(&b_y, 2);
    dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
    y_idx_0 = betagl->size[1];
    loop_ub = x->size[0];
    i = x->size[1];
    scalarLB = b_y->size[0] * b_y->size[1];
    b_y->size[0] = x->size[0];
    b_y->size[1] = betagl->size[1];
    emxEnsureCapacity_real_T(b_y, scalarLB);
    b_y_data = b_y->data;
    for (i1 = 0; i1 < y_idx_0; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        b_y_data[i2 + b_y->size[0] * i1] = 0.0;
      }
      for (i2 = 0; i2 < i; i2++) {
        var_draw = betagl_data[i2 + betagl->size[0] * i1];
        scalarLB = (loop_ub / 2) << 1;
        vectorUB = scalarLB - 2;
        for (i3 = 0; i3 <= vectorUB; i3 += 2) {
          r = _mm_loadu_pd(&b_y_data[i3 + b_y->size[0] * i1]);
          _mm_storeu_pd(
              &b_y_data[i3 + b_y->size[0] * i1],
              _mm_add_pd(r,
                         _mm_mul_pd(_mm_loadu_pd(&x_data[i3 + x->size[0] * i2]),
                                    _mm_set1_pd(var_draw))));
        }
        for (i3 = scalarLB; i3 < loop_ub; i3++) {
          b_y_data[i3 + b_y->size[0] * i1] +=
              x_data[i3 + x->size[0] * i2] * var_draw;
        }
      }
    }
    y_idx_0 = y->size[0];
    if ((y->size[0] != b_y->size[0]) &&
        ((y->size[0] != 1) && (b_y->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(y->size[0], b_y->size[0], &emlrtECI);
    }
    emxInit_real_T(&e_mat, 2);
    if (y->size[0] == b_y->size[0]) {
      scalarLB = e_mat->size[0] * e_mat->size[1];
      e_mat->size[0] = y->size[0];
      loop_ub = b_y->size[1];
      e_mat->size[1] = b_y->size[1];
      emxEnsureCapacity_real_T(e_mat, scalarLB);
      e_mat_data = e_mat->data;
      for (i2 = 0; i2 < loop_ub; i2++) {
        scalarLB = (y_idx_0 / 2) << 1;
        vectorUB = scalarLB - 2;
        for (i1 = 0; i1 <= vectorUB; i1 += 2) {
          r = _mm_loadu_pd(&b_y_data[i1 + b_y->size[0] * i2]);
          _mm_storeu_pd(&e_mat_data[i1 + e_mat->size[0] * i2],
                        _mm_sub_pd(_mm_loadu_pd(&y_data[i1]), r));
        }
        for (i1 = scalarLB; i1 < y_idx_0; i1++) {
          e_mat_data[i1 + e_mat->size[0] * i2] =
              y_data[i1] - b_y_data[i1 + b_y->size[0] * i2];
        }
      }
    } else {
      binary_expand_op_44(e_mat, y, b_y);
      e_mat_data = e_mat->data;
    }
    emxFree_real_T(&b_y);
    var_draw = (double)intlength(e_mat->size[0], e_mat->size[1]) + 50.0;
    dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
    scalarLB = e_mat->size[1];
    d1_size[0] = e_mat->size[1];
    d1_size[1] = e_mat->size[1];
    for (i2 = 0; i2 < scalarLB; i2++) {
      for (i1 = 0; i1 < scalarLB; i1++) {
        double d;
        d = 0.0;
        vectorUB = e_mat->size[0];
        for (i3 = 0; i3 < vectorUB; i3++) {
          d += e_mat_data[i3 + e_mat->size[0] * i2] *
               e_mat_data[i3 + e_mat->size[0] * i1];
        }
        d1_data[i2 + d1_size[0] * i1] = d0 + d;
      }
    }
    emxFree_real_T(&e_mat);
  }
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  var_draw /= 2.0;
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(var_draw);
  if (d1_size[1] != 1) {
    k_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  mrdiv(var_draw * 2.0, d1_data, d1_size, t2_data, t2_size);
  if (t2_size[1] != 1) {
    k_rtErrorWithMessageID(n_emlrtRTEI.fName, n_emlrtRTEI.lineNo);
  }
  return 1.0 / t2_data[0];
}

double b_GEN_SIG(const emxArray_real_T *y, const emxArray_real_T *x,
                 const emxArray_real_T *betagl, double d0, bool prior_only)
{
  emxArray_real_T *e_mat;
  const double *betagl_data;
  const double *x_data;
  const double *y_data;
  double a;
  double d1;
  double var_draw;
  double *e_mat_data;
  int i1;
  int i2;
  betagl_data = betagl->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Draws residual variance from conditional posterior for linear */
  /*  regression, or from the prior IG(v0/2,d0/2) itself when prior_only is */
  /*  true */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* betagl   Previous draw of regression coefficients */
  /* v0       prior hyperparameter */
  /* d0       prior hyperparameter */
  /* prior_only  (optional, default false) draw from the prior instead of */
  /*             updating v0,d0 with the residuals -- v0,d0 must therefore be */
  /*             a proper (non-degenerate) prior, i.e. not the v0=0,d0=0 flat */
  /*             default used when minnesota_variance==0 */
  /*  */
  /*  OUTPUTS */
  /* var_draw        Draw of residual variance from inverse gamma */
  if (prior_only) {
    a = 50.0;
    d1 = d0;
  } else {
    int i;
    int loop_ub;
    int scalarLB;
    int vectorUB;
    b_dynamic_size_checks(x, betagl, x->size[1], betagl->size[0]);
    loop_ub = x->size[0];
    i = x->size[1];
    emxInit_real_T(&e_mat, 1);
    scalarLB = e_mat->size[0];
    e_mat->size[0] = x->size[0];
    emxEnsureCapacity_real_T(e_mat, scalarLB);
    e_mat_data = e_mat->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      e_mat_data[i1] = 0.0;
    }
    for (i1 = 0; i1 < i; i1++) {
      var_draw = betagl_data[i1];
      scalarLB = (loop_ub / 2) << 1;
      vectorUB = scalarLB - 2;
      for (i2 = 0; i2 <= vectorUB; i2 += 2) {
        _mm_storeu_pd(
            &e_mat_data[i2],
            _mm_add_pd(_mm_loadu_pd(&e_mat_data[i2]),
                       _mm_mul_pd(_mm_loadu_pd(&x_data[i2 + x->size[0] * i1]),
                                  _mm_set1_pd(var_draw))));
      }
      for (i2 = scalarLB; i2 < loop_ub; i2++) {
        e_mat_data[i2] += x_data[i2 + x->size[0] * i1] * var_draw;
      }
    }
    loop_ub = y->size[0];
    if ((y->size[0] != e_mat->size[0]) &&
        ((y->size[0] != 1) && (e_mat->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(y->size[0], e_mat->size[0], &emlrtECI);
    }
    if (y->size[0] == e_mat->size[0]) {
      scalarLB = e_mat->size[0];
      e_mat->size[0] = y->size[0];
      emxEnsureCapacity_real_T(e_mat, scalarLB);
      e_mat_data = e_mat->data;
      scalarLB = (y->size[0] / 2) << 1;
      vectorUB = scalarLB - 2;
      for (i1 = 0; i1 <= vectorUB; i1 += 2) {
        _mm_storeu_pd(&e_mat_data[i1],
                      _mm_sub_pd(_mm_loadu_pd(&y_data[i1]),
                                 _mm_loadu_pd(&e_mat_data[i1])));
      }
      for (i1 = scalarLB; i1 < loop_ub; i1++) {
        e_mat_data[i1] = y_data[i1] - e_mat_data[i1];
      }
    } else {
      b_minus(e_mat, y);
      e_mat_data = e_mat->data;
    }
    a = (double)e_mat->size[0] + 50.0;
    c_dynamic_size_checks(e_mat, e_mat, e_mat->size[0], e_mat->size[0]);
    scalarLB = e_mat->size[0];
    var_draw = 0.0;
    for (i1 = 0; i1 < scalarLB; i1++) {
      var_draw += e_mat_data[i1] * e_mat_data[i1];
    }
    emxFree_real_T(&e_mat);
    d1 = d0 + var_draw;
  }
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Draws from Chisquared (and, more generally, Gamma) distribution */
  /*  */
  /*  INPUTS */
  /*  */
  /* a        degrees of freedom for Chisquared */
  /*  */
  /*  OUTPUTS */
  /* x        Draw from Chisquared */
  a /= 2.0;
  /* MATLAB Coder: define w on every path (only stays NaN if a is NaN) */
  var_draw = rg2(a);
  return 1.0 / (var_draw * 2.0 / d1);
}

/* End of code generation (GEN_SIG.c) */
