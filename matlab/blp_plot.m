function blp_plot(est, var_names, units)
%BLP_PLOT  Figures for the results of blp_estimate.m.
%
%   BLP_PLOT(est, var_names, units)
%
%   est        output of blp_estimate.m
%   var_names  1 x N cell array of response names for the panel titles,
%              e.g. {'Cash rate','GDP','Inflation','TWI'}
%   units      1 x N cell array of y-axis labels, e.g.
%              {'ppts','log points','ppts','log points'}
%
%   Draws the figures of BLP_Gibbs_linear_NZ_run.m: (1) LP and BLP impulse
%   responses; (2) serial correlation of the residuals (orders est.sc_orders:
%   1st, L+1 and L+4 for L lagged previous-horizon disturbances, i.e., 1st,
%   2nd and 5th in the baseline;
%   order; not when simulating from the prior); (3) with two shock sides,
%   the contractionary vs expansionary comparison.

irfs = est.irfs; irfs_lower = est.irfs_lower; irfs_upper = est.irfs_upper;
Bayes_irfs = est.Bayes_irfs; Bayes_irfs_lower = est.Bayes_irfs_lower; Bayes_irfs_upper = est.Bayes_irfs_upper;
sc_pe = est.sc_pe; sc_lower = est.sc_lower; sc_upper = est.sc_upper;
sc2_pe = est.sc2_pe; sc2_lower = est.sc2_lower; sc2_upper = est.sc2_upper;
sc5_pe = est.sc5_pe; sc5_lower = est.sc5_lower; sc5_upper = est.sc5_upper;
sc_orders = [1 2 5]; %orders of the three serial correlation panels
if isfield(est, 'sc_orders')
    sc_orders = est.sc_orders;
end
ord_lbl = cell(1,3);
for q = 1:3
    ord_lbl{q} = ordinal_fcn(sc_orders(q));
end
Bayes_irfs_compare = est.Bayes_irfs_compare;
Bayes_irfs_lower_compare = est.Bayes_irfs_lower_compare;
Bayes_irfs_upper_compare = est.Bayes_irfs_upper_compare;
N = est.N; l = est.l; h_max = est.h_max; c_level = est.c_level;
iv = est.iv; prior_only = est.prior_only;
h_max_ols = h_max; %horizon for the classical LP comparison and its figure panel -- the same h_max as the BLP

%% PLOT RESULTS
%White figure background instead of MATLAB's on-screen default light
%gray, and no border box around legends -- matches the paper/replication
%code's own figures: a white background is how these figures get
%exported/printed for the paper, and a boxed legend was never part of
%that look either, so setting these as figure/legend 'default' properties
%makes both the on-screen appearance too.
set(groot,'defaultFigureColor','white');
set(groot,'defaultLegendBox','off');

zz_ols=zeros(1,h_max_ols+1); %LP panel's x-range (same as h_max)
zz=zeros(1,h_max+1);
%When iv=1 (LP-IV/BLP-IV), every "LP"/"BLP" label in the figures below is
%shown as "LP-IV"/"BLP-IV" instead, via these two prefixes, so the panel
%titles and the BLP IRF compare figure all stay consistent with which
%estimator actually produced the results.
if iv
    lp_prefix = 'LP-IV';
    blp_prefix = 'BLP-IV';
else
    lp_prefix = 'LP';
    blp_prefix = 'BLP';
end

names1 = cell(N,1);
names2 = cell(N,1);
for j=1:N
    names1{j} = [lp_prefix,' for ',var_names{j}];
    names2{j} = [blp_prefix,' for ',var_names{j}];
end

%Panel font size for the IRF grids below (Figures 1 and 2), matching the
%more legible scale used in the paper's own figures.
irf_panel_fontsize = 12;

%All Bayesian (BLP) legends below use these two labels instead of hardcoded
%"Posterior means"/"credible intervals" text, since prior_only=1 makes
%every BLP draw a simulation from the prior rather than a data-conditioned
%posterior (GEN_BETA.m/GEN_SIG.m ignore the data entirely in that case).
%The LP rows/figures are unaffected and keep their own "Point
%estimates"/"confidence intervals" wording unconditionally, since classical
%LP is estimated directly from the data regardless of prior_only.
if prior_only
    blp_label = 'Prior means';
    blp_interval_label = 'prior intervals';
