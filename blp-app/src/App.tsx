import ArticleOutlinedIcon from '@mui/icons-material/ArticleOutlined';
import CodeOutlinedIcon from '@mui/icons-material/CodeOutlined';
import BrightnessAutoOutlinedIcon from '@mui/icons-material/BrightnessAutoOutlined';
import DarkModeOutlinedIcon from '@mui/icons-material/DarkModeOutlined';
import LightModeOutlinedIcon from '@mui/icons-material/LightModeOutlined';
import {
  Box, Button, Container, IconButton, Link, Paper, Stack, Step, StepButton, Stepper, Tooltip, Typography,
  useColorScheme,
} from '@mui/material';
import { alpha } from '@mui/material/styles';
import { useMemo, useReducer, useState } from 'react';
import DataStep, { type DataState } from './components/DataStep';
import { PriorsStep, SpecificationStep } from './components/OptionControls';
import Logo from './components/Logo';
import { FadeIn } from './components/Motion';
import OutlierDates from './components/OutlierDates';
import RegimesPanel from './components/RegimesPanel';
import ResultsStep from './components/ResultsStep';
import ThresholdPriorPanel from './components/ThresholdPriorPanel';
import { applyGating, defaultOptions, optionsForFrequency, withoutTransitionValues } from './model/options';
import { buildRunPayload } from './model/payload';
import { sampleRange, sliceSample } from './model/periods';
import { resetGroup, type SettingsGroup } from './model/resetSettings';
import { roleProblems } from './model/sources';
import { transformForFrequency } from './model/transforms';
import type { ModelOptions, SeriesSpec } from './types';

const STEPS = [
  { label: 'Data', caption: 'Series and sample' },
  { label: 'Specification', caption: 'Lags, horizon, identification' },
  { label: 'Priors', caption: 'Shape and impact priors' },
  { label: 'Results', caption: 'Impulse responses' },
];

/** Positions of the steps in STEPS */
const STEP = { data: 0, specification: 1, priors: 2, results: 3 } as const;
const STATE_DEPENDENT_SPECIFICATION_CAPTION = 'Lags, horizon, threshold';

const INITIAL_DATA: DataState = {
  frequency: 'q',
  table: null,
  specs: [],
  proxiedKey: null,
  dataset: null,
  sampleStart: '',
  sampleEnd: '',
  sampleChosen: false,
  outliers: [],
};

const transitionOf = (specs: SeriesSpec[]) => specs.find((spec) => spec.role === 'transition') ?? null;

const mergePatch = (state: DataState, patch: Partial<DataState>): DataState => ({ ...state, ...patch });

