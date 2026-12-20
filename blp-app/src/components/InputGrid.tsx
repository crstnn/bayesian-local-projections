import DeleteOutlineIcon from '@mui/icons-material/DeleteOutlineOutlined';
import EditOutlinedIcon from '@mui/icons-material/EditOutlined';
import ErrorOutlineIcon from '@mui/icons-material/ErrorOutlineOutlined';
import PublicIcon from '@mui/icons-material/Public';
import {
  Box, CircularProgress, IconButton, InputBase, Tooltip, Typography,
} from '@mui/material';
import { alpha, type Theme } from '@mui/material/styles';
import {
  DataGrid, gridFocusCellSelector, useGridApiRef, type GridColDef, type GridValidRowModel,
} from '@mui/x-data-grid';
import { memo, useEffect, useMemo, useRef, useState, type ClipboardEvent, type ReactNode } from 'react';
import type { Table } from '../model/csv';
import { changedRows, DATE_FIELD, hasDateColumn, NEW_COLUMN, pasteIntoTable, setCell, splitClipboard, type Anchor } from '../model/gridPaste';
import {
  addedColumnIndex, dateOf, fredOnlyRanges, fredValue, gridRows, tableRowOf, type FredColumn,
} from '../model/gridRows';
import type { ColumnRole } from '../model/sources';
import type { Frequency, Role } from '../types';
import { FadeIn } from './Motion';
import { ROLE_COLOR, RolePicker } from './RolePicker';

const cellNumberFormat = new Intl.NumberFormat(undefined, { maximumFractionDigits: 10, useGrouping: false });
const FLASH_MS = 1600;
const ROWS_PER_PAGE = 100;  // the MIT data grid's maximum
/** The page that holds a row; the first page when there is no such row. */
const pageOfRow = (rowIndex: number) => (rowIndex > 0 ? Math.floor(rowIndex / ROWS_PER_PAGE) : 0);
/** Wait for the grid to lay out new rows or columns before scrolling to them. */
const AFTER_LAYOUT_MS = 50;

/** A FRED series as a column of the data table. */
export interface FredGridColumn {
  key: string;
  name: string;
  fredId: string;
  role: Role;
  status: 'loading' | 'ok' | 'error';
  error?: string;
  retryable?: boolean;       // the server couldn't be reached, so trying again may work
  title?: string;            // e.g. "Real Gross Domestic Product (Bil. of Chn. 2017 $), from 1947Q1"
  data?: FredColumn;
}

/** What the table can ask the Data step to do. Every action on a series lives
 * in its column header: rename, role and delete. */
export interface GridActions {
  onTableChange: (t: Table) => void;
  onError: (message: string | null) => void;
  onRole: (column: string, role: ColumnRole) => void;
  onRename: (column: string, to: string) => string | null;
  onDelete: (column: string) => void;
  onFredRole: (key: string, role: Role) => void;
  onFredRename: (key: string, to: string) => string | null;
  onFredDelete: (key: string) => void;
}

/** Pasted rows briefly light up. Two identical animations alternate so a
 * second paste over the same rows restarts the highlight. */
const flashKeyframes = (color: string) => ({ from: { backgroundColor: color }, to: { backgroundColor: 'transparent' } });

/** A stripe in each role's colour along the top of its columns. */
function roleStripes(theme: Theme): Record<string, { boxShadow: string }> {
  const palette = (theme.vars ?? theme).palette;
  return Object.fromEntries((['shock', 'response', 'control', 'transition'] as const).map((role) => {
    // ROLE_COLOR is a theme path such as 'primary.main': its first part is the palette entry
    const paletteEntry = ROLE_COLOR[role].split('.')[0] as 'primary';
    return [`& .col-role-${role}`, { boxShadow: `inset 0 3px 0 ${palette[paletteEntry].main}` }];
  }));
}
/** A FRED series' column in the grid is named after the series' key. */
const FRED_FIELD_PREFIX = 'fred:';
const fredField = (key: string) => `${FRED_FIELD_PREFIX}${key}`;
const isFredField = (field: string) => field.startsWith(FRED_FIELD_PREFIX);

/** A series' name in its header (its name everywhere else). Click it, or the
 * pencil, to rename; Enter or leaving the field saves, Escape cancels. */
