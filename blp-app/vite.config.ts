import react from '@vitejs/plugin-react';
import { defineConfig } from 'vitest/config';

// Served from the root of a custom domain on GitHub Pages; set VITE_BASE to
// "/<repo>/" when using the default github.io/<repo>/ address instead.
export default defineConfig({
  base: process.env.VITE_BASE ?? '/',
  plugins: [react()],
  build: { chunkSizeWarningLimit: 5000 },
  test: { environment: 'node' },
});
