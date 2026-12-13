import fs from "node:fs";
import path from "node:path";
import matter from "gray-matter";

/** All Markdown + solution files live in web/content (self-contained for deployment). */
export const REPO_ROOT = path.resolve(/*turbopackIgnore: true*/ process.cwd(), "content");
const DSA_DIR = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "dsa");
const SD_DIR = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "system-design");
const ROADMAP_FILE = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "roadmap", "ROADMAP.md");

export type Difficulty = "Easy" | "Medium" | "Hard";

export interface ProblemMeta {
  title: string;
  slug: string;
  topic: string;
  difficulty: Difficulty;
  order: number;
  patterns: string[];
  companies: string[];
  leetcode?: string;
  visualizer?: string;
  dir: string; // repo-relative folder, e.g. dsa/03-hashing/problems/01-two-sum
}

export interface Problem extends ProblemMeta {
  body: string;
  code: string | null;
}

export interface TopicMeta {
  title: string;
  slug: string;
  order: number;
  week?: string;
  summary?: string;
  dir: string;
  problems: ProblemMeta[];
}

export interface Topic extends TopicMeta {
  theory: string;
  practice: string | null;
  interview: string | null;
  tips: string | null;
}

export interface ChapterMeta {
  title: string;
  slug: string;
  order: number;
  section: string;
  summary?: string;
  file: string;
}

export const SD_SECTIONS = ["Fundamentals", "Building Blocks", "Case Studies", "Interview Playbook"];

const stripPrefix = (name: string) => name.replace(/^\d+[-_]/, "");
const orderOf = (name: string) => Number(name.match(/^(\d+)/)?.[1] ?? 999);
const rel = (abs: string) => path.relative(REPO_ROOT, abs).split(path.sep).join("/");

function readMd(file: string): { data: Record<string, unknown>; content: string } | null {
  if (!fs.existsSync(file)) return null;
  const { data, content } = matter(fs.readFileSync(file, "utf8"));
  return { data, content };
}

function listDirs(dir: string): string[] {
  if (!fs.existsSync(dir)) return [];
  return fs
    .readdirSync(dir, { withFileTypes: true })
    .filter((d) => d.isDirectory() && /^\d+/.test(d.name))
    .map((d) => d.name)
    .sort((a, b) => orderOf(a) - orderOf(b));
}

const asArray = (v: unknown): string[] =>
  Array.isArray(v) ? v.map(String) : typeof v === "string" ? v.split(",").map((s) => s.trim()) : [];

function problemMeta(topicSlug: string, topicDir: string, folder: string): ProblemMeta {
  const dir = path.join(/*turbopackIgnore: true*/ topicDir, "problems", folder);
  const md = readMd(path.join(/*turbopackIgnore: true*/ dir, "README.md"));
  const d = md?.data ?? {};
  const diff = String(d.difficulty ?? "Easy");
  return {
    title: String(d.title ?? stripPrefix(folder)),
    slug: stripPrefix(folder),
    topic: topicSlug,
    difficulty: (["Easy", "Medium", "Hard"].includes(diff) ? diff : "Easy") as Difficulty,
    order: Number(d.order ?? orderOf(folder)),
    patterns: asArray(d.patterns),
    companies: asArray(d.companies),
    leetcode: d.leetcode ? String(d.leetcode) : undefined,
    visualizer: d.visualizer ? String(d.visualizer) : undefined,
    dir: rel(dir),
  };
}

let topicCache: TopicMeta[] | null = null;

export function getTopics(): TopicMeta[] {
  if (topicCache && process.env.NODE_ENV === "production") return topicCache;
  topicCache = listDirs(DSA_DIR).map((folder) => {
    const dir = path.join(/*turbopackIgnore: true*/ DSA_DIR, folder);
    const md = readMd(path.join(/*turbopackIgnore: true*/ dir, "README.md"));
    const d = md?.data ?? {};
    const slug = stripPrefix(folder);
    return {
      title: String(d.title ?? slug),
      slug,
      order: Number(d.order ?? orderOf(folder)),
      week: d.week ? String(d.week) : undefined,
      summary: d.summary ? String(d.summary) : undefined,
      dir: rel(dir),
      problems: listDirs(path.join(/*turbopackIgnore: true*/ dir, "problems")).map((p) => problemMeta(slug, dir, p)),
    };
  });
  return topicCache;
}

