"use client";

import Link from "next/link";
import { usePathname, useRouter } from "next/navigation";
import { useEffect, useState } from "react";
import { setDone, useSolved } from "./Progress";

export interface FlatStep { id: string; title: string; href: string; stage: string }

const DEFAULT_TAB: [RegExp, string][] = [[/^\/dsa\/[^/]+$/, "theory"], [/^\/faang$/, "questions"]];
function keyOf(href: string, origin = "http://x") {
  const u = new URL(href, origin);
  const def = DEFAULT_TAB.find(([re]) => re.test(u.pathname))?.[1];
  const tab = def ? u.searchParams.get("tab") ?? def : "";
  return `${u.pathname}${tab ? `?tab=${tab}` : ""}`;
}

/** Bottom bar shown on any page that is a step of the learning path. */
export default function PathBar({ steps }: { steps: FlatStep[] }) {
  const pathname = usePathname();
  const router = useRouter();
  const done = useSolved();
  const [key, setKey] = useState<string | null>(null);
  const [hidden, setHidden] = useState(false);

  useEffect(() => {
    const update = () => setKey(keyOf(window.location.pathname + window.location.search));
    update();
    window.addEventListener("tabchange", update);
    window.addEventListener("popstate", update);
    return () => { window.removeEventListener("tabchange", update); window.removeEventListener("popstate", update); };
  }, [pathname]);

  if (!key || hidden || pathname === "/learn") return null;
  const idx = steps.findIndex((s) => !/^https?:/.test(s.href) && keyOf(s.href) === key);
  if (idx === -1) return null;
  const step = steps[idx], next = steps[idx + 1];
  const isDone = done.includes(step.id);
  const goNext = () => {
    setDone(step.id, true);
    if (!next) return router.push("/learn");
    if (/^https?:/.test(next.href)) { window.open(next.href, "_blank"); router.push("/learn"); return; }
    router.push(next.href);
  };

  return (
    <div className="fixed inset-x-0 bottom-3 z-30 flex justify-center px-3" role="region" aria-label="Learning path">
      <div className="flex w-full max-w-3xl items-center gap-3 rounded-2xl border border-[var(--border)] bg-[color-mix(in_srgb,var(--surface)_92%,transparent)] p-2.5 pl-4 shadow-lg backdrop-blur">
        <Link href="/learn" className="min-w-0 flex-1" title="Open your learning path">
          <div className="text-[11px] font-semibold uppercase tracking-wider text-[var(--accent)]">Step {idx + 1} of {steps.length} · {step.stage}</div>
          <div className="truncate text-sm font-medium">{isDone ? "✓ " : ""}{step.title}</div>
        </Link>
        <button onClick={goNext} className="btn btn-primary shrink-0 whitespace-nowrap">{next ? (isDone ? "Next step →" : "✓ Done · Next step") : "✓ Finish"}</button>
        <button onClick={() => setHidden(true)} className="btn shrink-0 !px-2" aria-label="Hide learning path bar">✕</button>
      </div>
    </div>
  );
}
