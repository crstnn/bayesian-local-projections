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
static void binary_expand_op_56(emxArray_real_T *in1,
                                const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op_56(emxArray_real_T *in1,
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
  static rtBoundsCheckInfo ab_emlrtBCI = {
      59,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo bb_emlrtBCI = {
      61,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo cb_emlrtBCI = {
      61,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo db_emlrtBCI = {
      62,          /* lineNo */
      "v",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo eb_emlrtBCI = {
      65,          /* lineNo */
      "v",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo fb_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo m_emlrtBCI = {
      36,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo n_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo o_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo p_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo q_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo r_emlrtBCI = {
      38,          /* lineNo */
      "xj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo s_emlrtBCI = {
      40,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo t_emlrtBCI = {
      41,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo u_emlrtBCI = {
      41,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo v_emlrtBCI = {
      40,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo w_emlrtBCI = {
      57,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo x_emlrtBCI = {
      57,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo y_emlrtBCI = {
      59,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo b_emlrtDCI = {
      37,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo c_emlrtDCI = {
      41,          /* lineNo */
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
  emxArray_real_T *varargin_1;
  emxArray_real_T *zj;
  double dv[2];
  const double *x_data;
  const double *y_data;
  const double *z_data;
  double sigu2;
  double *b1_data;
  double *b_data;
  double *b_z_data;
  double *bs1j_data;
  double *bsj_data;
  double *z11_data;
  double *zj_data;
  int b_i;
  int b_loop_ub;
  int b_sizes_idx_1;
  int c_i;
  int c_loop_ub;
  int d_i;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int i1;
  int i2;
  int input_sizes_idx_1;
  int j;
  int loop_ub;
  int partialTrueCount;
  int sizes_idx_1;
  int *r4;
  bool d_b;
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
  b_data = b_y->data;
  emxInit_boolean_T(&r1, 1);
  emxInit_real_T(&b_z, 2);
  emxInit_real_T(&c_z, 2);
  if ((i == 1.0) && (h == 0.0)) {
    dynamic_size_checks(z, z, z->size[0], z->size[0]);
    dynamic_size_checks(z, x, z->size[0], x->size[0]);
    loop_ub = z->size[1];
    b_loop_ub = z->size[0];
    partialTrueCount = b_z->size[0] * b_z->size[1];
    b_z->size[0] = z->size[1];
    b_z->size[1] = z->size[1];
    emxEnsureCapacity_real_T(b_z, partialTrueCount);
    bs1j_data = b_z->data;
    for (c_i = 0; c_i < loop_ub; c_i++) {
      for (d_i = 0; d_i < loop_ub; d_i++) {
        sigu2 = 0.0;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          sigu2 +=
              z_data[i1 + z->size[0] * d_i] * z_data[i1 + z->size[0] * c_i];
        }
        bs1j_data[d_i + b_z->size[0] * c_i] = sigu2;
      }
    }
    b_i = x->size[1];
    partialTrueCount = c_z->size[0] * c_z->size[1];
    c_z->size[0] = z->size[1];
    c_z->size[1] = x->size[1];
    emxEnsureCapacity_real_T(c_z, partialTrueCount);
    b_z_data = c_z->data;
    for (c_i = 0; c_i < b_i; c_i++) {
      for (d_i = 0; d_i < loop_ub; d_i++) {
        sigu2 = 0.0;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          sigu2 +=
              z_data[i1 + z->size[0] * d_i] * x_data[i1 + x->size[0] * c_i];
        }
        b_z_data[d_i + c_z->size[0] * c_i] = sigu2;
      }
    }
    mldivide(b_z, c_z, b1);
    b1_data = b1->data;
    if (l > 1.0) {
      double group_size;
      group_size = k / 2.0;
      partialTrueCount = b1->size[0] * b1->size[1];
      b1->size[0] = z->size[1];
      b1->size[1] = 2;
      emxEnsureCapacity_real_T(b1, partialTrueCount);
      b1_data = b1->data;
      for (c_i = 0; c_i < 2; c_i++) {
        for (d_i = 0; d_i < loop_ub; d_i++) {
          b1_data[d_i + b1->size[0] * c_i] = 0.0;
        }
      }
      if (k + 1.0 > z->size[1]) {
        i2 = 0;
        partialTrueCount = 0;
      } else {
        if ((int)(k + 1.0) > z->size[1]) {
          rtDynamicBoundsError((int)(k + 1.0), 1, z->size[1], &fb_emlrtBCI);
        }
        i2 = (int)(k + 1.0) - 1;
        partialTrueCount = z->size[1];
      }
      d_loop_ub = partialTrueCount - i2;
      c_loop_ub = x->size[0];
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
          b_sizes_idx_1 = (int)(c_b - sigu2);
          b_y->size[1] = b_sizes_idx_1 + 1;
          emxEnsureCapacity_real_T(b_y, partialTrueCount);
          b_data = b_y->data;
          sizes_idx_1 = ((b_sizes_idx_1 + 1) / 2) << 1;
          input_sizes_idx_1 = sizes_idx_1 - 2;
          if (input_sizes_idx_1 >= 0) {
            dv[0] = 0.0;
            dv[1] = 1.0;
            r2 = _mm_loadu_pd(&dv[0]);
          }
          for (i1 = 0; i1 <= input_sizes_idx_1; i1 += 2) {
            _mm_storeu_pd(&b_data[0], _mm_add_pd(_mm_set1_pd(sigu2), r2));
          }
          for (i1 = sizes_idx_1; i1 <= b_sizes_idx_1; i1++) {
            b_data[i1] = sigu2 + (double)i1;
          }
        } else {
          eml_float_colon(sigu2, c_b, b_y);
          b_data = b_y->data;
        }
        /* side j's own group of instrument columns */
        if (j + 1 > b_i) {
          rtDynamicBoundsError(j + 1, 1, b_i, &m_emlrtBCI);
        }
        partialTrueCount = c_z->size[0] * c_z->size[1];
        c_z->size[0] = b_loop_ub;
        e_loop_ub = b_y->size[1];
        c_z->size[1] = b_y->size[1];
        emxEnsureCapacity_real_T(c_z, partialTrueCount);
        b_z_data = c_z->data;
        for (c_i = 0; c_i < e_loop_ub; c_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            if (b_data[c_i] != (int)floor(b_data[c_i])) {
              rtIntegerError(b_data[c_i], &b_emlrtDCI);
            }
            partialTrueCount = (int)b_data[c_i];
            if ((partialTrueCount < 1) || (partialTrueCount > loop_ub)) {
              rtDynamicBoundsError(partialTrueCount, 1, loop_ub, &o_emlrtBCI);
            }
            b_z_data[d_i + c_z->size[0] * c_i] =
                z_data[d_i + z->size[0] * (partialTrueCount - 1)];
          }
        }
        d_b = ((b_loop_ub != 0) && (b_y->size[1] != 0));
        empty_non_axis_sizes = (b_loop_ub == 0);
        if (empty_non_axis_sizes || d_b) {
          b_sizes_idx_1 = b_y->size[1];
        } else {
          b_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes || ((b_loop_ub != 0) && (d_loop_ub != 0))) {
          sizes_idx_1 = d_loop_ub;
        } else {
          sizes_idx_1 = 0;
        }
        partialTrueCount = b_z->size[0] * b_z->size[1];
        b_z->size[0] = b_loop_ub;
        b_z->size[1] = d_loop_ub;
        emxEnsureCapacity_real_T(b_z, partialTrueCount);
        bs1j_data = b_z->data;
        for (i1 = 0; i1 < d_loop_ub; i1++) {
          for (c_i = 0; c_i < b_loop_ub; c_i++) {
            bs1j_data[c_i + b_z->size[0] * i1] =
                z_data[c_i + z->size[0] * (i2 + i1)];
          }
        }
        input_sizes_idx_1 = zj->size[0] * zj->size[1];
        zj->size[0] = b_loop_ub;
        f_loop_ub = b_sizes_idx_1 + sizes_idx_1;
        zj->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(zj, input_sizes_idx_1);
        zj_data = zj->data;
        for (i1 = 0; i1 < b_sizes_idx_1; i1++) {
          for (c_i = 0; c_i < b_loop_ub; c_i++) {
            zj_data[c_i + zj->size[0] * i1] = b_z_data[c_i + b_loop_ub * i1];
          }
        }
        for (i1 = 0; i1 < sizes_idx_1; i1++) {
          for (c_i = 0; c_i < b_loop_ub; c_i++) {
            zj_data[c_i + zj->size[0] * (i1 + b_sizes_idx_1)] =
                bs1j_data[c_i + b_loop_ub * i1];
          }
        }
        /* this side's own instruments plus the shared/control columns,
         * excluding the other sides' instrument groups */
        partialTrueCount = r1->size[0];
        r1->size[0] = c_loop_ub;
        emxEnsureCapacity_boolean_T(r1, partialTrueCount);
        r3 = r1->data;
        for (c_i = 0; c_i < c_loop_ub; c_i++) {
          r3[c_i] = (x_data[c_i + x->size[0] * j] != 0.0);
        }
        input_sizes_idx_1 = 0;
        for (c_i = 0; c_i < c_loop_ub; c_i++) {
          if (r3[c_i]) {
            input_sizes_idx_1++;
          }
        }
        partialTrueCount = r->size[0];
        r->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_int32_T(r, partialTrueCount);
        r4 = r->data;
        partialTrueCount = 0;
        for (d_i = 0; d_i < c_loop_ub; d_i++) {
          if (r3[d_i]) {
            r4[partialTrueCount] = d_i;
            partialTrueCount++;
          }
        }
        input_sizes_idx_1 = r->size[0];
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &n_emlrtBCI);
          }
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &p_emlrtBCI);
          }
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > zj->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, zj->size[0] - 1, &q_emlrtBCI);
          }
        }
        sizes_idx_1 = b_z->size[0] * b_z->size[1];
        b_z->size[0] = r->size[0];
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, sizes_idx_1);
        bs1j_data = b_z->data;
        sizes_idx_1 = c_z->size[0] * c_z->size[1];
        c_z->size[0] = r->size[0];
        c_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(c_z, sizes_idx_1);
        b_z_data = c_z->data;
        for (c_i = 0; c_i < f_loop_ub; c_i++) {
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            bs1j_data[i1 + b_z->size[0] * c_i] =
                zj_data[r4[i1] + zj->size[0] * c_i];
          }
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            b_z_data[i1 + c_z->size[0] * c_i] =
                zj_data[r4[i1] + zj->size[0] * c_i];
          }
        }
        dynamic_size_checks(b_z, c_z, r->size[0], r->size[0]);
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          if (r4[i1] > x->size[0] - 1) {
            rtDynamicBoundsError(r4[i1], 0, x->size[0] - 1, &r_emlrtBCI);
          }
        }
        sizes_idx_1 = b_z->size[0] * b_z->size[1];
        b_z->size[0] = r->size[0];
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, sizes_idx_1);
        bs1j_data = b_z->data;
        for (i1 = 0; i1 < f_loop_ub; i1++) {
          for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
            bs1j_data[c_i + b_z->size[0] * i1] =
                zj_data[r4[c_i] + zj->size[0] * i1];
          }
        }
        sizes_idx_1 = bsj->size[0];
        bsj->size[0] = r->size[0];
        emxEnsureCapacity_real_T(bsj, sizes_idx_1);
        bsj_data = bsj->data;
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          bsj_data[i1] = x_data[r4[i1] + x->size[0] * j];
        }
        b_dynamic_size_checks(b_z, bsj, r->size[0], r->size[0]);
        sizes_idx_1 = bsj->size[0];
        bsj->size[0] = f_loop_ub;
        emxEnsureCapacity_real_T(bsj, sizes_idx_1);
        bsj_data = bsj->data;
        for (i1 = 0; i1 < f_loop_ub; i1++) {
          bsj_data[i1] = 0.0;
        }
        for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
          sigu2 = x_data[r4[i1] + x->size[0] * j];
          for (c_i = 0; c_i < f_loop_ub; c_i++) {
            bsj_data[c_i] += zj_data[r4[i1] + zj->size[0] * c_i] * sigu2;
          }
        }
        sizes_idx_1 = b_z->size[0] * b_z->size[1];
        b_z->size[0] = f_loop_ub;
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, sizes_idx_1);
        bs1j_data = b_z->data;
        for (d_i = 0; d_i < f_loop_ub; d_i++) {
          for (i1 = 0; i1 < f_loop_ub; i1++) {
            bs1j_data[i1 + b_z->size[0] * d_i] = 0.0;
          }
          for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
            sigu2 = zj_data[r4[i1] + zj->size[0] * d_i];
            for (c_i = 0; c_i < f_loop_ub; c_i++) {
              bs1j_data[c_i + b_z->size[0] * d_i] +=
                  zj_data[r4[i1] + zj->size[0] * c_i] * sigu2;
            }
          }
        }
        b_mldivide(b_z, bsj);
        bsj_data = bsj->data;
        partialTrueCount = bs1j->size[0];
        bs1j->size[0] = loop_ub;
        emxEnsureCapacity_real_T(bs1j, partialTrueCount);
        bs1j_data = bs1j->data;
        for (c_i = 0; c_i < loop_ub; c_i++) {
          bs1j_data[c_i] = 0.0;
        }
        if (group_size < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (bsj->size[0] < 1) {
            rtDynamicBoundsError(1, 1, bsj->size[0], &v_emlrtBCI);
          }
          input_sizes_idx_1 = 1;
        }
        for (i1 = 0; i1 < e_loop_ub; i1++) {
          sizes_idx_1 = (int)b_data[i1];
          if ((sizes_idx_1 < 1) || (sizes_idx_1 > loop_ub)) {
            rtDynamicBoundsError(sizes_idx_1, 1, loop_ub, &s_emlrtBCI);
          }
          tmp_data[i1] = sizes_idx_1;
        }
        if (b_y->size[1] != input_sizes_idx_1) {
          rtSizeEq1DError(b_y->size[1], input_sizes_idx_1, &b_emlrtECI);
        }
        for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
          bs1j_data[tmp_data[0] - 1] = bsj_data[0];
        }
        if (group_size + 1.0 > bsj->size[0]) {
          partialTrueCount = 1;
          input_sizes_idx_1 = 0;
        } else {
          if (group_size + 1.0 != floor(group_size + 1.0)) {
            rtIntegerError(group_size + 1.0, &c_emlrtDCI);
          }
          if ((int)(group_size + 1.0) > bsj->size[0]) {
            rtDynamicBoundsError(2, 1, bsj->size[0], &u_emlrtBCI);
          }
          partialTrueCount = (int)(group_size + 1.0);
          input_sizes_idx_1 = bsj->size[0];
        }
        if (k + 1.0 > bs1j->size[0]) {
          f_loop_ub = 0;
          sizes_idx_1 = 0;
        } else {
          if ((int)(k + 1.0) > loop_ub) {
            rtDynamicBoundsError((int)(k + 1.0), 1, loop_ub, &t_emlrtBCI);
          }
          f_loop_ub = (int)(k + 1.0) - 1;
          sizes_idx_1 = loop_ub;
        }
        b_sizes_idx_1 = sizes_idx_1 - f_loop_ub;
        input_sizes_idx_1 -= partialTrueCount;
        if (b_sizes_idx_1 != input_sizes_idx_1 + 1) {
          rtSizeEq1DError(b_sizes_idx_1, input_sizes_idx_1 + 1, &c_emlrtECI);
        }
        for (i1 = 0; i1 <= input_sizes_idx_1; i1++) {
          bs1j_data[f_loop_ub + i1] = bsj_data[(partialTrueCount + i1) - 1];
        }
        rtSubAssignSizeCheck(&loop_ub, 1, &bs1j->size[0], 1, &d_emlrtECI);
        for (c_i = 0; c_i < loop_ub; c_i++) {
          b1_data[c_i + b1->size[0] * j] = bs1j_data[c_i];
        }
      }
    }
    partialTrueCount = z11->size[0] * z11->size[1];
    z11->size[0] = z->size[0];
    z11->size[1] = z->size[1];
    emxEnsureCapacity_real_T(z11, partialTrueCount);
    z11_data = z11->data;
    partialTrueCount = z->size[0] * z->size[1];
    for (c_i = 0; c_i < partialTrueCount; c_i++) {
      z11_data[c_i] = z_data[c_i];
    }
  }
  emxFree_boolean_T(&r1);
  emxFree_real_T(&b_y);
  emxFree_int32_T(&r);
  /* MATLAB Coder: v grows by columns below (no effect in MATLAB) */
  emxInit_real_T(&b_b, 2);
  if (l == 1.0) {
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &w_emlrtBCI);
    }
    partialTrueCount = b1->size[1];
    if (partialTrueCount < 1) {
      rtDynamicBoundsError(1, 1, partialTrueCount, &x_emlrtBCI);
    }
    sizes_idx_1 = b1->size[0];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = sizes_idx_1;
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (c_i = 0; c_i < sizes_idx_1; c_i++) {
      bsj_data[c_i] = b1_data[c_i];
    }
    b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
    input_sizes_idx_1 = z11->size[0];
    b_sizes_idx_1 = z11->size[1];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
      bsj_data[c_i] = 0.0;
    }
    for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
      sigu2 = b1_data[c_i];
      partialTrueCount = (input_sizes_idx_1 / 2) << 1;
      sizes_idx_1 = partialTrueCount - 2;
      for (d_i = 0; d_i <= sizes_idx_1; d_i += 2) {
        r2 = _mm_loadu_pd(&z11_data[d_i + z11->size[0] * c_i]);
        _mm_storeu_pd(&bsj_data[d_i],
                      _mm_add_pd(_mm_loadu_pd(&bsj_data[d_i]),
                                 _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
      }
      for (d_i = partialTrueCount; d_i < input_sizes_idx_1; d_i++) {
        bsj_data[d_i] += z11_data[d_i + z11->size[0] * c_i] * sigu2;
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
      sizes_idx_1 = partialTrueCount - 2;
      for (c_i = 0; c_i <= sizes_idx_1; c_i += 2) {
        _mm_storeu_pd(&bsj_data[c_i], _mm_sub_pd(_mm_loadu_pd(&x_data[c_i]),
                                                 _mm_loadu_pd(&bsj_data[c_i])));
      }
      for (c_i = partialTrueCount; c_i < input_sizes_idx_1; c_i++) {
        bsj_data[c_i] = x_data[c_i] - bsj_data[c_i];
      }
    } else {
      minus(bsj, x);
      bsj_data = bsj->data;
    }
    sizes_idx_1 = bsj->size[0];
    partialTrueCount = zj->size[0] * zj->size[1];
    zj->size[0] = bsj->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, partialTrueCount);
    zj_data = zj->data;
    for (c_i = 0; c_i < sizes_idx_1; c_i++) {
      zj_data[c_i] = bsj_data[c_i];
    }
  } else {
    b_i = x->size[1];
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &y_emlrtBCI);
    }
    loop_ub = b1->size[1];
    if (loop_ub < 1) {
      rtDynamicBoundsError(1, 1, loop_ub, &ab_emlrtBCI);
    }
    b_loop_ub = b1->size[0];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (c_i = 0; c_i < b_loop_ub; c_i++) {
      bsj_data[c_i] = b1_data[c_i];
    }
    b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
    c_loop_ub = z11->size[0];
    i2 = z11->size[1];
    partialTrueCount = bsj->size[0];
    bsj->size[0] = z11->size[0];
    emxEnsureCapacity_real_T(bsj, partialTrueCount);
    bsj_data = bsj->data;
    for (c_i = 0; c_i < c_loop_ub; c_i++) {
      bsj_data[c_i] = 0.0;
    }
    for (c_i = 0; c_i < i2; c_i++) {
      sigu2 = b1_data[c_i];
      partialTrueCount = (c_loop_ub / 2) << 1;
      sizes_idx_1 = partialTrueCount - 2;
      for (d_i = 0; d_i <= sizes_idx_1; d_i += 2) {
        r2 = _mm_loadu_pd(&z11_data[d_i + z11->size[0] * c_i]);
        _mm_storeu_pd(&bsj_data[d_i],
                      _mm_add_pd(_mm_loadu_pd(&bsj_data[d_i]),
                                 _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
      }
      for (d_i = partialTrueCount; d_i < c_loop_ub; d_i++) {
        bsj_data[d_i] += z11_data[d_i + z11->size[0] * c_i] * sigu2;
      }
    }
    d_loop_ub = x->size[0];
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
      sizes_idx_1 = partialTrueCount - 2;
      for (c_i = 0; c_i <= sizes_idx_1; c_i += 2) {
        _mm_storeu_pd(&bsj_data[c_i], _mm_sub_pd(_mm_loadu_pd(&x_data[c_i]),
                                                 _mm_loadu_pd(&bsj_data[c_i])));
      }
      for (c_i = partialTrueCount; c_i < d_loop_ub; c_i++) {
        bsj_data[c_i] = x_data[c_i] - bsj_data[c_i];
      }
    } else {
      minus(bsj, x);
      bsj_data = bsj->data;
    }
    sizes_idx_1 = bsj->size[0];
    partialTrueCount = zj->size[0] * zj->size[1];
    zj->size[0] = bsj->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, partialTrueCount);
    zj_data = zj->data;
    for (c_i = 0; c_i < sizes_idx_1; c_i++) {
      zj_data[c_i] = bsj_data[c_i];
    }
    e_loop_ub = (int)(l - 1.0);
    emxInit_real_T(&varargin_1, 1);
    for (d_i = 0; d_i < e_loop_ub; d_i++) {
      if (b_i < 2) {
        rtDynamicBoundsError(2, 1, b_i, &bb_emlrtBCI);
      }
      if (loop_ub < 2) {
        rtDynamicBoundsError(2, 1, 1, &cb_emlrtBCI);
      }
      partialTrueCount = bsj->size[0];
      bsj->size[0] = b_loop_ub;
      emxEnsureCapacity_real_T(bsj, partialTrueCount);
      bsj_data = bsj->data;
      for (c_i = 0; c_i < b_loop_ub; c_i++) {
        bsj_data[c_i] = b1_data[c_i + b1->size[0]];
      }
      b_dynamic_size_checks(z11, bsj, z11->size[1], b1->size[0]);
      partialTrueCount = bsj->size[0];
      bsj->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(bsj, partialTrueCount);
      bsj_data = bsj->data;
      for (c_i = 0; c_i < c_loop_ub; c_i++) {
        bsj_data[c_i] = 0.0;
      }
      for (i1 = 0; i1 < i2; i1++) {
        sigu2 = b1_data[i1 + b1->size[0]];
        input_sizes_idx_1 = (c_loop_ub / 2) << 1;
        b_sizes_idx_1 = input_sizes_idx_1 - 2;
        for (c_i = 0; c_i <= b_sizes_idx_1; c_i += 2) {
          r2 = _mm_loadu_pd(&z11_data[c_i + z11->size[0] * i1]);
          _mm_storeu_pd(&bsj_data[c_i],
                        _mm_add_pd(_mm_loadu_pd(&bsj_data[c_i]),
                                   _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
        }
        for (c_i = input_sizes_idx_1; c_i < c_loop_ub; c_i++) {
          bsj_data[c_i] += z11_data[c_i + z11->size[0] * i1] * sigu2;
        }
      }
      if ((d_loop_ub != bsj->size[0]) &&
          ((d_loop_ub != 1) && (bsj->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(d_loop_ub, bsj->size[0], &h_emlrtECI);
      }
      if (x->size[0] == bsj->size[0]) {
        partialTrueCount = bsj->size[0];
        bsj->size[0] = d_loop_ub;
        emxEnsureCapacity_real_T(bsj, partialTrueCount);
        bsj_data = bsj->data;
        input_sizes_idx_1 = (x->size[0] / 2) << 1;
        b_sizes_idx_1 = input_sizes_idx_1 - 2;
        for (i1 = 0; i1 <= b_sizes_idx_1; i1 += 2) {
          _mm_storeu_pd(&bsj_data[i1],
                        _mm_sub_pd(_mm_loadu_pd(&x_data[i1 + x->size[0]]),
                                   _mm_loadu_pd(&bsj_data[i1])));
        }
        for (i1 = input_sizes_idx_1; i1 < d_loop_ub; i1++) {
          bsj_data[i1] = x_data[i1 + x->size[0]] - bsj_data[i1];
        }
      } else {
        binary_expand_op_56(bsj, x);
        bsj_data = bsj->data;
      }
      if (zj->size[1] < 1) {
        rtDynamicBoundsError(1, 1, zj->size[1], &db_emlrtBCI);
      }
      f_loop_ub = zj->size[0];
      partialTrueCount = b_b->size[0] * b_b->size[1];
      b_b->size[0] = zj->size[0];
      b_b->size[1] = 1;
      emxEnsureCapacity_real_T(b_b, partialTrueCount);
      b_data = b_b->data;
      partialTrueCount = b_z->size[0] * b_z->size[1];
      b_z->size[0] = zj->size[0];
      b_z->size[1] = 1;
      emxEnsureCapacity_real_T(b_z, partialTrueCount);
      bs1j_data = b_z->data;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        b_data[c_i] = zj_data[c_i];
        bs1j_data[c_i] = zj_data[c_i];
      }
      dynamic_size_checks(b_z, b_b, zj->size[0], zj->size[0]);
      partialTrueCount = b_z->size[0] * b_z->size[1];
      b_z->size[0] = zj->size[0];
      b_z->size[1] = 1;
      emxEnsureCapacity_real_T(b_z, partialTrueCount);
      bs1j_data = b_z->data;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        bs1j_data[c_i] = zj_data[c_i];
      }
      b_dynamic_size_checks(b_z, bsj, zj->size[0], bsj->size[0]);
      partialTrueCount = bs1j->size[0];
      bs1j->size[0] = 1;
      emxEnsureCapacity_real_T(bs1j, partialTrueCount);
      bs1j_data = bs1j->data;
      sigu2 = 0.0;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        sigu2 += zj_data[c_i] * bsj_data[c_i];
      }
      bs1j_data[0] = sigu2;
      partialTrueCount = b_z->size[0] * b_z->size[1];
      b_z->size[0] = 1;
      b_z->size[1] = 1;
      emxEnsureCapacity_real_T(b_z, partialTrueCount);
      bs1j_data = b_z->data;
      sigu2 = 0.0;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        sigu2 += zj_data[c_i] * b_data[c_i];
      }
      bs1j_data[0] = sigu2;
      b_mldivide(b_z, bs1j);
      bs1j_data = bs1j->data;
      if (zj->size[1] < 1) {
        rtDynamicBoundsError(1, 1, zj->size[1], &eb_emlrtBCI);
      }
      partialTrueCount = c_z->size[0] * c_z->size[1];
      c_z->size[0] = zj->size[0];
      c_z->size[1] = 1;
      emxEnsureCapacity_real_T(c_z, partialTrueCount);
      b_z_data = c_z->data;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        b_z_data[c_i] = zj_data[c_i];
      }
      b_dynamic_size_checks(c_z, bs1j, 1, 1);
      partialTrueCount = varargin_1->size[0];
      varargin_1->size[0] = zj->size[0];
      emxEnsureCapacity_real_T(varargin_1, partialTrueCount);
      b_data = varargin_1->data;
      for (c_i = 0; c_i < f_loop_ub; c_i++) {
        b_data[c_i] = 0.0;
      }
      sigu2 = bs1j_data[0];
      input_sizes_idx_1 = (f_loop_ub / 2) << 1;
      b_sizes_idx_1 = input_sizes_idx_1 - 2;
      for (i1 = 0; i1 <= b_sizes_idx_1; i1 += 2) {
        _mm_storeu_pd(&b_data[i1],
                      _mm_add_pd(_mm_loadu_pd(&b_data[i1]),
                                 _mm_mul_pd(_mm_loadu_pd(&b_z_data[i1]),
                                            _mm_set1_pd(sigu2))));
      }
      for (i1 = input_sizes_idx_1; i1 < f_loop_ub; i1++) {
        b_data[i1] += b_z_data[i1] * sigu2;
      }
      input_sizes_idx_1 = varargin_1->size[0];
      partialTrueCount = bs1j->size[0];
      bs1j->size[0] = varargin_1->size[0];
      emxEnsureCapacity_real_T(bs1j, partialTrueCount);
      bs1j_data = bs1j->data;
      for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
        bs1j_data[c_i] = b_data[c_i];
      }
      input_sizes_idx_1 = bsj->size[0];
      if ((bsj->size[0] != varargin_1->size[0]) &&
          ((bsj->size[0] != 1) && (varargin_1->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(bsj->size[0], varargin_1->size[0],
                                    &i_emlrtECI);
      }
      if (bsj->size[0] == bs1j->size[0]) {
        b_sizes_idx_1 = (bsj->size[0] / 2) << 1;
        partialTrueCount = b_sizes_idx_1 - 2;
        for (i1 = 0; i1 <= partialTrueCount; i1 += 2) {
          _mm_storeu_pd(&bsj_data[i1],
                        _mm_sub_pd(_mm_loadu_pd(&bsj_data[i1]),
                                   _mm_loadu_pd(&bs1j_data[i1])));
        }
        for (i1 = b_sizes_idx_1; i1 < input_sizes_idx_1; i1++) {
          bsj_data[i1] -= bs1j_data[i1];
        }
      } else {
        c_minus(bsj, bs1j);
        bsj_data = bsj->data;
      }
      d_b = ((zj->size[0] != 0) && (zj->size[1] != 0));
      if (d_b) {
        b_sizes_idx_1 = zj->size[0];
      } else if (bsj->size[0] != 0) {
        b_sizes_idx_1 = bsj->size[0];
      } else {
        b_sizes_idx_1 = zj->size[0];
      }
      if ((zj->size[0] != b_sizes_idx_1) &&
          ((zj->size[0] != 0) && (zj->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((bsj->size[0] != b_sizes_idx_1) && (bsj->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (b_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || d_b) {
        partialTrueCount = zj->size[1];
      } else {
        partialTrueCount = 0;
      }
      if (empty_non_axis_sizes || (bsj->size[0] != 0)) {
        sizes_idx_1 = 1;
      } else {
        sizes_idx_1 = 0;
      }
      input_sizes_idx_1 = b_z->size[0] * b_z->size[1];
      b_z->size[0] = b_sizes_idx_1;
      f_loop_ub = partialTrueCount + sizes_idx_1;
      b_z->size[1] = f_loop_ub;
      emxEnsureCapacity_real_T(b_z, input_sizes_idx_1);
      bs1j_data = b_z->data;
      for (i1 = 0; i1 < partialTrueCount; i1++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          bs1j_data[c_i + b_z->size[0] * i1] =
              zj_data[c_i + b_sizes_idx_1 * i1];
        }
      }
      for (i1 = 0; i1 < sizes_idx_1; i1++) {
        for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
          bs1j_data[c_i + b_z->size[0] * partialTrueCount] = bsj_data[c_i];
        }
      }
      partialTrueCount = zj->size[0] * zj->size[1];
      zj->size[0] = b_z->size[0];
      zj->size[1] = f_loop_ub;
      emxEnsureCapacity_real_T(zj, partialTrueCount);
      zj_data = zj->data;
      partialTrueCount = b_z->size[0] * b_z->size[1];
      for (c_i = 0; c_i < partialTrueCount; c_i++) {
        zj_data[c_i] = bs1j_data[c_i];
      }
    }
    emxFree_real_T(&varargin_1);
  }
  emxFree_real_T(&b_z);
  emxFree_real_T(&bs1j);
  emxFree_real_T(&bsj);
  d_b = ((x->size[0] != 0) && (x->size[1] != 0));
  if (d_b) {
    sizes_idx_1 = x->size[0];
  } else if ((zj->size[0] != 0) && (zj->size[1] != 0)) {
    sizes_idx_1 = zj->size[0];
  } else {
    sizes_idx_1 = x->size[0];
    if (zj->size[0] > x->size[0]) {
      sizes_idx_1 = zj->size[0];
    }
  }
  if ((x->size[0] != sizes_idx_1) && ((x->size[0] != 0) && (x->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((zj->size[0] != sizes_idx_1) &&
      ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (sizes_idx_1 == 0);
  if (empty_non_axis_sizes || d_b) {
    input_sizes_idx_1 = x->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    b_sizes_idx_1 = zj->size[1];
  } else {
    b_sizes_idx_1 = 0;
  }
  partialTrueCount = x_hat->size[0] * x_hat->size[1];
  x_hat->size[0] = sizes_idx_1;
  f_loop_ub = input_sizes_idx_1 + b_sizes_idx_1;
  x_hat->size[1] = f_loop_ub;
  emxEnsureCapacity_real_T(x_hat, partialTrueCount);
  z11_data = x_hat->data;
  for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
    for (d_i = 0; d_i < sizes_idx_1; d_i++) {
      z11_data[d_i + x_hat->size[0] * c_i] = x_data[d_i + sizes_idx_1 * c_i];
    }
  }
  for (c_i = 0; c_i < b_sizes_idx_1; c_i++) {
    for (d_i = 0; d_i < sizes_idx_1; d_i++) {
      z11_data[d_i + x_hat->size[0] * (c_i + input_sizes_idx_1)] =
          zj_data[d_i + sizes_idx_1 * c_i];
    }
  }
  emxFree_real_T(&zj);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  input_sizes_idx_1 = x_hat->size[0];
  partialTrueCount = c_z->size[0] * c_z->size[1];
  c_z->size[0] = f_loop_ub;
  c_z->size[1] = f_loop_ub;
  emxEnsureCapacity_real_T(c_z, partialTrueCount);
  b_z_data = c_z->data;
  for (c_i = 0; c_i < f_loop_ub; c_i++) {
    for (d_i = 0; d_i < f_loop_ub; d_i++) {
      sigu2 = 0.0;
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        sigu2 += z11_data[i1 + x_hat->size[0] * d_i] *
                 z11_data[i1 + x_hat->size[0] * c_i];
      }
      b_z_data[d_i + c_z->size[0] * c_i] = sigu2;
    }
  }
  b_dynamic_size_checks(x_hat, y, x_hat->size[0], y->size[0]);
  partialTrueCount = b->size[0];
  b->size[0] = f_loop_ub;
  emxEnsureCapacity_real_T(b, partialTrueCount);
  b_data = b->data;
  for (c_i = 0; c_i < f_loop_ub; c_i++) {
    sigu2 = 0.0;
    for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
      sigu2 += z11_data[d_i + x_hat->size[0] * c_i] * y_data[d_i];
    }
    b_data[c_i] = sigu2;
  }
  b_mldivide(c_z, b);
  b_data = b->data;
  b_dynamic_size_checks(x_hat, b, x_hat->size[1], b->size[0]);
  partialTrueCount = u->size[0];
  u->size[0] = x_hat->size[0];
  emxEnsureCapacity_real_T(u, partialTrueCount);
  bs1j_data = u->data;
  for (c_i = 0; c_i < input_sizes_idx_1; c_i++) {
    bs1j_data[c_i] = 0.0;
  }
  for (c_i = 0; c_i < f_loop_ub; c_i++) {
    sigu2 = b_data[c_i];
    partialTrueCount = (input_sizes_idx_1 / 2) << 1;
    sizes_idx_1 = partialTrueCount - 2;
    for (d_i = 0; d_i <= sizes_idx_1; d_i += 2) {
      r2 = _mm_loadu_pd(&z11_data[d_i + x_hat->size[0] * c_i]);
      _mm_storeu_pd(&bs1j_data[d_i],
                    _mm_add_pd(_mm_loadu_pd(&bs1j_data[d_i]),
                               _mm_mul_pd(r2, _mm_set1_pd(sigu2))));
    }
    for (d_i = partialTrueCount; d_i < input_sizes_idx_1; d_i++) {
      bs1j_data[d_i] += z11_data[d_i + x_hat->size[0] * c_i] * sigu2;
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
    bs1j_data = u->data;
    partialTrueCount = (y->size[0] / 2) << 1;
    sizes_idx_1 = partialTrueCount - 2;
    for (c_i = 0; c_i <= sizes_idx_1; c_i += 2) {
      _mm_storeu_pd(&bs1j_data[c_i], _mm_sub_pd(_mm_loadu_pd(&y_data[c_i]),
                                                _mm_loadu_pd(&bs1j_data[c_i])));
    }
    for (c_i = partialTrueCount; c_i < input_sizes_idx_1; c_i++) {
      bs1j_data[c_i] = y_data[c_i] - bs1j_data[c_i];
    }
  } else {
    minus(u, y);
    bs1j_data = u->data;
  }
  c_dynamic_size_checks(u, u, u->size[0], u->size[0]);
  partialTrueCount = u->size[0];
  sigu2 = 0.0;
  for (c_i = 0; c_i < partialTrueCount; c_i++) {
    sigu2 += bs1j_data[c_i] * bs1j_data[c_i];
  }
  sigu2 /= (double)(u->size[0] - b->size[0]);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  inv(c_z, b_b);
  b_data = b_b->data;
  partialTrueCount = c_z->size[0] * c_z->size[1];
  c_z->size[0] = b_b->size[0];
  c_z->size[1] = b_b->size[1];
  emxEnsureCapacity_real_T(c_z, partialTrueCount);
  b_z_data = c_z->data;
  partialTrueCount = b_b->size[0] * b_b->size[1];
  sizes_idx_1 = (partialTrueCount / 2) << 1;
  input_sizes_idx_1 = sizes_idx_1 - 2;
  for (c_i = 0; c_i <= input_sizes_idx_1; c_i += 2) {
    _mm_storeu_pd(&b_z_data[c_i],
                  _mm_mul_pd(_mm_set1_pd(sigu2), _mm_loadu_pd(&b_data[c_i])));
  }
  for (c_i = sizes_idx_1; c_i < partialTrueCount; c_i++) {
    b_z_data[c_i] = sigu2 * b_data[c_i];
  }
  emxFree_real_T(&b_b);
  diag(c_z, se);
  emxFree_real_T(&c_z);
  c_sqrt(se);
  return sigu2;
}

/* End of code generation (tslscf_fcn.c) */
