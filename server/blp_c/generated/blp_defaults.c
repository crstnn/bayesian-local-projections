/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_defaults.c
 *
 * Code generation for function 'blp_defaults'
 *
 */

/* Include files */
#include "blp_defaults.h"
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_internal_types.h"
#include "blp_webtool_entry_rtwutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_blp_defaults(const e_struct_T *opts, double T, const h_struct_T internal,
                    i_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  if (opts->monthly) {
    o->gamma_lr = 0.999;
    o->base = 20.0;
    o->mean_decay = 0.9;
    o->scc_offset = 2.0;
  } else {
    o->gamma_lr = 0.99;
    o->base = 12.0;
    o->mean_decay = 0.75;
    o->scc_offset = 0.0;
  }

  /*  Model-dependent defaults */
  if (opts->prior_only) {
    o->c_level = 0.99;
  } else {
    o->c_level = 0.68;
  }

  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  b_loop_ub = (int)T;
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_asymmetry = opts->sign_asymmetry;
  o->monthly = opts->monthly;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->iv = opts->iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;
  o->prior_only = opts->prior_only;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->scc_lags = opts->scc_lags;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Shape prior and other priors */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->smoothing = opts->smoothing;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->prior_iv = opts->prior_iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->impact_prior = opts->impact_prior;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->uninformative = opts->uninformative;

  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  for (i = 0; i < 11; i++) {
    o->scc_control[i] = cv[i];
  }

  if (opts->uninformative != 0.0) {
    /* the paper's uninformative prior: only the residual variance and serial correlation control priors stay proper */
    if ((opts->smoothing != 0.0) || (opts->impact_prior != 0.0) ||
        (opts->sign_lag != -1.0) || (opts->prior_iv != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    o->smoothing = 0.0;
    o->impact_prior = 0.0;
    o->sign_lag = -1.0;
    o->prior_iv = 0.0;
  }

  /*  Regimes model only */
  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
  loop_ub = internal.norm_sign.size[0];
  o->norm_sign.size[0] = internal.norm_sign.size[0];
  memcpy(&o->norm_sign.data[0], &internal.norm_sign.data[0], (unsigned int)
         loop_ub * sizeof(double));
  o->l = internal.l;
}

void blp_defaults(const e_struct_T *opts, double T, f_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  if (opts->monthly) {
    o->gamma_lr = 0.999;
    o->base = 20.0;
    o->mean_decay = 0.9;
    o->scc_offset = 2.0;
  } else {
    o->gamma_lr = 0.99;
    o->base = 12.0;
    o->mean_decay = 0.75;
    o->scc_offset = 0.0;
  }

  /*  Model-dependent defaults */
  if (opts->prior_only) {
    o->c_level = 0.99;
  } else {
    o->c_level = 0.68;
  }

  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  b_loop_ub = (int)T;
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_asymmetry = opts->sign_asymmetry;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->iv = opts->iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;
  o->prior_only = opts->prior_only;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->scc_lags = opts->scc_lags;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Shape prior and other priors */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->smoothing = opts->smoothing;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->prior_iv = opts->prior_iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->impact_prior = opts->impact_prior;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  o->scc_origin[0] = 's';
  o->scc_origin[1] = 'a';
  o->scc_origin[2] = 'm';
  o->scc_origin[3] = 'e';
  for (i = 0; i < 11; i++) {
    o->scc_control[i] = cv[i];
  }

  if (opts->uninformative != 0.0) {
    /* the paper's uninformative prior: only the residual variance and serial correlation control priors stay proper */
    if ((opts->smoothing != 0.0) || (opts->impact_prior != 0.0) ||
        (opts->sign_lag != -1.0) || (opts->prior_iv != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    o->smoothing = 0.0;
    o->impact_prior = 0.0;
    o->sign_lag = -1.0;
    o->prior_iv = 0.0;
  }

  /*  Regimes model only */
  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
}

void c_blp_defaults(const i_struct_T *opts, f_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->prior_only = opts->prior_only;

  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  /*  Model-dependent defaults */
  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  b_loop_ub = opts->dummies1->size[0];
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = opts->dummies1->size[0];
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  b_loop_ub = opts->dummies2->size[0];
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = opts->dummies2->size[0];
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_asymmetry = opts->sign_asymmetry;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->iv = opts->iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->c_level = opts->c_level;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->scc_lags = opts->scc_lags;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->mean_decay = opts->mean_decay;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->scc_offset = opts->scc_offset;

  /*  Shape prior and other priors */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->smoothing = opts->smoothing;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->gamma_lr = opts->gamma_lr;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->base = opts->base;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->prior_iv = opts->prior_iv;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->impact_prior = opts->impact_prior;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->scc_origin[0] = 's';
  o->scc_origin[1] = 'a';
  o->scc_origin[2] = 'm';
  o->scc_origin[3] = 'e';

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  for (i = 0; i < 11; i++) {
    o->scc_control[i] = opts->scc_control[i];
  }

  if (opts->uninformative != 0.0) {
    /* the paper's uninformative prior: only the residual variance and serial correlation control priors stay proper */
    if ((opts->smoothing != 0.0) || (opts->impact_prior != 0.0) ||
        (opts->sign_lag != -1.0) || (opts->prior_iv != 0.0)) {
      c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
    }

    o->smoothing = 0.0;
    o->impact_prior = 0.0;
    o->sign_lag = -1.0;
    o->prior_iv = 0.0;
  }

  /*  Regimes model only */
  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
}

void d_blp_defaults(const j_struct_T *opts, double T, k_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  if (opts->monthly) {
    o->gamma_lr = 0.999;
    o->base = 20.0;
    o->mean_decay = 0.9;
    o->scc_offset = 2.0;
  } else {
    o->gamma_lr = 0.99;
    o->base = 12.0;
    o->mean_decay = 0.75;
    o->scc_offset = 0.0;
  }

  /*  Model-dependent defaults */
  if (opts->prior_only) {
    o->c_level = 0.99;
  } else {
    o->c_level = 0.68;
  }

  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  b_loop_ub = (int)T;
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;
  o->prior_only = opts->prior_only;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->scc_lags = opts->scc_lags;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Shape prior and other priors */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  o->scc_origin[0] = 's';
  o->scc_origin[1] = 'a';
  o->scc_origin[2] = 'm';
  o->scc_origin[3] = 'e';

  /*  Regimes model only */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->estimate_threshold = opts->estimate_threshold;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->logistic_gamma = opts->logistic_gamma;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level.size[0] = opts->threshold_level.size[0];
  o->threshold_level.size[1] = 1;
  if (opts->threshold_level.size[0] - 1 >= 0) {
    o->threshold_level.data[0] = opts->threshold_level.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level_pct.size[0] = opts->threshold_level_pct.size[0];
  o->threshold_level_pct.size[1] = 1;
  if (opts->threshold_level_pct.size[0] - 1 >= 0) {
    o->threshold_level_pct.data[0] = opts->threshold_level_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior.size[0] = 1;
  loop_ub = opts->threshold_prior.size[1];
  o->threshold_prior.size[1] = opts->threshold_prior.size[1];
  memcpy(&o->threshold_prior.data[0], &opts->threshold_prior.data[0], (unsigned
          int)loop_ub * sizeof(char));

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_pct.size[0] = opts->threshold_prior_center_pct.size
    [0];
  o->threshold_prior_center_pct.size[1] = 1;
  if (opts->threshold_prior_center_pct.size[0] - 1 >= 0) {
    o->threshold_prior_center_pct.data[0] =
      opts->threshold_prior_center_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_value.size[0] =
    opts->threshold_prior_center_value.size[0];
  o->threshold_prior_center_value.size[1] = 1;
  if (opts->threshold_prior_center_value.size[0] - 1 >= 0) {
    o->threshold_prior_center_value.data[0] =
      opts->threshold_prior_center_value.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_trim = opts->threshold_trim;
  o->a0_beta = 100.0;
  o->b0_beta = 100.0;
  for (i = 0; i < 9; i++) {
    o->threshold_sampler[i] = cv4[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  for (i = 0; i < 10; i++) {
    o->grid_spacing[i] = opts->grid_spacing[i];
    o->threshold_prior_space[i] = cv3[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_lower.size[0] = 0;
  o->threshold_lower.size[1] = 1;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_upper.size[0] = 0;
  o->threshold_upper.size[1] = 1;

  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
}

void e_blp_defaults(const j_struct_T *opts, double T, c_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  if (opts->monthly) {
    o->gamma_lr = 0.999;
    o->base = 20.0;
    o->mean_decay = 0.9;
    o->scc_offset = 2.0;
  } else {
    o->gamma_lr = 0.99;
    o->base = 12.0;
    o->mean_decay = 0.75;
    o->scc_offset = 0.0;
  }

  /*  Model-dependent defaults */
  if (opts->prior_only) {
    o->c_level = 0.99;
  } else {
    o->c_level = 0.68;
  }

  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  o->controls = 0.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  b_loop_ub = (int)T;
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = (int)T;
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_asymmetry = false;
  o->monthly = opts->monthly;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;
  o->iv = 0.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;
  o->prior_only = opts->prior_only;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->neweywest = 1.0;
  o->ac = 1.0;
  o->scc_lags = opts->scc_lags;
  o->minnesota_controls = 1.0;
  o->lambda_controls = 0.3333333333333333;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Shape prior and other priors */
  o->smoothing = 1.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->minnesota_variance = 1.0;
  o->lambda_var = 50.0;
  o->prior_iv = 1.0;
  o->iv_prior_mean = 1.0;
  o->iv_prior_var = 0.25;
  o->impact_prior = 1.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;
  o->lambda_impact_others = 15.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  o->uninformative = 0.0;

  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;
  o->verbose = false;
  o->show_progress = true;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  o->scc_origin[0] = 's';
  o->scc_origin[1] = 'a';
  o->scc_origin[2] = 'm';
  o->scc_origin[3] = 'e';
  for (i = 0; i < 11; i++) {
    o->scc_control[i] = cv[i];
  }

  o->minnesota_lr = 0.0;
  o->lambda_irf = 30.0;
  o->minnesota_lags = 0.0;
  o->lambda_lags = 1.0;
  o->horizon_expand = 0.0;

  /*  Regimes model only */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->estimate_threshold = opts->estimate_threshold;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->logistic_gamma = opts->logistic_gamma;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level.size[0] = opts->threshold_level.size[0];
  o->threshold_level.size[1] = 1;
  if (opts->threshold_level.size[0] - 1 >= 0) {
    o->threshold_level.data[0] = opts->threshold_level.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level_pct.size[0] = opts->threshold_level_pct.size[0];
  o->threshold_level_pct.size[1] = 1;
  if (opts->threshold_level_pct.size[0] - 1 >= 0) {
    o->threshold_level_pct.data[0] = opts->threshold_level_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior.size[0] = 1;
  loop_ub = opts->threshold_prior.size[1];
  o->threshold_prior.size[1] = opts->threshold_prior.size[1];
  memcpy(&o->threshold_prior.data[0], &opts->threshold_prior.data[0], (unsigned
          int)loop_ub * sizeof(char));

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_pct.size[0] = opts->threshold_prior_center_pct.size
    [0];
  o->threshold_prior_center_pct.size[1] = 1;
  if (opts->threshold_prior_center_pct.size[0] - 1 >= 0) {
    o->threshold_prior_center_pct.data[0] =
      opts->threshold_prior_center_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_value.size[0] =
    opts->threshold_prior_center_value.size[0];
  o->threshold_prior_center_value.size[1] = 1;
  if (opts->threshold_prior_center_value.size[0] - 1 >= 0) {
    o->threshold_prior_center_value.data[0] =
      opts->threshold_prior_center_value.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_trim = opts->threshold_trim;
  o->threshold_flat_fallback = false;
  o->a0_beta = 100.0;
  o->b0_beta = 100.0;
  o->beta_center_zero = 0.0;
  for (i = 0; i < 9; i++) {
    o->threshold_sampler[i] = cv4[i];
  }

  o->collapsed_ngrid = 150.0;
  o->griddy_ngrid = 2000.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  for (i = 0; i < 10; i++) {
    o->grid_spacing[i] = opts->grid_spacing[i];
    o->threshold_prior_space[i] = cv3[i];
  }

  o->threshold_loglik_horizons = 0.0;
  o->threshold_loglik_weight = 1.0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_lower.size[0] = 0;
  o->threshold_lower.size[1] = 1;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_upper.size[0] = 0;
  o->threshold_upper.size[1] = 1;
  o->lambda_regime_diff = 4.0;
  o->regime_diff_intercept = false;
  o->proposal_scale = 0.00025;
  o->t_nu = 3.0;

  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
  o->norm_sign.size[0] = 1;
  o->norm_sign.data[0] = 1.0;
  o->l = 1.0;
  o->n_x = 0.0;
  o->orthogonalize = 1.0;
}

void f_blp_defaults(const c_struct_T *opts, k_struct_T *o)
{
  int b_loop_ub;
  int i;
  int loop_ub;

  /* BLP_DEFAULTS  Every BLP setting with its default, in one place. */
  /*  */
  /*    o = BLP_DEFAULTS(opts, T) */
  /*    o = BLP_DEFAULTS(opts, T, internal) */
  /*    o = BLP_DEFAULTS(opts, T, [], 'regimes') */
  /*  */
  /*    Returns a struct with every setting of blp_estimate.m and */
  /*    BLP_gibbs_linear_core.m (model 'linear', the default) or of */
  /*    blp_regimes_estimate.m and BLP_gibbs_regimes_core.m (model 'regimes'): */
  /*    the value in opts where it is given, and the default below otherwise. T is the number of observations (for the default */
  /*    dummies). Frequency-dependent defaults follow opts.monthly. */
  /*  */
  /*    An option name that is not in the list below (e.g., a typo such as */
  /*    opts.lambda_smoth) stops with an error naming it, rather than being */
  /*    silently ignored. (This check runs in MATLAB only, not in the web tool's */
  /*    compiled code, which sets its own options.) */
  /*  */
  /*    The optional third input adds the internal settings that blp_estimate.m */
  /*    derives and passes on to BLP_gibbs_linear_core.m (norm_sign, l, n_x, */
  /*    orthogonalize). */
  /*  */
  /*    If you use this BLP method and code, please cite "Diminishing Monetary */
  /*    Potency under Fiscal Dominance: A Bayesian Local Projections Perspective" by */
  /*    Naveed Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming). */
  /*  */
  /*    SETTINGS AND DEFAULTS (quarterly / monthly where they differ) */
  /*    See BLP_Gibbs_linear_NZ_run.m for what each one does. */
  /*  */
  /*    Data and specification */
  /*      controls 0, block_exogenous_controls 0, dummies [] (T x d dummies, */
  /*      e.g. one per outlier date from dummies_from_dates_fcn.m), */
  /*      dummy_equations [] (N x d 0/1: which response variables' equations */
  /*      each dummy enters, or a vector of one equation number per dummy; [] = */
  /*      all), dummies1 zeros(T,1) and dummies2 zeros(T,1) (legacy: dummies */
  /*      for the first and the second variable's equation only, as for the ZLB */
  /*      and Covid dummies in the NZ application), sign_asymmetry false, monthly 0, proxy_first 1, */
  /*      iv 0, p 4 / 12, h_max 20 / 60, normalize 0, c_level 0.68 (0.99 if */
  /*      prior_only), ld 0, ps 0, trend 1, prior_only 0, leads 1 */
  /*    Serial correlation control */
  /*      neweywest 1, ac 1, scc_lags 1 (number of lagged previous-horizon */
  /*      disturbances; old name control_truncation also accepted), */
  /*      minnesota_controls 1, lambda_controls 1/3, mean_decay 0.75 / 0.9, */
  /*      scc_offset 0 / 2 */
  /*        With scc_lags > 1, the prior on the coefficient on lag j of the */
  /*        previous-horizon disturbances has mean mean_decay^(j-1) and standard */
  /*        deviation lambda_controls*(1+scc_offset)/(j+scc_offset). So lag 1 has */
  /*        standard deviation lambda_controls at either frequency; quarterly */
  /*        gives (1/3)/j, and monthly 1/(j+2), which converges to the quarterly */
  /*        prior at matching horizons (monthly lag 3k vs quarterly lag k). */
  /*    Shape prior and other priors */
  /*      smoothing 1, lambda_smooth 8, gamma_lr 0.99 / 0.999, peak 6 / 18, */
  /*      base 12 / 20, minnesota_variance 1, lambda_var 50, prior_iv 1, */
  /*      iv_prior_mean 1, iv_prior_var 0.5^2, impact_prior 1, lambda_impact 0.5, */
  /*      lambda_impact_others 15, sign_lag -1, sign_restrictions [] */
  /*      uninformative 0 (1 = the paper's uninformative prior: no shape prior, */
  /*        impact priors or sign restrictions, and no first-stage prior with */
  /*        IV, i.e., smoothing 0, impact_prior 0, sign_lag -1, prior_iv 0, with */
  /*        minnesota_lr and minnesota_lags 0; only the priors on the residual */
  /*        variance and on the serial correlation control's coefficients stay */
  /*        proper, plus the regime-difference and threshold priors in the regimes */
  /*        model. Setting any of those options to a conflicting value is an */
  /*        error. prior_only is not allowed, since the impulse responses then */
  /*        have an essentially flat prior) */
  /*    Sampler and output */
  /*      N0 25, MM 475, seed [] (none), verbose true, show_progress true, */
  /*      print_every 500 */
  /*    Defaults that differ for the regimes model (smooth-transition regime */
  /*    switching), matching the paper's nonlinear baseline (except where the */
  /*    threshold prior is centred: the median by default, the percentile of */
  /*    zero in the paper and the NZ run script) */
  /*      ld 1, ps 1, normalize 1 (0 if proxy_first 0), sign_lag 0, N0 1000, */
  /*      MM 3000 */
  /*    Regimes model only. Values are in the transition variable's original */
  /*    units and percentiles in percent (e.g. 50 for the median) */
  /*      estimate_threshold true, logistic_gamma 3 (transition smoothness, on */
  /*      the transition variable divided by its standard deviation), */
  /*      threshold_level [] (imposed threshold as a value) or */
  /*      threshold_level_pct [] (as a percentile); used as the threshold when */
  /*      estimate_threshold is false, for the classical LP comparison, and as */
  /*      the starting value when estimated. An imposed threshold must be */
  /*      between the 10th and 90th percentiles. If neither is set: the median */
  /*      (imposed) or the prior's centre (estimated). The NZ run script sets */
  /*      threshold_level 0. */
  /*      threshold_prior 'informative' (Beta prior on the threshold's */
  /*      percentile with concentration a0_beta+b0_beta = 200, which avoids */
  /*      estimates piling up at the edges in small samples) or 'flat' (flat */
  /*      prior on the threshold's percentile between trimming bounds), */
  /*      threshold_prior_center_pct [] or threshold_prior_center_value [] (for */
  /*      'informative': the prior's centre as a percentile, e.g. 50, or as a */
  /*      value; it must be between the 10th and 90th percentiles. If neither is */
  /*      set, beta_center_zero 1 centres it at the percentile where the */
  /*      transition variable is 0; otherwise (beta_center_zero 0, the default) */
  /*      at a0_beta/(a0_beta+b0_beta), i.e., the median; the NZ run script sets */
  /*      threshold_prior_center_value 0), threshold_trim [] (percent of */
  /*      observations trimmed at each end of the threshold's range: 10 for */
  /*      'flat', 0 for 'informative'), threshold_prior_space 'percentile' (the */
  /*      Beta or flat prior is literally on the threshold's percentile, */
  /*      interpolating between the sorted data; 'level' is the version behind */
  /*      the paper's results before December 2026, which used the Beta density */
  /*      at the empirical percentile as a density over the threshold's value), */
  /*      threshold_flat_fallback false (true: with 'flat', if the posterior */
  /*      piles up at an end of the range, re-estimate with the informative */
  /*      prior and report that instead, keeping the flat-prior results in */
  /*      est.flat; false reports the flat-prior results with a warning), */
  /*      a0_beta 100, b0_beta 100, beta_center_zero 0, threshold_sampler */
  /*      'collapsed' (partially collapsed Griddy Gibbs; 'griddy' and 'mh' are */
  /*      alternatives), collapsed_ngrid 150, griddy_ngrid 2000, grid_spacing '' */
  /*      ('percentile' for 'collapsed', 'level' for 'griddy'), */
  /*      threshold_loglik_horizons 0 (impact regressions only; 0:h_max uses */
  /*      every horizon), threshold_loglik_weight 1, threshold_lower [] and */
  /*      threshold_upper [] (limits of the threshold's range, original units; */
  /*      [] = the threshold_trim and 100-threshold_trim percentiles of the */
  /*      transition variable, i.e., its min and max with no trimming), lambda_regime_diff 4 (prior SD of the */
  /*      difference between regimes' coefficients on non-shock regressors other */
  /*      than the intercept; Inf = off), regime_diff_intercept false, */
  /*      proposal_scale 0.00025 and t_nu 3 (for 'mh') */
  /*    Advanced / legacy (not needed for the paper's specifications) */
  /*      sc_orders [] (orders of the three serial correlation diagnostics; */
  /*      [] = [1, L+1, L+4] for L lagged previous-horizon disturbances, e.g. */
  /*      [1 2 5] with one lag; set [1 2 5] to compare runs with more lags), */
  /*      scc_origin 'same' ('next' reproduces the pre-November-2026 control */
  /*      with long differences), scc_control 'disturbance' ('projection_error' */
  /*      is the alternative in the paper's footnote), minnesota_lr 0, */
  /*      lambda_irf 30 (overridden by smoothing=1), minnesota_lags 0, */
  /*      lambda_lags 1, horizon_expand 0 */
  /*  Catch misspelled or unknown options (MATLAB only) */
  /*  Frequency */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->prior_only = opts->prior_only;

  /*  Number of lagged previous-horizon disturbances (old name: control_truncation) */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  if (!(opts->scc_lags >= 1.0) || !(opts->scc_lags == floor(opts->scc_lags))) {
    c_rtErrorWithMessageID(c_emlrtRTEI.fName, c_emlrtRTEI.lineNo);
  }

  /*  Frequency-dependent defaults */
  /*  Model-dependent defaults */
  /*  Build the full settings struct (fields are only written here, never read) */
  /*  Data and specification */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->block_exogenous_controls->size[0] * o->
    block_exogenous_controls->size[1];
  o->block_exogenous_controls->size[0] = opts->block_exogenous_controls->size[0];
  o->block_exogenous_controls->size[1] = opts->block_exogenous_controls->size[1];
  emxEnsureCapacity_real_T(o->block_exogenous_controls, loop_ub);
  loop_ub = opts->block_exogenous_controls->size[0] *
    opts->block_exogenous_controls->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->block_exogenous_controls->data[i] = opts->block_exogenous_controls->
      data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = o->dummies->size[0] * o->dummies->size[1];
  o->dummies->size[0] = opts->dummies->size[0];
  o->dummies->size[1] = opts->dummies->size[1];
  emxEnsureCapacity_real_T(o->dummies, loop_ub);
  loop_ub = opts->dummies->size[0] * opts->dummies->size[1];
  for (i = 0; i < loop_ub; i++) {
    o->dummies->data[i] = opts->dummies->data[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->dummy_equations.size[0] = opts->dummy_equations.size[0];
  o->dummy_equations.size[1] = opts->dummy_equations.size[1];
  loop_ub = opts->dummy_equations.size[0] * opts->dummy_equations.size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->dummy_equations.data[0], &opts->dummy_equations.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  b_loop_ub = opts->dummies1->size[0];
  loop_ub = o->dummies1->size[0];
  o->dummies1->size[0] = opts->dummies1->size[0];
  emxEnsureCapacity_real_T(o->dummies1, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies1->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  b_loop_ub = opts->dummies2->size[0];
  loop_ub = o->dummies2->size[0];
  o->dummies2->size[0] = opts->dummies2->size[0];
  emxEnsureCapacity_real_T(o->dummies2, loop_ub);
  for (i = 0; i < b_loop_ub; i++) {
    o->dummies2->data[i] = 0.0;
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->proxy_first = opts->proxy_first;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->p = opts->p;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->h_max = opts->h_max;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->normalize = opts->normalize;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->c_level = opts->c_level;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ld = opts->ld;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->ps = opts->ps;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->trend = opts->trend;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->leads = opts->leads;

  /*  Serial correlation control */
  o->scc_lags = opts->scc_lags;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->mean_decay = opts->mean_decay;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->scc_offset = opts->scc_offset;

  /*  Shape prior and other priors */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_smooth = opts->lambda_smooth;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->gamma_lr = opts->gamma_lr;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->peak = opts->peak;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->base = opts->base;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->lambda_impact = opts->lambda_impact;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->sign_lag = opts->sign_lag;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  loop_ub = opts->sign_restrictions.size[0];
  o->sign_restrictions.size[0] = opts->sign_restrictions.size[0];
  if (loop_ub - 1 >= 0) {
    memcpy(&o->sign_restrictions.data[0], &opts->sign_restrictions.data[0],
           (unsigned int)loop_ub * sizeof(double));
  }

  /*  Sampler and output */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->N0 = opts->N0;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->MM = opts->MM;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->seed = opts->seed;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->print_every = opts->print_every;

  /*  Advanced / legacy */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->scc_origin[0] = 's';
  o->scc_origin[1] = 'a';
  o->scc_origin[2] = 'm';
  o->scc_origin[3] = 'e';

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /*  Regimes model only */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->estimate_threshold = opts->estimate_threshold;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->logistic_gamma = opts->logistic_gamma;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level.size[0] = 1;
  o->threshold_level.size[1] = 1;
  o->threshold_level.data[0] = opts->threshold_level.data[0];

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_level_pct.size[0] = opts->threshold_level_pct.size[0];
  o->threshold_level_pct.size[1] = 1;
  if (opts->threshold_level_pct.size[0] - 1 >= 0) {
    o->threshold_level_pct.data[0] = opts->threshold_level_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior.size[0] = 1;
  loop_ub = opts->threshold_prior.size[1];
  o->threshold_prior.size[1] = opts->threshold_prior.size[1];
  memcpy(&o->threshold_prior.data[0], &opts->threshold_prior.data[0], (unsigned
          int)loop_ub * sizeof(char));

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_pct.size[0] = opts->threshold_prior_center_pct.size
    [0];
  o->threshold_prior_center_pct.size[1] = 1;
  if (opts->threshold_prior_center_pct.size[0] - 1 >= 0) {
    o->threshold_prior_center_pct.data[0] =
      opts->threshold_prior_center_pct.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_prior_center_value.size[0] =
    opts->threshold_prior_center_value.size[0];
  o->threshold_prior_center_value.size[1] = 1;
  if (opts->threshold_prior_center_value.size[0] - 1 >= 0) {
    o->threshold_prior_center_value.data[0] =
      opts->threshold_prior_center_value.data[0];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_trim = opts->threshold_trim;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->a0_beta = opts->a0_beta;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->b0_beta = opts->b0_beta;

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  for (i = 0; i < 9; i++) {
    o->threshold_sampler[i] = opts->threshold_sampler[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  for (i = 0; i < 10; i++) {
    o->grid_spacing[i] = opts->grid_spacing[i];
    o->threshold_prior_space[i] = opts->threshold_prior_space[i];
  }

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_lower.size[0] = 1;
  o->threshold_lower.size[1] = 1;
  o->threshold_lower.data[0] = opts->threshold_lower.data[0];

  /* GETOPT  Return opts.(field) if present, else default. */
  /*  */
  /* Small shared option-parsing helper used throughout both codebases (the */
  /* _run.m scripts, the _replication.m scripts, both *_core.m samplers, and */
  /* the replication driver/wrapper BLP_replication_run.m/ */
  /* run_one_replication_case.m) to read a case_opts/opts field with a */
  /* fallback default. Lives here in _func/ (on the path via each top-level */
  /* script's own addpath([pwd '/_func/']), or BLP_replication_run.m's own */
  /* addpath for the driver and its wrapper) rather than duplicated as a */
  /* local function in multiple files, so there is exactly one copy to */
  /* maintain. */
  o->threshold_upper.size[0] = 1;
  o->threshold_upper.size[1] = 1;
  o->threshold_upper.data[0] = opts->threshold_upper.data[0];

  /*  Internal settings derived by blp_estimate.m (passed on to the core) */
}

/* End of code generation (blp_defaults.c) */
