import { FormControl, InputLabel, MenuItem, Select } from '@mui/material';
import { useId } from 'react';

/** A drop-down of period labels (the sample's Start or End). */
export default function PeriodSelect({ label, value, periods, onChange }: {
  label: string; value: string; periods: string[]; onChange: (period: string) => void;
}) {
  // The label's id ties it to the list, so screen readers announce "Start" with the value
  const labelId = useId();
  return (
    <FormControl size="small" sx={{ minWidth: 130 }}>
      <InputLabel id={labelId}>{label}</InputLabel>
      <Select label={label} labelId={labelId} value={value} onChange={(event) => onChange(event.target.value)}
              MenuProps={{ slotProps: { paper: { sx: { maxHeight: 320 } } } }}>
        {periods.map((period) => <MenuItem key={period} value={period}>{period}</MenuItem>)}
      </Select>
    </FormControl>
  );
}
