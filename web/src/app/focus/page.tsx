import type { Metadata } from "next";
import FocusGarden from "@/components/focus/FocusGarden";

export const metadata: Metadata = { title: "Focus Garden" };

export default function FocusPage() {
  return (
    <div className="mx-auto max-w-5xl">
      <h1 className="text-3xl font-bold">🌱 Focus Garden</h1>
      <p className="mt-2 max-w-2xl text-[var(--muted)]">A calm study timer. Plant a seed, focus until it blooms, and grow a garden one session at a time.</p>
      <div className="mt-8"><FocusGarden /></div>
    </div>
  );
}