export default function App() {
  const [step, setStep] = useState<number>(STEP.data);
  const [data, setData] = useReducer(mergePatch, INITIAL_DATA);
  const [options, setOptions] = useState<ModelOptions>(defaultOptions('q'));
  // What Reset to defaults goes back to: an example's own options, or the general defaults
  const [startingOptions, setStartingOptions] = useState<ModelOptions>(options);
  const [runId, setRunId] = useState(0);

  const startFrom = (next: ModelOptions) => {
    setOptions(next);
    setStartingOptions(next);
  };
  const adjustToData = (adjust: (current: ModelOptions) => ModelOptions) => {
    setOptions(adjust);
    setStartingOptions(adjust);
  };

  const setDataPatch = (patch: Partial<DataState>) => {
    const previousTransition = transitionOf(data.specs);
    if (patch.specs && previousTransition && transitionOf(patch.specs)?.key !== previousTransition.key) {
      adjustToData((current) => ({ ...current, regimes: withoutTransitionValues(current.regimes) }));
    }
    const newFrequency = patch.frequency;
    if (newFrequency && newFrequency !== data.frequency) {
      adjustToData((current) => optionsForFrequency(current, newFrequency));
      const specs = (patch.specs ?? data.specs).map(
        (spec) => ({ ...spec, transform: transformForFrequency(spec.transform, newFrequency) }));
      setData({ ...patch, specs });
      return;
    }
    setData(patch);
  };

  // `options` holds the choices as made; the gating rules (proxied variable
  // chosen on the Data step, peak within the horizon, ...) apply on use.
  const changeOptions = (patch: Partial<ModelOptions>) => setOptions((current) => ({ ...current, ...patch }));
  const changeRegimeOptions = (patch: Partial<ModelOptions['regimes']>) => (
    changeOptions({ regimes: { ...options.regimes, ...patch } }));
  // A transition variable switches to the state-dependent model
  const transitionSpec = transitionOf(data.specs);
  const stateDependent = !!transitionSpec;
  const effectiveOptions = useMemo(
    () => applyGating({ ...options, proxied: !!data.proxiedKey }, stateDependent),
    [options, data.proxiedKey, stateDependent]);

  /** Puts a group of settings back to its defaults; undefined when they are there already. */
  const resetFor = (group: SettingsGroup) => {
    const reset = resetGroup(group, { ...options, proxied: !!data.proxiedKey }, startingOptions, stateDependent);
    return reset ? () => setOptions(reset) : undefined;
  };

  const dataReady = !!data.dataset && roleProblems(data.specs, data.proxiedKey).length === 0;
  // The request, or why it can't be built yet (an outlier date or threshold setting
  // flagged where it is chosen), shown next to the Estimate button
  const { payload, payloadError } = useMemo(() => {
    if (!dataReady || !data.dataset) return { payload: null, payloadError: null };
    try {
      return { payload: buildRunPayload(data.dataset, data.specs, data.proxiedKey, data.sampleStart, data.sampleEnd,
                                        effectiveOptions, data.outliers), payloadError: null };
    } catch (error) {
      return { payload: null, payloadError: (error as Error).message };
    }
  }, [dataReady, data, effectiveOptions]);

  // The chosen sample within the aligned data; all of it while Start and End are not set yet
  const sample = useMemo(() => {
    const periods = data.dataset?.periods ?? [];
    return sampleRange(periods, data.sampleStart, data.sampleEnd) ?? { first: 0, last: periods.length - 1 };
  }, [data.dataset, data.sampleStart, data.sampleEnd]);
  const samplePeriods = useMemo(() => sliceSample(data.dataset?.periods ?? [], sample), [data.dataset, sample]);
  const responses = useMemo(
    () => data.specs.filter((spec) => spec.role === 'response').map(({ key, name }) => ({ key, name })),
    [data.specs]);
  // The transition variable over the chosen sample (the threshold checks use it)
  const transition = useMemo(() => {
    const series = transitionSpec && data.dataset?.series.find((candidate) => candidate.id === transitionSpec.key);
    return series ? { name: series.name, values: sliceSample(series.values, sample) } : null;
  }, [transitionSpec, data.dataset, sample]);

  /** The Data step is always open; the next two need usable data, and the results a request that can be built. */
  const canOpen = (target: number) => {
    if (target === STEP.data) return true;
    return target === STEP.results ? !!payload : dataReady;
  };
  const startRun = () => setRunId((current) => current + 1);

  const width = step === STEP.results ? 'xl' : 'lg';

  return (
    <Box sx={{ minHeight: '100vh', display: 'flex', flexDirection: 'column', bgcolor: 'background.default' }}>
      <Box component="header" sx={(t) => ({
        borderBottom: 1, borderColor: 'divider', py: { xs: 2.5, md: 3 }, mb: { xs: 2.5, md: 3 },
        background: `linear-gradient(180deg, ${alpha(t.palette.primary.main, 0.08)} 0%, transparent 100%)`,
      })}>
        <Container maxWidth={width}>
          <Stack direction="row" spacing={2.5} useFlexGap sx={{ alignItems: 'flex-start' }}>
            <Box sx={{ display: { xs: 'none', sm: 'block' }, mt: 0.5 }}><Logo size={56} /></Box>
            <Box>
              <Typography variant="overline" color="primary" component="p" sx={{ lineHeight: 1.5 }}>
                Econometrics web tool
              </Typography>
              <Typography variant="h4" component="h1">Bayesian Local Projections</Typography>
              <Typography variant="body2" color="text.secondary" sx={{ mt: 1, maxWidth: 920, textWrap: 'balance' }}>
                Impulse responses from Bayesian local projections, linear or state-dependent, with smooth shape
                priors and a control for serial correlation in the projection errors, and classical local
                projections for comparison.
              </Typography>
              <Stack direction="row" spacing={1} useFlexGap sx={{ mt: 1.5, flexWrap: 'wrap' }}>
                <Button component="a" href={PAPER_URL} target="_blank" rel="noopener noreferrer" variant="outlined"
                        size="small" startIcon={<ArticleOutlinedIcon />} sx={HEADER_LINK_SX}>
                  Javed &amp; Morley (2026)
                </Button>
                <Button component="a" href={CODE_URL} target="_blank" rel="noopener noreferrer" variant="outlined"
                        size="small" startIcon={<CodeOutlinedIcon />} sx={HEADER_LINK_SX}>
                  MATLAB code
                </Button>
              </Stack>
            </Box>
          </Stack>
        </Container>
      </Box>

      <Container maxWidth={width} sx={{ flexGrow: 1 }}>
        <Paper variant="outlined" sx={{ px: { xs: 1, sm: 3 }, py: 2, mb: 3 }}>
          <Stepper nonLinear activeStep={step} alternativeLabel
                   sx={{ '& .MuiStepLabel-label.MuiStepLabel-alternativeLabel': { mt: 1 } }}>
            {STEPS.map(({ label, caption }, index) => (
              <Step key={label} completed={index < step && canOpen(index + 1)}>
                <StepButton disabled={!canOpen(index)} onClick={() => setStep(index)}
                            optional={<Typography variant="caption" color="text.secondary"
                                                  sx={{ display: { xs: 'none', sm: 'block' } }}>
                                        {stateDependent && index === STEP.specification
                                          ? STATE_DEPENDENT_SPECIFICATION_CAPTION : caption}
                                      </Typography>}>
                  {label}
                </StepButton>
              </Step>
            ))}
          </Stepper>
        </Paper>

        <FadeIn id={step}>
          {step === STEP.data && <DataStep state={data} setState={setDataPatch} setOptions={startFrom} />}
          {step === STEP.specification && (
            <Stack spacing={3}>
              <SpecificationStep options={effectiveOptions} frequency={data.frequency} onChange={changeOptions}
                                 stateDependent={stateDependent} resetFor={resetFor} />
              {transition && (
                <RegimesPanel value={effectiveOptions.regimes} transition={transition} frequency={data.frequency}
                              onChange={changeRegimeOptions} onReset={resetFor('threshold')} />
              )}
              <OutlierDates outliers={data.outliers} onChange={(next) => setData({ outliers: next })}
                            periods={samplePeriods} responses={responses} options={effectiveOptions} />
            </Stack>
          )}
          {step === STEP.priors && (
            <PriorsStep options={effectiveOptions} frequency={data.frequency} onChange={changeOptions}
                        stateDependent={stateDependent} resetFor={resetFor}
                        thresholdPrior={transition && effectiveOptions.regimes.estimate_threshold && (
                          <ThresholdPriorPanel value={effectiveOptions.regimes} transition={transition}
                                               onChange={changeRegimeOptions} onReset={resetFor('thresholdPrior')} />
                        )} />
          )}
          {step === STEP.results && payload && <ResultsStep key={runId} payload={payload} onTryAgain={startRun} />}
        </FadeIn>

        <Stack direction="row" spacing={2} sx={{ mt: 4, pt: 3, borderTop: 1, borderColor: 'divider',
                                                  justifyContent: 'space-between' }}>
          <Box>{step > STEP.data && <Button variant="outlined" onClick={() => setStep(step - 1)}>Back</Button>}</Box>
          <Box>
            {step < STEP.priors && (
              <Button variant="contained" size="large" disabled={!canOpen(step + 1)} onClick={() => setStep(step + 1)}>
                Next: {STEPS[step + 1].label}
              </Button>
            )}
            {step === STEP.priors && (
              <Stack direction="row" spacing={2} sx={{ alignItems: 'center' }}>
                {payloadError && (
                  <Typography variant="body2" color="error" sx={{ maxWidth: 520, textAlign: 'right' }}>
                    {payloadError}
                  </Typography>
                )}
                <Button variant="contained" size="large" disabled={!payload} sx={{ flexShrink: 0 }}
                        onClick={() => { startRun(); setStep(STEP.results); }}>
                  Estimate
                </Button>
              </Stack>
            )}
          </Box>
        </Stack>
      </Container>

      <Box component="footer" sx={{ mt: 6, py: 3, borderTop: 1, borderColor: 'divider', bgcolor: 'background.paper',
                                    textAlign: 'center' }}>
        {/* Equal outer columns keep the dot centred over the line below */}
        <Typography variant="body2" component="div"
                    sx={{ fontWeight: 500, display: 'grid', gridTemplateColumns: '1fr auto 1fr',
                          '& > :first-child': { justifySelf: 'end' }, '& > :last-child': { justifySelf: 'start' } }}>
          <Link href="https://sites.google.com/site/jamescmorley" target="_blank" rel="noopener noreferrer"
                underline="hover" color="inherit">James Morley</Link>
          <Box component="span" sx={{ mx: 1, color: 'text.secondary' }}>·</Box>
          <Link href="https://sites.google.com/view/naveed-javed/home" target="_blank" rel="noopener noreferrer"
                underline="hover" color="inherit">Naveed Javed</Link>
        </Typography>
        <Typography variant="caption" color="text.secondary" component="p" sx={{ mt: 0.5 }}>
          <Link href="https://crstnn.github.io/" target="_blank" rel="noopener noreferrer" underline="hover"
                color="inherit">Cristian Corrado</Link>
        </Typography>
        <Box sx={{ mt: 1 }}><ThemeToggle /></Box>
      </Box>
    </Box>
  );
}

