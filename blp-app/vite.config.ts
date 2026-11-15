import react from '@vitejs/plugin-react';
import { loadEnv } from 'vite';
import { defineConfig } from 'vitest/config';

// Settings come from .env.<mode> (+ .local overrides); see .env.example.
export default defineConfig(({ mode }) => {
  const env = loadEnv(mode, process.cwd(), 'VITE_');
  if (mode === 'production' && /REPLACE-WITH/.test(env.VITE_API_BASE_URL ?? '')) {
    console.warn('\n[blp-app] VITE_API_BASE_URL in .env.production is still a placeholder.\n');
  }
  return {
    base: env.VITE_BASE || '/',
    plugins: [react()],
    build: {
      chunkSizeWarningLimit: 5000,
      // 404.html is GitHub Pages' "not found" page
      rollupOptions: { input: { main: 'index.html', notFound: '404.html' } },
    },
    test: { environment: 'node' },
  };
});
