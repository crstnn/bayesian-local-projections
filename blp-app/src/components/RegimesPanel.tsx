import {
  Alert, Box, Collapse, FormControl, FormControlLabel, FormHelperText, FormLabel, Link, MenuItem, Paper, Radio, RadioGroup,
  Stack, TextField, Typography,
} from '@mui/material';
import { useState } from 'react';
import { GAMMA_CHOICES, THRESHOLD_PCT_RANGE } from '../model/options';
import { percentileOf, thresholdProblems } from '../model/regimes';
import type { Frequency, Placement, RegimeOptions } from '../types';

/** Settings of the state-dependent model (shown on the Specification step when
 * a transition variable is chosen). The ones James Morley chose for the web
 * tool; the rest keep the MATLAB code's defaults, listed at the bottom. */
export default function RegimesPanel({ value, transition, frequency, onChange }: {
  value: RegimeOptions;
  /** The transition variable over the sample (after its transform) */
  transition: { name: string; values: number[] };
  frequency: Frequency;
  onChange: (patch: Partial<RegimeOptions>) => void;
}) {
  const r = value;
  const name = transition.name;
  const problems = thresholdProblems(r, transition.values, name);
  const informative = r.threshold_prior === 'informative';
  const [advanced, setAdvanced] = useState(false);
  const startInUse = r.threshold !== 'default';

  return (
    <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
      <Typography variant="subtitle1">State-dependent model</Typography>
      <Typography variant="body2" color="text.secondary" sx={{ mb: 2.5, maxWidth: 760 }}>
        Each regression has two sets of coefficients, for low and high {name}, weighted by a logistic function of
        {' '}{name} around a threshold. Values are in the units of {name} as the model receives it (after any
        transform on the Data step).
      </Typography>

      <Stack spacing={3}>
        <FormControl>
          <FormLabel>Threshold</FormLabel>
          <RadioGroup value={r.estimate_threshold ? 'estimate' : 'fix'}
                      onChange={(e) => onChange({ estimate_threshold: e.target.value === 'estimate' })}>
            <FormControlLabel value="estimate" control={<Radio />} label="Estimate it" />
            <FormHelperText sx={{ mt: -1, ml: 4 }}>
              Drawn with the other parameters (partially collapsed Gibbs step on a grid of candidates), as in the paper.
            </FormHelperText>
            <FormControlLabel value="fix" control={<Radio />} label="Fix it" />
            <FormHelperText sx={{ mt: -1, ml: 4 }}>
              Impose a value, for example 0 for a gap, or a percentile such as the 20th for business-cycle regimes.
            </FormHelperText>
          </RadioGroup>
        </FormControl>

        <Collapse in={!r.estimate_threshold} unmountOnExit>
          <PlacementField label="Fixed threshold" defaultText="The median" values={transition.values}
                          placement={r.threshold} value={r.threshold_value}
                          onChange={(placement, v) => onChange({ threshold: placement, threshold_value: v })} />
        </Collapse>

        <Collapse in={r.estimate_threshold} unmountOnExit>
          <Stack spacing={3}>
            <FormControl>
              <FormLabel>Prior on the threshold</FormLabel>
              <RadioGroup value={r.threshold_prior}
                          onChange={(e) => onChange({ threshold_prior: e.target.value as RegimeOptions['threshold_prior'] })}>
                <FormControlLabel value="informative" control={<Radio />} label="Informative (Beta)" />
                <FormHelperText sx={{ mt: -1, ml: 4 }}>
                  A Beta prior on the threshold's percentile in {name}, centred where you choose below (the paper's
                  baseline).
                </FormHelperText>
                <FormControlLabel value="flat" control={<Radio />} label="Flat" />
                <FormHelperText sx={{ mt: -1, ml: 4 }}>
                  Every percentile between the 10th and the 90th equally likely. If the estimate piles up at an end,
                  the results say so; the informative prior is then the better choice.
                </FormHelperText>
              </RadioGroup>
            </FormControl>
            <Collapse in={informative} unmountOnExit>
              <PlacementField label="Centre of the prior" defaultText="The median" values={transition.values}
                              placement={r.prior_centre} value={r.prior_centre_value}
                              onChange={(placement, v) => onChange({ prior_centre: placement, prior_centre_value: v })} />
            </Collapse>
            <Box>
              {/* A collapsed section may hide the control but never a setting in use */}
              {startInUse ? (
                <Typography variant="body2" color="text.secondary" sx={{ mb: 1.5 }}>
                  Advanced: starting value {describePlacement(r.threshold, r.threshold_value)}
                </Typography>
              ) : (
                <Link component="button" type="button" variant="body2" onClick={() => setAdvanced((a) => !a)}
                      aria-expanded={advanced} sx={{ mb: advanced ? 1.5 : 0 }}>
                  {advanced ? 'Hide the starting value' : 'Advanced: starting value'}
                </Link>
              )}
              <Collapse in={advanced || startInUse} unmountOnExit>
                <PlacementField label="Starting value" values={transition.values}
                                defaultText={informative ? "The prior's centre" : 'The median'}
                                placement={r.threshold} value={r.threshold_value}
                                help="Where the threshold draws start, and the threshold of the classical LP comparison."
                                onChange={(placement, v) => {
                                  setAdvanced(true);  // stays open if set back to the default
                                  onChange({ threshold: placement, threshold_value: v });
                                }} />
              </Collapse>
            </Box>
          </Stack>
        </Collapse>

        <TextField select size="small" label="Transition smoothness (γ)" value={r.gamma} sx={{ maxWidth: 560 }}
                   onChange={(e) => onChange({ gamma: Number(e.target.value) })}
                   helperText="How sharply the weight moves from one regime to the other as the transition variable
                               crosses the threshold: higher is sharper. The paper uses 3 (2.5 and 3.5 as robustness checks).">
          {GAMMA_CHOICES.map((g) => <MenuItem key={g} value={g}>{g.toFixed(1)}{g === 3 ? ' (paper)' : ''}</MenuItem>)}
        </TextField>

        {problems.map((p) => <Alert key={p} severity="error">{p}</Alert>)}
        {frequency === 'm' && r.estimate_threshold && (
          <Alert severity="info">
            Estimating the threshold with monthly data is demanding: with 12 lags and a 60-month horizon, only
            small models (about two responses and 25 years of data) fit the web tool's time and memory limits. A
            fixed threshold, fewer lags or a shorter horizon make it lighter; the MATLAB code has no limits.
          </Alert>
        )}

        <Typography variant="body2" color="text.secondary">
          Fixed here, as in the paper: the tightness of the Beta prior (a₀ = b₀ = 100), the 10% trimming at each end
          for the flat prior, a prior on the difference between the regimes' coefficients (standard deviation 4),
          and the threshold sampler's grid of 150 candidates.
        </Typography>
      </Stack>
    </Paper>
  );
}

