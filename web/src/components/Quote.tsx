"use client";

import { useEffect, useState } from "react";

/** Shows a motivational quote: the "quote of the day" first, then a new one on each click. */
export default function Quote({ quotes, compact = false }: { quotes: string[]; compact?: boolean }) {
  const [i, setI] = useState(0);
  useEffect(() => {
    const day = Math.floor(Date.now() / 86_400_000);
    setI(day % Math.max(1, quotes.length));
  }, [quotes.length]);
  if (!quotes.length) return null;
  return (
    <figure className={`card relative flex items-start gap-3 overflow-hidden ${compact ? "p-4" : "p-5"}`}>
      <span aria-hidden className="select-none text-4xl leading-none text-[var(--accent)] opacity-60">“</span>
      <blockquote className={`flex-1 ${compact ? "text-sm" : "text-base sm:text-lg"} font-medium italic`}>
        {quotes[i]}
        <figcaption className="mt-1 text-xs not-italic text-[var(--muted)]">Daily motivation</figcaption>
      </blockquote>
      <button onClick={() => setI((x) => (x + 1) % quotes.length)} className="btn !px-2 text-xs" title="Show another quote" aria-label="Show another quote">↻</button>
    </figure>
  );
}
