function [dummies_all, dummy_eq] = dummy_setup_fcn(dummies, dummy_equations, dummies1, dummies2, T, N) %#codegen
%DUMMY_SETUP_FCN  Combines the dummy-variable settings into one T x d matrix
%   of dummies and an N x d logical map of which response variables'
%   equations each dummy enters.
%
%   [dummies_all, dummy_eq] = DUMMY_SETUP_FCN(dummies, dummy_equations, dummies1, dummies2, T, N)
%
%   dummies          T x d dummies (e.g., one column per outlier date, made
%                    with dummies_from_dates_fcn.m); [] or zeros for none
%   dummy_equations  N x d 0/1: row i says which dummies enter the equation
%                    for response variable i; a 1 x d or d x 1 vector of
%                    equation numbers (each dummy in one equation) is also
%                    accepted; [] = every dummy in every equation
%   dummies1         legacy: dummies for the first variable's equation only
%                    (the ZLB dummies in the NZ application)
%   dummies2         legacy: dummies for the second variable's equation only
%                    (the Covid dummies in the NZ application)
%
%   The legacy dummies come first, so dummies1/dummies2 give exactly the same
%   regressions as before. A set that is all zeros is left out. Each dummy
%   is dated at the outcome date t+h in every horizon's regression.
coder.varsize('dummies_all','dummy_eq',[Inf Inf]);
dummies_all = zeros(T,0);
dummy_eq = false(N,0);
if numel(dummies1) > 1 && any(dummies1(:) ~= 0)
    d1 = size(dummies1,2);
    m1 = false(N,d1); m1(1,:) = true;
    dummies_all = [dummies_all, dummies1];
    dummy_eq = [dummy_eq, m1];
end
if numel(dummies2) > 1 && any(dummies2(:) ~= 0)
    if N < 2
        error('opts.dummies2 enters the second variable''s equation, but there is only one response variable; use opts.dummies with opts.dummy_equations instead.');
    end
    d2 = size(dummies2,2);
    m2 = false(N,d2); m2(2,:) = true;
    dummies_all = [dummies_all, dummies2];
    dummy_eq = [dummy_eq, m2];
end
if ~isempty(dummies) && any(dummies(:) ~= 0)
    if size(dummies,1) ~= T
        error('opts.dummies must have one row per observation (%d rows; the data have %d).', size(dummies,1), T);
    end
    d = size(dummies,2);
    if isempty(dummy_equations)
        m = true(N,d); %every dummy in every equation
    elseif isvector(dummy_equations) && numel(dummy_equations) == d && ~(size(dummy_equations,1) == N && size(dummy_equations,2) == d)
        m = false(N,d); %equation numbers, one per dummy
        for j = 1:d
            if dummy_equations(j) > N || dummy_equations(j) ~= round(dummy_equations(j))
                error('opts.dummy_equations: equation numbers must be whole numbers from 1 to %d.', N);
            end
            m(dummy_equations(j),j) = true;
        end
    else
        if size(dummy_equations,1) ~= N || size(dummy_equations,2) ~= d
            error('opts.dummy_equations must be %d x %d (response variables x dummies), 0/1.', N, d);
        end
        m = dummy_equations ~= 0;
    end
    keep = any(m,1);
    dummies_all = [dummies_all, dummies(:,keep)];
    dummy_eq = [dummy_eq, m(:,keep)];
end
end
