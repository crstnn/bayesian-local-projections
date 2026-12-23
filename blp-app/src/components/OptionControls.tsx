import InfoOutlinedIcon from '@mui/icons-material/InfoOutlined';
import {
  Box, Collapse, FormControl, FormControlLabel, FormHelperText, FormLabel, MenuItem, Radio, RadioGroup, Stack,
  Switch, TextField, Tooltip, Typography,
} from '@mui/material';
import { type ReactNode } from 'react';
import {
  availability, DEFAULT_FLEXIBILITY, DEFAULT_H_MAX, DEFAULT_P, DEFAULT_PEAK, FLEXIBILITY_CHOICES, H_MAX_LIMIT, P_LIMIT,
  SCC_LAGS_LIMIT,
} from '../model/options';
import type { SettingsGroup } from '../model/resetSettings';
import { projectionSummary, shapePriorSummary } from '../model/settingsSummary';
import type { Frequency, Identification, ModelOptions } from '../types';
import MatlabPill from './MatlabPill';
import { MoreSettings } from './MoreSettings';
import SettingsBox from './SettingsBox';
import { useNumberText } from './useNumberText';

interface Props {
  /** The options in effect (after the gating rules), for display. */
  options: ModelOptions;
  frequency: Frequency;
  /** Only what the user changed: the app keeps the choices as made and applies
   * the gating rules when it uses them, so a temporarily short horizon, say,
   * doesn't overwrite the chosen peak. */
  onChange: (patch: Partial<ModelOptions>) => void;
  /** A transition variable is chosen: the state-dependent model */
  stateDependent?: boolean;
  /** Puts a group of settings back to its defaults; undefined when they are there already */
  resetFor: (group: SettingsGroup) => (() => void) | undefined;
}

/** A whole-number field that can be edited freely: what's typed stays in the
 * field, each valid value is saved as you go, and leaving the field puts back
 * the last valid value. */
function WholeNumberField({ label, value, min, max, onCommit, helperText, sx }: {
  label: string; value: number; min: number; max: number; onCommit: (v: number) => void;
  helperText: ReactNode; sx?: object;
}) {
  const field = useNumberText(value, (v) => Number.isInteger(v) && v >= min && v <= max, onCommit);
  return (
    <TextField type="number" size="small" label={label} value={field.text} sx={sx} error={!field.valid}
               onChange={(e) => field.onChange(e.target.value)} onBlur={field.onBlur}
               slotProps={{ htmlInput: { min, max, step: 1 } }}
               helperText={field.valid ? helperText : `A whole number from ${min} to ${max}`} />
  );
}

function Toggle({ label, help, checked, unavailable, matlabOnly, onChange }: {
  label: string; help: ReactNode; checked: boolean; onChange: (v: boolean) => void;
  /** Why it can't be used, shown instead of the help text */
  unavailable?: string | null;
  /** How to use it in the MATLAB code, when only that has it */
  matlabOnly?: string | null;
}) {
  return (
    <FormControl disabled={!!unavailable || !!matlabOnly}>
      <Stack direction="row" sx={{ alignItems: 'center', flexWrap: 'wrap' }}>
        <FormControlLabel label={label} control={<Switch checked={checked} onChange={(e) => onChange(e.target.checked)} />} />
        {matlabOnly && <MatlabPill note={matlabOnly} />}
      </Stack>
      <FormHelperText sx={{ mt: { xs: matlabOnly ? 0.5 : -0.5, sm: -0.5 }, ml: 6 }}>{unavailable ?? help}</FormHelperText>
    </FormControl>
  );
}