/** The default, a value of the transition variable, or a percentile of it. */
function PlacementField({ label, defaultText, values, placement, value, help, onChange }: {
  label: string; defaultText: string; values: number[]; placement: Placement; value: number; help?: string;
  onChange: (placement: Placement, value: number) => void;
}) {
  const [lo, hi] = THRESHOLD_PCT_RANGE;
  const [text, setText] = useState(String(value));
  const [shown, setShown] = useState(value);
  if (value !== shown) {  // changed elsewhere
    setShown(value);
    setText(String(value));
  }
  const parsed = text.trim() === '' ? NaN : Number(text);
  const valid = Number.isFinite(parsed) && (placement !== 'percentile' || (parsed >= lo && parsed <= hi));
  const at = placement === 'value' && valid ? percentileOf(values, parsed) : null;
  const hint = placement === 'percentile'
    ? (valid ? `The ${ordinalPct(parsed)} percentile` : `A percentile from ${lo} to ${hi}`)
    : placement === 'value'
      ? (valid ? `At the ${at!.toFixed(1)}th percentile of the sample` : 'A number')
      : help ?? '';

  const choose = (p: Placement) => {
    // A sensible starting number for the new kind: 50 for a percentile, the median for a value
    const start = p === 'percentile' ? 50 : p === 'value' ? round(median(values)) : value;
    setText(String(start));
    setShown(start);
    onChange(p, start);
  };
  return (
    <Box>
      <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ alignItems: { sm: 'flex-start' } }}>
        <TextField select size="small" label={label} value={placement} sx={{ minWidth: 220 }}
                   onChange={(e) => choose(e.target.value as Placement)}>
          <MenuItem value="default">{defaultText}</MenuItem>
          <MenuItem value="value">A value</MenuItem>
          <MenuItem value="percentile">A percentile</MenuItem>
        </TextField>
        {placement !== 'default' && (
          <TextField size="small" type="number" label={placement === 'value' ? 'Value' : 'Percentile'} value={text}
                     error={!valid} sx={{ width: 260 }} helperText={hint}
                     slotProps={{ htmlInput: placement === 'percentile' ? { min: lo, max: hi, step: 1 } : { step: 'any' } }}
                     onChange={(e) => {
                       setText(e.target.value);
                       const v = Number(e.target.value);
                       if (e.target.value.trim() !== '' && Number.isFinite(v)
                           && (placement !== 'percentile' || (v >= lo && v <= hi))) {
                         setShown(v);
                         onChange(placement, v);
                       }
                     }}
                     onBlur={() => { if (!valid) setText(String(value)); }} />
        )}
      </Stack>
      {placement === 'default' && help && <FormHelperText sx={{ ml: 1.5 }}>{help}</FormHelperText>}
    </Box>
  );
}

function median(values: number[]): number {
  if (!values.length) return 0;
  const s = [...values].sort((a, b) => a - b);
  const m = Math.floor(s.length / 2);
  return s.length % 2 ? s[m] : (s[m - 1] + s[m]) / 2;
}

function round(x: number): number {
  return Number(x.toPrecision(3));
}

function ordinalPct(p: number): string {
  const n = Math.round(p * 10) / 10;
  if (!Number.isInteger(n)) return `${n}th`;
  const mod100 = n % 100;
  const suffix = mod100 >= 11 && mod100 <= 13 ? 'th' : ({ 1: 'st', 2: 'nd', 3: 'rd' } as Record<number, string>)[n % 10] ?? 'th';
  return `${n}${suffix}`;
}

/** 'at 0' or 'at the 20th percentile', for the advanced setting's label */
function describePlacement(placement: Placement, value: number): string {
  return placement === 'percentile' ? `at the ${ordinalPct(value)} percentile` : `at ${value}`;
}
