function [m, sd] = scc_prior_fcn(h, scc_lags, mean_decay, lambda_controls, scc_offset) %#codegen
%SCC_PRIOR_FCN  Prior on the coefficients on the lagged previous-horizon
%   disturbances used to control for serial correlation at horizon h > 0.
%
%   [m, sd] = SCC_PRIOR_FCN(h, scc_lags, mean_decay, lambda_controls, scc_offset)
%
%   The horizon-h regression includes min(h, scc_lags) lagged disturbances,
%   in the column order the samplers use: from the earliest included
%   horizon up to horizon h-1. For lag j (j = 1 for horizon h-1), the prior
%   mean is mean_decay^(j-1) and the prior standard deviation is
%   lambda_controls*(1+scc_offset)/(j+scc_offset):
%     quarterly (scc_offset = 0): lambda_controls/j, i.e., (1/3)/j
%     monthly   (scc_offset = 2): lambda_controls*3/(j+2), i.e., 1/(j+2),
%               the same as quarterly at lag 1 and converging to the
%               quarterly prior at matching horizons at longer lags
%   With one lag (scc_lags = 1, as in the paper), only lag 1 enters, with
%   mean 1 and standard deviation lambda_controls, at either frequency.
%
%   Used by BLP_gibbs_linear_core.m (and the regimes core), so the prior is
%   set in one place.

first = 0;                 % earliest horizon whose disturbance is included
if h > scc_lags
    first = h - scc_lags;
end
n = h - first;             % number of lagged disturbances
m = zeros(n,1);
sd = zeros(n,1);
for c = 1:n
    j = h - (first + c - 1);   % lag of column c (n, ..., 1)
    m(c) = mean_decay^(j-1);
    sd(c) = lambda_controls*(1+scc_offset)/(j+scc_offset);
end
end
