import type { Metadata } from "next";
import Markdown from "@/components/Markdown";
import PracticeSheet from "@/components/PracticeSheet";
import { getPracticeSheet } from "@/lib/content";

export const metadata: Metadata = { title: "Practice Sheet" };

export default function PracticePage() {
  const { intro, concepts } = getPracticeSheet();
  return (
    <div>
      <h1 className="text-3xl font-bold">Concept-wise Practice Sheet</h1>
      <details className="card mt-4 p-4 text-sm">
        <summary className="cursor-pointer font-semibold">How to use this sheet (and where Striver&apos;s sheets fit in)</summary>
        <div className="mt-2"><Markdown source={intro} baseDir="practice-sheet" /></div>
      </details>
      <div className="mt-6"><PracticeSheet concepts={concepts} /></div>
    </div>
  );
}
