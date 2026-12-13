"use client";

import Link from "next/link";
import { useEffect, useState } from "react";
import type { PathStage, StepKind } from "@/lib/content";
import { setDone, useSolved } from "./Progress";

const ICON: Record<StepKind, string> = { setup: "🛠", read: "📘", tips: "💡", solve: "🧩", practice: "🏋️", quiz: "🎤", interview: "⏱", design: "🏗" };
const VERB: Record<StepKind, string> = { setup: "Set up", read: "Read", tips: "Tips", solve: "Solve", practice: "Practice", quiz: "Check yourself", interview: "Mock interview", design: "Read" };

export default function LearnPath({ stages }: { stages: PathStage[] }) {
  const done = useSolved();
  const [mounted, setMounted] = useState(false);
  useEffect(() => setMounted(true), []);
  const flat = stages.flatMap((s, si) => s.steps.map((st) => ({ ...st, si })));
  const isDone = (id: string) => mounted && done.includes(id);
  const nextIdx = flat.findIndex((s) => !isDone(s.id));
  const next = nextIdx === -1 ? null : flat[nextIdx];
  const total = flat.length, completed = flat.filter((s) => isDone(s.id)).length;
  const [open, setOpen] = useState<number | null>(null);
  const openStage = open ?? next?.si ?? 0;

  return (
    <div className="space-y-6">
      <div>
        <div className="mb-1 flex justify-between text-xs text-[var(--muted)]"><span>Your progress</span><span>{completed} / {total} steps</span></div>
        <div className="h-2.5 overflow-hidden rounded-full bg-[var(--surface-2)]">
          <div className="h-full rounded-full bg-[var(--success)] transition-all" style={{ width: `${(completed / total) * 100}%` }} />
        </div>
      </div>

      {next ? (
        <section className="card relative overflow-hidden border-[var(--accent)] p-6 sm:p-8">
          <div className="pointer-events-none absolute inset-0 bg-[radial-gradient(500px_200px_at_0%_0%,var(--accent-soft),transparent)]" />
          <div className="relative">
            <div className="text-xs font-semibold uppercase tracking-wider text-[var(--accent)]">
              {completed === 0 ? "Start here" : "Your next step"} · Step {nextIdx + 1} of {total} · {stages[next.si].title}
            </div>
            <h2 className="mt-2 text-2xl font-bold sm:text-3xl">{ICON[next.kind]} {next.title}</h2>
            <p className="mt-2 text-[var(--muted)]">{next.hint}</p>
            <div className="mt-2 flex flex-wrap gap-2">
              {next.level && <span className={`chip diff-${next.level}`}>{next.level}</span>}
              {next.animated && <span className="chip">▶ has animation</span>}
            </div>
            <div className="mt-5 flex flex-wrap gap-3">
              <Link href={next.href} target={/^https?:/.test(next.href) ? "_blank" : undefined} className="btn btn-primary !px-6 !py-2.5 !text-base">Start this step →</Link>
              <button className="btn !py-2.5" onClick={() => setDone(next.id, true)}>I&apos;ve already done this</button>
            </div>
          </div>
        </section>
      ) : (
        <section className="card p-8 text-center">
          <div className="text-4xl">🎉</div>
          <h2 className="mt-2 text-2xl font-bold">You finished the whole path!</h2>
          <p className="mt-2 text-[var(--muted)]">Keep sharp with the FTP Plan and timed FAANG practice.</p>
        </section>
      )}

      <section>
        <h2 className="mb-3 text-sm font-semibold uppercase tracking-wider text-[var(--muted)]">All stages: do them in order</h2>
        <ol className="space-y-2">
          {stages.map((st, si) => {
            const c = st.steps.filter((s) => isDone(s.id)).length;
            const complete = c === st.steps.length;
            const isOpen = si === openStage;
            const isCurrent = next?.si === si;
            return (
              <li key={st.id} className={`card overflow-hidden ${isCurrent ? "border-[var(--accent)]" : ""}`}>
                <button onClick={() => setOpen(isOpen ? -1 : si)} aria-expanded={isOpen} className="flex w-full items-center gap-3 px-4 py-3 text-left">
                  <span className={`grid h-8 w-8 shrink-0 place-items-center rounded-full text-sm font-bold ${complete ? "bg-[var(--success)] text-white" : isCurrent ? "bg-[var(--accent)] text-white" : "bg-[var(--surface-2)] text-[var(--muted)]"}`}>
                    {complete ? "✓" : si}
                  </span>
                  <span className="min-w-0 flex-1">
                    <span className="block font-semibold">{st.title}</span>
                    <span className="block truncate text-xs text-[var(--muted)]">{st.summary}</span>
                  </span>
                  <span className="text-xs tabular-nums text-[var(--muted)]">{c}/{st.steps.length}</span>
                  <span className="text-[var(--muted)]">{isOpen ? "▴" : "▾"}</span>
                </button>
                {isOpen && (
                  <div className="border-t border-[var(--border)] px-4 py-3">
                    <ol className="space-y-1">
                      {st.steps.map((s) => {
                        const d = isDone(s.id); const cur = next?.id === s.id;
                        return (
                          <li key={s.id} className={`flex items-center gap-3 rounded-lg px-2 py-1.5 ${cur ? "bg-[var(--accent-soft)]" : ""}`}>
                            <input type="checkbox" checked={d} onChange={(e) => setDone(s.id, e.target.checked)} aria-label={`Mark "${s.title}" done`} className="h-4 w-4 accent-[var(--success)]" />
                            <span className="w-24 shrink-0 text-xs text-[var(--muted)]">{ICON[s.kind]} {VERB[s.kind]}</span>
                            <Link href={s.href} target={/^https?:/.test(s.href) ? "_blank" : undefined} className={`flex-1 text-sm hover:text-[var(--accent)] ${d ? "text-[var(--muted)] line-through" : ""}`}>{s.title.replace(/^(Solve|Timed): /, "")}</Link>
                            {s.animated && <span className="text-xs" title="Has animation">▶</span>}
                            {s.level && <span className={`chip diff-${s.level} !text-[10px]`}>{s.level}</span>}
                            {cur && <span className="chip !bg-[var(--accent)] !text-white !text-[10px]">next</span>}
                          </li>
                        );
                      })}
                    </ol>
                    {st.extra?.map((e) => <Link key={e.href} href={e.href} className="mt-2 inline-block text-xs text-[var(--accent)] underline">{e.label} (optional)</Link>)}
                  </div>
                )}
              </li>
            );
          })}
        </ol>
      </section>
    </div>
  );
}
