function in = fixture_inputs(c, root)
%FIXTURE_INPUTS  Build the entry-point inputs for one fixture case.
%
%   NZ cases use the same sample and columns as BLP_Gibbs_linear_NZ_run.m.
%   The synthetic monthly case simulates a small VAR(1) with a fixed seed so
%   the monthly hyperparameters and h_max = 60 are exercised.

switch c.data
    case 'nz'
        data = xlsread(fullfile(root, 'linear-blp-matlab-code', 'data_NZ.xlsx'), 'Main');
        time = data(:, 1);
        data = data(find(time == 2000.25):find(time == 2025.75), :);
        in.dates = data(:, 1);
        endog = [data(:, 2), data(:, 4:6)];          % OCR LnGDP Inflation LnTWI
        in.endog = endog(:, 1:c.n_resp);
        in.shock = data(:, 8);                         % augmented RR shock
        if c.use_bx
            in.bx = data(:, 10:12);                    % LWIP LOIL LCOMD
        else
            in.bx = zeros(size(data, 1), 0);
        end
        if c.bx_zeros
            in.bx(1:5:end, 2) = 0;                     % exact zeros in one control
        end
    case 'synthetic_monthly'
        s = RandStream('mt19937ar', 'Seed', 20261114);
        T = 300; N = c.n_resp;
        A = 0.6*eye(N) + 0.05*ones(N);
        shock = randn(s, T, 1);
        y = zeros(T, N);
        bx = cumsum(randn(s, T, 1))/10;
        for t = 2:T
            y(t, :) = (A*y(t-1, :)')' + [0.5, -0.3, 0.2]*shock(t) + 0.3*randn(s, 1, N) + 0.1*bx(t);
        end
        in.dates = (2001 + (0:T-1)'/12);
        in.endog = y;
        in.shock = shock;
        in.bx = bx;
    otherwise
        error('fixture_inputs:data', 'Unknown data source %s', c.data);
end
in.sign_restr = c.sign_restr(:);
in.settings = c.settings;
in.dummies = dummies_from_dates_fcn(in.dates, c.outliers);
in.dummy_eq = c.outlier_eq(1:c.n_resp, :);
end
