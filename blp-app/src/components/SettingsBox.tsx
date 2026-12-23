import { Box, Button, Fade, Paper } from '@mui/material';
import { type ReactNode } from 'react';

/** A box of settings, with a reset in its corner while any of them differs from its default. */
export default function SettingsBox({ onReset, children }: { onReset?: () => void; children: ReactNode }) {
  return (
    <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 }, position: 'relative' }}>
      {children}
      <Fade in={!!onReset} unmountOnExit>
        <Button size="small" aria-label="Reset to defaults" onClick={onReset}
                sx={{ position: 'absolute', top: { xs: 12, sm: 20 }, right: { xs: 8, sm: 16 }, minWidth: 0 }}>
          Reset<Box component="span" sx={{ display: { xs: 'none', sm: 'inline' }, whiteSpace: 'pre' }}> to defaults</Box>
        </Button>
      </Fade>
    </Paper>
  );
}
