import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import Markdown from "@/components/Markdown";
import { ProgressBar, SolvedDot } from "@/components/Progress";
import { extractSection, getFtpSection, getFtpSections } from "@/lib/content";

export const dynamicParams = false;
export function generateStaticParams() {
  return getFtpSections().map((s) => ({ section: s.slug }));
}
export async function generateMetadata({ params }: PageProps<"/ftp/[section]">): Promise<Metadata> {
  const { section } = await params;
  return { title: `FTP · ${getFtpSection(section)?.title ?? "Section"}` };
}

export default async function FtpSectionPage({ params }: PageProps<"/ftp/[section]">) {
  const { section } = await params;
  const s = getFtpSection(section);
  if (!s) notFound();
  const levels = [...new Set(s.problems.map((p) => p.level))];
  const { rest } = extractSection(s.body, "Problems"); // the list below replaces the markdown table
  const all = getFtpSections(); const i = all.findIndex((x) => x.slug === section);
  return (
    <div className="mx-auto max-w-5xl space-y-8">
      <div>
        <Link href="/ftp" className="text-sm text-[var(--muted)] hover:text-[var(--neon-cyan)]">← FTP Career Plan</Link>
        <h1 className="mt-2 text-3xl font-extrabold"><span className="neon-text-pink">{String(s.order).padStart(2, "0")}</span> {s.title}</h1>
        {s.summary && <p className="mt-2 text-[var(--muted)]">{s.summary}</p>}
        <div className="mt-4 max-w-md"><ProgressBar ids={s.problems.map((p) => `ftp/${p.number}`)} label="Section progress" /></div>
      </div>

      {levels.map((lv) => (
        <section key={lv}>
          <h2 className="mb-3 text-sm font-semibold uppercase tracking-widest neon-text">{lv}</h2>
          <div className="space-y-2">
            {s.problems.filter((p) => p.level === lv).map((p) => (
              <Link key={p.slug} href={`/ftp/${s.slug}/${p.slug}`} className="card neon-card flex items-center gap-3 px-4 py-3">
                <SolvedDot id={`ftp/${p.number}`} />
                <span className="w-10 font-mono text-xs text-[var(--muted)]">#{p.number}</span>
                <span className="flex-1 font-medium">{p.title}</span>
                {p.visualizer && <span className="chip neon-text-lime" title="Animated">▶ animated</span>}
                {p.related && <span className="chip hidden sm:inline-flex" title="Has a full deep-dive in the DSA course">📖 deep-dive</span>}
                <span className="hidden gap-1 md:flex">{p.patterns.slice(0, 2).map((x) => <span key={x} className="chip">{x}</span>)}</span>
                <span className={`chip border diff-${p.difficulty}`}>{p.difficulty}</span>
              </Link>
            ))}
          </div>
        </section>
      ))}

      {rest.trim() && <article className="card p-6"><Markdown source={rest} baseDir={s.dir} /></article>}

      <div className="flex justify-between gap-4 border-t border-[var(--border)] pt-6 text-sm">
        {all[i - 1] ? <Link href={`/ftp/${all[i - 1].slug}`} className="hover:text-[var(--neon-cyan)]">← {all[i - 1].title}</Link> : <span />}
        {all[i + 1] && <Link href={`/ftp/${all[i + 1].slug}`} className="hover:text-[var(--neon-cyan)]">{all[i + 1].title} →</Link>}
      </div>
    </div>
  );
}
