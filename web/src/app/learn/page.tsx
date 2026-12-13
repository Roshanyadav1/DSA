import type { Metadata } from "next";
import Link from "next/link";
import LearnPath from "@/components/LearnPath";
import { getLearningPath } from "@/lib/content";

export const metadata: Metadata = { title: "Start Here: Your Learning Path" };

export default function LearnPage() {
  return (
    <div className="mx-auto max-w-3xl pb-10">
      <h1 className="text-3xl font-bold">Your learning path</h1>
      <p className="mt-2 text-[var(--muted)]">
        One step at a time. Do the step below, press <b>✓ Done · Next step</b>, and the path moves you forward. Each step builds on the one before, so try not to skip ahead.
      </p>
      <div className="mt-6"><LearnPath stages={getLearningPath()} /></div>
      <p className="mt-8 text-center text-xs text-[var(--muted)]">
        Prefer a calendar? See the <Link href="/roadmap" className="underline">20-week roadmap</Link>. New to programming? Read <Link href="/start" className="underline">Getting Started</Link>.
      </p>
    </div>
  );
}
