function blp_regimes_plot(est, var_names, units, dates_all, cf_var)
%BLP_REGIMES_PLOT  Figures for the results of blp_regimes_estimate.m.
%
%   BLP_REGIMES_PLOT(est, var_names, units, dates)
%   BLP_REGIMES_PLOT(est, var_names, units, dates, cf_var)
%
%   est        output of blp_regimes_estimate.m
%   var_names  1 x N cell array of response names for the panel titles,
%              e.g. {'Cash rate','GDP','Inflation','TWI'}
%   units      1 x N cell array of y-axis labels, e.g.
%              {'ppts','log points','ppts','log points'}
%   dates      T x 1 dates of the sample (for the regime weights, shocks and
%              counterfactual figures)
%   cf_var     response whose counterfactual path without the shocks is
%              plotted (default 3, inflation in the NZ application, or N if
%              there are fewer than 3 responses)
%
%   Draws the figures of BLP_Gibbs_regimes_NZ_run.m: LP and BLP impulse
%   responses by regime (at the calibrated and the estimated threshold),
%   differences across regimes (and, with sign asymmetry, across signs),
%   regime weights, the threshold's posterior vs its prior (when estimated),
%   serial correlation of the residuals (orders est.sc_orders:
%   1st, L+1 and L+4 for L lagged previous-horizon disturbances), and the
%   shocks with the counterfactual path. The regime labels (contraction /
%   expansion) are those of the paper's fiscal application.

if nargin < 5 || isempty(cf_var)
    cf_var = min(3, est.N);
end

%% Results needed by the figures
irfs = est.irfs; irfs_lower = est.irfs_lower; irfs_upper = est.irfs_upper;
irfs_bayes_threshold = est.irfs_bayes_threshold;
irfs_bayes_threshold_lower = est.irfs_bayes_threshold_lower;
irfs_bayes_threshold_upper = est.irfs_bayes_threshold_upper;
Bayes_irfs = est.Bayes_irfs; Bayes_irfs_lower = est.Bayes_irfs_lower; Bayes_irfs_upper = est.Bayes_irfs_upper;
irfmm = est.irfmm;
corrmm = est.corrmm; corr2mm = est.corr2mm; corr5mm = est.corr5mm;
endogenous_variables = est.endogenous_variables; shock_series = est.shock_series;
regime_indicator = est.regime_indicator;
N = est.N; k = est.k; T = est.T; h_max = est.h_max; h_max_ols = h_max; c_level = est.c_level;
norm_sign = est.norm_sign; sign_lag = est.sign_lag;
estimate_threshold = est.estimate_threshold; prior_only = est.prior_only;
threshold_level_bayes = est.threshold_level_bayes; threshold_level_fixed = est.threshold_level_fixed;
logistic_gamma_bayes = est.logistic_gamma_bayes; logistic_gamma_fixed = est.logistic_gamma_fixed;
dates_all = dates_all(:);

sc_orders = est.sc_orders; %orders of the three serial correlation panels
ord_lbl = cell(1,3);
for q = 1:3
    ord_lbl{q} = ordinal_fcn(sc_orders(q));
end

%Panel font size for the serial-correlation figure, matching the paper's figures
irf_panel_fontsize = 12;
%Labels for the BLP legends (prior_only=1 makes every draw a draw from the prior)
if prior_only
    blp_label = 'Prior means';
    blp_interval_label = 'prior intervals';
else
    blp_label = 'Posterior means';
    blp_interval_label = 'credible intervals';
end

%% PLOT RESULTS
%White figure background instead of MATLAB's on-screen default light
%gray, and no border box around legends -- matches the paper/replication
%code's own figures: a white background is how these figures get
%exported/printed for the paper, and a boxed legend was never part of
%that look either, so setting these as figure/legend 'default' properties
%makes both the on-screen appearance too.
set(groot,'defaultFigureColor','white');
set(groot,'defaultLegendBox','off');

if k==1

xbars=[0 sign_lag+1];
zz_ols=zeros(1,h_max_ols+1); %LP panel's x-range (same as h_max)
zz=zeros(1,h_max+1);
%Plain variable-name titles, matching Figure 6 in the paper -- the
%contraction-vs-expansion split is conveyed entirely by the legend below
%each row (red solid = contraction, green dash-dot = expansion), not by
%anything in the panel title itself.
names1 = cellfun(@(v) ['LP for ' v], var_names(:), 'UniformOutput', false);
names2 = cellfun(@(v) ['BLP for ' v], var_names(:), 'UniformOutput', false);

