/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * prctile_interp_fcn.c
 *
 * Code generation for function 'prctile_interp_fcn'
 *
 */

/* Include files */
#include "prctile_interp_fcn.h"
#include "accumarray.h"
#include "assertCompatibleDims.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "div.h"
#include "findHelper.h"
#include "indexShapeCheck.h"
#include "linspace.h"
#include "mrdivide_helper.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "unique.h"
#include <string.h>

/* Variable Definitions */
static rtBoundsCheckInfo o_emlrtBCI = {
    20,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo p_emlrtBCI = {
    21,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo q_emlrtBCI = {
    21,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo r_emlrtBCI = {
    22,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo s_emlrtBCI = {
    22,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo t_emlrtBCI = {
    22,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo u_emlrtBCI = {
    24,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtEqualityCheckInfo emlrtECI = {
    -1,                  /* nDims */
    29,                  /* lineNo */
    "prctile_interp_fcn" /* fName */
};

static rtEqualityCheckInfo b_emlrtECI = {
    -1,                  /* nDims */
    30,                  /* lineNo */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo v_emlrtBCI = {
    23,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo w_emlrtBCI = {
    25,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo x_emlrtBCI = {
    25,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo y_emlrtBCI = {
    29,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo ab_emlrtBCI = {
    29,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo bb_emlrtBCI = {
    29,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo cb_emlrtBCI = {
    29,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo db_emlrtBCI = {
    30,                  /* lineNo */
    "pu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

static rtBoundsCheckInfo eb_emlrtBCI = {
    30,                  /* lineNo */
    "zu",                /* aName */
    "prctile_interp_fcn" /* fName */
};

/* Function Definitions */
double b_prctile_interp_fcn(const emxArray_real_T *z, double tau, double *dpdz)
{
  emxArray_boolean_T *c_b;
  emxArray_int32_T *indx;
  emxArray_int32_T *ipos;
  emxArray_real_T *b;
  emxArray_real_T *ic;
  emxArray_real_T *pu;
  emxArray_real_T *r;
  emxArray_real_T *y;
  emxArray_real_T *zs;
  const double *z_data;
  double p;
  double y_data_idx_0;
  double *b_data;
  double *pu_data;
  double *zs_data;
  int b_loop_ub;
  int i;
  int ii_data;
  int loop_ub;
  int *ipos_data;
  bool *b_b_data;
  z_data = z->data;
  /* PRCTILE_INTERP_FCN  Percentile of tau in the sample z, interpolating */
  /*    linearly between the sorted data (the smallest value is percentile 0, */
  /*    the largest 1, and the k-th smallest (k-1)/(T-1); tied values share */
  /*    their average), and its derivative with respect to tau. Used to put the
   */
  /*    threshold prior literally on the percentile (threshold_prior_space = */
  /*    'percentile'): a prior density pi(p) on the percentile is the density */
  /*    pi(p(tau))*dpdz(tau) over the threshold's value tau. Values of tau */
  /*    outside the data are given percentile 0 or 1 and derivative 0. */
  /*  */
  /*    [p, dpdz] = PRCTILE_INTERP_FCN(z, tau) */
  emxInit_real_T(&zs, 1);
  loop_ub = z->size[0];
  ii_data = zs->size[0];
  zs->size[0] = z->size[0];
  emxEnsureCapacity_real_T(zs, ii_data);
  zs_data = zs->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = z_data[i];
  }
  sort(zs);
  emxInit_real_T(&b, 1);
  emxInit_int32_T(&indx, 1);
  emxInit_int32_T(&ipos, 1);
  b_unique_vector(zs, b, indx, ipos);
  ipos_data = ipos->data;
  b_data = b->data;
  emxFree_int32_T(&indx);
  emxInit_real_T(&ic, 1);
  loop_ub = ipos->size[0];
  ii_data = ic->size[0];
  ic->size[0] = ipos->size[0];
  emxEnsureCapacity_real_T(ic, ii_data);
  zs_data = ic->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = ipos_data[i];
  }
  emxFree_int32_T(&ipos);
  emxInit_real_T(&r, 2);
  b_linspace(zs->size[0], r);
  pu_data = r->data;
  loop_ub = r->size[1];
  ii_data = zs->size[0];
  zs->size[0] = r->size[1];
  emxEnsureCapacity_real_T(zs, ii_data);
  zs_data = zs->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = pu_data[i];
  }
  emxFree_real_T(&r);
  emxInit_real_T(&pu, 2);
  accumarray(ic, zs, pu);
  emxFree_real_T(&zs);
  emxInit_real_T(&y, 2);
  b_accumarray(ic, y);
  zs_data = y->data;
  emxFree_real_T(&ic);
  assertCompatibleDims(pu, y);
  if (pu->size[0] == y->size[0]) {
    loop_ub = pu->size[0];
    ii_data = pu->size[0] * pu->size[1];
    pu->size[1] = 1;
    emxEnsureCapacity_real_T(pu, ii_data);
    pu_data = pu->data;
    for (i = 0; i < loop_ub; i++) {
      pu_data[i] /= zs_data[i];
    }
  } else {
    rdivide(pu, y);
    pu_data = pu->data;
  }
  emxFree_real_T(&y);
  /* tied values share their average percentile */
  *dpdz = 0.0;
  b_loop_ub = b->size[0];
  if (b->size[0] < 1) {
    rtDynamicBoundsError(1, 1, b->size[0], &o_emlrtBCI);
  }
  if (tau <= b_data[0]) {
    if (pu->size[0] < 1) {
      rtDynamicBoundsError(1, 1, pu->size[0], &p_emlrtBCI);
    }
    if (b->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b->size[0], &q_emlrtBCI);
    }
    p = pu_data[0] * (double)(tau == b_data[0]);
    if (b->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b->size[0], &r_emlrtBCI);
    }
    if ((tau == b_data[0]) && (b->size[0] > 1)) {
      if (pu->size[0] < 2) {
        rtDynamicBoundsError(2, 1, pu->size[0], &s_emlrtBCI);
      }
      if (pu->size[0] < 1) {
        rtDynamicBoundsError(1, 1, pu->size[0], &t_emlrtBCI);
      }
      *dpdz = (pu_data[1] - pu_data[0]) / (b_data[1] - b_data[0]);
    }
  } else {
    double d;
    bool b_b;
    b_b = (b->size[0] < 1);
    if (b_b) {
      rtDynamicBoundsError(b->size[0], 1, b->size[0], &v_emlrtBCI);
    }
    d = b_data[b->size[0] - 1];
    if (tau >= d) {
      double p_tmp;
      b_b = (pu->size[0] < 1);
      if (b_b) {
        rtDynamicBoundsError(pu->size[0], 1, pu->size[0], &u_emlrtBCI);
      }
      p_tmp = pu_data[pu->size[0] - 1];
      p = 1.0 - (1.0 - p_tmp) * (double)(tau > d);
      if ((tau == d) && (b->size[0] > 1)) {
        if ((pu->size[0] - 1 < 1) || (pu->size[0] - 1 > pu->size[0])) {
          rtDynamicBoundsError(pu->size[0] - 1, 1, pu->size[0], &w_emlrtBCI);
        }
        if (b->size[0] - 1 > b->size[0]) {
          rtDynamicBoundsError(b->size[0] - 1, 1, b->size[0], &x_emlrtBCI);
        }
        *dpdz =
            (p_tmp - pu_data[pu->size[0] - 2]) / (d - b_data[b->size[0] - 2]);
      }
      if (tau > d) {
        p = 1.0;
      }
    } else {
      double p_tmp;
      int tmp_size[2];
      emxInit_boolean_T(&c_b, 1);
      ii_data = c_b->size[0];
      c_b->size[0] = b->size[0];
      emxEnsureCapacity_boolean_T(c_b, ii_data);
      b_b_data = c_b->data;
      for (i = 0; i < b_loop_ub; i++) {
        b_b_data[i] = (b_data[i] <= tau);
      }
      loop_ub = findHelper(c_b, &ii_data);
      emxFree_boolean_T(&c_b);
      c_indexShapeCheck(pu->size, loop_ub);
      c_indexShapeCheck(pu->size, loop_ub);
      for (i = 0; i < loop_ub; i++) {
        if (ii_data + 1 > pu->size[0]) {
          rtDynamicBoundsError(ii_data + 1, 1, pu->size[0], &y_emlrtBCI);
        }
        p_tmp = pu_data[ii_data];
      }
      for (i = 0; i < loop_ub; i++) {
        if (ii_data > pu->size[0]) {
          rtDynamicBoundsError(ii_data, 1, pu->size[0], &ab_emlrtBCI);
        }
      }
      for (i = 0; i < loop_ub; i++) {
        if ((int)((unsigned int)ii_data + 1U) > b_loop_ub) {
          rtDynamicBoundsError((int)((unsigned int)ii_data + 1U), 1, b_loop_ub,
                               &bb_emlrtBCI);
        }
        p = b_data[ii_data];
      }
      for (i = 0; i < loop_ub; i++) {
        if (ii_data > b_loop_ub) {
          rtDynamicBoundsError(ii_data, 1, b_loop_ub, &cb_emlrtBCI);
        }
      }
      for (i = 0; i < loop_ub; i++) {
        *dpdz = p_tmp - pu_data[ii_data - 1];
      }
      for (i = 0; i < loop_ub; i++) {
        p_tmp = p - b_data[ii_data - 1];
      }
      b_mrdiv(dpdz, loop_ub, &p_tmp, loop_ub, &p, tmp_size);
      if (tmp_size[0] * tmp_size[1] != 1) {
        rtSizeEq1DError(1, 0, &emlrtECI);
      }
      *dpdz = p;
      c_indexShapeCheck(pu->size, loop_ub);
      for (i = 0; i < loop_ub; i++) {
        if (ii_data > pu->size[0]) {
          rtDynamicBoundsError(ii_data, 1, pu->size[0], &db_emlrtBCI);
        }
      }
      for (i = 0; i < loop_ub; i++) {
        if (ii_data > b_loop_ub) {
          rtDynamicBoundsError(ii_data, 1, b_loop_ub, &eb_emlrtBCI);
        }
      }
      for (i = 0; i < loop_ub; i++) {
        y_data_idx_0 = (tau - b_data[ii_data - 1]) * p;
      }
      if (loop_ub != 1) {
        rtSizeEq1DError(1, 0, &b_emlrtECI);
      }
      p = pu_data[ii_data - 1] + y_data_idx_0;
    }
  }
  emxFree_real_T(&b);
  emxFree_real_T(&pu);
  return p;
}

int prctile_interp_fcn(const emxArray_real_T *z, const double tau_data[],
                       int tau_size, double p_data[])
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      19,                  /* lineNo */
      "tau",               /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo pc_emlrtBCI = {
      21,                  /* lineNo */
      "p",                 /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo qc_emlrtBCI = {
      22,                  /* lineNo */
      "dpdz",              /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo rc_emlrtBCI = {
      24,                  /* lineNo */
      "p",                 /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo sc_emlrtBCI = {
      25,                  /* lineNo */
      "dpdz",              /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo tc_emlrtBCI = {
      26,                  /* lineNo */
      "p",                 /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo uc_emlrtBCI = {
      29,                  /* lineNo */
      "dpdz",              /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo vc_emlrtBCI = {
      30,                  /* lineNo */
      "dpdz",              /* aName */
      "prctile_interp_fcn" /* fName */
  };
  static rtBoundsCheckInfo wc_emlrtBCI = {
      30,                  /* lineNo */
      "p",                 /* aName */
      "prctile_interp_fcn" /* fName */
  };
  emxArray_boolean_T *b_b;
  emxArray_int32_T *indx;
  emxArray_int32_T *ipos;
  emxArray_real_T *b;
  emxArray_real_T *ic;
  emxArray_real_T *pu;
  emxArray_real_T *r;
  emxArray_real_T *y;
  emxArray_real_T *zs;
  double dpdz_data[2000];
  const double *z_data;
  double y_data_idx_0;
  double *b_data;
  double *pu_data;
  double *zs_data;
  int i;
  int ii_data;
  int j;
  int loop_ub;
  int p_size;
  int *ipos_data;
  bool *b_b_data;
  z_data = z->data;
  /* PRCTILE_INTERP_FCN  Percentile of tau in the sample z, interpolating */
  /*    linearly between the sorted data (the smallest value is percentile 0, */
  /*    the largest 1, and the k-th smallest (k-1)/(T-1); tied values share */
  /*    their average), and its derivative with respect to tau. Used to put the
   */
  /*    threshold prior literally on the percentile (threshold_prior_space = */
  /*    'percentile'): a prior density pi(p) on the percentile is the density */
  /*    pi(p(tau))*dpdz(tau) over the threshold's value tau. Values of tau */
  /*    outside the data are given percentile 0 or 1 and derivative 0. */
  /*  */
  /*    [p, dpdz] = PRCTILE_INTERP_FCN(z, tau) */
  emxInit_real_T(&zs, 1);
  loop_ub = z->size[0];
  ii_data = zs->size[0];
  zs->size[0] = z->size[0];
  emxEnsureCapacity_real_T(zs, ii_data);
  zs_data = zs->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = z_data[i];
  }
  sort(zs);
  emxInit_real_T(&b, 1);
  emxInit_int32_T(&indx, 1);
  emxInit_int32_T(&ipos, 1);
  b_unique_vector(zs, b, indx, ipos);
  ipos_data = ipos->data;
  b_data = b->data;
  emxFree_int32_T(&indx);
  emxInit_real_T(&ic, 1);
  loop_ub = ipos->size[0];
  ii_data = ic->size[0];
  ic->size[0] = ipos->size[0];
  emxEnsureCapacity_real_T(ic, ii_data);
  zs_data = ic->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = ipos_data[i];
  }
  emxFree_int32_T(&ipos);
  emxInit_real_T(&r, 2);
  b_linspace(zs->size[0], r);
  pu_data = r->data;
  loop_ub = r->size[1];
  ii_data = zs->size[0];
  zs->size[0] = r->size[1];
  emxEnsureCapacity_real_T(zs, ii_data);
  zs_data = zs->data;
  for (i = 0; i < loop_ub; i++) {
    zs_data[i] = pu_data[i];
  }
  emxFree_real_T(&r);
  emxInit_real_T(&pu, 2);
  accumarray(ic, zs, pu);
  emxFree_real_T(&zs);
  emxInit_real_T(&y, 2);
  b_accumarray(ic, y);
  zs_data = y->data;
  emxFree_real_T(&ic);
  assertCompatibleDims(pu, y);
  if (pu->size[0] == y->size[0]) {
    loop_ub = pu->size[0];
    ii_data = pu->size[0] * pu->size[1];
    pu->size[1] = 1;
    emxEnsureCapacity_real_T(pu, ii_data);
    pu_data = pu->data;
    for (i = 0; i < loop_ub; i++) {
      pu_data[i] /= zs_data[i];
    }
  } else {
    rdivide(pu, y);
    pu_data = pu->data;
  }
  emxFree_real_T(&y);
  /* tied values share their average percentile */
  p_size = tau_size;
  if (tau_size - 1 >= 0) {
    memset(&p_data[0], 0, (unsigned int)tau_size * sizeof(double));
    memset(&dpdz_data[0], 0, (unsigned int)tau_size * sizeof(double));
  }
  emxInit_boolean_T(&b_b, 1);
  for (j = 0; j < tau_size; j++) {
    double tmp_data;
    int b_loop_ub;
    if (j + 1 > tau_size) {
      rtDynamicBoundsError(j + 1, 1, tau_size, &oc_emlrtBCI);
    }
    b_loop_ub = b->size[0];
    if (b->size[0] < 1) {
      rtDynamicBoundsError(1, 1, b->size[0], &o_emlrtBCI);
    }
    tmp_data = tau_data[j];
    if (tmp_data <= b_data[0]) {
      if (pu->size[0] < 1) {
        rtDynamicBoundsError(1, 1, pu->size[0], &p_emlrtBCI);
      }
      if (b->size[0] < 1) {
        rtDynamicBoundsError(1, 1, b->size[0], &q_emlrtBCI);
      }
      if (j + 1 > tau_size) {
        rtDynamicBoundsError(j + 1, 1, tau_size, &pc_emlrtBCI);
      }
      p_data[j] = pu_data[0] * (double)(tmp_data == b_data[0]);
      if (b->size[0] < 1) {
        rtDynamicBoundsError(1, 1, b->size[0], &r_emlrtBCI);
      }
      if ((tmp_data == b_data[0]) && (b->size[0] > 1)) {
        if (pu->size[0] < 2) {
          rtDynamicBoundsError(2, 1, pu->size[0], &s_emlrtBCI);
        }
        if (pu->size[0] < 1) {
          rtDynamicBoundsError(1, 1, pu->size[0], &t_emlrtBCI);
        }
        if (j + 1 > tau_size) {
          rtDynamicBoundsError(j + 1, 1, tau_size, &qc_emlrtBCI);
        }
        dpdz_data[j] = (pu_data[1] - pu_data[0]) / (b_data[1] - b_data[0]);
      }
    } else {
      double b_tmp_data;
      bool c_b;
      c_b = (b->size[0] < 1);
      if (c_b) {
        rtDynamicBoundsError(b->size[0], 1, b->size[0], &v_emlrtBCI);
      }
      b_tmp_data = b_data[b->size[0] - 1];
      if (tmp_data >= b_tmp_data) {
        double p_tmp;
        c_b = (pu->size[0] < 1);
        if (c_b) {
          rtDynamicBoundsError(pu->size[0], 1, pu->size[0], &u_emlrtBCI);
        }
        if (j + 1 > tau_size) {
          rtDynamicBoundsError(j + 1, 1, tau_size, &rc_emlrtBCI);
        }
        p_tmp = pu_data[pu->size[0] - 1];
        p_data[j] = 1.0 - (1.0 - p_tmp) * (double)(tmp_data > b_tmp_data);
        if ((tmp_data == b_tmp_data) && (b->size[0] > 1)) {
          if ((pu->size[0] - 1 < 1) || (pu->size[0] - 1 > pu->size[0])) {
            rtDynamicBoundsError(pu->size[0] - 1, 1, pu->size[0], &w_emlrtBCI);
          }
          if (b->size[0] - 1 > b->size[0]) {
            rtDynamicBoundsError(b->size[0] - 1, 1, b->size[0], &x_emlrtBCI);
          }
          if (j + 1 > tau_size) {
            rtDynamicBoundsError(j + 1, 1, tau_size, &sc_emlrtBCI);
          }
          dpdz_data[j] = (p_tmp - pu_data[pu->size[0] - 2]) /
                         (b_tmp_data - b_data[b->size[0] - 2]);
        }
        if (tmp_data > b_tmp_data) {
          if (j + 1 > tau_size) {
            rtDynamicBoundsError(j + 1, 1, tau_size, &tc_emlrtBCI);
          }
          p_data[j] = 1.0;
        }
      } else {
        double c_tmp_data;
        double p_tmp;
        int tmp_size[2];
        ii_data = b_b->size[0];
        b_b->size[0] = b->size[0];
        emxEnsureCapacity_boolean_T(b_b, ii_data);
        b_b_data = b_b->data;
        for (i = 0; i < b_loop_ub; i++) {
          b_b_data[i] = (b_data[i] <= tau_data[j]);
        }
        loop_ub = findHelper(b_b, &ii_data);
        c_indexShapeCheck(pu->size, loop_ub);
        c_indexShapeCheck(pu->size, loop_ub);
        for (i = 0; i < loop_ub; i++) {
          if (ii_data + 1 > pu->size[0]) {
            rtDynamicBoundsError(ii_data + 1, 1, pu->size[0], &y_emlrtBCI);
          }
          p_tmp = pu_data[ii_data];
        }
        for (i = 0; i < loop_ub; i++) {
          if (ii_data > pu->size[0]) {
            rtDynamicBoundsError(ii_data, 1, pu->size[0], &ab_emlrtBCI);
          }
        }
        for (i = 0; i < loop_ub; i++) {
          if ((int)((unsigned int)ii_data + 1U) > b_loop_ub) {
            rtDynamicBoundsError((int)((unsigned int)ii_data + 1U), 1,
                                 b_loop_ub, &bb_emlrtBCI);
          }
          tmp_data = b_data[ii_data];
        }
        for (i = 0; i < loop_ub; i++) {
          if (ii_data > b_loop_ub) {
            rtDynamicBoundsError(ii_data, 1, b_loop_ub, &cb_emlrtBCI);
          }
        }
        for (i = 0; i < loop_ub; i++) {
          c_tmp_data = p_tmp - pu_data[ii_data - 1];
        }
        for (i = 0; i < loop_ub; i++) {
          p_tmp = tmp_data - b_data[ii_data - 1];
        }
        b_mrdiv(&c_tmp_data, loop_ub, &p_tmp, loop_ub, &b_tmp_data, tmp_size);
        if (tmp_size[0] * tmp_size[1] != 1) {
          rtSizeEq1DError(1, 0, &emlrtECI);
        }
        if (j + 1 > tau_size) {
          rtDynamicBoundsError(j + 1, 1, tau_size, &uc_emlrtBCI);
        }
        dpdz_data[j] = b_tmp_data;
        c_indexShapeCheck(pu->size, loop_ub);
        for (i = 0; i < loop_ub; i++) {
          if (ii_data > pu->size[0]) {
            rtDynamicBoundsError(ii_data, 1, pu->size[0], &db_emlrtBCI);
          }
        }
        for (i = 0; i < loop_ub; i++) {
          if (ii_data > b_loop_ub) {
            rtDynamicBoundsError(ii_data, 1, b_loop_ub, &eb_emlrtBCI);
          }
        }
        if (j + 1 > tau_size) {
          rtDynamicBoundsError(j + 1, 1, tau_size, &vc_emlrtBCI);
        }
        for (i = 0; i < loop_ub; i++) {
          y_data_idx_0 = (tau_data[j] - b_data[ii_data - 1]) * dpdz_data[j];
        }
        if (loop_ub != 1) {
          rtSizeEq1DError(1, 0, &b_emlrtECI);
        }
        if (j + 1 > tau_size) {
          rtDynamicBoundsError(j + 1, 1, tau_size, &wc_emlrtBCI);
        }
        p_data[j] = pu_data[ii_data - 1] + y_data_idx_0;
      }
    }
  }
  emxFree_boolean_T(&b_b);
  emxFree_real_T(&b);
  emxFree_real_T(&pu);
  return p_size;
}

/* End of code generation (prctile_interp_fcn.c) */
