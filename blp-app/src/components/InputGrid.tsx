import { Box, Typography } from '@mui/material';
import { DataGrid, gridFocusCellSelector, useGridApiRef, type GridColDef, type GridValidRowModel } from '@mui/x-data-grid';
import { useMemo, type ClipboardEvent } from 'react';
import type { Table } from '../model/csv';
import { DATE_FIELD, pasteIntoTable, setCell } from '../model/gridPaste';

const number = new Intl.NumberFormat(undefined, { maximumFractionDigits: 10, useGrouping: false });

/** Editable spreadsheet for the user's own data: paste with Ctrl+V (from Excel,
 * Google Sheets or CSV text), or double-click / type in a cell to edit it. */
export default function InputGrid({ table, onChange, onError }: {
  table: Table | null; onChange: (t: Table) => void; onError: (message: string | null) => void;
}) {
  const apiRef = useGridApiRef();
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
      onChange(pasteIntoTable(table, text, focus ? { row: Number(focus.id), field: focus.field } : null));
      onError(null);
    } catch (err) {
      onError((err as Error).message);
    }
  };

  if (!table) {
    return (
      <Box tabIndex={0} onPaste={onPaste} aria-label="Paste your data here"
           sx={{ border: 2, borderStyle: 'dashed', borderColor: 'divider', borderRadius: 1, p: 4, textAlign: 'center',
                 outline: 'none', '&:focus': { borderColor: 'primary.main' } }}>
        <Typography variant="body1">Click here and paste (Ctrl+V / ⌘V) cells copied from a spreadsheet</Typography>
        <Typography variant="body2" color="text.secondary">
          Include the header row. First column: dates (2000Q2, 2000-04-01 or 2000.25); one column per series.
        </Typography>
      </Box>
    );
  }

  return (
    <Box onPasteCapture={onPaste} sx={{ height: 420, width: '100%' }}>
      <DataGrid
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
  );
}
