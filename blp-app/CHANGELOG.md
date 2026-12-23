# Changelog

## 1.4.0 (2026-12-23)

### Features

- use the impact and uninformative priors of the MATLAB code (277369c)

## 1.3.0 (2026-12-23)

### Features

- allow no proxied variable and prior-only runs for the state-dependent model (ccf349e)

### Bug fixes

- **ui:** name the columns of prior-only CSV files after the prior (d6a434e)
- **ui:** open and close the threshold settings in one movement (235b3e8)

## 1.2.0 (2026-12-23)

### Features

- **ui:** fold the less used settings and move the threshold prior to Priors (f896460)

## 1.1.0 (2026-12-22)

### Features

- **ui:** label the changed settings on the results page (a32eb76)
- **ui:** offer to reset each box of settings to its defaults (134e1ae)

## 1.0.4 (2026-12-22)

### Bug fixes

- **ui:** stop settings carrying over when the data changes (093cfa3)

## 1.0.3 (2026-12-22)

### Bug fixes

- **ui:** make the steps bar shorter and the description narrower (eb875c5)
- **ui:** resize the FRED dialog smoothly as a series loads (ddcf411)

## 1.0.2 (2026-12-22)

### Bug fixes

- **ui:** simplify the link preview image and label the site an econometrics web tool (642587d)
- **ui:** make the site header shorter (3bad423)

## 1.0.1 (2026-12-21)

### Performance

- **ui:** paint the empty data box and the font with the rest of the page (67321a5)

## 1.0.0 (2026-12-20)

## 0.28.7 (2026-12-20)

### Bug fixes

- **ui:** offer to try again only after an error or a cancel, not during or after a run (710ecc9)

## 0.28.6 (2026-12-20)

### Bug fixes

- **ui:** use the full sample of newly loaded data, not the window chosen for the old data (8dffeda)
- **ui:** readable PNG charts in dark mode, and CSV files that open cleanly in Excel (0ff6742)
- **ui:** retry a run when Cloud Run answers 502, 503 or 504, or a stream line arrives garbled (bad9bdc)
- **ui:** say "impose the threshold" throughout, and correct the run time, transform and band notes (73a67f8)

## 0.28.5 (2026-12-20)

### Bug fixes

- **api:** refuse a flat prior when the transition's 10th and 90th percentiles are equal (c10bc2c)

## 0.28.4 (2026-12-20)

### Bug fixes

- **ui:** fetch a FRED series again when another change cut its first fetch off (cff9a58)
- **ui:** keep year-on-year differences and annualised scales across a change of frequency (29836ad)
- **ui:** give default roles only to a first paste, around the FRED series already there (27852fe)

## 0.28.3 (2026-12-20)

### Refactoring

- **ui:** split the Data step and move its logic to the model (04209c5)

## 0.28.2 (2026-12-20)

### Refactoring

- **ui:** clearer names in the API client, App and the model files (20206b5)
- **ui:** one helper for where the sample sits in the periods (49aaeb9)

## 0.28.1 (2026-12-20)

### Refactoring

- **ui:** clearer names and smaller parts in the results pages (34febe3)

## 0.28.0 (2026-12-20)

### Features

- **ui:** send every model setting with the run event (e125300)

## 0.27.0 (2026-12-20)

### Features

- serial correlation results for the state-dependent model (0d3fd1b)

## 0.26.1 (2026-12-20)

### Bug fixes

- **ui:** redraw the site mark with clean edges (9e95fb1)

## 0.26.0 (2026-12-20)

### Features

- **ui:** send the web and API versions with each run event (5972897)

## 0.25.2 (2026-12-20)

### Bug fixes

- **ui:** name the transition variable's role in its preview chart (5836a45)

## 0.25.1 (2026-12-20)

### Bug fixes

- **ui:** name the linear example and start the threshold at the prior's centre (aabac97)

## 0.25.0 (2026-12-19)

### Features