%Figure 1's classical/frequentist row always uses the fixed/calibrated
%threshold_level_fixed/logistic_gamma_fixed (irfs/irfs_lower/irfs_upper),
%so this figure is available regardless of estimate_threshold and stays
%comparable across runs with different estimate_threshold settings. Once
%the threshold has actually been estimated, a second figure below (Figure
%1b) pairs the same BLP row with the LP row evaluated at the estimated
%(posterior-mean) threshold instead -- matches how the replication code's
%Appendix Figure B-3 pairs an estimated-threshold LP row with the same
%BLP row shown in its own Figure 6. Both figures' LP-row titles carry a
%subtitle naming which threshold basis produced that row, so it's never
%ambiguous which is which.
figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_lp1 = gobjects(1,N);
ax_blp1 = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max_ols]);
ax_lp1(j) = subplot(2,N,j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2+1); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2+2); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2+2))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_lp1b=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_lp1a=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_lp1=plot(0:1:h_max_ols, irfs(:,(j-1)*2+1), 'r-','LineWidth', 1.4);
hold on
h3_lp1=plot(0:1:h_max_ols, irfs(:,(j-1)*2+2), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},'Calibrated Threshold');
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end
for j=1:N
axis tight
xlim([0 h_max]);
ax_blp1(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2+1); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2+2); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2+2))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_blp1b=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_blp1a=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_blp1=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2+1), 'r-','LineWidth', 1.4);
hold on
h3_blp1=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2+2), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
% if j>1
% hold on
% patch([xbars(1) xbars(1), xbars(2) xbars(2)], [min(ylim) max(ylim) max(ylim) min(ylim)], [0.4 0.4 0.4],'edgecolor', [0.4 0.4 0.4],'FaceAlpha',0.3);
% end
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
title(names2{j});

ylabel(units{j})



end

%Two separate legends -- the LP row uses classical confidence intervals,
%the BLP row uses Bayesian credible intervals, so each row gets its own
%legend below it rather than sharing one, matching how Figure 1 is
%legended in BLP_Gibbs_linear_NZ.m. place_legend_below_row (in _func/)
%clears each row's own rendered tick labels and is re-run via
%SizeChangedFcn so both legends stay clear of their axes at any window size.
lgd_lp1 = legend(ax_lp1(N), [h2_lp1, h3_lp1, hpatch_lp1a], {'Point estimates given contraction regime','Point estimates given expansion regime',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lp1, ax_lp1, 0.035);

lgd_blp1 = legend(ax_blp1(N), [h2_blp1, h3_blp1, hpatch_blp1a], {[blp_label,' given contraction regime'],[blp_label,' given expansion regime'],[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_blp1, ax_blp1, 0.035);

fig1_handle = ancestor(ax_lp1(1),'figure');
fig1_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_lp1, ax_lp1, 0.035) && place_legend_below_row(lgd_blp1, ax_blp1, 0.035);

hold off

%Figure 1b: same BLP row as Figure 1 above, but paired with the LP row
%evaluated at the estimated (posterior-mean) threshold
%(irfs_bayes_threshold/_lower/_upper, computed once the sampler has
%actually run -- see the "Classical LP using OLS, evaluated at the
%posterior-mean (estimated) threshold" section above) instead of the
%fixed/calibrated threshold used in Figure 1. Skipped entirely when
%estimate_threshold=0, since irfs_bayes_threshold isn't computed in that
%case and would just duplicate Figure 1 exactly.
if estimate_threshold
figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_lp1b = gobjects(1,N);
ax_blp1b = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max_ols]);
ax_lp1b(j) = subplot(2,N,j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2+1); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2+2); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2+2))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_lp1bb=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_lp1ba=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_lp1b=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2+1), 'r-','LineWidth', 1.4);
hold on
h3_lp1b=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2+2), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},'Estimated Threshold');
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end
for j=1:N
axis tight
xlim([0 h_max]);
ax_blp1b(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2+1); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2+2); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2+2))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_blp1bb=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_blp1ba=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_blp1b=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2+1), 'r-','LineWidth', 1.4);
hold on
h3_blp1b=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2+2), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
title(names2{j});

ylabel(units{j})



end

lgd_lp1b = legend(ax_lp1b(N), [h2_lp1b, h3_lp1b, hpatch_lp1ba], {'Point estimates given contraction regime','Point estimates given expansion regime',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lp1b, ax_lp1b, 0.035);

lgd_blp1b = legend(ax_blp1b(N), [h2_blp1b, h3_blp1b, hpatch_blp1ba], {[blp_label,' given contraction regime'],[blp_label,' given expansion regime'],[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_blp1b, ax_blp1b, 0.035);

fig1b_handle = ancestor(ax_lp1b(1),'figure');
fig1b_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_lp1b, ax_lp1b, 0.035) && place_legend_below_row(lgd_blp1b, ax_blp1b, 0.035);

hold off
end
%else: threshold wasn't estimated -- irfs_bayes_threshold isn't computed,
%and Figure 1b would just duplicate Figure 1 exactly, so it's skipped


%% Calculate difference in IRFs for shocks in Contraction State vs. Expansion State
%normalized to be positive and comparison to first shock
irfmm_compare=[];    
for h=0:h_max
    for j=1:N
        for i=1:k
            irfmm_compare=[irfmm_compare,norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+i)-norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+k+i)];
        end
    end
end
     

posterior_moments_compare=moments_fcn(irfmm_compare,c_level);


%Store BLP results in same format as CLP
Bayes_irfs_compare=[];
Bayes_ses_compare=[];
Bayes_irfs_lower_compare=[];
Bayes_irfs_upper_compare=[];

for h=0:h_max
Bayes_irfs_compare = [Bayes_irfs_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,1)];
Bayes_ses_compare = [Bayes_ses_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,2)];
Bayes_irfs_lower_compare = [Bayes_irfs_lower_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,4)];
Bayes_irfs_upper_compare = [Bayes_irfs_upper_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,5)];
end

