"use client";

import { useSyncExternalStore, type ReactNode } from "react";

/** FTP-only solution language preference (C++ / Java), shared by every FTP page. */
type Lang = "cpp" | "java";
const KEY = "ftp-lang-v1";
const subs = new Set<() => void>();
const read = (): Lang => { try { return localStorage.getItem(KEY) === "java" ? "java" : "cpp"; } catch { return "cpp"; } };
const setLang = (l: Lang) => { try { localStorage.setItem(KEY, l); } catch {} subs.forEach((f) => f()); };
const subscribe = (f: () => void) => { subs.add(f); const on = (e: StorageEvent) => e.key === KEY && f(); window.addEventListener("storage", on); return () => { subs.delete(f); window.removeEventListener("storage", on); }; };
export const useLang = () => useSyncExternalStore(subscribe, read, () => "cpp" as Lang);

export function LangToggle({ size = "md" }: { size?: "sm" | "md" }) {
  const lang = useLang();
  const opts: [Lang, string][] = [["cpp", "C++"], ["java", "Java"]];
  return (
    <div role="radiogroup" aria-label="Solution language" className="inline-flex items-center gap-2">
      <span className={`text-[var(--muted)] ${size === "sm" ? "text-xs" : "text-sm"}`}>Language:</span>
      <div className="inline-flex overflow-hidden rounded-full border border-[var(--border)]">
        {opts.map(([v, label]) => (
          <button key={v} role="radio" aria-checked={lang === v} onClick={() => setLang(v)}
            className={`px-3 ${size === "sm" ? "py-0.5 text-xs" : "py-1 text-sm"} font-semibold transition ${lang === v ? "bg-[var(--accent)] text-[#05060a]" : "text-[var(--muted)] hover:text-[var(--text)]"}`}>
            {label}
          </button>
        ))}
      </div>
    </div>
  );
}

/** Shows the server-rendered block for the chosen language. */
export function LangPanels({ cpp, java }: { cpp: ReactNode; java: ReactNode | null }) {
  const lang = useLang();
  return (
    <div>
      <div className="mb-3"><LangToggle size="sm" /></div>
      <div hidden={lang !== "cpp"}>{cpp}</div>
      <div hidden={lang !== "java"}>{java ?? <p className="text-sm text-[var(--muted)]">Java solution coming soon.</p>}</div>
    </div>
  );
}
