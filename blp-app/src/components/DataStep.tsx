import AddIcon from '@mui/icons-material/Add';
import ArrowDropDownIcon from '@mui/icons-material/ArrowDropDown';
import PublicIcon from '@mui/icons-material/Public';
import TableChartOutlinedIcon from '@mui/icons-material/TableChartOutlined';
import UploadFileIcon from '@mui/icons-material/UploadFile';
import ViewColumnOutlinedIcon from '@mui/icons-material/ViewColumnOutlined';
import {
  Alert, Box, Button, Checkbox, Collapse, FormControl, FormControlLabel, InputLabel, ListItemIcon, ListItemText, Menu,
  MenuItem, Paper, Radio, Select, Skeleton, Stack, Tab, Tabs, TextField, ToggleButton, ToggleButtonGroup, Tooltip,
  Typography,
} from '@mui/material';
import { Suspense, useCallback, useEffect, useId, useLayoutEffect, useMemo, useRef, useState } from 'react';
import { assembleDataset, GAP_NOTE, seriesFromColumn } from '../model/assemble';
import { AnimatedList, FadeIn } from './Motion';
import { parseTable, type Table } from '../model/csv';
import { gridRows } from '../model/gridRows';
import { defaultRegimeOptions, MAX_CONTROLS, MAX_RESPONSES } from '../model/options';
import type { Outlier } from '../model/outliers';
import { parsePeriod } from '../model/periods';
import {
  columnRoles, newSpec, orderedSpecs, renameColumn, setColumnRole, sourceLabel, syncSpecsToTable, type ColumnRole,
} from '../model/sources';
import type { Dataset, Frequency, ImpactSign, ModelOptions, Role, SeriesSpec, Transform } from '../types';
import FredDialog, { type FredChoice } from './FredDialog';
import { LoadBoundary, lazyWithRetry } from './LoadBoundary';
import type { FredGridColumn, GridActions } from './InputGrid';
import PreviewPlots from './PreviewPlots';
import { ROLE_COLOR, ROLE_TEXT, RoleDot } from './RolePicker';
import { useFredSeries } from './useFred';

// The data grids load on demand (they share one chunk with MUI X).
const DataTable = lazyWithRetry(() => import('./DataTable'));
const InputGrid = lazyWithRetry(() => import('./InputGrid'));

export interface DataState {
  frequency: Frequency;
  table: Table | null;
  specs: SeriesSpec[];
  proxiedKey: string | null;
  dataset: Dataset | null;
  sampleStart: string;
  sampleEnd: string;
  /** True once the user picks a Start or End; until then the sample follows
   * the data's full range as series come and go. */
  sampleChosen: boolean;
  outliers: Outlier[];
}


/** The New Zealand applications in the original run scripts: the Romer-Romer
 * type shock proxies for the OCR; world variables are block exogenous controls.
 * The linear example leaves the debt series out; the state-dependent one uses
 * it as the transition variable (BLP_Gibbs_regimes_NZ_run.m). */
const NZ_ROLES: Record<string, ColumnRole> = {
  RR_shock: 'shock', OCR: 'response', GDP: 'response', Inflation: 'response', TWI: 'response',
  World_IP: 'control', Oil: 'control', Commodities: 'control', Debt: 'unused',
};
const NZ_EXAMPLE = {
  url: `${import.meta.env.BASE_URL}examples/nz_quarterly.csv`,
  units: { OCR: 'ppts', GDP: 'log', Inflation: 'ppts', TWI: 'log', Debt: '% of GDP' } as Record<string, string>,
  signs: { OCR: 1, GDP: -1, Inflation: -1, TWI: 1 } as Record<string, ImpactSign>,
  proxied: 'OCR',
  outliers: [{ period: '2020Q2', responses: ['GDP'] }, { period: '2020Q3', responses: ['GDP'] }],
};
// As in the run scripts: unit-normalized, with Covid dummies in the GDP equation
const NZ_LINEAR = { roles: NZ_ROLES, options: { identification: 'normalize', piger_stockwell: false } as Partial<ModelOptions> };
const NZ_REGIMES = {
  roles: { ...NZ_ROLES, Debt: 'transition' } as Record<string, ColumnRole>,
  // Long differences, and the threshold starting at 0 with the prior centred at 0 (a gap)
  options: { identification: 'normalize', piger_stockwell: true,
             regimes: { ...defaultRegimeOptions(), threshold: 'value', threshold_value: 0, prior_centre: 'value',
                        prior_centre_value: 0 } } as Partial<ModelOptions>,
};

