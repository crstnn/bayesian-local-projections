import { Box } from '@mui/material';

/** The site mark (same drawing as public/favicon.svg), in the theme's primary colour. */
export default function Logo({ size = 48 }: { size?: number }) {
  return (
    <Box component="svg" viewBox="0 0 64 64" aria-hidden="true" focusable="false"
         sx={{ width: size, height: size, flexShrink: 0, display: 'block', color: 'primary.main' }}>
      <rect width="64" height="64" rx="14" fill="currentColor" />
      <g transform="translate(0 4)">
        <path d="M12 42H52" stroke="#fff" strokeOpacity=".45" strokeWidth="3" strokeLinecap="round" />
        <path d="M12 42C17 38 19 10 27 10C36 10 41 29 52 30V46C41 44 35 24 27 24C20 24 18 42 12 42Z"
              fill="#fff" fillOpacity=".3" />
        <path d="M12 42C18 42 20 17 27 17C35 17 40 36 52 38" fill="none" stroke="#fff" strokeWidth="5"
              strokeLinecap="round" strokeLinejoin="round" />
      </g>
    </Box>
  );
}
