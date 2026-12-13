import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import { VISUALIZERS, VISUALIZER_LIST } from "@/viz/registry";
import { getAllProblems } from "@/lib/content";
import PlayerClient from "@/viz/PlayerClient";

export const dynamicParams = false;
export function generateStaticParams() {
  return VISUALIZER_LIST.map((v) => ({ slug: v.slug }));
}
export async function generateMetadata({ params }: PageProps<"/visualizer/[slug]">): Promise<Metadata> {
  const { slug } = await params;
  return { title: VISUALIZERS[slug]?.title ?? "Visualizer" };
}

export default async function VizPage({ params }: PageProps<"/visualizer/[slug]">) {
  const { slug } = await params;
  const v = VISUALIZERS[slug];
  if (!v) notFound();
  const prob = getAllProblems().find((p) => p.visualizer === slug);
  return (
    <div>
      <Link href="/visualizer" className="text-sm text-[var(--muted)] hover:text-[var(--accent)]">← All visualizers</Link>
      <h1 className="mt-2 text-3xl font-bold">{v.title}</h1>
      <p className="mt-2 max-w-3xl text-[var(--muted)]">{v.description}</p>
      {prob && (
        <p className="mt-2 text-sm">
          Full explanation: <Link className="text-[var(--accent)] underline" href={`/dsa/${prob.topic}/${prob.slug}`}>{prob.title}</Link>
        </p>
      )}
      <div className="mt-6"><PlayerClient slug={slug} /></div>
    </div>
  );
}
