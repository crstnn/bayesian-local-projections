function [irf_diff_store,se_store,prmtr_point_store] = CLP_logistic_smoothing_diff_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,dummies_all,dummy_eq,norm_sign,regime_indicator,logistic_gamma,threshold_level,h_max,p,neweywest,ld,leads,ps,trend)
% James Morley
% Updated 29 September 2026
% Calculates classical local projection estimates of changes in IRFs with logistic smoothing
%
%% INPUTS
%
%endogenous_variables     Endogenous variables to project
%controls                 Other variables to include as controls
%shock_series             Shock or instrument
%dummies_all              T x d dummies (see dummy_setup_fcn.m; 0 for none)
%dummy_eq                 N x d 0/1: which equations each dummy enters
%norm_sign                Normalization of sign of shock(s)
%regime_indicator         Variable that drives transition of parameters between regimes
%logistic_gamma           smoothing parameter
%threshold_level          threshold parameter%h_max                    maximum horizon to consider for IRFs
%p                        # of lags of controls to include
%nw                       nw=1 means calculate Newey West standard errors,otherwise standard OLS or IV
%ld                       ld=1 means long difference specification
%leads                    leads=1 means include some min(h,p) leads, no longer SUR unless residuals uncorrelated
%ps                       ps=1 selects the Piger-Stockwell (2025) specification for the regressors below: only the response variable's own lags are first-differenced when ld=1 (other variables' lags enter in levels, in a separate trailing block), and controls/block-exogenous-control lags are left in levels rather than differenced.
%
%
%trend                    (optional, default 1) 1 includes a linear time trend with the intercept; 0 drops it
%% OUTPUTS
%irf_diff_store           Estimated changes in impulse responses from horizon 0 to hmax
%se_store                 Standard errors for estimated IRFs
%pmrtr_point_store        vector of point estimates for all regression parameters

if nargin < 17 || isempty(trend), trend = 1; end
coder.varsize('bh','bh_diff','seh','irf_diff_store','se_store','prmtr_point_store','x_other_lags',[Inf Inf]); %MATLAB Coder: arrays grown in loops (no effect in MATLAB)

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
k=size(shock_series,2); %number of shocks series
p_max=p;

irf_diff_store=[];
se_store=[];
prmtr_point_store=[];

x_other_lags=[]; % to store the lags of other variables (not the response variable) in levels following Piger and Stockwell(2025) -- only populated/used when ps==1

i=1;        %indicator for LHS variable
while i <= N

bh=[];
bh_diff=[];
seh=[];

h=0;  %horizon for LP
while h <= h_max

p = p_max; %reset back to original p if changed for long differences

if ld == 1
    p=p_max+1;
y=endogenous_variables(p+1+h:T,i)-endogenous_variables(p+1-1:T-h-1,i);
else
y=endogenous_variables(p+1+h:T,i);
end

if ps == 1

