// Helpers shared by the repository's Node scripts (Windows, macOS, Linux).
import { spawnSync } from 'node:child_process';
import { existsSync } from 'node:fs';
import { join } from 'node:path';

export const root = join(import.meta.dirname, '..');
export const server = join(root, 'server');
export const isWindows = process.platform === 'win32';

/** The backend virtualenv's Python (server/.venv), whether or not it exists. */
export const venvPython = isWindows
  ? join(server, '.venv', 'Scripts', 'python.exe')
  : join(server, '.venv', 'bin', 'python');

export const NO_VENV = `No backend virtualenv at ${venvPython}. Set it up first (README, "Local development").`;

/** All matches of a program on PATH, first one first. */
export function onPath(name) {
  const r = spawnSync(isWindows ? 'where' : 'which', [name], { encoding: 'utf8' });
  return r.status === 0 ? r.stdout.split(/\r?\n/).map((l) => l.trim()).filter(Boolean) : [];
}

/** Runs a program with inherited output; exits with its code if it fails. */
export function run(cmd, args, opts = {}) {
  const r = spawnSync(cmd, args, { stdio: 'inherit', ...opts });
  if (r.error) {
    console.error(`Could not start ${cmd}: ${r.error.message}`);
    process.exit(1);
  }
  if (r.status !== 0) {
    console.error(`\nFailed (exit ${r.status ?? r.signal}): ${cmd} ${args.join(' ')}`);
    process.exit(r.status ?? 1);
  }
}