// Text fragments scroll to the paper's entry and highlight it.
const SITE = 'https://sites.google.com/site/jamescmorley';
const PAPER_URL = `${SITE}/research#:~:text=Diminishing%20Monetary%20Potency,with%20Naveed%20Javed`;
const CODE_URL = `${SITE}/code#:~:text=Diminishing%20Monetary%20Potency,developed%20in%20paper`;

/** Quiet reference buttons, like a paper's PDF and code links: neutral border and text, small corners */
const HEADER_LINK_SX = {
  borderRadius: '6px', borderColor: 'divider', color: 'text.primary', fontWeight: 500,
  '& .MuiButton-startIcon': { color: 'text.secondary' },
  '&:hover': { borderColor: 'text.secondary', bgcolor: 'action.hover' },
} as const;

/** Cycles system → light → dark; the choice is remembered by MUI. */
function ThemeToggle() {
  const { mode, setMode } = useColorScheme();
  const order = ['system', 'light', 'dark'] as const;
  const current = mode ?? 'system';
  const next = order[(order.indexOf(current) + 1) % order.length];
  const icon = { system: <BrightnessAutoOutlinedIcon />, light: <LightModeOutlinedIcon />,
                 dark: <DarkModeOutlinedIcon /> }[current];
  return (
    <Tooltip title={`Theme: ${current} (switch to ${next})`}>
      <IconButton size="small" onClick={() => setMode(next)} aria-label={`Theme: ${current}. Switch to ${next}.`}
                  sx={{ color: 'text.secondary', '& svg': { fontSize: 18 } }}>{icon}</IconButton>
    </Tooltip>
  );
}
