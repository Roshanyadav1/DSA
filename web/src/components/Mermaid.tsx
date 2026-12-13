"use client";

import { useEffect, useId, useState } from "react";

export default function Mermaid({ chart }: { chart: string }) {
  const id = useId().replace(/[^a-zA-Z0-9]/g, "");
  const [svg, setSvg] = useState<string | null>(null);
  const [err, setErr] = useState<string | null>(null);

  useEffect(() => {
    let cancelled = false;
    (async () => {
      const mermaid = (await import("mermaid")).default;
      const dark = document.documentElement.dataset.theme === "dark" ||
        (document.documentElement.dataset.theme !== "light" && matchMedia("(prefers-color-scheme: dark)").matches);
      mermaid.initialize({ startOnLoad: false, theme: dark ? "dark" : "neutral", securityLevel: "strict", fontFamily: "inherit" });
      try {
        const { svg } = await mermaid.render(`m${id}`, chart.trim());
        if (!cancelled) setSvg(svg);
      } catch (e) {
        if (!cancelled) setErr(e instanceof Error ? e.message : String(e));
      }
    })();
    return () => { cancelled = true; };
  }, [chart, id]);

  if (err) return <pre title={err}>{chart}</pre>;
  if (!svg) return <div className="my-4 h-40 animate-pulse rounded-xl bg-[var(--surface-2)]" />;
  return <div className="my-5 flex justify-center overflow-x-auto rounded-xl border border-[var(--border)] bg-[var(--surface)] p-4 [&_svg]:max-w-full" dangerouslySetInnerHTML={{ __html: svg }} />;
}