- **ui:** add the state-dependent model (2c9c961)
- **ui:** show the state-dependent model's limits before a run (157c792)
- **ui:** explain a disabled Estimate and tidy the state-dependent steps (a9bbc8f)
- **ui:** report the model in the run_estimation event (ade3701)
- **ui:** warn when no observation is firmly in a regime (aa4048a)

### Bug fixes

- **ui:** readable date labels on the regime weights chart (2cf7bbc)
- **ui:** name the state-dependent example button like the linear one (d898d79)
- **ui:** say imposed threshold, and that one of several candidates is the transition variable (65060ca)
- **ui:** draw bands only where both bounds exist (fe39845)
- **ui:** say imposed in the state-dependent note (f989e5a)
- **ui:** say imposed in the progress note and round the reported weight down (e229575)

### Refactoring

- **api:** check the C binding against its headers and share the rules (c5df06c)
- **ui:** share the number field, chart grid and ordinals (41cce72)

### Documentation

- note where the classical state-dependent LP stops (ba299e5)

## 0.24.1 (2026-12-14)

### Refactoring

- **ui:** quieter header links (4e9722e)

## 0.24.0 (2026-12-14)

### Features

- **ui:** send a run_estimation event to analytics when a run starts (52940c5)
- **ui:** load Google Analytics directly instead of through Tag Manager (8c4ab01)

## 0.23.0 (2026-12-14)

### Features

- add a sitemap and the Search Console verification tag (c79da7a)

## 0.22.1 (2026-12-11)

### Bug fixes

- **ui:** paste a copied column into the grid from a selected cell (5087381)

## 0.22.0 (2026-12-11)

### Features

- allow a peak horizon of 0 and a choice of flexibility hyperparameter (cbd71ce)

### Bug fixes

- **ui:** paste columns into a table with FRED series (12d9c53)

## 0.21.2 (2026-12-11)

### Bug fixes

- **deploy:** serve the site from bayesianlocalprojections.com (fa951ec)

## 0.21.1 (2026-12-10)

### Refactoring

- **ui:** build the data grid's role stripes in a typed helper (c298cbc)

### Build

- **deps:** update dependencies within their ranges (586844c)
- **deps:** declare the updated versions in package.json (a0c0108)

## 0.21.0 (2026-12-10)

### Features

- **ui:** start without a proxied variable for your own data (4a574bd)

## 0.20.2 (2026-12-08)

### Bug fixes

- **ui:** outlier dates start one observation later with long differences (b221bdb)

## 0.20.1 (2026-12-08)

### Bug fixes

- **ui:** start unnormalized without outlier dates after clearing or pasting new data (e683c50)

## 0.20.0 (2026-12-08)

### Features

- **ui:** outlier dates, NZ example defaults and a note when the K+1 average is undefined (fa7c56d)

## 0.19.0 (2026-12-07)

### Features

- **api:** limit response variables to four (784ae16)

### Refactoring

- **ui:** take series limits from named constants (d007332)

## 0.18.0 (2026-12-05)

### Features

- **ui:** add serial correlation control lags and the December defaults (d63ceb8)

## 0.17.0 (2026-12-03)

### Features

- **ui:** header links to the paper and code, a draws note and the theme switch in the footer (a5e6258)

### Refactoring

- **ui:** trim comments in the header and draws note (4902e79)

## 0.16.1 (2026-11-28)

### Bug fixes