export function roleProblems(specs: SeriesSpec[], proxiedKey: string | null): string[] {
  const count = (r: Role) => specs.filter((s) => s.role === r).length;
  const problems: string[] = [];
  if (count('shock') !== 1) problems.push('Mark exactly one series as the shock / proxy.');
  if (count('response') < 1 || count('response') > MAX_RESPONSES) problems.push(`Choose between 1 and ${MAX_RESPONSES} response variables.`);
  if (count('control') > MAX_CONTROLS) problems.push(`Choose at most ${MAX_CONTROLS} block exogenous controls.`);
  if (count('transition') > 1) problems.push('Mark at most one series as the transition variable; leave other candidates as Not used.');
  if (proxiedKey && !specs.some((s) => s.key === proxiedKey && s.role === 'response')) {
    problems.push('The proxied variable must be one of the responses.');
  }
  if (count('transition') === 1 && !proxiedKey) {
    problems.push('The state-dependent model needs a proxied response variable: choose Proxied on one of the responses.');
  }
  const names = specs.map((s) => s.name.trim());
  if (names.some((n) => !n)) problems.push('Give every series a name.');
  if (new Set(names).size !== names.length) problems.push('Series names must be distinct.');
  if (specs.some((s) => s.source === 'fred' && !s.fredId.trim())) problems.push('Enter a FRED ID for every FRED series.');
  if (specs.some((s) => s.source === 'upload' && !s.column)) problems.push('Choose a data column for every uploaded series.');
  return problems;
}

/** Why a name can't be used (or null): every column and series has its own name. */
function nameProblem(name: string, table: Table | null, specs: SeriesSpec[], exceptKey: string | null): string | null {
  const n = name.trim();
  if (!n) return 'A series needs a name.';
  const taken = (table ? table.names : []).includes(n)
    || specs.some((s) => s.key !== exceptKey && s.name.trim() === n);
  return taken ? `There is already a series called '${n}'.` : null;
}

