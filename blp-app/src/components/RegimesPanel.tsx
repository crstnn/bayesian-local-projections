import {
  Alert, FormControl, FormControlLabel, FormHelperText, FormLabel, MenuItem, Radio, RadioGroup,
  Stack, TextField, Typography,
} from '@mui/material';
import { DEFAULT_GAMMA, GAMMA_CHOICES } from '../model/options';
import { thresholdLevelProblems } from '../model/regimes';
import { transitionSummary } from '../model/settingsSummary';
import type { Frequency, RegimeOptions } from '../types';
import { MoreSettings } from './MoreSettings';
import { AnimatedList } from './Motion';
import PlacementField from './PlacementField';
import SettingsBox from './SettingsBox';

/** Settings of the state-dependent model (shown on the Specification step when
 * a transition variable is chosen). The ones James Morley chose for the web
 * tool; the rest keep the MATLAB code's defaults. The prior on the threshold is on the Priors step. */
export default function RegimesPanel({ value, transition, frequency, onChange, onReset }: {
  value: RegimeOptions;
  /** The transition variable over the sample (after its transform) */
  transition: { name: string; values: number[] };
  frequency: Frequency;
  onChange: (patch: Partial<RegimeOptions>) => void;
  onReset?: () => void;
}) {
  const r = value;
  const name = transition.name;
  const problems = thresholdLevelProblems(r, transition.values, name);

  return (
    <SettingsBox onReset={onReset}>
      <Typography variant="subtitle1">State-dependent model</Typography>
      <Typography variant="body2" color="text.secondary" sx={{ mb: 2.5, maxWidth: 760 }}>
        Each regression has two sets of coefficients, for low and high {name}, weighted by a logistic function of
        {' '}{name} around a threshold. Values are in the units of {name} as the model receives it (after any
        transform on the Data step).
      </Typography>

      <Stack spacing={3}>
        <Stack>
          <FormControl>
            <FormLabel>Threshold</FormLabel>
            <RadioGroup value={r.estimate_threshold ? 'estimate' : 'fix'}
                        onChange={(e) => onChange({ estimate_threshold: e.target.value === 'estimate' })}>
              <FormControlLabel value="estimate" control={<Radio />} label="Estimate it" />
              <FormHelperText sx={{ mt: -1, ml: 4 }}>
                Drawn with the other parameters (partially collapsed Gibbs step on a grid of candidates), as in the paper.
                Its prior is on the Priors step.
              </FormHelperText>
              <FormControlLabel value="fix" control={<Radio />} label="Impose it" />
              <FormHelperText sx={{ mt: -1, ml: 4 }}>
                Set a value, for example 0 for a gap, or a percentile such as the 20th for business-cycle regimes.
              </FormHelperText>
            </RadioGroup>
          </FormControl>
          <AnimatedList gap={3} side="top">
            {!r.estimate_threshold && (
              <PlacementField key="threshold" label="Imposed threshold" defaultText="The median" values={transition.values}
                              placement={r.threshold} value={r.threshold_value}
                              onChange={(placement, v) => onChange({ threshold: placement, threshold_value: v })} />
            )}
            {problems.map((p, i) => <Alert key={`problem ${i}`} severity="error">{p}</Alert>)}
            {frequency === 'm' && r.estimate_threshold && (
              <Alert key="monthly" severity="info">
                Estimating the threshold with monthly data is demanding: long samples, many lags or a long horizon
                can exceed the web tool's time and memory limits. An imposed threshold, fewer lags or a shorter horizon
                make it lighter; the MATLAB code has no such limits.
              </Alert>
            )}
          </AnimatedList>
        </Stack>

        <MoreSettings summary={transitionSummary(r.gamma)}>
          <Stack spacing={3}>
            <TextField select size="small" label="Transition smoothness (γ)" value={r.gamma} sx={{ maxWidth: 560 }}
                       onChange={(e) => onChange({ gamma: Number(e.target.value) })}
                       helperText="How sharply the weight moves from one regime to the other as the transition variable
                                   crosses the threshold: higher is sharper. The paper uses 3 (2.5 and 3.5 as robustness checks).">
              {GAMMA_CHOICES.map((g) => <MenuItem key={g} value={g}>{g.toFixed(1)}{g === DEFAULT_GAMMA ? ' (paper)' : ''}</MenuItem>)}
            </TextField>
            <Typography variant="body2" color="text.secondary">
              Fixed here, as in the paper: a prior on the difference between the regimes' coefficients (standard
              deviation 4), and the threshold sampler's grid of 150 candidates.
            </Typography>
          </Stack>
        </MoreSettings>
      </Stack>
    </SettingsBox>
  );
}
