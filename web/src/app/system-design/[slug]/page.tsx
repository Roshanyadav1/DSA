import type { Metadata } from "next";
import Link from "next/link";
import { notFound } from "next/navigation";
import Markdown from "@/components/Markdown";
import { getChapter, getChapters } from "@/lib/content";

export const dynamicParams = false;
export function generateStaticParams() {
  return getChapters().map((c) => ({ slug: c.slug }));
}
export async function generateMetadata({ params }: PageProps<"/system-design/[slug]">): Promise<Metadata> {
  const { slug } = await params;
  return { title: getChapter(slug)?.title ?? "System Design" };
}

export default async function ChapterPage({ params }: PageProps<"/system-design/[slug]">) {
  const { slug } = await params;
  const c = getChapter(slug);
  if (!c) notFound();
  const all = getChapters();
  const i = all.findIndex((x) => x.slug === slug);
  const prev = all[i - 1], next = all[i + 1];
  const headings = [...c.body.matchAll(/^## (.+)$/gm)].map((m) => m[1].trim());
  const slugify = (s: string) => s.toLowerCase().replace(/[^\w\s-]/g, "").trim().replace(/\s+/g, "-");

  return (
    <div className="grid gap-10 lg:grid-cols-[220px_1fr]">
      <aside className="hidden lg:block">
        <nav className="sticky top-20 max-h-[calc(100vh-6rem)] space-y-0.5 overflow-y-auto text-sm">
          {all.map((x) => (
            <Link key={x.slug} href={`/system-design/${x.slug}`}
              className={`block rounded-md px-2 py-1 ${x.slug === slug ? "bg-[var(--accent-soft)] font-medium text-[var(--accent)]" : "text-[var(--muted)] hover:text-[var(--text)]"}`}>
              {x.title}
            </Link>
          ))}
        </nav>
      </aside>
      <div className="min-w-0 max-w-4xl">
        <Link href="/system-design" className="text-sm text-[var(--muted)] hover:text-[var(--accent)]">← {c.section}</Link>
        <h1 className="mt-2 text-3xl font-bold">{c.title}</h1>
        {c.summary && <p className="mt-2 text-[var(--muted)]">{c.summary}</p>}
        {headings.length > 2 && (
          <div className="card mt-6 p-4 text-sm">
            <div className="mb-2 font-semibold">On this page</div>
            <div className="grid gap-x-6 gap-y-1 sm:grid-cols-2">
              {headings.map((h) => <a key={h} href={`#${slugify(h)}`} className="text-[var(--muted)] hover:text-[var(--accent)]">{h}</a>)}
            </div>
          </div>
        )}
        <article className="mt-6"><Markdown source={c.body.replace(/^# .+\n/, "")} baseDir="system-design" /></article>
        <div className="mt-12 flex justify-between gap-4 border-t border-[var(--border)] pt-6 text-sm">
          {prev ? <Link href={`/system-design/${prev.slug}`} className="hover:text-[var(--accent)]">← {prev.title}</Link> : <span />}
          {next && <Link href={`/system-design/${next.slug}`} className="hover:text-[var(--accent)]">{next.title} →</Link>}
        </div>
      </div>
    </div>
  );
}
