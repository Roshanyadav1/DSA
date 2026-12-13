import type { Metadata } from "next";
import Link from "next/link";
import Markdown from "@/components/Markdown";
import { getGettingStarted } from "@/lib/content";

export const metadata: Metadata = { title: "Getting Started" };

export default function StartPage() {
  const g = getGettingStarted();
  return (
    <div className="mx-auto max-w-3xl pb-16">
      <h1 className="text-3xl font-bold">👋 {g?.title ?? "Getting Started"}</h1>
      <p className="mt-2 text-lg text-[var(--muted)]">{g?.summary}</p>
      {g && <article className="mt-6"><Markdown source={g.body} baseDir="guides" /></article>}
      <div className="card mt-10 flex flex-wrap items-center justify-between gap-4 p-6">
        <div>
          <div className="font-semibold">Ready?</div>
          <div className="text-sm text-[var(--muted)]">Your path shows exactly one next step.</div>
        </div>
        <Link href="/learn" className="btn btn-primary !px-6 !py-2.5 !text-base">Go to my next step →</Link>
      </div>
    </div>
  );
}
