Gibbs-sampling Bayesian Local Projections (BLP): MATLAB code

If you use this BLP method and code, please cite "Diminishing Monetary Potency
under Fiscal Dominance: A Bayesian Local Projections Perspective" by Naveed
Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming).

GETTING STARTED
  Linear BLP:    run BLP_Gibbs_linear_NZ_run.m (the paper's New Zealand
                 application, with a comment on every setting) or
                 BLP_Gibbs_linear_run.m (a monthly example: U.S. industrial
                 production and trade policy uncertainty).
  Regime-switching (smooth transition) BLP:
                 run BLP_Gibbs_regimes_NZ_run.m (fiscal regimes in New
                 Zealand, with the threshold estimated).
  To use your own data, copy a run script and change the data section and
  settings.

FILES
  Run scripts    load data, set options, call the three functions below
  blp_estimate.m / blp_regimes_estimate.m   all estimation, returning a
                 results struct (no figures or files)
  blp_plot.m / blp_regimes_plot.m           figures
  blp_report.m / blp_regimes_report.m       results.txt and Command Window
                 summary, ending with the settings that matter for the run
  blp_defaults.m every setting and its default, for both models, in one place
  BLP_gibbs_linear_core.m, BLP_gibbs_regimes_core.m   the Gibbs samplers
  _func/         helper functions (including scc_prior_fcn.m, the prior on
                 lagged previous-horizon disturbances)
  data_NZ.xlsx, indpro_tpu.xlsx   data

SETTINGS
  Settings are fields of a struct, opts. Any setting you leave out takes its
  default (listed in blp_defaults.m), including frequency-specific defaults
  when opts.monthly = 1; the regime-switching defaults are the paper's
  nonlinear baseline. A misspelled setting name stops with an error rather
  than being ignored.

  Serial correlation control: opts.scc_lags (default 1, as in the paper) is
  the number of lagged previous-horizon disturbances (old name:
  control_truncation, still accepted); horizon h uses min(h, scc_lags) of
  them. With more than one lag, lag j has prior mean mean_decay^(j-1) and
  prior standard deviation lambda_controls*(1+scc_offset)/(j+scc_offset):
  (1/3)/j for quarterly data and 1/(j+2) for monthly data by default. The
  serial correlation plots and results.txt report orders 1, L+1 and L+4 for
  L lags, so order L+1 shows whether L lags are enough; up to about h_max/2
  lags leaves horizons at which to check this.

THRESHOLD (regime-switching model)
  Values are in the transition variable's original units; percentiles are
  in percent (e.g. 50 for the median).
  Imposed: opts.estimate_threshold = false, with opts.threshold_level (a
  value) or opts.threshold_level_pct (a percentile, e.g. 20); default: the
  median. It must be between the 10th and 90th percentiles.
  Estimated (default), with one of two priors:
    opts.threshold_prior = 'informative' (default, as in the paper): a Beta
      prior on the threshold's percentile with concentration
      a0_beta + b0_beta (default 200), centred at
      opts.threshold_prior_center_value (a value) or
      opts.threshold_prior_center_pct (a percentile, e.g. 50 or 20);
      default: the median. The centre must be between the 10th and 90th
      percentiles. The NZ run script centres it at a value of 0, about the
      32nd percentile of cyclical debt, as in the paper.
    opts.threshold_prior = 'flat': flat prior on the threshold's percentile
      between trimming bounds, opts.threshold_trim (percent trimmed at each
      end, default 10). If the posterior piles up at an end of the range,
      the output and the figure say so, suggesting the informative prior
      with a prior mean instead (opts.threshold_flat_fallback = true
      re-estimates with the informative prior automatically).
  Both priors are on the threshold's percentile in the transition variable
  (interpolating between the sorted data); opts.threshold_prior_space =
  'level' reproduces the results before December 2026.
  Results include the IRFs in each regime, their differences across regimes
  (est.irfs_diff_regimes), the regime weights over time, the threshold
  estimate, and a figure of the threshold's posterior against its prior.

DUMMIES (e.g., Covid outliers)
  opts.dummies: T x d dummies, e.g. one per outlier date from
  _func/dummies_from_dates_fcn.m (dummies_from_dates_fcn(dates, [2020.25
  2020.5]) for 2020Q2 and 2020Q3). opts.dummy_equations: N x d 0/1 saying
  which response variables' equations each dummy enters (rows in the column
  order of the response variables), or one equation number per dummy;
  [] = every equation. Each dummy is dated at the outcome date t+h in every
  horizon's regression, so it suits brief outliers rather than lasting
  shifts. The NZ run scripts put Covid dummies in the GDP equation only.
  opts.dummies1 and opts.dummies2 (first and second variable's equation
  only) still work.

DRAWS
  Linear: 25 burn-in and 475 retained draws by default, which give results
  close to longer runs. Regime-switching: 1000 burn-in and 3000 retained
  draws, as in the paper (the paper used 1000/3000 for both).

The linear code (blp_estimate.m and what it calls) also runs the BLP web
tool, compiled with MATLAB Coder: https://crstnn.github.io/bayesian-local-projections/
