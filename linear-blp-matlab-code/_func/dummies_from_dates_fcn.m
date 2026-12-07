function D = dummies_from_dates_fcn(dates, outlier_dates)
%DUMMIES_FROM_DATES_FCN  One impulse dummy (1 at that date, 0 elsewhere) per
%   outlier date, e.g., for Covid quarters or months, to pass as
%   opts.dummies (with opts.dummy_equations saying which response variables
%   they apply to).
%
%   D = DUMMIES_FROM_DATES_FCN(dates, outlier_dates)
%
%   dates          T x 1 dates of the observations, in the same format as
%                  outlier_dates (e.g., 2020.25 for 2020Q2 as in the NZ data)
%   outlier_dates  vector of dates, one dummy each
%
%   Example: opts.dummies = dummies_from_dates_fcn(dates, [2020.25 2020.5]);
dates = dates(:);
D = zeros(numel(dates), numel(outlier_dates));
for j = 1:numel(outlier_dates)
    hit = abs(dates - outlier_dates(j)) < 1e-8;
    if ~any(hit)
        error('Outlier date %g is not in the sample.', outlier_dates(j));
    end
    D(:,j) = hit;
end
end
