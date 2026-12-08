import AddIcon from '@mui/icons-material/Add';
import DeleteOutlineIcon from '@mui/icons-material/DeleteOutlineOutlined';
import {
  Alert, Autocomplete, Button, Checkbox, FormControlLabel, IconButton, Paper, Stack, TextField, Typography,
} from '@mui/material';
import { MAX_OUTLIERS } from '../model/options';
import { firstOutlierIndex, firstOutlierReason, outlierProblems, type Outlier } from '../model/outliers';
import type { ModelOptions } from '../types';

/** Dates to treat as outliers: each gets a dummy in the equations of the
 * response variables ticked for it. */
export default function OutlierDates({ outliers, onChange, periods, responses, options }: {
  outliers: Outlier[]; onChange: (next: Outlier[]) => void;
  /** The sample's dates */
  periods: string[];
  responses: { key: string; name: string }[];
  options: ModelOptions;
}) {
  const first = firstOutlierIndex(options);
  const allowed = periods.slice(first);
  const problems = outlierProblems(outliers, periods, responses.map((r) => r.key), options);
  const update = (i: number, patch: Partial<Outlier>) => onChange(outliers.map((o, j) => (j === i ? { ...o, ...patch } : o)));
  // A new date starts with the previous row's variables ticked (all of them for the first)
  const add = () => onChange([...outliers, { period: '', responses: outliers.at(-1)?.responses ?? responses.map((r) => r.key) }]);

  return (
    <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
      <Typography variant="subtitle1">Outlier dates</Typography>
      <Typography variant="body2" color="text.secondary" sx={{ mb: 2 }}>
        Each date adds a dummy variable to the equations of the response variables ticked for it, at every horizon.
        Suited to brief outliers such as the Covid quarters. Up to {MAX_OUTLIERS} dates
        {allowed.length ? `, from ${allowed[0]} (after ${firstOutlierReason(options)})` : ''}.
      </Typography>
      <Stack spacing={1.5}>
        {outliers.map((o, i) => (
          <Stack key={i} direction="row" useFlexGap sx={{ alignItems: 'center', flexWrap: 'wrap', columnGap: 2, rowGap: 0.5 }}>
            <Autocomplete size="small" sx={{ width: 160 }} options={allowed} value={o.period || null} autoHighlight
                          getOptionDisabled={(p) => outliers.some((other, j) => j !== i && other.period === p)}
                          onChange={(_, v) => update(i, { period: v ?? '' })}
                          renderInput={(params) => <TextField {...params} label="Date" />} />
            {responses.map((r) => (
              <FormControlLabel key={r.key} label={r.name} sx={{ mr: 0 }}
                                control={<Checkbox size="small" checked={o.responses.includes(r.key)}
                                                   onChange={(e) => update(i, {
                                                     responses: e.target.checked
                                                       ? [...o.responses, r.key] : o.responses.filter((k) => k !== r.key),
                                                   })} />} />
            ))}
            <IconButton size="small" aria-label={`Remove outlier date ${o.period}`}
                        onClick={() => onChange(outliers.filter((_, j) => j !== i))}>
              <DeleteOutlineIcon fontSize="small" />
            </IconButton>
          </Stack>
        ))}
      </Stack>
      {problems.length > 0 && (
        <Alert severity="warning" sx={{ mt: 2 }}>{problems.map((p) => <div key={p}>{p}</div>)}</Alert>
      )}
      <Button startIcon={<AddIcon />} onClick={add} sx={{ mt: outliers.length ? 1.5 : 0 }}
              disabled={outliers.length >= MAX_OUTLIERS || allowed.length === 0}>
        Add an outlier date
      </Button>
    </Paper>
  );
}