- **ui:** centre the footer names (#20) (2d3cdcf)

## 0.16.0 (2026-11-28)

### Features

- **ui:** show my full name in the footer (#19) (e7c6eb0)

## 0.15.0 (2026-11-23)

### Features

- **ui:** make the zero line on the charts bolder (f6b26ca)

## 0.14.0 (2026-11-23)

### Features

- **ui:** link Naveed Javed's name in the footer to his site (7e8d583)

## 0.13.4 (2026-11-19)

### Bug fixes

- **ui:** the data table scrolls to a column that was just added (4b4b157)

## 0.13.3 (2026-11-19)

### Bug fixes

- **ui:** fetch the data grid and charts in the background once the page shows (3920b50)

## 0.13.2 (2026-11-19)

### Bug fixes

- **ui:** show a message instead of a blank page when part of the app fails to load (37111bf)

## 0.13.1 (2026-11-19)

### Bug fixes

- **ui:** an edited date cell shows the new date (8537d53)

## 0.13.0 (2026-11-19)

### Features

- **ui:** wake the server when the page loads (59a4bb6)

## 0.12.3 (2026-11-19)

### Bug fixes

- **ui:** pressing Enter in the FRED dialog no longer reopens the Add series menu (1e305ea)

## 0.12.2 (2026-11-17)

### Bug fixes

- **ui:** pasting into the table always fills cells, never replaces it (f3f9c07)

## 0.12.1 (2026-11-17)

### Bug fixes

- **ui:** data table problems found in an audit of pastes, dates and the sample (0b0511d)
- **ui:** one header rule for new tables and pastes into the table (6d117e8)

## 0.12.0 (2026-11-17)

### Features

- **ui:** one date format in the data table and a note on FRED-only rows (242d92b)

## 0.11.0 (2026-11-17)

### Features

- **ui:** wake the server when the FRED dialog opens (b5fc674)

## 0.10.1 (2026-11-16)

### Bug fixes

- **ui:** remove the chart button that uploads data to Plotly Cloud (92793c2)

## 0.10.0 (2026-11-16)

### Features

- **ui:** load the Google tag for analytics at the top of the page (fcb4035)

## 0.9.2 (2026-11-16)

### Bug fixes

- **deploy:** point the site at the Cloud Run API (d3457f9)

## 0.9.1 (2026-11-16)

### Bug fixes

- **ui:** pick a proxied variable when the first response is added after the shock (517bef3)
- **ui:** editing the horizon no longer overwrites the peak (7319513)
- **ui:** a FRED lookup that can't reach the server says so and can be retried (33f7c6f)

## 0.9.0 (2026-11-16)

### Features

- **ui:** one data table for your own series and FRED series (d7e57e6)

### Bug fixes

- **data:** read pasted and uploaded data the same way on every system (1cf4749)
- **data:** name each series' dates when they don't overlap (54e3a0b)
- **ui:** don't report your own earlier run as someone else's (e2a1c4e)

## 0.8.0 (2026-11-16)

### Features

- **ui:** show place in line, shared runs and retry when the server is busy (2a91670)

## 0.7.0 (2026-11-15)

### Features

- **ui:** peak horizon field for the shape prior (983fcca)

## 0.6.0 (2026-11-15)

### Features

- **ui:** favicons, app manifest, link previews and a 404 page (0363393)

## 0.5.0 (2026-11-15)

### Features

- **ui:** series cards, more breathing room and motion (bfd43bd)

## 0.4.0 (2026-11-15)

### Features

- **ui:** align data live in the browser without a load step (9235e16)

### Bug fixes

- **ui:** reject decimal commas in pasted numbers (1f611ac)
- **ui:** explain quarterly data under monthly and FRED errors (6f2d1a5)

## 0.3.0 (2026-11-15)

### Features

- **ui:** add the New Zealand example and tidy the Data step (2d38546)

## 0.2.0 (2026-11-15)

### Features

- **ui:** enter data in a spreadsheet grid on one Data pane (1e7f7ab)

### Documentation

- describe the MATLAB implementation in neutral terms (f07bd05)

## 0.1.0 (2026-11-15)

### Features

- **ui:** add React frontend for data, specification, priors and results (c5bff9c)
- **ui:** add read-only data table to the Data step (1d19d10)
- **ui:** refresh visual design and credit the web tool under the authors (bd32f48)
- **ui:** configure the frontend through per-environment env files (5f77d40)

### Bug fixes

- **ui:** make the proxied choice select-only with an explicit clear (b5eed67)
- **deps:** use patched minimatch in typescript-eslint (679a5bc)

### Performance

- **ui:** load the data table only when its tab is opened (55b2455)

### Refactoring

- **ui:** share CSV export helpers and test the result exports (8a79c9e)
