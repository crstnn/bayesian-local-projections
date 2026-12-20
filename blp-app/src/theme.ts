import { createTheme, useColorScheme } from '@mui/material/styles';

export const theme = createTheme({
  cssVariables: { colorSchemeSelector: 'class' },
  colorSchemes: {
    light: {
      palette: {
        primary: { main: '#256abf' },
        background: { default: '#f4f4f1', paper: '#fcfcfb' },
        text: { primary: '#0b0b0b', secondary: '#52514e' },
        divider: '#e1e0d9',
      },
    },
    dark: {
      palette: {
        primary: { main: '#5598e7' },
        background: { default: '#121211', paper: '#1a1a19' },
        text: { primary: '#f0efec', secondary: '#c3c2b7' },
        divider: '#2c2c2a',
        // Disabled buttons stay visible on the near-black background
        action: { disabled: 'rgba(240, 239, 236, 0.42)', disabledBackground: 'rgba(240, 239, 236, 0.14)' },
      },
    },
  },
  shape: { borderRadius: 12 },
  typography: {
    fontFamily: '"Inter Variable", Inter, system-ui, -apple-system, "Segoe UI", Roboto, sans-serif',
    h4: { fontWeight: 700, letterSpacing: '-0.02em' },
    h5: { fontWeight: 700, letterSpacing: '-0.01em' },
    h6: { fontWeight: 650, letterSpacing: '-0.01em' },
    subtitle1: { fontWeight: 650 },
    button: { textTransform: 'none', fontWeight: 600 },
  },
  components: {
    // Anyone who asks their system for less motion gets instant changes.
    MuiCssBaseline: {
      styleOverrides: {
        '@media (prefers-reduced-motion: reduce)': {
          '*, *::before, *::after': {
            animationDuration: '1ms !important', transitionDuration: '1ms !important',
          },
        },
      },
    },
    MuiButton: { defaultProps: { disableElevation: true } },
    MuiPaper: {
      styleOverrides: {
        outlined: ({ theme: t }) => ({ borderColor: (t.vars ?? t).palette.divider }),
      },
    },
    MuiTab: { styleOverrides: { root: { textTransform: 'none', fontWeight: 600, minHeight: 44 } } },
    MuiTabs: { styleOverrides: { root: { minHeight: 44 } } },
    MuiChip: { styleOverrides: { root: { fontWeight: 500 } } },
    MuiStepLabel: { styleOverrides: { label: { fontWeight: 600 } } },
    // Group headings (radio groups) styled like section titles; text-field
    // labels (InputLabel also uses FormLabel styles) are left alone.
    MuiFormLabel: {
      styleOverrides: {
        root: ({ theme: t }) => ({
          '&:not(.MuiInputLabel-root)': {
            fontWeight: 650, fontSize: '1rem', marginBottom: 4,
            color: (t.vars ?? t).palette.text.primary,
            '&.Mui-focused': { color: (t.vars ?? t).palette.text.primary },
          },
        }),
      },
    },
    MuiTableCell: { styleOverrides: { head: { fontWeight: 600 } } },
  },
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
  /** The horizontal zero line: darker than the axes, since responses settle back to zero at long horizons. */
  zero: string;
  surface: string;
}

export function chartTokens(mode: 'light' | 'dark'): ChartTokens {
  return mode === 'dark'
    ? { series: ['#3987e5', '#d95926'], textPrimary: '#f0efec', textSecondary: '#c3c2b7', muted: '#898781',
        grid: '#2c2c2a', baseline: '#383835', zero: '#9d9c95', surface: '#1a1a19' }
    : { series: ['#2a78d6', '#eb6834'], textPrimary: '#0b0b0b', textSecondary: '#52514e', muted: '#898781',
        grid: '#e1e0d9', baseline: '#c3c2b7', zero: '#75746f', surface: '#fcfcfb' };
}

/** The chart colours for the colour mode in use (light, dark, or the system's). */
export function useChartTokens(): ChartTokens {
  const { mode, systemMode } = useColorScheme();
  const resolvedMode = mode === 'system' ? systemMode : mode;
  return chartTokens(resolvedMode === 'dark' ? 'dark' : 'light');
}

/** '#2a78d6' with alpha 0.18 → 'rgba(42, 120, 214, 0.18)'. */
export function withAlpha(hex: string, alpha: number): string {
  const rgb = parseInt(hex.slice(1), 16);
  const red = (rgb >> 16) & 255;
  const green = (rgb >> 8) & 255;
  const blue = rgb & 255;
  return `rgba(${red}, ${green}, ${blue}, ${alpha})`;
}
