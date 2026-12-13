import type { Metadata } from "next";
import Link from "next/link";
import { VISUALIZER_LIST } from "@/viz/registry";
import { getAllProblems } from "@/lib/content";

export const metadata: Metadata = { title: "Algorithm Visualizer" };

export default function VisualizerIndex() {
  const byCat = new Map<string, typeof VISUALIZER_LIST>();
  VISUALIZER_LIST.forEach((v) => byCat.set(v.category, [...(byCat.get(v.category) ?? []), v]));
  const problems = getAllProblems();
  return (
    <div>
      <h1 className="text-3xl font-bold">Algorithm Visualizer</h1>
      <p className="mt-2 max-w-2xl text-[var(--muted)]">
        Step through each algorithm one operation at a time. Change the input, scrub the timeline, and follow the highlighted line of code.
      </p>
      <div className="mt-8 space-y-8">
        {[...byCat.entries()].map(([cat, list]) => (
          <section key={cat}>
            <h2 className="mb-3 text-sm font-semibold uppercase tracking-wide text-[var(--muted)]">{cat}</h2>
            <div className="grid gap-3 sm:grid-cols-2 lg:grid-cols-3">
              {list.map((v) => {
                const prob = problems.find((p) => p.visualizer === v.slug);
                return (
                  <Link key={v.slug} href={`/visualizer/${v.slug}`} className="card group p-4 transition hover:border-[var(--accent)]">
                    <div className="font-semibold group-hover:text-[var(--accent)]">▶ {v.title}</div>
                    <p className="mt-1 text-sm text-[var(--muted)]">{v.description}</p>
                    {prob && <div className="mt-2 text-xs text-[var(--muted)]">Problem: {prob.title}</div>}
                  </Link>
                );
              })}
            </div>
          </section>
        ))}
      </div>
    </div>
  );
}
