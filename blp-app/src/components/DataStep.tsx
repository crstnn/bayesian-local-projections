import AddIcon from '@mui/icons-material/Add';
import DeleteOutlineIcon from '@mui/icons-material/DeleteOutlineOutlined';
import UploadFileIcon from '@mui/icons-material/UploadFile';
import {
  Alert, Box, Button, Checkbox, CircularProgress, FormControl, FormControlLabel, IconButton, InputLabel, MenuItem,
  Paper, Radio, Select, Stack, Tab, Table as MuiTable, TableBody, TableCell, TableContainer, TableHead, TableRow,
  Skeleton, Tabs, TextField, Tooltip, Typography,
} from '@mui/material';
import { lazy, Suspense, useEffect, useRef, useState } from 'react';
import { assembleDataset, fredSeries } from '../api';
import { parseTable, type Table } from '../model/csv';
import type { Dataset, FredInfo, Frequency, ImpactSign, Role, SeriesSpec, Source, Transform } from '../types';
import PreviewPlots from './PreviewPlots';

// The data grids load on demand (they share one chunk with MUI X).
const DataTable = lazy(() => import('./DataTable'));
const InputGrid = lazy(() => import('./InputGrid'));

export interface DataState {
  frequency: Frequency;
  table: Table | null;
  specs: SeriesSpec[];
  proxiedKey: string | null;
  dataset: Dataset | null;
  sampleStart: string;
  sampleEnd: string;
}

const NO_TRANSFORM: Transform = { take_log: false, p_code: 'np', d_code: 'nd' };
const ROLE_LABEL: Record<Role, string> = { shock: 'Shock / proxy', response: 'Response', control: 'Block exogenous control' };

let keyCounter = 0;
function newSpec(source: Source, name: string, column = '', role: Role = 'response'): SeriesSpec {
  keyCounter += 1;
  return { key: `s${Date.now().toString(36)}${keyCounter}`, name, role, source, fredId: '', column, units: '',
    transform: { ...NO_TRANSFORM }, impactSign: 0 };
}

/** Pasted columns: the first is the shock, the next five responses, the rest controls. */
function defaultRole(index: number): Role {
  if (index === 0) return 'shock';
  return index <= 5 ? 'response' : 'control';
}

/** The New Zealand application in the original run script: the Romer-Romer type
 * shock proxies for the OCR; world variables are block exogenous controls. */
const NZ_EXAMPLE = {
  url: `${import.meta.env.BASE_URL}examples/nz_quarterly.csv`,
  roles: { RR_shock: 'shock', OCR: 'response', GDP: 'response', Inflation: 'response', TWI: 'response',
           World_IP: 'control', Oil: 'control', Commodities: 'control' } as Record<string, Role>,
  units: { OCR: 'ppts', GDP: 'log', Inflation: 'ppts', TWI: 'log' } as Record<string, string>,
  proxied: 'OCR',
};

export function roleProblems(specs: SeriesSpec[], proxiedKey: string | null): string[] {
  const count = (r: Role) => specs.filter((s) => s.role === r).length;
  const problems: string[] = [];
  if (count('shock') !== 1) problems.push('Mark exactly one series as the shock / proxy.');
  if (count('response') < 1 || count('response') > 5) problems.push('Choose between one and five response variables.');
  if (count('control') > 5) problems.push('Choose at most five block exogenous controls.');
  if (proxiedKey && !specs.some((s) => s.key === proxiedKey && s.role === 'response')) {
    problems.push('The proxied variable must be one of the responses.');
  }
  const names = specs.map((s) => s.name.trim());
  if (names.some((n) => !n)) problems.push('Give every series a name.');
  if (new Set(names).size !== names.length) problems.push('Series names must be distinct.');
  if (specs.some((s) => s.source === 'fred' && !s.fredId.trim())) problems.push('Enter a FRED ID for every FRED series.');
  if (specs.some((s) => s.source === 'upload' && !s.column)) problems.push('Choose a data column for every uploaded series.');
  return problems;
}

