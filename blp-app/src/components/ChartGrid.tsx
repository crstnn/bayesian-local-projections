import { Box } from '@mui/material';
import type { ReactNode } from 'react';
import { LoadBoundary } from './LoadBoundary';

/** A group of charts. If Plotly can't be loaded the group shows one message;
 * the rest of the results, and the CSV files, stay usable. */
export default function ChartGrid({ children }: { children: ReactNode }) {
  return (
    <LoadBoundary what="These charts">
      <Box sx={{ display: 'grid', gap: 2, gridTemplateColumns: { xs: '1fr', md: '1fr 1fr', xl: '1fr 1fr 1fr' } }}>
        {children}
      </Box>
    </LoadBoundary>
  );
}
