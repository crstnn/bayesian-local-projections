import { useState } from 'react';

/** State for a number field that can be edited freely: what's typed stays in
 * the field, each valid value is committed as you go, and leaving the field
 * puts back the last valid value. Follows `value` when it changes elsewhere
 * (a reset, the frequency, another setting). */
export function useNumberText(value: number, isValid: (v: number) => boolean, onCommit: (v: number) => void) {
  const [text, setText] = useState(String(value));
  const [shown, setShown] = useState(value);
  if (value !== shown) {
    setShown(value);
    setText(String(value));
  }
  const parse = (t: string) => (t.trim() === '' ? NaN : Number(t));
  const ok = (t: string) => Number.isFinite(parse(t)) && isValid(parse(t));
  return {
    text,
    /** What is typed, as a number (NaN if it isn't one) */
    parsed: parse(text),
    valid: ok(text),
    onChange: (t: string) => {
      setText(t);
      if (ok(t)) {
        setShown(parse(t));
        onCommit(parse(t));
      }
    },
    onBlur: () => { if (!ok(text)) setText(String(value)); },
    /** Show a value set from outside the field (the caller commits it) */
    show: (v: number) => { setShown(v); setText(String(v)); },
  };
}
