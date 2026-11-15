import {
  Collapse, FormControl, FormControlLabel, FormHelperText, FormLabel, Link, MenuItem, Paper, Radio, RadioGroup, Stack,
  Switch, TextField, Typography,
} from '@mui/material';
import type { ReactNode } from 'react';
import { applyGating, availability, DEFAULT_PEAK, H_MAX_LIMIT } from '../model/options';
import type { Frequency, Identification, ModelOptions } from '../types';

interface Props {
  options: ModelOptions;
  frequency: Frequency;
  onChange: (next: ModelOptions) => void;
}

function Toggle({ label, help, checked, disabled, onChange }: {
  label: string; help: ReactNode; checked: boolean; disabled?: boolean | string | null; onChange: (v: boolean) => void;
}) {
  return (
    <FormControl disabled={!!disabled}>
      <FormControlLabel label={label} control={<Switch checked={checked} onChange={(e) => onChange(e.target.checked)} />} />
      <FormHelperText sx={{ mt: -0.5, ml: 6 }}>{typeof disabled === 'string' ? disabled : help}</FormHelperText>
    </FormControl>
  );
}

export function SpecificationStep({ options, frequency, onChange }: Props) {
  const set = (patch: Partial<ModelOptions>) => onChange(applyGating({ ...options, ...patch }));
  const avail = availability(options);
  const unit = frequency === 'q' ? 'quarters' : 'months';
  const idOptions: { value: Identification; label: string; help: string }[] = [
    { value: 'raw', label: 'Raw responses', help: 'Responses to a one-unit change in the shock series.' },
    { value: 'normalize', label: 'Unit-normalized responses',
      help: 'Rescaled so the proxied variable rises by one unit on impact.' },
    { value: 'iv', label: 'LP-IV (2SLS control function)',
      help: 'Instruments the proxied variable with the shock series.' },
  ];

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Typography variant="subtitle1" sx={{ mb: 2 }}>Projection settings</Typography>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ mb: 3 }}>
          <TextField select size="small" label="Lags of controls (p)" value={options.p} sx={{ minWidth: 200 }}
                     onChange={(e) => set({ p: Number(e.target.value) })}
                     helperText="Lags of the responses and block exogenous controls">
            {[1, 2, 3, 4, 5, 6, 7, 8].map((p) => <MenuItem key={p} value={p}>{p}</MenuItem>)}
          </TextField>
          <TextField type="number" size="small" label={`Maximum horizon (${unit})`} value={options.h_max}
                     sx={{ minWidth: 200 }}
                     onChange={(e) => {
                       const v = Math.round(Number(e.target.value));
                       if (v >= 1 && v <= H_MAX_LIMIT[frequency]) set({ h_max: v });
                     }}
                     slotProps={{ htmlInput: { min: 1, max: H_MAX_LIMIT[frequency] } }}
                     helperText={`Default 5 years (${frequency === 'q' ? 20 : 60} ${unit})`} />
        </Stack>
        <Stack spacing={1.5}>
          <Toggle label="Time trend" checked={options.trend} onChange={(v) => set({ trend: v })}
                  help="Include a linear time trend with the intercept in every regression." />
          <Toggle label="Long differences (Piger-Stockwell)" checked={options.piger_stockwell}
                  onChange={(v) => set({ piger_stockwell: v })}
                  help="Long-difference responses with Piger-Stockwell controls (first differences of the response). LP-IV is not available with this option." />
          <Toggle label="Leads and lags of the shock" checked={options.leads} onChange={(v) => set({ leads: v })}
                  help="Controls for serial correlation in the shock series. Switch off if the shock is serially uncorrelated." />
          <Toggle label="Sign asymmetry" checked={options.sign_asymmetry} onChange={(v) => set({ sign_asymmetry: v })}
                  help="Separate responses to positive and negative shocks." />
        </Stack>
      </Paper>

      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <FormControl>
          <FormLabel>Response scale and identification</FormLabel>
          <RadioGroup value={options.identification}
                      onChange={(e) => set({ identification: e.target.value as Identification })}>
            {idOptions.map((o) => (
              <Stack key={o.value}>
                <FormControlLabel value={o.value} label={o.label} control={<Radio />}
                                  disabled={!!avail.identification[o.value]} />
                <FormHelperText sx={{ mt: -1, ml: 4 }}>{avail.identification[o.value] ?? o.help}</FormHelperText>
              </Stack>
            ))}
          </RadioGroup>
        </FormControl>
      </Paper>
    </Stack>
  );
}

export function PriorsStep({ options, frequency, onChange }: Props) {
  const set = (patch: Partial<ModelOptions>) => onChange(applyGating({ ...options, ...patch }));
  const avail = availability(options);
  const unit = frequency === 'q' ? 'quarters' : 'months';
  const defaultPeak = Math.min(DEFAULT_PEAK[frequency], options.h_max);
  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <FormControl>
          <FormLabel>Prior on the impulse responses</FormLabel>
          <RadioGroup value={options.prior} onChange={(e) => set({ prior: e.target.value as ModelOptions['prior'] })}>
            <FormControlLabel value="shape" control={<Radio />} label="Shape prior (smooth responses)" />
            <FormHelperText sx={{ mt: -1, ml: 4 }}>
              The benchmark informative prior: smooth impulse responses that shrink towards zero in the long run.
            </FormHelperText>
            <Collapse in={options.prior === 'shape'}>
              <TextField type="number" size="small" label={`Peak horizon (${unit})`} value={options.peak}
                         sx={{ ml: 4, mt: 2, mb: 1, width: 200 }}
                         onChange={(e) => {
                           const v = Math.round(Number(e.target.value));
                           if (v >= 1 && v <= options.h_max) set({ peak: v });
                         }}
                         slotProps={{ htmlInput: { min: 1, max: options.h_max } }}
                         helperText={options.peak === defaultPeak
                           ? `As in the paper (${defaultPeak} ${unit})`
                           : <>Paper: {defaultPeak} {unit} · <Link component="button" type="button"
                               onClick={() => set({ peak: defaultPeak })}>reset</Link></>} />
              <FormHelperText sx={{ ml: 4, mb: 1, maxWidth: 560 }}>
                Where the prior expects the response to be largest: it pulls towards growth up to this horizon
                and decay after it.
              </FormHelperText>
            </Collapse>
            <FormControlLabel value="uninformative" control={<Radio />} label="Uninformative" />
            <FormHelperText sx={{ mt: -1, ml: 4 }}>Remove the shape prior to see what it contributes.</FormHelperText>
          </RadioGroup>
        </FormControl>
      </Paper>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Stack spacing={1.5}>
          <Toggle label="Impact prior" checked={options.impact_prior} disabled={avail.impactPrior}
                  onChange={(v) => set({ impact_prior: v })}
                  help="Prior that the shock series is on the same scale as the proxied variable on impact (also used for the LP-IV first stage)." />
          <Toggle label="Simulate from the prior only" checked={options.prior_only}
                  onChange={(v) => set({ prior_only: v })}
                  help="Show what the priors alone imply for the impulse responses (99% bands), instead of the posterior." />
        </Stack>
      </Paper>
      <Typography variant="body2" color="text.secondary">
        Fixed as in the paper: Minnesota-type prior on residual variances, serial correlation control using the
        previous-horizon disturbance, 500 burn-in and 1,500 retained Gibbs draws (seed 9999), 68% equal-tailed bands.
      </Typography>
    </Stack>
  );
}
