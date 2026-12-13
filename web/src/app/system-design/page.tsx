import type { Metadata } from "next";
import Link from "next/link";
import { getChapters, SD_SECTIONS } from "@/lib/content";

export const metadata: Metadata = { title: "System Design Guide" };

export default function SDIndex() {
  const chapters = getChapters();
  const sections = [...SD_SECTIONS, ...new Set(chapters.map((c) => c.section).filter((s) => !SD_SECTIONS.includes(s)))];
  return (
    <div className="mx-auto max-w-5xl">
      <h1 className="text-3xl font-bold">System Design Guide</h1>
      <p className="mt-2 max-w-2xl text-[var(--muted)]">Start with the fundamentals and the building blocks, then work through the case studies. Finish with the interview playbook.</p>
      <div className="mt-8 space-y-10">
        {sections.map((s) => {
          const list = chapters.filter((c) => c.section === s);
          if (!list.length) return null;
          return (
            <section key={s}>
              <h2 className="mb-3 text-sm font-semibold uppercase tracking-wide text-[var(--muted)]">{s}</h2>
              <div className="grid gap-3 sm:grid-cols-2">
                {list.map((c) => (
                  <Link key={c.slug} href={`/system-design/${c.slug}`} className="card group flex gap-4 p-4 transition hover:border-[var(--accent)]">
                    <span className="font-mono text-sm text-[var(--muted)]">{String(c.order).padStart(2, "0")}</span>
                    <span>
                      <span className="block font-semibold group-hover:text-[var(--accent)]">{c.title}</span>
                      {c.summary && <span className="mt-0.5 block text-sm text-[var(--muted)]">{c.summary}</span>}
                    </span>
                  </Link>
                ))}
              </div>
            </section>
          );
        })}
      </div>
    </div>
  );
}
