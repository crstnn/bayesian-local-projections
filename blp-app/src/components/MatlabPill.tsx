import { Box, Tooltip } from '@mui/material';

/** Marks an option that the web tool leaves to the MATLAB code; `note` says how to use it there. */
export default function MatlabPill({ note }: { note: string }) {
  return (
    <Tooltip title={note} describeChild enterTouchDelay={0} leaveTouchDelay={8000}>
      <Box component="span" tabIndex={0}
           sx={{ display: 'inline-flex', alignItems: 'center', height: 22, px: 1, borderRadius: 11, border: 1,
                 borderColor: 'primary.main', color: 'primary.main', fontSize: 12, fontWeight: 500,
                 whiteSpace: 'nowrap', cursor: 'help' }}>
        In the MATLAB code
      </Box>
    </Tooltip>
  );
}
