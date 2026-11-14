/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ARp_fcn.c
 *
 * Code generation for function 'ARp_fcn'
 *
 */

/* Include files */
#include "ARp_fcn.h"
#include "CLP_fcn.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "length.h"
#include "ols_fcn.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include <emmintrin.h>
#include <string.h>

/* Function Definitions */
void ARp_fcn(const emxArray_real_T *endogenous_variables,
             const emxArray_real_T *dummies1, const emxArray_real_T *dummies2,
             double ld, emxArray_real_T *sige2, emxArray_real_T *resids)
{
  static rtBoundsCheckInfo g_emlrtBCI = {
      30,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      39,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      39,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      39,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      39,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      39,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      41,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      30,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      30,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      30,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      30,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      32,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      32,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      32,                     /* lineNo */
      "endogenous_variables", /* aName */
      "ARp_fcn"               /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      35,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      1,        /* nDims */
      30,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      1,        /* nDims */
      39,       /* lineNo */
      "ARp_fcn" /* fName */
  };
  emxArray_real_T *a__2;
  emxArray_real_T *b_endogenous_variables;
  emxArray_real_T *b_x;
  emxArray_real_T *resid;
  emxArray_real_T *x;
  emxArray_real_T *y;
  const double *endogenous_variables_data;
  double *b_endogenous_variables_data;
  double *resid_data;
  double *resids_data;
  double *sige2_data;
  double *x_data;
  double *y_data;
  int T;
  int b_i;
  int i;
  int i1;
  int j;
  resids_data = resids->data;
  sige2_data = sige2->data;
  endogenous_variables_data = endogenous_variables->data;
  /*  James Morley */
  /*  Updated 25 July 2026 */
  /*  AR(p) estimation of sig_ei^2 for Minnesota priors on lagged coefficients
   */
  /*  or residuals for serially-correlated instrument */
  /*  */
  /*  INPUTS */
  /*  */
  /* endogenous_variables     Endogenous variables to project */
  /*  */
  /*  OUTPUTS */
  /* sige2                   Vector of OLS residual variances from AR(4)models
   */
  /* MATLAB Coder: arrays grown in a loop (no effect in MATLAB) */
  T = intlength(endogenous_variables->size[0], endogenous_variables->size[1]);
  /* number of endogenous variables */
  sige2->size[0] = 0;
  sige2->size[1] = 0;
  resids->size[0] = 0;
  resids->size[1] = 0;
  i = 1;
  /* indicator for LHS variable@   */
  emxInit_real_T(&y, 1);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&a__2, 1);
  emxInit_real_T(&resid, 1);
  emxInit_real_T(&b_endogenous_variables, 1);
  emxInit_real_T(&b_x, 2);
  while (i <= endogenous_variables->size[1]) {
    double reshapes_f2;
    int b_loop_ub;
    int input_sizes_idx_0;
    int loop_ub;
    int p;
    int scalarLB;
    int sizes_idx_0;
    int sizes_idx_1;
    bool sizes_idx_0_tmp;
    p = 4;
    /* reset back to original p if changed for long differences     */
    if (ld == 1.0) {
      p = 5;
      if (T < 6) {
        sizes_idx_1 = 0;
        scalarLB = 0;
        loop_ub = 0;
        input_sizes_idx_0 = 0;
      } else {
        if (endogenous_variables->size[0] < 6) {
          rtDynamicBoundsError(6, 1, endogenous_variables->size[0],
                               &p_emlrtBCI);
        }
        sizes_idx_1 = 5;
        if (T > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                               &q_emlrtBCI);
        }
        scalarLB = T;
        if (endogenous_variables->size[0] < 5) {
          rtDynamicBoundsError(5, 1, endogenous_variables->size[0],
                               &r_emlrtBCI);
        }
        loop_ub = 4;
        if (T - 1 > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T - 1, 1, endogenous_variables->size[0],
                               &s_emlrtBCI);
        }
        input_sizes_idx_0 = T - 1;
      }
      if (i > endogenous_variables->size[1]) {
        rtDynamicBoundsError(i, 1, endogenous_variables->size[1], &g_emlrtBCI);
      }
      b_loop_ub = scalarLB - sizes_idx_1;
      sizes_idx_0 = input_sizes_idx_0 - loop_ub;
      if ((b_loop_ub != sizes_idx_0) &&
          ((b_loop_ub != 1) && (sizes_idx_0 != 1))) {
        emlrtDimSizeImpxCheckR2021b(b_loop_ub, sizes_idx_0, &b_emlrtECI);
      }
      if (b_loop_ub == sizes_idx_0) {
        scalarLB = y->size[0];
        y->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(y, scalarLB);
        y_data = y->data;
        scalarLB = (b_loop_ub / 2) << 1;
        input_sizes_idx_0 = scalarLB - 2;
        for (b_i = 0; b_i <= input_sizes_idx_0; b_i += 2) {
          _mm_storeu_pd(
              &y_data[b_i],
              _mm_sub_pd(
                  _mm_loadu_pd(
                      &endogenous_variables_data[(sizes_idx_1 + b_i) +
                                                 endogenous_variables->size[0] *
                                                     (i - 1)]),
                  _mm_loadu_pd(
                      &endogenous_variables_data[(loop_ub + b_i) +
                                                 endogenous_variables->size[0] *
                                                     (i - 1)])));
        }
        for (b_i = scalarLB; b_i < b_loop_ub; b_i++) {
          y_data[b_i] =
              endogenous_variables_data[(sizes_idx_1 + b_i) +
                                        endogenous_variables->size[0] *
                                            (i - 1)] -
              endogenous_variables_data[(loop_ub + b_i) +
                                        endogenous_variables->size[0] *
                                            (i - 1)];
        }
      } else {
        binary_expand_op_5(y, endogenous_variables, sizes_idx_1, scalarLB, i,
                           loop_ub, input_sizes_idx_0);
      }
    } else {
      if (T < 5) {
        sizes_idx_0 = 0;
        scalarLB = 0;
      } else {
        if (endogenous_variables->size[0] < 5) {
          rtDynamicBoundsError(5, 1, endogenous_variables->size[0],
                               &u_emlrtBCI);
        }
        sizes_idx_0 = 4;
        if (T > endogenous_variables->size[0]) {
          rtDynamicBoundsError(T, 1, endogenous_variables->size[0],
                               &v_emlrtBCI);
        }
        scalarLB = T;
      }
      if (i > endogenous_variables->size[1]) {
        rtDynamicBoundsError(i, 1, endogenous_variables->size[1], &t_emlrtBCI);
      }
      input_sizes_idx_0 = scalarLB - sizes_idx_0;
      scalarLB = y->size[0];
      y->size[0] = input_sizes_idx_0;
      emxEnsureCapacity_real_T(y, scalarLB);
      y_data = y->data;
      for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
        y_data[b_i] =
            endogenous_variables_data[(sizes_idx_0 + b_i) +
                                      endogenous_variables->size[0] * (i - 1)];
      }
    }
    reshapes_f2 = (double)T - (double)p;
    if (!(reshapes_f2 >= 0.0)) {
      rtNonNegativeError(reshapes_f2, &emlrtDCI);
    }
    input_sizes_idx_0 = T - p;
    scalarLB = x->size[0] * x->size[1];
    x->size[0] = input_sizes_idx_0;
    x->size[1] = 1;
    emxEnsureCapacity_real_T(x, scalarLB);
    y_data = x->data;
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      y_data[b_i] = 1.0;
    }
    /* constant */
    for (j = 0; j < 4; j++) {
      if (ld == 1.0) {
        bool empty_non_axis_sizes;
        scalarLB = p - j;
        reshapes_f2 = (double)T - ((double)j + 1.0);
        if (scalarLB > reshapes_f2) {
          b_loop_ub = 0;
          sizes_idx_0 = 0;
        } else {
          if (scalarLB > endogenous_variables->size[0]) {
            rtDynamicBoundsError(scalarLB, 1, endogenous_variables->size[0],
                                 &k_emlrtBCI);
          }
          b_loop_ub = scalarLB - 1;
          sizes_idx_0 = (int)reshapes_f2;
          if (sizes_idx_0 > endogenous_variables->size[0]) {
            rtDynamicBoundsError(sizes_idx_0, 1, endogenous_variables->size[0],
                                 &l_emlrtBCI);
          }
        }
        reshapes_f2 = ((double)T - 1.0) - ((double)j + 1.0);
        if ((double)scalarLB - 1.0 > reshapes_f2) {
          loop_ub = 0;
          input_sizes_idx_0 = 0;
        } else {
          if ((scalarLB - 1 < 1) ||
              (scalarLB - 1 > endogenous_variables->size[0])) {
            rtDynamicBoundsError(scalarLB - 1, 1, endogenous_variables->size[0],
                                 &i_emlrtBCI);
          }
          loop_ub = scalarLB - 2;
          scalarLB = (int)reshapes_f2;
          if (!(reshapes_f2 >= 1.0) ||
              (scalarLB > endogenous_variables->size[0])) {
            rtDynamicBoundsError(scalarLB, 1, endogenous_variables->size[0],
                                 &j_emlrtBCI);
          }
          input_sizes_idx_0 = (int)reshapes_f2;
        }
        if (i > endogenous_variables->size[1]) {
          rtDynamicBoundsError(i, 1, endogenous_variables->size[1],
                               &h_emlrtBCI);
        }
        sizes_idx_1 = sizes_idx_0 - b_loop_ub;
        scalarLB = input_sizes_idx_0 - loop_ub;
        if ((sizes_idx_1 != scalarLB) &&
            ((sizes_idx_1 != 1) && (scalarLB != 1))) {
          emlrtDimSizeImpxCheckR2021b(sizes_idx_1, scalarLB, &c_emlrtECI);
        }
        if (sizes_idx_1 == scalarLB) {
          scalarLB = resid->size[0];
          resid->size[0] = sizes_idx_1;
          emxEnsureCapacity_real_T(resid, scalarLB);
          resid_data = resid->data;
          input_sizes_idx_0 = (sizes_idx_1 / 2) << 1;
          scalarLB = input_sizes_idx_0 - 2;
          for (i1 = 0; i1 <= scalarLB; i1 += 2) {
            _mm_storeu_pd(
                &resid_data[i1],
                _mm_sub_pd(
                    _mm_loadu_pd(&endogenous_variables_data
                                     [(b_loop_ub + i1) +
                                      endogenous_variables->size[0] * (i - 1)]),
                    _mm_loadu_pd(
                        &endogenous_variables_data
                            [(loop_ub + i1) +
                             endogenous_variables->size[0] * (i - 1)])));
          }
          for (i1 = input_sizes_idx_0; i1 < sizes_idx_1; i1++) {
            resid_data[i1] =
                endogenous_variables_data[(b_loop_ub + i1) +
                                          endogenous_variables->size[0] *
                                              (i - 1)] -
                endogenous_variables_data[(loop_ub + i1) +
                                          endogenous_variables->size[0] *
                                              (i - 1)];
          }
        } else {
          binary_expand_op_5(resid, endogenous_variables, b_loop_ub,
                             sizes_idx_0, i, loop_ub, input_sizes_idx_0);
          resid_data = resid->data;
        }
        sizes_idx_0_tmp = ((x->size[0] != 0) && (x->size[1] != 0));
        if (sizes_idx_0_tmp) {
          scalarLB = x->size[0];
        } else if (resid->size[0] != 0) {
          scalarLB = resid->size[0];
        } else {
          scalarLB = x->size[0];
        }
        if ((x->size[0] != scalarLB) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        if ((resid->size[0] != scalarLB) && (resid->size[0] != 0)) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (scalarLB == 0);
        if (empty_non_axis_sizes || sizes_idx_0_tmp) {
          sizes_idx_0 = x->size[1];
        } else {
          sizes_idx_0 = 0;
        }
        if (empty_non_axis_sizes || (resid->size[0] != 0)) {
          sizes_idx_1 = 1;
        } else {
          sizes_idx_1 = 0;
        }
        input_sizes_idx_0 = b_x->size[0] * b_x->size[1];
        b_x->size[0] = scalarLB;
        loop_ub = sizes_idx_0 + sizes_idx_1;
        b_x->size[1] = loop_ub;
        emxEnsureCapacity_real_T(b_x, input_sizes_idx_0);
        x_data = b_x->data;
        for (b_i = 0; b_i < sizes_idx_0; b_i++) {
          for (i1 = 0; i1 < scalarLB; i1++) {
            x_data[i1 + b_x->size[0] * b_i] = y_data[i1 + scalarLB * b_i];
          }
        }
        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < scalarLB; i1++) {
            x_data[i1 + b_x->size[0] * sizes_idx_0] = resid_data[i1];
          }
        }
        scalarLB = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = loop_ub;
        emxEnsureCapacity_real_T(x, scalarLB);
        y_data = x->data;
        scalarLB = b_x->size[0] * b_x->size[1];
        for (b_i = 0; b_i < scalarLB; b_i++) {
          y_data[b_i] = x_data[b_i];
        }
        /* lags of variable */
      } else {
        bool empty_non_axis_sizes;
        scalarLB = p - j;
        reshapes_f2 = (double)T - ((double)j + 1.0);
        if (scalarLB > reshapes_f2) {
          sizes_idx_0 = 0;
          scalarLB = 0;
        } else {
          if (scalarLB > endogenous_variables->size[0]) {
            rtDynamicBoundsError(scalarLB, 1, endogenous_variables->size[0],
                                 &n_emlrtBCI);
          }
          sizes_idx_0 = scalarLB - 1;
          input_sizes_idx_0 = (int)reshapes_f2;
          if (input_sizes_idx_0 > endogenous_variables->size[0]) {
            rtDynamicBoundsError(input_sizes_idx_0, 1,
                                 endogenous_variables->size[0], &o_emlrtBCI);
          }
          scalarLB = (int)reshapes_f2;
        }
        if (i > endogenous_variables->size[1]) {
          rtDynamicBoundsError(i, 1, endogenous_variables->size[1],
                               &m_emlrtBCI);
        }
        sizes_idx_0_tmp = ((x->size[0] != 0) && (x->size[1] != 0));
        if (sizes_idx_0_tmp) {
          b_loop_ub = x->size[0];
        } else {
          b_loop_ub = scalarLB - sizes_idx_0;
          if (b_loop_ub == 0) {
            b_loop_ub = x->size[0];
            if (x->size[0] < 0) {
              b_loop_ub = 0;
            }
          }
        }
        if ((x->size[0] != b_loop_ub) &&
            ((x->size[0] != 0) && (x->size[1] != 0))) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        scalarLB -= sizes_idx_0;
        if ((scalarLB != b_loop_ub) && (scalarLB != 0)) {
          b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
        }
        empty_non_axis_sizes = (b_loop_ub == 0);
        if (empty_non_axis_sizes || sizes_idx_0_tmp) {
          loop_ub = x->size[1];
        } else {
          loop_ub = 0;
        }
        if (empty_non_axis_sizes || (scalarLB != 0)) {
          sizes_idx_1 = 1;
        } else {
          sizes_idx_1 = 0;
        }
        input_sizes_idx_0 = b_endogenous_variables->size[0];
        b_endogenous_variables->size[0] = scalarLB;
        emxEnsureCapacity_real_T(b_endogenous_variables, input_sizes_idx_0);
        b_endogenous_variables_data = b_endogenous_variables->data;
        for (b_i = 0; b_i < scalarLB; b_i++) {
          b_endogenous_variables_data[b_i] =
              endogenous_variables_data[(sizes_idx_0 + b_i) +
                                        endogenous_variables->size[0] *
                                            (i - 1)];
        }
        input_sizes_idx_0 = b_x->size[0] * b_x->size[1];
        b_x->size[0] = b_loop_ub;
        scalarLB = loop_ub + sizes_idx_1;
        b_x->size[1] = scalarLB;
        emxEnsureCapacity_real_T(b_x, input_sizes_idx_0);
        x_data = b_x->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          for (i1 = 0; i1 < b_loop_ub; i1++) {
            x_data[i1 + b_x->size[0] * b_i] = y_data[i1 + b_loop_ub * b_i];
          }
        }
        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (i1 = 0; i1 < b_loop_ub; i1++) {
            x_data[i1 + b_x->size[0] * loop_ub] =
                b_endogenous_variables_data[i1];
          }
        }
        input_sizes_idx_0 = x->size[0] * x->size[1];
        x->size[0] = b_x->size[0];
        x->size[1] = scalarLB;
        emxEnsureCapacity_real_T(x, input_sizes_idx_0);
        y_data = x->data;
        input_sizes_idx_0 = b_x->size[0] * b_x->size[1];
        for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
          y_data[b_i] = x_data[b_i];
        }
        /* lags of variable */
      }
    }
    sum(dummies1);
    sum(dummies2);
    reshapes_f2 = ols_fcn(y, x, resid, b_endogenous_variables, a__2);
    b_endogenous_variables_data = b_endogenous_variables->data;
    if ((sige2->size[0] != 0) && (sige2->size[1] != 0)) {
      input_sizes_idx_0 = sige2->size[0];
    } else {
      input_sizes_idx_0 = 0;
    }
    scalarLB = resid->size[0];
    resid->size[0] = input_sizes_idx_0 + 1;
    emxEnsureCapacity_real_T(resid, scalarLB);
    resid_data = resid->data;
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      resid_data[b_i] = sige2_data[b_i];
    }
    resid_data[input_sizes_idx_0] = reshapes_f2;
    input_sizes_idx_0 = resid->size[0];
    scalarLB = sige2->size[0] * sige2->size[1];
    sige2->size[0] = resid->size[0];
    sige2->size[1] = 1;
    emxEnsureCapacity_real_T(sige2, scalarLB);
    sige2_data = sige2->data;
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      sige2_data[b_i] = resid_data[b_i];
    }
    scalarLB = resid->size[0];
    resid->size[0] = p + b_endogenous_variables->size[0];
    emxEnsureCapacity_real_T(resid, scalarLB);
    resid_data = resid->data;
    for (b_i = 0; b_i < p; b_i++) {
      resid_data[b_i] = 0.0;
    }
    scalarLB = b_endogenous_variables->size[0];
    for (b_i = 0; b_i < scalarLB; b_i++) {
      resid_data[b_i + p] = b_endogenous_variables_data[b_i];
    }
    sizes_idx_0_tmp = ((resids->size[0] != 0) && (resids->size[1] != 0));
    if (sizes_idx_0_tmp) {
      sizes_idx_0 = resids->size[0];
    } else {
      sizes_idx_0 = resid->size[0];
    }
    if ((resids->size[0] != sizes_idx_0) &&
        ((resids->size[0] != 0) && (resids->size[1] != 0))) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if (resid->size[0] != sizes_idx_0) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if (sizes_idx_0_tmp) {
      input_sizes_idx_0 = resids->size[1];
    } else {
      input_sizes_idx_0 = 0;
    }
    scalarLB = x->size[0] * x->size[1];
    x->size[0] = sizes_idx_0;
    x->size[1] = input_sizes_idx_0 + 1;
    emxEnsureCapacity_real_T(x, scalarLB);
    y_data = x->data;
    for (b_i = 0; b_i < input_sizes_idx_0; b_i++) {
      for (i1 = 0; i1 < sizes_idx_0; i1++) {
        y_data[i1 + x->size[0] * b_i] = resids_data[i1 + sizes_idx_0 * b_i];
      }
    }
    for (b_i = 0; b_i < sizes_idx_0; b_i++) {
      y_data[b_i + x->size[0] * input_sizes_idx_0] = resid_data[b_i];
    }
    scalarLB = resids->size[0] * resids->size[1];
    resids->size[0] = sizes_idx_0;
    resids->size[1] = x->size[1];
    emxEnsureCapacity_real_T(resids, scalarLB);
    resids_data = resids->data;
    scalarLB = x->size[0] * x->size[1];
    for (b_i = 0; b_i < scalarLB; b_i++) {
      resids_data[b_i] = y_data[b_i];
    }
    i++;
  }
  emxFree_real_T(&b_x);
  emxFree_real_T(&b_endogenous_variables);
  emxFree_real_T(&resid);
  emxFree_real_T(&a__2);
  emxFree_real_T(&x);
  emxFree_real_T(&y);
}

/* End of code generation (ARp_fcn.c) */
