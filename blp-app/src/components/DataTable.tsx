import DownloadIcon from '@mui/icons-material/Download';
import { Box, Button, FormControlLabel, Stack, Switch, Typography } from '@mui/material';
import { DataGrid, type GridColDef } from '@mui/x-data-grid';
import { useMemo, useState } from 'react';
import { buildTableModel, ROLE_LABEL, tableCsv, type TableRow } from '../model/dataTable';
import type { Dataset } from '../types';

const number = new Intl.NumberFormat(undefined, { maximumFractionDigits: 6 });

/** Read-only spreadsheet view of the aligned dataset: every series after FRED
 * aggregation and transforms, with the chosen sample window highlighted. */
export default function DataTable({ dataset, start, end }: { dataset: Dataset; start: string; end: string }) {
  const [sampleOnly, setSampleOnly] = useState(false);
  const model = useMemo(() => buildTableModel(dataset, start, end), [dataset, start, end]);
  const rows = sampleOnly ? model.rows.filter((r) => r.inSample) : model.rows;
  const inSample = model.rows.filter((r) => r.inSample).length;

  const columns = useMemo<GridColDef<TableRow>[]>(() => [
    { field: 'period', headerName: 'Date', width: 100, sortable: false },
    ...model.columns.map((c): GridColDef<TableRow> => ({
      field: c.key,
      headerName: c.name,
      description: `${ROLE_LABEL[c.role]} · ${c.source}${c.units ? ` · ${c.units}` : ''}`,
      type: 'number',
      minWidth: 150,
      flex: 1,
      sortable: false,
      valueGetter: (_value, row) => row.values[c.key],
      valueFormatter: (value: number) => (Number.isFinite(value) ? number.format(value) : ''),
      renderHeader: () => (
        <Box sx={{ lineHeight: 1.2, py: 0.5, textAlign: 'right', overflow: 'hidden' }}>
          <Typography variant="body2" sx={{ fontWeight: 600 }} noWrap>{c.name}</Typography>
          <Typography variant="caption" color="text.secondary" noWrap component="div">
            {ROLE_LABEL[c.role]} · {c.source}
          </Typography>
        </Box>
      ),
    })),
  ], [model.columns]);

  const download = () => {
    const blob = new Blob([tableCsv(model, sampleOnly)], { type: 'text/csv' });
    const url = URL.createObjectURL(blob);
    Object.assign(document.createElement('a'), { href: url, download: 'blp_data.csv' }).click();
    URL.revokeObjectURL(url);
  };

  return (
    <Stack spacing={1}>
      <Stack direction="row" sx={{ alignItems: 'center', flexWrap: 'wrap', gap: 1 }}>
        <Typography variant="body2" color="text.secondary" sx={{ flexGrow: 1 }}>
          Values as they enter the estimation (after FRED aggregation and transforms). {inSample} of{' '}
          {model.rows.length} periods are in the selected sample; others are dimmed.
        </Typography>
        <FormControlLabel control={<Switch size="small" checked={sampleOnly} onChange={(e) => setSampleOnly(e.target.checked)} />}
                          label="Selected sample only" />
        <Button size="small" startIcon={<DownloadIcon />} onClick={download}>Data (CSV)</Button>
      </Stack>
      <Box sx={{ height: 440, width: '100%' }}>
        <DataGrid
          rows={rows}
          columns={columns}
          density="compact"
          columnHeaderHeight={56}
          disableRowSelectionOnClick
          disableColumnMenu
          initialState={{ pagination: { paginationModel: { pageSize: 100 } } }}
          pageSizeOptions={[100]}
          getRowClassName={(p) => (p.row.inSample ? '' : 'out-of-sample')}
          sx={{ '& .out-of-sample': { opacity: 0.45 }, '& .MuiDataGrid-columnHeaderTitleContainerContent': { width: '100%' } }}
        />
      </Box>
    </Stack>
  );
}
