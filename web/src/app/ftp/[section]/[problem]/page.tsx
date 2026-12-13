import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import Markdown from "@/components/Markdown";
import Code from "@/components/Code";
import Quote from "@/components/Quote";
import { SolvedToggle } from "@/components/Progress";
import { extractSection, getFtpProblem, getFtpSections, getQuotes } from "@/lib/content";
import { VISUALIZERS } from "@/viz/registry";
import PlayerClient from "@/viz/PlayerClient";
import Step, { Reveal } from "@/components/Step";
import { LangPanels, LangToggle } from "@/components/LangSwitch";

export const dynamicParams = false;
export function generateStaticParams() {
  return getFtpSections().flatMap((s) => s.problems.map((p) => ({ section: s.slug, problem: p.slug })));
}
export async function generateMetadata({ params }: PageProps<"/ftp/[section]/[problem]">): Promise<Metadata> {
  const { section, problem } = await params;
  const p = getFtpProblem(section, problem);
  return { title: p ? `#${p.number} ${p.title}` : "FTP Problem" };
}

export default async function FtpProblemPage({ params }: PageProps<"/ftp/[section]/[problem]">) {
  const { section, problem } = await params;
  const p = getFtpProblem(section, problem);
  if (!p) notFound();
  const sec = getFtpSections().find((s) => s.slug === section)!;
  const i = sec.problems.findIndex((x) => x.slug === problem);
  const prev = sec.problems[i - 1], next = sec.problems[i + 1];
  let rest = p.body;
  const take = (h: string) => { const r = extractSection(rest, h); rest = r.rest; return r.section ? `## ${h}\n\n${r.section}\n\n` : ""; };
  const tipsRaw = extractSection(rest, "Tips & Tricks"); rest = tipsRaw.rest; const tips = tipsRaw.section;
  const s1 = take("Problem") + take("Example");
  const s3 = take("Approach") + take("Dry Run");
  const s4 = take("Complexity") + take("Edge Cases");
  const s7 = take("Interview Follow-ups");
  const preamble = rest.trim(); // e.g. the "📖 Full deep-dive" link
  let n = 0;
  const hasViz = p.visualizer && VISUALIZERS[p.visualizer];

  return (
    <div className="mx-auto max-w-5xl">
      <Link href={`/ftp/${section}`} className="text-sm text-[var(--muted)] hover:text-[var(--neon-cyan)]">← {sec.title}</Link>
      <div className="mt-2 flex flex-wrap items-center gap-3">
        <span className="font-mono text-2xl font-bold neon-text-pink">#{p.number}</span>
        <h1 className="text-3xl font-extrabold">{p.title}</h1>
      </div>
      <div className="mt-3 flex flex-wrap items-center gap-2">
        <span className={`chip border diff-${p.difficulty}`}>{p.difficulty}</span>
        <span className="chip">{p.level}</span>
        {p.patterns.map((x) => <span key={x} className="chip">#{x}</span>)}
        <span className="flex-1" />
        {p.link && <a href={p.link} target="_blank" rel="noreferrer" className="btn">Practice ↗</a>}
        <SolvedToggle id={`ftp/${p.number}`} />
      </div>
      <div className="mt-3"><LangToggle size="sm" /></div>

      <Step n={++n} title="Understand the problem" hint="Read it slowly. Work through the example by hand first.">
        <Markdown source={s1} baseDir={p.dir} />
      </Step>

      {hasViz && (
        <Step n={++n} title="Watch it work" hint="Press ▶ Play, or step through with ◀ ▶. The neon colours show what changes at each step.">
          <PlayerClient slug={p.visualizer!} compact />
        </Step>
      )}

      <Step n={++n} title="Think it through" hint="Why it works first, then the steps. Follow the dry-run table line by line.">
        <Markdown source={s3} baseDir={p.dir} />
        {preamble && <div className="mt-4"><Markdown source={preamble} baseDir={p.dir} /></div>}
      </Step>

      {s4 && (
        <Step n={++n} title="Check speed & edge cases" hint="How fast is it, and which inputs could break it?">
          <Markdown source={s4} baseDir={p.dir} />
        </Step>
      )}

      {tips && (
        <Step n={++n} title="Remember the key tricks" hint="These highlights help you spot this problem next time.">
          <section className="neon-highlight" aria-label="Tips and tricks">
            <div className="mb-2 text-xs font-bold uppercase tracking-[0.25em] neon-text-lime">⚡ Tips &amp; Tricks · Key Highlights</div>
            <Markdown source={tips} baseDir={p.dir} />
          </section>
        </Step>
      )}

      {(p.code || p.java) && (
        <Step n={++n} title="Write the code yourself" hint="Try it from memory first, then open the solution to compare.">
          <Reveal label="Show the solution">
            <div className="p-4">
              <LangPanels
                cpp={p.code ? <><Code code={p.code} file={`${p.dir}/solution.cpp`} /><p className="mt-2 text-xs text-[var(--muted)]">Run: <code>g++ -std=c++17 solution.cpp -o sol &amp;&amp; ./sol</code></p></> : null}
                java={p.java ? <><Code code={p.java} lang="java" file={`${p.dir}/Solution.java`} /><p className="mt-2 text-xs text-[var(--muted)]">Run: <code>javac Solution.java &amp;&amp; java Solution</code></p></> : null}
              />
            </div>
          </Reveal>
        </Step>
      )}

      {s7 && (
        <Step n={++n} title="Go further (optional)" hint="Variations that interviewers like to ask.">
          <Markdown source={s7} baseDir={p.dir} />
        </Step>
      )}

      <div className="mt-10"><Quote quotes={getQuotes()} compact /></div>

      <div className="mt-8 flex justify-between gap-4 border-t border-[var(--border)] pt-6 text-sm">
        {prev ? <Link href={`/ftp/${section}/${prev.slug}`} className="hover:text-[var(--neon-cyan)]">← #{prev.number} {prev.title}</Link> : <span />}
        {next && <Link href={`/ftp/${section}/${next.slug}`} className="hover:text-[var(--neon-cyan)]">#{next.number} {next.title} →</Link>}
      </div>
    </div>
  );
}
