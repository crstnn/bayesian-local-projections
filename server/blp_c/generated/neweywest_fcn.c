/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * neweywest_fcn.c
 *
 * Code generation for function 'neweywest_fcn'
 *
 */

/* Include files */
#include "neweywest_fcn.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "inv.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <emmintrin.h>
#include <string.h>

/* Function Declarations */
static void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_10(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static void binary_expand_op_11(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static void binary_expand_op_13(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

/* Function Definitions */
static void b_plus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * (i * stride_0_1)] +
          in2_data[i1 * stride_1_0 + in2->size[0] * (i * stride_1_1)];
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

static void binary_expand_op_10(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  const double *in3_data;
  double *in1_data;
  int i;
  int i1;
  int in2_idx_0;
  int loop_ub;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in2_idx_0 = in2->size[0];
  if (in3->size[0] == 1) {
    loop_ub = in2_idx_0;
  } else {
    loop_ub = in3->size[0];
  }
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  if (in3->size[1] != 1) {
    in2_idx_0 = in3->size[1];
  }
  stride_1_0 = in1->size[0] * in1->size[1];
  in1->size[1] = in2_idx_0;
  emxEnsureCapacity_real_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_1_0 = (in3->size[0] != 1);
  stride_1_1 = (in3->size[1] != 1);
  for (i = 0; i < in2_idx_0; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in3_data[i1 * stride_1_0 + in3->size[0] * (i * stride_1_1)];
    }
  }
}

static void binary_expand_op_11(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[1] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[1];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  if (in3->size[0] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in3->size[1] != 1);
  stride_1_1 = (in3->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)] +
          in3_data[i * stride_1_1 + in3->size[0] * (i1 * stride_1_0)];
    }
  }
}

static void binary_expand_op_13(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[1] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[1];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  if (in3->size[0] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in3->size[1] != 1);
  stride_1_1 = (in3->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)] *
          in3_data[i * stride_1_1 + in3->size[0] * (i1 * stride_1_0)];
    }
  }
}