export default function DataStep({ state, setState }: {
  state: DataState; setState: (patch: Partial<DataState>) => void;
}) {
  const [parseError, setParseError] = useState<string | null>(null);
  const [loading, setLoading] = useState(false);
  const [view, setView] = useState<'input' | 'table' | 'charts'>('input');
  const paneRef = useRef<HTMLDivElement>(null);
  const [loadError, setLoadError] = useState<string | null>(null);
  const fileRef = useRef<HTMLInputElement>(null);
  const { frequency, table, specs, proxiedKey, dataset } = state;
  const columns = table ? Object.keys(table.columns) : [];

  const update = (key: string, patch: Partial<SeriesSpec>) =>
    setState({ specs: specs.map((s) => (s.key === key ? { ...s, ...patch } : s)), dataset: null });

  const setTable = (next: Table) => {
    // First data: one series per column, the first column as the shock.
    const fresh = specs.length === 0
      ? Object.keys(next.columns).map((c, i) => newSpec('upload', c, c, defaultRole(i)))
      : specs;
    const firstResponse = fresh.find((s) => s.role === 'response');
    setState({ table: next, specs: fresh, dataset: null, proxiedKey: proxiedKey ?? firstResponse?.key ?? null });
    setView('input');
  };

  const loadExample = async () => {
    try {
      const resp = await fetch(NZ_EXAMPLE.url);
      if (!resp.ok) throw new Error('Could not load the example data.');
      const example = parseTable(await resp.text());
      const fresh = Object.keys(example.columns).map((c) => ({
        ...newSpec('upload', c, c, NZ_EXAMPLE.roles[c] ?? 'response'), units: NZ_EXAMPLE.units[c] ?? '',
      }));
      setState({ frequency: 'q', table: example, specs: fresh, dataset: null,
                 proxiedKey: fresh.find((s) => s.name === NZ_EXAMPLE.proxied)?.key ?? null });
      setParseError(null);
      setView('input');
    } catch (e) {
      setParseError((e as Error).message);
    }
  };

  const onFile = async (file: File | undefined) => {
    if (!file) return;
    if (/\.xlsx?$/i.test(file.name)) {
      setParseError('Save the sheet as CSV (File > Save As > CSV) or copy the cells and paste them here.');
      return;
    }
    try {
      setTable(parseTable(await file.text()));
      setParseError(null);
    } catch (e) {
      setParseError((e as Error).message);
    }
  };

  const removeSpec = (key: string) => setState({
    specs: specs.filter((s) => s.key !== key), dataset: null, proxiedKey: proxiedKey === key ? null : proxiedKey,
  });

  const problems = roleProblems(specs, proxiedKey);

  const load = async () => {
    setLoading(true); setLoadError(null);
    try {
      const ds = await assembleDataset(frequency, specs, table, {});
      setState({ dataset: ds, sampleStart: ds.periods[0], sampleEnd: ds.periods[ds.periods.length - 1] });
      setView('charts');
      paneRef.current?.scrollIntoView({ behavior: 'smooth', block: 'start' });
    } catch (e) {
      setLoadError((e as Error).message);
    } finally {
      setLoading(false);
    }
  };

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: 2 }}>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ alignItems: { sm: 'center' } }}>
          <FormControl size="small" sx={{ minWidth: 180 }}>
            <InputLabel>Frequency</InputLabel>
            <Select label="Frequency" value={frequency}
                    onChange={(e) => setState({ frequency: e.target.value as Frequency, dataset: null })}>
              <MenuItem value="q">Quarterly</MenuItem>
              <MenuItem value="m">Monthly</MenuItem>
            </Select>
          </FormControl>
          <Typography variant="body2" color="text.secondary">
            All series must share this frequency. FRED series are averaged to it; enter your own series already
            transformed for the analysis (e.g. log real GDP).
          </Typography>
        </Stack>
      </Paper>

      <Paper variant="outlined" sx={{ p: 2, scrollMarginTop: 16 }} ref={paneRef}>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ mb: 1, alignItems: { sm: 'center' } }}>
          <Box sx={{ flexGrow: 1 }}>
            <Typography variant="subtitle1">Data</Typography>
            <Typography variant="body2" color="text.secondary">
              {dataset
                ? `Common sample ${dataset.available.start}–${dataset.available.end}`
                : 'Your own series (optional if every series comes from FRED). The shock series usually comes from here.'}
            </Typography>
          </Box>
          {dataset && (
            <Stack direction="row" spacing={1}>
              <PeriodSelect label="Start" value={state.sampleStart} periods={dataset.periods}
                            onChange={(v) => setState({ sampleStart: v })} />
              <PeriodSelect label="End" value={state.sampleEnd} periods={dataset.periods}
                            onChange={(v) => setState({ sampleEnd: v })} />
            </Stack>
          )}
        </Stack>
        <Tabs value={view} onChange={(_, v) => setView(v)} variant="scrollable"
              sx={{ mb: 2, borderBottom: 1, borderColor: 'divider' }}>
          <Tab value="input" label="Your data" />
          <Tab value="table" label="Aligned data" disabled={!dataset} />
          <Tab value="charts" label="Charts" disabled={!dataset} />
        </Tabs>
        {view === 'input' || !dataset ? (
          <Stack spacing={1}>
            <Stack direction="row" spacing={1} sx={{ alignItems: 'center', flexWrap: 'wrap' }}>
              <Typography variant="body2" color="text.secondary" sx={{ flexGrow: 1 }}>
                {table
                  ? `${table.dates.length} rows, ${columns.length} series. Paste over cells to replace them, or `
                    + 'double-click a cell to edit it. To start again, paste with the header row at the top-left cell.'
                  : 'Copy the cells in Excel or Google Sheets (with the header row) and paste them below, upload a CSV, '
                    + 'or load the New Zealand example from the paper.'}
              </Typography>
              <input ref={fileRef} type="file" accept=".csv,.tsv,.txt,.xlsx,.xls" hidden
                     onChange={(e) => { void onFile(e.target.files?.[0]); e.target.value = ''; }} />
              <Stack direction="row" spacing={1} sx={{ flexShrink: 0 }}>
                <Button size="small" onClick={() => { void loadExample(); }}>Load NZ example</Button>
                <Button size="small" variant="outlined" startIcon={<UploadFileIcon />} onClick={() => fileRef.current?.click()}>
                  Upload CSV
                </Button>
                {table && (
                  <Button size="small" onClick={() => { setState({ table: null, dataset: null }); setParseError(null); }}>
                    Clear
                  </Button>
                )}
              </Stack>
            </Stack>
            {parseError && <Alert severity="error">{parseError}</Alert>}
            <Suspense fallback={<Skeleton variant="rounded" height={table ? 420 : 120} />}>
              <InputGrid table={table} onChange={setTable} onError={setParseError} />
            </Suspense>
          </Stack>
        ) : (
          <>
            {dataset.warnings.map((w) => <Alert key={w} severity="info" sx={{ mb: 1 }}>{w}</Alert>)}
            {view === 'charts'
              ? <PreviewPlots dataset={dataset} start={state.sampleStart} end={state.sampleEnd} />
              : (
                <Suspense fallback={<Skeleton variant="rounded" height={480} />}>
                  <DataTable dataset={dataset} start={state.sampleStart} end={state.sampleEnd} />
                </Suspense>
              )}
          </>
        )}
      </Paper>

      <Paper variant="outlined" sx={{ p: 2 }}>
        <Stack direction="row" sx={{ justifyContent: 'space-between', alignItems: 'center', mb: 1, flexWrap: 'wrap', gap: 1 }}>
          <Typography variant="subtitle1">Series</Typography>
          <Stack direction="row" spacing={1}>
            <Button size="small" startIcon={<AddIcon />} disabled={!table}
                    onClick={() => setState({ specs: [...specs, newSpec('upload', columns[0] ?? 'series', columns[0] ?? '')], dataset: null })}>
              Uploaded series
            </Button>
            <Button size="small" startIcon={<AddIcon />}
                    onClick={() => setState({ specs: [...specs, newSpec('fred', '')], dataset: null })}>
              FRED series
            </Button>
          </Stack>
        </Stack>
        {specs.length === 0 ? (
          <Typography variant="body2" color="text.secondary">
            Paste or upload data above, or add FRED series. You need one shock series, one to five responses and up
            to five block exogenous controls.
          </Typography>
        ) : (
          <TableContainer>
            <MuiTable size="small" sx={{ '& td, & th': { px: 1 } }}>
              <TableHead>
                <TableRow>
                  <TableCell>Role</TableCell>
                  <TableCell>Name</TableCell>
                  <TableCell>Source</TableCell>
                  <TableCell>Transform</TableCell>
                  <TableCell>Units</TableCell>
                  <TableCell>
                    <Tooltip title="The variable the shock series proxies for (e.g. the policy rate for a monetary policy shock). Needed for unit normalization, LP-IV and the impact prior.">
                      <span>Proxied</span>
                    </Tooltip>
                  </TableCell>
                  <TableCell>
                    <Tooltip title="Impact sign restriction on the response to a positive shock (reversed automatically for the negative shock under sign asymmetry).">
                      <span>Impact sign</span>
                    </Tooltip>
                  </TableCell>
                  <TableCell />
                </TableRow>
              </TableHead>
              <TableBody>
                {specs.map((s) => (
                  <SeriesRow key={s.key} spec={s} columns={columns} frequency={frequency}
                             proxied={proxiedKey === s.key}
                             onProxied={() => proxiedKey !== s.key && setState({ proxiedKey: s.key, dataset: null })}
                             onChange={(patch) => update(s.key, patch)} onRemove={() => removeSpec(s.key)} />
                ))}
              </TableBody>
            </MuiTable>
          </TableContainer>
        )}
        {specs.length > 0 && !proxiedKey && (
          <Alert severity="info" sx={{ mt: 2 }}>
            No proxied variable: only basic (unnormalized) LP is available, without LP-IV or the impact prior.
            Select one in the Proxied column to enable them.
          </Alert>
        )}
        {proxiedKey && (
          <Stack direction="row" spacing={1} sx={{ mt: 1, alignItems: 'center' }}>
            <Typography variant="body2" color="text.secondary">
              The shock proxies for {specs.find((s) => s.key === proxiedKey)?.name ?? 'the selected response'}.
            </Typography>
            <Button size="small" onClick={() => setState({ proxiedKey: null, dataset: null })}>
              Use no proxied variable
            </Button>
          </Stack>
        )}
      </Paper>

      <Stack direction="row" spacing={2} sx={{ alignItems: 'center' }}>
        <Button variant="contained" onClick={load} disabled={loading || problems.length > 0}>
          {dataset ? 'Reload data' : 'Load and align data'}
        </Button>
        {loading && <CircularProgress size={22} />}
      </Stack>
      {problems.length > 0 && specs.length > 0 && <Alert severity="warning">{problems.join(' ')}</Alert>}
      {loadError && <Alert severity="error">{loadError}</Alert>}

    </Stack>
  );
}

