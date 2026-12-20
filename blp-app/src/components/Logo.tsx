import { Box } from '@mui/material';

const BAND_TINT = 'color-mix(in srgb, currentColor 60%, #fff)';
const ZERO_LINE_TINT = 'color-mix(in srgb, currentColor 30%, #fff)';

/** The site mark (same drawing as public/favicon.svg and scripts/make_icons.py), in the theme's primary colour. */
export default function Logo({ size = 48 }: { size?: number }) {
  return (
    <Box component="svg" viewBox="0 0 64 64" aria-hidden="true" focusable="false"
         sx={{ width: size, height: size, flexShrink: 0, display: 'block', color: 'primary.main' }}>
      <rect width="64" height="64" rx="14" fill="currentColor" />
      {/* Solid tints of the tile colour: see-through shapes would blend unevenly where they overlap */}
      <path d="M13 45C19 43 20 14 29 14C39 14 43 31 51 33V45C43 44 37 26 29 26C23 26 21 45 13 45Z"
            fill={BAND_TINT} stroke={BAND_TINT} strokeWidth="2" strokeLinejoin="round" />
      <path d="M13 45H51" stroke={ZERO_LINE_TINT} strokeWidth="2.5" strokeLinecap="round" />
      <path d="M13 45C20 45 21 20 29 20C38 20 42 37 51 39" fill="none" stroke="#fff" strokeWidth="4.5"
            strokeLinecap="round" strokeLinejoin="round" />
    </Box>
  );
}
