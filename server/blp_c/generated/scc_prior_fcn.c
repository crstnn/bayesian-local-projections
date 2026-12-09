/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * scc_prior_fcn.c
 *
 * Code generation for function 'scc_prior_fcn'
 *
 */

/* Include files */
#include "scc_prior_fcn.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void scc_prior_fcn(double h, double scc_lags, double mean_decay,
                   double scc_offset, emxArray_real_T *m, emxArray_real_T *sd)
{
  static rtBoundsCheckInfo oc_emlrtBCI = {
      31,             /* lineNo */
      "m",            /* aName */
      "scc_prior_fcn" /* fName */
  };
  static rtDoubleCheckInfo g_emlrtDCI = {
      27,             /* lineNo */
      "scc_prior_fcn" /* fName */
  };
  static rtDoubleCheckInfo h_emlrtDCI = {
      27,             /* lineNo */
      "scc_prior_fcn" /* fName */
  };
  static rtDoubleCheckInfo i_emlrtDCI = {
      28,             /* lineNo */
      "scc_prior_fcn" /* fName */
  };
  double first;
  double n;
  double *m_data;
  double *sd_data;
  int c;
  int i;
  int i1;
  int i2;
  /* SCC_PRIOR_FCN  Prior on the coefficients on the lagged previous-horizon */
  /*    disturbances used to control for serial correlation at horizon h > 0. */
  /*  */
  /*    [m, sd] = SCC_PRIOR_FCN(h, scc_lags, mean_decay, lambda_controls,
   * scc_offset) */
  /*  */
  /*    The horizon-h regression includes min(h, scc_lags) lagged disturbances,
   */
  /*    in the column order the samplers use: from the earliest included */
  /*    horizon up to horizon h-1. For lag j (j = 1 for horizon h-1), the prior
   */
  /*    mean is mean_decay^(j-1) and the prior standard deviation is */
  /*    lambda_controls*(1+scc_offset)/(j+scc_offset): */
  /*      quarterly (scc_offset = 0): lambda_controls/j, i.e., (1/3)/j */
  /*      monthly   (scc_offset = 2): lambda_controls*3/(j+2), i.e., 1/(j+2), */
  /*                the same as quarterly at lag 1 and converging to the */
  /*                quarterly prior at matching horizons at longer lags */
  /*    With one lag (scc_lags = 1, as in the paper), only lag 1 enters, with */
  /*    mean 1 and standard deviation lambda_controls, at either frequency. */
  /*  */
  /*    Used by BLP_gibbs_linear_core.m (and the regimes core), so the prior is
   */
  /*    set in one place. */
  first = 0.0;
  /*  earliest horizon whose disturbance is included */
  if (h > scc_lags) {
    first = h - scc_lags;
  }
  n = h - first;
  /*  number of lagged disturbances */
  if (!(n >= 0.0)) {
    rtNonNegativeError(n, &g_emlrtDCI);
  }
  i = (int)floor(n);
  if (n != i) {
    rtIntegerError(n, &h_emlrtDCI);
  }
  i1 = (int)n;
  i2 = m->size[0];
  m->size[0] = i1;
  emxEnsureCapacity_real_T(m, i2);
  m_data = m->data;
  if (i1 != i) {
    rtIntegerError(n, &i_emlrtDCI);
  }
  i = sd->size[0];
  sd->size[0] = i1;
  emxEnsureCapacity_real_T(sd, i);
  sd_data = sd->data;
  for (c = 0; c < i1; c++) {
    n = h - ((first + ((double)c + 1.0)) - 1.0);
    /*  lag of column c (n, ..., 1) */
    if ((int)((unsigned int)c + 1U) > i1) {
      rtDynamicBoundsError((int)((unsigned int)c + 1U), 1, i1, &oc_emlrtBCI);
    }
    m_data[c] = rt_powd_snf(mean_decay, n - 1.0);
    sd_data[c] = 0.3333333333333333 * (scc_offset + 1.0) / (n + scc_offset);
  }
}

/* End of code generation (scc_prior_fcn.c) */
