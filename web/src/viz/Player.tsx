"use client";

import { useCallback, useEffect, useMemo, useState } from "react";
import { VISUALIZERS } from "./registry";
import type { Frame } from "./types";
import { ArrayView, GraphView, ListView, MapView, StackView, TableView, TreeView } from "./renderers";

const SPEEDS = [
  { label: "0.5×", ms: 1600 },
  { label: "1×", ms: 900 },
  { label: "2×", ms: 450 },
  { label: "4×", ms: 200 },
];

export default function Player({ slug, compact = false }: { slug: string; compact?: boolean }) {
  const viz = VISUALIZERS[slug];
  const defaults = useMemo(
    () => Object.fromEntries((viz?.inputs ?? []).map((f) => [f.key, f.defaultValue])),
    [viz],
  );
  const [draft, setDraft] = useState<Record<string, string>>(defaults);
  const [input, setInput] = useState<Record<string, string>>(defaults);
  const [i, setI] = useState(0);
  const [playing, setPlaying] = useState(false);
  const [speed, setSpeed] = useState(1);

  const { frames, error } = useMemo((): { frames: Frame[]; error: string | null } => {
    if (!viz) return { frames: [], error: "Unknown visualizer" };
    try {
      const f = viz.generate(input);
      return f.length ? { frames: f, error: null } : { frames: [], error: "No steps produced for this input." };
    } catch (e) {
      return { frames: [], error: e instanceof Error ? e.message : String(e) };
    }
  }, [viz, input]);

  const last = Math.max(0, frames.length - 1);
  const frame = frames[Math.min(i, last)];

  useEffect(() => {
    if (!playing) return;
    if (i >= last) {
      setPlaying(false);
      return;
    }
    const t = setTimeout(() => setI((x) => Math.min(x + 1, last)), SPEEDS[speed].ms);
    return () => clearTimeout(t);
  }, [playing, i, last, speed]);

  const run = useCallback(() => {
    setInput(draft);
    setI(0);
    setPlaying(true);
  }, [draft]);

  const onKey = (e: React.KeyboardEvent) => {
    if ((e.target as HTMLElement).tagName === "INPUT" || (e.target as HTMLElement).tagName === "TEXTAREA") return;
    if (e.key === "ArrowRight") { setPlaying(false); setI((x) => Math.min(x + 1, last)); }
    if (e.key === "ArrowLeft") { setPlaying(false); setI((x) => Math.max(x - 1, 0)); }
    if (e.key === " ") { e.preventDefault(); setPlaying((p) => !p); }
  };

  if (!viz) return <div className="card p-4 text-sm">Visualizer “{slug}” not found.</div>;

  return (
    <div className="card overflow-hidden outline-none" tabIndex={0} onKeyDown={onKey}>
      {/* header & inputs */}
      <div className="flex flex-wrap items-end gap-3 border-b border-[var(--border)] p-4">
        {!compact && (
          <div className="mr-auto min-w-[160px]">
            <div className="text-[11px] font-semibold uppercase tracking-wider text-[var(--muted)]">{viz.category}</div>
            <div className="font-semibold">{viz.title}</div>
          </div>
        )}
        <div className="flex min-w-0 flex-1 flex-wrap items-end gap-3">
        {viz.inputs.map((f) => (
          <label key={f.key} className={`flex flex-col gap-1 text-xs text-[var(--muted)] ${f.type === "number" ? "" : "min-w-[180px] flex-1"}`}>
            {f.label}
            {f.type === "grid" ? (
              <textarea rows={4} value={draft[f.key] ?? ""} title={f.help}
                onChange={(e) => setDraft({ ...draft, [f.key]: e.target.value })}
                className="input w-full font-mono leading-tight" />
            ) : (
              <input value={draft[f.key] ?? ""} title={f.help}
                onChange={(e) => setDraft({ ...draft, [f.key]: e.target.value })}
                onKeyDown={(e) => e.key === "Enter" && run()}
                className={`input font-mono ${f.type === "number" ? "w-20" : "w-full"}`} />
            )}
          </label>
        ))}
        <div className="flex gap-2">
          <button onClick={run} className="btn btn-primary">Run ▶</button>
          <button onClick={() => { setDraft(defaults); setInput(defaults); setI(0); setPlaying(false); }}
            className="btn">Reset</button>
        </div>
        </div>
      </div>

      {error ? (
        <div className="p-4 text-sm text-[var(--danger)]">{error}</div>
      ) : (
        <div className="grid gap-0 lg:grid-cols-[minmax(0,1fr)_minmax(340px,400px)]">
          {/* stage */}
          <div className="viz-stage min-w-0 space-y-4 p-4">
            <div className="viz-msg" aria-live="polite">
              <span className="viz-step">Step {Math.min(i, last) + 1} / {frames.length}</span>
              <span className="flex-1">{frame?.message}</span>
            </div>
            {frame?.arrays?.map((a, k) => <ArrayView key={k} s={a} />)}
            {frame?.list && <ListView s={frame.list} />}
            {frame?.tree && <TreeView s={frame.tree} />}
            {frame?.graph && <GraphView s={frame.graph} />}
            {frame?.table && <TableView s={frame.table} />}
            {(frame?.stacks?.length || frame?.maps?.length) ? (
              <div className="flex flex-wrap gap-4">
                {frame?.stacks?.map((s, k) => <StackView key={k} s={s} />)}
                {frame?.maps?.map((m, k) => <MapView key={k} s={m} />)}
              </div>
            ) : null}
            {frame?.result && (
              <div className="rounded-lg border border-[var(--success)] px-3 py-2 text-sm">
                <b>Result:</b> {frame.result}
              </div>
            )}
          </div>

          {/* side: code + vars */}
          <div className="border-t border-[var(--border)] bg-[var(--code-bg)] p-3 lg:border-l lg:border-t-0">
            <div className="mb-1.5 text-[11px] font-semibold uppercase tracking-wider text-[var(--muted)]">Code</div>
            <pre className="viz-code">
              {viz.code.map((ln, k) => (
                <div key={k} className={`viz-code-line ${k === frame?.line ? "viz-code-active" : ""}`}>
                  <span className="viz-code-no">{k + 1}</span>
                  <span className="viz-code-text">{ln || " "}</span>
                </div>
              ))}
            </pre>
            {frame?.vars && (
              <div className="mt-3">
                <div className="mb-1.5 text-[11px] font-semibold uppercase tracking-wider text-[var(--muted)]">Variables</div>
                <div className="grid grid-cols-2 gap-1.5">
                  {Object.entries(frame.vars).map(([k, v]) => {
                    const prevV = frames[Math.min(i, last) - 1]?.vars?.[k];
                    const changed = i > 0 && prevV !== undefined && prevV !== v;
                    return (
                      <div key={k} className={`viz-var ${changed ? "viz-var-changed" : ""}`}>
                        <span className="text-[var(--muted)]">{k}</span>
                        <b>{v === null ? "null" : String(v)}</b>
                      </div>
                    );
                  })}
                </div>
              </div>
            )}
          </div>
        </div>
      )}

      {/* controls */}
      <div className="flex flex-wrap items-center gap-2 border-t border-[var(--border)] p-3">
        <button className="btn" onClick={() => { setPlaying(false); setI(0); }} aria-label="First step">⏮</button>
        <button className="btn" onClick={() => { setPlaying(false); setI((x) => Math.max(x - 1, 0)); }} aria-label="Previous step">◀</button>
        <button className="btn btn-primary w-20" onClick={() => {
          if (i >= last) setI(0);
          setPlaying((p) => !p);
        }}>{playing ? "Pause" : i >= last ? "Replay" : "Play"}</button>
        <button className="btn" onClick={() => { setPlaying(false); setI((x) => Math.min(x + 1, last)); }} aria-label="Next step">▶</button>
        <button className="btn" onClick={() => { setPlaying(false); setI(last); }} aria-label="Last step">⏭</button>
        <input type="range" min={0} max={last} value={Math.min(i, last)} aria-label="Scrub steps"
          onChange={(e) => { setPlaying(false); setI(Number(e.target.value)); }} className="mx-2 min-w-32 flex-1 accent-[var(--accent)]" />
        <div className="flex overflow-hidden rounded-md border border-[var(--border)]">
          {SPEEDS.map((s, k) => (
            <button key={s.label} onClick={() => setSpeed(k)}
              className={`px-2 py-1 text-xs ${k === speed ? "bg-[var(--accent)] text-white" : ""}`}>{s.label}</button>
          ))}
        </div>
        <span className="hidden text-[11px] text-[var(--muted)] xl:inline">← → step · space play</span>
      </div>
      <div className="viz-legend border-t border-[var(--border)] px-4 py-2">
        {[["--t-active", "current"], ["--t-compare", "comparing"], ["--t-found", "found / chosen"], ["--t-done", "final"], ["--t-warn", "conflict"], ["--t-window", "window / in progress"]].map(([c, l]) => (
          <span key={c}><i style={{ background: `var(${c})`, color: `var(${c})` }} />{l}</span>
        ))}
      </div>
    </div>
  );
}
