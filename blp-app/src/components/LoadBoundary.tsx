import { Alert, Button } from '@mui/material';
import { Component, lazy, type ComponentType, type ReactNode } from 'react';

/** One more attempt after a moment, so a brief loss of connection doesn't count as a failure. */
export function retryOnce<T>(load: () => Promise<T>, waitMs = 1500): Promise<T> {
  return load().catch(() => new Promise((resolve) => { setTimeout(resolve, waitMs); }).then(load));
}

const loaders: (() => Promise<unknown>)[] = [];

/** Like React's `lazy`, for the parts of the app that load on demand (the data grid, Plotly). */
export function lazyWithRetry<P>(load: () => Promise<{ default: ComponentType<P> }>) {
  loaders.push(load);
  return lazy(() => retryOnce(load));
}

/** Fetch every part that loads on demand now, in the background, so it is
 * already here when first used. The page still appears before they arrive, and
 * a page left open no longer depends on files that a later update of the site
 * removes. A failure is ignored here: the part is fetched again, and any
 * failure reported, where it is used. */
export function preloadLazyParts(): void {
  for (const load of loaders) load().catch(() => {});
}

/** Shows a message in place of a part of the page that failed, instead of the
 * whole page going blank. A part that loads on demand fails when the
 * connection drops, or when the site was updated while the page was open: the
 * files of the earlier version are then gone, and only a reload brings the new ones. */
export class LoadBoundary extends Component<{ what: string; children: ReactNode }, { failed: boolean }> {
  state = { failed: false };

  static getDerivedStateFromError() {
    return { failed: true };
  }

  render() {
    if (!this.state.failed) return this.props.children;
    return (
      <Alert severity="error"
             action={<Button color="inherit" size="small" onClick={() => window.location.reload()}>Reload</Button>}>
        {this.props.what} couldn't be loaded: the connection dropped, or the site was updated while this page was
        open. Reload the page to carry on; data entered here will need entering again.
      </Alert>
    );
  }
}
