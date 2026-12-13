import type { Metadata } from "next";
import Link from "next/link";
import Markdown from "@/components/Markdown";
import Quote from "@/components/Quote";
import { getGuide, getQuotes, getTopics } from "@/lib/content";

export const metadata: Metadata = { title: "Tips & Tricks" };

export default function TipsPage() {
  const tips = getGuide("TIPS_AND_TRICKS");
  const motivation = getGuide("MOTIVATION");
  const topics = getTopics();
  return (
    <div className="mx-auto max-w-4xl space-y-8">
      <Quote quotes={getQuotes()} />
      {tips && <article><Markdown source={tips.body} baseDir="guides" /></article>}
      <section className="card p-5">
        <h2 className="mb-3 text-lg font-semibold">Topic-specific tips</h2>
        <div className="flex flex-wrap gap-2">
          {topics.map((t) => (
            <Link key={t.slug} href={`/dsa/${t.slug}?tab=tips`} className="chip hover:text-[var(--accent)]">💡 {t.title}</Link>
          ))}
        </div>
      </section>
      {motivation && (
        <article id="motivation" className="scroll-mt-20">
          <Markdown source={motivation.body.replace(/^## Quotes[\s\S]*?(?=^## )/m, "")} baseDir="guides" />
        </article>
      )}
    </div>
  );
}
