function [irf_diff_store,se_store,prmtr_point_store,b1] = CLP_diff_fcn(endogenous_variables,controls,block_exogenous_controls,shock_series,l,orthogonalize,dummies_all,dummy_eq,norm_sign,iv,h_max,p,neweywest,ld,leads,ps,trend)
% James Morley
% Updated 29 September 2026
% Calculates classical local projection estimates of changes in IRFs
%
%% INPUTS
%
%endogenous_variables     Endogenous variables to project
%controls                 Other variables to include as controls
%block_exogenous_controls Other variables to include as controls, including contemporaneous
%shock_series             Shock or instrument
%l                        Number of shocks or instrumented series
%dummies_all              T x d dummies (see dummy_setup_fcn.m; 0 for none)
%dummy_eq                 N x d 0/1: which equations each dummy enters
%norm_sign                Normalization of sign of shock(s)
%iv                       iv=1 means conduct IV instead of OLS
%h_max                    maximum horizon to consider for IRFs
%p                        # of lags of controls to include
%ld                       ld=1 means long difference specification
%nw                       nw=1 means calculate Newey West standard errors, otherwise standard OLS or IV
%ps                       ps=1 selects the Piger-Stockwell (2025) specification for the non-IV/OLS regressors below: only the response variable's own lags are first-differenced when ld=1 (other variables' lags enter in levels, in a separate trailing block), and controls/block-exogenous-control lags are left in levels rather than differenced. Only the iv==0 branch differs by ps -- the iv==1 (control-function 2SLS) branch is identical either way, so it is shared/unconditional below.
%
%trend                    (optional, default 1) 1 includes a linear time trend with the intercept; 0 drops it
%
%% OUTPUTS
%irf_diff_store           Estimated changes in impulse responses from horizon 0 to hmax
%se_store                 Standard errors for estimated IRFs
%pmrtr_point_store        vector of point estimates for all regression parameters

coder.varsize('b1','bh','bh_diff','seh','irf_diff_store','se_store','prmtr_point_store','instrumented_variables','x_other_lags',[Inf Inf]); %MATLAB Coder: arrays grown in loops (no effect in MATLAB)
iv_approach=3; %1=IV, 2=2SLS, 3=2SLSCF

if nargin < 17 || isempty(trend), trend = 1; end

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
group_size = k/l; %number of instrument columns grouped per instrumented variable/side -- 1 unless l is set below k (e.g. l=2 with several instruments per sign); see the matching definition in BLP_gibbs_linear_core.m
p_max=p;

irf_diff_store=[];
se_store=[];
prmtr_point_store=[];

x_other_lags=[]; % to store the lags of other variables (not the response variable) in levels following Piger and Stockwell(2025) -- only populated/used when ps==1

b1=[];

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

if iv == 1

    instrumented_variables = norm_sign(1)*endogenous_variables(:,1);

if l>1
instrumented_variables = [];
for m=1:l
grp = (m-1)*group_size+1:m*group_size; %side m's own group of instrument columns within shock_series
instrumented_variables = [instrumented_variables,norm_sign(m)*endogenous_variables(:,1).*any(shock_series(:,grp)>0,2)]; %any(...) unions across a side's instrument columns since they need not all be nonzero at exactly the same times
end
end

x=[instrumented_variables(p+1:T-h,:)-instrumented_variables(p:T-h-1,:),ones(T-p-h,1),repmat((1:1:T-p-h)',1,trend)];   %OCR, constant, time trend
if ~isequal(block_exogenous_controls, 0)
    x=[x,block_exogenous_controls(p+1:T-h,:)];
    if ld ==1
    x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1:T-h,:)-block_exogenous_controls(p:T-h-1,:);
    end
end
    j=1;
    while j <= p_max
        x=[x,endogenous_variables(p+1-j:T-h-j,:)];  %lags of output, inflation, and OCR
        if ld == 1
        x(:,size(x,2)-N+1:size(x,2))=endogenous_variables(p+1-j:T-h-j,:)-endogenous_variables(p-j:T-h-1-j,:);
        end
        if ~isequal(controls, 0)
            x=[x,controls(p+1-j:T-h-j,:)];
        if ld == 1
        x(:,size(x,2)-size(controls,2)+1:size(x,2))=controls(p+1-j:T-h-j,:)-controls(p-j:T-h-1-j,:);
        end
        end
        if ~isequal(block_exogenous_controls, 0)
            x=[x,block_exogenous_controls(p+1-j:T-h-j,:)];
        if ld == 1
        x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1-j:T-h-j,:)-block_exogenous_controls(p-j:T-h-1-j,:);
        end
        end
        j=j+1;
    end

z=[shock_series(p+1:T-h,:),x(:,l+1:size(x,2))];
z11=z;

if has_dummies(1)
    z11=[z11,dummies_all(p+1+h:T,dummy_eq(1,:))];
end

