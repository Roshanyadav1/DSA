import type { Metadata } from "next";
import Link from "next/link";
import { getFtpSections, getQuotes } from "@/lib/content";
import { ProgressBar } from "@/components/Progress";
import Quote from "@/components/Quote";
import { LangToggle } from "@/components/LangSwitch";

export const metadata: Metadata = { title: "FTP Career Plan — DSA" };

export default function FtpIndex() {
  const sections = getFtpSections();
  const all = sections.flatMap((s) => s.problems);
  const animated = all.filter((p) => p.visualizer);
  const by = (d: string) => all.filter((p) => p.difficulty === d).length;
  return (
    <div className="space-y-10">
      <header>
        <div className="text-xs font-semibold uppercase tracking-[0.3em] neon-text-pink">FTP Career Plan</div>
        <h1 className="mt-2 text-4xl font-extrabold tracking-tight sm:text-5xl">
          <span className="neon-text">{all.length}</span> DSA interview questions
        </h1>
        <p className="mt-3 max-w-2xl text-[var(--muted)]">
          All the DSA questions from the FTP Career Plan, in 10 sections. Each has an explanation, a dry run, tips and tricks, and a C++ solution. Problems marked <span className="neon-text-lime">▶</span> have a neon animation you can step through.
        </p>
        <div className="mt-4 flex flex-wrap items-center gap-3"><LangToggle /><span className="text-xs text-[var(--muted)]">Every FTP solution is available in C++ and Java. Your choice is remembered.</span></div>
      </header>

      <section className="grid grid-cols-2 gap-3 md:grid-cols-5">
        {[
          { n: all.length, l: "Questions", c: "neon-text" },
          { n: animated.length, l: "Animated", c: "neon-text-lime" },
          { n: by("Easy"), l: "Easy", c: "neon-text-lime" },
          { n: by("Medium"), l: "Medium", c: "neon-text" },
          { n: by("Hard"), l: "Hard", c: "neon-text-pink" },
        ].map((s) => (
          <div key={s.l} className="card p-4">
            <div className={`text-3xl font-bold ${s.c}`}>{s.n}</div>
            <div className="text-sm text-[var(--muted)]">{s.l}</div>
          </div>
        ))}
      </section>

      <div className="card p-5"><ProgressBar ids={all.map((p) => `ftp/${p.number}`)} label="FTP progress" /></div>

      <section className="grid gap-4 sm:grid-cols-2 lg:grid-cols-3">
        {sections.map((s) => (
          <Link key={s.slug} href={`/ftp/${s.slug}`} className="card neon-card flex flex-col p-5">
            <div className="flex items-center justify-between text-xs text-[var(--muted)]">
              <span className="font-mono neon-text-pink">{String(s.order).padStart(2, "0")}</span>
              <span>#{s.problems[0]?.number}–{s.problems[s.problems.length - 1]?.number}</span>
            </div>
            <div className="mt-1 text-lg font-semibold">{s.title}</div>
            {s.summary && <p className="mt-1 line-clamp-2 flex-1 text-sm text-[var(--muted)]">{s.summary}</p>}
            <div className="mt-3 flex gap-2">
              <span className="chip">{s.problems.length} questions</span>
              {s.problems.some((p) => p.visualizer) && <span className="chip neon-text-lime">▶ {s.problems.filter((p) => p.visualizer).length}</span>}
            </div>
            <div className="mt-3"><ProgressBar ids={s.problems.map((p) => `ftp/${p.number}`)} label=" " /></div>
          </Link>
        ))}
      </section>

      <section>
        <h2 className="mb-3 text-xl font-bold"><span className="neon-text-lime">▶</span> Animated walkthroughs</h2>
        <div className="flex flex-wrap gap-2">
          {animated.map((p) => (
            <Link key={p.slug} href={`/ftp/${p.section}/${p.slug}`} className="chip neon-card hover:text-[var(--neon-cyan)]">#{p.number} {p.title}</Link>
          ))}
        </div>
      </section>

      <Quote quotes={getQuotes()} />
    </div>
  );
}
