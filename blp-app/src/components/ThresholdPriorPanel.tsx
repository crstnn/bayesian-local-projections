import {
  Alert, FormControl, FormControlLabel, FormHelperText, FormLabel, Radio, RadioGroup, Stack, Typography,
} from '@mui/material';
import { thresholdPriorProblems } from '../model/regimes';
import type { RegimeOptions } from '../types';
import { AnimatedList } from './Motion';
import PlacementField from './PlacementField';
import SettingsBox from './SettingsBox';

/** The prior on an estimated threshold (Priors step). */
export default function ThresholdPriorPanel({ value, transition, onChange, onReset }: {
  value: RegimeOptions;
  /** The transition variable over the sample (after its transform) */
  transition: { name: string; values: number[] };
  onChange: (patch: Partial<RegimeOptions>) => void;
  onReset?: () => void;
}) {
  const { name, values } = transition;
  return (
    <SettingsBox onReset={onReset}>
      <Stack spacing={3}>
        <Stack>
          <FormControl>
            <FormLabel>Prior on the threshold</FormLabel>
            <RadioGroup value={value.threshold_prior}
                        onChange={(e) => onChange({ threshold_prior: e.target.value as RegimeOptions['threshold_prior'] })}>
              <FormControlLabel value="informative" control={<Radio />} label="Informative (Beta)" />
              <FormHelperText sx={{ mt: -1, ml: 4 }}>
                A Beta prior on the threshold's percentile in {name}, centred where you choose below (the paper's
                baseline). The threshold draws start at the centre.
              </FormHelperText>
              <FormControlLabel value="flat" control={<Radio />} label="Flat" />
              <FormHelperText sx={{ mt: -1, ml: 4 }}>
                Every percentile between the 10th and the 90th equally likely. If the estimate piles up at an end,
                the results say so; the informative prior is then the better choice. The threshold draws start at
                the median.
              </FormHelperText>
            </RadioGroup>
          </FormControl>
          <AnimatedList gap={3} side="top">
            {value.threshold_prior === 'informative' && (
              <PlacementField key="centre" label="Centre of the prior" defaultText="The median" values={values}
                              placement={value.prior_centre} value={value.prior_centre_value}
                              onChange={(placement, v) => onChange({ prior_centre: placement, prior_centre_value: v })} />
            )}
            {thresholdPriorProblems(value, values, name).map((p, i) => (
              <Alert key={`problem ${i}`} severity="error">{p}</Alert>
            ))}
          </AnimatedList>
        </Stack>
        <Typography variant="body2" color="text.secondary">
          Fixed here, as in the paper: the tightness of the Beta prior (a₀ = b₀ = 100) and the 10% trimming at each
          end for the flat prior.
        </Typography>
      </Stack>
    </SettingsBox>
  );
}
