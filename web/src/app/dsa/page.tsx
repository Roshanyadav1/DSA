import type { Metadata } from "next";
import Link from "next/link";
import { getTopics } from "@/lib/content";
import { ProgressBar } from "@/components/Progress";

export const metadata: Metadata = { title: "DSA Topics" };

export default function DsaIndex() {
  const topics = getTopics();
  return (
    <div>
      <h1 className="text-3xl font-bold">Data Structures &amp; Algorithms</h1>
      <p className="mt-2 max-w-2xl text-[var(--muted)]">Work through the topics in order. Each one builds on the previous.</p>
      <div className="mt-8 grid gap-4 sm:grid-cols-2 lg:grid-cols-3">
        {topics.map((t) => {
          const animated = t.problems.filter((p) => p.visualizer).length;
          return (
            <Link key={t.slug} href={`/dsa/${t.slug}`} className="card group flex flex-col p-5 transition hover:border-[var(--accent)]">
              <div className="flex items-center justify-between text-xs text-[var(--muted)]">
                <span className="font-mono">{String(t.order).padStart(2, "0")}</span>
                {t.week && <span>{t.week}</span>}
              </div>
              <div className="mt-1 text-lg font-semibold group-hover:text-[var(--accent)]">{t.title}</div>
              <p className="mt-1 line-clamp-2 flex-1 text-sm text-[var(--muted)]">{t.summary}</p>
              <div className="mt-3 flex gap-2">
                <span className="chip">{t.problems.length} problems</span>
                {animated > 0 && <span className="chip">▶ {animated} animated</span>}
              </div>
              <div className="mt-3"><ProgressBar ids={t.problems.map((p) => `${t.slug}/${p.slug}`)} label=" " /></div>
            </Link>
          );
        })}
      </div>
    </div>
  );
}