function PeriodSelect({ label, value, periods, onChange }: {
  label: string; value: string; periods: string[]; onChange: (v: string) => void;
}) {
  return (
    <FormControl size="small" sx={{ minWidth: 130 }}>
      <InputLabel>{label}</InputLabel>
      <Select label={label} value={value} onChange={(e) => onChange(e.target.value)}
              MenuProps={{ slotProps: { paper: { sx: { maxHeight: 320 } } } }}>
        {periods.map((p) => <MenuItem key={p} value={p}>{p}</MenuItem>)}
      </Select>
    </FormControl>
  );
}

function SeriesRow({ spec, columns, frequency, proxied, onProxied, onChange, onRemove }: {
  spec: SeriesSpec; columns: string[]; frequency: Frequency; proxied: boolean;
  onProxied: () => void; onChange: (patch: Partial<SeriesSpec>) => void; onRemove: () => void;
}) {
  const isResponse = spec.role === 'response';
  return (
    <TableRow sx={{ verticalAlign: 'top' }}>
      <TableCell>
        <Select size="small" value={spec.role} onChange={(e) => onChange({ role: e.target.value as Role })}
                sx={{ minWidth: 140 }}>
          {(Object.keys(ROLE_LABEL) as Role[]).map((r) => <MenuItem key={r} value={r}>{ROLE_LABEL[r]}</MenuItem>)}
        </Select>
      </TableCell>
      <TableCell>
        <TextField size="small" value={spec.name} onChange={(e) => onChange({ name: e.target.value })}
                   sx={{ minWidth: 130 }} slotProps={{ htmlInput: { maxLength: 60 } }} />
      </TableCell>
      <TableCell>
        <Stack spacing={1} sx={{ minWidth: 170 }}>
          <Select size="small" value={spec.source}
                  onChange={(e) => onChange({ source: e.target.value as Source, column: e.target.value === 'upload' ? columns[0] ?? '' : '' })}>
            <MenuItem value="upload" disabled={!columns.length}>Uploaded column</MenuItem>
            <MenuItem value="fred">FRED</MenuItem>
          </Select>
          {spec.source === 'upload' ? (
            <Select size="small" value={columns.includes(spec.column) ? spec.column : ''} displayEmpty
                    onChange={(e) => onChange({ column: e.target.value })}>
              <MenuItem value="" disabled>Choose a column</MenuItem>
              {columns.map((c) => <MenuItem key={c} value={c}>{c}</MenuItem>)}
            </Select>
          ) : (
            <FredLookup spec={spec} frequency={frequency} onChange={onChange} />
          )}
        </Stack>
      </TableCell>
      <TableCell>
        <TransformControls value={spec.transform} frequency={frequency}
                           onChange={(transform) => onChange({ transform })} />
      </TableCell>
      <TableCell>
        <TextField size="small" value={spec.units} placeholder="e.g. ppts" sx={{ width: 90 }}
                   onChange={(e) => onChange({ units: e.target.value })} slotProps={{ htmlInput: { maxLength: 40 } }} />
      </TableCell>
      <TableCell>
        <Radio checked={proxied} disabled={!isResponse} onClick={onProxied}
               slotProps={{ input: { 'aria-label': `${spec.name} is the proxied variable` } }} />
      </TableCell>
      <TableCell>
        <Select size="small" value={spec.impactSign} disabled={!isResponse}
                onChange={(e) => onChange({ impactSign: Number(e.target.value) as ImpactSign })}>
          <MenuItem value={0}>None</MenuItem>
          <MenuItem value={1}>Positive</MenuItem>
          <MenuItem value={-1}>Negative</MenuItem>
        </Select>
      </TableCell>
      <TableCell>
        <IconButton aria-label={`Remove ${spec.name}`} onClick={onRemove}><DeleteOutlineIcon /></IconButton>
      </TableCell>
    </TableRow>
  );
}

