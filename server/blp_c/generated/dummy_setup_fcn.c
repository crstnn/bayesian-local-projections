/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * dummy_setup_fcn.c
 *
 * Code generation for function 'dummy_setup_fcn'
 *
 */

/* Include files */
#include "dummy_setup_fcn.h"
#include "any.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void dummy_setup_fcn(const emxArray_real_T *dummies,
                     const double dummy_equations_data[],
                     const int dummy_equations_size[2],
                     const emxArray_real_T *dummies1,
                     const emxArray_real_T *dummies2, double T, double N,
                     emxArray_real_T *dummies_all, bool dummy_eq_data[],
                     int dummy_eq_size[2])
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      27,               /* lineNo */
      "m1",             /* aName */
      "dummy_setup_fcn" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      62,               /* lineNo */
      "dummies",        /* aName */
      "dummy_setup_fcn" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      63,               /* lineNo */
      "m",              /* aName */
      "dummy_setup_fcn" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      50,                /* lineNo */
      "dummy_equations", /* aName */
      "dummy_setup_fcn"  /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      53,                /* lineNo */
      "dummy_equations", /* aName */
      "dummy_setup_fcn"  /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      53,               /* lineNo */
      "m",              /* aName */
      "dummy_setup_fcn" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      53,               /* lineNo */
      "m",              /* aName */
      "dummy_setup_fcn" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      50,                /* lineNo */
      "dummy_equations", /* aName */
      "dummy_setup_fcn"  /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      53,               /* lineNo */
      "dummy_setup_fcn" /* fName */
  };
  emxArray_boolean_T b_m_data;
  emxArray_boolean_T *b_dummies1;
  emxArray_real_T *b_dummies_all;
  emxArray_real_T *varargin_2;
  const double *dummies_data;
  double *b_dummies_all_data;
  double *dummies_all_data;
  int m_size[2];
  int b_i;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int loop_ub;
  int sizes_idx_0;
  int sizes_idx_1;
  signed char b_tmp_data[12];
  signed char input_sizes_idx_1;
  bool b_dummy_eq_data[70];
  bool m_data[60];
  bool tmp_data[14];
  bool m1_data[5];
  bool sizes_idx_0_tmp;
  bool *dummies1_data;
  dummies_data = dummies->data;
  /* DUMMY_SETUP_FCN  Combines the dummy-variable settings into one T x d matrix
   */
  /*    of dummies and an N x d logical map of which response variables' */
  /*    equations each dummy enters. */
  /*  */
  /*    [dummies_all, dummy_eq] = DUMMY_SETUP_FCN(dummies, dummy_equations,
   * dummies1, dummies2, T, N) */
  /*  */
  /*    dummies          T x d dummies (e.g., one column per outlier date, made
   */
  /*                     with dummies_from_dates_fcn.m); [] or zeros for none */
  /*    dummy_equations  N x d 0/1: row i says which dummies enter the equation
   */
  /*                     for response variable i; a 1 x d or d x 1 vector of */
  /*                     equation numbers (each dummy in one equation) is also
   */
  /*                     accepted; [] = every dummy in every equation */
  /*    dummies1         legacy: dummies for the first variable's equation only
   */
  /*                     (the ZLB dummies in the NZ application) */
  /*    dummies2         legacy: dummies for the second variable's equation only
   */
  /*                     (the Covid dummies in the NZ application) */
  /*  */
  /*    The legacy dummies come first, so dummies1/dummies2 give exactly the
   * same */
  /*    regressions as before. A set that is all zeros is left out. Each dummy
   */
  /*    is dated at the outcome date t+h in every horizon's regression. */
  dummies_all->size[0] = (int)T;
  dummies_all->size[1] = 0;
  loop_ub = (int)N;
  dummy_eq_size[0] = (int)N;
  dummy_eq_size[1] = 0;
  emxInit_boolean_T(&b_dummies1, 1);
  if (dummies1->size[0] > 1) {
    b_loop_ub = dummies1->size[0];
    c_loop_ub = b_dummies1->size[0];
    b_dummies1->size[0] = dummies1->size[0];
    emxEnsureCapacity_boolean_T(b_dummies1, c_loop_ub);
    dummies1_data = b_dummies1->data;
    for (i = 0; i < b_loop_ub; i++) {
      dummies1_data[i] = false;
    }
    if (any(b_dummies1)) {
      if (loop_ub - 1 >= 0) {
        memset(&m1_data[0], 0, (unsigned int)loop_ub * sizeof(bool));
      }
      if ((int)N < 1) {
        rtDynamicBoundsError(1, 1, (int)N, &oc_emlrtBCI);
      }
      m1_data[0] = true;
      c_loop_ub = dummies_all->size[0] * dummies_all->size[1];
      dummies_all->size[0] = dummies1->size[0];
      dummies_all->size[1] = 1;
      emxEnsureCapacity_real_T(dummies_all, c_loop_ub);
      dummies_all_data = dummies_all->data;
      for (i = 0; i < b_loop_ub; i++) {
        dummies_all_data[i] = 0.0;
      }
      sizes_idx_1 = 1;
      dummy_eq_size[0] = loop_ub;
      dummy_eq_size[1] = sizes_idx_1;
      if ((sizes_idx_1 - 1 >= 0) && (loop_ub - 1 >= 0)) {
        memcpy(&dummy_eq_data[0], &m1_data[0],
               (unsigned int)loop_ub * sizeof(bool));
      }
    }
  }
  emxInit_real_T(&b_dummies_all, 2);
  if (dummies2->size[0] > 1) {
    b_loop_ub = dummies2->size[0];
    c_loop_ub = b_dummies1->size[0];
    b_dummies1->size[0] = dummies2->size[0];
    emxEnsureCapacity_boolean_T(b_dummies1, c_loop_ub);
    dummies1_data = b_dummies1->data;
    for (i = 0; i < b_loop_ub; i++) {
      dummies1_data[i] = false;
    }
    if (any(b_dummies1)) {
      if (N < 2.0) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
      memset(&m1_data[0], 0, (unsigned int)loop_ub * sizeof(bool));
      m1_data[1] = true;
      sizes_idx_0_tmp =
          ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0));
      if (sizes_idx_0_tmp) {
        sizes_idx_0 = dummies_all->size[0];
      } else {
        sizes_idx_0 = dummies2->size[0];
      }
      if ((dummies_all->size[0] != sizes_idx_0) &&
          ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if (dummies2->size[0] != sizes_idx_0) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      input_sizes_idx_1 = (signed char)sizes_idx_0_tmp;
      c_loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
      b_dummies_all->size[0] = sizes_idx_0;
      b_dummies_all->size[1] = input_sizes_idx_1 + 1;
      emxEnsureCapacity_real_T(b_dummies_all, c_loop_ub);
      c_loop_ub = dummies_all->size[0] * dummies_all->size[1];
      dummies_all->size[0] = sizes_idx_0;
      dummies_all->size[1] = input_sizes_idx_1 + 1;
      emxEnsureCapacity_real_T(dummies_all, c_loop_ub);
      dummies_all_data = dummies_all->data;
      c_loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
      for (i = 0; i < c_loop_ub; i++) {
        dummies_all_data[i] = 0.0;
      }
      sizes_idx_0_tmp = ((dummy_eq_size[0] != 0) && (dummy_eq_size[1] != 0));
      if (sizes_idx_0_tmp) {
        sizes_idx_0 = dummy_eq_size[0];
      } else {
        sizes_idx_0 = loop_ub;
      }
      if ((dummy_eq_size[0] != sizes_idx_0) &&
          ((dummy_eq_size[0] != 0) && (dummy_eq_size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if (loop_ub != sizes_idx_0) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((sizes_idx_0 == 0) || sizes_idx_0_tmp) {
        input_sizes_idx_1 = (signed char)dummy_eq_size[1];
      } else {
        input_sizes_idx_1 = 0;
      }
      c_loop_ub = input_sizes_idx_1;
      if ((c_loop_ub - 1 >= 0) && (sizes_idx_0 - 1 >= 0)) {
        memcpy(&b_dummy_eq_data[0], &dummy_eq_data[0],
               (unsigned int)sizes_idx_0 * sizeof(bool));
      }
      for (i = 0; i < sizes_idx_0; i++) {
        b_dummy_eq_data[i + sizes_idx_0 * input_sizes_idx_1] = m1_data[i];
      }
      dummy_eq_size[0] = sizes_idx_0;
      dummy_eq_size[1] = input_sizes_idx_1 + 1;
      c_loop_ub = sizes_idx_0 * (input_sizes_idx_1 + 1);
      if (c_loop_ub - 1 >= 0) {
        memcpy(&dummy_eq_data[0], &b_dummy_eq_data[0],
               (unsigned int)c_loop_ub * sizeof(bool));
      }
    }
  }
  emxInit_real_T(&varargin_2, 2);
  if ((dummies->size[0] != 0) && (dummies->size[1] != 0)) {
    b_loop_ub = dummies->size[0] * dummies->size[1];
    c_loop_ub = b_dummies1->size[0];
    b_dummies1->size[0] = b_loop_ub;
    emxEnsureCapacity_boolean_T(b_dummies1, c_loop_ub);
    dummies1_data = b_dummies1->data;
    for (i = 0; i < b_loop_ub; i++) {
      dummies1_data[i] = (dummies_data[i] != 0.0);
    }
    if (any(b_dummies1)) {
      int tmp_size[2];
      bool varargin_2_data[60];
      bool empty_non_axis_sizes;
      if (dummies->size[0] != T) {
        c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
      }
      if ((dummy_equations_size[0] == 0) || (dummy_equations_size[1] == 0)) {
        m_size[0] = loop_ub;
        m_size[1] = dummies->size[1];
        c_loop_ub = (int)N * dummies->size[1];
        for (i = 0; i < c_loop_ub; i++) {
          m_data[i] = true;
        }
        /* every dummy in every equation */
      } else {
        bool guard1;
        guard1 = false;
        if ((dummy_equations_size[0] == 1) || (dummy_equations_size[1] == 1)) {
          sizes_idx_0 = dummy_equations_size[0] * dummy_equations_size[1];
          if ((sizes_idx_0 == dummies->size[1]) &&
              (!(dummy_equations_size[0] == N) ||
               (dummy_equations_size[1] != dummies->size[1]))) {
            m_size[0] = loop_ub;
            b_loop_ub = dummies->size[1];
            m_size[1] = dummies->size[1];
            c_loop_ub = (int)N * dummies->size[1];
            if (c_loop_ub - 1 >= 0) {
              memset(&m_data[0], 0, (unsigned int)c_loop_ub * sizeof(bool));
            }
            /* equation numbers, one per dummy */
            for (i = 0; i < b_loop_ub; i++) {
              double d;
              if (i + 1 > sizes_idx_0) {
                rtDynamicBoundsError(i + 1, 1, sizes_idx_0, &rc_emlrtBCI);
              }
              d = dummy_equations_data[i];
              if (d > N) {
                c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
              } else {
                double y;
                if (i + 1 > sizes_idx_0) {
                  rtDynamicBoundsError(i + 1, 1, sizes_idx_0, &vc_emlrtBCI);
                }
                y = d;
                if (fabs(d) < 4.503599627370496E+15) {
                  if (d >= 0.5) {
                    y = floor(d + 0.5);
                  } else if (d > -0.5) {
                    y = d * 0.0;
                  } else {
                    y = ceil(d - 0.5);
                  }
                }
                if (d != y) {
                  c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
                }
              }
              if (i + 1 > sizes_idx_0) {
                rtDynamicBoundsError(i + 1, 1, sizes_idx_0, &sc_emlrtBCI);
              }
              if (d != (int)floor(d)) {
                rtIntegerError(d, &g_emlrtDCI);
              }
              if (((int)d < 1) || ((int)d > (int)N)) {
                rtDynamicBoundsError((int)d, 1, (int)N, &tc_emlrtBCI);
              }
              if (i + 1 > b_loop_ub) {
                rtDynamicBoundsError(i + 1, 1, b_loop_ub, &uc_emlrtBCI);
              }
              m_data[((int)d + m_size[0] * i) - 1] = true;
            }
          } else {
            guard1 = true;
          }
        } else {
          guard1 = true;
        }
        if (guard1) {
          if ((dummy_equations_size[0] != N) ||
              (dummy_equations_size[1] != dummies->size[1])) {
            c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
          }
          m_size[0] = dummy_equations_size[0];
          m_size[1] = dummy_equations_size[1];
          c_loop_ub = dummy_equations_size[0] * dummy_equations_size[1];
          for (i = 0; i < c_loop_ub; i++) {
            m_data[i] = (dummy_equations_data[i] != 0.0);
          }
        }
      }
      b_m_data.data = &m_data[0];
      b_m_data.size = &m_size[0];
      b_m_data.allocatedSize = 60;
      b_m_data.numDimensions = 2;
      b_m_data.canFreeData = false;
      b_any(&b_m_data, tmp_data, tmp_size);
      c_loop_ub = tmp_size[1];
      sizes_idx_1 = 0;
      b_loop_ub = 0;
      for (i = 0; i < c_loop_ub; i++) {
        if (tmp_data[i]) {
          sizes_idx_1++;
          b_tmp_data[b_loop_ub] = (signed char)i;
          b_loop_ub++;
        }
      }
      b_loop_ub = dummies->size[0];
      c_loop_ub = varargin_2->size[0] * varargin_2->size[1];
      varargin_2->size[0] = dummies->size[0];
      varargin_2->size[1] = sizes_idx_1;
      emxEnsureCapacity_real_T(varargin_2, c_loop_ub);
      dummies_all_data = varargin_2->data;
      for (i = 0; i < sizes_idx_1; i++) {
        input_sizes_idx_1 = b_tmp_data[i];
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          if (input_sizes_idx_1 > dummies->size[1] - 1) {
            rtDynamicBoundsError(input_sizes_idx_1, 0, dummies->size[1] - 1,
                                 &pc_emlrtBCI);
          }
          dummies_all_data[b_i + varargin_2->size[0] * i] =
              dummies_data[b_i + dummies->size[0] * input_sizes_idx_1];
        }
      }
      sizes_idx_0_tmp =
          ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0));
      if (sizes_idx_0_tmp) {
        b_loop_ub = dummies_all->size[0];
      } else if (sizes_idx_1 != 0) {
        b_loop_ub = dummies->size[0];
      } else {
        b_loop_ub = dummies_all->size[0];
        if (dummies->size[0] > dummies_all->size[0]) {
          b_loop_ub = dummies->size[0];
        }
      }
      if ((dummies_all->size[0] != b_loop_ub) &&
          ((dummies_all->size[0] != 0) && (dummies_all->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((dummies->size[0] != b_loop_ub) && (sizes_idx_1 != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if (sizes_idx_0_tmp) {
        input_sizes_idx_1 = (signed char)dummies_all->size[1];
      } else {
        input_sizes_idx_1 = 0;
      }
      if (sizes_idx_1 != 0) {
        sizes_idx_0 = sizes_idx_1;
      } else {
        sizes_idx_0 = 0;
      }
      c_loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
      b_dummies_all->size[0] = b_loop_ub;
      loop_ub = input_sizes_idx_1 + sizes_idx_0;
      b_dummies_all->size[1] = loop_ub;
      emxEnsureCapacity_real_T(b_dummies_all, c_loop_ub);
      b_dummies_all_data = b_dummies_all->data;
      c_loop_ub = input_sizes_idx_1;
      for (i = 0; i < c_loop_ub; i++) {
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          b_dummies_all_data[b_i + b_dummies_all->size[0] * i] = 0.0;
        }
      }
      for (i = 0; i < sizes_idx_0; i++) {
        for (b_i = 0; b_i < b_loop_ub; b_i++) {
          b_dummies_all_data[b_i +
                             b_dummies_all->size[0] * (i + input_sizes_idx_1)] =
              dummies_all_data[b_i + b_loop_ub * i];
        }
      }
      c_loop_ub = dummies_all->size[0] * dummies_all->size[1];
      dummies_all->size[0] = b_dummies_all->size[0];
      dummies_all->size[1] = loop_ub;
      emxEnsureCapacity_real_T(dummies_all, c_loop_ub);
      dummies_all_data = dummies_all->data;
      c_loop_ub = b_dummies_all->size[0] * b_dummies_all->size[1];
      for (i = 0; i < c_loop_ub; i++) {
        dummies_all_data[i] = b_dummies_all_data[i];
      }
      c_loop_ub = m_size[0];
      b_loop_ub = m_size[0];
      for (i = 0; i < sizes_idx_1; i++) {
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          input_sizes_idx_1 = b_tmp_data[i];
          if (input_sizes_idx_1 > m_size[1] - 1) {
            rtDynamicBoundsError(input_sizes_idx_1, 0, m_size[1] - 1,
                                 &qc_emlrtBCI);
          }
          varargin_2_data[b_i + b_loop_ub * i] =
              m_data[b_i + m_size[0] * input_sizes_idx_1];
        }
      }
      sizes_idx_0_tmp = ((dummy_eq_size[0] != 0) && (dummy_eq_size[1] != 0));
      if (sizes_idx_0_tmp) {
        sizes_idx_0 = dummy_eq_size[0];
      } else if ((m_size[0] != 0) && (sizes_idx_1 != 0)) {
        sizes_idx_0 = m_size[0];
      } else {
        sizes_idx_0 = dummy_eq_size[0];
        if (m_size[0] > dummy_eq_size[0]) {
          sizes_idx_0 = m_size[0];
        }
      }
      if ((dummy_eq_size[0] != sizes_idx_0) &&
          ((dummy_eq_size[0] != 0) && (dummy_eq_size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((m_size[0] != sizes_idx_0) &&
          ((m_size[0] != 0) && (sizes_idx_1 != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (sizes_idx_0 == 0);
      if (empty_non_axis_sizes || sizes_idx_0_tmp) {
        input_sizes_idx_1 = (signed char)dummy_eq_size[1];
      } else {
        input_sizes_idx_1 = 0;
      }
      if (!empty_non_axis_sizes && ((m_size[0] == 0) || (sizes_idx_1 == 0))) {
        sizes_idx_1 = 0;
      }
      loop_ub = input_sizes_idx_1 + sizes_idx_1;
      c_loop_ub = input_sizes_idx_1;
      for (i = 0; i < c_loop_ub; i++) {
        for (b_i = 0; b_i < sizes_idx_0; b_i++) {
          b_loop_ub = sizes_idx_0 * i;
          b_dummy_eq_data[b_i + b_loop_ub] = dummy_eq_data[b_i + b_loop_ub];
        }
      }
      for (i = 0; i < sizes_idx_1; i++) {
        for (b_i = 0; b_i < sizes_idx_0; b_i++) {
          b_dummy_eq_data[b_i + sizes_idx_0 * (i + input_sizes_idx_1)] =
              varargin_2_data[b_i + sizes_idx_0 * i];
        }
      }
      dummy_eq_size[0] = sizes_idx_0;
      dummy_eq_size[1] = loop_ub;
      c_loop_ub = sizes_idx_0 * loop_ub;
      if (c_loop_ub - 1 >= 0) {
        memcpy(&dummy_eq_data[0], &b_dummy_eq_data[0],
               (unsigned int)c_loop_ub * sizeof(bool));
      }
    }
  }
  emxFree_real_T(&b_dummies_all);
  emxFree_boolean_T(&b_dummies1);
  emxFree_real_T(&varargin_2);
}

/* End of code generation (dummy_setup_fcn.c) */
