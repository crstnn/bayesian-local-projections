import { Chip } from '@mui/material';
import { changedSettings } from '../model/changedSettings';
import type { BlpResult } from '../types';
import { DrawsInfo } from './OptionControls';

type Meta = BlpResult['meta'];

/** 'First period–last period · N obs.' */
export function SampleChip({ periods, meta }: { periods: string[]; meta: Meta }) {
  const firstPeriod = periods[0] ?? '';
  const lastPeriod = periods.at(-1) ?? '';
  return <Chip label={`${firstPeriod}–${lastPeriod} · ${meta.observations} obs.`} />;
}

/** A chip for each setting that differs from its default. */
export function ChangedSettingsChips({ meta }: { meta: Meta }) {
  return changedSettings(meta.options).map((label) => <Chip key={label} label={label} />);
}

/** The number of draws and the run time, with the note about the fixed number of draws. */
export function DrawsChip({ meta }: { meta: Meta }) {
  const label = <>{meta.draws.keep} draws after {meta.draws.burn_in} burn-in · {meta.seconds}s<DrawsInfo /></>;
  return <Chip variant="outlined" label={label} />;
}
