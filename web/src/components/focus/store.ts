"use client";

/** Focus timer + garden state, kept in localStorage so it survives navigation and reloads. */
export type Mode = "focus" | "break";
export interface TimerState {
  mode: Mode;
  duration: number; // seconds
  endAt: number | null; // ms timestamp while running
  remaining: number; // seconds left (authoritative while paused)
  label: string;
  color: string;
  done: boolean;
}
export interface Flower { at: number; minutes: number; label: string; color: string }

const T_KEY = "focus-timer-v1";
const S_KEY = "focus-sound-v1";
const G_KEY = "focus-garden-v1";
export const PETALS = ["#f472b6", "#fb7185", "#f59e0b", "#a78bfa", "#60a5fa", "#f97316", "#e879f9", "#facc15"];

const listeners = new Set<() => void>();
export const emit = () => listeners.forEach((l) => l());
export function subscribe(cb: () => void) {
  listeners.add(cb);
  const onStorage = (e: StorageEvent) => { if (e.key === T_KEY || e.key === G_KEY || e.key === S_KEY) cb(); };
  window.addEventListener("storage", onStorage);
  return () => { listeners.delete(cb); window.removeEventListener("storage", onStorage); };
}

const safeGet = <T,>(k: string, fallback: T): T => {
  try { const v = localStorage.getItem(k); return v ? (JSON.parse(v) as T) : fallback; } catch { return fallback; }
};
const safeSet = (k: string, v: unknown) => { try { localStorage.setItem(k, JSON.stringify(v)); } catch {} };

export const defaultTimer = (): TimerState => ({ mode: "focus", duration: 25 * 60, endAt: null, remaining: 25 * 60, label: "", color: PETALS[0], done: false });
export const readTimer = () => safeGet<TimerState>(T_KEY, defaultTimer());
export const writeTimer = (t: TimerState) => { safeSet(T_KEY, t); emit(); };
export const readGarden = () => safeGet<Flower[]>(G_KEY, []);
const writeGarden = (g: Flower[]) => { safeSet(G_KEY, g); emit(); };

export function secondsLeft(t: TimerState, now = Date.now()) {
  return t.endAt ? Math.max(0, Math.ceil((t.endAt - now) / 1000)) : t.remaining;
}

/** Call regularly; finishes the session exactly once when time is up. Returns true if it just finished. */
export function settle(now = Date.now()): boolean {
  const t = readTimer();
  if (!t.endAt || t.endAt > now) return false;
  writeTimer({ ...t, endAt: null, remaining: 0, done: true });
  if (t.mode === "focus") writeGarden([...readGarden(), { at: now, minutes: Math.round(t.duration / 60), label: t.label, color: t.color }]);
  chime();
  return true;
}

export function chime() {
  try {
    const Ctx = window.AudioContext || (window as unknown as { webkitAudioContext: typeof AudioContext }).webkitAudioContext;
    const ctx = new Ctx();
    [523.25, 659.25, 783.99].forEach((f, i) => {
      const o = ctx.createOscillator(), g = ctx.createGain();
      o.type = "sine"; o.frequency.value = f;
      const t0 = ctx.currentTime + i * 0.18;
      g.gain.setValueAtTime(0.0001, t0); g.gain.exponentialRampToValueAtTime(0.18, t0 + 0.03); g.gain.exponentialRampToValueAtTime(0.0001, t0 + 1.1);
      o.connect(g).connect(ctx.destination); o.start(t0); o.stop(t0 + 1.2);
    });
  } catch {}
}

export const fmt = (s: number) => `${String(Math.floor(s / 60)).padStart(2, "0")}:${String(s % 60).padStart(2, "0")}`;

/* ---- focus sound preference ---- */
export interface SoundPref { on: boolean; kind: "rain" | "ocean" | "forest" | "brown" | "hum"; volume: number }
export const defaultSound = (): SoundPref => ({ on: true, kind: "rain", volume: 0.5 });
export const readSound = () => ({ ...defaultSound(), ...safeGet<Partial<SoundPref>>(S_KEY, {}) });
export const writeSound = (s: SoundPref) => { safeSet(S_KEY, s); emit(); };
