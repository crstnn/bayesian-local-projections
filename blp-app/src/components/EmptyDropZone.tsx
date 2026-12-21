import { Box, Typography } from '@mui/material';
import { useState, type ClipboardEvent, type ReactNode } from 'react';
import type { Table } from '../model/csv';
import { pasteIntoTable } from '../model/gridPaste';
import { FadeIn } from './Motion';

/** The data box before there is any data. Kept out of InputGrid, which loads
 * the data grid separately, so that it paints with the rest of the page. */
export default function EmptyDropZone({ start, onFile, onTableChange, onError }: {
  /** Ways to start (upload, example, FRED). */
  start: ReactNode;
  onFile: (file: File) => void;
  onTableChange: (table: Table) => void;
  onError: (message: string | null) => void;
}) {
  const [dragging, setDragging] = useState(false);

  const onPaste = (event: ClipboardEvent) => {
    const text = event.clipboardData.getData('text/plain');
    if (!text) return;
    event.preventDefault();
    try {
      onTableChange(pasteIntoTable(null, text, null));
      onError(null);
    } catch (error) {
      onError((error as Error).message);
    }
  };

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