function TransformControls({ value, frequency, onChange }: {
  value: Transform; frequency: Frequency; onChange: (t: Transform) => void;
}) {
  return (
    <Stack spacing={0.5} sx={{ minWidth: 170 }}>
      <FormControlLabel label="Log" control={
        <Checkbox size="small" checked={value.take_log} onChange={(e) => onChange({ ...value, take_log: e.target.checked })} />} />
      <Select size="small" value={value.d_code} onChange={(e) => onChange({ ...value, d_code: e.target.value as Transform['d_code'] })}>
        <MenuItem value="nd">No differencing</MenuItem>
        <MenuItem value="d1">1-period difference</MenuItem>
        {frequency === 'q' && <MenuItem value="d4">4-period difference</MenuItem>}
        {frequency === 'm' && <MenuItem value="d12">12-period difference</MenuItem>}
      </Select>
      <Select size="small" value={value.p_code} onChange={(e) => onChange({ ...value, p_code: e.target.value as Transform['p_code'] })}>
        <MenuItem value="np">No scaling</MenuItem>
        <MenuItem value="p1">× 100</MenuItem>
        {frequency === 'q' && <MenuItem value="p4">× 400 (annualized)</MenuItem>}
        {frequency === 'm' && <MenuItem value="p12">× 1200 (annualized)</MenuItem>}
      </Select>
    </Stack>
  );
}

