function [p, dpdz] = prctile_interp_fcn(z, tau)
%PRCTILE_INTERP_FCN  Percentile of tau in the sample z, interpolating
%   linearly between the sorted data (the smallest value is percentile 0,
%   the largest 1, and the k-th smallest (k-1)/(T-1); tied values share
%   their average), and its derivative with respect to tau. Used to put the
%   threshold prior literally on the percentile (threshold_prior_space =
%   'percentile'): a prior density pi(p) on the percentile is the density
%   pi(p(tau))*dpdz(tau) over the threshold's value tau. Values of tau
%   outside the data are given percentile 0 or 1 and derivative 0.
%
%   [p, dpdz] = PRCTILE_INTERP_FCN(z, tau)
zs = sort(z(:));
T = numel(zs);
pz = linspace(0,1,T)';
[zu, ~, ic] = unique(zs);
pu = accumarray(ic, pz)./accumarray(ic, 1); %tied values share their average percentile
p = zeros(size(tau)); dpdz = zeros(size(tau));
for j = 1:numel(tau)
    t = tau(j);
    if t <= zu(1)
        p(j) = pu(1) * (t == zu(1));
        if t == zu(1) && numel(zu) > 1, dpdz(j) = (pu(2)-pu(1))/(zu(2)-zu(1)); end
    elseif t >= zu(end)
        p(j) = 1 - (1-pu(end)) * (t > zu(end));
        if t == zu(end) && numel(zu) > 1, dpdz(j) = (pu(end)-pu(end-1))/(zu(end)-zu(end-1)); end
        if t > zu(end), p(j) = 1; end
    else
        k = find(zu <= t, 1, 'last');
        dpdz(j) = (pu(k+1)-pu(k))/(zu(k+1)-zu(k));
        p(j) = pu(k) + (t-zu(k))*dpdz(j);
    end
end
end
