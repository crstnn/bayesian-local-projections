import { Skeleton } from '@mui/material';
import { lazy, Suspense } from 'react';
import type { PlotParams } from 'react-plotly.js/factory';

// Plotly is large; load it only when the first chart is shown.
const PlotImpl = lazy(() => import('./PlotImpl'));

export default function Plot(props: PlotParams) {
  return (
    <Suspense fallback={<Skeleton variant="rounded" height={(props.layout as { height?: number })?.height ?? 300} />}>
      <PlotImpl {...props} />
    </Suspense>
  );
}
