Gibbs-sampling Bayesian Local Projections (BLP): linear MATLAB code

If you use this BLP method and code, please cite "Diminishing Monetary Potency
under Fiscal Dominance: A Bayesian Local Projections Perspective" by Naveed
Javed and James Morley, 2026, RBNZ Discussion Paper (forthcoming).

GETTING STARTED
  Run BLP_Gibbs_linear_NZ_run.m (the paper's New Zealand application, with a
  comment on every setting) or BLP_Gibbs_linear_run.m (a monthly example:
  U.S. industrial production and trade policy uncertainty). To use your own
  data, copy one of these and change the data section and settings.

FILES
  BLP_Gibbs_linear_NZ_run.m   NZ application: loads data, sets options, calls
                              the three functions below
  BLP_Gibbs_linear_run.m      monthly example
  blp_estimate.m              all estimation: classical LP and BLP, returns a
                              results struct (no figures or files)
  blp_plot.m                  figures
  blp_report.m                results.txt and Command Window summary, ending
                              with every setting used
  blp_defaults.m              every setting and its default, in one place
  BLP_gibbs_linear_core.m     the Gibbs sampler (called by blp_estimate.m)
  _func/                      helper functions (including scc_prior_fcn.m, the
                              prior on lagged previous-horizon disturbances)
  data_NZ.xlsx, indpro_tpu.xlsx   data for the two run scripts

SETTINGS
  Settings are fields of a struct, opts, passed to blp_estimate. Any setting
  you leave out takes its default (listed in blp_defaults.m), including
  frequency-specific defaults when opts.monthly = 1. A misspelled setting name
  stops with an error rather than being ignored.

  Serial correlation control: opts.scc_lags (default 1, as in the paper) is
  the number of lagged previous-horizon disturbances (old name:
  control_truncation, still accepted). With more than one lag, lag j has
  prior mean mean_decay^(j-1) and prior standard deviation
  lambda_controls*(1+scc_offset)/(j+scc_offset): (1/3)/j for quarterly data
  and 1/(j+2) for monthly data by default. Horizon h uses min(h, scc_lags)
  lags. The serial correlation plots and results.txt report orders 1, L+1
  and L+4 for L lags, so order L+1 shows whether L lags are enough; up to
  about h_max/2 lags leaves horizons at which to check this.

DRAWS
  The defaults are 25 burn-in and 475 retained draws (500 in total), which
  give results close to longer runs because the draws are close to
  independent. For more precise bands, set opts.N0 and opts.MM higher; the
  paper used 1000 burn-in and 3000 retained draws.

The same code (blp_estimate.m and what it calls) runs the BLP web tool,
compiled with MATLAB Coder: https://crstnn.github.io/bayesian-local-projections/