Bayes_irfs_compare = Bayes_irfs_compare';
Bayes_ses_compare = Bayes_ses_compare';
Bayes_irfs_lower_compare = Bayes_irfs_lower_compare';
Bayes_irfs_upper_compare = Bayes_irfs_upper_compare';


zz=zeros(1,h_max+1);  
names1 = cellfun(@(v) ['BLP IRF compare for ' v], var_names(:), 'UniformOutput', false);
subtitle_cmp1 = {'Contraction v.','Expansion Regime'}; %two-line wrap (matches the replication code's Appendix Figures B-5/B-6) so this doesn't spill into the neighboring panel in this figure's tight 4-column layout

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_cmp1 = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmp1(j) = subplot(1,N,j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*1+1); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*1+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_cmp1=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.3)
hold on
h2_cmp1=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*1+1), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},subtitle_cmp1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})


end

%Single horizontal legend below the one-row figure, matching the
%serial-correlation figure's treatment further below.
lgd_cmp1 = legend(ax_cmp1(N), [h2_cmp1, hpatch_cmp1], {blp_label,[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_cmp1, ax_cmp1, 0.035);

fig_cmp1_handle = ancestor(ax_cmp1(1),'figure');
fig_cmp1_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_cmp1, ax_cmp1, 0.035);

hold off

else

xbars=[0 sign_lag+1];
zz_ols=zeros(1,h_max_ols+1); %this LP figure's x-range (same as h_max)
%Plain variable-name titles with the regime/threshold detail moved to a
%subtitle line, so the title itself stays short.
names1 = cellfun(@(v) ['LP for ' v], var_names(:), 'UniformOutput', false);
names2 = names1;
subtitle_lpA1 = {'Contraction Regime,','Calibrated Threshold'}; %two-line wrap so this doesn't spill into the neighboring panel in this figure's tight 4-column layout
subtitle_lpA2 = {'Expansion Regime,','Calibrated Threshold'};

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_lpA1 = gobjects(1,N);
ax_lpA2 = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max_ols]);
ax_lpA1(j) = subplot(2,N,j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2*k+1); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2*k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2*k+k); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2*k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_lpA=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_lpA=plot(0:1:h_max_ols, irfs(:,(j-1)*2*k+1), 'r-','LineWidth', 1.4);
hold on
h3_lpA=plot(0:1:h_max_ols, irfs(:,(j-1)*2*k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},subtitle_lpA1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end
for j=1:N
axis tight
xlim([0 h_max_ols]);
ax_lpA2(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2*k+k+1); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2*k+k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*2*k+k+k); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*2*k+k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2=plot(0:1:h_max_ols, irfs(:,(j-1)*2*k+k+1), 'r-','LineWidth', 1.4);
hold on
h3=plot(0:1:h_max_ols, irfs(:,(j-1)*2*k+k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names2{j},subtitle_lpA2);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end

%Single legend below the whole figure -- red/green mean the same thing
%(contractionary vs. expansionary shock) in both the Contraction-regime
%row above and the Expansion-regime row below, so one legend under the
%bottom row covers both.
lgd_lpA = legend(ax_lpA2(N), [h2_lpA, h3_lpA, hpatch_lpA], {'Point estimates given contractionary shock','Point estimates given expansionary shock',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lpA, [ax_lpA1, ax_lpA2], 0.035);

fig_lpA_handle = ancestor(ax_lpA1(1),'figure');
fig_lpA_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_lpA, [ax_lpA1, ax_lpA2], 0.035);

hold off

%Second classical-LP-by-regime figure, evaluated at the estimated
%(posterior-mean) threshold -- irfs_bayes_threshold/_lower/_upper,
%computed above once the sampler's posterior mean is available -- rather
%than the fixed/calibrated threshold_level_fixed/logistic_gamma_fixed
%used for the figure just above (whose irfs/irfs_lower/irfs_upper this
%mirrors exactly, same style/layout, but swapped for the bayes-threshold
%versions). Only available once estimate_threshold has actually run.
if estimate_threshold
names1_bayes_threshold = cellfun(@(v) ['LP for ' v], var_names(:), 'UniformOutput', false);
names2_bayes_threshold = names1_bayes_threshold;
subtitle_lpB1 = {'Contraction Regime,','Estimated Threshold'}; %two-line wrap so this doesn't spill into the neighboring panel in this figure's tight 4-column layout
subtitle_lpB2 = {'Expansion Regime,','Estimated Threshold'};

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_lpB1 = gobjects(1,N);
ax_lpB2 = gobjects(1,N);
for j=1:N
ax_lpB1(j) = subplot(2,N,j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2*k+1); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2*k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2*k+k); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2*k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_lpB=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_lpB=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2*k+1), 'r-','LineWidth', 1.4);
hold on
h3_lpB=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2*k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
xlim([0 h_max_ols]);
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1_bayes_threshold{j},subtitle_lpB1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})
end
for j=1:N
ax_lpB2(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-');
hold on
grpyat=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2*k+k+1); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2*k+k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_bayes_threshold_lower(:,(j-1)*2*k+k+k); (h_max_ols:-1:0)' flipud(irfs_bayes_threshold_upper(:,(j-1)*2*k+k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2*k+k+1), 'r-','LineWidth', 1.4);
hold on
h3=plot(0:1:h_max_ols, irfs_bayes_threshold(:,(j-1)*2*k+k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-');
xlim([0 h_max_ols]);
axis tight
xlim([0 h_max_ols]);
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names2_bayes_threshold{j},subtitle_lpB2);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})
end

