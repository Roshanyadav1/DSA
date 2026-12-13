import Markdown from "./Markdown";

/** Highlighted source file (reuses the markdown pipeline for highlight.js). */
export default function Code({ code, lang = "cpp", file }: { code: string; lang?: string; file?: string }) {
  return (
    <div className="card overflow-hidden">
      {file && <div className="border-b border-[var(--border)] bg-[var(--surface-2)] px-4 py-2 font-mono text-xs text-[var(--muted)]">{file}</div>}
      <div className="[&_.prose_pre]:m-0 [&_.prose_pre]:rounded-none [&_.prose_pre]:border-0">
        <Markdown source={"```" + lang + "\n" + code.replace(/```/g, "ˋˋˋ") + "\n```"} baseDir="" />
      </div>
    </div>
  );
}
