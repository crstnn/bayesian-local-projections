function val = dist_beta(x,a0,b0)
% James Morley
% 31 July 2026
% Evaluates Beta ordinate
%
%% INPUTS
%
%x        realized value
%a0       alpha
%b0       beta
%
%
%% OUTPUTS
%x        ordinate for x based on Beta
    
logbeta_p = betaln(a0,b0);

val=-logbeta_p+(a0-1)*log(x)+(b0-1)*log(1-x);

val=exp(val);