export default function DataStep({ state, setState, setOptions }: {
  state: DataState; setState: (patch: Partial<DataState>) => void;
  /** Loading an example or a file sets the options that go with it (response scale, ...). */
  setOptions: (patch: Partial<ModelOptions>) => void;
}) {
  const [parseError, setParseError] = useState<string | null>(null);
  const [view, setView] = useState<'input' | 'model'>('input');
  const [modelView, setModelView] = useState<'table' | 'charts'>('table');
  const [addMenu, setAddMenu] = useState<HTMLElement | null>(null);
  const [fredOpen, setFredOpen] = useState(false);
  const fileRef = useRef<HTMLInputElement>(null);
  const { frequency, table, specs, proxiedKey, dataset } = state;

  /** New series list. There is no proxied variable until one is chosen (basic
   * LP, the most common application; the NZ example chooses the OCR), and a
   * chosen one stays while it is still a response. */
  const setSpecs = (next: SeriesSpec[], extra: Partial<DataState> = {}) => {
    const stillProxied = next.some((s) => s.key === proxiedKey && s.role === 'response');
    setState({ ...extra, specs: next, proxiedKey: stillProxied ? proxiedKey : null });
    setParseError(null);  // an earlier paste or upload error no longer applies
  };
  const update = (key: string, patch: Partial<SeriesSpec>) => {
    const next = specs.map((s) => (s.key === key ? { ...s, ...patch } : s));
    if ('role' in patch) setSpecs(next);
    else setState({ specs: next });
  };

  const setTable = (next: Table, fresh = !table) => {
    // A first paste gives every column a default role (the first column is the
    // shock); later pastes keep the roles of the columns that are still there.
    // New data starts unnormalized and without the example's outlier dates.
    setSpecs(syncSpecsToTable(specs, next), fresh ? { table: next, outliers: [] } : { table: next });
    if (fresh) setOptions({ identification: 'raw' });
    setView('input');
  };

  // FRED series are fetched once (shared with the Add FRED series dialog).
  const fredSpecs = specs.filter((s) => s.source === 'fred');
  const fredEntry = useFredSeries(fredSpecs.map((s) => s.fredId), frequency);
  const fredState = fredSpecs.map((s) => fredEntry(s.fredId)?.status ?? 'loading').join(',');
  const fredPending = fredState.split(',').includes('loading');

  // The grid's FRED columns. They only change when a FRED series, its role or
  // its data does, so typing in a card doesn't re-render the grid.
  const fredColumnsKey = JSON.stringify([frequency, fredState, fredSpecs.map((s) => [s.key, s.name, s.fredId, s.role])]);
  const fredColumns = useMemo<FredGridColumn[]>(() => fredSpecs.map((s) => {
    const e = fredEntry(s.fredId);
    const base = { key: s.key, name: s.name, fredId: s.fredId.trim().toUpperCase(), role: s.role };
    if (e?.status === 'error') return { ...base, status: 'error', error: e.error, retryable: e.retryable };
    if (e?.status !== 'ok') return { ...base, status: 'loading' };
    const { data } = e;
    let start: number | null = null;
    try { start = parsePeriod(data.start, frequency); } catch { /* shown as an error below */ }
    return { ...base, status: start === null ? 'error' : 'ok', error: start === null ? `Unexpected start date ${data.start}` : undefined,
             title: `${data.info.title} (${data.info.units}), ${data.start} onwards`,
             data: start === null ? undefined : { key: s.key, start, values: data.values } };
    // fredColumnsKey captures every input that matters
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }), [fredColumnsKey]);

  // The grid gets actions that never change and a roles object that only
  // changes when a role does. The actions read the latest state through this
  // ref, refreshed after every render (they only run on user actions).
  const latest = useRef({ specs, table, setSpecs, setState, setTable });
  useLayoutEffect(() => {
    latest.current = { specs, table, setSpecs, setState, setTable };
  });
  const rolesKey = JSON.stringify(columnRoles(specs, table));
  const roles = useMemo(() => JSON.parse(rolesKey) as Record<string, ColumnRole>, [rolesKey]);
  const actions = useMemo<GridActions>(() => ({
    onTableChange: (next) => latest.current.setTable(next),
    onError: (message) => setParseError(message),
    onRole: (column, role) => latest.current.setSpecs(setColumnRole(latest.current.specs, column, role)),
    onRename: (column, to) => {
      const { specs: cur, table: t, setState: set } = latest.current;
      if (!t) return null;
      const out = renameColumn(t, cur, column, to);
      if ('error' in out) return out.error;
      set({ table: out.table, specs: out.specs });
      return null;
    },
    onDelete: (column) => {
      const { specs: cur, table: t, setSpecs: set } = latest.current;
      if (!t) return;
      const names = t.names.filter((c) => c !== column);
      const next = names.length
        ? { ...t, names, columns: Object.fromEntries(names.map((c) => [c, t.columns[c]])) } : null;
      // Only this column's series goes; the other columns keep their roles.
      set(cur.filter((s) => !(s.source === 'upload' && s.column === column)), { table: next });
    },
    onFredRole: (key, role) => {
      const { specs: cur, setSpecs: set } = latest.current;
      set(cur.map((s) => (s.key === key ? { ...s, role } : s)));
    },
    onFredRename: (key, to) => {
      const { specs: cur, table: t, setState: set } = latest.current;
      const problem = nameProblem(to, t, cur, key);
      if (problem) return problem;
      set({ specs: cur.map((s) => (s.key === key ? { ...s, name: to.trim() } : s)) });
      return null;
    },
    onFredDelete: (key) => {
      const { specs: cur, setSpecs: set } = latest.current;
      set(cur.filter((s) => s.key !== key));
    },
  }), []);
  const ordered = useMemo(() => orderedSpecs(specs, table), [specs, table]);

  /** A new, empty column at the right: paste or type its values, then give it a
   * role. With only FRED series so far, the new column gets their dates. */
  const fredDates = useMemo(() => gridRows(null, fredColumns.flatMap((f) => (f.data ? [f.data] : [])), frequency)
    .map((r) => r.date), [fredColumns, frequency]);
  const canAddColumn = !!table || fredDates.length > 0;
  const addColumn = () => {
    const base: Table = table ?? { dateColumn: 'date', dates: fredDates, names: [], columns: {} };
    let name = 'New series';
    for (let i = 2; nameProblem(name, base, specs, null); i += 1) name = `New series ${i}`;
    setState({ table: { ...base, names: [...base.names, name], columns: { ...base.columns, [name]: base.dates.map(() => null) } } });
    setView('input');
  };

  const saveFred = (choice: FredChoice) => {
    setSpecs([...specs, { ...newSpec('fred', choice.name, '', choice.role), fredId: choice.fredId }]);
    setFredOpen(false);
    setView('input');
  };

  const loadExample = async (kind: typeof NZ_LINEAR) => {
    try {
      const resp = await fetch(NZ_EXAMPLE.url);
      if (!resp.ok) throw new Error('Could not load the example data.');
      const example = parseTable(await resp.text());
      const fresh = example.names.flatMap((c) => {
        const role = kind.roles[c] ?? 'unused';
        return role === 'unused' ? [] : [{
          ...newSpec('upload', c, c, role), units: NZ_EXAMPLE.units[c] ?? '', impactSign: NZ_EXAMPLE.signs[c] ?? 0,
        }];
      });
      const keyOf = (name: string) => fresh.find((s) => s.name === name)?.key ?? '';
      setState({ frequency: 'q', table: example, specs: fresh, proxiedKey: keyOf(NZ_EXAMPLE.proxied) || null,
                 outliers: NZ_EXAMPLE.outliers.map((o) => ({ period: o.period, responses: o.responses.map(keyOf) })) });
      setOptions(kind.options);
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
      setTable(parseTable(await file.text()), true);
      setParseError(null);
    } catch (e) {
      setParseError((e as Error).message);
    }
  };

  // The empty table's buttons and file drop, stable like the grid actions.
  const starters = useRef({ loadExample, onFile });
  useLayoutEffect(() => { starters.current = { loadExample, onFile }; });
  const onDroppedFile = useCallback((f: File) => { void starters.current.onFile(f); }, []);
  const startButtons = useMemo(() => (
    <Stack direction={{ xs: 'column', sm: 'row' }} spacing={1.5} sx={{ justifyContent: 'center' }}>
      <Button variant="contained" disableElevation startIcon={<UploadFileIcon />} onClick={() => fileRef.current?.click()}>
        Upload CSV
      </Button>
      <Button variant="outlined" onClick={() => { void starters.current.loadExample(NZ_LINEAR); }}>Load the NZ example</Button>
      <Button variant="outlined" onClick={() => { void starters.current.loadExample(NZ_REGIMES); }}>
        Load the NZ state-dependent example
      </Button>
      <Button startIcon={<PublicIcon />} onClick={() => setFredOpen(true)}>Start from FRED</Button>
    </Stack>
  ), []);

  // Check the dates as soon as data arrives (not only once the roles are
  // complete), with the same rules the model uses.
  const dateError = useMemo(() => {
    if (!table) return null;
    try {
      seriesFromColumn(table.dates, table.dates.map((d) => (d.trim() ? 0 : null)), frequency, 'Your dates');
      return null;
    } catch (e) {
      return (e as Error).message;
    }
  }, [table, frequency]);

  const problems = roleProblems(specs, proxiedKey);
  const blocked = problems.length > 0;
  const transition = specs.find((s) => s.role === 'transition');

  // Everything else (transforms, alignment, sample) is recomputed here on
  // every change, so there is no load step.
  const assembled = useMemo<{ dataset: Dataset | null; error: string | null }>(() => {
    if (!specs.length || blocked || fredPending || fredState.includes('error')) return { dataset: null, error: null };
    try {
      return { dataset: assembleDataset(frequency, specs, table, (id) => {
        const e = fredEntry(id);
        return e?.status === 'ok' ? e.data : undefined;
      }), error: null };
    } catch (e) {
      return { dataset: null, error: (e as Error).message };
    }
    // fredState captures every change in the fetched series
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [frequency, specs, table, blocked, fredState]);

  useEffect(() => {
    const ds = assembled.dataset;
    if (ds === dataset) return;
    if (!ds) { setState({ dataset: null }); return; }
    const keep = (p: string) => state.sampleChosen && ds.periods.includes(p);
    setState({
      dataset: ds,
      sampleStart: keep(state.sampleStart) ? state.sampleStart : ds.periods[0],
      sampleEnd: keep(state.sampleEnd) ? state.sampleEnd : ds.periods[ds.periods.length - 1],
    });
    // Only react to a newly assembled dataset
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [assembled.dataset]);

  const hasData = !!table || fredSpecs.length > 0;
  // Rows the model leaves out (FRED dates beyond your data, unused or partly empty columns)
  const tableRows = useMemo(() => gridRows(table, fredColumns.flatMap((f) => (f.data ? [f.data] : [])), frequency).length,
                            [table, fredColumns, frequency]);
  // The chosen Start/End (the pickers keep them in order), or the whole common span
  const i0 = dataset ? Math.max(0, dataset.periods.indexOf(state.sampleStart)) : 0;
  const i1 = dataset ? dataset.periods.indexOf(state.sampleEnd) : -1;
  const used = dataset && i1 >= i0 ? i1 - i0 + 1 : dataset?.periods.length ?? 0;
  const narrowed = !!dataset && used < dataset.periods.length;
  const periods = (k: number) => `${k} period${k === 1 ? '' : 's'}`;
  const status = dataset
    ? (narrowed
      ? `The model uses ${periods(used)}, ${state.sampleStart}–${state.sampleEnd}, out of `
        + `${dataset.periods.length} (${dataset.available.start}–${dataset.available.end}) where every series in it has values.`
      : `The model uses ${periods(dataset.periods.length)}, ${dataset.available.start}–${dataset.available.end}: `
        + 'the dates where every series in it has values.')
      + (tableRows > used ? ' The other rows are shown for reference.' : '')
    : fredPending && fredSpecs.length
      ? 'Fetching FRED series…'
      : dateError ?? assembled.error
        ? 'These series can\'t be combined yet: see the message below.'
        : hasData
        ? `Choose a role for each series in the table: 1 shock, 1 to ${MAX_RESPONSES} responses, up to ${MAX_CONTROLS} `
          + 'controls, and optionally a transition variable for the state-dependent model.'
        : 'Your own series, FRED series, or both, in one table.';

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ alignItems: { sm: 'center' } }}>
          <FormControl size="small" sx={{ minWidth: 180 }}>
            <InputLabel id="frequency-label">Frequency</InputLabel>
            <Select label="Frequency" labelId="frequency-label" value={frequency}
                    onChange={(e) => setState({ frequency: e.target.value as Frequency })}>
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

      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 }, scrollMarginTop: 16 }}>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ mb: 1.5, alignItems: { sm: 'center' } }}>
          <Box sx={{ flexGrow: 1 }}>
            <Typography variant="subtitle1">Data</Typography>
            <Typography variant="body2" color="text.secondary">{status}</Typography>
          </Box>
          {dataset && (
            <Stack direction="row" spacing={1}>
              {/* Each picker only offers periods on its side of the other, so Start never passes End */}
              <PeriodSelect label="Start" value={state.sampleStart}
                            periods={dataset.periods.slice(0, dataset.periods.indexOf(state.sampleEnd) + 1 || undefined)}
                            onChange={(v) => setState({ sampleStart: v, sampleChosen: true })} />
              <PeriodSelect label="End" value={state.sampleEnd}
                            periods={dataset.periods.slice(Math.max(0, dataset.periods.indexOf(state.sampleStart)))}
                            onChange={(v) => setState({ sampleEnd: v, sampleChosen: true })} />
            </Stack>
          )}
        </Stack>
        <Tabs value={view} onChange={(_, v) => setView(v)} variant="scrollable"
              sx={{ mb: 2.5, borderBottom: 1, borderColor: 'divider' }}>
          <Tab value="input" label="Your data" />
          <Tab value="model" label="Post-transform data" />
        </Tabs>
        <FadeIn id={view === 'model' ? `model-${dataset ? modelView : 'waiting'}` : 'input'}>
        {view === 'model' && !dataset ? (
          <Alert severity="info">
            Nothing to show yet: {!hasData ? 'add some data first.' : assembled.error ?? problems[0] ?? 'fetching FRED series…'}
            {' '}This tab shows each series as the estimation receives it: after the transforms chosen below (log,
            differencing, scaling), on the dates they all share.
          </Alert>
        ) : view === 'input' ? (
          <Stack spacing={1.5}>
            <input ref={fileRef} type="file" accept=".csv,.tsv,.txt,.xlsx,.xls" hidden
                   onChange={(e) => { void onFile(e.target.files?.[0]); e.target.value = ''; }} />
            {hasData && (
              <Stack direction="row" useFlexGap sx={{ alignItems: 'center', flexWrap: 'wrap', columnGap: 2, rowGap: 1.5 }}>
                <Typography variant="body2" color="text.secondary" sx={{ flexGrow: 1 }}>
                  One column per series. Click a name to rename it, choose its role underneath, and use the bin to delete
                  it. Paste (Ctrl+V / ⌘V) or type into your own columns; grey columns come from FRED.
                </Typography>
                <Stack direction="row" spacing={1} sx={{ flexShrink: 0 }}>
                  {!table && (
                    <Button size="small" startIcon={<UploadFileIcon />} onClick={() => fileRef.current?.click()}>
                      Upload CSV
                    </Button>
                  )}
                  <Button size="small" onClick={() => {
                    setState({ table: null, specs: [], proxiedKey: null, sampleChosen: false, outliers: [] });
                    setOptions({ identification: 'raw' });
                    setParseError(null);
                  }}>
                    Clear all data
                  </Button>
                  <Button size="small" variant="contained" disableElevation startIcon={<AddIcon />} endIcon={<ArrowDropDownIcon />}
                          aria-haspopup="menu" onClick={(e) => setAddMenu(e.currentTarget)}>
                    Add series
                  </Button>
                </Stack>
                <Menu anchorEl={addMenu} open={!!addMenu} onClose={() => setAddMenu(null)}
                      anchorOrigin={{ vertical: 'bottom', horizontal: 'right' }} transformOrigin={{ vertical: 'top', horizontal: 'right' }}>
                  <MenuItem disabled={!canAddColumn} onClick={() => { setAddMenu(null); addColumn(); }}>
                    <ListItemIcon><ViewColumnOutlinedIcon fontSize="small" /></ListItemIcon>
                    <ListItemText primary="Empty column" secondary="Paste or type its values" />
                  </MenuItem>
                  <MenuItem onClick={() => { setAddMenu(null); setFredOpen(true); }}>
                    <ListItemIcon><PublicIcon fontSize="small" /></ListItemIcon>
                    <ListItemText primary="From FRED…" secondary="By series ID, e.g. GDPC1" />
                  </MenuItem>
                </Menu>
              </Stack>
            )}
            {fredColumns.map((f) => (f.status === 'error'
              ? <Alert key={`fred-${f.key}`} severity="error"
                       action={f.retryable ? <Button color="inherit" size="small" onClick={fredEntry.retry}>Try again</Button> : undefined}>
                  FRED series {f.fredId} ('{f.name}'): {f.error}
                </Alert>
              : null))}
            {(dateError ?? assembled.error) && <Alert severity="error">{dateError ?? assembled.error}</Alert>}
            {/* A gap shortens the sample, so say so next to the data (the other notes are on the next tab) */}
            {dataset?.warnings.filter((w) => w.startsWith(GAP_NOTE)).map((w) => <Alert key={w} severity="warning">{w}</Alert>)}
            {parseError && <Alert severity="error" onClose={() => setParseError(null)}>{parseError}</Alert>}
            <LoadBoundary what="The data table">
              <Suspense fallback={<Skeleton variant="rounded" height={hasData ? 440 : 120} />}>
                <InputGrid table={table} fred={fredColumns} frequency={frequency} roles={roles} actions={actions}
                           onFile={onDroppedFile} start={startButtons} />
              </Suspense>
            </LoadBoundary>
          </Stack>
        ) : dataset && (
          <Stack spacing={1.5}>
            <ToggleButtonGroup size="small" exclusive value={modelView} aria-label="Show the post-transform data as"
                               onChange={(_, v) => { if (v) setModelView(v); }}>
              <ToggleButton value="table">Table</ToggleButton>
              <ToggleButton value="charts">Charts</ToggleButton>
            </ToggleButtonGroup>
            {dataset.warnings.map((w) => <Alert key={w} severity="info">{w}</Alert>)}
            {modelView === 'charts'
              ? <PreviewPlots dataset={dataset} start={state.sampleStart} end={state.sampleEnd} />
              : (
                <LoadBoundary what="The table">
                  <Suspense fallback={<Skeleton variant="rounded" height={480} />}>
                    <DataTable dataset={dataset} start={state.sampleStart} end={state.sampleEnd} />
                  </Suspense>
                </LoadBoundary>
              )}
          </Stack>
        )}
        </FadeIn>
      </Paper>

      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Box sx={{ mb: 2 }}>
          <Typography variant="subtitle1">Series</Typography>
          <Typography variant="body2" color="text.secondary">{roleSummary(specs)}</Typography>
        </Box>
        <Collapse in={specs.length === 0}>
          <Typography variant="body2" color="text.secondary" sx={{ pb: 1 }}>
            Choose roles for your columns or add FRED series in the Data panel above. You need 1 shock series, 1
            to {MAX_RESPONSES} responses and up to {MAX_CONTROLS} block exogenous controls. A transition variable
            (optional) switches to the state-dependent model; of several candidates, one takes the role at a time.
          </Typography>
        </Collapse>
        <AnimatedList>
          {ordered.map((s) => (
            <SeriesCard key={s.key} spec={s} frequency={frequency}
                        proxied={proxiedKey === s.key}
                        onProxied={() => setState({ proxiedKey: proxiedKey === s.key ? null : s.key })}
                        onChange={(patch) => update(s.key, patch)} />
          ))}
        </AnimatedList>
        <Collapse in={specs.length > 0}>
          {proxiedKey ? (
            <Stack direction="row" useFlexGap sx={{ alignItems: 'center', flexWrap: 'wrap', columnGap: 2, rowGap: 1.5 }}>
              <Typography variant="body2" color="text.secondary">
                The shock proxies for {specs.find((s) => s.key === proxiedKey)?.name ?? 'the selected response'}.
              </Typography>
              <Button size="small" onClick={() => setState({ proxiedKey: null })}>
                Use no proxied variable
              </Button>
            </Stack>
          ) : (
            <Alert severity="info">
              No proxied variable: basic LP, with responses to a one-unit change in the shock series. If the shock
              proxies for one of the responses (for example a monetary policy shock for the policy rate), choose
              Proxied on it for unit-normalized responses, LP-IV and the impact prior.
            </Alert>
          )}
        </Collapse>
        <Collapse in={!!transition}>
          <Alert severity="info" icon={false} sx={{ mt: 1.5 }}>
            With a transition variable the tool estimates the <b>state-dependent model</b>: responses in two regimes,
            low and high {transition?.name ?? 'transition variable'}, with a smooth transition between them at a
            threshold that is estimated or imposed (Specification step). Without one, it estimates the linear model.
          </Alert>
        </Collapse>
        <AnimatedList gap={1.5} side="top">
          {problems.length > 0 && specs.length > 0 && (
            <Alert key="problems" severity="warning">{problems.join(' ')}</Alert>
          )}
        </AnimatedList>
      </Paper>

      <FredDialog open={fredOpen} frequency={frequency} onClose={() => setFredOpen(false)} onSave={saveFred}
                  validateName={(n) => nameProblem(n, table, specs, null)} />
    </Stack>
  );
}

