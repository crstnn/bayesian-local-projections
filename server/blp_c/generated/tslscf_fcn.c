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
#include "mtimes.h"
#include "ols_fcn.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_157(emxArray_real_T *in1,
                                 const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op_157(emxArray_real_T *in1,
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
  static rtBoundsCheckInfo ad_emlrtBCI = {
      57,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo bd_emlrtBCI = {
      59,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo cd_emlrtBCI = {
      59,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo dd_emlrtBCI = {
      61,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo ed_emlrtBCI = {
      61,          /* lineNo */
      "bs1",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo fd_emlrtBCI = {
      62,          /* lineNo */
      "v",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo gd_emlrtBCI = {
      62,          /* lineNo */
      "v",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo hd_emlrtBCI = {
      65,          /* lineNo */
      "v",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo id_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo oc_emlrtBCI = {
      36,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      37,          /* lineNo */
      "z",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      38,          /* lineNo */
      "zj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      38,          /* lineNo */
      "xj",        /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      40,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      41,          /* lineNo */
      "bs1j",      /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      41,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo xc_emlrtBCI = {
      40,          /* lineNo */
      "bsj",       /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtBoundsCheckInfo yc_emlrtBCI = {
      57,          /* lineNo */
      "x",         /* aName */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      37,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      41,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo cb_emlrtECI = {
      -1,          /* nDims */
      40,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo db_emlrtECI = {
      -1,          /* nDims */
      41,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo eb_emlrtECI = {
      -1,          /* nDims */
      42,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo fb_emlrtECI = {
      1,           /* nDims */
      57,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo gb_emlrtECI = {
      1,           /* nDims */
      73,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo hb_emlrtECI = {
      1,           /* nDims */
      59,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo ib_emlrtECI = {
      1,           /* nDims */
      61,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  static rtEqualityCheckInfo jb_emlrtECI = {
      1,           /* nDims */
      65,          /* lineNo */
      "tslscf_fcn" /* fName */
  };
  emxArray_boolean_T *r1;
  emxArray_int32_T *r;
  emxArray_real_T *b_y;
  emxArray_real_T *b_z;
  emxArray_real_T *bs1j;
  emxArray_real_T *bsj;
  emxArray_real_T *c_y;
  emxArray_real_T *c_z;
  emxArray_real_T *d_y;
  emxArray_real_T *r2;
  emxArray_real_T *r3;
  emxArray_real_T *vj;
  emxArray_real_T *zj;
  const double *x_data;
  const double *y_data;
  const double *z_data;
  double sigu2;
  double *b1_data;
  double *b_data;
  double *bsj_data;
  double *x_hat_data;
  double *z11_data;
  double *zj_data;
  int b_i;
  int b_loop_ub;
  int c_i;
  int c_loop_ub;
  int d_i;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int g_loop_ub;
  int input_sizes_idx_1;
  int j;
  int loop_ub;
  int sizes_idx_1;
  int *r5;
  bool b_b;
  bool empty_non_axis_sizes;
  bool *r4;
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
  emxInit_real_T(&c_y, 2);
  emxInit_real_T(&d_y, 2);
  x_hat_data = d_y->data;
  emxInit_boolean_T(&r1, 1);
  emxInit_real_T(&b_z, 2);
  emxInit_real_T(&c_z, 2);
  if ((i == 1.0) && (h == 0.0)) {
    dynamic_size_checks(z, z, z->size[0], z->size[0]);
    loop_ub = b_z->size[0] * b_z->size[1];
    b_z->size[0] = z->size[0];
    b_z->size[1] = z->size[1];
    emxEnsureCapacity_real_T(b_z, loop_ub);
    b_data = b_z->data;
    loop_ub = z->size[0] * z->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      b_data[b_i] = z_data[b_i];
    }
    loop_ub = c_z->size[0] * c_z->size[1];
    c_z->size[0] = z->size[0];
    c_z->size[1] = z->size[1];
    emxEnsureCapacity_real_T(c_z, loop_ub);
    bsj_data = c_z->data;
    loop_ub = z->size[0] * z->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = z_data[b_i];
    }
    mtimes(b_z, c_z, b_y);
    dynamic_size_checks(z, x, z->size[0], x->size[0]);
    loop_ub = b_z->size[0] * b_z->size[1];
    b_z->size[0] = z->size[0];
    b_z->size[1] = z->size[1];
    emxEnsureCapacity_real_T(b_z, loop_ub);
    b_data = b_z->data;
    loop_ub = z->size[0] * z->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      b_data[b_i] = z_data[b_i];
    }
    loop_ub = c_z->size[0] * c_z->size[1];
    c_z->size[0] = x->size[0];
    c_z->size[1] = x->size[1];
    emxEnsureCapacity_real_T(c_z, loop_ub);
    bsj_data = c_z->data;
    loop_ub = x->size[0] * x->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = x_data[b_i];
    }
    mtimes(b_z, c_z, c_y);
    b_mldivide(b_y, c_y, b1);
    b1_data = b1->data;
    if (l > 1.0) {
      sigu2 = k / 2.0;
      d_loop_ub = z->size[1];
      loop_ub = b1->size[0] * b1->size[1];
      b1->size[0] = z->size[1];
      b1->size[1] = 2;
      emxEnsureCapacity_real_T(b1, loop_ub);
      b1_data = b1->data;
      for (b_i = 0; b_i < 2; b_i++) {
        for (d_i = 0; d_i < d_loop_ub; d_i++) {
          b1_data[d_i + b1->size[0] * b_i] = 0.0;
        }
      }
      if (k + 1.0 > z->size[1]) {
        c_i = 0;
        loop_ub = 0;
      } else {
        if ((int)(k + 1.0) > z->size[1]) {
          rtDynamicBoundsError((int)(k + 1.0), 1, z->size[1], &id_emlrtBCI);
        }
        c_i = (int)(k + 1.0) - 1;
        loop_ub = z->size[1];
      }
      f_loop_ub = loop_ub - c_i;
      e_loop_ub = x->size[0];
      b_loop_ub = z->size[0];
      for (j = 0; j < 2; j++) {
        double a;
        double c_b;
        int tmp_data[2];
        a = (((double)j + 1.0) - 1.0) * sigu2 + 1.0;
        c_b = ((double)j + 1.0) * sigu2;
        if (c_b < a) {
          d_y->size[0] = 1;
          d_y->size[1] = 0;
        } else if (floor(a) == a) {
          loop_ub = d_y->size[0] * d_y->size[1];
          d_y->size[0] = 1;
          c_loop_ub = (int)(c_b - a);
          d_y->size[1] = c_loop_ub + 1;
          emxEnsureCapacity_real_T(d_y, loop_ub);
          x_hat_data = d_y->data;
          for (b_i = 0; b_i <= c_loop_ub; b_i++) {
            x_hat_data[b_i] = a + (double)b_i;
          }
        } else {
          eml_float_colon(a, c_b, d_y);
          x_hat_data = d_y->data;
        }
        /* side j's own group of instrument columns */
        if (j + 1 > x->size[1]) {
          rtDynamicBoundsError(j + 1, 1, x->size[1], &oc_emlrtBCI);
        }
        loop_ub = c_y->size[0] * c_y->size[1];
        c_y->size[0] = b_loop_ub;
        g_loop_ub = d_y->size[1];
        c_y->size[1] = d_y->size[1];
        emxEnsureCapacity_real_T(c_y, loop_ub);
        bsj_data = c_y->data;
        for (b_i = 0; b_i < g_loop_ub; b_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            if (x_hat_data[b_i] != floor(x_hat_data[b_i])) {
              rtIntegerError(x_hat_data[b_i], &g_emlrtDCI);
            }
            loop_ub = (int)x_hat_data[b_i];
            if ((loop_ub < 1) || (loop_ub > d_loop_ub)) {
              rtDynamicBoundsError(loop_ub, 1, d_loop_ub, &pc_emlrtBCI);
            }
            bsj_data[d_i + c_y->size[0] * b_i] =
                z_data[d_i + z->size[0] * (loop_ub - 1)];
          }
        }
        b_b = ((b_loop_ub != 0) && (d_y->size[1] != 0));
        empty_non_axis_sizes = (b_loop_ub == 0);
        if (empty_non_axis_sizes || b_b) {
          input_sizes_idx_1 = d_y->size[1];
        } else {
          input_sizes_idx_1 = 0;
        }
        if (empty_non_axis_sizes || ((b_loop_ub != 0) && (f_loop_ub != 0))) {
          sizes_idx_1 = f_loop_ub;
        } else {
          sizes_idx_1 = 0;
        }
        loop_ub = b_z->size[0] * b_z->size[1];
        b_z->size[0] = b_loop_ub;
        b_z->size[1] = f_loop_ub;
        emxEnsureCapacity_real_T(b_z, loop_ub);
        b_data = b_z->data;
        for (b_i = 0; b_i < f_loop_ub; b_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            b_data[d_i + b_z->size[0] * b_i] =
                z_data[d_i + z->size[0] * (c_i + b_i)];
          }
        }
        loop_ub = zj->size[0] * zj->size[1];
        zj->size[0] = b_loop_ub;
        c_loop_ub = input_sizes_idx_1 + sizes_idx_1;
        zj->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(zj, loop_ub);
        zj_data = zj->data;
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            zj_data[d_i + zj->size[0] * b_i] = bsj_data[d_i + b_loop_ub * b_i];
          }
        }
        for (b_i = 0; b_i < sizes_idx_1; b_i++) {
          for (d_i = 0; d_i < b_loop_ub; d_i++) {
            zj_data[d_i + zj->size[0] * (b_i + input_sizes_idx_1)] =
                b_data[d_i + b_loop_ub * b_i];
          }
        }
        /* this side's own instruments plus the shared/control columns,
         * excluding the other sides' instrument groups */
        loop_ub = r1->size[0];
        r1->size[0] = e_loop_ub;
        emxEnsureCapacity_boolean_T(r1, loop_ub);
        r4 = r1->data;
        for (b_i = 0; b_i < e_loop_ub; b_i++) {
          r4[b_i] = (x_data[b_i + x->size[0] * j] != 0.0);
        }
        input_sizes_idx_1 = 0;
        for (b_i = 0; b_i < e_loop_ub; b_i++) {
          if (r4[b_i]) {
            input_sizes_idx_1++;
          }
        }
        loop_ub = r->size[0];
        r->size[0] = input_sizes_idx_1;
        emxEnsureCapacity_int32_T(r, loop_ub);
        r5 = r->data;
        loop_ub = 0;
        for (d_i = 0; d_i < e_loop_ub; d_i++) {
          if (r4[d_i]) {
            r5[loop_ub] = d_i;
            loop_ub++;
          }
        }
        input_sizes_idx_1 = r->size[0];
        loop_ub = c_y->size[0] * c_y->size[1];
        c_y->size[0] = r->size[0];
        c_y->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(c_y, loop_ub);
        bsj_data = c_y->data;
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
            if (r5[d_i] > zj->size[0] - 1) {
              rtDynamicBoundsError(r5[d_i], 0, zj->size[0] - 1, &qc_emlrtBCI);
            }
            bsj_data[d_i + c_y->size[0] * b_i] =
                zj_data[r5[d_i] + zj->size[0] * b_i];
          }
        }
        loop_ub = b_z->size[0] * b_z->size[1];
        b_z->size[0] = r->size[0];
        b_z->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(b_z, loop_ub);
        b_data = b_z->data;
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
            if (r5[d_i] > zj->size[0] - 1) {
              rtDynamicBoundsError(r5[d_i], 0, zj->size[0] - 1, &rc_emlrtBCI);
            }
            b_data[d_i + b_z->size[0] * b_i] =
                zj_data[r5[d_i] + zj->size[0] * b_i];
          }
        }
        loop_ub = c_z->size[0] * c_z->size[1];
        c_z->size[0] = r->size[0];
        c_z->size[1] = c_loop_ub;
        emxEnsureCapacity_real_T(c_z, loop_ub);
        bsj_data = c_z->data;
        for (b_i = 0; b_i < c_loop_ub; b_i++) {
          for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
            if (r5[d_i] > zj->size[0] - 1) {
              rtDynamicBoundsError(r5[d_i], 0, zj->size[0] - 1, &sc_emlrtBCI);
            }
            bsj_data[d_i + c_z->size[0] * b_i] =
                zj_data[r5[d_i] + zj->size[0] * b_i];
          }
        }
        dynamic_size_checks(c_y, c_z, r->size[0], r->size[0]);
        mtimes(c_y, c_z, b_y);
        loop_ub = b->size[0];
        b->size[0] = r->size[0];
        emxEnsureCapacity_real_T(b, loop_ub);
        b_data = b->data;
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          if (r5[b_i] > x->size[0] - 1) {
            rtDynamicBoundsError(r5[b_i], 0, x->size[0] - 1, &tc_emlrtBCI);
          }
          b_data[b_i] = x_data[r5[b_i] + x->size[0] * j];
        }
        b_dynamic_size_checks(b_z, b, r->size[0], r->size[0]);
        loop_ub = bsj->size[0];
        bsj->size[0] = b->size[0];
        emxEnsureCapacity_real_T(bsj, loop_ub);
        bsj_data = bsj->data;
        loop_ub = b->size[0] - 1;
        for (b_i = 0; b_i <= loop_ub; b_i++) {
          bsj_data[b_i] = b_data[b_i];
        }
        b_mtimes(b_z, bsj, bs1j);
        mldivide(b_y, bs1j, bsj);
        bsj_data = bsj->data;
        loop_ub = bs1j->size[0];
        bs1j->size[0] = d_loop_ub;
        emxEnsureCapacity_real_T(bs1j, loop_ub);
        b_data = bs1j->data;
        for (b_i = 0; b_i < d_loop_ub; b_i++) {
          b_data[b_i] = 0.0;
        }
        if (sigu2 < 1.0) {
          input_sizes_idx_1 = 0;
        } else {
          if (bsj->size[0] < 1) {
            rtDynamicBoundsError(1, 1, bsj->size[0], &xc_emlrtBCI);
          }
          input_sizes_idx_1 = 1;
        }
        for (b_i = 0; b_i < g_loop_ub; b_i++) {
          loop_ub = (int)x_hat_data[b_i];
          if ((loop_ub < 1) || (loop_ub > d_loop_ub)) {
            rtDynamicBoundsError(loop_ub, 1, d_loop_ub, &uc_emlrtBCI);
          }
          tmp_data[b_i] = loop_ub;
        }
        if (d_y->size[1] != input_sizes_idx_1) {
          rtSizeEq1DError(d_y->size[1], input_sizes_idx_1, &cb_emlrtECI);
        }
        for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
          b_data[tmp_data[0] - 1] = bsj_data[0];
        }
        if (sigu2 + 1.0 > bsj->size[0]) {
          sizes_idx_1 = 1;
          input_sizes_idx_1 = 0;
        } else {
          if (sigu2 + 1.0 != floor(sigu2 + 1.0)) {
            rtIntegerError(sigu2 + 1.0, &h_emlrtDCI);
          }
          if ((int)(sigu2 + 1.0) > bsj->size[0]) {
            rtDynamicBoundsError(2, 1, bsj->size[0], &wc_emlrtBCI);
          }
          sizes_idx_1 = (int)(sigu2 + 1.0);
          input_sizes_idx_1 = bsj->size[0];
        }
        if (k + 1.0 > bs1j->size[0]) {
          c_loop_ub = 0;
          loop_ub = 0;
        } else {
          if ((int)(k + 1.0) > d_loop_ub) {
            rtDynamicBoundsError((int)(k + 1.0), 1, d_loop_ub, &vc_emlrtBCI);
          }
          c_loop_ub = (int)(k + 1.0) - 1;
          loop_ub = d_loop_ub;
        }
        loop_ub -= c_loop_ub;
        input_sizes_idx_1 -= sizes_idx_1;
        if (loop_ub != input_sizes_idx_1 + 1) {
          rtSizeEq1DError(loop_ub, input_sizes_idx_1 + 1, &db_emlrtECI);
        }
        for (b_i = 0; b_i <= input_sizes_idx_1; b_i++) {
          b_data[c_loop_ub + b_i] = bsj_data[(sizes_idx_1 + b_i) - 1];
        }
        rtSubAssignSizeCheck(&d_loop_ub, 1, &bs1j->size[0], 1, &eb_emlrtECI);
        for (b_i = 0; b_i < d_loop_ub; b_i++) {
          b1_data[b_i + b1->size[0] * j] = b_data[b_i];
        }
      }
    }
    loop_ub = z11->size[0] * z11->size[1];
    z11->size[0] = z->size[0];
    z11->size[1] = z->size[1];
    emxEnsureCapacity_real_T(z11, loop_ub);
    z11_data = z11->data;
    loop_ub = z->size[0] * z->size[1];
    for (b_i = 0; b_i < loop_ub; b_i++) {
      z11_data[b_i] = z_data[b_i];
    }
  }
  emxFree_boolean_T(&r1);
  emxFree_real_T(&d_y);
  emxFree_int32_T(&r);
  /* MATLAB Coder: v grows by columns below (no effect in MATLAB) */
  if (l == 1.0) {
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &yc_emlrtBCI);
    }
    loop_ub = b1->size[1];
    if (loop_ub < 1) {
      rtDynamicBoundsError(1, 1, loop_ub, &ad_emlrtBCI);
    }
    c_loop_ub = b1->size[0];
    loop_ub = b->size[0];
    b->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(b, loop_ub);
    b_data = b->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      b_data[b_i] = b1_data[b_i];
    }
    b_dynamic_size_checks(z11, b, z11->size[1], b1->size[0]);
    loop_ub = c_z->size[0] * c_z->size[1];
    c_z->size[0] = z11->size[0];
    c_z->size[1] = z11->size[1];
    emxEnsureCapacity_real_T(c_z, loop_ub);
    bsj_data = c_z->data;
    loop_ub = z11->size[0] * z11->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = z11_data[b_i];
    }
    loop_ub = bsj->size[0];
    bsj->size[0] = b->size[0];
    emxEnsureCapacity_real_T(bsj, loop_ub);
    bsj_data = bsj->data;
    loop_ub = b->size[0] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = b_data[b_i];
    }
    c_mtimes(c_z, bsj, bs1j);
    c_loop_ub = x->size[0];
    if ((x->size[0] != bs1j->size[0]) &&
        ((x->size[0] != 1) && (bs1j->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(x->size[0], bs1j->size[0], &fb_emlrtECI);
    }
    if (x->size[0] == bs1j->size[0]) {
      loop_ub = bs1j->size[0];
      bs1j->size[0] = x->size[0];
      emxEnsureCapacity_real_T(bs1j, loop_ub);
      b_data = bs1j->data;
      for (b_i = 0; b_i < c_loop_ub; b_i++) {
        b_data[b_i] = x_data[b_i] - b_data[b_i];
      }
    } else {
      minus(bs1j, x);
      b_data = bs1j->data;
    }
    c_loop_ub = bs1j->size[0];
    loop_ub = zj->size[0] * zj->size[1];
    zj->size[0] = bs1j->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, loop_ub);
    zj_data = zj->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      zj_data[b_i] = b_data[b_i];
    }
  } else {
    b_loop_ub = x->size[1];
    if (x->size[1] < 1) {
      rtDynamicBoundsError(1, 1, x->size[1], &bd_emlrtBCI);
    }
    c_i = b1->size[1];
    if (c_i < 1) {
      rtDynamicBoundsError(1, 1, c_i, &cd_emlrtBCI);
    }
    d_loop_ub = b1->size[0];
    loop_ub = b->size[0];
    b->size[0] = d_loop_ub;
    emxEnsureCapacity_real_T(b, loop_ub);
    b_data = b->data;
    for (b_i = 0; b_i < d_loop_ub; b_i++) {
      b_data[b_i] = b1_data[b_i];
    }
    b_dynamic_size_checks(z11, b, z11->size[1], b1->size[0]);
    loop_ub = c_z->size[0] * c_z->size[1];
    c_z->size[0] = z11->size[0];
    c_z->size[1] = z11->size[1];
    emxEnsureCapacity_real_T(c_z, loop_ub);
    bsj_data = c_z->data;
    loop_ub = z11->size[0] * z11->size[1] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = z11_data[b_i];
    }
    loop_ub = bsj->size[0];
    bsj->size[0] = b->size[0];
    emxEnsureCapacity_real_T(bsj, loop_ub);
    bsj_data = bsj->data;
    loop_ub = b->size[0] - 1;
    for (b_i = 0; b_i <= loop_ub; b_i++) {
      bsj_data[b_i] = b_data[b_i];
    }
    c_mtimes(c_z, bsj, bs1j);
    e_loop_ub = x->size[0];
    if ((x->size[0] != bs1j->size[0]) &&
        ((x->size[0] != 1) && (bs1j->size[0] != 1))) {
      emlrtDimSizeImpxCheckR2021b(x->size[0], bs1j->size[0], &hb_emlrtECI);
    }
    if (x->size[0] == bs1j->size[0]) {
      loop_ub = bs1j->size[0];
      bs1j->size[0] = x->size[0];
      emxEnsureCapacity_real_T(bs1j, loop_ub);
      b_data = bs1j->data;
      for (b_i = 0; b_i < e_loop_ub; b_i++) {
        b_data[b_i] = x_data[b_i] - b_data[b_i];
      }
    } else {
      minus(bs1j, x);
      b_data = bs1j->data;
    }
    c_loop_ub = bs1j->size[0];
    loop_ub = zj->size[0] * zj->size[1];
    zj->size[0] = bs1j->size[0];
    zj->size[1] = 1;
    emxEnsureCapacity_real_T(zj, loop_ub);
    zj_data = zj->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      zj_data[b_i] = b_data[b_i];
    }
    f_loop_ub = (int)(l - 1.0);
    emxInit_real_T(&vj, 1);
    emxInit_real_T(&r2, 2);
    emxInit_real_T(&r3, 2);
    for (j = 0; j < f_loop_ub; j++) {
      if (b_loop_ub < 2) {
        rtDynamicBoundsError(2, 1, b_loop_ub, &dd_emlrtBCI);
      }
      if (c_i < 2) {
        rtDynamicBoundsError(2, 1, 1, &ed_emlrtBCI);
      }
      loop_ub = b->size[0];
      b->size[0] = d_loop_ub;
      emxEnsureCapacity_real_T(b, loop_ub);
      b_data = b->data;
      for (b_i = 0; b_i < d_loop_ub; b_i++) {
        b_data[b_i] = b1_data[b_i + b1->size[0]];
      }
      b_dynamic_size_checks(z11, b, z11->size[1], b1->size[0]);
      loop_ub = c_z->size[0] * c_z->size[1];
      c_z->size[0] = z11->size[0];
      c_z->size[1] = z11->size[1];
      emxEnsureCapacity_real_T(c_z, loop_ub);
      bsj_data = c_z->data;
      loop_ub = z11->size[0] * z11->size[1] - 1;
      for (b_i = 0; b_i <= loop_ub; b_i++) {
        bsj_data[b_i] = z11_data[b_i];
      }
      loop_ub = bsj->size[0];
      bsj->size[0] = b->size[0];
      emxEnsureCapacity_real_T(bsj, loop_ub);
      bsj_data = bsj->data;
      loop_ub = b->size[0] - 1;
      for (b_i = 0; b_i <= loop_ub; b_i++) {
        bsj_data[b_i] = b_data[b_i];
      }
      c_mtimes(c_z, bsj, vj);
      if ((e_loop_ub != vj->size[0]) &&
          ((e_loop_ub != 1) && (vj->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(e_loop_ub, vj->size[0], &ib_emlrtECI);
      }
      if (x->size[0] == vj->size[0]) {
        loop_ub = vj->size[0];
        vj->size[0] = e_loop_ub;
        emxEnsureCapacity_real_T(vj, loop_ub);
        x_hat_data = vj->data;
        for (b_i = 0; b_i < e_loop_ub; b_i++) {
          x_hat_data[b_i] = x_data[b_i + x->size[0]] - x_hat_data[b_i];
        }
      } else {
        binary_expand_op_157(vj, x);
        x_hat_data = vj->data;
      }
      if (zj->size[1] < 1) {
        rtDynamicBoundsError(1, 1, zj->size[1], &fd_emlrtBCI);
      }
      input_sizes_idx_1 = zj->size[0];
      loop_ub = r2->size[0] * r2->size[1];
      r2->size[0] = zj->size[0];
      r2->size[1] = 1;
      emxEnsureCapacity_real_T(r2, loop_ub);
      b_data = r2->data;
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_data[b_i] = zj_data[b_i];
      }
      if (zj->size[1] < 1) {
        rtDynamicBoundsError(1, 1, zj->size[1], &gd_emlrtBCI);
      }
      loop_ub = r3->size[0] * r3->size[1];
      r3->size[0] = zj->size[0];
      r3->size[1] = 1;
      emxEnsureCapacity_real_T(r3, loop_ub);
      b_data = r3->data;
      loop_ub = c_z->size[0] * c_z->size[1];
      c_z->size[0] = zj->size[0];
      c_z->size[1] = 1;
      emxEnsureCapacity_real_T(c_z, loop_ub);
      bsj_data = c_z->data;
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        b_data[b_i] = zj_data[b_i];
        bsj_data[b_i] = zj_data[b_i];
      }
      dynamic_size_checks(r2, c_z, zj->size[0], zj->size[0]);
      mtimes(r2, c_z, b_y);
      b_dynamic_size_checks(r3, vj, zj->size[0], vj->size[0]);
      loop_ub = bsj->size[0];
      bsj->size[0] = vj->size[0];
      emxEnsureCapacity_real_T(bsj, loop_ub);
      bsj_data = bsj->data;
      loop_ub = vj->size[0] - 1;
      for (b_i = 0; b_i <= loop_ub; b_i++) {
        bsj_data[b_i] = x_hat_data[b_i];
      }
      b_mtimes(r3, bsj, bs1j);
      mldivide(b_y, bs1j, bsj);
      if (zj->size[1] < 1) {
        rtDynamicBoundsError(1, 1, zj->size[1], &hd_emlrtBCI);
      }
      loop_ub = c_y->size[0] * c_y->size[1];
      c_y->size[0] = zj->size[0];
      c_y->size[1] = 1;
      emxEnsureCapacity_real_T(c_y, loop_ub);
      bsj_data = c_y->data;
      for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
        bsj_data[b_i] = zj_data[b_i];
      }
      b_dynamic_size_checks(c_y, bsj, 1, 1);
      c_mtimes(c_y, bsj, bs1j);
      b_data = bs1j->data;
      loop_ub = vj->size[0];
      if ((vj->size[0] != bs1j->size[0]) &&
          ((vj->size[0] != 1) && (bs1j->size[0] != 1))) {
        emlrtDimSizeImpxCheckR2021b(vj->size[0], bs1j->size[0], &jb_emlrtECI);
      }
      if (vj->size[0] == bs1j->size[0]) {
        for (b_i = 0; b_i < loop_ub; b_i++) {
          x_hat_data[b_i] -= b_data[b_i];
        }
      } else {
        b_minus(vj, bs1j);
        x_hat_data = vj->data;
      }
      b_b = ((zj->size[0] != 0) && (zj->size[1] != 0));
      if (b_b) {
        input_sizes_idx_1 = zj->size[0];
      } else if (vj->size[0] != 0) {
        input_sizes_idx_1 = vj->size[0];
      } else {
        input_sizes_idx_1 = zj->size[0];
      }
      if ((zj->size[0] != input_sizes_idx_1) &&
          ((zj->size[0] != 0) && (zj->size[1] != 0))) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      if ((vj->size[0] != input_sizes_idx_1) && (vj->size[0] != 0)) {
        rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
      }
      empty_non_axis_sizes = (input_sizes_idx_1 == 0);
      if (empty_non_axis_sizes || b_b) {
        sizes_idx_1 = zj->size[1];
      } else {
        sizes_idx_1 = 0;
      }
      if (empty_non_axis_sizes || (vj->size[0] != 0)) {
        c_loop_ub = 1;
      } else {
        c_loop_ub = 0;
      }
      loop_ub = b_z->size[0] * b_z->size[1];
      b_z->size[0] = input_sizes_idx_1;
      g_loop_ub = sizes_idx_1 + c_loop_ub;
      b_z->size[1] = g_loop_ub;
      emxEnsureCapacity_real_T(b_z, loop_ub);
      b_data = b_z->data;
      for (b_i = 0; b_i < sizes_idx_1; b_i++) {
        for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
          b_data[d_i + b_z->size[0] * b_i] =
              zj_data[d_i + input_sizes_idx_1 * b_i];
        }
      }
      for (b_i = 0; b_i < c_loop_ub; b_i++) {
        for (d_i = 0; d_i < input_sizes_idx_1; d_i++) {
          b_data[d_i + b_z->size[0] * sizes_idx_1] = x_hat_data[d_i];
        }
      }
      loop_ub = zj->size[0] * zj->size[1];
      zj->size[0] = b_z->size[0];
      zj->size[1] = g_loop_ub;
      emxEnsureCapacity_real_T(zj, loop_ub);
      zj_data = zj->data;
      loop_ub = b_z->size[0] * b_z->size[1];
      for (b_i = 0; b_i < loop_ub; b_i++) {
        zj_data[b_i] = b_data[b_i];
      }
    }
    emxFree_real_T(&r3);
    emxFree_real_T(&r2);
    emxFree_real_T(&vj);
  }
  b_b = ((x->size[0] != 0) && (x->size[1] != 0));
  if (b_b) {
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
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  if ((zj->size[0] != c_loop_ub) &&
      ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    rtErrorWithMessageID(emlrtRTEI.fName, emlrtRTEI.lineNo);
  }
  empty_non_axis_sizes = (c_loop_ub == 0);
  if (empty_non_axis_sizes || b_b) {
    input_sizes_idx_1 = x->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((zj->size[0] != 0) && (zj->size[1] != 0))) {
    sizes_idx_1 = zj->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  loop_ub = x_hat->size[0] * x_hat->size[1];
  x_hat->size[0] = c_loop_ub;
  x_hat->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(x_hat, loop_ub);
  x_hat_data = x_hat->data;
  for (b_i = 0; b_i < input_sizes_idx_1; b_i++) {
    for (d_i = 0; d_i < c_loop_ub; d_i++) {
      x_hat_data[d_i + x_hat->size[0] * b_i] = x_data[d_i + c_loop_ub * b_i];
    }
  }
  for (b_i = 0; b_i < sizes_idx_1; b_i++) {
    for (d_i = 0; d_i < c_loop_ub; d_i++) {
      x_hat_data[d_i + x_hat->size[0] * (b_i + input_sizes_idx_1)] =
          zj_data[d_i + c_loop_ub * b_i];
    }
  }
  emxFree_real_T(&zj);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  loop_ub = c_z->size[0] * c_z->size[1];
  c_z->size[0] = x_hat->size[0];
  c_z->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_z, loop_ub);
  bsj_data = c_z->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  loop_ub = c_y->size[0] * c_y->size[1];
  c_y->size[0] = x_hat->size[0];
  c_y->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_y, loop_ub);
  bsj_data = c_y->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  mtimes(c_z, c_y, b_y);
  b_dynamic_size_checks(x_hat, y, x_hat->size[0], y->size[0]);
  loop_ub = c_z->size[0] * c_z->size[1];
  c_z->size[0] = x_hat->size[0];
  c_z->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_z, loop_ub);
  bsj_data = c_z->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  loop_ub = bsj->size[0];
  bsj->size[0] = y->size[0];
  emxEnsureCapacity_real_T(bsj, loop_ub);
  bsj_data = bsj->data;
  loop_ub = y->size[0] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = y_data[b_i];
  }
  b_mtimes(c_z, bsj, bs1j);
  mldivide(b_y, bs1j, b);
  b_data = b->data;
  emxFree_real_T(&bs1j);
  b_dynamic_size_checks(x_hat, b, x_hat->size[1], b->size[0]);
  loop_ub = c_z->size[0] * c_z->size[1];
  c_z->size[0] = x_hat->size[0];
  c_z->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_z, loop_ub);
  bsj_data = c_z->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  loop_ub = bsj->size[0];
  bsj->size[0] = b->size[0];
  emxEnsureCapacity_real_T(bsj, loop_ub);
  bsj_data = bsj->data;
  loop_ub = b->size[0] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = b_data[b_i];
  }
  c_mtimes(c_z, bsj, u);
  c_loop_ub = y->size[0];
  if ((y->size[0] != u->size[0]) && ((y->size[0] != 1) && (u->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(y->size[0], u->size[0], &gb_emlrtECI);
  }
  if (y->size[0] == u->size[0]) {
    loop_ub = u->size[0];
    u->size[0] = y->size[0];
    emxEnsureCapacity_real_T(u, loop_ub);
    b_data = u->data;
    for (b_i = 0; b_i < c_loop_ub; b_i++) {
      b_data[b_i] = y_data[b_i] - b_data[b_i];
    }
  } else {
    minus(u, y);
    b_data = u->data;
  }
  c_dynamic_size_checks(u, u, u->size[0], u->size[0]);
  loop_ub = bsj->size[0];
  bsj->size[0] = u->size[0];
  emxEnsureCapacity_real_T(bsj, loop_ub);
  bsj_data = bsj->data;
  loop_ub = u->size[0] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = b_data[b_i];
  }
  sigu2 = d_mtimes(bsj, u) / (double)(u->size[0] - b->size[0]);
  emxFree_real_T(&bsj);
  dynamic_size_checks(x_hat, x_hat, x_hat->size[0], x_hat->size[0]);
  loop_ub = c_z->size[0] * c_z->size[1];
  c_z->size[0] = x_hat->size[0];
  c_z->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_z, loop_ub);
  bsj_data = c_z->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  loop_ub = c_y->size[0] * c_y->size[1];
  c_y->size[0] = x_hat->size[0];
  c_y->size[1] = x_hat->size[1];
  emxEnsureCapacity_real_T(c_y, loop_ub);
  bsj_data = c_y->data;
  loop_ub = x_hat->size[0] * x_hat->size[1] - 1;
  for (b_i = 0; b_i <= loop_ub; b_i++) {
    bsj_data[b_i] = x_hat_data[b_i];
  }
  mtimes(c_z, c_y, b_y);
  emxFree_real_T(&c_y);
  inv(b_y, c_z);
  bsj_data = c_z->data;
  emxFree_real_T(&b_y);
  loop_ub = b_z->size[0] * b_z->size[1];
  b_z->size[0] = c_z->size[0];
  b_z->size[1] = c_z->size[1];
  emxEnsureCapacity_real_T(b_z, loop_ub);
  b_data = b_z->data;
  loop_ub = c_z->size[0] * c_z->size[1];
  for (b_i = 0; b_i < loop_ub; b_i++) {
    b_data[b_i] = sigu2 * bsj_data[b_i];
  }
  emxFree_real_T(&c_z);
  diag(b_z, se);
  emxFree_real_T(&b_z);
  c_sqrt(se);
  return sigu2;
}

/* End of code generation (tslscf_fcn.c) */
