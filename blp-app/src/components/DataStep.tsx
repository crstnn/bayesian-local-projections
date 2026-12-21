import AddIcon from '@mui/icons-material/Add';
import ArrowDropDownIcon from '@mui/icons-material/ArrowDropDown';
import PublicIcon from '@mui/icons-material/Public';
import UploadFileIcon from '@mui/icons-material/UploadFile';
import ViewColumnOutlinedIcon from '@mui/icons-material/ViewColumnOutlined';
import {
  Alert, Box, Button, Collapse, FormControl, InputLabel, ListItemIcon, ListItemText, Menu, MenuItem, Paper, Select,
  Skeleton, Stack, Tab, Tabs, ToggleButton, ToggleButtonGroup, Typography,
} from '@mui/material';
import { Suspense, useCallback, useEffect, useLayoutEffect, useMemo, useRef, useState } from 'react';
import { assembleDataset, GAP_NOTE, seriesFromColumn } from '../model/assemble';
import { parseTable, type Table } from '../model/csv';
import { dataStatusText } from '../model/dataStatus';
import { NZ_EXAMPLE_URL, NZ_LINEAR, NZ_REGIMES, nzExampleSeries, type Example } from '../model/examples';
import { gridRows, tablePeriod } from '../model/gridRows';
import { MAX_CONTROLS, MAX_RESPONSES } from '../model/options';
import type { Outlier } from '../model/outliers';
import { sampleRange } from '../model/periods';
import {
  addEmptyColumn, columnRoles, nameProblem, newSpec, orderedSpecs, removeColumn, renameColumn, roleProblems,
  roleSummary, setColumnRole, syncSpecsToTable, type ColumnRole,
} from '../model/sources';
import type { Dataset, Frequency, ModelOptions, SeriesSpec } from '../types';
import FredDialog, { type FredChoice } from './FredDialog';
import type { FredGridColumn, GridActions } from './InputGrid';
import { LoadBoundary, lazyWithRetry } from './LoadBoundary';
import EmptyDropZone from './EmptyDropZone';
import { AnimatedList, FadeIn } from './Motion';
import PeriodSelect from './PeriodSelect';
import PreviewPlots from './PreviewPlots';
import SeriesCard from './SeriesCard';
import { useFredSeries, type FredEntry } from './useFred';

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