export function SpecificationStep({ options, frequency, onChange, stateDependent = false, resetFor }: Props) {
  const set = onChange;
  const avail = availability(options, stateDependent);
  const unit = frequency === 'q' ? 'quarters' : 'months';
  const maxK = SCC_LAGS_LIMIT[frequency];
  const idOptions: { value: Identification; label: string; help: string }[] = [
    { value: 'raw', label: 'Raw responses', help: 'Responses to a one-unit change in the shock series.' },
    { value: 'normalize', label: 'Unit-normalized responses',
      help: 'Rescaled so the proxied variable rises by one unit on impact.' },
    { value: 'iv', label: 'LP-IV (2SLS control function)',
      help: 'Instruments the proxied variable with the shock series.' },
  ];

  return (
    <Stack spacing={3}>
      <SettingsBox onReset={resetFor('projection')}>
        <Typography variant="subtitle1" sx={{ mb: 2 }}>Projection settings</Typography>
        <Box sx={{ display: 'grid', gap: 2, mb: 3, gridTemplateColumns: { xs: '1fr', md: 'repeat(2, 1fr)' } }}>
          <WholeNumberField label={`Maximum horizon (${unit})`} value={options.h_max} min={1}
                            max={H_MAX_LIMIT[frequency]} onCommit={(v) => set({ h_max: v })}
                            helperText={`Default 5 years (${DEFAULT_H_MAX[frequency]} ${unit})`} />
          <TextField select size="small" label="Lags of other controls (p)" value={options.p}
                     onChange={(e) => set({ p: Number(e.target.value) })}
                     helperText={`Lags of the responses and block exogenous controls. Default ${DEFAULT_P[frequency]}; up to ${P_LIMIT[frequency]}`}>
            {Array.from({ length: P_LIMIT[frequency] }, (_, i) => i + 1)
              .map((p) => <MenuItem key={p} value={p}>{p}</MenuItem>)}
          </TextField>
        </Box>
        <Stack spacing={1.5}>
          <Toggle label="Long differences (Piger-Stockwell)" checked={options.piger_stockwell}
                  onChange={(v) => set({ piger_stockwell: v })}
                  help="Long-difference responses with Piger-Stockwell controls (first differences of the response). LP-IV is not available with this option." />
          <Toggle label="Sign asymmetry" checked={options.sign_asymmetry} matlabOnly={avail.matlabOnly.signAsymmetry}
                  onChange={(v) => set({ sign_asymmetry: v })}
                  help="Separate responses to positive and negative shocks." />
        </Stack>
        <Box sx={{ mt: 2.5 }}>
          <MoreSettings summary={projectionSummary(options)}>
            <Stack spacing={2}>
              <WholeNumberField label="Lags of serial correlation controls (K)" value={options.scc_lags} min={1} max={maxK}
                                onCommit={(v) => set({ scc_lags: v })} sx={{ maxWidth: 620 }}
                                helperText={<>Maximum lags of previous horizon disturbances to include, or <i>h</i> lags
                                  if <i>h</i> &lt; K. Default 1; up to {maxK}</>} />
              <Toggle label="Time trend" checked={options.trend} onChange={(v) => set({ trend: v })}
                      help="Include a linear time trend with the intercept in every regression." />
              <Toggle label="Leads and lags of the shock" checked={options.leads} onChange={(v) => set({ leads: v })}
                      help="Controls for serial correlation in the shock series. Switch off if the shock is serially uncorrelated." />
            </Stack>
          </MoreSettings>
        </Box>
      </SettingsBox>

      <SettingsBox onReset={resetFor('identification')}>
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
      </SettingsBox>
    </Stack>
  );
}

export function DrawsInfo() {
  return (
    <Tooltip enterTouchDelay={0} leaveTouchDelay={4000}
             title="The web tool runs with a fixed number of Gibbs draws. For more draws, download the MATLAB code (link at the top of the page).">
      <Box component="span" tabIndex={0} aria-label="About the number of draws"
           sx={{ display: 'inline-flex', verticalAlign: 'text-bottom', ml: 0.5, cursor: 'help', color: 'text.secondary' }}>
        <InfoOutlinedIcon sx={{ fontSize: 16 }} />
      </Box>
    </Tooltip>
  );
}

