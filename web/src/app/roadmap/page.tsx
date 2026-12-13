import type { Metadata } from "next";
import Markdown from "@/components/Markdown";
import { getRoadmap } from "@/lib/content";

export const metadata: Metadata = { title: "Roadmap" };

export default function RoadmapPage() {
  const r = getRoadmap();
  if (!r) return <p>roadmap/ROADMAP.md not found.</p>;
  return (
    <article className="mx-auto max-w-4xl">
      <Markdown source={r.body} baseDir="roadmap" />
    </article>
  );
}
