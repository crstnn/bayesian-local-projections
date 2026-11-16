// Runs a Python script with the backend's virtualenv (server/.venv), on any OS.
//
//   node scripts/py.mjs [--cwd <dir>] <script.py> [args...]
//
// --cwd is relative to the repository root (default: the root). Used by
// `npm run dev:api` and `npm run check-live`; Ctrl+C stops the script too.
import { spawn } from 'node:child_process';
import { existsSync } from 'node:fs';
import { resolve } from 'node:path';
import { NO_VENV, root, venvPython } from './lib.mjs';

let args = process.argv.slice(2);
let cwd = root;
if (args[0] === '--cwd') {
  cwd = resolve(root, args[1]);
  args = args.slice(2);
}
if (!args.length) {
  console.error('Usage: node scripts/py.mjs [--cwd <dir>] <script.py> [args...]');
  process.exit(2);
}
if (!existsSync(venvPython)) {
  console.error(NO_VENV);
  process.exit(1);
}

const child = spawn(venvPython, args, { cwd, stdio: 'inherit' });
child.on('exit', (code, signal) => process.exit(code ?? (signal ? 1 : 0)));
for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => child.kill(signal));