function PeriodSelect({ label, value, periods, onChange }: {
  label: string; value: string; periods: string[]; onChange: (v: string) => void;
}) {
  // The label's id ties it to the list, so screen readers announce "Start" with the value
  const labelId = useId();
  return (
    <FormControl size="small" sx={{ minWidth: 130 }}>
      <InputLabel id={labelId}>{label}</InputLabel>
      <Select label={label} labelId={labelId} value={value} onChange={(e) => onChange(e.target.value)}
              MenuProps={{ slotProps: { paper: { sx: { maxHeight: 320 } } } }}>
        {periods.map((p) => <MenuItem key={p} value={p}>{p}</MenuItem>)}
      </Select>
    </FormControl>
  );
}

function roleSummary(specs: SeriesSpec[]): string {
  if (!specs.length) return `1 shock, 1 to ${MAX_RESPONSES} responses, up to ${MAX_CONTROLS} controls.`;
  const n = (r: Role) => specs.filter((s) => s.role === r).length;
  const plural = (k: number, word: string) => `${k} ${word}${k === 1 ? '' : 's'}`;
  const parts = [plural(n('shock'), 'shock'), plural(n('response'), 'response'), plural(n('control'), 'control')];
  if (n('transition')) parts.push('transition variable');
  return parts.join(' · ');
}

