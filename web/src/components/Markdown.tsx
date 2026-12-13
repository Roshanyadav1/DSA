import ReactMarkdown from "react-markdown";
import remarkGfm from "remark-gfm";
import rehypeHighlight from "rehype-highlight";
import rehypeSlug from "rehype-slug";
import Link from "next/link";
import { resolveRepoLink } from "@/lib/content";
import Mermaid from "./Mermaid";

/** Renders repo markdown. `baseDir` is the repo-relative folder of the source file (for links). */
export default function Markdown({ source, baseDir }: { source: string; baseDir: string }) {
  return (
    <div className="prose max-w-none">
      <ReactMarkdown
        remarkPlugins={[remarkGfm]}
        rehypePlugins={[rehypeSlug, [rehypeHighlight, { detect: false, ignoreMissing: true, plainText: ["mermaid", "text"] }]]}
        components={{
          a({ href = "", children }) {
            const route = resolveRepoLink(href, baseDir);
            if (route) return <Link href={route}>{children}</Link>;
            const external = /^https?:/.test(href);
            return <a href={href} {...(external ? { target: "_blank", rel: "noreferrer" } : {})}>{children}</a>;
          },
          pre({ children, node }) {
            const code = node?.children?.[0];
            if (code && code.type === "element" && Array.isArray(code.properties?.className) &&
                (code.properties.className as string[]).includes("language-mermaid")) {
              const text = code.children.map((c) => ("value" in c ? c.value : "")).join("");
              return <Mermaid chart={text} />;
            }
            return <pre>{children}</pre>;
          },
          input(props) {
            return <input {...props} disabled={false} readOnly className="mr-2 accent-[var(--accent)]" />;
          },
        }}
      >
        {source}
      </ReactMarkdown>
    </div>
  );
}
