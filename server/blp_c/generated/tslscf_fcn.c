/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * tslscf_fcn.c
 *
 * Code generation for function 'tslscf_fcn'
 *
 */

/* Include files */
#include "tslscf_fcn.h"
#include "BLP_gibbs_linear_core.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "colon.h"
#include "diag.h"
#include "eml_mtimes_helper.h"
#include "inv.h"
#include "mldivide.h"
#include "ols_fcn.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_47(emxArray_real_T *in1,
                                const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op_47(emxArray_real_T *in1,
                                const emxArray_real_T *in2)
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
    b_in2_data[i] =
        in2_data[i * stride_0_0 + in2->size[0]] - in1_data[i * stride_1_0];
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

double tslscf_fcn(const emxArray_real_T *y, const emxArray_real_T *x,
                  const emxArray_real_T *z, double i, double h,
                  emxArray_real_T *b1, emxArray_real_T *z11, double l, double k,
                  emxArray_real_T *b, emxArray_real_T *u, emxArray_real_T *se,
                  emxArray_real_T *x_hat)
{
  static rtBoundsCheckInfo g_emlrtBCI = {
      36,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo h_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo i_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo j_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo k_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo l_emlrtBCI = {
      38,          /* lineNo */
      "xj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      40,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      41,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      41,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      40,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      57,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      57,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      59,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      59,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      61,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      61,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      41,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo emlrtDCI = {
      37,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo b_emlrtECI = {
      -1,          /* nDims */
      40,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo c_emlrtECI = {
      -1,          /* nDims */
      41,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo d_emlrtECI = {
      -1,          /* nDims */
      42,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo e_emlrtECI = {
      1,           /* nDims */
      57,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo f_emlrtECI = {
      1,           /* nDims */
      73,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo g_emlrtECI = {
      1,           /* nDims */
      59,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo h_emlrtECI = {
      1,           /* nDims */
      61,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo i_emlrtECI = {
      1,           /* nDims */
      65,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  __m128d r2;
  emxArray_boolean_T *r1;
  emxArray_int32_T *r;
  emxArray_real_T *b_b;
  emxArray_real_T *b_y;
  emxArray_real_T *b_z;
  emxArray_real_T *bs1j;
  emxArray_real_T *bsj;
  emxArray_real_T *c_z;
  emxArray_real_T *zj;
  double dv[2];
  const double *x_data;
  const double *y_data;
  const double *z_data;
  double sigu2;
  double *b1_data;
  double *b_z_data;
  double *bsj_data;
  double *x_hat_data;
  double *z11_data;
  double *zj_data;
  int b_i;
  int c_loop_ub;
  int d_i;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int g_loop_ub;
  int i1;
  int input_sizes_idx_1;
  int j;
  int loop_ub;
  int partialTrueCount;
  int sizes_idx_1;
  int *r4;
  signed char b_sizes_idx_1;
  bool b_empty_non_axis_sizes;
  bool empty_non_axis_sizes;
  bool *r3;
  z11_data = z11->data;
  b1_data = b1->data;
  z_data = z->data;
  x_data = x->data;
  y_data = y->data;
  /*  James Morley */
  /*  Updated 29 September 2026 */
  /*  Calculates 2SLS estimates using control function, residuals, and standard
   * errors */
  /*  */
  /*  INPUTS */
  /*  */
  /* y        LHS variable */
  /* x        RHS variables */
  /* z        Instruments */
  /* k        number of raw instrument columns in z's first block (z(:,1:k)) --
   */
  /*          needed (rather than just l) so that a side's own instrument */
  /*          group and the shared/control block (z(:,k+1:end)) can be told */
  /*          apart when a side has more than one dedicated instrument column */
  /*          (group_size = k/l > 1); with one instrument per side (k==l, */
  /*          the original design), this reduces exactly to the prior */
  /*          hardcoded l==2, one-column-each behavior. */
  /*  */
  /*  OUTPUTS */
  /* b        IV point estimates */
  /* u        residuals based on IV estimates */
  /* sigu2    residual variance */
  /* se       IV SEs */
  /* x_hat    fitted x */
  emxInit_real_T(&zj, 2);
  emxInit_real_T(&bsj, 1);
  emxInit_real_T(&bs1j, 1);
  emxInit_int32_T(&r, 1);
  emxInit_real_T(&b_y, 2);
  x_hat_data = b_y->data;
  emxInit_boolean_T(&r1, 1);
  emxInit_real_T(&b_z, 2);
  emxInit_real_T(&c_z, 2);
  if ((i == 1.0) && (h == 0.0)) {
    int b_loop_ub;
    int c_i;
    dynamic_size_checks(z, z, z->size[0], z->size[0]);
    dynamic_size_checks(z, x, z->size[0], x->size[0]);
    loop_ub = z->size[1];
    b_loop_ub = z->size[0];
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = z->size[1];
    b_z->size[1] = z->size[1];
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    z11_data = b_z->data;
    for (b_i = 0; b_i < loop_ub; b_i++) {
      for (d_i = 0; d_i < loop_ub; d_i++) {
        sigu2 = 0.0;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          sigu2 +=
              z_data[i1 + z->size[0] * d_i] * z_data[i1 + z->size[0] * b_i];
        }
        z11_data[d_i + b_z->size[0] * b_i] = sigu2;
      }
    }
    c_i = x->size[1];
    partialTrueCount = c_z->size[0] * c_z->size[1];
    c_z->size[0] = z->size[1];
    c_z->size[1] = x->size[1];
    emxEnsureCapacity_real_T(c_z, partialTrueCount);
    b_z_data = c_z->data;
    for (b_i = 0; b_i < c_i; b_i++) {
      for (d_i = 0; d_i < loop_ub; d_i++) {
        sigu2 = 0.0;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          sigu2 +=
              z_data[i1 + z->size[0] * d_i] * x_data[i1 + x->size[0] * b_i];
        }
        b_z_data[d_i + c_z->size[0] * b_i] = sigu2;
      }
    }
    mldivide(b_z, c_z, b1);
    b1_data = b1->data;
    if (l > 1.0) {
      double group_size;
      int i2;
      group_size = k / 2.0;
      partialTrueCount = b1->size[0] * b1->size[1];
      b1->size[0] = z->size[1];
      b1->size[1] = 2;
      emxEnsureCapacity_real_T(b1, partialTrueCount);
      b1_data = b1->data;
      for (b_i = 0; b_i < 2; b_i++) {
        for (d_i = 0; d_i < loop_ub; d_i++) {
          b1_data[d_i + b1->size[0] * b_i] = 0.0;
        }
      }
      if (k + 1.0 > z->size[1]) {
        i2 = 0;
        partialTrueCount = 0;
      } else {
        if ((int)(k + 1.0) > z->size[1]) {
          rtDynamicBoundsError(3, 1, z->size[1], &w_emlrtBCI);
        }
        i2 = (int)(k + 1.0) - 1;
        partialTrueCount = z->size[1];
      }
      e_loop_ub = partialTrueCount - i2;
      g_loop_ub = x->size[0];
      for (j = 0; j < 2; j++) {
        double c_b;
        int tmp_data[2];
        sigu2 = (((double)j + 1.0) - 1.0) * group_size + 1.0;
        c_b = ((double)j + 1.0) * group_size;
        if (c_b < sigu2) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else if (floor(sigu2) == sigu2) {
          partialTrueCount = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          input_sizes_idx_1 = (int)(c_b - sigu2);
          b_y->size[1] = input_sizes_idx_1 + 1;
          emxEnsureCapacity_real_T(b_y, partialTrueCount);
          x_hat_data = b_y->data;
          c_loop_ub = ((input_sizes_idx_1 + 1) / 2) << 1;
          sizes_idx_1 = c_loop_ub - 2;
          if (sizes_idx_1 >= 0) {
            dv[0] = 0.0;
            dv[1] = 1.0;
            r2 = _mm_loadu_pd(&dv[0]);
          }
          for (i1 = 0; i1 <= sizes_idx_1; i1 += 2) {
            _mm_storeu_pd(&x_hat_data[0], _mm_add_pd(_mm_set1_pd(sigu2), r2));
          }
          for (i1 = c_loop_ub; i1 <= input_sizes_idx_1; i1++) {
            x_hat_data[i1] = sigu2 + (double)i1;
          }
        } else {
          eml_float_colon(sigu2, c_b, b_y);
          x_hat_data = b_y->data;
        }
        /* side j's own group of instrument columns */
        if (j + 1 > c_i) {
          rtDynamicBoundsError(j + 1, 1, c_i, &g_emlrtBCI);
        }
        partialTrueCount = c_z->size[0] * c_z->size[1];
        c_z->size[0] = b_loop_ub;
        d_loop_ub = b_y->size[1];
        c_z->size[1] = b_y->size[1];
        emxEnsureCapacity_real_T(c_z, partialTrueCount);
        b_z_data = c_z->data;
        for (b_i = 0; b_i < d_loop_ub; b_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            if (x_hat_data[b_i] != (int)floor(x_hat_data[b_i])) {
              rtIntegerError(x_hat_data[b_i], &emlrtDCI);
            }
            partialTrueCount = (int)x_hat_data[b_i];
            if ((partialTrueCount < 1) || (partialTrueCount > loop_ub)) {
              rtDynamicBoundsError(partialTrueCount, 1, loop_ub, &h_emlrtBCI);
            }
            b_z_data[d_i + c_z->size[0] * b_i] =
                z_data[d_i + z->size[0] * (partialTrueCount - 1)];
          }
        }
        empty_non_axis_sizes = ((b_loop_ub != 0) && (b_y->size[1] != 0));
        b_empty_non_axis_sizes = (b_loop_ub == 0);
        if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
          c_loop_ub = b_y->size[1];
        } else {
          c_loop_ub = 0;
        }
        if (b_empty_non_axis_sizes || ((b_loop_ub != 0) && (e_loop_ub != 0))) {
          sizes_idx_1 = e_loop_ub;
        } else {
          sizes_idx_1 = 0;
        }
        partialTrueCount = b_z->size[0] * b_z->size[1];
        b_z->size[0] = b_loop_ub;
        b_z->size[1] = e_loop_ub;
        emxEnsureCapacity_real_T(b_z, partialTrueCount);
        z11_data = b_z->data;
        for (i1 = 0; i1 < e_loop_ub; i1++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            z11_data[b_i + b_z->size[0] * i1] =
                z_data[b_i + z->size[0] * (i2 + i1)];
          }
        }
        input_sizes_idx_1 = zj->size[0] * zj->size[1];
        zj->size[0] = b_loop_ub;
        f_loop_ub = c_loop_ub + sizes_idx_1;
        zj->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(zj, input_sizes_idx_1);
        zj_data = zj->data;
        for (i1 = 0; i1 < c_loop_ub; i1++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            zj_data[b_i + zj->size[0] * i1] = b_z_data[b_i + b_loop_ub * i1];
          }
        }
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          for (b_i = 0; b_i < b_loop_ub; b_i++) {
            zj_data[b_i + zj->size[0] * (i1 + c_loop_ub)] =
                z11_data[b_i + b_loop_ub * i1];
          }
        }
        /* this side's own instruments plus the shared/control columns,
         * excluding the other sides' instrument groups */
        partialTrueCount = r1->size[0];
        r1->size[0] = g_loop_ub;
        emxEnsureCapacity_boolean_T(r1, partialTrueCount);
        r3 = r1->data;
        for (b_i = 0; b_i < g_loop_ub; b_i++) {
          r3[b_i] = (x_data[b_i + x->size[0] * j] != 0.0);
        }
        input_sizes_idx_1 = 0;
        for (b_i = 0; b_i < g_loop_ub; b_i++) {
          if (r3[b_i]) {
            input_sizes_idx_1++;
          }
        }
        partialTrueCount = r->size[0];
        r->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_int32_T(r, partialTrueCount);
        r4 = r->data;
        partialTrueCount = 0;
        for (d_i = 0; d_i < g_loop_ub; d_i++) {
          if (r3[d_i]) {
            r4[partialTrueCount] = d_i;
            partialTrueCount++;
          }
        }
        input_sizes_idx_1 = r->size[0];
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &i_emlrtBCI);
          }
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &j_emlrtBCI);
          }
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &k_emlrtBCI);
          }
        }
        c_loop_ub = b_z->size[0] * b_z->size[1];
        b_z->size[0] = r->size[0];
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, c_loop_ub);
        z11_data = b_z->data;
        c_loop_ub = c_z->size[0] * c_z->size[1];
        c_z->size[0] = r->size[0];
        c_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(c_z, c_loop_ub);
        b_z_data = c_z->data;
        for (b_i = 0; b_i < f_loop_ub; b_i++) {
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            z11_data[i1 + b_z->size[0] * b_i] =
                zj_data[r4[i1] + zj->size[0] * b_i];
          }
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            b_z_data[i1 + c_z->size[0] * b_i] =
                zj_data[r4[i1] + zj->size[0] * b_i];
          }
        }
        dynamic_size_checks(b_z, c_z, r->size[0], r->size[0]);
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > x->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, x->size[0] - 1, &l_emlrtBCI);
          }
        }
        c_loop_ub = b_z->size[0] * b_z->size[1];
        b_z->size[0] = r->size[0];
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, c_loop_ub);
        z11_data = b_z->data;
        for (i1 = 0; i1 < f_loop_ub; i1++) {
          for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
            z11_data[b_i + b_z->size[0] * i1] =
                zj_data[r4[b_i] + zj->size[0] * i1];
          }
        }
        c_loop_ub = bsj->size[0];
        bsj->size[0] = r->size[0];
        emxEnsureCapacity_real_T(bsj, c_loop_ub);
        bsj_data = bsj->data;
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          bsj_data[i1] = x_data[r4[i1] + x->size[0] * j];
        }
        b_dynamic_size_checks(b_z, bsj, r->size[0], r->size[0]);
        c_loop_ub = bsj->size[0];
        bsj->size[0] = f_loop_ub;
        emxEnsureCapacity_real_T(bsj, c_loop_ub);
        bsj_data = bsj->data;
        for (i1 = 0; i1 < f_loop_ub; i1++) {
          bsj_data[i1] = 0.0;
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          sigu2 = x_data[r4[i1] + x->size[0] * j];
          for (b_i = 0; b_i < f_loop_ub; b_i++) {
            bsj_data[b_i] += zj_data[r4[i1] + zj->size[0] * b_i] * sigu2;
          }
        }
        c_loop_ub = b_z->size[0] * b_z->size[1];
        b_z->size[0] = f_loop_ub;
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, c_loop_ub);
        z11_data = b_z->data;
        for (d_i = 0; d_i < f_loop_ub; d_i++) {
          for (i1 = 0; i1 < f_loop_ub; i1++) {
            z11_data[i1 + b_z->size[0] * d_i] = 0.0;
          }
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            sigu2 = zj_data[r4[i1] + zj->size[0] * d_i];
            for (b_i = 0; b_i < f_loop_ub; b_i++) {
              z11_data[b_i + b_z->size[0] * d_i] +=
                  zj_data[r4[i1] + zj->size[0] * b_i] * sigu2;
            }
          }
        }
        b_mldivide(b_z, bsj);
        bsj_data = bsj->data;
        partialTrueCount = bs1j->size[0];
        bs1j->size[0] = loop_ub;
        emxEnsureCapacity_real_T(bs1j, partialTrueCount);
        z11_data = bs1j->data;
        for (b_i = 0; b_i < loop_ub; b_i++) {
          z11_data[b_i] = 0.0;
        }
        if (group_size < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (bsj->size[0] < 1) {
            rtDynamicBoundsError(1, 1, bsj->size[0], &p_emlrtBCI);
          }
          input_sizes_idx_1 = 1;
        }
        for (i1 = 0; i1 < d_loop_ub; i1++) {
          c_loop_ub = (int)x_hat_data[i1];
          if ((c_loop_ub < 1) || (c_loop_ub > loop_ub)) {
            rtDynamicBoundsError(c_loop_ub, 1, loop_ub, &m_emlrtBCI);
          }
          tmp_data[i1] = c_loop_ub;
        }
        if (b_y->size[1] != input_sizes_idx_1) {
          rtSizeEq1DError(b_y->size[1], input_sizes_idx_1, &b_emlrtECI);
        }
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          z11_data[tmp_data[0] - 1] = bsj_data[0];
        }
        if (group_size + 1.0 > bsj->size[0]) {
          sizes_idx_1 = 0;
          input_sizes_idx_1 = 0;
        } else {
          if (group_size + 1.0 != floor(group_size + 1.0)) {
            rtIntegerError(group_size + 1.0, &b_emlrtDCI);
          }
          if (bsj->size[0] < 2) {
            rtDynamicBoundsError(2, 1, bsj->size[0], &o_emlrtBCI);
          }
          sizes_idx_1 = 1;
          input_sizes_idx_1 = bsj->size[0];
        }
        if (k + 1.0 > bs1j->size[0]) {
          f_loop_ub = 0;
          c_loop_ub = 0;
        } else {
          if ((int)(k + 1.0) > loop_ub) {
            rtDynamicBoundsError(3, 1, loop_ub, &n_emlrtBCI);
          }
          f_loop_ub = (int)(k + 1.0) - 1;
          c_loop_ub = loop_ub;
        }
        partialTrueCount = c_loop_ub - f_loop_ub;
        input_sizes_idx_1 -= sizes_idx_1;
        if (partialTrueCount != input_sizes_idx_1) {
          rtSizeEq1DError(partialTrueCount, input_sizes_idx_1, &c_emlrtECI);
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          z11_data[f_loop_ub + i1] = bsj_data[sizes_idx_1 + i1];
        }
        rtSubAssignSizeCheck(&loop_ub, 1, &bs1j->size[0], 1, &d_emlrtECI);
        for (b_i = 0; b_i < loop_ub; b_i++) {
          b1_data[b_i + b1->size[0] * j] = z11_data[b_i];
        }
      }
    }
    partialTrueCount = z11->size[0] * z11->size[1];
    z11->size[0] = z->size[0];
    z11->size[1] = z->size[1];
    emxEnsureCapacity_real_T(z11, partialTrueCount);
    z11_data = z11->data;
    partialTrueCount = z->size[0] * z->size[1];
    for (b_i = 0; b_i < partialTrueCount; b_i++) {
      z11_data[b_i] = z_data[b_i];
    }
  }
  emxFree_boolean_T(&r1);
  emxFree_real_T(&b_y);
  emxFree_int32_T(&r);
  /* MATLAB Coder: v grows by columns below (no effect in MATLAB) */
  emxInit_real_T(&b_b, 2);
  if (l == 1.0) {
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &q_emlrtBCI);
    }
    partialTrueCount = b1->size[1];
    if (partialTrueCount < 1) {
      rtDynamicBoundsError(1, 1, partialTrueCount, &r_emlrtBCI);
    }
    c_loop_ub = b1->size[0];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      bsj_data[b_i] = b1_data[b_i];
    }
    b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
    input_sizes_idx_1 = z11->size[0];
    sizes_idx_1 = z11->size[1];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
      bsj_data[b_i] = 0.0;
    }
    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      sigu2 = b1_data[b_i];
      partialTrueCount = (input_sizes_idx_1 / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (d_i = 0; d_i <= c_loop_ub; d_i += 2) {
        r2 = _mm_loadu_pd(&z11_data[d_i + z11->size[0] * b_i]);
        _mm_storeu_pd(&bsj_data[d_i],
                      _mm_add_pd(_mm_loadu_pd(&bsj_data[d_i]),
                                 _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
      }
      for (d_i = partialTrueCount; d_i < input_sizes_idx_1; d_i++) {
        bsj_data[d_i] += z11_data[d_i + z11->size[0] * b_i] * sigu2;
      }
    }
    input_sizes_idx_1 = x->size[0];
    if ((x->size[0] != bsj->size[0]) &&
        ((x->size[0] != 1) && (bsj->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(x->size[0], bsj->size[0], &e_emlrtECI);
    }
    if (x->size[0] == bsj->size[0]) {
      partialTrueCount = bsj->size[0];
      bsj->size[0] = x->size[0];
      emxEnsureCapacity_real_T(bsj, partialTrueCount);
      bsj_data = bsj->data;
      partialTrueCount = (x->size[0] / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (b_i = 0; b_i <= c_loop_ub; b_i += 2) {
        _mm_storeu_pd(&bsj_data[b_i], _mm_sub_pd(_mm_loadu_pd(&x_data[b_i]),
                                                 _mm_loadu_pd(&bsj_data[b_i])));
      }
      for (b_i = partialTrueCount; b_i < input_sizes_idx_1; b_i++) {
        bsj_data[b_i] = x_data[b_i] - bsj_data[b_i];
      }
    } else {
      b_minus(bsj, x);
      bsj_data = bsj->data;
    }
    c_loop_ub = bsj->size[0];
    partialTrueCount = zj->size[0] * zj->size[1];
    zj->size[0] = bsj->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, partialTrueCount);
    zj_data = zj->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      zj_data[b_i] = bsj_data[b_i];
    }
  } else {
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &s_emlrtBCI);
    }
    input_sizes_idx_1 = b1->size[1];
    if (input_sizes_idx_1 < 1) {
      rtDynamicBoundsError(1, 1, input_sizes_idx_1, &t_emlrtBCI);
    }
    sizes_idx_1 = b1->size[0];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = sizes_idx_1;
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      bsj_data[b_i] = b1_data[b_i];
    }
    b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
    d_loop_ub = z11->size[0];
    e_loop_ub = z11->size[1];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < d_loop_ub; b_i++) {
      bsj_data[b_i] = 0.0;
    }
    for (b_i = 0; b_i < e_loop_ub; b_i++) {
      sigu2 = b1_data[b_i];
      partialTrueCount = (d_loop_ub / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (d_i = 0; d_i <= c_loop_ub; d_i += 2) {
        r2 = _mm_loadu_pd(&z11_data[d_i + z11->size[0] * b_i]);
        _mm_storeu_pd(&bsj_data[d_i],
                      _mm_add_pd(_mm_loadu_pd(&bsj_data[d_i]),
                                 _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
      }
      for (d_i = partialTrueCount; d_i < d_loop_ub; d_i++) {
        bsj_data[d_i] += z11_data[d_i + z11->size[0] * b_i] * sigu2;
      }
    }
    f_loop_ub = x->size[0];
    if ((x->size[0] != bsj->size[0]) &&
        ((x->size[0] != 1) && (bsj->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(x->size[0], bsj->size[0], &g_emlrtECI);
    }
    if (x->size[0] == bsj->size[0]) {
      partialTrueCount = bsj->size[0];
      bsj->size[0] = x->size[0];
      emxEnsureCapacity_real_T(bsj, partialTrueCount);
      bsj_data = bsj->data;
      partialTrueCount = (x->size[0] / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (b_i = 0; b_i <= c_loop_ub; b_i += 2) {
        _mm_storeu_pd(&bsj_data[b_i], _mm_sub_pd(_mm_loadu_pd(&x_data[b_i]),
                                                 _mm_loadu_pd(&bsj_data[b_i])));
      }
      for (b_i = partialTrueCount; b_i < f_loop_ub; b_i++) {
        bsj_data[b_i] = x_data[b_i] - bsj_data[b_i];
      }
    } else {
      b_minus(bsj, x);
      bsj_data = bsj->data;
    }
    g_loop_ub = bsj->size[0];
    partialTrueCount = zj->size[0] * zj->size[1];
    zj->size[0] = bsj->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, partialTrueCount);
    zj_data = zj->data;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      zj_data[b_i] = bsj_data[b_i];
    }
    if (x->size[1] < 2) {
      rtDynamicBoundsError(2, 1, x->size[1], &u_emlrtBCI);
    }
    if (input_sizes_idx_1 < 2) {
      rtDynamicBoundsError(2, 1, 1, &v_emlrtBCI);
    }
    partialTrueCount = bsj->size[0];
    bsj->size[0] = sizes_idx_1;
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      bsj_data[b_i] = b1_data[b_i + b1->size[0]];
    }
    b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
    partialTrueCount = bsj->size[0];
    bsj->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (b_i = 0; b_i < d_loop_ub; b_i++) {
      bsj_data[b_i] = 0.0;
    }
    for (b_i = 0; b_i < e_loop_ub; b_i++) {
      sigu2 = b1_data[b_i + b1->size[0]];
      partialTrueCount = (d_loop_ub / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (d_i = 0; d_i <= c_loop_ub; d_i += 2) {
        r2 = _mm_loadu_pd(&z11_data[d_i + z11->size[0] * b_i]);
        _mm_storeu_pd(&bsj_data[d_i],
                      _mm_add_pd(_mm_loadu_pd(&bsj_data[d_i]),
                                 _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
      }
      for (d_i = partialTrueCount; d_i < d_loop_ub; d_i++) {
        bsj_data[d_i] += z11_data[d_i + z11->size[0] * b_i] * sigu2;
      }
    }
    if ((x->size[0] != bsj->size[0]) &&
        ((x->size[0] != 1) && (bsj->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(x->size[0], bsj->size[0], &h_emlrtECI);
    }
    if (x->size[0] == bsj->size[0]) {
      partialTrueCount = bsj->size[0];
      bsj->size[0] = x->size[0];
      emxEnsureCapacity_real_T(bsj, partialTrueCount);
      bsj_data = bsj->data;
      partialTrueCount = (x->size[0] / 2) << 1;
      c_loop_ub = partialTrueCount - 2;
      for (b_i = 0; b_i <= c_loop_ub; b_i += 2) {
        _mm_storeu_pd(&bsj_data[b_i],
                      _mm_sub_pd(_mm_loadu_pd(&x_data[b_i + x->size[0]]),
                                 _mm_loadu_pd(&bsj_data[b_i])));
      }
      for (b_i = partialTrueCount; b_i < f_loop_ub; b_i++) {
        bsj_data[b_i] = x_data[b_i + x->size[0]] - bsj_data[b_i];
      }
    } else {
      binary_expand_op_47(bsj, x);
      bsj_data = bsj->data;
    }
    partialTrueCount = b_b->size[0] * b_b->size[1];
    b_b->size[0] = g_loop_ub;
    b_b->size[1] = 1;
    emxEnsureCapacity_real_T(b_b, partialTrueCount);
    b1_data = b_b->data;
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = g_loop_ub;
    b_z->size[1] = 1;
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    z11_data = b_z->data;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      b1_data[b_i] = zj_data[b_i];
      z11_data[b_i] = zj_data[b_i];
    }
    dynamic_size_checks(b_z, b_b, zj->size[0], zj->size[0]);
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = g_loop_ub;
    b_z->size[1] = 1;
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    z11_data = b_z->data;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      z11_data[b_i] = zj_data[b_i];
    }
    b_dynamic_size_checks(b_z, bsj, zj->size[0], bsj->size[0]);
    partialTrueCount = bs1j->size[0];
    bs1j->size[0] = 1;
    emxEnsureCapacity_real_T(bs1j, partialTrueCount);
    z11_data = bs1j->data;
    sigu2 = 0.0;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      sigu2 += zj_data[b_i] * bsj_data[b_i];
    }
    z11_data[0] = sigu2;
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = 1;
    b_z->size[1] = 1;
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    z11_data = b_z->data;
    sigu2 = 0.0;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      sigu2 += zj_data[b_i] * b1_data[b_i];
    }
    z11_data[0] = sigu2;
    b_mldivide(b_z, bs1j);
    z11_data = bs1j->data;
    partialTrueCount = c_z->size[0] * c_z->size[1];
    c_z->size[0] = g_loop_ub;
    c_z->size[1] = 1;
    emxEnsureCapacity_real_T(c_z, partialTrueCount);
    b_z_data = c_z->data;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      b_z_data[b_i] = zj_data[b_i];
    }
    b_dynamic_size_checks(c_z, bs1j, 1, 1);
    emxInit_real_T(&z11, 1);
    partialTrueCount = z11->size[0];
    z11->size[0] = g_loop_ub;
    emxEnsureCapacity_real_T(z11, partialTrueCount);
    b1_data = z11->data;
    for (b_i = 0; b_i < g_loop_ub; b_i++) {
      b1_data[b_i] = 0.0;
    }
    sigu2 = z11_data[0];
    partialTrueCount = (g_loop_ub / 2) << 1;
    c_loop_ub = partialTrueCount - 2;
    for (b_i = 0; b_i <= c_loop_ub; b_i += 2) {
      _mm_storeu_pd(&b1_data[b_i],
                    _mm_add_pd(_mm_loadu_pd(&b1_data[b_i]),
                               _mm_mul_pd(_mm_loadu_pd(&b_z_data[b_i]),
                                          _mm_set1_pd(sigu2))));
    }
    for (b_i = partialTrueCount; b_i < g_loop_ub; b_i++) {
      b1_data[b_i] += b_z_data[b_i] * sigu2;
    }
    c_loop_ub = z11->size[0];
    partialTrueCount = bs1j->size[0];
    bs1j->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bs1j, partialTrueCount);
    z11_data = bs1j->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      z11_data[b_i] = b1_data[b_i];
    }
    partialTrueCount = bsj->size[0];
    if ((bsj->size[0] != z11->size[0]) &&
        ((bsj->size[0] != 1) && (z11->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(bsj->size[0], z11->size[0], &i_emlrtECI);
    }
    emxFree_real_T(&z11);
    if (bsj->size[0] == bs1j->size[0]) {
      c_loop_ub = (bsj->size[0] / 2) << 1;
      input_sizes_idx_1 = c_loop_ub - 2;
      for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
        _mm_storeu_pd(&bsj_data[b_i], _mm_sub_pd(_mm_loadu_pd(&bsj_data[b_i]),
                                                 _mm_loadu_pd(&z11_data[b_i])));
      }
      for (b_i = c_loop_ub; b_i < partialTrueCount; b_i++) {
        bsj_data[b_i] -= z11_data[b_i];
      }
    } else {
      d_minus(bsj, bs1j);
      bsj_data = bsj->data;
    }
    if (zj->size[0] == 0) {
      if (bsj->size[0] != 0) {
        g_loop_ub = bsj->size[0];
      } else {
        g_loop_ub = 0;
      }
    }
    if ((zj->size[0] != g_loop_ub) && (zj->size[0] != 0)) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    if ((bsj->size[0] != g_loop_ub) && (bsj->size[0] != 0)) {
      b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
    }
    empty_non_axis_sizes = (g_loop_ub == 0);
    if (empty_non_axis_sizes || (zj->size[0] != 0)) {
      b_sizes_idx_1 = 1;
    } else {
      b_sizes_idx_1 = 0;
    }
    if (empty_non_axis_sizes || (bsj->size[0] != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = g_loop_ub;
    c_loop_ub = b_sizes_idx_1 + sizes_idx_1;
    b_z->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    z11_data = b_z->data;
    partialTrueCount = b_sizes_idx_1;
    for (b_i = 0; b_i < partialTrueCount; b_i++) {
      for (d_i = 0; d_i < g_loop_ub; d_i++) {
        z11_data[d_i] = zj_data[d_i];
      }
    }
    for (b_i = 0; b_i < sizes_idx_1; b_i++) {
      for (d_i = 0; d_i < g_loop_ub; d_i++) {
        z11_data[d_i + b_z->size[0] * b_sizes_idx_1] = bsj_data[d_i];
      }
    }
    partialTrueCount = zj->size[0] * zj->size[1];
    zj->size[0] = b_z->size[0];
    zj->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(zj, partialTrueCount);
    zj_data = zj->data;
    partialTrueCount = b_z->size[0] * b_z->size[1];
    for (b_i = 0; b_i < partialTrueCount; b_i++) {
      zj_data[b_i] = z11_data[b_i];
    }
  }
  emxFree_real_T(&b_z);
  emxFree_real_T(&bs1j);
  emxFree_real_T(&bsj);
  empty_non_axis_sizes = ((x->size[0] != 0) && (x->size[1] != 0));
  if (empty_non_axis_sizes) {
    c_loop_ub = x->size[0];
  } else if ((zj->size[0] != 0) && (zj->size[1] != 0)) {
    c_loop_ub = zj->size[0];
  } else {
    c_loop_ub = x->size[0];
    if (zj->size[0] > x->size[0]) {
      c_loop_ub = zj->size[0];
    }
  }
  if ((x->size[0] != c_loop_ub) && ((x->size[0] != 0) && (x->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((zj->size[0] != c_loop_ub) &&
      ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    b_rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  b_empty_non_axis_sizes = (c_loop_ub == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_1 = x->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes || ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    b_sizes_idx_1 = (signed char)zj->size[1];
  } else {
    b_sizes_idx_1 = 0;
  }
  partialTrueCount = x_hat->size[0] * x_hat->size[1];
  x_hat->size[0] = c_loop_ub;
  sizes_idx_1 = input_sizes_idx_1 + b_sizes_idx_1;
  x_hat->size[1] = sizes_idx_1;
  emxEnsureCapacity_real_T(x_hat, partialTrueCount);
  x_hat_data = x_hat->data;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (d_i = 0; d_i < c_loop_ub; d_i++) {
      x_hat_data[d_i + x_hat->size[0] * b_i] = x_data[d_i + c_loop_ub * b_i];
    }
  }
  partialTrueCount = b_sizes_idx_1;
  for (b_i = 0; b_i < partialTrueCount; b_i++) {
    for (d_i = 0; d_i < c_loop_ub; d_i++) {
      x_hat_data[d_i + x_hat->size[0] * (b_i + input_sizes_idx_1)] =
          zj_data[d_i + c_loop_ub * b_i];
    }
  }
  emxFree_real_T(&zj);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  input_sizes_idx_1 = x_hat->size[0];
  partialTrueCount = c_z->size[0] * c_z->size[1];
  c_z->size[0] = sizes_idx_1;
  c_z->size[1] = sizes_idx_1;
  emxEnsureCapacity_real_T(c_z, partialTrueCount);
  b_z_data = c_z->data;
  for (b_i = 0; b_i < sizes_idx_1; b_i++) {
    for (d_i = 0; d_i < sizes_idx_1; d_i++) {
      sigu2 = 0.0;
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        sigu2 += x_hat_data[i1 + x_hat->size[0] * d_i] *
                 x_hat_data[i1 + x_hat->size[0] * b_i];
      }
      b_z_data[d_i + c_z->size[0] * b_i] = sigu2;
    }
  }
  b_dynamic_size_checks(x_hat, y, x_hat->size[0], y->size[0]);
  partialTrueCount = b->size[0];
  b->size[0] = sizes_idx_1;
  emxEnsureCapacity_real_T(b, partialTrueCount);
  z11_data = b->data;
  for (b_i = 0; b_i < sizes_idx_1; b_i++) {
    sigu2 = 0.0;
    for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
      sigu2 += x_hat_data[d_i + x_hat->size[0] * b_i] * y_data[d_i];
    }
    z11_data[b_i] = sigu2;
  }
  b_mldivide(c_z, b);
  z11_data = b->data;
  b_dynamic_size_checks(x_hat, b, x_hat->size[1], b->size[0]);
  partialTrueCount = u->size[0];
  u->size[0] = x_hat->size[0];
  emxEnsureCapacity_real_T(u, partialTrueCount);
  b1_data = u->data;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    b1_data[b_i] = 0.0;
  }
  for (b_i = 0; b_i < sizes_idx_1; b_i++) {
    sigu2 = z11_data[b_i];
    partialTrueCount = (input_sizes_idx_1 / 2) << 1;
    c_loop_ub = partialTrueCount - 2;
    for (d_i = 0; d_i <= c_loop_ub; d_i += 2) {
      r2 = _mm_loadu_pd(&x_hat_data[d_i + x_hat->size[0] * b_i]);
      _mm_storeu_pd(&b1_data[d_i],
                    _mm_add_pd(_mm_loadu_pd(&b1_data[d_i]),
                               _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
    }
    for (d_i = partialTrueCount; d_i < input_sizes_idx_1; d_i++) {
      b1_data[d_i] += x_hat_data[d_i + x_hat->size[0] * b_i] * sigu2;
    }
  }
  input_sizes_idx_1 = y->size[0];
  if ((y->size[0] != u->size[0]) && ((y->size[0] != 1) && (u->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], u->size[0], &f_emlrtECI);
  }
  if (y->size[0] == u->size[0]) {
    partialTrueCount = u->size[0];
    u->size[0] = y->size[0];
    emxEnsureCapacity_real_T(u, partialTrueCount);
    b1_data = u->data;
    partialTrueCount = (y->size[0] / 2) << 1;
    c_loop_ub = partialTrueCount - 2;
    for (b_i = 0; b_i <= c_loop_ub; b_i += 2) {
      _mm_storeu_pd(&b1_data[b_i], _mm_sub_pd(_mm_loadu_pd(&y_data[b_i]),
                                              _mm_loadu_pd(&b1_data[b_i])));
    }
    for (b_i = partialTrueCount; b_i < input_sizes_idx_1; b_i++) {
      b1_data[b_i] = y_data[b_i] - b1_data[b_i];
    }
  } else {
    b_minus(u, y);
    b1_data = u->data;
  }
  c_dynamic_size_checks(u, u, u->size[0], u->size[0]);
  partialTrueCount = u->size[0];
  sigu2 = 0.0;
  for (b_i = 0; b_i < partialTrueCount; b_i++) {
    sigu2 += b1_data[b_i] * b1_data[b_i];
  }
  sigu2 /= (double)(u->size[0] - b->size[0]);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  inv(c_z, b_b);
  b1_data = b_b->data;
  partialTrueCount = c_z->size[0] * c_z->size[1];
  c_z->size[0] = b_b->size[0];
  c_z->size[1] = b_b->size[1];
  emxEnsureCapacity_real_T(c_z, partialTrueCount);
  b_z_data = c_z->data;
  partialTrueCount = b_b->size[0] * b_b->size[1];
  c_loop_ub = (partialTrueCount / 2) << 1;
  input_sizes_idx_1 = c_loop_ub - 2;
  for (b_i = 0; b_i <= input_sizes_idx_1; b_i += 2) {
    _mm_storeu_pd(&b_z_data[b_i],
                  _mm_mul_pd(_mm_set1_pd(sigu2), _mm_loadu_pd(&b1_data[b_i])));
  }
  for (b_i = c_loop_ub; b_i < partialTrueCount; b_i++) {
    b_z_data[b_i] = sigu2 * b1_data[b_i];
  }
  emxFree_real_T(&b_b);
  diag(c_z, se);
  emxFree_real_T(&c_z);
  c_sqrt(se);
  return sigu2;
}

/* End of code generation (tslscf_fcn.c) */
