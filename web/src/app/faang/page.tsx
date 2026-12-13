import type { Metadata } from "next";
import Link from "next/link";
import Markdown from "@/components/Markdown";
import Tabs from "@/components/Tabs";
import FaangQuestions from "@/components/FaangQuestions";
import { getFaangDoc, getFaangQuestions } from "@/lib/content";

export const metadata: Metadata = { title: "FAANG Interview Prep" };

export default function FaangPage() {
  const intro = getFaangDoc("README");
  const top = getFaangDoc("top-questions");
  const questions = getFaangQuestions();
  const notes = top?.body.split(/^## Notes per company/m)[1];
  const doc = (n: "interview-process" | "practice-routine" | "behavioral") => {
    const d = getFaangDoc(n);
    return d ? <Markdown source={d.body} baseDir="faang" /> : null;
  };
  const steps = [
    { n: 1, t: "Solve the ⭐ Top 15", d: "The problems that come up again and again at every company.", tab: "questions" },
    { n: 2, t: "Practice like it's real", d: "45-minute timer, talk out loud, test your own code.", tab: "practice" },
    { n: 3, t: "Know the interview day", d: "How the rounds work, and 6 behavioral stories to prepare.", tab: "interview" },
  ];
  return (
    <div className="mx-auto max-w-5xl">
      <h1 className="text-3xl font-bold">FAANG Interview Prep</h1>
      <p className="mt-2 max-w-2xl text-[var(--muted)]">{intro?.summary}</p>

      <div className="mt-6 grid gap-3 sm:grid-cols-3">
        {steps.map((s) => (
          <Link key={s.n} href={`/faang?tab=${s.tab}`} className="card group flex gap-3 p-4 transition hover:border-[var(--accent)]">
            <span className="grid h-8 w-8 shrink-0 place-items-center rounded-full bg-[var(--accent)] text-sm font-bold text-white">{s.n}</span>
            <span>
              <span className="block font-semibold group-hover:text-[var(--accent)]">{s.t}</span>
              <span className="text-sm text-[var(--muted)]">{s.d}</span>
            </span>
          </Link>
        ))}
      </div>

      <div className="mt-8">
        <Tabs tabs={[
          { id: "questions", label: `⭐ Questions (${questions.length})`, content: (
            <div className="space-y-8">
              <FaangQuestions questions={questions} />
              {notes && (
                <details className="card p-4">
                  <summary className="cursor-pointer font-semibold">Company notes &amp; sources</summary>
                  <div className="mt-3"><Markdown source={"## Notes per company" + notes} baseDir="faang" /></div>
                </details>
              )}
            </div>
          ) },
          { id: "interview", label: "🗓 Interview Day", content: doc("interview-process") },
          { id: "practice", label: "🎯 Practice Routine", content: doc("practice-routine") },
          { id: "behavioral", label: "💬 Behavioral", content: doc("behavioral") },
        ]} />
      </div>
    </div>
  );
}
