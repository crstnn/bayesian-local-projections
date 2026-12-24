# Changelog

## 1.2.3 (2026-12-24)

### Bug fixes

- **api:** read the usage files in parallel so new servers answer sooner (98eddb2)

## 1.2.2 (2026-12-23)

### Bug fixes

- **api:** give slow runs more servers when several start at once (ca97224)

## 1.2.1 (2026-12-23)

### Bug fixes

- **api:** start servers sooner, up to 8, and allow 100 runs an hour per address (e975d0e)

## 1.2.0 (2026-12-23)

### Features

- **matlab:** update to the 23 December code (8a4f17c)
- use the impact and uninformative priors of the MATLAB code (277369c)

### Build

- **codegen:** regenerate C and fixtures (862c1a9)

## 1.1.0 (2026-12-23)

### Features

- allow no proxied variable and prior-only runs for the state-dependent model (ccf349e)

### Bug fixes

- **api:** keep runs with and without a proxied variable apart in the cache (0c33070)

## 1.0.0 (2026-12-20)

### Bug fixes

- **matlab:** stop with a clear message when the threshold search range collapses (224be46)

### Build

- **codegen:** regenerate C and fixtures (abd726e)

## 0.10.4 (2026-12-20)

### Bug fixes

- **api:** read the other instances' usage files every 30 s, not on every check (f9e294e)
- **api:** send a value the linear model leaves undefined as null, not as invalid JSON (12db4ff)
- **api:** say "impose the threshold" in messages, and say what to do about a sample that is too long (e4580be)

## 0.10.3 (2026-12-20)

### Bug fixes

- **api:** refuse a flat prior when the transition's 10th and 90th percentiles are equal (c10bc2c)
- **api:** give a request a fresh run when its run is being stopped (1a94960)

## 0.10.2 (2026-12-20)

### Refactoring

- **api:** clearer names and smaller functions in the request, results, options and run code (d50c3f4)

## 0.10.1 (2026-12-20)

### Refactoring

- **ui:** clearer names and smaller parts in the results pages (34febe3)

## 0.10.0 (2026-12-20)

### Features

- serial correlation results for the state-dependent model (0d3fd1b)

### Build

- **codegen:** regenerate C and fixtures (d2e1cd8)

## 0.9.5 (2026-12-20)

### Bug fixes

- **api:** refuse a transition variable that is mostly one value (8b5a0b8)

## 0.9.4 (2026-12-20)

### Bug fixes

- **api:** stop a run early only when it would take twice the time limit (326cc68)

## 0.9.3 (2026-12-20)

### Bug fixes

- **api:** require observations at the longest horizon of the state-dependent model (f642c67)

## 0.9.2 (2026-12-20)

### Bug fixes

- **api:** send no prior centre with an imposed threshold (73c28f1)

## 0.9.1 (2026-12-20)

### Bug fixes

- **ui:** name the linear example and start the threshold at the prior's centre (aabac97)

## 0.9.0 (2026-12-19)

### Features

- **api:** add the state-dependent model (7400c49)
- **api:** threshold densities per percentile point (42f6610)
- **api:** guard the state-dependent model's thresholds, memory and run time (565bb12)
- **api:** peak of 0 and the flexibility hyperparameter in the state-dependent model (b560596)
- **matlab:** update to the 18 December code (aea8b8c)

### Bug fixes

- **ui:** say imposed threshold, and that one of several candidates is the transition variable (65060ca)
- **api:** size checks for the state-dependent model after the December code (d5b63c7)

### Refactoring

- **matlab:** let MATLAB Coder compile the regime-switching code (6c4f179)
- **api:** check the C binding against its headers and share the rules (c5df06c)

### Build

- **codegen:** regenerate C and fixtures (c4ecdbf)
- **codegen:** regenerate C and fixtures (81fda1d)
- **codegen:** regenerate C and fixtures (bd24cac)

## 0.8.1 (2026-12-11)

### Refactoring

- rename the MATLAB folders to matlab and codegen-tools (2ac5ba9)

### Build

- **codegen:** regenerate C and fixtures (e7fa49f)

## 0.8.0 (2026-12-11)

### Features

- allow a peak horizon of 0 and a choice of flexibility hyperparameter (cbd71ce)

### Build

- **codegen:** regenerate C and fixtures (c919f3e)

## 0.7.2 (2026-12-11)

### Bug fixes

- **deploy:** serve the site from bayesianlocalprojections.com (fa951ec)

## 0.7.1 (2026-12-08)

### Bug fixes

- **api:** outlier dates start one observation later with long differences (8d408af)

## 0.7.0 (2026-12-08)

### Features

