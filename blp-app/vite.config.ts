import react from '@vitejs/plugin-react';
import { loadEnv, type Plugin } from 'vite';
import { defineConfig } from 'vitest/config';
import packageJson from './package.json' with { type: 'json' };

/** Google's standard Analytics snippet (gtag.js) at the top of <head>, when a
 * measurement ID is set (production only: .env.production). */
function googleTag(id: string | undefined): Plugin {
  return {
    name: 'google-tag',
    transformIndexHtml() {
      if (!id) return [];
      if (!/^G-[A-Z0-9]+$/.test(id)) throw new Error(`VITE_GOOGLE_TAG_ID "${id}" is not a GA measurement ID (G-...)`);
      return [
        { tag: 'script', attrs: { async: true, src: `https://www.googletagmanager.com/gtag/js?id=${id}` }, injectTo: 'head-prepend' },
        { tag: 'script', children: `window.dataLayer = window.dataLayer || [];\nfunction gtag(){dataLayer.push(arguments);}\ngtag('js', new Date());\ngtag('config', '${id}');`, injectTo: 'head-prepend' },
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
    define: { __APP_VERSION__: JSON.stringify(packageJson.version) },
    build: {
      chunkSizeWarningLimit: 5000,
      // 404.html is GitHub Pages' "not found" page
      rollupOptions: { input: { main: 'index.html', notFound: '404.html' } },
    },
    test: { environment: 'node' },
  };
});