export default function DataStep({ state, setState, setOptions }: {
  state: DataState; setState: (patch: Partial<DataState>) => void;
  /** Loading an example or a file sets the options that go with it (response scale, ...). */
  setOptions: (patch: Partial<ModelOptions>) => void;
}) {
  const [parseError, setParseError] = useState<string | null>(null);
  const [dataTab, setDataTab] = useState<'input' | 'model'>('input');
  const [postTransformView, setPostTransformView] = useState<'table' | 'charts'>('table');
  const [addMenuAnchor, setAddMenuAnchor] = useState<HTMLElement | null>(null);
  const [fredOpen, setFredOpen] = useState(false);
  const fileRef = useRef<HTMLInputElement>(null);
  const { frequency, table, specs, proxiedKey, dataset } = state;

  /** New series list. There is no proxied variable until one is chosen (basic
   * LP, the most common application; the NZ example chooses the OCR), and a
   * chosen one stays while it is still a response. */
  const setSpecs = (next: SeriesSpec[], extra: Partial<DataState> = {}) => {
    const stillProxied = next.some((spec) => spec.key === proxiedKey && spec.role === 'response');
    setState({ ...extra, specs: next, proxiedKey: stillProxied ? proxiedKey : null });
    setParseError(null);  // an earlier paste or upload error no longer applies
  };
  const updateSpec = (key: string, patch: Partial<SeriesSpec>) => {
    const next = specs.map((spec) => (spec.key === key ? { ...spec, ...patch } : spec));
    if ('role' in patch) setSpecs(next);  // a change of role can end the proxied choice
    else setState({ specs: next });
  };

  const setTable = (next: Table, replacesAllData = !table) => {
    // A first paste gives every column a default role (the first column is the
    // shock); later pastes keep the roles of the columns that are still there.
    // New data starts unnormalized, over its full sample and without the example's outlier dates.
    const freshStart = { table: next, outliers: [], sampleChosen: false };
    setSpecs(syncSpecsToTable(specs, next, replacesAllData), replacesAllData ? freshStart : { table: next });
    if (replacesAllData) setOptions(OPTIONS_FOR_NEW_DATA);
    setDataTab('input');
  };

  // FRED series are fetched once (shared with the Add FRED series dialog).
  const fredSpecs = specs.filter((spec) => spec.source === 'fred');
  const fredEntry = useFredSeries(fredSpecs.map((spec) => spec.fredId), frequency);
  const fredStatuses = fredSpecs.map((spec) => fredEntry(spec.fredId)?.status ?? 'loading');
  const fredStatusKey = fredStatuses.join(',');  // changes when any series' fetch does: for the memos below
  const fredPending = fredStatuses.includes('loading');
  const fredFailed = fredStatuses.includes('error');

  // The grid's FRED columns. They only change when a FRED series, its role or
  // its data does, so typing in a card doesn't re-render the grid.
  const fredColumnsKey = JSON.stringify(
    [frequency, fredStatusKey, fredSpecs.map((spec) => [spec.key, spec.name, spec.fredId, spec.role])]);
  const fredColumns = useMemo<FredGridColumn[]>(
    () => fredSpecs.map((spec) => fredGridColumn(spec, fredEntry(spec.fredId), frequency)),
    // fredColumnsKey captures every input that matters
    // eslint-disable-next-line react-hooks/exhaustive-deps
    [fredColumnsKey]);
  const fredData = useMemo(() => fredColumns.flatMap((column) => (column.data ? [column.data] : [])), [fredColumns]);

  // The grid gets actions that never change and a roles object that only
  // changes when a role does. The actions read the latest state through this
  // ref, refreshed after every render (they only run on user actions).
  const latestRef = useRef({ specs, table, setSpecs, setState, setTable });
  useLayoutEffect(() => {
    latestRef.current = { specs, table, setSpecs, setState, setTable };
  });
  const rolesKey = JSON.stringify(columnRoles(specs, table));
  const roles = useMemo(() => JSON.parse(rolesKey) as Record<string, ColumnRole>, [rolesKey]);
  const actions = useMemo<GridActions>(() => ({
    onTableChange: (next) => latestRef.current.setTable(next),
    onError: (message) => setParseError(message),
    onRole: (column, role) => {
      const { specs, setSpecs } = latestRef.current;
      setSpecs(setColumnRole(specs, column, role));
    },
    onRename: (column, newName) => {
      const { specs, table, setState } = latestRef.current;
      if (!table) return null;
      const renamed = renameColumn(table, specs, column, newName);
      if ('error' in renamed) return renamed.error;
      setState({ table: renamed.table, specs: renamed.specs });
      return null;
    },
    onDelete: (column) => {
      const { specs, table, setSpecs } = latestRef.current;
      if (!table) return;
      const remaining = removeColumn(table, specs, column);
      setSpecs(remaining.specs, { table: remaining.table });
    },
    onFredRole: (key, role) => {
      const { specs, setSpecs } = latestRef.current;
      setSpecs(specs.map((spec) => (spec.key === key ? { ...spec, role } : spec)));
    },
    onFredRename: (key, newName) => {
      const { specs, table, setState } = latestRef.current;
      const problem = nameProblem(newName, table, specs, key);
      if (problem) return problem;
      setState({ specs: specs.map((spec) => (spec.key === key ? { ...spec, name: newName.trim() } : spec)) });
      return null;
    },
    onFredDelete: (key) => {
      const { specs, setSpecs } = latestRef.current;
      setSpecs(specs.filter((spec) => spec.key !== key));
    },
  }), []);
  const ordered = useMemo(() => orderedSpecs(specs, table), [specs, table]);

  /** A new, empty column at the right: paste or type its values, then give it a
   * role. With only FRED series so far, the new column gets their dates. */
  const fredDates = useMemo(() => gridRows(null, fredData, frequency).map((row) => row.date), [fredData, frequency]);
  const canAddColumn = !!table || fredDates.length > 0;
  const addColumn = () => {
    setState({ table: addEmptyColumn(table, fredDates, specs) });
    setDataTab('input');
  };

  const saveFred = (choice: FredChoice) => {
    setSpecs([...specs, { ...newSpec('fred', choice.name, '', choice.role), fredId: choice.fredId }]);
    setFredOpen(false);
    setDataTab('input');
  };

  const loadExample = async (example: Example) => {
    try {
      const response = await fetch(NZ_EXAMPLE_URL);
      if (!response.ok) throw new Error('Could not load the example data.');
      const exampleTable = parseTable(await response.text());
      setState({ frequency: 'q', table: exampleTable, sampleChosen: false, ...nzExampleSeries(example, exampleTable) });
      setOptions(example.options);
      setParseError(null);
      setDataTab('input');
    } catch (error) {
      setParseError((error as Error).message);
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
    } catch (error) {
      setParseError((error as Error).message);
    }
  };

  // The empty table's buttons and file drop, stable like the grid actions.
  const startActionsRef = useRef({ loadExample, onFile });
  useLayoutEffect(() => { startActionsRef.current = { loadExample, onFile }; });
  const onDroppedFile = useCallback((file: File) => { void startActionsRef.current.onFile(file); }, []);
  const startButtons = useMemo(() => (
    <Stack direction={{ xs: 'column', sm: 'row' }} spacing={1.5} sx={{ justifyContent: 'center' }}>
      <Button variant="contained" disableElevation startIcon={<UploadFileIcon />} onClick={() => fileRef.current?.click()}>
        Upload CSV
      </Button>
      <Button variant="outlined" onClick={() => { void startActionsRef.current.loadExample(NZ_LINEAR); }}>
        Load the NZ linear example
      </Button>
      <Button variant="outlined" onClick={() => { void startActionsRef.current.loadExample(NZ_REGIMES); }}>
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
      const anyValueWhereDated = table.dates.map((date) => (date.trim() ? 0 : null));
      seriesFromColumn(table.dates, anyValueWhereDated, frequency, 'Your dates');
      return null;
    } catch (error) {
      return (error as Error).message;
    }
  }, [table, frequency]);

  const problems = roleProblems(specs, proxiedKey);
  const blocked = problems.length > 0;
  const transition = specs.find((spec) => spec.role === 'transition');

  // Everything else (transforms, alignment, sample) is recomputed here on
  // every change, so there is no load step.
  const assembled = useMemo<{ dataset: Dataset | null; error: string | null }>(() => {
    if (!specs.length || blocked || fredPending || fredFailed) return { dataset: null, error: null };
    const fetchedSeries = (fredId: string) => {
      const entry = fredEntry(fredId);
      return entry?.status === 'ok' ? entry.data : undefined;
    };
    try {
      return { dataset: assembleDataset(frequency, specs, table, fetchedSeries), error: null };
    } catch (error) {
      return { dataset: null, error: (error as Error).message };
    }
    // fredStatusKey captures every change in the fetched series
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [frequency, specs, table, blocked, fredStatusKey]);

  useEffect(() => {
    const assembledDataset = assembled.dataset;
    if (assembledDataset === dataset) return;
    if (!assembledDataset) {
      setState({ dataset: null });
      return;
    }
    const { periods } = assembledDataset;
    const stillChosen = (period: string) => state.sampleChosen && periods.includes(period);
    setState({
      dataset: assembledDataset,
      sampleStart: stillChosen(state.sampleStart) ? state.sampleStart : periods[0],
      sampleEnd: stillChosen(state.sampleEnd) ? state.sampleEnd : periods[periods.length - 1],
    });
    // Only react to a newly assembled dataset
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [assembled.dataset]);

  const hasData = !!table || fredSpecs.length > 0;
  // Rows the model leaves out (FRED dates beyond your data, unused or partly empty columns)
  const tableRowCount = useMemo(() => gridRows(table, fredData, frequency).length, [table, fredData, frequency]);
  const combineError = dateError ?? assembled.error;
  const status = dataStatusText({
    dataset,
    sampleStart: state.sampleStart,
    sampleEnd: state.sampleEnd,
    tableRowCount,
    fetchingFred: fredPending && fredSpecs.length > 0,
    hasError: !!combineError,
    hasData,
  });
  // Each picker only offers periods on its side of the other, so Start never passes End
  const sample = dataset ? sampleRange(dataset.periods, state.sampleStart, state.sampleEnd) : null;
  const startChoices = dataset && sample ? dataset.periods.slice(0, sample.last + 1) : dataset?.periods ?? [];
  const endChoices = dataset && sample ? dataset.periods.slice(sample.first) : dataset?.periods ?? [];
  const clearAllData = () => {
    setState({ table: null, specs: [], proxiedKey: null, sampleChosen: false, outliers: [] });
    setOptions(OPTIONS_FOR_NEW_DATA);
    setParseError(null);
  };

  return (
    <Stack spacing={3}>
      <Paper variant="outlined" sx={{ p: { xs: 2, sm: 3 } }}>
        <Stack direction={{ xs: 'column', sm: 'row' }} spacing={2} sx={{ alignItems: { sm: 'center' } }}>
          <FormControl size="small" sx={{ minWidth: 180 }}>
            <InputLabel id="frequency-label">Frequency</InputLabel>
            <Select label="Frequency" labelId="frequency-label" value={frequency}
                    onChange={(event) => setState({ frequency: event.target.value as Frequency })}>
              <MenuItem value="q">Quarterly</MenuItem>
              <MenuItem value="m">Monthly</MenuItem>
            </Select>
          </FormControl>
          <Typography variant="body2" color="text.secondary">
            All series must share this frequency. FRED series are averaged to it. Transforms (log, differencing,
            scaling) are chosen for each series below.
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
              <PeriodSelect label="Start" value={state.sampleStart} periods={startChoices}
                            onChange={(period) => setState({ sampleStart: period, sampleChosen: true })} />
              <PeriodSelect label="End" value={state.sampleEnd} periods={endChoices}
                            onChange={(period) => setState({ sampleEnd: period, sampleChosen: true })} />
            </Stack>
          )}
        </Stack>
        <Tabs value={dataTab} onChange={(_, tab) => setDataTab(tab)} variant="scrollable"
              sx={{ mb: 2.5, borderBottom: 1, borderColor: 'divider' }}>
          <Tab value="input" label="Your data" />
          <Tab value="model" label="Post-transform data" />
        </Tabs>
        <FadeIn id={dataTab === 'model' ? `model-${dataset ? postTransformView : 'waiting'}` : 'input'}>
        {dataTab === 'model' && !dataset ? (
          <Alert severity="info">
            Nothing to show yet: {!hasData ? 'add some data first.' : assembled.error ?? problems[0] ?? 'fetching FRED series…'}
            {' '}This tab shows each series as the estimation receives it: after the transforms chosen below (log,
            differencing, scaling), on the dates they all share.
          </Alert>
        ) : dataTab === 'input' ? (
          <Stack spacing={1.5}>
            <input ref={fileRef} type="file" accept=".csv,.tsv,.txt,.xlsx,.xls" hidden
                   onChange={(event) => { void onFile(event.target.files?.[0]); event.target.value = ''; }} />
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
                  <Button size="small" onClick={clearAllData}>Clear all data</Button>
                  <Button size="small" variant="contained" disableElevation startIcon={<AddIcon />} endIcon={<ArrowDropDownIcon />}
                          aria-haspopup="menu" onClick={(event) => setAddMenuAnchor(event.currentTarget)}>
                    Add series
                  </Button>
                </Stack>
                <Menu anchorEl={addMenuAnchor} open={!!addMenuAnchor} onClose={() => setAddMenuAnchor(null)}
                      anchorOrigin={{ vertical: 'bottom', horizontal: 'right' }} transformOrigin={{ vertical: 'top', horizontal: 'right' }}>
                  <MenuItem disabled={!canAddColumn} onClick={() => { setAddMenuAnchor(null); addColumn(); }}>
                    <ListItemIcon><ViewColumnOutlinedIcon fontSize="small" /></ListItemIcon>
                    <ListItemText primary="Empty column" secondary="Paste or type its values" />
                  </MenuItem>
                  <MenuItem onClick={() => { setAddMenuAnchor(null); setFredOpen(true); }}>
                    <ListItemIcon><PublicIcon fontSize="small" /></ListItemIcon>
                    <ListItemText primary="From FRED…" secondary="By series ID, e.g. GDPC1" />
                  </MenuItem>
                </Menu>
              </Stack>
            )}
            {fredColumns.filter((column) => column.status === 'error').map((column) => {
              const tryAgain = column.retryable
                ? <Button color="inherit" size="small" onClick={fredEntry.retry}>Try again</Button> : undefined;
              return (
                <Alert key={`fred-${column.key}`} severity="error" action={tryAgain}>
                  FRED series {column.fredId} ('{column.name}'): {column.error}
                </Alert>
              );
            })}
            {combineError && <Alert severity="error">{combineError}</Alert>}
            {/* A gap shortens the sample, so say so next to the data (the other notes are on the next tab) */}
            {dataset?.warnings.filter((warning) => warning.startsWith(GAP_NOTE))
              .map((warning) => <Alert key={warning} severity="warning">{warning}</Alert>)}
            {parseError && <Alert severity="error" onClose={() => setParseError(null)}>{parseError}</Alert>}
            {table || fredColumns.length ? (
              <LoadBoundary what="The data table">
                <Suspense fallback={<Skeleton variant="rounded" height={440} />}>
                  <InputGrid table={table} fred={fredColumns} frequency={frequency} roles={roles} actions={actions} />
                </Suspense>
              </LoadBoundary>
            ) : (
              <EmptyDropZone start={startButtons} onFile={onDroppedFile}
                             onTableChange={actions.onTableChange} onError={actions.onError} />
            )}
          </Stack>
        ) : dataset && (
          <Stack spacing={1.5}>
            <ToggleButtonGroup size="small" exclusive value={postTransformView} aria-label="Show the post-transform data as"
                               onChange={(_, chosen) => { if (chosen) setPostTransformView(chosen); }}>
              <ToggleButton value="table">Table</ToggleButton>
              <ToggleButton value="charts">Charts</ToggleButton>
            </ToggleButtonGroup>
            {dataset.warnings.map((warning) => <Alert key={warning} severity="info">{warning}</Alert>)}
            {postTransformView === 'charts'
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
          {ordered.map((spec) => (
            <SeriesCard key={spec.key} spec={spec} frequency={frequency}
                        proxied={proxiedKey === spec.key}
                        onProxied={() => setState({ proxiedKey: proxiedKey === spec.key ? null : spec.key })}
                        onChange={(patch) => updateSpec(spec.key, patch)} />
          ))}
        </AnimatedList>
        <Collapse in={specs.length > 0}>
          {proxiedKey ? (
            <Stack direction="row" useFlexGap sx={{ alignItems: 'center', flexWrap: 'wrap', columnGap: 2, rowGap: 1.5 }}>
              <Typography variant="body2" color="text.secondary">
                The shock proxies for {specs.find((spec) => spec.key === proxiedKey)?.name ?? 'the selected response'}.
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
                  validateName={(name) => nameProblem(name, table, specs, null)} />
    </Stack>
  );
}

/** New data starts with raw responses: unit normalization needs a proxied variable, chosen afterwards. */
const OPTIONS_FOR_NEW_DATA: Partial<ModelOptions> = { identification: 'raw' };

/** A FRED series as a column of the data grid: loading, failed, or with its data. */
function fredGridColumn(spec: SeriesSpec, entry: FredEntry | undefined, frequency: Frequency): FredGridColumn {
  const column = { key: spec.key, name: spec.name, fredId: spec.fredId.trim().toUpperCase(), role: spec.role };
  if (entry?.status === 'error') {
    return { ...column, status: 'error', error: entry.error, retryable: entry.retryable };
  }
  if (entry?.status !== 'ok') return { ...column, status: 'loading' };
  const { data } = entry;
  const title = `${data.info.title} (${data.info.units}), ${data.start} onwards`;
  const startPeriod = tablePeriod(data.start, frequency);
  if (startPeriod === null) {
    return { ...column, status: 'error', error: `Unexpected start date ${data.start}`, title };
  }
  return { ...column, status: 'ok', title, data: { key: spec.key, start: startPeriod, values: data.values } };
}
