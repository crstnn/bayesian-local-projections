// Starts the API for local development with the server's virtualenv Python
// (server/.venv/Scripts on Windows, server/.venv/bin elsewhere).
import { spawn } from 'node:child_process';
import { existsSync } from 'node:fs';
import { join } from 'node:path';

const server = join(import.meta.dirname, '..', 'server');
const python = process.platform === 'win32'
  ? join(server, '.venv', 'Scripts', 'python.exe')
  : join(server, '.venv', 'bin', 'python');

if (!existsSync(python)) {
  console.error(`No virtualenv at ${python}. Set it up first (see "Local development" in README.md).`);
  process.exit(1);
}

const child = spawn(python, ['wsgi.py'], { cwd: server, stdio: 'inherit' });
child.on('exit', (code) => process.exit(code ?? 0));
for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => child.kill(signal));
