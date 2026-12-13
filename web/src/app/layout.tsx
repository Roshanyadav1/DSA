import type { Metadata } from "next";
import { Geist, Geist_Mono } from "next/font/google";
import Link from "next/link";
import ThemeToggle from "@/components/ThemeToggle";
import HeaderTimer from "@/components/focus/HeaderTimer";
import PathBar from "@/components/PathBar";
import { getLearningPath } from "@/lib/content";
import "./globals.css";

const geistSans = Geist({ variable: "--font-geist-sans", subsets: ["latin"] });
const geistMono = Geist_Mono({ variable: "--font-geist-mono", subsets: ["latin"] });

export const metadata: Metadata = {
  title: { default: "AlgoAtlas — DSA & System Design", template: "%s · AlgoAtlas" },
  description: "Structured DSA roadmap with animated problem walkthroughs, practice sets, interview questions and a system design guide.",
};

const NAV = [
  { href: "/learn", label: "★ Start Here", primary: true },
  { href: "/dsa", label: "DSA" },
  { href: "/ftp", label: "⚡ FTP Plan", neon: true },
  { href: "/practice", label: "Practice Sheet" },
  { href: "/faang", label: "FAANG" },
  { href: "/visualizer", label: "Visualizer" },
  { href: "/system-design", label: "System Design" },
];

const themeScript = `try{var t=localStorage.getItem('theme');if(t)document.documentElement.dataset.theme=t}catch(e){}`;

export default function RootLayout({ children }: Readonly<{ children: React.ReactNode }>) {
  return (
    <html lang="en" suppressHydrationWarning>
      <head>
        <script dangerouslySetInnerHTML={{ __html: themeScript }} />
      </head>
      <body className={`${geistSans.variable} ${geistMono.variable} min-h-screen font-sans antialiased`}>
        <header className="sticky top-0 z-20 border-b border-[var(--border)] bg-[color-mix(in_srgb,var(--bg)_85%,transparent)] backdrop-blur">
          <div className="mx-auto flex h-14 max-w-7xl items-center gap-2 px-4">
            <Link href="/" className="mr-4 flex items-center gap-2 font-bold">
              <span className="grid h-7 w-7 place-items-center rounded-lg bg-[var(--accent)] text-sm text-white">A</span>
              <span className="hidden sm:inline">AlgoAtlas</span>
            </Link>
            <nav className="flex flex-1 gap-1 overflow-x-auto text-sm">
              {NAV.map((n) => (
                <Link key={n.href} href={n.href} className={`whitespace-nowrap rounded-md px-3 py-1.5 hover:bg-[var(--surface-2)] ${"primary" in n ? "bg-[var(--accent-soft)] font-semibold text-[var(--accent)]" : "neon" in n ? "nav-neon" : "text-[var(--muted)] hover:text-[var(--text)]"}`}>
                  {n.label}
                </Link>
              ))}
            </nav>
            <HeaderTimer />
            <ThemeToggle />
          </div>
        </header>
        <main className="mx-auto max-w-7xl px-4 py-8">{children}</main>
        <footer className="border-t border-[var(--border)] px-4 pb-24 pt-6 text-center text-xs text-[var(--muted)]">
          <nav className="mb-2 flex flex-wrap justify-center gap-x-4 gap-y-1">
            <Link href="/start" className="hover:text-[var(--accent)]">Getting Started</Link>
            <Link href="/learn" className="hover:text-[var(--accent)]">Learning Path</Link>
            <Link href="/roadmap" className="hover:text-[var(--accent)]">20-Week Roadmap</Link>
            <Link href="/tips" className="hover:text-[var(--accent)]">Tips &amp; Tricks</Link>
            <Link href="/focus" className="hover:text-[var(--accent)]">🌱 Focus Garden</Link>
          </nav>
          Content is rendered from the Markdown and C++ files in this repo.
        </footer>
        <PathBar steps={getLearningPath().flatMap((st) => st.steps.map((s) => ({ id: s.id, title: s.title, href: s.href, stage: st.title })))} />
      </body>
    </html>
  );
}
