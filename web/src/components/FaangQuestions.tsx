"use client";

import Link from "next/link";
import { useState } from "react";
import type { FaangQuestion } from "@/lib/content";
import { ProgressBar, SolvedDot } from "./Progress";

const COMPANIES: [string, string][] = [["G", "Google"], ["M", "Meta"], ["A", "Amazon"], ["Ap", "Apple"], ["N", "Netflix"]];

export default function FaangQuestions({ questions }: { questions: FaangQuestion[] }) {
  const [company, setCompany] = useState<string | null>(null);
  const [showAll, setShowAll] = useState(false);
  const pool = questions.filter((q) => !company || q.companies.includes(company));
  const list = showAll ? pool : pool.filter((q) => q.top);
  const topIds = questions.filter((q) => q.top).map((q) => `faang/${q.n}`);

  return (
    <div className="space-y-5">
      <div className="grid gap-3 sm:grid-cols-2">
        <div className="card p-4"><ProgressBar ids={topIds} label="⭐ Top 15" /></div>
        <div className="card p-4"><ProgressBar ids={questions.map((q) => `faang/${q.n}`)} label={`All ${questions.length}`} /></div>
      </div>

      <div className="flex flex-wrap items-center gap-2">
        <span className="text-sm text-[var(--muted)]">Company:</span>
        <button onClick={() => setCompany(null)} className={`chip !py-1 ${company === null ? "!bg-[var(--accent)] !text-white" : ""}`}>All</button>
        {COMPANIES.map(([k, name]) => (
          <button key={k} onClick={() => setCompany(company === k ? null : k)} aria-pressed={company === k}
            className={`chip !py-1 ${company === k ? "!bg-[var(--accent)] !text-white" : ""}`}>{name}</button>
        ))}
      </div>

      <ol className="space-y-2">
        {list.map((q) => (
          <li key={q.n} className="card flex flex-wrap items-center gap-x-3 gap-y-2 px-4 py-3">
            <SolvedDot id={`faang/${q.n}`} />
            <span className="w-6 font-mono text-xs text-[var(--muted)]">{q.n}</span>
            <span className="min-w-[200px] flex-1 font-medium">
              {q.top && <span title="Top 15" className="mr-1">⭐</span>}
              {q.href ? <Link href={q.href} className="hover:text-[var(--accent)] hover:underline">{q.title}</Link> : q.title}
            </span>
            <span className="chip">{q.pattern}</span>
            <span className="flex gap-1" aria-label={`Asked at ${q.companies.join(", ")}`}>
              {COMPANIES.map(([k]) => (
                <span key={k} title={COMPANIES.find((c) => c[0] === k)![1]}
                  className={`grid h-6 min-w-6 place-items-center rounded px-1 font-mono text-[10px] font-bold ${q.companies.includes(k) ? "bg-[var(--accent-soft)] text-[var(--accent)]" : "text-[var(--border)]"}`}>{k}</span>
              ))}
            </span>
            <span className={`chip diff-${q.level}`}>{q.level}</span>
            <a href={q.practice} target="_blank" rel="noreferrer" className="btn !py-1 text-xs">Practice{q.premium ? " 🔒" : ""} ↗</a>
          </li>
        ))}
      </ol>

      {!showAll && pool.length > list.length && (
        <div className="text-center">
          <button onClick={() => setShowAll(true)} className="btn">Show all {pool.length} questions</button>
          <p className="mt-2 text-xs text-[var(--muted)]">Tip: finish the Top 15 first. It covers most of the patterns.</p>
        </div>
      )}
      {showAll && <div className="text-center"><button onClick={() => setShowAll(false)} className="btn">Show only ⭐ Top 15</button></div>}
    </div>
  );
}
