function o = relevant_settings_fcn(o)
%RELEVANT_SETTINGS_FCN  Drops settings that cannot affect the results of this
%   run, so the settings list at the end of results.txt only shows what
%   matters: settings of the other model, internal settings, output-only
%   settings, and options that are switched off or unused given the others
%   (e.g., the prior on extra lagged disturbances with scc_lags = 1, or the
%   threshold prior when the threshold is fixed).
regimes = isfield(o, 'estimate_threshold');
drop = {'verbose','show_progress','print_every','norm_sign','l','n_x','orthogonalize'};
if isfield(o, 'dummies') && (isempty(o.dummies) || ~any(o.dummies(:) ~= 0)), drop = [drop, {'dummies','dummy_equations'}]; end
if isfield(o, 'dummy_equations') && isempty(o.dummy_equations), drop = [drop, {'dummy_equations'}]; end
if isfield(o, 'sc_orders') && isempty(o.sc_orders), drop = [drop, {'sc_orders'}]; end
if isfield(o, 'dummies1') && ~any(o.dummies1(:) ~= 0), drop = [drop, {'dummies1'}]; end
if isfield(o, 'dummies2') && ~any(o.dummies2(:) ~= 0), drop = [drop, {'dummies2'}]; end
if regimes
    drop = [drop, {'iv','prior_iv','iv_prior_mean','iv_prior_var','scc_control'}];
    if ~o.estimate_threshold
        drop = [drop, {'threshold_prior','threshold_prior_space','threshold_prior_center_pct','threshold_prior_center_value','threshold_trim','threshold_flat_fallback', ...
            'a0_beta','b0_beta','beta_center_zero','threshold_sampler','collapsed_ngrid', ...
            'griddy_ngrid','grid_spacing','threshold_loglik_horizons','threshold_loglik_weight', ...
            'threshold_lower','threshold_upper','proposal_scale','t_nu'}];
    else
        if ~strcmp(o.threshold_sampler, 'collapsed'), drop = [drop, {'collapsed_ngrid'}]; end
        if ~strcmp(o.threshold_sampler, 'griddy'),    drop = [drop, {'griddy_ngrid'}]; end
        if ~strcmp(o.threshold_sampler, 'mh'),        drop = [drop, {'proposal_scale','t_nu'}]; end
        if strcmp(o.threshold_sampler, 'mh'),         drop = [drop, {'grid_spacing'}]; end
    end
    if isempty(o.threshold_level_pct), drop = [drop, {'threshold_level_pct'}]; end
    if isfield(o, 'threshold_prior')
        if strcmp(o.threshold_prior, 'flat') %a0_beta = b0_beta = 1 and no centre
            drop = [drop, {'a0_beta','b0_beta','beta_center_zero','threshold_prior_center_pct','threshold_prior_center_value'}];
        else
            if isempty(o.threshold_prior_center_pct), drop = [drop, {'threshold_prior_center_pct'}]; end
            if isempty(o.threshold_prior_center_value), drop = [drop, {'threshold_prior_center_value'}]; end
            if ~isempty(o.threshold_prior_center_pct) || ~isempty(o.threshold_prior_center_value) || o.beta_center_zero == 0, drop = [drop, {'beta_center_zero'}]; end
            if isfield(o, 'threshold_flat_fallback'), drop = [drop, {'threshold_flat_fallback'}]; end
        end
        if isempty(o.threshold_trim), drop = [drop, {'threshold_trim'}]; end
    end
    if o.lambda_regime_diff == Inf, drop = [drop, {'regime_diff_intercept'}]; end
else
    if o.iv == 0, drop = [drop, {'prior_iv','iv_prior_mean','iv_prior_var'}]; end
end
if o.ac == 0
    drop = [drop, {'scc_lags','minnesota_controls','lambda_controls','mean_decay','scc_offset','scc_origin','scc_control'}];
elseif o.scc_lags == 1
    drop = [drop, {'mean_decay','scc_offset'}]; %only lag 1 enters (prior mean 1, sd lambda_controls)
end
if o.minnesota_controls == 0, drop = [drop, {'lambda_controls','mean_decay','scc_offset'}]; end
if o.smoothing == 0, drop = [drop, {'lambda_smooth','gamma_lr','peak','base'}]; end
if o.minnesota_lr == 0 || o.smoothing == 1, drop = [drop, {'lambda_irf'}]; end %smoothing overrides minnesota_lr
if o.minnesota_lags == 0, drop = [drop, {'lambda_lags'}]; end
if o.minnesota_variance == 0, drop = [drop, {'lambda_var','horizon_expand'}]; end
if o.impact_prior == 0, drop = [drop, {'lambda_impact','lambda_impact_others'}]; end
if o.sign_lag < 0, drop = [drop, {'sign_restrictions'}]; end
if isfield(o, 'uninformative') && o.uninformative == 0, drop = [drop, {'uninformative'}]; end
if regimes && isfield(o, 'grid_spacing') && isempty(o.grid_spacing) %show the spacing actually used
    if strcmp(o.threshold_sampler, 'collapsed'), o.grid_spacing = 'percentile'; else, o.grid_spacing = 'level'; end
end
drop = unique(drop);
o = rmfield(o, drop(isfield(o, drop)));
end
