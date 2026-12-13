import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import Markdown from "@/components/Markdown";
import Tabs from "@/components/Tabs";
import { SolvedDot } from "@/components/Progress";
import { getTopic, getTopics } from "@/lib/content";

export const dynamicParams = false;
export function generateStaticParams() {
  return getTopics().map((t) => ({ topic: t.slug }));
}
export async function generateMetadata({ params }: PageProps<"/dsa/[topic]">): Promise<Metadata> {
  const { topic } = await params;
  return { title: getTopic(topic)?.title ?? "Topic" };
}

export default async function TopicPage({ params }: PageProps<"/dsa/[topic]">) {
  const { topic: slug } = await params;
  const topic = getTopic(slug);
  if (!topic) notFound();
  const all = getTopics();
  const idx = all.findIndex((t) => t.slug === slug);
  const prev = all[idx - 1], next = all[idx + 1];

  const problems = (
    <div className="space-y-2">
      {topic.problems.map((p) => (
        <Link key={p.slug} href={`/dsa/${topic.slug}/${p.slug}`}
          className="card flex items-center gap-3 px-4 py-3 transition hover:border-[var(--accent)]">
          <SolvedDot id={`${topic.slug}/${p.slug}`} />
          <span className="w-6 font-mono text-xs text-[var(--muted)]">{p.order}</span>
          <span className="flex-1 font-medium">{p.title}</span>
          {p.visualizer && <span className="chip" title="Has animation">▶ animated</span>}
          <span className="hidden gap-1 md:flex">{p.patterns.slice(0, 2).map((x) => <span key={x} className="chip">{x}</span>)}</span>
          <span className={`chip diff-${p.difficulty}`}>{p.difficulty}</span>
        </Link>
      ))}
    </div>
  );

  const tabs = [
    { id: "theory", label: "Learn", content: <Markdown source={topic.theory} baseDir={topic.dir} /> },
    ...(topic.tips ? [{ id: "tips", label: "Tips", content: <Markdown source={topic.tips} baseDir={topic.dir} /> }] : []),
    { id: "problems", label: `Solve (${topic.problems.length})`, content: (
      <div>
        <p className="mb-4 text-sm text-[var(--muted)]">Solve these in order. They go from Easy to Hard, and each one builds on the one before.</p>
        {problems}
      </div>
    ) },
    ...(topic.practice ? [{ id: "practice", label: "Practice more", content: <Markdown source={topic.practice} baseDir={topic.dir} /> }] : []),
    ...(topic.interview ? [{ id: "interview", label: "Check yourself", content: <Markdown source={topic.interview} baseDir={topic.dir} /> }] : []),
  ];

  return (
    <div className="mx-auto max-w-4xl">
      <Link href="/dsa" className="text-sm text-[var(--muted)] hover:text-[var(--accent)]">← All topics</Link>
      <div className="mt-2 flex flex-wrap items-baseline gap-3">
        <h1 className="text-3xl font-bold">{topic.title}</h1>
        {topic.week && <span className="chip">{topic.week}</span>}
      </div>
      {topic.summary && <p className="mt-2 text-[var(--muted)]">{topic.summary}</p>}
      <div className="mt-6">
        <Tabs tabs={tabs} stepper />
      </div>
      <div className="mt-12 flex justify-between gap-4 border-t border-[var(--border)] pt-6 text-sm">
        {prev ? <Link href={`/dsa/${prev.slug}`} className="hover:text-[var(--accent)]">← {prev.title}</Link> : <span />}
        {next && <Link href={`/dsa/${next.slug}`} className="hover:text-[var(--accent)]">{next.title} →</Link>}
      </div>
    </div>
  );
}
