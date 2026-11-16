import react from '@vitejs/plugin-react';
import { loadEnv, type Plugin } from 'vite';
import { defineConfig } from 'vitest/config';

/** The Google tag (Analytics) at the top of <head>, as Google asks, when an ID
 * is set (production only: .env.production). */
function googleTag(id: string | undefined): Plugin {
  return {
    name: 'google-tag',
    transformIndexHtml() {
      if (!id) return [];
      if (!/^(GTM|G)-[A-Z0-9]+$/.test(id)) throw new Error(`VITE_GOOGLE_TAG_ID "${id}" is not a Google tag ID`);
      return [
        { tag: 'script', attrs: { async: true, src: `https://www.googletagmanager.com/gtm.js?id=${id}` }, injectTo: 'head-prepend' },
        { tag: 'script', children: "window.dataLayer = window.dataLayer || [];\nfunction gtag(){dataLayer.push(arguments);}\ngtag('js', new Date());", injectTo: 'head-prepend' },
      ];
    },
  };
}

// Settings come from .env.<mode> (+ .local overrides); see .env.example.
export default defineConfig(({ mode }) => {
  const env = loadEnv(mode, process.cwd(), 'VITE_');
  if (mode === 'production' && /REPLACE-WITH/.test(env.VITE_API_BASE_URL ?? '')) {
    console.warn('\n[blp-app] VITE_API_BASE_URL in .env.production is still a placeholder.\n');
  }
  return {
    base: env.VITE_BASE || '/',
    plugins: [react(), googleTag(env.VITE_GOOGLE_TAG_ID)],
    build: {
      chunkSizeWarningLimit: 5000,
      // 404.html is GitHub Pages' "not found" page
      rollupOptions: { input: { main: 'index.html', notFound: '404.html' } },
    },
    test: { environment: 'node' },
  };
});
