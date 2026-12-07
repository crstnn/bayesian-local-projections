function val = dist_studt_d_mv(x,mu0,var0,nu0)
% James Morley
% 31 July 2026
% Evaluates possibly multivariate Student t ordinate
%
%% INPUTS
%
%x        realized value
%mu0      location
%var0     scale
%nu0      degrees of freedom
%
%
%% OUTPUTS
%x        ordinate for x based on possible multivariate Student t
    

if nu0/2 <= 1
lognu=log(gamma(0.5*nu0));
else
lognu=gammaln(0.5*nu0);
end

if ((nu0+length(mu0))/2)<=1
lognup=log(gamma(0.5*(nu0+length(mu0))));
else
lognup=gammaln(0.5*(nu0+length(mu0)));
end

val = lognup - 0.5*log(det(var0))-0.5*length(var0)*log(nu0*pi) - lognu - 0.5*(nu0+length(var0))*log(1+(1/nu0))*(x-mu0)'*inv(var0)*(x-mu0);

val=exp(val);