import { Box, Collapse, Fade } from '@mui/material';
import { Children, isValidElement, type ReactElement, type ReactNode, useCallback, useState } from 'react';
import { TransitionGroup } from 'react-transition-group';

/** A vertical list whose items slide open when added and fold away when
 * removed. Each child needs a stable `key`; `gap` is the space below each item
 * (kept inside the item so it folds away with it), above it with side="top". */
export function AnimatedList({ children, gap = 1.5, side = 'bottom' }: {
  children: ReactNode; gap?: number; side?: 'top' | 'bottom';
}) {
  return (
    <TransitionGroup component={null}>
      {Children.toArray(children).filter(isValidElement).map((child) => (
        <Collapse key={(child as ReactElement).key}>
          <Box sx={side === 'top' ? { pt: gap } : { pb: gap }}>{child}</Box>
        </Collapse>
      ))}
    </TransitionGroup>
  );
}

/** Fades its content in whenever `id` changes (a new step or tab). */
export function FadeIn({ id, children }: { id: string | number; children: ReactNode }) {
  return (
    <Fade key={id} in appear timeout={250}>
      <Box>{children}</Box>
    </Fade>
  );
}

/** Glides to its content's new height when the content changes. */
export function SmoothHeight({ children }: { children: ReactNode }) {
  const [height, setHeight] = useState<number>();
  const measure = useCallback((content: HTMLDivElement) => {
    const observer = new ResizeObserver(() => setHeight(content.offsetHeight));
    observer.observe(content);
    return () => observer.disconnect();
  }, []);
  return (
    <Box sx={{ height, overflow: 'hidden', transition: 'height 0.25s ease',
               '@media (prefers-reduced-motion: reduce)': { transition: 'none' } }}>
      <div ref={measure}>{children}</div>
    </Box>
  );
}
