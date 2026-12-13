"use client";

import { useEffect, useMemo, useState, useSyncExternalStore } from "react";
import Plant, { MiniFlower } from "./Plant";
import * as sound from "./sound";
import { SOUNDS } from "./sound";
import { PETALS, defaultSound, readSound, writeSound, defaultTimer, fmt, readGarden, readTimer, secondsLeft, settle, subscribe, writeTimer, type Flower, type Mode, type TimerState } from "./store";

const PRESETS: { mode: Mode; min: number; label: string }[] = [
  { mode: "focus", min: 25, label: "Focus 25" },
  { mode: "focus", min: 45, label: "Deep 45" },
  { mode: "focus", min: 60, label: "Long 60" },
  { mode: "break", min: 5, label: "Break 5" },
];
const NEW_EMPTY: Flower[] = [];

function useStore<T>(read: () => T, server: T) {
  // cache the snapshot string so useSyncExternalStore gets stable references
  return useSyncExternalStore(subscribe, read, () => server);
}

export default function FocusGarden() {
  const timerJson = useStore(() => JSON.stringify(readTimer()), JSON.stringify(defaultTimer()));
  const gardenJson = useStore(() => JSON.stringify(readGarden()), "[]");
  const t: TimerState = useMemo(() => JSON.parse(timerJson), [timerJson]);
  const garden: Flower[] = useMemo(() => JSON.parse(gardenJson) ?? NEW_EMPTY, [gardenJson]);
  const [now, setNow] = useState(() => Date.now());
  const [custom, setCustom] = useState("");
  const soundJson = useStore(() => JSON.stringify(readSound()), JSON.stringify(defaultSound()));
  const pref = useMemo(() => JSON.parse(soundJson) as ReturnType<typeof readSound>, [soundJson]);
  const [previewing, setPreviewing] = useState(false);

  useEffect(() => {
    const id = setInterval(() => { settle(); setNow(Date.now()); }, 250);
    return () => clearInterval(id);
  }, []);

  const left = secondsLeft(t, now);
  const running = t.endAt !== null;
  const progress = t.duration ? 1 - left / t.duration : 0;

  useEffect(() => {
    const base = "Focus Garden · AlgoAtlas";
    document.title = running ? `${fmt(left)} ${t.mode === "focus" ? "🌱" : "☕"} · ${base}` : base;
  }, [left, running, t.mode]);

  const setPreset = (mode: Mode, min: number) => {
    if (running) return;
    writeTimer({ ...t, mode, duration: min * 60, remaining: min * 60, endAt: null, done: false, color: PETALS[Math.floor(Math.random() * PETALS.length)] });
  };
  const start = () => {
    sound.unlock(); // must happen inside the click so the browser allows audio
    if (previewing) { sound.endPreview(); setPreviewing(false); }
    const rem = t.done || t.remaining <= 0 ? t.duration : t.remaining;
    writeTimer({ ...t, done: false, remaining: rem, endAt: Date.now() + rem * 1000 });
  };
  const pause = () => writeTimer({ ...t, remaining: secondsLeft(t), endAt: null });
  const reset = () => writeTimer({ ...t, remaining: t.duration, endAt: null, done: false });

  const today = new Date().toDateString();
  const todays = garden.filter((f) => new Date(f.at).toDateString() === today);
  const minutesToday = todays.reduce((a, f) => a + f.minutes, 0);
  const streak = (() => {
    const days = new Set(garden.map((f) => new Date(f.at).toDateString()));
    let n = 0; const d = new Date();
    if (!days.has(d.toDateString())) d.setDate(d.getDate() - 1);
    while (days.has(d.toDateString())) { n++; d.setDate(d.getDate() - 1); }
    return n;
  })();

  const status = t.done
    ? t.mode === "focus" ? "Your flower bloomed! 🌸 Take a short break." : "Break's over. Ready for another flower?"
    : running
      ? t.mode === "focus" ? progress < 0.3 ? "Seed planted. Stay with it 🌱" : progress < 0.7 ? "Growing nicely. Keep going 🌿" : "Almost in bloom 🌷" : "Breathe, stretch, drink some water ☕"
      : left < t.duration ? "Paused. Your plant will wait for you." : t.mode === "focus" ? "Pick a time, press Start, and grow a flower." : "Short break: step away from the screen.";

  return (
    <div className="grid items-start gap-8 lg:grid-cols-[1fr_340px]">
      <section className="card relative overflow-hidden p-6 sm:p-8">
        <div className="pointer-events-none absolute inset-0 bg-[radial-gradient(600px_280px_at_50%_0%,color-mix(in_srgb,#86efac_22%,transparent),transparent)]" />
        <div className="relative flex flex-col items-center">
          <div className="flex flex-wrap justify-center gap-2" role="group" aria-label="Session length">
            {PRESETS.map((pr) => {
              const active = t.mode === pr.mode && t.duration === pr.min * 60;
              return (
                <button key={pr.label} disabled={running} onClick={() => setPreset(pr.mode, pr.min)}
                  className={`btn !rounded-full disabled:opacity-50 ${active ? "!border-[var(--success)] !text-[var(--success)]" : ""}`}>
                  {pr.mode === "break" ? "☕ " : "🌱 "}{pr.label}
                </button>
              );
            })}
            <form className="flex items-center gap-1" onSubmit={(e) => { e.preventDefault(); const m = Math.round(Number(custom)); if (m >= 1 && m <= 180) setPreset("focus", m); }}>
              <input value={custom} onChange={(e) => setCustom(e.target.value)} disabled={running} inputMode="numeric" placeholder="min" aria-label="Custom minutes"
                className="input w-16 !rounded-full text-center" />
              <button className="btn !rounded-full" disabled={running}>Set</button>
            </form>
          </div>

          <div className="mt-4"><Plant progress={t.mode === "break" ? 1 : t.done ? 1 : progress} color={t.color} bloom={t.mode === "focus" ? t.done : true} /></div>

          <div className="mt-2 font-mono text-6xl font-semibold tabular-nums tracking-tight sm:text-7xl" aria-live="off">{fmt(left)}</div>
          <div className="mt-1 h-1.5 w-56 overflow-hidden rounded-full bg-[var(--surface-2)]">
            <div className="h-full rounded-full bg-[var(--success)] transition-[width] duration-300" style={{ width: `${Math.round((t.done ? 1 : progress) * 100)}%` }} />
          </div>
          <p className="mt-3 text-center text-[var(--muted)]" aria-live="polite">{status}</p>

          <input value={t.label} onChange={(e) => writeTimer({ ...t, label: e.target.value.slice(0, 60) })} placeholder="What are you studying? (optional)"
            aria-label="What are you studying" className="input mt-4 w-full max-w-sm text-center" />

          <div className="mt-5 flex gap-3">
            {running ? (
              <button onClick={pause} className="btn !px-6 !py-2.5 !text-base">Pause</button>
            ) : (
              <button onClick={start} className="btn btn-primary !px-8 !py-2.5 !text-base">{left < t.duration && !t.done ? "Resume" : "Start"}</button>
            )}
            <button onClick={reset} className="btn !px-5 !py-2.5 !text-base">Reset</button>
          </div>
        </div>
      </section>

      <aside className="space-y-4">
        <div className="card p-5">
          <div className="flex items-center justify-between">
            <div className="text-sm font-semibold">🎧 Focus sound</div>
            <button role="switch" aria-checked={pref.on} aria-label="Focus sound"
              onClick={() => { sound.unlock(); writeSound({ ...pref, on: !pref.on }); if (pref.on && previewing) { sound.endPreview(); setPreviewing(false); } }}
              className={`relative h-6 w-11 rounded-full transition-colors ${pref.on ? "bg-[var(--success)]" : "bg-[var(--surface-2)] ring-1 ring-[var(--border)]"}`}>
              <span className={`absolute top-0.5 h-5 w-5 rounded-full bg-white shadow transition-all ${pref.on ? "left-[22px]" : "left-0.5"}`} />
            </button>
          </div>
          <p className="mt-1 text-xs text-[var(--muted)]">{pref.on ? "Plays softly while a session runs and fades out when you pause." : "Off. Your sessions will be silent."}</p>
          <div className={`mt-3 grid grid-cols-1 gap-1.5 ${pref.on ? "" : "pointer-events-none opacity-40"}`}>
            {SOUNDS.map((sd) => (
              <button key={sd.kind} onClick={() => { writeSound({ ...pref, kind: sd.kind }); if (running) sound.play(sd.kind, pref.volume); else if (previewing) sound.preview(sd.kind, pref.volume); }}
                className={`flex items-center gap-3 rounded-lg border px-3 py-2 text-left text-sm transition ${pref.kind === sd.kind ? "border-[var(--success)] bg-[color-mix(in_srgb,var(--success)_10%,transparent)]" : "border-[var(--border)] hover:bg-[var(--surface-2)]"}`}>
                <span className="text-lg">{sd.icon}</span>
                <span className="flex-1"><span className="block font-medium">{sd.label}</span><span className="block text-xs text-[var(--muted)]">{sd.desc}</span></span>
                {pref.kind === sd.kind && <span className="text-[var(--success)]">✓</span>}
              </button>
            ))}
            <label className="mt-2 flex items-center gap-3 text-xs text-[var(--muted)]">
              <span>🔈</span>
              <input type="range" min={0} max={1} step={0.05} value={pref.volume} aria-label="Sound volume"
                onChange={(e) => { const v = Number(e.target.value); writeSound({ ...pref, volume: v }); sound.setVolume(v); }}
                className="flex-1 accent-[var(--success)]" />
              <span>🔊</span>
            </label>
            {!running && (
              <button className="btn mt-1 text-xs" onClick={() => {
                if (previewing) { sound.endPreview(); setPreviewing(false); }
                else { sound.preview(pref.kind, pref.volume, 10); setPreviewing(true); setTimeout(() => setPreviewing(false), 10000); }
              }}>{previewing ? "■ Stop preview" : "▶ Preview 10 seconds"}</button>
            )}
          </div>
        </div>
        <div className="card p-5">
          <div className="text-sm font-semibold">Today&apos;s garden</div>
          <div className="mt-3 flex min-h-12 flex-wrap items-end gap-1">
            {todays.length === 0 ? <span className="text-sm text-[var(--muted)]">No flowers yet. Your first one is 25 minutes away.</span>
              : todays.map((f) => <MiniFlower key={f.at} color={f.color} title={`${f.minutes} min${f.label ? ` · ${f.label}` : ""}`} />)}
          </div>
          <div className="mt-4 grid grid-cols-3 gap-2 text-center">
            <Stat n={todays.length} l="flowers today" />
            <Stat n={minutesToday} l="minutes today" />
            <Stat n={streak} l="day streak" />
          </div>
        </div>
        <div className="card p-5 text-sm">
          <div className="font-semibold">How it works</div>
          <ul className="mt-2 list-disc space-y-1 pl-5 text-[var(--muted)]">
            <li>Each focus session grows one plant, which blooms when the time is up.</li>
            <li>Bloomed flowers stay in your garden (saved in this browser).</li>
            <li>The timer keeps running while you browse other pages. Watch the 🌱 in the top bar.</li>
            <li>After 4 flowers, take a longer 15–20 minute break.</li>
          </ul>
        </div>
        <div className="text-center text-xs text-[var(--muted)]">All-time: {garden.length} flower{garden.length === 1 ? "" : "s"} · {garden.reduce((a, f) => a + f.minutes, 0)} min</div>
      </aside>
    </div>
  );
}

function Stat({ n, l }: { n: number; l: string }) {
  return (
    <div className="rounded-lg bg-[var(--surface-2)] px-2 py-2">
      <div className="text-xl font-bold">{n}</div>
      <div className="text-[11px] leading-tight text-[var(--muted)]">{l}</div>
    </div>
  );
}
