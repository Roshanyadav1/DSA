"use client";

import { useEffect, useState, type ReactNode } from "react";

/** Tabs whose content is fully server-rendered; the active tab is mirrored to ?tab= */
export default function Tabs({ tabs, stepper = false }: { tabs: { id: string; label: string; content: ReactNode }[]; stepper?: boolean }) {
  const [active, setActive] = useState(tabs[0].id);
  useEffect(() => {
    const sync = () => {
      const t = new URLSearchParams(window.location.search).get("tab");
      if (t && tabs.some((x) => x.id === t)) setActive(t);
    };
    sync();
    window.addEventListener("popstate", sync);
    return () => window.removeEventListener("popstate", sync);
  }, [tabs]);
  const select = (id: string, scroll = false) => {
    setActive(id);
    const url = new URL(window.location.href);
    url.searchParams.set("tab", id);
    window.history.replaceState(window.history.state, "", url);
    window.dispatchEvent(new Event("tabchange"));
    if (scroll) window.scrollTo({ top: 0, behavior: "smooth" });
  };
  return (
    <div>
      <div role="tablist" className="sticky top-14 z-10 -mx-1 mb-6 flex gap-1 overflow-x-auto border-b border-[var(--border)] bg-[var(--bg)] px-1">
        {tabs.map((t) => (
          <button key={t.id} role="tab" aria-selected={active === t.id} onClick={() => select(t.id)}
            className={`whitespace-nowrap border-b-2 px-4 py-2.5 text-sm font-medium transition-colors ${active === t.id ? "border-[var(--accent)] text-[var(--accent)]" : "border-transparent text-[var(--muted)] hover:text-[var(--text)]"}`}>
            {stepper && <span className={`mr-1.5 inline-grid h-5 w-5 place-items-center rounded-full text-[11px] font-bold ${active === t.id ? "bg-[var(--accent)] text-white" : "bg-[var(--surface-2)]"}`}>{tabs.indexOf(t) + 1}</span>}
            {t.label}
          </button>
        ))}
      </div>
      {tabs.map((t, i) => (
        <div key={t.id} role="tabpanel" hidden={active !== t.id}>
          {t.content}
          {stepper && (
            <div className="mt-10 flex items-center justify-between gap-3 border-t border-[var(--border)] pt-5">
              {i > 0 ? <button className="btn" onClick={() => select(tabs[i - 1].id, true)}>← {tabs[i - 1].label}</button> : <span />}
              {i < tabs.length - 1 && (
                <button className="btn btn-primary" onClick={() => select(tabs[i + 1].id, true)}>
                  Next step: {tabs[i + 1].label} →
                </button>
              )}
            </div>
          )}
        </div>
      ))}
    </div>
  );
}
