"use client";

import Link from "next/link";
import { useEffect, useState } from "react";
import type { SheetConcept } from "@/lib/content";
import { setDone, useSolved } from "./Progress";

const id = (c: SheetConcept, n: number) => `sheet/${c.slug}/${n}`;

export default function PracticeSheet({ concepts }: { concepts: SheetConcept[] }) {
  const solved = useSolved();
  const [mounted, setMounted] = useState(false);
  const [active, setActive] = useState(0);
  const done = (c: SheetConcept) => (mounted ? c.problems.filter((p) => solved.includes(id(c, p.n))).length : 0);

  useEffect(() => {
    setMounted(true);
    const fromHash = concepts.findIndex((c) => c.slug === window.location.hash.slice(1));
    if (fromHash >= 0) { setActive(fromHash); return; }
    const s = (() => { try { return JSON.parse(localStorage.getItem("dsa-solved-v1") ?? "[]") as string[]; } catch { return []; } })();
    const firstOpen = concepts.findIndex((c) => c.problems.some((p) => !s.includes(id(c, p.n))));
    setActive(firstOpen === -1 ? 0 : firstOpen);
  }, [concepts]);

  const go = (i: number) => {
    setActive(i);
    history.replaceState(null, "", `#${concepts[i].slug}`);
    window.scrollTo({ top: 0, behavior: "smooth" });
  };
  const c = concepts[active];
  const total = concepts.reduce((a, x) => a + x.problems.length, 0);
  const totalDone = concepts.reduce((a, x) => a + done(x), 0);

  return (
    <div className="grid items-start gap-6 lg:grid-cols-[260px_1fr]">
      <nav aria-label="Concepts" className="lg:sticky lg:top-20">
        <div className="card p-3">
          <div className="mb-2 px-1 text-xs text-[var(--muted)]">{totalDone} / {total} solved</div>
          <ol className="max-h-[70vh] space-y-0.5 overflow-y-auto">
            {concepts.map((x, i) => {
              const d = done(x), complete = d === x.problems.length;
              return (
                <li key={x.slug}>
                  <button onClick={() => go(i)} aria-current={i === active ? "step" : undefined}
                    className={`flex w-full items-center gap-2 rounded-lg px-2 py-1.5 text-left text-sm ${i === active ? "bg-[var(--accent-soft)] font-semibold text-[var(--accent)]" : "hover:bg-[var(--surface-2)]"}`}>
                    <span className={`grid h-5 w-5 shrink-0 place-items-center rounded-full text-[10px] font-bold ${complete ? "bg-[var(--success)] text-white" : "bg-[var(--surface-2)] text-[var(--muted)]"}`}>{complete ? "✓" : x.step}</span>
                    <span className="flex-1 truncate">{x.title}</span>
                    <span className="text-[11px] tabular-nums text-[var(--muted)]">{d}/{x.problems.length}</span>
                  </button>
                </li>
              );
            })}
          </ol>
        </div>
      </nav>

      <section aria-live="polite">
        <div className="text-xs font-semibold uppercase tracking-wider text-[var(--accent)]">Step {c.step} of {concepts.length}</div>
        <h2 className="mt-1 text-2xl font-bold">{c.title}</h2>
        <p className="mt-1 text-[var(--muted)]">{c.blurb}</p>
        <div className="mt-3 h-2 overflow-hidden rounded-full bg-[var(--surface-2)]">
          <div className="h-full rounded-full bg-[var(--success)] transition-all" style={{ width: `${(done(c) / c.problems.length) * 100}%` }} />
        </div>

        <ol className="mt-5 space-y-2">
          {c.problems.map((p) => {
            const d = mounted && solved.includes(id(c, p.n));
            return (
              <li key={p.n} className="card flex flex-wrap items-center gap-x-3 gap-y-2 px-4 py-3">
                <input type="checkbox" checked={d} onChange={(e) => setDone(id(c, p.n), e.target.checked)} aria-label={`Mark ${p.title} solved`} className="h-4 w-4 accent-[var(--success)]" />
                <span className="w-5 font-mono text-xs text-[var(--muted)]">{p.n}</span>
                <span className={`min-w-[180px] flex-1 font-medium ${d ? "text-[var(--muted)] line-through" : ""}`}>{p.title}</span>
                <span className={`chip diff-${p.level}`}>{p.level}</span>
                <span className="flex gap-1.5">
                  {p.learn && <Link href={p.learn} className="btn !py-1 text-xs">📖 Learn</Link>}
                  {p.leetcode ? <a href={p.leetcode} target="_blank" rel="noreferrer" className="btn !py-1 text-xs">LeetCode ↗</a> : <span className="btn !py-1 text-xs opacity-30" aria-hidden>LeetCode</span>}
                  {p.gfg ? <a href={p.gfg} target="_blank" rel="noreferrer" className="btn !py-1 text-xs">GFG ↗</a> : <span className="btn !py-1 text-xs opacity-30" aria-hidden>GFG</span>}
                </span>
              </li>
            );
          })}
        </ol>

        <div className="mt-8 flex justify-between gap-3">
          {active > 0 ? <button className="btn" onClick={() => go(active - 1)}>← {concepts[active - 1].title}</button> : <span />}
          {active < concepts.length - 1 && <button className="btn btn-primary" onClick={() => go(active + 1)}>Next concept: {concepts[active + 1].title} →</button>}
        </div>
      </section>
    </div>
  );
}