function HeaderName({ name, label, icon, onRename }: {
  name: string; label: string; icon?: ReactNode; onRename: (to: string) => string | null;
}) {
  const [draft, setDraft] = useState<string | null>(null);
  const [error, setError] = useState<string | null>(null);
  const save = () => {
    if (draft === null) return;
    const problem = onRename(draft);
    if (problem) { setError(problem); return; }
    setDraft(null);
    setError(null);
  };
  if (draft !== null) {
    return (
      <Tooltip open={!!error} title={error ?? ''} arrow placement="top">
        <InputBase autoFocus value={draft} error={!!error} inputProps={{ 'aria-label': `Name of ${label}`, maxLength: 60 }}
                   onChange={(e) => { setDraft(e.target.value); setError(null); }}
                   onBlur={() => { if (error) { setDraft(null); setError(null); } else save(); }}
                   onKeyDown={(e) => {
                     e.stopPropagation();
                     if (e.key === 'Enter') save();
                     if (e.key === 'Escape') { setDraft(null); setError(null); }
                   }}
                   onFocus={(e) => e.target.select()}
                   sx={{ fontSize: 14, fontWeight: 600, width: '100%', px: 0.75, borderRadius: 1, border: 1,
                         borderColor: error ? 'error.main' : 'primary.main', bgcolor: 'background.paper',
                         '& input': { textAlign: 'right', py: 0.25 } }} />
      </Tooltip>
    );
  }
  return (
    <Tooltip title="Rename" placement="top" enterDelay={500}>
      <Box component="button" type="button" onClick={() => setDraft(name)} aria-label={`Rename ${label}`}
           sx={{ all: 'unset', boxSizing: 'border-box', cursor: 'text', display: 'flex', alignItems: 'center',
                 justifyContent: 'flex-end', gap: 0.5, minWidth: 0, flex: 1, px: 0.75, py: 0.25, borderRadius: 1,
                 border: 1, borderColor: 'transparent', fontSize: 14, fontWeight: 600, color: 'text.primary',
                 '&:hover, &:focus-visible': { borderColor: 'divider', bgcolor: 'action.hover' },
                 '&:hover .rename-icon, &:focus-visible .rename-icon': { opacity: 1 } }}>
        {icon}
        <Box component="span" sx={{ overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>{name}</Box>
        <EditOutlinedIcon className="rename-icon" sx={{ fontSize: 15, opacity: 0.45, flexShrink: 0 }} />
      </Box>
    </Tooltip>
  );
}

/** Delete a column (a FRED series: delete it and add another to change it). */
function DeleteButton({ label, onDelete }: { label: string; onDelete: () => void }) {
  return (
    <Tooltip title={`Delete ${label}`} placement="top" enterDelay={300}>
      <IconButton size="small" aria-label={`Delete ${label}`} onClick={onDelete} sx={{ p: 0.25 }}>
        <DeleteOutlineIcon sx={{ fontSize: 18 }} />
      </IconButton>
    </Tooltip>
  );
}

/** Header displayRows shared by pasted and FRED columns: name and delete on top, role below. */
function Header({ children, role }: { children: ReactNode; role: ReactNode }) {
  return (
    // Keep clicks and keys in the header's controls instead of the grid's navigation
    <Box sx={{ lineHeight: 1.2, py: 0.75, overflow: 'hidden', width: '100%', display: 'flex', flexDirection: 'column',
               alignItems: 'stretch', gap: 0.5 }}
         onClick={(e) => e.stopPropagation()} onKeyDown={(e) => e.stopPropagation()} onMouseDown={(e) => e.stopPropagation()}>
      <Box sx={{ display: 'flex', alignItems: 'center', gap: 0.25, minWidth: 0 }}>{children}</Box>
      <Box sx={{ display: 'flex', justifyContent: 'flex-end', pr: 3.75 }}>{role}</Box>
    </Box>
  );
}

/** The data table: your pasted or uploaded columns (editable: paste with
 * Ctrl+V / ⌘V, or double-click a cell) and FRED series (read-only, grey), one
 * column per series. Rows only FRED reaches are added before and after your
 * dates. Memoised: it only re-renders when its own inputs change. */
export default memo(InputGrid);

function InputGrid({ table, fred, frequency, roles, actions, start, onFile }: {
  table: Table | null; fred: FredGridColumn[]; frequency: Frequency;
  roles: Record<string, ColumnRole>; actions: GridActions;
  /** Ways to start, shown while the table is empty (upload, example, FRED). */
  start: ReactNode; onFile: (file: File) => void;
}) {
  const [dragging, setDragging] = useState(false);
  const apiRef = useGridApiRef();
  const [flash, setFlash] = useState<{ rows: Set<number>; generation: number }>({ rows: new Set(), generation: 0 });
  useEffect(() => {
    if (!flash.rows.size) return;
    const timer = setTimeout(() => setFlash((current) => ({ ...current, rows: new Set() })), FLASH_MS);
    return () => clearTimeout(timer);
  }, [flash]);
  const names = useMemo(() => table?.names ?? [], [table]);
  const fredData = useMemo(() => fred.flatMap((f) => (f.data ? [{ ...f.data, key: f.key }] : [])), [fred]);
  const displayRows = useMemo(() => gridRows(table, fredData, frequency), [table, fredData, frequency]);
  const fredOnlyDateRanges = useMemo(() => fredOnlyRanges(displayRows), [displayRows]);

  // FRED series can add many rows before your own dates; open the page where
  // your rows start, on first showing and whenever that changes (paging by
  // hand is kept otherwise).
  const firstOwnRow = displayRows.findIndex((row) => row.tableRow !== null);
  const [page, setPage] = useState(() => pageOfRow(firstOwnRow));
  const [shownFirstOwnRow, setShownFirstOwnRow] = useState(firstOwnRow);
  if (firstOwnRow !== shownFirstOwnRow) {
    setShownFirstOwnRow(firstOwnRow);
    setPage(pageOfRow(firstOwnRow));
  }
  useEffect(() => {
    if (firstOwnRow <= 0) return;
    // After the page's rows are laid out: scroll by whole rows to your first one.
    const timer = setTimeout(() => {
      const row = apiRef.current?.rootElementRef?.current?.querySelector('.MuiDataGrid-row');
      if (row) apiRef.current?.scroll({ top: (firstOwnRow % ROWS_PER_PAGE) * row.getBoundingClientRect().height });
    }, AFTER_LAYOUT_MS);
    return () => clearTimeout(timer);
  }, [firstOwnRow, apiRef]);

  const rows = useMemo<GridValidRowModel[]>(() => displayRows.map((r) => ({
    id: r.id, [DATE_FIELD]: r.date, label: r.label, tableRow: r.tableRow, period: r.period,
    ...(table && r.tableRow !== null ? Object.fromEntries(names.map((c) => [c, table.columns[c][r.tableRow!]])) : {}),
  })), [displayRows, table, names]);

  const numberCell = (value: number | null) => (value === null || value === undefined ? '' : cellNumberFormat.format(value));

  const columns = useMemo<GridColDef[]>(() => [
    // Every date shows in one format (2000Q2, 2000-04); editing starts from the date as entered,
    // which is also what exports keep.
    { field: DATE_FIELD, headerName: table?.dateColumn || 'date', width: 120, editable: true, sortable: false,
      valueFormatter: (value, row) => (row.label as string | undefined) ?? value },
    ...names.map((c): GridColDef => ({
      field: c, headerName: c, type: 'number', editable: true, sortable: false, minWidth: 190, flex: 1,
      valueFormatter: numberCell,
      cellClassName: roles[c] === 'unused' ? 'col-unused' : undefined,
      headerClassName: `col-role-${roles[c] ?? 'unused'}`,
      renderHeader: () => (
        <Header role={<RolePicker value={roles[c] ?? 'unused'} allowUnused label={`Role of column ${c}`}
                                  onChange={(r) => actions.onRole(c, r)} />}>
          <HeaderName name={c} label={`column ${c}`} onRename={(to) => actions.onRename(c, to)} />
          <DeleteButton label={`column ${c}`} onDelete={() => actions.onDelete(c)} />
        </Header>
      ),
    })),
    ...fred.map((f): GridColDef => ({
      field: fredField(f.key), headerName: f.name, type: 'number', editable: false, sortable: false, minWidth: 190,
      flex: 1, cellClassName: 'col-fred', headerClassName: `col-role-${f.role}`,
      description: f.title,
      valueGetter: (_v, row) => (f.data ? fredValue(f.data, row.period as number | null) : null),
      valueFormatter: numberCell,
      renderHeader: () => (
        <Header role={<RolePicker value={f.role} label={`Role of FRED series ${f.fredId}`}
                                  onChange={(r) => actions.onFredRole(f.key, r as Role)} />}>
          <HeaderName name={f.name || f.fredId} label={`FRED series ${f.fredId}`}
                      icon={f.status === 'loading'
                        ? <CircularProgress size={13} aria-label="Fetching from FRED" />
                        : f.status === 'error'
                          ? <Tooltip title={f.error ?? ''}><ErrorOutlineIcon color="error" sx={{ fontSize: 16 }} /></Tooltip>
                          : <Tooltip title={f.title ?? 'FRED'}><PublicIcon color="action" sx={{ fontSize: 16 }} /></Tooltip>}
                      onRename={(to) => actions.onFredRename(f.key, to)} />
          <DeleteButton label={`FRED series ${f.fredId}`} onDelete={() => actions.onFredDelete(f.key)} />
        </Header>
      ),
    })),
  ], [names, fred, table?.dateColumn, roles, actions]);

  // Bring a newly added column into view (an empty column, a FRED series, or
  // columns a paste added): in a wide table it would otherwise appear off-screen.
  const fieldsKey = columns.map((c) => c.field).join('\n');
  const shownFields = useRef(fieldsKey);
  useEffect(() => {
    const added = addedColumnIndex(shownFields.current.split('\n'), fieldsKey.split('\n'));
    shownFields.current = fieldsKey;
    if (added < 0) return;
    // After the new column is laid out
    const timer = setTimeout(() => apiRef.current?.scrollToIndexes?.({ colIndex: added }), AFTER_LAYOUT_MS);
    return () => clearTimeout(timer);
  }, [fieldsKey, apiRef]);

  const onPaste = (event: ClipboardEvent) => {
    const text = event.clipboardData.getData('text/plain');
    if (!text) return;
    const focus = table || fred.length ? gridFocusCellSelector(apiRef) : null;
    if (focus && apiRef.current?.getCellMode(focus.id, focus.field) === 'edit') {
      // A single value goes into the cell being edited like any input; several cells fill the grid from it.
      if (splitClipboard(text).flat().length < 2) return;
      apiRef.current.stopCellEditMode({ id: focus.id, field: focus.field, ignoreModifications: true });
    }
    event.preventDefault();
    try {
      // With only FRED series so far, pasted values without dates of their own take FRED's dates.
      const borrowsFredDates = !table && fred.length > 0 && !hasDateColumn(text, frequency);
      const base: Table | null = borrowsFredDates
        ? { dateColumn: 'date', dates: displayRows.map((r) => r.date), names: [], columns: {} } : table;
      // The focused row counts in the grid's rows when FRED's dates are borrowed, else in your own table
      let row: number | null = null;
      if (focus) {
        row = borrowsFredDates ? displayRows.findIndex((r) => r.id === focus.id) : tableRowOf(focus.id);
      }
      if (base && focus && (row === null || row < 0)) {
        actions.onError('Paste into a row of your own table: the shaded rows only have FRED data.');
        return;
      }
      if (borrowsFredDates && !focus) {
        actions.onError('Click the cell where the first value goes, then paste.');
        return;
      }
      // From a FRED column (read-only) the values go into new columns of your own.
      const anchor: Anchor | null = focus && row !== null
        ? { row, field: borrowsFredDates || isFredField(focus.field) ? NEW_COLUMN : focus.field } : null;
      const next = pasteIntoTable(base, text, anchor, fred.map((f) => f.name));
      actions.onTableChange(next);
      actions.onError(null);
      // A first paste fades the whole grid in, so only later pastes highlight rows.
      if (table) {
        setFlash((current) => ({ rows: new Set(changedRows(table, next)), generation: current.generation + 1 }));
      }
    } catch (error) {
      actions.onError((error as Error).message);
    }
  };

  if (!table && !fred.length) {
    return (
      <FadeIn id="empty">
      <Box tabIndex={0} onPaste={onPaste} aria-label="Paste or drop your data here"
           onDragOver={(e) => { e.preventDefault(); setDragging(true); }}
           onDragLeave={() => setDragging(false)}
           onDrop={(e) => {
             e.preventDefault();
             setDragging(false);
             const file = e.dataTransfer.files[0];
             if (file) onFile(file);
           }}
           sx={{ border: 2, borderStyle: 'dashed', borderColor: dragging ? 'primary.main' : 'divider', borderRadius: 1,
                 px: 3, py: 4, textAlign: 'center', outline: 'none', bgcolor: dragging ? 'action.hover' : undefined,
                 '&:focus': { borderColor: 'primary.main' } }}>
        <Typography variant="body1" sx={{ fontWeight: 600 }}>Start with your data</Typography>
        <Typography variant="body2" color="text.secondary" sx={{ mb: 2.5 }}>
          Upload or drop a CSV file, or click here and paste (Ctrl+V / ⌘V) cells copied from a spreadsheet. Dates
          go in the first column (2000Q2, 2000-04-01 or 2000.25), one column per series, with or without a header row.
        </Typography>
        {start}
      </Box>
      </FadeIn>
    );
  }

  return (
    <FadeIn id="grid">
    {fredOnlyDateRanges.length > 0 && (
      <Typography variant="body2" color="text.secondary" sx={{ mb: 1 }}>
        Shaded rows ({fredOnlyDateRanges.map(([first, last]) => (first === last ? first : `${first}–${last}`)).join(' and ')}) only have FRED data. They
        aren't part of your table, and go if the FRED series that reach them are deleted.
      </Typography>
    )}
    <Box onPasteCapture={onPaste} sx={(t) => ({
      height: 440, width: '100%',
      '@keyframes blpRowFlash0': flashKeyframes(alpha(t.palette.primary.main, 0.22)),
      '@keyframes blpRowFlash1': flashKeyframes(alpha(t.palette.primary.main, 0.22)),
      '& .row-flash-0': { animation: `blpRowFlash0 ${FLASH_MS}ms ease-out` },
      '& .row-flash-1': { animation: `blpRowFlash1 ${FLASH_MS}ms ease-out` },
      // Unused columns stay editable but recede; FRED cells and FRED-only rows are read-only and grey
      '& .col-unused': { color: 'text.disabled' },
      '& .col-fred': { color: 'text.secondary', bgcolor: 'action.hover' },
      '& .row-fred-only': { color: 'text.secondary', bgcolor: alpha(t.palette.text.primary, 0.07) },
      '& .MuiDataGrid-columnHeader': { px: 1.25 },
      '& .MuiDataGrid-columnHeaderTitleContainerContent': { width: '100%' },
      ...roleStripes(t),
    })}>
      <DataGrid
        getRowClassName={(params) => {
          const row = tableRowOf(params.id);
          if (row === null) return 'row-fred-only';
          return flash.rows.has(row) ? `row-flash-${flash.generation % 2}` : '';
        }}
        isCellEditable={(params) => tableRowOf(params.id) !== null && !isFredField(params.field)}
        // Ctrl+V on a selected cell pastes into the grid (onPaste) instead of opening the cell for editing
        onCellEditStart={(params, event) => { if (params.reason === 'pasteKeyDown') event.defaultMuiPrevented = true; }}
        apiRef={apiRef}
        rows={rows}
        columns={columns}
        density="compact"
        columnHeaderHeight={78}
        disableRowSelectionOnClick
        disableColumnMenu
        hideFooterSelectedRowCount
        paginationModel={{ page, pageSize: ROWS_PER_PAGE }}
        onPaginationModelChange={(m) => setPage(m.page)}
        pageSizeOptions={[ROWS_PER_PAGE]}
        processRowUpdate={(next, prev) => {
          const row = tableRowOf(next.id);
          if (row === null || !table) return prev;
          let t = table;
          for (const field of [DATE_FIELD, ...names]) {
            if (next[field] !== prev[field]) t = setCell(t, row, field, next[field] as string | number | null);
          }
          actions.onTableChange(t);
          actions.onError(null);
          // The grid keeps the row returned here, so an edited date needs its new
          // label and period: with the old ones the cell kept showing the old date.
          return { ...next, ...dateOf(String(next[DATE_FIELD] ?? ''), frequency) };
        }}
        onProcessRowUpdateError={(err: Error) => actions.onError(err.message)}
      />
    </Box>
    </FadeIn>
  );
}