void neweywest_fcn(const emxArray_real_T *x, const emxArray_real_T *b,
                   const emxArray_real_T *u, double h, emxArray_real_T *se_nw)
{
  static rtBoundsCheckInfo g_emlrtBCI = {
      32,             /* lineNo */
      "w",            /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      27,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      1,              /* nDims */
      26,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      2,              /* nDims */
      26,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      1,              /* nDims */
      35,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      2,              /* nDims */
      35,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      1,              /* nDims */
      39,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      2,              /* nDims */
      39,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      1,              /* nDims */
      37,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      2,              /* nDims */
      37,             /* lineNo */
      "neweywest_fcn" /* fName */
  };
  __m128d r;
  __m128d r1;
  emxArray_real_T *G;
  emxArray_real_T *b_ga;
  emxArray_real_T *b_u;
  emxArray_real_T *emat;
  emxArray_real_T *ga;
  emxArray_real_T *hhat;
  emxArray_real_T *w;
  emxArray_real_T *y;
  const double *u_data;
  const double *x_data;
  double a;
  double b_a;
  double d;
  double *G_data;
  double *b_ga_data;
  double *b_u_data;
  double *emat_data;
  double *ga_data;
  double *hhat_data;
  double *w_data;
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i6;
  int input_sizes_idx_0;
  unsigned int k;
  int loop_ub;
  int result;
  u_data = u->data;
  x_data = x->data;
  /*  James Morley */
  /*  Updated 31 July 2026 */
  /*  Calculates Newey West standard errors given OLS output */
  /*  */
  /*  INPUTS */
  /*  */
  /* x        RHS variables */
  /* b        OLS estimates */
  /* u        OLS residuals */
  /* h        truncation horizon */
  /*  */
  /*  OUTPUTS */
  /* se_nw    Newey West standard errors */
  /* MATLAB Coder: array grown in a loop (no effect in MATLAB) */
  emxInit_real_T(&emat, 2);
  emat_data = emat->data;
  emat->size[0] = 0;
  emat->size[1] = 0;
  k = 1U;
  emxInit_real_T(&ga, 2);
  emxInit_real_T(&b_u, 2);
  while (k <= (unsigned int)b->size[0]) {
    signed char sizes_idx_0;
    bool b_b;
    bool empty_non_axis_sizes;
    b_b = ((emat->size[0] != 0) && (emat->size[1] != 0));
    if (b_b) {
      result = emat->size[1];
    } else if (u->size[0] != 0) {
      result = u->size[0];
    } else {
      result = emat->size[1];
    }
    if ((emat->size[1] != result) &&
        ((emat->size[0] != 0) && (emat->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((u->size[0] != result) && (u->size[0] != 0)) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || b_b) {
      input_sizes_idx_0 = emat->size[0];
    } else {
      input_sizes_idx_0 = 0;
    }
    if (empty_non_axis_sizes || (u->size[0] != 0)) {
      sizes_idx_0 = 1;
    } else {
      sizes_idx_0 = 0;
    }
    b_loop_ub = b_u->size[0] * b_u->size[1];
    b_u->size[0] = 1;
    loop_ub = u->size[0];
    b_u->size[1] = u->size[0];
    emxEnsureCapacity_real_T(b_u, b_loop_ub);
    b_u_data = b_u->data;
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_u_data[i3] = u_data[i3];
    }
    loop_ub = input_sizes_idx_0 + sizes_idx_0;
    b_loop_ub = ga->size[0] * ga->size[1];
    ga->size[0] = loop_ub;
    ga->size[1] = result;
    emxEnsureCapacity_real_T(ga, b_loop_ub);
    ga_data = ga->data;
    for (i3 = 0; i3 < result; i3++) {
      for (i4 = 0; i4 < input_sizes_idx_0; i4++) {
        ga_data[i4 + ga->size[0] * i3] = emat_data[i4 + input_sizes_idx_0 * i3];
      }
    }
    for (i3 = 0; i3 < result; i3++) {
      b_loop_ub = sizes_idx_0;
      for (i4 = 0; i4 < b_loop_ub; i4++) {
        ga_data[input_sizes_idx_0 + ga->size[0] * i3] =
            b_u_data[sizes_idx_0 * i3];
      }
    }
    b_loop_ub = emat->size[0] * emat->size[1];
    emat->size[0] = loop_ub;
    emat->size[1] = ga->size[1];
    emxEnsureCapacity_real_T(emat, b_loop_ub);
    emat_data = emat->data;
    b_loop_ub = ga->size[0] * ga->size[1];
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      emat_data[i3] = ga_data[i3];
    }
    k++;
  }
  emxFree_real_T(&b_u);
  loop_ub = emat->size[0];
  i = x->size[1];
  if ((emat->size[0] != x->size[1]) &&
      ((emat->size[0] != 1) && (x->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(emat->size[0], x->size[1], &b_emlrtECI);
  }
  result = emat->size[1];
  i1 = x->size[0];
  if ((x->size[0] != emat->size[1]) &&
      ((emat->size[1] != 1) && (x->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(emat->size[1], x->size[0], &c_emlrtECI);
  }
  emxInit_real_T(&hhat, 2);
  if ((emat->size[0] == x->size[1]) && (x->size[0] == emat->size[1])) {
    b_loop_ub = hhat->size[0] * hhat->size[1];
    hhat->size[0] = emat->size[0];
    hhat->size[1] = emat->size[1];
    emxEnsureCapacity_real_T(hhat, b_loop_ub);
    hhat_data = hhat->data;
    for (i3 = 0; i3 < result; i3++) {
      for (i4 = 0; i4 < loop_ub; i4++) {
        hhat_data[i4 + hhat->size[0] * i3] =
            emat_data[i4 + emat->size[0] * i3] * x_data[i3 + x->size[0] * i4];
      }
    }
  } else {
    binary_expand_op_13(hhat, emat, x);
    hhat_data = hhat->data;
  }
  emxInit_real_T(&G, 2);
  i2 = b->size[0];
  b_loop_ub = G->size[0] * G->size[1];
  G->size[0] = b->size[0];
  G->size[1] = b->size[0];
  emxEnsureCapacity_real_T(G, b_loop_ub);
  G_data = G->data;
  c_loop_ub = b->size[0] * b->size[0];
  for (i3 = 0; i3 < c_loop_ub; i3++) {
    G_data[i3] = 0.0;
  }
  emxInit_real_T(&w, 1);
  d = 2.0 * (h + 1.0) + 1.0;
  if (d != (int)d) {
    rtIntegerError(d, &emlrtDCI);
  }
  b_loop_ub = (int)d;
  loop_ub = w->size[0];
  w->size[0] = (int)d;
  emxEnsureCapacity_real_T(w, loop_ub);
  w_data = w->data;
  if (d != (int)d) {
    rtIntegerError(d, &emlrtDCI);
  }
  for (i3 = 0; i3 < b_loop_ub; i3++) {
    w_data[i3] = 0.0;
  }
  d_loop_ub = hhat->size[0];
  a = 0.0;
  emxInit_real_T(&b_ga, 2);
  emxInit_real_T(&y, 2);
  while (a <= h + 1.0) {
    int i5;
    i5 = (int)(((h + 1.0) + 1.0) + a);
    if ((i5 < 1) || (i5 > (int)d)) {
      rtDynamicBoundsError(i5, 1, (int)d, &g_emlrtBCI);
    }
    w_data[i5 - 1] = (((h + 1.0) + 1.0) - a) / ((h + 1.0) + 1.0);
    if (a + 1.0 > u->size[0]) {
      input_sizes_idx_0 = -1;
      loop_ub = -1;
    } else {
      if (((int)(a + 1.0) < 1) || ((int)(a + 1.0) > hhat->size[1])) {
        rtDynamicBoundsError((int)(a + 1.0), 1, hhat->size[1], &j_emlrtBCI);
      }
      input_sizes_idx_0 = (int)(a + 1.0) - 2;
      if (u->size[0] > hhat->size[1]) {
        rtDynamicBoundsError(u->size[0], 1, hhat->size[1], &k_emlrtBCI);
      }
      loop_ub = u->size[0] - 1;
    }
    b_a = (double)u->size[0] - a;
    if (b_a < 1.0) {
      e_loop_ub = 0;
    } else {
      if (hhat->size[1] < 1) {
        rtDynamicBoundsError(1, 1, hhat->size[1], &h_emlrtBCI);
      }
      e_loop_ub = (int)b_a;
      if (e_loop_ub > hhat->size[1]) {
        rtDynamicBoundsError(e_loop_ub, 1, hhat->size[1], &i_emlrtBCI);
      }
    }
    b_loop_ub = ga->size[0] * ga->size[1];
    ga->size[0] = d_loop_ub;
    result = loop_ub - input_sizes_idx_0;
    ga->size[1] = result;
    emxEnsureCapacity_real_T(ga, b_loop_ub);
    ga_data = ga->data;
    for (i3 = 0; i3 < result; i3++) {
      for (i4 = 0; i4 < d_loop_ub; i4++) {
        ga_data[i4 + ga->size[0] * i3] =
            hhat_data[i4 + hhat->size[0] * ((input_sizes_idx_0 + i3) + 1)];
      }
    }
    loop_ub = emat->size[0] * emat->size[1];
    emat->size[0] = d_loop_ub;
    emat->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(emat, loop_ub);
    emat_data = emat->data;
    for (i3 = 0; i3 < e_loop_ub; i3++) {
      for (i4 = 0; i4 < d_loop_ub; i4++) {
        emat_data[i4 + emat->size[0] * i3] = hhat_data[i4 + hhat->size[0] * i3];
      }
    }
    dynamic_size_checks(ga, emat, result, e_loop_ub);
    loop_ub = emat->size[0] * emat->size[1];
    emat->size[0] = d_loop_ub;
    emat->size[1] = d_loop_ub;
    emxEnsureCapacity_real_T(emat, loop_ub);
    emat_data = emat->data;
    for (i6 = 0; i6 < d_loop_ub; i6++) {
      for (i3 = 0; i3 < d_loop_ub; i3++) {
        emat_data[i3 + emat->size[0] * i6] = 0.0;
      }
      for (i3 = 0; i3 < result; i3++) {
        b_a = hhat_data[i6 + hhat->size[0] * i3];
        loop_ub = (d_loop_ub / 2) << 1;
        b_loop_ub = loop_ub - 2;
        for (i4 = 0; i4 <= b_loop_ub; i4 += 2) {
          r = _mm_loadu_pd(
              &hhat_data[i4 + hhat->size[0] * ((input_sizes_idx_0 + i3) + 1)]);
          r1 = _mm_loadu_pd(&emat_data[i4 + emat->size[0] * i6]);
          _mm_storeu_pd(&emat_data[i4 + emat->size[0] * i6],
                        _mm_add_pd(r1, _mm_mul_pd(r, _mm_set1_pd(b_a))));
        }
        for (i4 = loop_ub; i4 < d_loop_ub; i4++) {
          emat_data[i4 + emat->size[0] * i6] +=
              hhat_data[i4 + hhat->size[0] * ((input_sizes_idx_0 + i3) + 1)] *
              b_a;
        }
      }
    }
    if (a == 0.0) {
      if ((i2 != emat->size[0]) && ((i2 != 1) && (emat->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i2, emat->size[0], &d_emlrtECI);
      }
      if ((i2 != emat->size[1]) && ((i2 != 1) && (emat->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i2, emat->size[1], &e_emlrtECI);
      }
      if ((b->size[0] == emat->size[0]) && (b->size[0] == emat->size[1])) {
        loop_ub = b_ga->size[0] * b_ga->size[1];
        b_ga->size[0] = i2;
        b_ga->size[1] = i2;
        emxEnsureCapacity_real_T(b_ga, loop_ub);
        b_ga_data = b_ga->data;
        for (i3 = 0; i3 < c_loop_ub; i3++) {
          b_ga_data[i3] = emat_data[i3];
        }
      } else {
        binary_expand_op_10(b_ga, b, emat);
        b_ga_data = b_ga->data;
      }
    } else {
      if ((i2 != emat->size[0]) && ((i2 != 1) && (emat->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i2, emat->size[0], &h_emlrtECI);
      }
      if ((i2 != emat->size[1]) && ((i2 != 1) && (emat->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i2, emat->size[1], &i_emlrtECI);
      }
      if ((b->size[0] == emat->size[0]) && (b->size[0] == emat->size[1])) {
        loop_ub = y->size[0] * y->size[1];
        y->size[0] = i2;
        y->size[1] = i2;
        emxEnsureCapacity_real_T(y, loop_ub);
        b_u_data = y->data;
        for (i3 = 0; i3 < c_loop_ub; i3++) {
          b_u_data[i3] = emat_data[i3];
        }
      } else {
        binary_expand_op_10(y, b, emat);
        b_u_data = y->data;
      }
      b_loop_ub = y->size[0];
      if ((y->size[0] != emat->size[1]) &&
          ((y->size[0] != 1) && (emat->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(y->size[0], emat->size[1], &h_emlrtECI);
      }
      result = y->size[1];
      if ((emat->size[0] != y->size[1]) &&
          ((y->size[1] != 1) && (emat->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(y->size[1], emat->size[0], &i_emlrtECI);
      }
      if ((y->size[0] == emat->size[1]) && (emat->size[0] == y->size[1])) {
        loop_ub = b_ga->size[0] * b_ga->size[1];
        b_ga->size[0] = y->size[0];
        b_ga->size[1] = y->size[1];
        emxEnsureCapacity_real_T(b_ga, loop_ub);
        b_ga_data = b_ga->data;
        for (i3 = 0; i3 < result; i3++) {
          for (i4 = 0; i4 < b_loop_ub; i4++) {
            b_ga_data[i4 + b_ga->size[0] * i3] =
                b_u_data[i4 + y->size[0] * i3] +
                emat_data[i3 + emat->size[0] * i4];
          }
        }
      } else {
        binary_expand_op_11(b_ga, y, emat);
        b_ga_data = b_ga->data;
      }
    }
    b_a = w_data[i5 - 1];
    loop_ub = b_ga->size[0] * b_ga->size[1];
    b_loop_ub = (loop_ub / 2) << 1;
    result = b_loop_ub - 2;
    for (i3 = 0; i3 <= result; i3 += 2) {
      _mm_storeu_pd(&b_ga_data[i3],
                    _mm_mul_pd(_mm_set1_pd(b_a), _mm_loadu_pd(&b_ga_data[i3])));
    }
    for (i3 = b_loop_ub; i3 < loop_ub; i3++) {
      b_ga_data[i3] *= b_a;
    }
    if ((G->size[0] != b_ga->size[0]) &&
        ((G->size[0] != 1) && (b_ga->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(G->size[0], b_ga->size[0], &f_emlrtECI);
    }
    if ((G->size[1] != b_ga->size[1]) &&
        ((G->size[1] != 1) && (b_ga->size[1] != 1))) {
      emlrtDimSizeImpxCheckR2021b(G->size[1], b_ga->size[1], &g_emlrtECI);
    }
    if ((G->size[0] == b_ga->size[0]) && (G->size[1] == b_ga->size[1])) {
      loop_ub = G->size[0] * G->size[1];
      b_loop_ub = (loop_ub / 2) << 1;
      result = b_loop_ub - 2;
      for (i3 = 0; i3 <= result; i3 += 2) {
        _mm_storeu_pd(&G_data[i3], _mm_add_pd(_mm_loadu_pd(&G_data[i3]),
                                              _mm_loadu_pd(&b_ga_data[i3])));
      }
      for (i3 = b_loop_ub; i3 < loop_ub; i3++) {
        G_data[i3] += b_ga_data[i3];
      }
    } else {
      b_plus(G, b_ga);
      G_data = G->data;
    }
    a++;
  }
  emxFree_real_T(&w);
  emxFree_real_T(&hhat);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  b_loop_ub = y->size[0] * y->size[1];
  y->size[0] = x->size[1];
  y->size[1] = x->size[1];
  emxEnsureCapacity_real_T(y, b_loop_ub);
  b_u_data = y->data;
  for (i3 = 0; i3 < i; i3++) {
    for (i4 = 0; i4 < i; i4++) {
      b_a = 0.0;
      for (i6 = 0; i6 < i1; i6++) {
        b_a += x_data[i6 + x->size[0] * i4] * x_data[i6 + x->size[0] * i3];
      }
      b_u_data[i4 + y->size[0] * i3] = b_a;
    }
  }
  inv(y, emat);
  emat_data = emat->data;
  dynamic_size_checks(emat, G, emat->size[1], G->size[0]);
  result = G->size[1];
  input_sizes_idx_0 = emat->size[0];
  e_loop_ub = emat->size[1];
  b_loop_ub = b_ga->size[0] * b_ga->size[1];
  b_ga->size[0] = emat->size[0];
  b_ga->size[1] = G->size[1];
  emxEnsureCapacity_real_T(b_ga, b_loop_ub);
  b_ga_data = b_ga->data;
  for (i6 = 0; i6 < result; i6++) {
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      b_ga_data[i3 + b_ga->size[0] * i6] = 0.0;
    }
    for (i3 = 0; i3 < e_loop_ub; i3++) {
      b_a = G_data[i3 + G->size[0] * i6];
      loop_ub = (input_sizes_idx_0 / 2) << 1;
      b_loop_ub = loop_ub - 2;
      for (i4 = 0; i4 <= b_loop_ub; i4 += 2) {
        r = _mm_loadu_pd(&emat_data[i4 + emat->size[0] * i3]);
        r1 = _mm_loadu_pd(&b_ga_data[i4 + b_ga->size[0] * i6]);
        _mm_storeu_pd(&b_ga_data[i4 + b_ga->size[0] * i6],
                      _mm_add_pd(r1, _mm_mul_pd(r, _mm_set1_pd(b_a))));
      }
      for (i4 = loop_ub; i4 < input_sizes_idx_0; i4++) {
        b_ga_data[i4 + b_ga->size[0] * i6] +=
            emat_data[i4 + emat->size[0] * i3] * b_a;
      }
    }
  }
  emxFree_real_T(&G);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  inv(y, emat);
  emat_data = emat->data;
  emxFree_real_T(&y);
  dynamic_size_checks(b_ga, emat, b_ga->size[1], emat->size[0]);
  result = emat->size[1];
  input_sizes_idx_0 = b_ga->size[0];
  e_loop_ub = b_ga->size[1];
  b_loop_ub = ga->size[0] * ga->size[1];
  ga->size[0] = b_ga->size[0];
  ga->size[1] = emat->size[1];
  emxEnsureCapacity_real_T(ga, b_loop_ub);
  ga_data = ga->data;
  for (i6 = 0; i6 < result; i6++) {
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      ga_data[i3 + ga->size[0] * i6] = 0.0;
    }
    for (i3 = 0; i3 < e_loop_ub; i3++) {
      b_a = emat_data[i3 + emat->size[0] * i6];
      loop_ub = (input_sizes_idx_0 / 2) << 1;
      b_loop_ub = loop_ub - 2;
      for (i4 = 0; i4 <= b_loop_ub; i4 += 2) {
        r = _mm_loadu_pd(&b_ga_data[i4 + b_ga->size[0] * i3]);
        r1 = _mm_loadu_pd(&ga_data[i4 + ga->size[0] * i6]);
        _mm_storeu_pd(&ga_data[i4 + ga->size[0] * i6],
                      _mm_add_pd(r1, _mm_mul_pd(r, _mm_set1_pd(b_a))));
      }
      for (i4 = loop_ub; i4 < input_sizes_idx_0; i4++) {
        ga_data[i4 + ga->size[0] * i6] +=
            b_ga_data[i4 + b_ga->size[0] * i3] * b_a;
      }
    }
  }
  emxFree_real_T(&b_ga);
  emxFree_real_T(&emat);
  diag(ga, se_nw);
  emxFree_real_T(&ga);
  c_sqrt(se_nw);
}

/* End of code generation (neweywest_fcn.c) */