lgd_lpB = legend(ax_lpB2(N), [h2_lpB, h3_lpB, hpatch_lpB], {'Point estimates given contractionary shock','Point estimates given expansionary shock',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lpB, [ax_lpB1, ax_lpB2], 0.035);

fig_lpB_handle = ancestor(ax_lpB1(1),'figure');
fig_lpB_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_lpB, [ax_lpB1, ax_lpB2], 0.035);

hold off
end


zz=zeros(1,h_max+1);
names1 = cellfun(@(v) ['BLP for ' v], var_names(:), 'UniformOutput', false);
names2 = names1;
subtitle_blpC1 = 'Contraction Regime';
subtitle_blpC2 = 'Expansion Regime';

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_blpC1 = gobjects(1,N);
ax_blpC2 = gobjects(1,N);
for j=1:N
xlim([0 h_max]);
ax_blpC1(j) = subplot(2,N,j);
h1=plot(0:1:h_max, zz, 'k-');

hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2*k+1); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2*k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2*k+k); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2*k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_blpC=patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_blpC=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2*k+1), 'r-','LineWidth', 1.4);
hold on
h3_blpC=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2*k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
% if j>1
% hold on
% patch([xbars(1) xbars(1), xbars(2) xbars(2)], [min(ylim) max(ylim) max(ylim) min(ylim)], [0.4 0.4 0.4],'edgecolor', [0.4 0.4 0.4],'FaceAlpha',0.3);
% end
hold on
h5=plot(0:1:h_max, zz, 'k-');
%Each panel's own tight range (axis tight, based on this panel's actual
%plotted data) rather than the previous hardcoded, shared-across-both-
%regimes ylim per variable (e.g. [-2.25 2.25] for Cash rate) -- that made
%sense when calibrated to one particular run, but silently stopped
%matching once results/settings changed, and forced the contraction/
%expansion rows to share a scale even though there's no reason their
%ranges should match. xlim reasserted after axis tight since axis tight
%would otherwise also reset the x-range to the data's own tight bound
%instead of the full [0 h_max]. Then symmetrized around zero (each
%panel's own tight bound, not a shared one) so the zero line sits
%centered rather than wherever the tight bound happened to put it.
axis tight
xlim([0 h_max]);
yl = ylim;
ylim([-max(abs(yl)) max(abs(yl))]);
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},subtitle_blpC1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end
for j=1:N
xlim([0 h_max]);
ax_blpC2(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');

hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2*k+k+1); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2*k+k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*2*k+k+k); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*2*k+k+k))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2*k+k+1), 'r-','LineWidth', 1.4);
hold on
h3=plot(0:1:h_max, Bayes_irfs(:,(j-1)*2*k+k+k), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
% if j>1
% hold on
% patch([xbars(1) xbars(1), xbars(2) xbars(2)], [min(ylim) max(ylim) max(ylim) min(ylim)], [0.4 0.4 0.4],'edgecolor', [0.4 0.4 0.4],'FaceAlpha',0.3);
% end
hold on
h5=plot(0:1:h_max, zz, 'k-');
%Each panel's own tight range, symmetrized around zero -- same reasoning
%as the contraction-regime row above.
axis tight
xlim([0 h_max]);
yl = ylim;
ylim([-max(abs(yl)) max(abs(yl))]);
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names2{j},subtitle_blpC2);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end

lgd_blpC = legend(ax_blpC2(N), [h2_blpC, h3_blpC, hpatch_blpC], {[blp_label,' given contractionary shock'],[blp_label,' given expansionary shock'],[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_blpC, [ax_blpC1, ax_blpC2], 0.035);

fig_blpC_handle = ancestor(ax_blpC1(1),'figure');
fig_blpC_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_blpC, [ax_blpC1, ax_blpC2], 0.035);

hold off


%% Calculate difference in IRFs for expansionary vs. contractionary shocks
%normalized to be positive and comparison to first shock
irfmm_compare=[];    
for h=0:h_max
    for j=1:N
        for i=2:k
            irfmm_compare=[irfmm_compare,norm_sign(1)*irfmm(:,h*N*2*k+(j-1)*2*k+1)-norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+i)];
        end
        for i=2:k
            irfmm_compare=[irfmm_compare,norm_sign(1)*irfmm(:,h*N*2*k+(j-1)*2*k+k+1)-norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+k+i)];
        end
    end
end
     

posterior_moments_compare=moments_fcn(irfmm_compare,c_level);


%Store BLP results in same format as CLP
Bayes_irfs_compare=[];
Bayes_ses_compare=[];
Bayes_irfs_lower_compare=[];
Bayes_irfs_upper_compare=[];

for h=0:h_max
Bayes_irfs_compare = [Bayes_irfs_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,1)];
Bayes_ses_compare = [Bayes_ses_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,2)];
Bayes_irfs_lower_compare = [Bayes_irfs_lower_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,4)];
Bayes_irfs_upper_compare = [Bayes_irfs_upper_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,5)];
end

Bayes_irfs_compare = Bayes_irfs_compare';
Bayes_ses_compare = Bayes_ses_compare';
Bayes_irfs_lower_compare = Bayes_irfs_lower_compare';
Bayes_irfs_upper_compare = Bayes_irfs_upper_compare';


