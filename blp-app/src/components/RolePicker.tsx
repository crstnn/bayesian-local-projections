import { Box, MenuItem, Select, type SelectProps } from '@mui/material';
import type { ColumnRole } from '../model/sources';

export const ROLE_TEXT: Record<ColumnRole, string> = {
  shock: 'Shock / proxy', response: 'Response', control: 'Control', transition: 'Transition variable', unused: 'Not used',
};

/** One colour per role, the same in the data grid, the FRED list and the series cards. */
export const ROLE_COLOR: Record<ColumnRole, string> = {
  shock: 'primary.main', response: 'success.main', control: 'warning.main', transition: 'secondary.main',
  unused: 'text.disabled',
};

const ROLES: ColumnRole[] = ['shock', 'response', 'control', 'transition'];

export function RoleDot({ role }: { role: ColumnRole }) {
  return (
    <Box component="span" aria-hidden sx={{
      width: 8, height: 8, borderRadius: '50%', flexShrink: 0, display: 'inline-block',
      bgcolor: role === 'unused' ? 'transparent' : ROLE_COLOR[role],
      border: role === 'unused' ? 1 : 0, borderColor: 'text.disabled',
    }} />
  );
}

/** Compact role menu. `allowUnused` adds "Not used" (pasted columns only). */
export function RolePicker({ value, onChange, allowUnused = false, label, ...rest }: {
  value: ColumnRole; onChange: (role: ColumnRole) => void; allowUnused?: boolean; label: string;
} & Omit<SelectProps<ColumnRole>, 'value' | 'onChange'>) {
  const roles: ColumnRole[] = allowUnused ? [...ROLES, 'unused'] : ROLES;
  return (
    <Select<ColumnRole> size="small" variant="standard" disableUnderline value={value}
            onChange={(e) => onChange(e.target.value as ColumnRole)}
            inputProps={{ 'aria-label': label }}
            renderValue={(r) => (
              <Box sx={{ display: 'flex', alignItems: 'center', gap: 0.75 }}>
                <RoleDot role={r} />
                <Box component="span" sx={{ color: r === 'unused' ? 'text.secondary' : 'text.primary' }}>{ROLE_TEXT[r]}</Box>
              </Box>
            )}
            sx={{ fontSize: 13, '& .MuiSelect-select': { py: 0.25 } }}
            {...rest}>
      {roles.map((r) => (
        <MenuItem key={r} value={r} sx={{ gap: 1, fontSize: 14 }}><RoleDot role={r} />{ROLE_TEXT[r]}</MenuItem>
      ))}
    </Select>
  );
}
