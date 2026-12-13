"use client";

import { useEffect, useState, useSyncExternalStore } from "react";

const KEY = "dsa-solved-v1";
const listeners = new Set<() => void>();

function read(): string[] {
  try { return JSON.parse(localStorage.getItem(KEY) ?? "[]"); } catch { return []; }
}
let snapshot: string[] = [];
function subscribe(cb: () => void) {
  listeners.add(cb);
  snapshot = read();
  const onStorage = (e: StorageEvent) => { if (e.key === KEY) { snapshot = read(); cb(); } };
  window.addEventListener("storage", onStorage);
  return () => { listeners.delete(cb); window.removeEventListener("storage", onStorage); };
}
const EMPTY: string[] = [];
export function useSolved() {
  return useSyncExternalStore(subscribe, () => snapshot, () => EMPTY);
}
export function setDone(id: string, done: boolean) {
  const s = new Set(read());
  if (done) s.add(id); else s.delete(id);
  snapshot = [...s];
  try { localStorage.setItem(KEY, JSON.stringify(snapshot)); } catch {}
  listeners.forEach((l) => l());
}
function toggle(id: string) {
  const s = new Set(read());
  if (s.has(id)) s.delete(id); else s.add(id);
  snapshot = [...s];
  try { localStorage.setItem(KEY, JSON.stringify(snapshot)); } catch {}
  listeners.forEach((l) => l());
}

export function SolvedToggle({ id }: { id: string }) {
  const solved = useSolved().includes(id);
  return (
    <button onClick={() => toggle(id)} className={`btn ${solved ? "!border-[var(--success)] !text-[var(--success)]" : ""}`}>
      {solved ? "✓ Solved" : "Mark as solved"}
    </button>
  );
}

export function SolvedDot({ id }: { id: string }) {
  const solved = useSolved().includes(id);
  return <span aria-label={solved ? "solved" : "not solved"}
    className={`inline-block h-2.5 w-2.5 shrink-0 rounded-full ${solved ? "bg-[var(--success)]" : "border border-[var(--border)]"}`} />;
}

export function ProgressBar({ ids, label }: { ids: string[]; label?: string }) {
  const solved = useSolved();
  const [mounted, setMounted] = useState(false);
  useEffect(() => setMounted(true), []);
  const done = mounted ? ids.filter((i) => solved.includes(i)).length : 0;
  const pct = ids.length ? Math.round((done / ids.length) * 100) : 0;
  return (
    <div>
      <div className="mb-1 flex justify-between text-xs text-[var(--muted)]">
        <span>{label ?? "Progress"}</span><span>{done}/{ids.length} · {pct}%</span>
      </div>
      <div className="h-2 overflow-hidden rounded-full bg-[var(--surface-2)]">
        <div className="h-full rounded-full bg-[var(--success)] transition-all" style={{ width: `${pct}%` }} />
      </div>
    </div>
  );
}
