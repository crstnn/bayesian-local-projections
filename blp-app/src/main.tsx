import { CssBaseline, ThemeProvider } from '@mui/material';
import { StrictMode } from 'react';
import { createRoot } from 'react-dom/client';
import '@fontsource-variable/inter';
import { warmUp } from './api';
import App from './App';
import { LoadBoundary, preloadLazyParts } from './components/LoadBoundary';
import { theme } from './theme';

// Start the server as the page opens: it is ready before the first lookup or run.
warmUp();

createRoot(document.getElementById('root')!).render(
  <StrictMode>
    <ThemeProvider theme={theme} defaultMode="system">
      <CssBaseline />
      {/* The last resort: any failure not caught closer to where it happened */}
      <LoadBoundary what="The page">
        <App />
      </LoadBoundary>
    </ThemeProvider>
  </StrictMode>,
);

// Once the page is showing and the browser has a quiet moment, fetch the rest of the app.
if ('requestIdleCallback' in window) window.requestIdleCallback(preloadLazyParts, { timeout: 1500 });
else setTimeout(preloadLazyParts, 1000);
