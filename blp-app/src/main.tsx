import { CssBaseline, ThemeProvider } from '@mui/material';
import { StrictMode } from 'react';
import { createRoot } from 'react-dom/client';
import ReactGA from 'react-ga4';
import '@fontsource-variable/inter';
import App from './App';
import { theme } from './theme';

const gaId = import.meta.env.VITE_GA_ID as string | undefined;
if (gaId) {
  ReactGA.initialize(gaId);
  ReactGA.send({ hitType: 'pageview', page: window.location.pathname });
}

createRoot(document.getElementById('root')!).render(
  <StrictMode>
    <ThemeProvider theme={theme} defaultMode="system">
      <CssBaseline />
      <App />
    </ThemeProvider>
  </StrictMode>,
);
