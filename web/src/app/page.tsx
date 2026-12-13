import Link from "next/link";
import { getAllProblems, getChapters, getFtpSections, getQuotes, getTopics } from "@/lib/content";
import Quote from "@/components/Quote";
import { VISUALIZER_LIST } from "@/viz/registry";
import { ProgressBar } from "@/components/Progress";

export default function Home() {
  const topics = getTopics();
  const problems = getAllProblems();
  const chapters = getChapters();
  const stats = [
    { n: topics.length, l: "DSA topics" },
    { n: problems.length, l: "Explained problems" },
    { n: VISUALIZER_LIST.length, l: "Animated visualizers" },
    { n: chapters.length, l: "System design chapters" },
  ];
  const cards = [
    { href: "/learn", t: "★ Learning path", d: "A guided path that shows one step at a time, from setup to interview-ready." },
    { href: "/dsa", t: "Study DSA topics", d: "Theory, patterns and templates, problems, practice sets and interview Q&A for each topic." },
    { href: "/visualizer", t: "Watch algorithms run", d: "Step through every pointer move, swap and DP cell, using your own inputs." },
    { href: "/faang", t: "FAANG interview prep", d: "The ~45 questions that keep coming up at Google, Meta, Amazon, Apple and Netflix, starting with a Top 15, plus how real interviews run." },
    { href: "/focus", t: "🌱 Focus Garden", d: "A calm study timer: plant a seed, focus until it blooms, and grow a garden one session at a time." },
    { href: "/tips", t: "Tips & tricks", d: "A step-by-step method for any problem, keyword-to-pattern cheat sheets, C++ tricks, and what to do when you're stuck." },
    { href: "/system-design", t: "Learn system design", d: "Fundamentals, building blocks, case studies with diagrams, and a framework for the interview." },
  ];
  return (
    <div className="space-y-10">
      <section className="pt-4">
        <h1 className="max-w-3xl text-4xl font-bold leading-tight tracking-tight sm:text-5xl">
          Learn data structures, algorithms &amp; system design <span className="text-[var(--accent)]">by seeing them run.</span>
        </h1>
        <p className="mt-4 max-w-2xl text-lg text-[var(--muted)]">
          No experience needed. Follow one small step at a time: learn an idea, watch it animated, then solve a problem yourself. The path always shows you exactly what to do next.
        </p>
        <div className="mt-6 flex flex-wrap gap-3">
          <Link href="/learn" className="btn btn-primary !px-6 !py-3 !text-base">★ Start learning, step by step →</Link>
          <Link href="/start" className="btn !px-5 !py-3 !text-base">New to coding? Read this first</Link>
        </div>
      </section>

      <Quote quotes={getQuotes()} />

      <Link href="/ftp" className="neon neon-card block p-6 sm:p-8">
        <div className="text-xs font-semibold uppercase tracking-[0.3em] neon-text-pink">FTP Career Plan</div>
        <div className="mt-2 text-2xl font-extrabold sm:text-3xl">
          <span className="neon-text">{getFtpSections().reduce((a, s) => a + s.problems.length, 0)}</span> DSA interview questions, with neon animations
        </div>
        <p className="mt-2 text-sm text-[var(--muted)]">Arrays → Strings → Linked List → Stack &amp; Queue → Recursion → Searching &amp; Sorting → Trees → Graphs → DP → Misc. Open the plan →</p>
      </Link>

      <section className="grid grid-cols-2 gap-3 md:grid-cols-4">
        {stats.map((s) => (
          <div key={s.l} className="card p-4">
            <div className="text-3xl font-bold">{s.n}</div>
            <div className="text-sm text-[var(--muted)]">{s.l}</div>
          </div>
        ))}
      </section>

      <section className="card p-5">
        <ProgressBar ids={problems.map((p) => `${p.topic}/${p.slug}`)} label="Your progress (stored in this browser)" />
      </section>

      <section className="grid gap-4 md:grid-cols-2">
        {cards.map((c) => (
          <Link key={c.href} href={c.href} className="card group p-6 transition hover:border-[var(--accent)]">
            <div className="text-lg font-semibold group-hover:text-[var(--accent)]">{c.t} →</div>
            <p className="mt-1 text-sm text-[var(--muted)]">{c.d}</p>
          </Link>
        ))}
      </section>
    </div>
  );
}
