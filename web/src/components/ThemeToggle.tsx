"use client";

export default function ThemeToggle() {
  const flip = () => {
    const root = document.documentElement;
    const cur = root.dataset.theme ?? (matchMedia("(prefers-color-scheme: dark)").matches ? "dark" : "light");
    const next = cur === "dark" ? "light" : "dark";
    root.dataset.theme = next;
    try { localStorage.setItem("theme", next); } catch {}
  };
  return <button onClick={flip} className="btn !px-2.5" aria-label="Toggle dark mode" title="Toggle theme">◐</button>;
}