- **matlab:** add outlier dummies for any equation and the regime-switching code (0274f12)
- **api:** accept outlier dates with the responses they apply to (5906e4a)
- **ui:** outlier dates, NZ example defaults and a note when the K+1 average is undefined (fa7c56d)

### Bug fixes

- **codegen:** order source files the same way on every system for the source hash (a88bcb6)

### Build

- **codegen:** regenerate C and fixtures (26bd3a7)

## 0.6.0 (2026-12-07)

### Features

- **api:** limit response variables to four (784ae16)

### Refactoring

- **ui:** take series limits from named constants (d007332)

## 0.5.1 (2026-12-07)

### Performance

- **codegen:** call OpenBLAS for matrix products and factorisations (e5413c0)

### Build

- **ci:** install OpenBLAS in the image and the checks (5d52571)
- **codegen:** regenerate C and fixtures (0cc8f9b)

## 0.5.0 (2026-12-05)

### Features

- **matlab:** update the linear code to the December 2026 version (f6a3e9b)
- **codegen:** pass the serial correlation control lags to the entry point (49b9b22)
- **api:** add serial correlation control lags and the December defaults (0d2fb6f)

### Build

- **codegen:** regenerate C and fixtures (0f7aaeb)

## 0.4.6 (2026-11-17)

### Performance

- **api:** precompile the standard library and app in the image (4272571)

## 0.4.5 (2026-11-17)

### Refactoring

- **matlab:** remove the old single-file NZ script and its Piger-Stockwell copies (ada44f4)
- **matlab:** shorten the dummies2 instrument comment in CLP_diff_fcn (16097d6)

### Build

- **codegen:** regenerate C and fixtures (c2688ad)
- **codegen:** regenerate C and fixtures (20af36b)

## 0.4.4 (2026-11-16)

### Bug fixes

- **api:** answer unknown addresses and methods with JSON errors (633318b)

## 0.4.3 (2026-11-16)

### Bug fixes

- **deps:** run the api and its tests on Python 3.15 (c256100)

## 0.4.2 (2026-11-16)

### Bug fixes

- **api:** turn off gunicorn's unused control socket, which logged an error at start (3fb1ad0)
- **api:** a repeated estimation no longer fails while sending its stored result (cb9c2da)

## 0.4.1 (2026-11-16)

### Bug fixes

- **api:** reject request parts of the wrong type with a clear message (29cb071)
- **api:** say what usually stops an estimation part-way (22b08c7)

## 0.4.0 (2026-11-16)

### Features

- **api:** fair run queue, shared runs and state shared across instances (ed35797)
- **codegen:** one command for code generation on windows, macos and linux (4602438)

### Bug fixes

- **matlab:** keep controls with an exact zero in controls too (df0ea1d)
- **codegen:** generate plain C so the library also builds on ARM (bdd3b7f)

### Refactoring

- **matlab:** split the run script into estimate, plot and report (760bf28)
- **codegen:** compile blp_estimate instead of a copy of the run script (632bbc1)

## 0.3.0 (2026-11-15)

### Features

- **codegen:** shape-prior peak horizon as setting 18 (8fdc2c8)
- **api:** let users set the shape-prior peak horizon (d691613)

### Bug fixes

- **matlab:** keep controls that contain an exact zero (138346d)

## 0.2.1 (2026-11-15)

### Bug fixes

- **api:** close a rate-limit bypass and bound run inputs (ef28ade)

## 0.2.0 (2026-11-15)

### Features

- **api:** serve FRED series for the browser to transform and align (a3183f7)

### Bug fixes

- **api:** reject malformed FRED IDs and absurdly large values (b18caa9)

## 0.1.1 (2026-11-15)

### Bug fixes

- **data:** use the longest complete stretch when series have gaps (5bf42a6)

### Documentation

- describe the MATLAB implementation in neutral terms (f07bd05)

## 0.1.0 (2026-11-15)

### Features

- add matlab code (54af420)
- update MATLAB code (1bc7942)
- **codegen:** add web tool entry point and code generation scripts (f677400)
- **api:** add Flask backend with FRED proxy and streamed estimation runs (d828e9c)
- **deploy:** add Cloud Run container and Google Cloud setup script (55d99fc)
- **api:** load backend settings from per-environment env files (df36418)
- **api:** cap total estimation time per day and month (67c4d6f)

### Bug fixes

- **matlab:** use same-origin serial correlation control under long differences (76e3211)
- **data:** only explain the sample start or end when series differ (2a5995f)
- **api:** reject a transform that is not an object with a 400 (2729646)

### Refactoring

- **matlab:** make linear BLP code compatible with MATLAB Coder (af8a4c1)
- **api:** simplify backend env files to .env plus .env.<env> (17a8d46)
