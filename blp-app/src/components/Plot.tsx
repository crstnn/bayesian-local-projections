import { Skeleton } from '@mui/material';
import { Suspense } from 'react';
import type { PlotParams } from 'react-plotly.js/factory';
import { lazyWithRetry } from './LoadBoundary';

// Plotly is large; load it only when the first chart is shown. Each group of
// charts sits in a LoadBoundary, which shows one message if Plotly can't be loaded.
const PlotImpl = lazyWithRetry(() => import('./PlotImpl'));

export default function Plot(props: PlotParams) {
  return (
    <Suspense fallback={<Skeleton variant="rounded" height={(props.layout as { height?: number })?.height ?? 300} />}>
      <PlotImpl {...props} />
    </Suspense>
  );
}