zz=zeros(1,h_max+1);  
names1 = cellfun(@(v) ['BLP IRF compare for ' v], var_names(:), 'UniformOutput', false);
names2 = names1;
%Descriptor moved out of the title string and into a subtitle (title's
%second argument) so the title itself stays short -- same info as before,
%just not crammed into one line.
%Two-line subtitle (a cell array makes title() stack them), matching
%Figure B-11 in the paper: the comparison dimension (shock sign) on the
%first subtitle line, the fixed dimension for this row (regime) on the
%second.
subtitle_cmpD1 = {'Contractionary v. Expansionary MP shock','Fiscal Contraction Regime'};
subtitle_cmpD2 = {'Contractionary v. Expansionary MP shock','Fiscal Expansion Regime'};

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_cmpD1 = gobjects(1,N);
ax_cmpD2 = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmpD1(j) = subplot(2,N,j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*k+1); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_cmpD=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.3)
hold on
h2_cmpD=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*k+1), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},subtitle_cmpD1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmpD2(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*k+k); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*k+k))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.3)
hold on
h2=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*k+k), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names2{j},subtitle_cmpD2);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end

lgd_cmpD = legend(ax_cmpD2(N), [h2_cmpD, hpatch_cmpD], {blp_label,[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_cmpD, [ax_cmpD1, ax_cmpD2], 0.035);

fig_cmpD_handle = ancestor(ax_cmpD1(1),'figure');
fig_cmpD_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_cmpD, [ax_cmpD1, ax_cmpD2], 0.035);

hold off


%% Calculate difference in IRFs for shocks in Contraction State vs. Expansion State
%normalized to be positive and comparison to first shock
irfmm_compare=[];    
for h=0:h_max
    for j=1:N
        for i=1:k
            irfmm_compare=[irfmm_compare,norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+i)-norm_sign(i)*irfmm(:,h*N*2*k+(j-1)*2*k+k+i)];
        end
    end
end
    

posterior_moments_compare=moments_fcn(irfmm_compare,c_level);


%Store BLP results in same format as CLP
Bayes_irfs_compare=[];
Bayes_ses_compare=[];
Bayes_irfs_lower_compare=[];
Bayes_irfs_upper_compare=[];

for h=0:h_max
Bayes_irfs_compare = [Bayes_irfs_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,1)];
Bayes_ses_compare = [Bayes_ses_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,2)];
Bayes_irfs_lower_compare = [Bayes_irfs_lower_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,4)];
Bayes_irfs_upper_compare = [Bayes_irfs_upper_compare, posterior_moments_compare(k*N*h+1:k*N*h+k*N,5)];
end

Bayes_irfs_compare = Bayes_irfs_compare';
Bayes_ses_compare = Bayes_ses_compare';
Bayes_irfs_lower_compare = Bayes_irfs_lower_compare';
Bayes_irfs_upper_compare = Bayes_irfs_upper_compare';


zz=zeros(1,h_max+1);  
names1 = cellfun(@(v) ['BLP IRF compare for ' v], var_names(:), 'UniformOutput', false);
names2 = names1;
%Two-line subtitle, matching Figure B-10 in the paper: the comparison
%dimension (regime) on the first subtitle line, the fixed dimension for
%this row (shock sign) on the second.
subtitle_cmpE1 = {'Fiscal Contraction v. Expansion Regime','Contractionary MP shock'};
subtitle_cmpE2 = {'Fiscal Contraction v. Expansion Regime','Expansionary MP shock'};

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_cmpE1 = gobjects(1,N);
ax_cmpE2 = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmpE1(j) = subplot(2,N,j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*k+1); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*k+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_cmpE=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.3)
hold on
h2_cmpE=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*k+1), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names1{j},subtitle_cmpE1);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})


end
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmpE2(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*k+k); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*k+k))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.3)
hold on
h2=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*k+k), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
th_sub = title(names2{j},subtitle_cmpE2);
set(th_sub,'FontSize',11); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too, on the next line, or it's left at its own larger default and ends up looking bigger than the title above it
set(get(gca,'Subtitle'),'FontSize',8); %smaller subtitle font so this stays inside its own panel instead of spilling into the next one

ylabel(units{j})



end

