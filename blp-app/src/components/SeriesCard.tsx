import PublicIcon from '@mui/icons-material/Public';
import TableChartOutlinedIcon from '@mui/icons-material/TableChartOutlined';
import { Box, Checkbox, FormControlLabel, MenuItem, Radio, TextField, Tooltip, Typography } from '@mui/material';
import { sourceLabel } from '../model/sources';
import type { Frequency, ImpactSign, SeriesSpec, Transform } from '../types';
import { ROLE_COLOR, ROLE_TEXT, RoleDot } from './RolePicker';

const IMPACT_SIGN_HELP = 'Impact sign restriction on the response to a positive shock (reversed automatically for '
  + 'the negative shock under sign asymmetry). Not used with the uninformative prior.';
const PROXIED_HELP = 'The variable the shock series proxies for (e.g. the policy rate for a monetary policy shock). '
  + 'Needed for unit normalization, LP-IV and the impact prior. Click again to deselect.';
/** The server keeps this many characters of a series' units */
const MAX_UNITS_LENGTH = 40;

/** One series in the model: what it is (name, role and source, all set in the
 * data table) on the first line, how it enters the model (transform, units,
 * impact sign, proxied) on the second. */
export default function SeriesCard({ spec, frequency, proxied, onProxied, onChange }: {
  spec: SeriesSpec; frequency: Frequency; proxied: boolean;
  onProxied: () => void; onChange: (patch: Partial<SeriesSpec>) => void;
}) {
  const isResponse = spec.role === 'response';
  const { transform } = spec;
  const setTransform = (patch: Partial<Transform>) => onChange({ transform: { ...transform, ...patch } });
  const proxiedLabel = `${spec.name} is the proxied variable`;
  return (
    <Box sx={{
      border: 1, borderColor: 'divider', borderLeft: 4, borderLeftColor: ROLE_COLOR[spec.role], borderRadius: 2,
      p: 2, transition: 'border-color 200ms',
    }}>
      <Tooltip title="Rename it, change its role or delete it in the data table above" placement="top-start">
        <Box sx={{ display: 'flex', alignItems: 'center', gap: 2, flexWrap: 'wrap', minWidth: 0 }}>
          <Typography variant="subtitle1" component="div" sx={{ fontWeight: 600, overflow: 'hidden',
                                                                textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>
            {spec.name || spec.fredId || spec.column}
          </Typography>
          <Typography variant="body2" component="div" sx={{ display: 'flex', alignItems: 'center', gap: 0.75 }}>
            <RoleDot role={spec.role} />{ROLE_TEXT[spec.role]}
          </Typography>
          <Typography variant="body2" color="text.secondary" component="div"
                      sx={{ display: 'flex', alignItems: 'center', gap: 0.75, minWidth: 0 }}>
            {spec.source === 'fred' ? <PublicIcon fontSize="small" /> : <TableChartOutlinedIcon fontSize="small" />}
            <Box component="span" sx={{ overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>
              {sourceLabel(spec)}
            </Box>
          </Typography>
        </Box>
      </Tooltip>

      <Box sx={{ display: 'flex', flexWrap: 'wrap', columnGap: 2, rowGap: 2, mt: 2, alignItems: 'center' }}>
        <FormControlLabel label="Log" sx={{ mr: 0 }} control={
          <Checkbox size="small" checked={transform.take_log}
                    onChange={(event) => setTransform({ take_log: event.target.checked })} />} />
        <TextField size="small" select label="Differencing" value={transform.d_code} sx={{ width: 190 }}
                   onChange={(event) => setTransform({ d_code: event.target.value as Transform['d_code'] })}>
          <MenuItem value="nd">None</MenuItem>
          <MenuItem value="d1">1-period difference</MenuItem>
          {frequency === 'q' && <MenuItem value="d4">4-period difference</MenuItem>}
          {frequency === 'm' && <MenuItem value="d12">12-period difference</MenuItem>}
        </TextField>
        <TextField size="small" select label="Scaling" value={transform.p_code} sx={{ width: 190 }}
                   onChange={(event) => setTransform({ p_code: event.target.value as Transform['p_code'] })}>
          <MenuItem value="np">None</MenuItem>
          <MenuItem value="p1">× 100</MenuItem>
          {frequency === 'q' && <MenuItem value="p4">× 400 (annualized)</MenuItem>}
          {frequency === 'm' && <MenuItem value="p12">× 1200 (annualized)</MenuItem>}
        </TextField>
        <TextField size="small" label="Units" value={spec.units} placeholder="e.g. ppts" sx={{ width: 120 }}
                   onChange={(event) => onChange({ units: event.target.value })} slotProps={{ htmlInput: { maxLength: MAX_UNITS_LENGTH } }} />
        {isResponse && (
          <Box sx={{ display: 'flex', gap: 2, alignItems: 'center' }}>
            <Tooltip placement="top" title={IMPACT_SIGN_HELP}>
              <TextField size="small" select label="Impact sign" value={spec.impactSign} sx={{ width: 150 }}
                         onChange={(event) => onChange({ impactSign: Number(event.target.value) as ImpactSign })}>
                <MenuItem value={0}>None</MenuItem>
                <MenuItem value={1}>Positive</MenuItem>
                <MenuItem value={-1}>Negative</MenuItem>
              </TextField>
            </Tooltip>
            <Tooltip placement="top" title={PROXIED_HELP}>
              <FormControlLabel label="Proxied" sx={{ mr: 0 }}
                                control={<Radio checked={proxied} onClick={onProxied}
                                                slotProps={{ input: { 'aria-label': proxiedLabel } }} />} />
            </Tooltip>
          </Box>
        )}
      </Box>
    </Box>
  );
}
