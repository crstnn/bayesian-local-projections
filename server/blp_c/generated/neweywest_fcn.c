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
#include "mtimes.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <string.h>

/* Function Declarations */
static void binary_expand_op_2(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3);

static void binary_expand_op_3(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3);

static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3);

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op_2(emxArray_real_T *in1, const emxArray_real_T *in2,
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

static void binary_expand_op_3(emxArray_real_T *in1, const emxArray_real_T *in2,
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

static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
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

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2)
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

void neweywest_fcn(const emxArray_real_T *x, const emxArray_real_T *b,
                   const emxArray_real_T *u, double h, emxArray_real_T *se_nw)
{
  static rtBoundsCheckInfo m_emlrtBCI = {
      32,             /* lineNo */
      "w",            /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      33,             /* lineNo */
      "hhat",         /* aName */
      "neweywest_fcn" /* fName */
  };
  static rtDoubleCheckInfo d_emlrtDCI = {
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
  emxArray_real_T *G;
  emxArray_real_T *b_emat;
  emxArray_real_T *b_u;
  emxArray_real_T *b_x;
  emxArray_real_T *c_b;
  emxArray_real_T *emat;
  emxArray_real_T *hhat;
  emxArray_real_T *w;
  emxArray_real_T *za;
  const double *u_data;
  const double *x_data;
  double a;
  double d;
  double *G_data;
  double *b_x_data;
  double *emat_data;
  double *hhat_data;
  double *w_data;
  double *za_data;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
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
  emxInit_real_T(&G, 2);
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
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((u->size[0] != result) && (u->size[0] != 0)) {
      rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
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
    za_data = b_u->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      za_data[i1] = u_data[i1];
    }
    loop_ub = input_sizes_idx_0 + sizes_idx_0;
    b_loop_ub = G->size[0] * G->size[1];
    G->size[0] = loop_ub;
    G->size[1] = result;
    emxEnsureCapacity_real_T(G, b_loop_ub);
    G_data = G->data;
    for (i1 = 0; i1 < result; i1++) {
      for (i2 = 0; i2 < input_sizes_idx_0; i2++) {
        G_data[i2 + G->size[0] * i1] = emat_data[i2 + input_sizes_idx_0 * i1];
      }
    }
    for (i1 = 0; i1 < result; i1++) {
      b_loop_ub = sizes_idx_0;
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        G_data[input_sizes_idx_0 + G->size[0] * i1] = za_data[sizes_idx_0 * i1];
      }
    }
    b_loop_ub = emat->size[0] * emat->size[1];
    emat->size[0] = loop_ub;
    emat->size[1] = G->size[1];
    emxEnsureCapacity_real_T(emat, b_loop_ub);
    emat_data = emat->data;
    b_loop_ub = G->size[0] * G->size[1];
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      emat_data[i1] = G_data[i1];
    }
    k++;
  }
  emxFree_real_T(&b_u);
  loop_ub = emat->size[0];
  if ((emat->size[0] != x->size[1]) &&
      ((emat->size[0] != 1) && (x->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(emat->size[0], x->size[1], &b_emlrtECI);
  }
  result = emat->size[1];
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
    for (i1 = 0; i1 < result; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        hhat_data[i2 + hhat->size[0] * i1] =
            emat_data[i2 + emat->size[0] * i1] * x_data[i1 + x->size[0] * i2];
      }
    }
  } else {
    binary_expand_op_5(hhat, emat, x);
    hhat_data = hhat->data;
  }
  i = b->size[0];
  b_loop_ub = G->size[0] * G->size[1];
  G->size[0] = b->size[0];
  G->size[1] = b->size[0];
  emxEnsureCapacity_real_T(G, b_loop_ub);
  G_data = G->data;
  c_loop_ub = b->size[0] * b->size[0];
  for (i1 = 0; i1 < c_loop_ub; i1++) {
    G_data[i1] = 0.0;
  }
  emxInit_real_T(&w, 1);
  d = 2.0 * (h + 1.0) + 1.0;
  if (d != (int)d) {
    rtIntegerError(d, &d_emlrtDCI);
  }
  loop_ub = (int)d;
  b_loop_ub = w->size[0];
  w->size[0] = (int)d;
  emxEnsureCapacity_real_T(w, b_loop_ub);
  w_data = w->data;
  if (d != (int)d) {
    rtIntegerError(d, &d_emlrtDCI);
  }
  for (i1 = 0; i1 < loop_ub; i1++) {
    w_data[i1] = 0.0;
  }
  a = 0.0;
  emxInit_real_T(&za, 2);
  emxInit_real_T(&b_x, 2);
  emxInit_real_T(&b_emat, 2);
  emxInit_real_T(&c_b, 2);
  while (a <= h + 1.0) {
    double b_a;
    int d_loop_ub;
    int i3;
    i3 = (int)(((h + 1.0) + 1.0) + a);
    if ((i3 < 1) || (i3 > (int)d)) {
      rtDynamicBoundsError(i3, 1, (int)d, &m_emlrtBCI);
    }
    w_data[i3 - 1] = (((h + 1.0) + 1.0) - a) / ((h + 1.0) + 1.0);
    if (a + 1.0 > u->size[0]) {
      b_loop_ub = 0;
      result = 0;
    } else {
      if (((int)(a + 1.0) < 1) || ((int)(a + 1.0) > hhat->size[1])) {
        rtDynamicBoundsError((int)(a + 1.0), 1, hhat->size[1], &p_emlrtBCI);
      }
      b_loop_ub = (int)(a + 1.0) - 1;
      if (u->size[0] > hhat->size[1]) {
        rtDynamicBoundsError(u->size[0], 1, hhat->size[1], &q_emlrtBCI);
      }
      result = u->size[0];
    }
    b_a = (double)u->size[0] - a;
    if (b_a < 1.0) {
      input_sizes_idx_0 = 0;
    } else {
      if (hhat->size[1] < 1) {
        rtDynamicBoundsError(1, 1, hhat->size[1], &n_emlrtBCI);
      }
      input_sizes_idx_0 = (int)b_a;
      if (input_sizes_idx_0 > hhat->size[1]) {
        rtDynamicBoundsError(input_sizes_idx_0, 1, hhat->size[1], &o_emlrtBCI);
      }
    }
    d_loop_ub = hhat->size[0];
    loop_ub = b_x->size[0] * b_x->size[1];
    b_x->size[0] = hhat->size[0];
    b_x->size[1] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(b_x, loop_ub);
    b_x_data = b_x->data;
    for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
      for (i2 = 0; i2 < d_loop_ub; i2++) {
        b_x_data[i2 + b_x->size[0] * i1] = hhat_data[i2 + hhat->size[0] * i1];
      }
    }
    loop_ub = emat->size[0] * emat->size[1];
    emat->size[0] = hhat->size[0];
    result -= b_loop_ub;
    emat->size[1] = result;
    emxEnsureCapacity_real_T(emat, loop_ub);
    emat_data = emat->data;
    for (i1 = 0; i1 < result; i1++) {
      for (i2 = 0; i2 < d_loop_ub; i2++) {
        emat_data[i2 + emat->size[0] * i1] =
            hhat_data[i2 + hhat->size[0] * (b_loop_ub + i1)];
      }
    }
    dynamic_size_checks(emat, b_x, result, input_sizes_idx_0);
    b_loop_ub = b_emat->size[0] * b_emat->size[1];
    b_emat->size[0] = emat->size[0];
    b_emat->size[1] = emat->size[1];
    emxEnsureCapacity_real_T(b_emat, b_loop_ub);
    za_data = b_emat->data;
    b_loop_ub = emat->size[0] * emat->size[1] - 1;
    for (i1 = 0; i1 <= b_loop_ub; i1++) {
      za_data[i1] = emat_data[i1];
    }
    b_loop_ub = c_b->size[0] * c_b->size[1];
    c_b->size[0] = b_x->size[0];
    c_b->size[1] = b_x->size[1];
    emxEnsureCapacity_real_T(c_b, b_loop_ub);
    za_data = c_b->data;
    b_loop_ub = b_x->size[0] * b_x->size[1] - 1;
    for (i1 = 0; i1 <= b_loop_ub; i1++) {
      za_data[i1] = b_x_data[i1];
    }
    e_mtimes(b_emat, c_b, za);
    za_data = za->data;
    if (a == 0.0) {
      if ((i != za->size[0]) && ((i != 1) && (za->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i, za->size[0], &d_emlrtECI);
      }
      if ((i != za->size[1]) && ((i != 1) && (za->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i, za->size[1], &e_emlrtECI);
      }
      if ((b->size[0] == za->size[0]) && (b->size[0] == za->size[1])) {
        b_loop_ub = emat->size[0] * emat->size[1];
        emat->size[0] = i;
        emat->size[1] = i;
        emxEnsureCapacity_real_T(emat, b_loop_ub);
        emat_data = emat->data;
        for (i1 = 0; i1 < c_loop_ub; i1++) {
          emat_data[i1] = za_data[i1];
        }
      } else {
        binary_expand_op_2(emat, b, za);
        emat_data = emat->data;
      }
    } else {
      if ((i != za->size[0]) && ((i != 1) && (za->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i, za->size[0], &h_emlrtECI);
      }
      if ((i != za->size[1]) && ((i != 1) && (za->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(i, za->size[1], &i_emlrtECI);
      }
      if ((b->size[0] == za->size[0]) && (b->size[0] == za->size[1])) {
        b_loop_ub = b_x->size[0] * b_x->size[1];
        b_x->size[0] = i;
        b_x->size[1] = i;
        emxEnsureCapacity_real_T(b_x, b_loop_ub);
        b_x_data = b_x->data;
        for (i1 = 0; i1 < c_loop_ub; i1++) {
          b_x_data[i1] = za_data[i1];
        }
      } else {
        binary_expand_op_2(b_x, b, za);
        b_x_data = b_x->data;
      }
      result = b_x->size[0];
      if ((b_x->size[0] != za->size[1]) &&
          ((b_x->size[0] != 1) && (za->size[1] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b_x->size[0], za->size[1], &h_emlrtECI);
      }
      b_loop_ub = b_x->size[1];
      if ((za->size[0] != b_x->size[1]) &&
          ((b_x->size[1] != 1) && (za->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(b_x->size[1], za->size[0], &i_emlrtECI);
      }
      if ((b_x->size[0] == za->size[1]) && (za->size[0] == b_x->size[1])) {
        loop_ub = emat->size[0] * emat->size[1];
        emat->size[0] = b_x->size[0];
        emat->size[1] = b_x->size[1];
        emxEnsureCapacity_real_T(emat, loop_ub);
        emat_data = emat->data;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          for (i2 = 0; i2 < result; i2++) {
            emat_data[i2 + emat->size[0] * i1] =
                b_x_data[i2 + b_x->size[0] * i1] +
                za_data[i1 + za->size[0] * i2];
          }
        }
      } else {
        binary_expand_op_3(emat, b_x, za);
        emat_data = emat->data;
      }
    }
    b_a = w_data[i3 - 1];
    b_loop_ub = emat->size[0] * emat->size[1];
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      emat_data[i1] *= b_a;
    }
    if ((G->size[0] != emat->size[0]) &&
        ((G->size[0] != 1) && (emat->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(G->size[0], emat->size[0], &f_emlrtECI);
    }
    if ((G->size[1] != emat->size[1]) &&
        ((G->size[1] != 1) && (emat->size[1] != 1))) {
      emlrtDimSizeImpxCheckR2021b(G->size[1], emat->size[1], &g_emlrtECI);
    }
    if ((G->size[0] == emat->size[0]) && (G->size[1] == emat->size[1])) {
      b_loop_ub = G->size[0] * G->size[1];
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        G_data[i1] += emat_data[i1];
      }
    } else {
      plus(G, emat);
      G_data = G->data;
    }
    a++;
  }
  emxFree_real_T(&c_b);
  emxFree_real_T(&b_emat);
  emxFree_real_T(&w);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  b_loop_ub = hhat->size[0] * hhat->size[1];
  hhat->size[0] = x->size[0];
  hhat->size[1] = x->size[1];
  emxEnsureCapacity_real_T(hhat, b_loop_ub);
  hhat_data = hhat->data;
  b_loop_ub = x->size[0] * x->size[1] - 1;
  for (i1 = 0; i1 <= b_loop_ub; i1++) {
    hhat_data[i1] = x_data[i1];
  }
  b_loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, b_loop_ub);
  b_x_data = b_x->data;
  b_loop_ub = x->size[0] * x->size[1] - 1;
  for (i1 = 0; i1 <= b_loop_ub; i1++) {
    b_x_data[i1] = x_data[i1];
  }
  mtimes(hhat, b_x, za);
  inv(za, emat);
  dynamic_size_checks(emat, G, emat->size[1], G->size[0]);
  f_mtimes(emat, G, za);
  emxFree_real_T(&G);
  dynamic_size_checks(x, x, x->size[0], x->size[0]);
  b_loop_ub = hhat->size[0] * hhat->size[1];
  hhat->size[0] = x->size[0];
  hhat->size[1] = x->size[1];
  emxEnsureCapacity_real_T(hhat, b_loop_ub);
  hhat_data = hhat->data;
  b_loop_ub = x->size[0] * x->size[1] - 1;
  for (i1 = 0; i1 <= b_loop_ub; i1++) {
    hhat_data[i1] = x_data[i1];
  }
  b_loop_ub = b_x->size[0] * b_x->size[1];
  b_x->size[0] = x->size[0];
  b_x->size[1] = x->size[1];
  emxEnsureCapacity_real_T(b_x, b_loop_ub);
  b_x_data = b_x->data;
  b_loop_ub = x->size[0] * x->size[1] - 1;
  for (i1 = 0; i1 <= b_loop_ub; i1++) {
    b_x_data[i1] = x_data[i1];
  }
  mtimes(hhat, b_x, emat);
  emxFree_real_T(&hhat);
  inv(emat, b_x);
  dynamic_size_checks(za, b_x, za->size[1], b_x->size[0]);
  f_mtimes(za, b_x, emat);
  emxFree_real_T(&b_x);
  emxFree_real_T(&za);
  diag(emat, se_nw);
  emxFree_real_T(&emat);
  c_sqrt(se_nw);
}

/* End of code generation (neweywest_fcn.c) */
