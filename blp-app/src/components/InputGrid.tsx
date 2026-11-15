import { Box, Typography } from '@mui/material';
import { alpha } from '@mui/material/styles';
import { DataGrid, gridFocusCellSelector, useGridApiRef, type GridColDef, type GridValidRowModel } from '@mui/x-data-grid';
import { useEffect, useMemo, useState, type ClipboardEvent } from 'react';
import type { Table } from '../model/csv';
import { changedRows, DATE_FIELD, pasteIntoTable, setCell } from '../model/gridPaste';
import { FadeIn } from './Motion';

const number = new Intl.NumberFormat(undefined, { maximumFractionDigits: 10, useGrouping: false });
const FLASH_MS = 1600;

/** Pasted rows briefly light up. Two identical animations alternate so a
 * second paste over the same rows restarts the highlight. */
const flashKeyframes = (color: string) => ({ from: { backgroundColor: color }, to: { backgroundColor: 'transparent' } });

/** Editable spreadsheet for the user's own data: paste with Ctrl+V (from Excel,
 * Google Sheets or CSV text), or double-click / type in a cell to edit it. */
export default function InputGrid({ table, onChange, onError }: {
  table: Table | null; onChange: (t: Table) => void; onError: (message: string | null) => void;
}) {
  const apiRef = useGridApiRef();
  const [flash, setFlash] = useState<{ rows: Set<number>; generation: number }>({ rows: new Set(), generation: 0 });
  useEffect(() => {
    if (!flash.rows.size) return;
    const timer = setTimeout(() => setFlash((f) => ({ ...f, rows: new Set() })), FLASH_MS);
    return () => clearTimeout(timer);
  }, [flash]);
  const names = useMemo(() => (table ? Object.keys(table.columns) : []), [table]);

  const rows = useMemo<GridValidRowModel[]>(() => (table
    ? table.dates.map((d, i) => ({ id: i, [DATE_FIELD]: d, ...Object.fromEntries(names.map((c) => [c, table.columns[c][i]])) }))
    : []), [table, names]);

  const columns = useMemo<GridColDef[]>(() => [
    { field: DATE_FIELD, headerName: table?.dateColumn || 'date', width: 120, editable: true, sortable: false },
    ...names.map((c): GridColDef => ({
      field: c, headerName: c, type: 'number', editable: true, sortable: false, minWidth: 140, flex: 1,
      valueFormatter: (value: number | null) => (value === null || value === undefined ? '' : number.format(value)),
    })),
  ], [names, table?.dateColumn]);

  const onPaste = (e: ClipboardEvent) => {
    const text = e.clipboardData.getData('text/plain');
    if (!text) return;
    const focus = table ? gridFocusCellSelector(apiRef) : null;
    // Let a cell that is being edited receive the text like any input.
    if (focus && apiRef.current?.getCellMode(focus.id, focus.field) === 'edit') return;
    e.preventDefault();
    try {
      const next = pasteIntoTable(table, text, focus ? { row: Number(focus.id), field: focus.field } : null);
      onChange(next);
      onError(null);
      // A first paste fades the whole grid in, so only later pastes highlight rows.
      if (table) setFlash((f) => ({ rows: new Set(changedRows(table, next)), generation: f.generation + 1 }));
    } catch (err) {
      onError((err as Error).message);
    }
  };

  if (!table) {
    return (
      <FadeIn id="empty">
      <Box tabIndex={0} onPaste={onPaste} aria-label="Paste your data here"
           sx={{ border: 2, borderStyle: 'dashed', borderColor: 'divider', borderRadius: 1, p: 4, textAlign: 'center',
                 outline: 'none', '&:focus': { borderColor: 'primary.main' } }}>
        <Typography variant="body1">Click here and paste (Ctrl+V / ⌘V) cells copied from a spreadsheet</Typography>
        <Typography variant="body2" color="text.secondary">
          Include the header row. First column: dates (2000Q2, 2000-04-01 or 2000.25); one column per series.
        </Typography>
      </Box>
      </FadeIn>
    );
  }

  return (
    <FadeIn id="grid">
    <Box onPasteCapture={onPaste} sx={(t) => ({
      height: 420, width: '100%',
      '@keyframes blpRowFlash0': flashKeyframes(alpha(t.palette.primary.main, 0.22)),
      '@keyframes blpRowFlash1': flashKeyframes(alpha(t.palette.primary.main, 0.22)),
      '& .row-flash-0': { animation: `blpRowFlash0 ${FLASH_MS}ms ease-out` },
      '& .row-flash-1': { animation: `blpRowFlash1 ${FLASH_MS}ms ease-out` },
    })}>
      <DataGrid
        getRowClassName={(params) => (flash.rows.has(Number(params.id)) ? `row-flash-${flash.generation % 2}` : '')}
        apiRef={apiRef}
        rows={rows}
        columns={columns}
        density="compact"
        disableRowSelectionOnClick
        disableColumnMenu
        hideFooterSelectedRowCount
        initialState={{ pagination: { paginationModel: { pageSize: 100 } } }}
        pageSizeOptions={[100]}
        processRowUpdate={(next, prev) => {
          let t = table;
          for (const field of [DATE_FIELD, ...names]) {
            if (next[field] !== prev[field]) t = setCell(t, Number(next.id), field, next[field] as string | number | null);
          }
          onChange(t);
          onError(null);
          return next;
        }}
        onProcessRowUpdateError={(err: Error) => onError(err.message)}
      />
    </Box>
    </FadeIn>
  );
}
