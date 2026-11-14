import { Alert, Box, Button, Container, Link, Paper, Stack, Step, StepButton, Stepper, Typography } from '@mui/material';
import { useMemo, useReducer, useState } from 'react';
import DataStep, { roleProblems, type DataState } from './components/DataStep';
import { PriorsStep, SpecificationStep } from './components/OptionControls';
import ResultsStep from './components/ResultsStep';
import { applyGating, defaultOptions, DEFAULT_H_MAX } from './model/options';
import { buildRunPayload } from './model/payload';
import type { ModelOptions } from './types';

const STEPS = ['Data', 'Specification', 'Priors', 'Results'];

const initialData: DataState = {
  frequency: 'q', pasted: '', table: null, specs: [], proxiedKey: null, dataset: null, sampleStart: '', sampleEnd: '',
};

export default function App() {
  const [step, setStep] = useState(0);
  const [data, setData] = useReducer((s: DataState, patch: Partial<DataState>) => ({ ...s, ...patch }), initialData);
  const [options, setOptions] = useState<ModelOptions>(defaultOptions('q'));
  const [runId, setRunId] = useState(0);

  const setDataPatch = (patch: Partial<DataState>) => {
    if (patch.frequency && patch.frequency !== data.frequency) {
      setOptions((o) => ({ ...o, h_max: DEFAULT_H_MAX[patch.frequency!] }));
    }
    setData(patch);
  };

  // The proxied variable chosen on the Data step drives option gating.
  const effectiveOptions = useMemo(
    () => applyGating({ ...options, proxied: !!data.proxiedKey }), [options, data.proxiedKey]);

  const dataReady = !!data.dataset && roleProblems(data.specs, data.proxiedKey).length === 0;
  const payload = useMemo(() => {
    if (!dataReady || !data.dataset) return null;
    try {
      return buildRunPayload(data.dataset, data.specs, data.proxiedKey, data.sampleStart, data.sampleEnd,
                             effectiveOptions);
    } catch {
      return null;
    }
  }, [dataReady, data, effectiveOptions]);

  const canOpen = (i: number) => i === 0 || (i < 3 ? dataReady : !!payload);

  return (
    <Box sx={{ minHeight: '100vh', bgcolor: 'background.default', pb: 8 }}>
      <Box component="header" sx={{ bgcolor: 'background.paper', borderBottom: 1, borderColor: 'divider', py: 2, mb: 3 }}>
        <Container maxWidth="xl">
          <Typography variant="h5" component="h1">Bayesian Local Projections</Typography>
          <Typography variant="body2" color="text.secondary">
            Impulse responses by Bayesian local projections with shape priors and a control for serial correlation,
            following <Link href="https://sites.google.com/site/jamescmorley/research" target="_blank" rel="noopener noreferrer">
            Javed and Morley (2026)</Link>, with classical LP for comparison.
          </Typography>
        </Container>
      </Box>

      <Container maxWidth="xl">
        <Paper variant="outlined" sx={{ p: 2, mb: 3 }}>
          <Stepper nonLinear activeStep={step} alternativeLabel>
            {STEPS.map((label, i) => (
              <Step key={label} completed={i < step && canOpen(i + 1)}>
                <StepButton disabled={!canOpen(i)} onClick={() => setStep(i)}>{label}</StepButton>
              </Step>
            ))}
          </Stepper>
        </Paper>

        {step === 0 && <DataStep state={data} setState={setDataPatch} />}
        {step === 1 && <SpecificationStep options={effectiveOptions} frequency={data.frequency} onChange={setOptions} />}
        {step === 2 && <PriorsStep options={effectiveOptions} onChange={setOptions} />}
        {step === 3 && payload && <ResultsStep key={runId} payload={payload} />}

        <Stack direction="row" spacing={2} sx={{ mt: 3 }}>
          {step > 0 && <Button onClick={() => setStep(step - 1)}>Back</Button>}
          {step < 2 && <Button variant="contained" disabled={!canOpen(step + 1)} onClick={() => setStep(step + 1)}>Next</Button>}
          {step === 2 && (
            <Button variant="contained" disabled={!payload} onClick={() => { setRunId((r) => r + 1); setStep(3); }}>
              Estimate
            </Button>
          )}
          {step === 3 && <Button variant="outlined" onClick={() => setRunId((r) => r + 1)}>Run again</Button>}
        </Stack>
        {step === 0 && !dataReady && data.specs.length > 0 && data.dataset === null && (
          <Alert severity="info" sx={{ mt: 2 }}>Load and align the data to continue.</Alert>
        )}
      </Container>

      <Box component="footer" sx={{ position: 'fixed', bottom: 0, left: 0, right: 0, py: 1, textAlign: 'center',
                                    bgcolor: 'background.paper', borderTop: 1, borderColor: 'divider', fontSize: 13 }}>
        <Link href="https://sites.google.com/site/jamescmorley" target="_blank" rel="noopener noreferrer">James Morley</Link>
        {' · '}Naveed Javed{' · '}
        <Link href="https://crstnn.github.io/" target="_blank" rel="noopener noreferrer" sx={{ fontSize: 11 }}>@cristian</Link>
      </Box>
    </Box>
  );
}