/** One series in the model: what it is (name, role and source, all set in the
 * data table) on the first line, how it enters the model (transform, units,
 * impact sign, proxied) on the second. */
function SeriesCard({ spec, frequency, proxied, onProxied, onChange }: {
  spec: SeriesSpec; frequency: Frequency; proxied: boolean;
  onProxied: () => void; onChange: (patch: Partial<SeriesSpec>) => void;
}) {
  const isResponse = spec.role === 'response';
  const { transform } = spec;
  const setTransform = (patch: Partial<Transform>) => onChange({ transform: { ...transform, ...patch } });
  return (
    <Box sx={{
      border: 1, borderColor: 'divider', borderLeft: 4, borderLeftColor: ROLE_COLOR[spec.role], borderRadius: 2,
      p: 2, transition: 'border-color 200ms',
    }}>
      <Tooltip title="Rename it, change its role or delete it in the data table above" placement="top-start">
        <Box sx={{ display: 'flex', alignItems: 'center', gap: 2, flexWrap: 'wrap', minWidth: 0 }}>
          <Typography variant="subtitle1" component="div" sx={{ fontWeight: 600, overflow: 'hidden',
                                                                textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>
            {spec.name || spec.fredId || spec.column}
          </Typography>
          <Typography variant="body2" component="div" sx={{ display: 'flex', alignItems: 'center', gap: 0.75 }}>
            <RoleDot role={spec.role} />{ROLE_TEXT[spec.role]}
          </Typography>
          <Typography variant="body2" color="text.secondary" component="div"
                      sx={{ display: 'flex', alignItems: 'center', gap: 0.75, minWidth: 0 }}>
            {spec.source === 'fred' ? <PublicIcon fontSize="small" /> : <TableChartOutlinedIcon fontSize="small" />}
            <Box component="span" sx={{ overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>
              {sourceLabel(spec)}
            </Box>
          </Typography>
        </Box>
      </Tooltip>

      <Box sx={{ display: 'flex', flexWrap: 'wrap', columnGap: 2, rowGap: 2, mt: 2, alignItems: 'center' }}>
        <FormControlLabel label="Log" sx={{ mr: 0 }} control={
          <Checkbox size="small" checked={transform.take_log}
                    onChange={(e) => setTransform({ take_log: e.target.checked })} />} />
        <TextField size="small" select label="Differencing" value={transform.d_code} sx={{ width: 190 }}
                   onChange={(e) => setTransform({ d_code: e.target.value as Transform['d_code'] })}>
          <MenuItem value="nd">None</MenuItem>
          <MenuItem value="d1">1-period difference</MenuItem>
          {frequency === 'q' && <MenuItem value="d4">4-period difference</MenuItem>}
          {frequency === 'm' && <MenuItem value="d12">12-period difference</MenuItem>}
        </TextField>
        <TextField size="small" select label="Scaling" value={transform.p_code} sx={{ width: 190 }}
                   onChange={(e) => setTransform({ p_code: e.target.value as Transform['p_code'] })}>
          <MenuItem value="np">None</MenuItem>
          <MenuItem value="p1">× 100</MenuItem>
          {frequency === 'q' && <MenuItem value="p4">× 400 (annualized)</MenuItem>}
          {frequency === 'm' && <MenuItem value="p12">× 1200 (annualized)</MenuItem>}
        </TextField>
        <TextField size="small" label="Units" value={spec.units} placeholder="e.g. ppts" sx={{ width: 120 }}
                   onChange={(e) => onChange({ units: e.target.value })} slotProps={{ htmlInput: { maxLength: 40 } }} />
        {isResponse && (
          <Box sx={{ display: 'flex', gap: 2, alignItems: 'center' }}>
            <Tooltip placement="top" title="Impact sign restriction on the response to a positive shock (reversed automatically for the negative shock under sign asymmetry).">
              <TextField size="small" select label="Impact sign" value={spec.impactSign} sx={{ width: 150 }}
                         onChange={(e) => onChange({ impactSign: Number(e.target.value) as ImpactSign })}>
                <MenuItem value={0}>None</MenuItem>
                <MenuItem value={1}>Positive</MenuItem>
                <MenuItem value={-1}>Negative</MenuItem>
              </TextField>
            </Tooltip>
            <Tooltip placement="top" title="The variable the shock series proxies for (e.g. the policy rate for a monetary policy shock). Needed for unit normalization, LP-IV and the impact prior. Click again to deselect.">
              <FormControlLabel label="Proxied" sx={{ mr: 0 }}
                                control={<Radio checked={proxied} onClick={onProxied}
                                                slotProps={{ input: { 'aria-label': `${spec.name} is the proxied variable` } }} />} />
            </Tooltip>
          </Box>
        )}
      </Box>
    </Box>
  );
}
