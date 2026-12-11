function [sige2,resids] = ARp_fcn(endogenous_variables,p,dummies_all,dummy_eq,ld)
% James Morley
% Updated 25 July 2026
% AR(p) estimation of sig_ei^2 for Minnesota priors on lagged coefficients
% or residuals for serially-correlated instrument
%
%% INPUTS
%
%endogenous_variables     Endogenous variables to project
%
%
%% OUTPUTS
%sige2                   Vector of OLS residual variances from AR(4)models


coder.varsize('sige2','resids',[Inf Inf]); %MATLAB Coder: arrays grown in a loop (no effect in MATLAB)
T = length(endogenous_variables);
N = size(endogenous_variables,2); %number of endogenous variables
%Dummies (see dummy_setup_fcn.m): dummies_all is T x d and dummy_eq N x d
%(which equations each dummy enters); 0 or all-zero dummies = none
if numel(dummies_all) <= 1 || ~any(dummies_all(:) ~= 0)
    dummies_all = zeros(T,0); dummy_eq = false(N,0);
else
    if size(dummy_eq,1) ~= N || size(dummy_eq,2) ~= size(dummies_all,2)
        error('The dummies must come with an N x d map of the equations they enter: see dummy_setup_fcn.m (opts.dummies1/dummies2 are converted there).');
    end
    dummy_eq = dummy_eq ~= 0;
end
has_dummies = any(dummy_eq,2);
p_max=p;

sige2=[];
resids=[];
i=1;        %indicator for LHS variable@  
while i<=N

p = p_max; %reset back to original p if changed for long differences    

if ld == 1
    p=p_max+1;
y=endogenous_variables(p+1:T,i)-endogenous_variables(p:T-1,i);
else
y=endogenous_variables(p+1:T,i);
end
    
x=ones(T-p,1);   %constant
    j=1;
    while j<=p_max
        if ld == 1
        x=[x,endogenous_variables(p+1-j:T-j,i)-endogenous_variables(p-j:T-1-j,i)];  %lags of variable
        else
        x=[x,endogenous_variables(p+1-j:T-j,i)];  %lags of variable
        end
    j=j+1;
    end    

if has_dummies(i)
    x=[x,dummies_all(p+1:T,dummy_eq(i,:))];
end

[~,u,sigei2,~] = ols_fcn(y,x);  

sige2=[sige2;sigei2];
resid=[zeros(p,1);u];
resids=[resids,resid];
 
i=i+1;   
end