if leads==1
    j=1;
    while j <= min(p_max,h)
        x=[x,shock_series(p+1+j:T-h+j,:)]; %leads of MP shocks
    j=j+1;
    end
end

if has_dummies(i)
    x=[x,dummies_all(p+1+h:T,dummy_eq(i,:))];
    if i==1
        z=[z,dummies_all(p+1+h:T,dummy_eq(1,:))];
    else
        z=[z11,dummies_all(p+1+h:T,dummy_eq(i,:) & ~dummy_eq(1,:))]; %z11 already includes the first equation's dummies
    end
end

if h > 0
         y=y-(instrumented_variables(p+1:T-h,:)-instrumented_variables(p:T-h-1,:))*bh(size(bh,1),1:l)'; %subtract off level effect of MP shock to estimate change in parameter
end

if iv_approach==1
[b,u,~,se,x_hat] = iv_fcn(y,x,z);
elseif iv_approach==2
[b,b1,u,~,se,x_hat] = tsls_fcn(y,x,z,i,h,b1,z11,l);
else
[b,b1,u,~,se,x_hat] = tslscf_fcn(y,x,z,i,h,b1,z11,l,orthogonalize,k);
end
x = x_hat; %use fitted x for Newey West correction with IV estimates

else

if ps == 1

x=[shock_series(p+1:T-h,:),ones(T-p-h,1),repmat((1:1:T-p-h)',1,trend)];   %mp shock, constant, time trend@

if ~isequal(block_exogenous_controls, 0)
    x=[x,block_exogenous_controls(p+1:T-h,:)];  % contemporaneous values of Block Exogenous controls in levels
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

        if ~isequal(controls, 0)
            x=[x,controls(p+1-j:T-h-j,:)];
        end
        if ~isequal(block_exogenous_controls, 0)
            x=[x,block_exogenous_controls(p+1-j:T-h-j,:)]; %lags of Block Exogenous controls
        end
        if leads==1
            x=[x,shock_series(p+1-j:T-h-j,:)];
        end
        j=j+1;
    end

x=[x,x_other_lags];
x_other_lags=[];

else

x=[shock_series(p+1:T-h,:),ones(T-p-h,1),repmat((1:1:T-p-h)',1,trend)];   %mp shock, constant, time trend@
if ~isequal(block_exogenous_controls, 0)
    x=[x,block_exogenous_controls(p+1:T-h,:)];
    if ld ==1
    x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1:T-h,:)-block_exogenous_controls(p:T-h-1,:);
    end
end
    j=1;
    while j <= p_max
        x=[x,endogenous_variables(p+1-j:T-h-j,:)];  %lags of output, inflation, and OCR
        if ld == 1
        x(:,size(x,2)-N+1:size(x,2))=endogenous_variables(p+1-j:T-h-j,:)-endogenous_variables(p-j:T-h-1-j,:);
        end
        if ~isequal(controls, 0)
            x=[x,controls(p+1-j:T-h-j,:)];
        if ld == 1
        x(:,size(x,2)-size(controls,2)+1:size(x,2))=controls(p+1-j:T-h-j,:)-controls(p-j:T-h-1-j,:);
        end
        end
        if ~isequal(block_exogenous_controls, 0)
            x=[x,block_exogenous_controls(p+1-j:T-h-j,:)];
        if ld == 1
        x(:,size(x,2)-size(block_exogenous_controls,2)+1:size(x,2))=block_exogenous_controls(p+1-j:T-h-j,:)-block_exogenous_controls(p-j:T-h-1-j,:);
        end
        end
        if leads==1
            x=[x,shock_series(p+1-j:T-h-j,:)];
        end
        j=j+1;
    end

end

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
         y=y-shock_series(p+1:T-h,:)*bh(size(bh,1),1:k)'; %subtract off level effect of MP shock to estimate change in parameter
end

[b,u,~,se] = ols_fcn(y,x);

end

if neweywest == 1
    se = neweywest_fcn(x,b,u,h);
end

if iv==1 && iv_approach==3
    b = b(1:length(b)-l);
    se = se(1:length(se)-l);
end

if has_dummies(i)
    b = b(1:length(b)-nnz(dummy_eq(i,:)));
    se = se(1:length(se)-nnz(dummy_eq(i,:)));
end

if leads==1 && h>0
    b = b(1:length(b)-k*min(p_max,h));
    se = se(1:length(se)-k*min(p_max,h));
end

bh=[bh;b(1:l)'];
bh_diff=[bh_diff;b(1:l)'];
if h>0
    bh(size(bh,1),1:l)=bh(size(bh,1)-1,1:l)+bh_diff(size(bh_diff,1),1:l);
end
seh=[seh;se(1:l)'];

prmtr_point_store = [prmtr_point_store;b'];


h=h+1;
end

irf_diff_store=[irf_diff_store,bh_diff];
se_store=[se_store,seh];

i=i+1;
end

