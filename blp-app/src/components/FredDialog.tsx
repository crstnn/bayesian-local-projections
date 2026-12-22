import {
  Alert, Box, Button, CircularProgress, Dialog, DialogActions, DialogContent, DialogTitle, Stack, TextField, Typography,
} from '@mui/material';
import { useEffect, useState, type KeyboardEvent } from 'react';
import { warmUp } from '../api';
import type { Frequency, Role } from '../types';
import { FadeIn, SmoothHeight } from './Motion';
import { RolePicker } from './RolePicker';
import { useFredSeries } from './useFred';

const NATIVE: Record<string, string> = { d: 'Daily', w: 'Weekly', bw: 'Biweekly', m: 'Monthly', q: 'Quarterly' };

export interface FredChoice { fredId: string; name: string; role: Role }

/** Add a FRED series. It is fetched as you type (shortly after you stop) and
 * previewed before it is added. `validateName` returns a message when the
 * name is already taken. */
export default function FredDialog({ open, ...rest }: {
  open: boolean; frequency: Frequency;
  onClose: () => void; onSave: (choice: FredChoice) => void; validateName: (name: string) => string | null;
}) {
  // Mounted only while open, so every opening starts with empty fields.
  return open ? <FredForm {...rest} /> : null;
}

function FredForm({ frequency, onClose, onSave, validateName }: {
  frequency: Frequency;
  onClose: () => void; onSave: (choice: FredChoice) => void; validateName: (name: string) => string | null;
}) {
  // Start the server now, while the ID is being typed.
  useEffect(() => { warmUp(); }, []);
  const [fredId, setFredId] = useState('');
  const [name, setName] = useState('');
  const [role, setRole] = useState<Role>('response');
  // The name follows the ID until the user types their own.
  const [nameTouched, setNameTouched] = useState(false);
  const id = fredId.trim().toUpperCase();
  const lookup = useFredSeries([id], frequency, 400);
  const entry = lookup(id);
  const data = entry?.status === 'ok' ? entry.data : null;
  const shownName = nameTouched ? name : id;
  const nameError = shownName.trim() ? validateName(shownName.trim()) : null;
  const ready = !!data && !nameError && !!shownName.trim();
  const save = () => { if (ready) onSave({ fredId: id, name: shownName.trim(), role }); };
  // Enter in either field saves. Saving closes the dialog and puts the focus back
  // on the Add series button; without preventDefault the same key press would
  // then click that button and open its menu again.
  const saveOnEnter = (e: KeyboardEvent) => {
    if (e.key !== 'Enter') return;
    e.preventDefault();
    save();
  };

  return (
    <Dialog open onClose={onClose} fullWidth maxWidth="sm" aria-labelledby="fred-dialog-title">
      <DialogTitle id="fred-dialog-title">Add a FRED series</DialogTitle>
      <DialogContent>
        <Stack spacing={2.5} sx={{ pt: 1 }}>
          <TextField autoFocus label="FRED ID" value={fredId} placeholder="e.g. GDPC1, CPIAUCSL, FEDFUNDS"
                     onChange={(e) => setFredId(e.target.value.toUpperCase())}
                     onKeyDown={saveOnEnter}
                     helperText="The code in the FRED address: fred.stlouisfed.org/series/GDPC1"
                     slotProps={{ input: { endAdornment: entry?.status === 'loading' ? <CircularProgress size={16} /> : null } }} />
          <SmoothHeight>
            <Box aria-live="polite">
              <FadeIn id={entry?.status ?? 'none'}>
              {entry?.status === 'error' ? (
                <Alert severity="error" sx={{ alignItems: 'center' }}
                       action={entry.retryable ? <Button color="inherit" size="small" onClick={lookup.retry}>Try again</Button> : undefined}>
                  {entry.error}
                </Alert>
              ) : data ? (
                <Box sx={{ border: 1, borderColor: 'divider', borderRadius: 1, p: 1.5 }}>
                  <Typography variant="body2" sx={{ fontWeight: 600 }}>{data.info.title}</Typography>
                  <Typography variant="body2" color="text.secondary">
                    {data.info.units} · {data.info.seasonal_adjustment} · {data.start} onwards
                    {data.info.native_frequency && data.info.native_frequency !== frequency
                      ? ` · ${NATIVE[data.info.native_frequency] ?? data.info.native_frequency} data, averaged to `
                        + (frequency === 'q' ? 'quarters' : 'months')
                      : ''}
                  </Typography>
                </Box>
              ) : null}
              </FadeIn>
            </Box>
          </SmoothHeight>
          <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ alignItems: { sm: 'center' } }}>
            <TextField label="Name" value={shownName} error={!!nameError} helperText={nameError ?? 'Shown in the table and the charts'}
                       onChange={(e) => { setName(e.target.value); setNameTouched(true); }} onKeyDown={saveOnEnter}
                       slotProps={{ htmlInput: { maxLength: 60 } }} sx={{ flex: 1 }} />
            <Box sx={{ minWidth: 160, pb: { sm: 2.5 } }}>
              <RolePicker value={role} label="Role of the FRED series" onChange={(r) => setRole(r as Role)} />
            </Box>
          </Stack>
        </Stack>
      </DialogContent>
      <DialogActions>
        <Button onClick={onClose}>Cancel</Button>
        <Button variant="contained" disabled={!ready} onClick={save}>Add series</Button>
      </DialogActions>
    </Dialog>
  );
}