/** FRED ID field with a debounced availability check. */
function FredLookup({ spec, frequency, onChange }: {
  spec: SeriesSpec; frequency: Frequency; onChange: (patch: Partial<SeriesSpec>) => void;
}) {
  // Each lookup result remembers which ID it belongs to; anything else is stale.
  const [lookup, setLookup] = useState<{ id: string; info: FredInfo | null; error: string | null } | null>(null);
  const id = spec.fredId.trim().toUpperCase();
  const current = lookup && lookup.id === id ? lookup : null;
  const info = current?.info ?? null;
  const error = current?.error ?? null;
  const busy = !!id && !current;

  useEffect(() => {
    if (!id) return;
    const ctrl = new AbortController();
    const timer = setTimeout(async () => {
      try {
        setLookup({ id, info: await fredSeries(id, ctrl.signal), error: null });
      } catch (e) {
        if (!ctrl.signal.aborted) setLookup({ id, info: null, error: (e as Error).message });
      }
    }, 500);
    return () => { clearTimeout(timer); ctrl.abort(); };
  }, [id]);

  const unavailable = info && !info.available_frequencies.includes(frequency);
  const helper = error ?? (unavailable
    ? `Not available at ${frequency === 'q' ? 'quarterly' : 'monthly'} frequency`
    : info ? `${info.title} (${info.units_short || info.units})` : 'e.g. GDPC1, CPIAUCSL, FEDFUNDS');

  return (
    <TextField size="small" placeholder="FRED ID" value={spec.fredId} error={!!error || !!unavailable}
               helperText={helper}
               onChange={(e) => {
                 const v = e.target.value.toUpperCase();
                 onChange({ fredId: v, name: spec.name && spec.name !== spec.fredId ? spec.name : v });
               }}
               slotProps={{ input: { endAdornment: busy ? <CircularProgress size={16} /> : null },
                            formHelperText: { sx: { maxWidth: 220 } } }} />
  );
}