else
    blp_label = 'Posterior means';
    blp_interval_label = 'credible intervals';
end

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure -- matches the paper's own co-author-formatted .fig files, and fixes multi-panel grids being illegibly cramped in MATLAB's default 560x420 figure window
ax_lp = gobjects(1,N);
ax_blp = gobjects(1,N);
for j=1:N
ax_lp(j) = subplot(2,N,j);
h1=plot(0:1:h_max_ols, zz_ols, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*l+1); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*l+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max_ols)', irfs_lower(:,(j-1)*l+l); (h_max_ols:-1:0)' flipud(irfs_upper(:,(j-1)*l+l))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_lp=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h2_lp=plot(0:1:h_max_ols, irfs(:,(j-1)*l+l), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h3_lp=plot(0:1:h_max_ols, irfs(:,(j-1)*l+1), 'r-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max_ols, zz_ols, 'k-'); %#ok<NASGU>
axis tight
xlim([0 h_max_ols]); %same horizon as the BLP panel below
set(gca,'FontSize',irf_panel_fontsize)
title(names1{j});
ylabel(units{j})
end
for j=1:N
ax_blp(j) = subplot(2,N,N+j);
h1=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*l+1); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*l+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
grpyat2=[(0:1:h_max)', Bayes_irfs_lower(:,(j-1)*l+l); (h_max:-1:0)' flipud(Bayes_irfs_upper(:,(j-1)*l+l))];
grpyat2 = grpyat2(all(isfinite(grpyat2),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat2(:,1), grpyat2(:,2), [0.7 0.7 0.7],'edgecolor',[0.7 0.7 0.7]);
alpha(0.4)
hpatch_blp=patch(grpyat(:,1), grpyat(:,2), [0.4 0.4 0.4],'edgecolor',[0.4 0.4 0.4]);
alpha(0.3)
hold on
h3_blp=plot(0:1:h_max, Bayes_irfs(:,(j-1)*l+l), 'color',[0 0.5 0],'linestyle','-.','LineWidth', 1.4);
hold on
h2_blp=plot(0:1:h_max, Bayes_irfs(:,(j-1)*l+1), 'r-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
axis tight
xlim([0 h_max]); %equals h_max_ols (matching the LP panel above)
set(gca,'FontSize',irf_panel_fontsize)
title(names2{j});
ylabel(units{j})
end

if l>1
lgd_lp = legend(ax_lp(N), [h3_lp, h2_lp, hpatch_lp], {'Point estimates given contractionary shock','Point estimates given expansionary shock',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lp, ax_lp, 0.035);

lgd_blp = legend(ax_blp(N), [h2_blp, h3_blp, hpatch_blp], {[blp_label,' given contractionary shock'],[blp_label,' given expansionary shock'],[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_blp, ax_blp, 0.035);
else
lgd_lp = legend(ax_lp(N), [h3_lp, hpatch_lp], {'Point estimates',[num2str(100*c_level),'% confidence intervals']}, 'Orientation','horizontal');
place_legend_below_row(lgd_lp, ax_lp, 0.035);

lgd_blp = legend(ax_blp(N), [h2_blp, hpatch_blp], {blp_label,[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_blp, ax_blp, 0.035);
end

fig1_handle = ancestor(ax_lp(1),'figure');
fig1_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_lp, ax_lp, 0.035) && place_legend_below_row(lgd_blp, ax_blp, 0.035);

hold off

%% PLOT RESULTS FOR SERIAL CORRELATION OF RESIDUALS
zz=zeros(1,h_max+1);
names1 = cell(N,1);
names3 = cell(N,1);
names2 = cell(N,1);
for j=1:N
    names1{j} = ['Serial corr. (',ord_lbl{1},') for ',var_names{j}];
    names3{j} = ['Serial corr. (',ord_lbl{2},') for ',var_names{j}];
    names2{j} = ['Serial corr. (',ord_lbl{3},') for ',var_names{j}];
end

if ~prior_only
figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure
ax_sc1 = gobjects(1,N);
ax_sc2 = gobjects(1,N);
ax_sc3 = gobjects(1,N);
for j=1:N
axis tight
ylim([-1 1]);
xlim([0 h_max]);
ax_sc1(j) = subplot(3,N,j);
h1=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max)', sc_lower(:,j); (h_max:-1:0)' flipud(sc_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_sc=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.6 0.6 0.6]);
h2_sc=plot(0:1:h_max, sc_pe(:,j), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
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
h1=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max)', sc2_lower(:,j); (h_max:-1:0)' flipud(sc2_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.6 0.6 0.6]);
plot(0:1:h_max, sc2_pe(:,j), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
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
h1=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max)', sc5_lower(:,j); (h_max:-1:0)' flipud(sc5_upper(:,j))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.6 0.6 0.6]);
h2=plot(0:1:h_max, sc5_pe(:,j), 'b-','LineWidth', 1.4); %#ok<NASGU>
hold on
h5=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
xlim([0 h_max]);
ylim([-1 1]);
set(gca,'FontSize',irf_panel_fontsize)
title(names2{j});

end

lgd_sc = legend(ax_sc2(N), [h2_sc, hpatch_sc], {blp_label,['95% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_sc, ax_sc2, 0.035);

fig2_handle = ancestor(ax_sc2(1),'figure');
fig2_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_sc, ax_sc2, 0.035);
end

%% For multiple shocks: contractionary vs expansionary comparison
if l>1
zz=zeros(1,h_max+1);
names1 = cell(N,1);
for j=1:N
    names1{j} = [blp_prefix,' IRF compare for ',var_names{j}];
end
%Two-line subtitle (matches the replication code's plot_blp_compare_row/
%paper Figure 12) rather than one long line, so it doesn't spill into the
%neighboring panel in this figure's tight 4-column layout.
subtitle_cmp = {'Contractionary v.','Expansionary MP shock'};

figure
set(gcf, 'Units','inches','Position',[1 1 13.333 7.076]); %widescreen, slide-ready size for a multi-panel figure
ax_cmp = gobjects(1,N);
for j=1:N
axis tight
xlim([0 h_max]);
ax_cmp(j) = subplot(1,N,j);
h1=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
hold on
grpyat=[(0:1:h_max)', Bayes_irfs_lower_compare(:,(j-1)*(l-1)+1); (h_max:-1:0)' flipud(Bayes_irfs_upper_compare(:,(j-1)*(l-1)+1))];
grpyat = grpyat(all(isfinite(grpyat),2),:); %drop horizons with NaN bands (e.g., classical LP not identified at long horizons)
hpatch_cmp=patch(grpyat(:,1), grpyat(:,2), [0.7 0.7 0.7],'edgecolor',[0.6 0.6 0.6]);
alpha(0.3)
hold on
h2_cmp=plot(0:1:h_max, Bayes_irfs_compare(:,(j-1)*(l-1)+1), 'b-','LineWidth', 1.4);
hold on
h5=plot(0:1:h_max, zz, 'k-'); %#ok<NASGU>
xlim([0 h_max]);
axis tight
th_cmp = title(names1{j},subtitle_cmp);
set(th_cmp,'FontSize',12); %main title kept clearly bigger than the subtitle below -- title() returns only the main Title handle; the Subtitle is a separate object (get(gca,'Subtitle')) that does NOT auto-scale off the Title's FontSize, so it has to be set explicitly too
set(get(gca,'Subtitle'),'FontSize',9); %smaller subtitle font, combined with subtitle_cmp's own two-line wrapping above, so this stays inside its own panel instead of spilling into the next one
ylabel(units{j})
end

lgd_cmp = legend(ax_cmp(N), [h2_cmp, hpatch_cmp], {blp_label,[num2str(100*c_level),'% ',blp_interval_label]}, 'Orientation','horizontal');
place_legend_below_row(lgd_cmp, ax_cmp, 0.035);

fig_cmp_handle = ancestor(ax_cmp(1),'figure');
fig_cmp_handle.SizeChangedFcn = @(~,~) place_legend_below_row(lgd_cmp, ax_cmp, 0.035);

hold off
end
end