export function PriorsStep({ options, frequency, onChange, stateDependent = false, resetFor, thresholdPrior }: Props & {
  /** The box for the prior on an estimated threshold */
  thresholdPrior?: ReactNode;
}) {
  const set = onChange;
  const avail = availability(options, stateDependent);
  const unit = frequency === 'q' ? 'quarters' : 'months';
  const defaultPeak = Math.min(DEFAULT_PEAK[frequency], options.h_max);
  return (
    <Stack spacing={3}>
      <SettingsBox onReset={resetFor('shapePrior')}>
        <FormControl>
          <FormLabel>Prior on the impulse responses</FormLabel>
          <RadioGroup value={options.prior} onChange={(e) => set({ prior: e.target.value as ModelOptions['prior'] })}>
            <FormControlLabel value="shape" control={<Radio />} label="Shape prior (smooth responses)" />
            <FormHelperText sx={{ mt: -1, ml: 4 }}>
              The benchmark informative prior: smooth impulse responses that shrink towards zero in the long run.
            </FormHelperText>
            <Collapse in={options.prior === 'shape'}>
              <Box sx={{ ml: 4, my: 1 }}>
                <MoreSettings title="Shape prior settings" summary={shapePriorSummary(options, frequency)}>
                  <WholeNumberField label={`Peak horizon (${unit})`} value={options.peak} min={0} max={options.h_max}
                                    onCommit={(v) => set({ peak: v })} sx={{ mt: 1, mb: 1, width: 200 }}
                                    helperText={options.peak === defaultPeak
                               ? `As in the paper (${defaultPeak} ${unit})`
                               : `Paper: ${defaultPeak} ${unit}`} />
                  <FormHelperText sx={{ ml: 0, mb: 1, maxWidth: 560 }}>
                    Where the prior expects the response to be largest: it pulls towards growth up to this horizon
                    and decay after it. With 0 it expects the largest response on impact.
                  </FormHelperText>
                  <TextField select size="small" label="Flexibility hyperparameter" value={options.flexibility}
                             onChange={(e) => set({ flexibility: Number(e.target.value) })}
                             sx={{ mt: 1, mb: 1, width: 200 }}
                             helperText={options.flexibility === DEFAULT_FLEXIBILITY
                               ? `As in the paper (${DEFAULT_FLEXIBILITY})`
                               : `Paper: ${DEFAULT_FLEXIBILITY}`}>
                    {FLEXIBILITY_CHOICES.map((v) => <MenuItem key={v} value={v}>{v}</MenuItem>)}
                  </TextField>
                  <FormHelperText sx={{ ml: 0, mb: 1, maxWidth: 560 }}>
                    How far the response may move from one horizon to the next: a larger value smooths less.
                  </FormHelperText>
                </MoreSettings>
              </Box>
            </Collapse>
            <Stack direction="row" sx={{ alignItems: 'center', flexWrap: 'wrap' }}>
              <FormControlLabel value="uninformative" control={<Radio />} label="Uninformative"
                                disabled={!!avail.matlabOnly.uninformative} />
              {avail.matlabOnly.uninformative && <MatlabPill note={avail.matlabOnly.uninformative} />}
            </Stack>
            <FormHelperText sx={{ mt: -1, ml: 4 }}>
              No shape prior, impact priors or impact sign restrictions, to see what they contribute.
            </FormHelperText>
          </RadioGroup>
        </FormControl>
      </SettingsBox>
      {thresholdPrior}
      <SettingsBox onReset={resetFor('otherPriors')}>
        <Stack spacing={1.5}>
          <Toggle label="Impact prior" checked={options.impact_prior} unavailable={avail.impactPrior}
                  onChange={(v) => set({ impact_prior: v })}
                  help="Prior that the shock series is on the same scale as the proxied variable on impact (also used for the LP-IV first stage). When off, its prior is as weak as for the other responses." />
          <Toggle label="Simulate from the prior only" checked={options.prior_only} unavailable={avail.priorOnly}
                  onChange={(v) => set({ prior_only: v })}
                  help={'Show what the priors alone imply for the impulse responses (99% bands), instead of the posterior.'
                    + (stateDependent ? ' They do not depend on the threshold.' : '')} />
        </Stack>
      </SettingsBox>
      <Typography variant="body2" color="text.secondary">
        Fixed here: Minnesota-type prior on residual variances, serial correlation control using previous-horizon
        disturbances, 25 burn-in and 475 retained Gibbs draws (seed 9999), 68% equal-tailed bands (99% for the priors alone).
        <DrawsInfo />
      </Typography>
    </Stack>
  );
}