x=[shock_series(p+1:T-h,1:k),ones(T-p-h,1),repmat((1:1:T-p-h)',1,trend)];   %mp shock, constant, time trend@
if ~isequal(block_exogenous_controls,0)
    x=[x,block_exogenous_controls(p+1:T-h,:)];
end
    j=1;
    while j <= p_max
        if ld == 1
            x=[x,endogenous_variables(p+1-j:T-h-j,i)-endogenous_variables(p-j:T-h-1-j,i)]; % for first difference of response variables
        end

         if i == 1
            x_other_lags = [x_other_lags endogenous_variables(p+1-j:T-h-j,i+1:N)]; % for OCR, includes levels of all variables except OCR
         else
            x_other_lags = [x_other_lags endogenous_variables(p+1-j:T-h-j,1:i-1) endogenous_variables(p+1-j:T-h-j,i+1:N)];% includes levels of all variables except the response variable (other than OCR)
         end

         if ~isequal(controls,0)
            x=[x,controls(p+1-j:T-h-j,:)];
        end
        if ~isequal(block_exogenous_controls,0)
            x=[x,block_exogenous_controls(p+1-j:T-h-j,:)];
        end
        if leads==1
            x=[x,shock_series(p+1-j:T-h-j,:)];
        end
        j=j+1;
    end

x=[x,x_other_lags];
x_other_lags=[];

else

x=[shock_series(p+1:T-h,1:k),ones(T-p-h,1),repmat((1:1:T-p-h)',1,trend)];   %mp shock, constant, time trend@
if ~isequal(block_exogenous_controls,0)
    x=[x,block_exogenous_controls(p+1:T-h,:)];
    if ld ==1
    x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1:T-h,:)-block_exogenous_controls(p:T-h-1,:);
    end
end
    j=1;
    while j <= p_max
        x=[x,endogenous_variables(p+1-j:T-h-j,1:N)];  %lags of output, inflation, and OCR
        if ld == 1
        x(:,size(x,2)-N+1:size(x,2))=endogenous_variables(p+1-j:T-h-j,1:N)-endogenous_variables(p-j:T-h-1-j,1:N);
        end
        if ~isequal(controls,0)
            x=[x,controls(p+1-j:T-h-j,:)];
            if ld == 1
            x(:,size(x,2)-size(controls,2)+1:size(x,2))=controls(p+1-j:T-h-j,:)-controls(p-j:T-h-1-j,:);
            end
        end
        if ~isequal(block_exogenous_controls,0)
            x=[x,block_exogenous_controls(p+1-j:T-h-j,:)];
            if ld == 1
            x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1-j:T-h-j,:)-block_exogenous_controls(p-j:T-h-1-j,:); %was duplicated in a nested if ld==1 block here (harmless -- same value assigned twice) in the pre-merge file; collapsed to a single assignment
            end
        end
        if leads==1
            x=[x,shock_series(p+1-j:T-h-j,:)];
        end
        j=j+1;
    end

end

n_x=size(x,2);

F_0 = exp(-logistic_gamma*(regime_indicator(p+1:T-h)-threshold_level));
F_0 = F_0./(1+F_0);
F_1 = 1-F_0;

x=[F_0.*x,F_1.*x];

if leads==1
    j=1;
    while j <= min(p_max,h)
        x=[x,shock_series(p+1+j:T-h+j,:)]; %leads of MP shocks
    j=j+1;
    end
end

if has_dummies(i)
    x=[x,dummies_all(p+1+h:T,dummy_eq(i,:))];
end

if h > 0
         y=y-shock_series(p+1:T-h,1:k)*bh(size(bh,1),1:k)'; %subtract off level effect of MP shock to estimate change in parameter
         y=y-shock_series(p+1:T-h,1:k)*bh(size(bh,1),k+1:k+k)';
end


if size(x,1) > size(x,2)
    [b,u,~,se] = ols_fcn(y,x);
    if neweywest == 1
        se = neweywest_fcn(x,b,u,h);
    end
else %more regressors than observations: coefficients as in ols_fcn, standard errors undefined (MATLAB Coder: avoids the square root of a negative variance)
    b = (x'*x)\(x'*y);
    se = NaN(size(x,2),1);
end

if has_dummies(i)
    b = b(1:length(b)-nnz(dummy_eq(i,:)));
    se = se(1:length(se)-nnz(dummy_eq(i,:)));
end

if leads==1 && h>0
    b = b(1:length(b)-k*min(p_max,h));
    se = se(1:length(se)-k*min(p_max,h));
end

bh=[bh;[b(1:k)',b(n_x+1:n_x+k)']];
bh_diff=[bh_diff;b(1:k)',b(n_x+1:n_x+k)'];
if h>0
    bh(size(bh,1),:)=bh(size(bh,1)-1,:)+bh_diff(size(bh_diff,1),:);
end
seh=[seh;[se(1:k)',se(n_x+1:n_x+k)']];

prmtr_point_store = [prmtr_point_store;b'];

h=h+1;
end

irf_diff_store=[irf_diff_store,bh_diff];
se_store=[se_store,seh];

i=i+1;
end
