import { MenuItem, Stack, TextField } from '@mui/material';
import { ordinalToOneDecimal } from '../model/format';
import { THRESHOLD_PCT_RANGE } from '../model/options';
import { matlabPrctile, percentileOf } from '../model/regimes';
import type { Placement } from '../types';
import { SmoothHeight } from './Motion';
import { useNumberText } from './useNumberText';

/** The default, a value of the transition variable, or a percentile of it. */
export default function PlacementField({ label, defaultText, values, placement, value, onChange }: {
  label: string; defaultText: string; values: number[]; placement: Placement; value: number;
  onChange: (placement: Placement, value: number) => void;
}) {
  const [lo, hi] = THRESHOLD_PCT_RANGE;
  const field = useNumberText(value, (v) => placement !== 'percentile' || (v >= lo && v <= hi),
                              (v) => onChange(placement, v));
  const { parsed, valid } = field;
  const at = placement === 'value' && valid ? percentileOf(values, parsed) : null;
  const hint = placement === 'percentile'
    ? (valid ? `The ${ordinalToOneDecimal(parsed)} percentile` : `A percentile from ${lo} to ${hi}`)
    : placement === 'value'
      ? (valid ? `At the ${at!.toFixed(1)}th percentile of the sample` : 'A number')
      : '';

  const choose = (p: Placement) => {
    // A sensible starting number for the new kind: 50 for a percentile, the median for a value
    const start = p === 'percentile' ? 50 : p === 'value' ? Number(matlabPrctile(values, 50).toPrecision(3)) : value;
    field.show(start);
    onChange(p, start);
  };
  return (
    <SmoothHeight>
      {/* The padding keeps the floating labels inside the clipped area */}
      <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ pt: 1, alignItems: { sm: 'flex-start' } }}>
        <TextField select size="small" label={label} value={placement} sx={{ minWidth: 220 }}
                   onChange={(e) => choose(e.target.value as Placement)}>
          <MenuItem value="default">{defaultText}</MenuItem>
          <MenuItem value="value">A value</MenuItem>
          <MenuItem value="percentile">A percentile</MenuItem>
        </TextField>
        {placement !== 'default' && (
          <TextField size="small" type="number" label={placement === 'value' ? 'Value' : 'Percentile'}
                     value={field.text} error={!valid} sx={{ width: 260 }} helperText={hint}
                     slotProps={{ htmlInput: placement === 'percentile' ? { min: lo, max: hi, step: 1 } : { step: 'any' } }}
                     onChange={(e) => field.onChange(e.target.value)} onBlur={field.onBlur} />
        )}
      </Stack>
    </SmoothHeight>
  );
}
