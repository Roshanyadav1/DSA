import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import Markdown from "@/components/Markdown";
import Code from "@/components/Code";
import { SolvedToggle } from "@/components/Progress";
import { extractSection, getProblem, getQuotes, getTopic, getTopics } from "@/lib/content";
import Step, { Reveal } from "@/components/Step";
import Quote from "@/components/Quote";
import { VISUALIZERS } from "@/viz/registry";
import PlayerClient from "@/viz/PlayerClient";

export const dynamicParams = false;
export function generateStaticParams() {
  return getTopics().flatMap((t) => t.problems.map((p) => ({ topic: t.slug, problem: p.slug })));
}
export async function generateMetadata({ params }: PageProps<"/dsa/[topic]/[problem]">): Promise<Metadata> {
  const { topic, problem } = await params;
  return { title: getProblem(topic, problem)?.title ?? "Problem" };
}

export default async function ProblemPage({ params }: PageProps<"/dsa/[topic]/[problem]">) {
  const { topic: tSlug, problem: pSlug } = await params;
  const p = getProblem(tSlug, pSlug);
  if (!p) notFound();
  const topic = getTopics().find((t) => t.slug === tSlug)!;
  const i = topic.problems.findIndex((x) => x.slug === pSlug);
  const prev = topic.problems[i - 1], next = topic.problems[i + 1];
  const hasViz = p.visualizer && VISUALIZERS[p.visualizer];
  const tips = getTopic(tSlug)?.tips;
  // split the write-up into learner-ordered steps
  let rest = p.body;
  const take = (h: string) => { const r = extractSection(rest, h); rest = r.rest; return r.section ? `## ${h}\n\n${r.section}\n\n` : ""; };
  const s1 = take("Problem") + take("Examples") + take("Constraints");
  const s3 = take("Intuition") + take("Approach 1: Brute Force") + take("Approach 2: Optimal") + take("Dry Run");
  const s4 = take("Complexity") + take("Edge Cases");
  const s6 = take("Follow-ups & Interview Tips") + take("Related Problems");
  const leftover = rest.trim();
  let n = 0;

  return (
    <div className="mx-auto max-w-5xl">
      <Link href={`/dsa/${tSlug}?tab=problems`} className="text-sm text-[var(--muted)] hover:text-[var(--accent)]">← {topic.title}</Link>
      <div className="mt-2 flex flex-wrap items-center gap-3">
        <h1 className="text-3xl font-bold">{p.title}</h1>
        <span className={`chip diff-${p.difficulty}`}>{p.difficulty}</span>
      </div>
      <div className="mt-3 flex flex-wrap items-center gap-2">
        {p.patterns.map((x) => <span key={x} className="chip">#{x}</span>)}
        {p.companies.length > 0 && <span className="text-xs text-[var(--muted)]">Asked at: {p.companies.join(", ")}</span>}
        <span className="flex-1" />
        {p.leetcode && <a href={p.leetcode} target="_blank" rel="noreferrer" className="btn">Solve on LeetCode ↗</a>}
        <SolvedToggle id={`${tSlug}/${pSlug}`} />
      </div>

      <Step n={++n} title="Understand the problem" hint="Read it slowly. Work through the example by hand before going further.">
        <Markdown source={s1} baseDir={p.dir} />
      </Step>

      {hasViz && (
        <Step n={++n} title="Watch it work" hint="Press ▶ Play, or use ◀ ▶ to go one step at a time. Watch the highlighted code line.">
          <PlayerClient slug={p.visualizer!} compact />
        </Step>
      )}

      <Step n={++n} title="Think it through" hint="Start with the simple idea, then see how the better one works. The dry-run table traces it line by line.">
        <Markdown source={s3 + leftover} baseDir={p.dir} />
        {tips && (
          <details className="card mt-4 p-4 [&_.prose_h2]:hidden">
            <summary className="cursor-pointer font-semibold">💡 {topic.title} tips &amp; tricks</summary>
            <div className="mt-3"><Markdown source={tips} baseDir={topic.dir} /></div>
          </details>
        )}
      </Step>

      {s4 && (
        <Step n={++n} title="Check speed & edge cases" hint="How fast is it, how much memory does it use, and which inputs could break it?">
          <Markdown source={s4} baseDir={p.dir} />
        </Step>
      )}

      {p.code && (
        <Step n={++n} title="Write the code yourself" hint="Close this page, write it from memory, then open the solution to compare.">
          <Reveal label="Show the C++ solution">
            <Code code={p.code} file={`${p.dir}/solution.cpp`} />
            <p className="px-4 py-2 text-xs text-[var(--muted)]">Run locally: <code>g++ -std=c++17 solution.cpp -o sol &amp;&amp; ./sol</code></p>
          </Reveal>
          {p.leetcode && <p className="mt-3 text-sm">Then submit it on <a className="text-[var(--accent)] underline" href={p.leetcode} target="_blank" rel="noreferrer">LeetCode ↗</a> and press <b>Mark as solved</b> above.</p>}
        </Step>
      )}

      {s6 && (
        <Step n={++n} title="Go further (optional)" hint="Variations that interviewers like to ask.">
          <Markdown source={s6} baseDir={p.dir} />
        </Step>
      )}

      <div className="mt-10"><Quote quotes={getQuotes()} compact /></div>

      <div className="mt-8 flex justify-between gap-4 border-t border-[var(--border)] pt-6 text-sm">
        {prev ? <Link href={`/dsa/${tSlug}/${prev.slug}`} className="hover:text-[var(--accent)]">← {prev.title}</Link> : <span />}
        {next && <Link href={`/dsa/${tSlug}/${next.slug}`} className="hover:text-[var(--accent)]">{next.title} →</Link>}
      </div>
    </div>
  );
}
