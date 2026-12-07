function val = dist_gamma(x,v0,d0)
% James Morley
% 31 July 2026
% Evaluates Gamma ordinate
%
%% INPUTS
%
%x        realized value
%v0       shape parameter
%d0       rate parameter
%
%
%% OUTPUTS
%x        ordinate for x based on Gamma
    
if v0/2 <= 1
    loggam_p = log(gamma(0.5*v0));
else
    loggam_p = gammaln(0.5*v0);
end

val=(0.5*v0)*log(0.5*d0)-loggam_p+(0.5*v0-1)*log(x)-(0.5*d0)*x;

val=exp(val);