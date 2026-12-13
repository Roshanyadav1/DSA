import type { ReactNode } from "react";

/** A numbered learning step on problem pages. */
export default function Step({ n, title, hint, children, id }: { n: number; title: string; hint?: string; children: ReactNode; id?: string }) {
  return (
    <section id={id} className="relative mt-10 scroll-mt-20 border-l-2 border-[var(--border)] pl-6 sm:pl-8">
      <span className="absolute -left-[15px] top-0 grid h-7 w-7 place-items-center rounded-full bg-[var(--accent)] text-xs font-bold text-white shadow ring-4 ring-[var(--bg)]">{n}</span>
      <h2 className="text-xl font-bold leading-7">{title}</h2>
      {hint && <p className="mt-0.5 text-sm text-[var(--muted)]">{hint}</p>}
      <div className="step-body mt-3">{children}</div>
    </section>
  );
}

/** "Try it yourself first" wrapper that hides the solution until opened. */
export function Reveal({ label, children }: { label: string; children: ReactNode }) {
  return (
    <details className="group card overflow-hidden">
      <summary className="flex cursor-pointer list-none items-center justify-between gap-3 p-4 font-semibold">
        <span>🔒 {label}</span>
        <span className="text-sm font-normal text-[var(--muted)] group-open:hidden">Tried it? Click to show</span>
        <span className="hidden text-sm font-normal text-[var(--muted)] group-open:inline">Hide</span>
      </summary>
      <div className="border-t border-[var(--border)]">{children}</div>
    </details>
  );
}