export function getTopic(slug: string): Topic | null {
  const meta = getTopics().find((t) => t.slug === slug);
  if (!meta) return null;
  const abs = path.join(/*turbopackIgnore: true*/ REPO_ROOT, meta.dir);
  return {
    ...meta,
    theory: readMd(path.join(/*turbopackIgnore: true*/ abs, "README.md"))?.content ?? "",
    practice: readMd(path.join(/*turbopackIgnore: true*/ abs, "practice.md"))?.content ?? null,
    interview: readMd(path.join(/*turbopackIgnore: true*/ abs, "interview.md"))?.content ?? null,
    tips: readMd(path.join(/*turbopackIgnore: true*/ abs, "tips.md"))?.content ?? null,
  };
}

export function getProblem(topicSlug: string, problemSlug: string): Problem | null {
  const meta = getTopics()
    .find((t) => t.slug === topicSlug)
    ?.problems.find((p) => p.slug === problemSlug);
  if (!meta) return null;
  const abs = path.join(/*turbopackIgnore: true*/ REPO_ROOT, meta.dir);
  const codeFile = path.join(/*turbopackIgnore: true*/ abs, "solution.cpp");
  return {
    ...meta,
    body: readMd(path.join(/*turbopackIgnore: true*/ abs, "README.md"))?.content ?? "",
    code: fs.existsSync(codeFile) ? fs.readFileSync(codeFile, "utf8") : null,
  };
}

export function getAllProblems(): ProblemMeta[] {
  return getTopics().flatMap((t) => t.problems);
}

export function getChapters(): ChapterMeta[] {
  if (!fs.existsSync(SD_DIR)) return [];
  return fs
    .readdirSync(SD_DIR)
    .filter((f) => f.endsWith(".md") && /^\d+/.test(f))
    .map((f) => {
      const d = readMd(path.join(/*turbopackIgnore: true*/ SD_DIR, f))?.data ?? {};
      const base = f.replace(/\.md$/, "");
      return {
        title: String(d.title ?? stripPrefix(base)),
        slug: stripPrefix(base),
        order: Number(d.order ?? orderOf(f)),
        section: String(d.section ?? "Fundamentals"),
        summary: d.summary ? String(d.summary) : undefined,
        file: rel(path.join(/*turbopackIgnore: true*/ SD_DIR, f)),
      };
    })
    .sort((a, b) => a.order - b.order);
}

export function getChapter(slug: string) {
  const meta = getChapters().find((c) => c.slug === slug);
  if (!meta) return null;
  return { ...meta, body: readMd(path.join(/*turbopackIgnore: true*/ REPO_ROOT, meta.file))?.content ?? "" };
}

const GUIDES_DIR = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "guides");

/** Markdown body of guides/<name>.md (frontmatter stripped). */
export function getGuide(name: "TIPS_AND_TRICKS" | "MOTIVATION") {
  const md = readMd(path.join(/*turbopackIgnore: true*/ GUIDES_DIR, `${name}.md`));
  return md ? { title: String(md.data.title ?? name), body: md.content } : null;
}

