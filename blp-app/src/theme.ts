import { createTheme } from '@mui/material/styles';

export const theme = createTheme({
  cssVariables: { colorSchemeSelector: 'class' },
  colorSchemes: {
    light: { palette: { primary: { main: '#256abf' }, background: { default: '#f7f7f5', paper: '#fcfcfb' } } },
    dark: { palette: { primary: { main: '#5598e7' }, background: { default: '#121211', paper: '#1a1a19' } } },
  },
  shape: { borderRadius: 8 },
  typography: { fontFamily: 'system-ui, -apple-system, "Segoe UI", Roboto, sans-serif' },
});

/** Chart tokens: validated categorical pair (blue, orange) with separate
 * light and dark steps, plus recessive ink for axes and gridlines. */
export interface ChartTokens {
  series: [string, string];
  textPrimary: string;
  textSecondary: string;
  muted: string;
  grid: string;
  baseline: string;
  surface: string;
}

export function chartTokens(mode: 'light' | 'dark'): ChartTokens {
  return mode === 'dark'
    ? { series: ['#3987e5', '#d95926'], textPrimary: '#f0efec', textSecondary: '#c3c2b7', muted: '#898781',
        grid: '#2c2c2a', baseline: '#383835', surface: '#1a1a19' }
    : { series: ['#2a78d6', '#eb6834'], textPrimary: '#0b0b0b', textSecondary: '#52514e', muted: '#898781',
        grid: '#e1e0d9', baseline: '#c3c2b7', surface: '#fcfcfb' };
}

export function withAlpha(hex: string, alpha: number): string {
  const n = parseInt(hex.slice(1), 16);
  return `rgba(${(n >> 16) & 255}, ${(n >> 8) & 255}, ${n & 255}, ${alpha})`;
}
