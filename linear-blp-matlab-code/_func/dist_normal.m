function val = dist_normal(x,mu0,var0)
% James Morley
% 31 July 2026
% Evaluates possibly multivariate Normal ordinate
%
%% INPUTS
%
%x        realized value
%mu0      mean of Normal
%var0     variance of Normal
%
%
%% OUTPUTS
%x        ordinate for x based on possible multivariate Normal
    

val=-0.5*length(x)*log(2*pi)-0.5*log(det(var0))-0.5*(x-mu0)'*inv(var0)*(x-mu0);

val=exp(val);