/** Quotes = blockquote lines under "## Quotes" in guides/MOTIVATION.md */
export function getQuotes(): string[] {
  const body = getGuide("MOTIVATION")?.body ?? "";
  const section = body.split(/^## Quotes\s*$/m)[1]?.split(/^## /m)[0] ?? "";
  return section.split("\n").filter((l) => l.startsWith("> ")).map((l) => l.slice(2).trim());
}

export function getRoadmap() {
  const md = readMd(ROADMAP_FILE);
  return md ? { title: String(md.data.title ?? "Roadmap"), body: md.content } : null;
}

/**
 * Map a link found inside a markdown file (relative to that file's repo-relative
 * directory) to a route in this app. Returns null for links that should stay as-is.
 */
export function resolveRepoLink(href: string, fromDir: string): string | null {
  if (/^([a-z]+:|#|\/)/i.test(href)) return null;
  let decoded = href;
  try { decoded = decodeURIComponent(href); } catch {}
  const [p, hash] = decoded.split("#");
  const target = path.posix.normalize(path.posix.join(fromDir, p)).replace(/\/$/, "");
  const suffix = hash ? `#${hash}` : "";
  let m: RegExpMatchArray | null;
  if ((m = target.match(/^dsa\/([^/]+)\/problems\/([^/]+)(\/(README\.md|solution\.cpp))?$/)))
    return `/dsa/${stripPrefix(m[1])}/${stripPrefix(m[2])}${suffix}`;
  if ((m = target.match(/^FTP Plan\/([^/]+)\/(\d{3}-[^/]+)(\/(README\.md|solution\.cpp))?$/)))
    return `/ftp/${stripPrefix(m[1])}/${m[2]}${suffix}`;
  if ((m = target.match(/^FTP Plan\/([^/]+)(\/README\.md)?$/))) return `/ftp/${stripPrefix(m[1])}${suffix}`;
  if (target === "FTP Plan" || target === "FTP Plan/README.md") return `/ftp${suffix}`;
  if ((m = target.match(/^faang\/(top-questions|interview-process|practice-routine|behavioral)\.md$/)))
    return `/faang?tab=${{"top-questions": "questions", "interview-process": "interview", "practice-routine": "practice", behavioral: "behavioral"}[m[1]]}${suffix}`;
  if (target.startsWith("practice-sheet")) return `/practice${suffix}`;
  if (target === "faang" || target === "faang/README.md") return `/faang${suffix}`;
  if (target === "guides/TIPS_AND_TRICKS.md") return `/tips${suffix}`;
  if (target === "guides/MOTIVATION.md") return `/tips#motivation`;
  if (target.startsWith("my-practice") || target.startsWith("resources")) return null;
  if ((m = target.match(/^dsa\/([^/]+)\/(practice|interview|tips)\.md$/)))
    return `/dsa/${stripPrefix(m[1])}?tab=${m[2]}${suffix}`;
  if ((m = target.match(/^dsa\/([^/]+)(\/README\.md)?$/))) return `/dsa/${stripPrefix(m[1])}${suffix}`;
  if (target === "dsa" || target === "dsa/README.md") return `/dsa${suffix}`;
  if ((m = target.match(/^system-design\/([^/]+)\.md$/))) return `/system-design/${stripPrefix(m[1])}${suffix}`;
  if (target === "system-design" || target === "system-design/README.md") return `/system-design${suffix}`;
  if (target.startsWith("roadmap")) return `/roadmap${suffix}`;
  return null;
}

/* ===================== FTP Career Plan ===================== */
const FTP_DIR = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "FTP Plan");

export interface FtpProblemMeta {
  title: string;
  number: number;
  slug: string; // folder name, e.g. 014-two-sum-problem
  section: string; // section slug, e.g. arrays
  level: string;
  difficulty: Difficulty;
  patterns: string[];
  link?: string;
  visualizer?: string;
  related?: string; // repo path into dsa/
  dir: string;
}
export interface FtpSectionMeta {
  title: string;
  slug: string;
  order: number;
  summary?: string;
  dir: string;
  problems: FtpProblemMeta[];
}

let ftpCache: FtpSectionMeta[] | null = null;
export function getFtpSections(): FtpSectionMeta[] {
  if (ftpCache && process.env.NODE_ENV === "production") return ftpCache;
  ftpCache = listDirs(FTP_DIR).map((folder) => {
    const dir = path.join(/*turbopackIgnore: true*/ FTP_DIR, folder);
    const d = readMd(path.join(/*turbopackIgnore: true*/ dir, "README.md"))?.data ?? {};
    const slug = stripPrefix(folder);
    const problems = listDirs(dir).map((pf): FtpProblemMeta => {
      const pd = readMd(path.join(/*turbopackIgnore: true*/ dir, pf, "README.md"))?.data ?? {};
      const diff = String(pd.difficulty ?? "Medium");
      return {
        title: String(pd.title ?? pf),
        number: Number(pd.number ?? orderOf(pf)),
        slug: pf,
        section: slug,
        level: String(pd.level ?? "Core"),
        difficulty: (["Easy", "Medium", "Hard"].includes(diff) ? diff : "Medium") as Difficulty,
        patterns: asArray(pd.patterns),
        link: pd.link ? String(pd.link) : undefined,
        visualizer: pd.visualizer ? String(pd.visualizer) : undefined,
        related: pd.related ? String(pd.related) : undefined,
        dir: rel(path.join(/*turbopackIgnore: true*/ dir, pf)),
      };
    });
    return {
      title: String(d.title ?? slug.replace(/-/g, " ")),
      slug,
      order: Number(d.order ?? orderOf(folder)),
      summary: d.summary ? String(d.summary) : undefined,
      dir: rel(dir),
      problems,
    };
  });
  return ftpCache;
}

export function getFtpSection(slug: string) {
  const meta = getFtpSections().find((s) => s.slug === slug);
  if (!meta) return null;
  return { ...meta, body: readMd(path.join(/*turbopackIgnore: true*/ REPO_ROOT, meta.dir, "README.md"))?.content ?? "" };
}

export function getFtpProblem(section: string, slug: string) {
  const meta = getFtpSections().find((s) => s.slug === section)?.problems.find((p) => p.slug === slug);
  if (!meta) return null;
  const abs = path.join(/*turbopackIgnore: true*/ REPO_ROOT, meta.dir);
  const codeFile = path.join(/*turbopackIgnore: true*/ abs, "solution.cpp");
  const javaFile = path.join(/*turbopackIgnore: true*/ abs, "Solution.java");
  return {
    ...meta,
    body: readMd(path.join(/*turbopackIgnore: true*/ abs, "README.md"))?.content ?? "",
    code: fs.existsSync(codeFile) ? fs.readFileSync(codeFile, "utf8") : null,
    java: fs.existsSync(javaFile) ? fs.readFileSync(javaFile, "utf8") : null,
  };
}

/** Split out one "## Heading" section from a markdown body. */
export function extractSection(body: string, heading: string): { section: string | null; rest: string } {
  const re = new RegExp(`^## ${heading.replace(/[.*+?^${}()|[\]\\]/g, "\\$&")}\\s*$`, "m");
  const m = body.match(re);
  if (!m || m.index === undefined) return { section: null, rest: body };
  const after = body.slice(m.index + m[0].length);
  const end = after.search(/^## /m);
  const section = (end === -1 ? after : after.slice(0, end)).trim();
  const rest = body.slice(0, m.index) + (end === -1 ? "" : after.slice(end));
  return { section, rest };
}

/* ===================== FAANG prep ===================== */
const FAANG_DIR = path.join(/*turbopackIgnore: true*/ REPO_ROOT, "faang");
export type FaangDoc = "README" | "top-questions" | "interview-process" | "practice-routine" | "behavioral";
export function getFaangDoc(name: FaangDoc) {
  const md = readMd(path.join(/*turbopackIgnore: true*/ FAANG_DIR, `${name}.md`));
  return md ? { title: String(md.data.title ?? name), summary: md.data.summary ? String(md.data.summary) : undefined, body: md.content.replace(/^# .+\n/, "") } : null;
}
export interface FaangQuestion {
  n: number; title: string; top: boolean; href: string | null; pattern: string;
  companies: string[]; level: Difficulty; practice: string; premium: boolean;
}
/** Parse the question table in faang/top-questions.md */
export function getFaangQuestions(): FaangQuestion[] {
  const body = getFaangDoc("top-questions")?.body ?? "";
  const rows = body.split("\n").filter((l) => /^\|\s*\d+\s*\|/.test(l));
  return rows.map((l) => {
    const c = l.split("|").slice(1, -1).map((x) => x.trim());
    const top = c[1].includes("⭐");
    const link = c[1].match(/\[(.+?)\]\((.+?)\)/);
    const title = (link ? link[1] : c[1]).replace("⭐", "").trim();
    const practice = c[5].match(/\((.+?)\)/)?.[1] ?? "";
    return {
      n: Number(c[0]), title, top,
      href: link ? resolveRepoLink(link[2], "faang") : null,
      pattern: c[2], companies: c[3].split(/\s+/).filter(Boolean),
      level: (["Easy", "Medium", "Hard"].includes(c[4]) ? c[4] : "Medium") as Difficulty,
      practice, premium: c[5].includes("🔒"),
    };
  });
}

/* ===================== Guided learning path ===================== */
export type StepKind = "setup" | "read" | "tips" | "solve" | "practice" | "quiz" | "interview" | "design";
export interface PathStep { id: string; title: string; kind: StepKind; href: string; hint: string; level?: Difficulty; animated?: boolean }
export interface PathStage { id: string; title: string; summary: string; steps: PathStep[]; extra?: { label: string; href: string }[] }

const FTP_FOR_TOPIC: Record<string, string> = {
  arrays: "arrays", strings: "strings", "linked-list": "linked-list", "stack-queue": "stack-queue",
  "recursion-backtracking": "recursion-backtracking", sorting: "searching-sorting", "binary-search": "searching-sorting",
  trees: "trees-bst", "binary-search-tree": "trees-bst", graphs: "graphs", "dynamic-programming": "dynamic-programming",
  hashing: "miscellaneous", greedy: "miscellaneous", tries: "miscellaneous",
};

const SHEET_FOR_TOPIC: Record<string, [string, string]> = {
  foundations: ["basics-math-logic", "Basics: Math & Logic"], arrays: ["arrays-easy", "Arrays"], strings: ["strings", "Strings"],
  hashing: ["hashing", "Hashing"], "two-pointers": ["sliding-window-two-pointers", "Sliding Window & Two Pointers"],
  "sliding-window": ["sliding-window-two-pointers", "Sliding Window & Two Pointers"], sorting: ["sorting", "Sorting"],
  "binary-search": ["binary-search", "Binary Search"], "recursion-backtracking": ["recursion-backtracking", "Recursion & Backtracking"],
  "linked-list": ["linked-list", "Linked List"], "stack-queue": ["stack-queue", "Stack & Queue"], trees: ["binary-trees", "Binary Trees"],
  "binary-search-tree": ["binary-search-trees", "Binary Search Trees"], heaps: ["heaps", "Heaps"], graphs: ["graphs", "Graphs"],
  "dynamic-programming": ["dynamic-programming", "Dynamic Programming"], greedy: ["greedy", "Greedy"], tries: ["tries", "Tries"],
  "bit-manipulation": ["bit-manipulation", "Bit Manipulation"],
};

export function getGettingStarted() {
  const md = readMd(path.join(/*turbopackIgnore: true*/ GUIDES_DIR, "GETTING_STARTED.md"));
  return md ? { title: String(md.data.title), summary: String(md.data.summary ?? ""), body: md.content } : null;
}

export function getLearningPath(): PathStage[] {
  const stages: PathStage[] = [{
    id: "start", title: "Get Started", summary: "Set up in 10 minutes and learn how lessons work.",
    steps: [
      { id: "step:start:setup", kind: "setup", title: "Set up C++ (or open an online compiler)", href: "/start#set-up-your-computer", hint: "Run your first “Hello” program. This takes about 10 minutes." },
      { id: "step:start:how", kind: "read", title: "See how each lesson works", href: "/start#how-each-lesson-works", hint: "Every topic and problem is split into small numbered steps." },
      { id: "step:start:method", kind: "tips", title: "Learn the 6-step method for any problem", href: "/tips", hint: "Read sections 1–3. You'll come back to this page often." },
      { id: "step:start:focus", kind: "setup", title: "Try a Focus Garden session", href: "/focus", hint: "Start a timer, turn on a calm sound if you like, and grow your first flower." },
    ],
  }];
  const ftp = getFtpSections();
  for (const t of getTopics()) {
    const rank = { Easy: 0, Medium: 1, Hard: 2 };
    const probs = [...t.problems].sort((a, b) => rank[a.difficulty] - rank[b.difficulty] || a.order - b.order);
    const ftpSec = ftp.find((s) => s.slug === FTP_FOR_TOPIC[t.slug]);
    stages.push({
      id: `dsa:${t.slug}`, title: t.title, summary: t.summary ?? "",
      steps: [
        { id: `step:${t.slug}:learn`, kind: "read", title: `Learn the idea: ${t.title}`, href: `/dsa/${t.slug}?tab=theory`, hint: "Read “What & Why” and “Core Concepts” first. Skim the rest." },
        { id: `step:${t.slug}:tips`, kind: "tips", title: `Read the ${t.title} tips`, href: `/dsa/${t.slug}?tab=tips`, hint: "Short tricks that help you spot this pattern." },
        ...probs.map((p): PathStep => ({
          id: `${t.slug}/${p.slug}`, kind: "solve", title: `Solve: ${p.title}`, href: `/dsa/${t.slug}/${p.slug}`,
          hint: p.visualizer ? "Watch the animation first, then try it yourself." : "Try it yourself for 20 minutes before opening the solution.",
          level: p.difficulty, animated: !!p.visualizer,
        })),
        { id: `step:${t.slug}:practice`, kind: "practice", title: "Practice: pick 2 Easy problems from the practice set", href: `/dsa/${t.slug}?tab=practice`, hint: "Repetition is what makes a pattern stick." },
        { id: `step:${t.slug}:quiz`, kind: "quiz", title: "Check yourself: answer 3 interview questions", href: `/dsa/${t.slug}?tab=interview`, hint: "Answer out loud first, then compare with the written answer." },
      ],
      extra: [
        ...(SHEET_FOR_TOPIC[t.slug] ? [{ label: `Practice sheet: ${SHEET_FOR_TOPIC[t.slug][1]}`, href: `/practice#${SHEET_FOR_TOPIC[t.slug][0]}` }] : []),
        ...(ftpSec ? [{ label: `Extra practice: FTP · ${ftpSec.title}`, href: `/ftp/${ftpSec.slug}` }] : []),
      ],
    });
  }
  const top = getFaangQuestions().filter((q) => q.top);
  stages.push({
    id: "faang", title: "Interview Practice: FAANG Top 15", summary: "The problems that come up most, practiced like a real interview.",
    steps: [
      { id: "step:faang:process", kind: "read", title: "Read how real interviews work", href: "/faang?tab=interview", hint: "Learn the 45-minute round format so nothing surprises you." },
      { id: "step:faang:routine", kind: "read", title: "Set up your practice routine", href: "/faang?tab=practice", hint: "Timer on, talk out loud, test your own code." },
      ...top.map((q): PathStep => ({ id: `faang/${q.n}`, kind: "interview", title: `Timed: ${q.title}`, href: q.href ?? q.practice, hint: "45-minute timer. Explain your thinking out loud as you go.", level: q.level })),
      { id: "step:faang:behavioral", kind: "read", title: "Prepare your 6 behavioral stories", href: "/faang?tab=behavioral", hint: "Use STAR. Write bullet points, not essays." },
    ],
  });
  const chapters = getChapters();
  for (const sec of SD_SECTIONS) {
    const list = chapters.filter((c) => c.section === sec);
    if (!list.length) continue;
    stages.push({
      id: `sd:${sec}`, title: `System Design: ${sec}`, summary: sec === "Case Studies" ? "Put the building blocks together into real systems." : "How large systems are built, one idea at a time.",
      steps: list.map((c): PathStep => ({ id: `sd:${c.slug}`, kind: "design", title: c.title, href: `/system-design/${c.slug}`, hint: c.summary ?? "" })),
    });
  }
  return stages;
}

/* ===================== Concept-wise practice sheet ===================== */
export interface SheetProblem { n: number; title: string; level: Difficulty; leetcode: string | null; gfg: string | null; learn: string | null }
export interface SheetConcept { step: number; slug: string; title: string; blurb: string; problems: SheetProblem[] }
export function getPracticeSheet(): { intro: string; concepts: SheetConcept[] } {
  const md = readMd(path.join(/*turbopackIgnore: true*/ REPO_ROOT, "practice-sheet", "README.md"));
  if (!md) return { intro: "", concepts: [] };
  const parts = md.content.split(/^## /m);
  const intro = parts[0].replace(/^# .+\n/, "").trim();
  const concepts = parts.slice(1).map((chunk): SheetConcept => {
    const head = chunk.split("\n")[0].trim();
    const m = head.match(/^Step (\d+): (.+)$/);
    const title = m ? m[2] : head;
    const blurb = chunk.match(/^_(.+)_$/m)?.[1] ?? "";
    const rows = chunk.split("\n").filter((l) => /^\|\s*\d+\s*\|/.test(l));
    const problems = rows.map((l): SheetProblem => {
      const c = l.split("|").slice(1, -1).map((x) => x.trim());
      const url = (cell: string) => cell.match(/\((https?:[^)]+)\)/)?.[1] ?? null;
      const learnHref = c[5]?.match(/\]\(([^)]+)\)/)?.[1];
      return {
        n: Number(c[0]), title: c[1],
        level: (["Easy", "Medium", "Hard"].includes(c[2]) ? c[2] : "Medium") as Difficulty,
        leetcode: url(c[3]), gfg: url(c[4]),
        learn: learnHref ? resolveRepoLink(learnHref, "practice-sheet") : null,
      };
    });
    return { step: m ? Number(m[1]) : 0, slug: title.toLowerCase().replace(/[^a-z0-9]+/g, "-").replace(/(^-|-$)/g, ""), title, blurb, problems };
  });
  return { intro, concepts };
}
