import ExpandMoreIcon from '@mui/icons-material/ExpandMore';
import { Box, ButtonBase, Collapse, Typography } from '@mui/material';
import { type ReactNode, useId, useState } from 'react';
import type { SettingSummary } from '../model/settingsSummary';

/** A closed section for settings most users keep. The values in use stay visible,
 * with those that differ from the defaults in bold. */
export function MoreSettings({ title = 'More settings', summary, children }: {
  title?: string; summary: SettingSummary[]; children: ReactNode;
}) {
  const [open, setOpen] = useState(false);
  const contentId = useId();
  return (
    <Box>
      <ButtonBase onClick={() => setOpen(!open)} aria-expanded={open} aria-controls={contentId}
                  sx={{ display: 'flex', width: '100%', justifyContent: 'flex-start', alignItems: 'flex-start', gap: 1,
                        textAlign: 'left', borderRadius: 1, py: 0.5 }}>
        <ExpandMoreIcon sx={{ color: 'text.secondary', transition: 'transform 0.2s', transform: open ? 'none' : 'rotate(-90deg)' }} />
        <Box component="span">
          <Typography component="span" variant="subtitle2" sx={{ display: 'block', lineHeight: '24px' }}>{title}</Typography>
          <Typography component="span" variant="caption" color="text.secondary">
            {summary.map(({ text, changed }, i) => (
              <span key={text}>
                {i > 0 && ' · '}
                {changed ? <Box component="strong" sx={{ color: 'text.primary' }}>{text}</Box> : text}
              </span>
            ))}
          </Typography>
        </Box>
      </ButtonBase>
      <Collapse in={open} id={contentId}>
        <Box sx={{ pt: 2.5, pl: { xs: 0, sm: 4 } }}>{children}</Box>
      </Collapse>
    </Box>
  );
}