lgd_cmpE = legend(ax_cmpE2(N), [h2_cmpE, hpatch_cmpE], {blp_label,[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_cmpE, [ax_cmpE1, ax_cmpE2], 0.035);

fig_cmpE_handle = ancestor(ax_cmpE1(1),'figure');
fig_cmpE_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_cmpE, [ax_cmpE1, ax_cmpE2], 0.035);

hold off

end


%Plot contractionary regime weights

regime_weights=exp(-logistic_gamma_fixed*(regime_indicator-threshold_level_fixed))./(1+exp(-logistic_gamma_fixed*(regime_indicator-threshold_level_fixed)));
regime_weights_bayes=exp(-logistic_gamma_bayes*(regime_indicator-threshold_level_bayes))./(1+exp(-logistic_gamma_bayes*(regime_indicator-threshold_level_bayes)));
dates = dates_all;

figure
    plot(dates,regime_weights,'-r','LineWidth',3);
    hold on
    plot([dates(1) dates(end)],zeros(2,1),'-k','LineWidth',2);
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    %"Calibrated" only matters once there's an "Estimated" version to
    %distinguish it from below -- when estimate_threshold=0, this is the
    %only regime-weights plot, so it's just "Contraction Regime Weights",
    %matching BLP_Gibbs_fixed_regimes_NZ.m.
    if estimate_threshold
    title('Calibrated Contraction Regime Weights','FontSize',18)
    else
    title('Contraction Regime Weights','FontSize',18)
    end
    xlim([dates(1) dates(end)])
    ylim([0 1]) %regime weights lie in [0,1]; fixes the axis at exactly that range (MATLAB auto-limits would otherwise pad it to -0.1)
    hold off

if estimate_threshold
%regime_weights_bayes uses the estimated threshold/gamma; when the
%threshold is fixed instead, regime_weights_bayes == regime_weights above
%and this second plot would just be a redundant duplicate, so skip it,
%matching BLP_Gibbs_fixed_regimes_NZ.m's single "Contraction Regime Weights" plot
 figure
    %plot(dates,regime_weights,'-r','LineWidth',3);
    %hold on
    plot(dates,regime_weights_bayes,'-r','LineWidth',3);
    hold on
    plot([dates(1) dates(end)],zeros(2,1),'-k','LineWidth',2);
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    title('Estimated Contraction Regime Weights','FontSize',18)
    xlim([dates(1) dates(end)])
    ylim([0 1]) %regime weights lie in [0,1]; fixes the axis at exactly that range (MATLAB auto-limits would otherwise pad it to -0.1)
    hold off
end


%Threshold: posterior vs prior, over the threshold's percentile in the
%transition variable. If the flat prior piled up at an end of
%its range and the informative prior was used instead, the flat-prior result
%is shown alongside
if estimate_threshold && isfield(est,'threshold_grid') && ~isempty(est.threshold_grid)
    figure
    if isfield(est,'threshold_fallback') && est.threshold_fallback
        subplot(1,2,1)
        plot_threshold_prior_post(est.flat, sprintf('Flat prior, %g%% trimmed at each end (piles up at the bound)', est.flat.threshold_trim));
        subplot(1,2,2)
        plot_threshold_prior_post(est, [threshold_prior_label(est) ' (used instead)']);
    else
        lbl = threshold_prior_label(est);
        if isfield(est,'threshold_at_bound') && est.threshold_at_bound
            lbl = [lbl ' (piles up at the bound: consider an informative prior)'];
        end
        plot_threshold_prior_post(est, lbl);
    end
end

posterior_moments_sc=moments_fcn(corrmm,0.95);

%Store results for serial correlation of residuals
sc_pe=[];
sc_sd=[];
sc_lower=[];
sc_upper=[];


for h=0:h_max
sc_pe = [sc_pe, posterior_moments_sc(N*h+1:N*h+N,1)];
sc_sd = [sc_sd, posterior_moments_sc(N*h+1:N*h+N,2)];
sc_lower = [sc_lower, posterior_moments_sc(N*h+1:N*h+N,4)];
sc_upper = [sc_upper, posterior_moments_sc(N*h+1:N*h+N,5)];
end

sc_pe = sc_pe';
sc_sd = sc_sd';
sc_lower = sc_lower';
sc_upper = sc_upper';

posterior_moments_sc2=moments_fcn(corr2mm,0.95);

sc2_pe=[];
sc2_lower=[];
sc2_upper=[];

for h=0:h_max
sc2_pe = [sc2_pe, posterior_moments_sc2(N*h+1:N*h+N,1)];
sc2_lower = [sc2_lower, posterior_moments_sc2(N*h+1:N*h+N,4)];
sc2_upper = [sc2_upper, posterior_moments_sc2(N*h+1:N*h+N,5)];
end

sc2_pe = sc2_pe';
sc2_lower = sc2_lower';
sc2_upper = sc2_upper';

posterior_moments_sc=moments_fcn(corr5mm,0.95);

sc5_pe=[];
sc5_sd=[];
sc5_lower=[];
sc5_upper=[];

for h=0:h_max
sc5_pe = [sc5_pe, posterior_moments_sc(N*h+1:N*h+N,1)];
sc5_sd = [sc5_sd, posterior_moments_sc(N*h+1:N*h+N,2)];
sc5_lower = [sc5_lower, posterior_moments_sc(N*h+1:N*h+N,4)];
sc5_upper = [sc5_upper, posterior_moments_sc(N*h+1:N*h+N,5)];
end

sc5_pe = sc5_pe';
sc5_sd = sc5_sd';
sc5_lower = sc5_lower';
sc5_upper = sc5_upper';


%% PLOT RESULTS FOR SERIAL CORRELATION OF RESIDUALS
zz=zeros(1,h_max+1);  
names1 = cellfun(@(v) ['Serial corr. (' ord_lbl{1} ') for ' v], var_names(:), 'UniformOutput', false);
names3 = cellfun(@(v) ['Serial corr. (' ord_lbl{2} ') for ' v], var_names(:), 'UniformOutput', false);
names2 = cellfun(@(v) ['Serial corr. (' ord_lbl{3} ') for ' v], var_names(:), 'UniformOutput', false);

%Skipped entirely when prior_only=1: under prior_only, the residuals'
%serial correlation is implied purely by the prior rather than estimated
%from the actual residuals, so this plot isn't meaningful in that case.
if ~prior_only
figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_sc1 = gobjects(1,N);
ax_sc2 = gobjects(1,N);
ax_sc3 = gobjects(1,N);
for j=1:N
axis tight
ylim([-1 1]);
xlim([0 h_max]);
ax_sc1(j) = subplot(3,N,j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', sc_lower(:,j); (h_max:-1:0)' flipud(sc_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_sc=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
h2_sc=plot(0:1:h_max, sc_pe(:,j), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
ylim([-1 1]);
xlim([0 h_max]);
axis tight
set(gca,'FontSize',irf_panel_fontsize)
title(names1{j});

end
for j=1:N
axis tight
xlim([0 h_max]);
ylim([-1 1]);
ax_sc3(j) = subplot(3,N,N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', sc2_lower(:,j); (h_max:-1:0)' flipud(sc2_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
plot(0:1:h_max, sc2_pe(:,j), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
ylim([-1 1]);
set(gca,'FontSize',irf_panel_fontsize)
title(names3{j});

end
for j=1:N
axis tight
xlim([0 h_max]);
ylim([-1 1]);
ax_sc2(j) = subplot(3,N,2*N+j);
h1=plot(0:1:h_max, zz, 'k-');
hold on
grpyat=[(0:1:h_max)', sc5_lower(:,j); (h_max:-1:0)' flipud(sc5_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
h2=plot(0:1:h_max, sc5_pe(:,j), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-');
xlim([0 h_max]);
ylim([-1 1]);
%axis tight
set(gca,'FontSize',irf_panel_fontsize)
title(names2{j});

end

%Single horizontal legend below the whole figure (both the 1st- and
%5th-order rows share the same "Posterior means"/"95% credible intervals"
%encoding, so one legend under the bottom row suffices), matching
%BLP_Gibbs_linear_NZ.m's own serial-correlation figure and the
%replication code's version of this figure. place_legend_below_row (in
%_func/) clears the row's own rendered tick labels rather than a fixed
%guessed offset, and is re-run via SizeChangedFcn so the legend stays
%clear of the x-axis at any window size, including maximized/full screen.
lgd_sc = legend(ax_sc2(N), [h2_sc, hpatch_sc], {blp_label,['95% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_sc, ax_sc2, 0.035);

fig5_handle = ancestor(ax_sc2(1),'figure');
fig5_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_sc, ax_sc2, 0.035);
end




%Plot counterfactual paths -- skipped entirely when prior_only=1, since
%the counterfactual and shock series here aren't data-conditioned in that
%case (matches the analogous guard in BLP_Gibbs_linear_NZ_run.m).
if ~prior_only

counterfact_mean=est.counterfact_mean; %T x N, every variable; the figures show variable cf_var
counterfact_lower=est.counterfact_lower;
counterfact_upper=est.counterfact_upper;


zz=zeros(1,h_max+1);  
names1 = {[var_names{cf_var} ' Counterfactual']};

dates = dates_all(h_max+1:T);

figure  
axis tight
%xlim([0 h_max]);
plot(dates,endogenous_variables(h_max+1:T,cf_var),'-r','LineWidth',2);
hold on
grpyat=[dates, counterfact_lower(h_max+1:T,cf_var); flipud(dates) flipud(counterfact_upper(h_max+1:T,cf_var))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.9 1],'edgecolor', [0.7 0.9 1]);
alpha(0.3)
hold on
h2=plot(dates, counterfact_mean(h_max+1:T,cf_var), 'b-','LineWidth', 1.4);
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    xlim([dates(1) dates(end)])
    axis tight
title([var_names{cf_var} ' Counterfactual'],sprintf('Actual (red) versus Counterfactual without MP Shocks (blue, with %g%% bands)',100*c_level),'FontSize',18)

ylabel(units{cf_var})


hold off

zz=zeros(1,T-h_max); 
names1 = {'Monetary Policy Shocks'};

dates = dates_all(h_max+1:T);

figure    
axis tight
plot(dates,shock_series(h_max+1:T,:),'-k','LineWidth',2);
hold on
h2=plot(dates, zz, 'k-');
hold on
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    ylabel('ppts')
    xlim([dates(1) dates(end)])
    axis tight
title('Monetary Policy Shocks','FontSize',18)  


hold off


zz=zeros(1,T-h_max); 
names1 = {'Monetary Policy Shocks', [var_names{cf_var} ' Counterfactual']};


dates = dates_all(h_max+1:T);

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_cf_top = subplot(2,1,1);
h_shock=plot(dates,shock_series(h_max+1:T,:),'-k','LineWidth',2);
hold on
h1=plot(dates, zz, 'k-');
hold on
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    ylabel('ppts')
    xlim([dates(1) dates(end)])
    axis tight
%No panel title here -- matches the replication code's Figure 14 (the
%legend below already says "Estimated shocks", and a title made this
%panel look crowded alongside it).

ax_cf_bot = subplot(2,1,2);
h_actual=plot(dates,endogenous_variables(h_max+1:T,cf_var),'-r','LineWidth',2);
hold on
grpyat=[dates, counterfact_lower(h_max+1:T,cf_var); flipud(dates) flipud(counterfact_upper(h_max+1:T,cf_var))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_cf=patch(grpyat(:,1), grpyat(:,2), [0.7 0.9 1],'edgecolor', [0.7 0.9 1]);
alpha(0.3)
hold on
h3=plot(dates, counterfact_mean(h_max+1:T,cf_var), 'b-','LineWidth', 1.4);
    set(gca,'FontSize',18)
    set(gca,'Layer', 'top')
    xlim([dates(1) dates(end)])
    ylabel('ppts')
    axis tight
%No panel title here either -- see the matching comment on the shocks
%panel above; this panel's legend (actual/counterfactual/credible interval
%labels) already carries the useful info.

%Both panels/axes are created and fully plotted above BEFORE either legend
%is touched -- previously the top legend was created and repositioned (via
%place_legend_below_row, which shifts it down toward the gap below the top
%panel) *before* the bottom subplot() call, and that reordering was the
%likely cause of the bottom panel occasionally failing to appear at all:
%MATLAB's subplot() can delete/reclaim overlapping objects when it creates
%a new axes, and inserting a repositioned legend into the vertical gap
%between where the top panel ends and the bottom panel will go, right
%before calling subplot() for the bottom panel, created exactly that
%overlap risk. Creating both axes and their content first, then adding and
%repositioning both legends only afterward (as done here), removes that
%risk entirely regardless of the precise mechanism, since no legend has
%been created or moved yet at the point the second subplot() is called.
lgd_cf_top = legend(ax_cf_top, h_shock, {'Estimated shocks'}, 'Orientation','horizontal');
lgd_cf_bot = legend(ax_cf_bot, [h_actual, h3, hpatch_cf], {['Actual ' lower(var_names{cf_var})],'Counterfactual without monetary policy shocks',sprintf('%g%% credible intervals',100*c_level)}, 'Orientation','horizontal');
%Legends placed via place_legend_below_row (in _func/) rather than
%'Location','southoutside' -- 'southoutside' tells MATLAB to shrink this
%axes to make room for the legend below it, which makes both of this
%figure's panels shorter than they need to be; place_legend_below_row
%instead sits the legend in the existing tick-label margin without
%touching either axes' size (matches the fix already applied to the
%analogous combined shocks/counterfactual figure in the replication code).
place_legend_below_row(lgd_cf_top, ax_cf_top, 0.035);
place_legend_below_row(lgd_cf_bot, ax_cf_bot, 0.035);
fig_cf_handle = ancestor(ax_cf_bot,'figure');
fig_cf_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_cf_top, ax_cf_top, 0.035) && place_legend_below_row(lgd_cf_bot, ax_cf_bot, 0.035);

hold off

end
end

function txt = threshold_prior_label(est)
%THRESHOLD_PRIOR_LABEL  Short description of the threshold prior
if strcmp(est.threshold_prior, 'flat')
    txt = sprintf('Flat prior on the percentile, %g%% trimmed at each end', est.threshold_trim);
elseif isempty(est.threshold_prior_center)
    txt = sprintf('Beta(%.1f, %.1f) prior on the percentile', est.a0_beta, est.b0_beta);
else
    txt = sprintf('Beta prior on the percentile, centred at the %.0fth', 100*est.threshold_prior_center);
end
if isfield(est, 'threshold_prior_space') && strcmp(est.threshold_prior_space, 'level')
    txt = [txt ' (level version)'];
end
end

function plot_threshold_prior_post(r, prior_txt)
%PLOT_THRESHOLD_PRIOR_POST  Posterior and prior densities of the threshold's
%   percentile in the transition variable (Beta, or flat, on the
%   percentile), with the posterior mean (dotted line)
pg = 100*r.threshold_grid_p(:); post = r.threshold_post_density_p(:)/100; %density per percentile point
pp = 100*r.threshold_prior_p(:); prior = r.threshold_prior_p_density(:)/100;
h_post = plot(pg, post, '-r', 'LineWidth', 2);
hold on
h_prior = plot(pp, prior, '--k', 'LineWidth', 1.5);
yl = get(gca, 'YLim');
h_mean = plot(100*r.threshold_prctile*[1 1], [0 yl(2)], ':b', 'LineWidth', 1.5);
set(gca, 'FontSize', 12)
set(gca, 'Layer', 'top')
%x-axis: where the prior or posterior has mass (the whole range for a flat prior)
w = [diff(pg); 0]; w(end) = w(max(end-1,1));
m = (post + interp1(pp, prior, pg, 'linear', 0)).*w; c = cumsum(m)/sum(m);
lo = pg(find(c >= 0.001, 1, 'first')); hi = pg(find(c >= 0.999, 1, 'first'));
pad = 0.1*(hi-lo);
lo = max(0, lo-pad); hi = min(100, hi+pad);
if ~(hi > lo), lo = 0; hi = 100; end
xlim([lo hi])
ylim([0 yl(2)])
xlabel('Threshold (percentile of the transition variable)')
ylabel('Density per percentile point')
title({'Threshold: Posterior vs. Prior', prior_txt, sprintf('Posterior mean %.2f in original units (%.0fth percentile)', ...
    r.threshold_original_units, 100*r.threshold_prctile)}, 'FontSize', 12)
legend([h_post, h_prior, h_mean], {'Posterior','Prior','Posterior mean'}, 'Location', 'best')
hold off
end
