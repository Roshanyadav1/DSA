import { type Frame, type Visualizer, parseNums, parseNum, clampLen } from "../types";

export const subsets: Visualizer = {
  slug: "subsets",
  title: "Subsets — Backtracking (pick / skip)",
  category: "Recursion & Backtracking",
  description: "At every index choose: include it or not. Each leaf of the decision tree is one subset.",
  code: [
    "void dfs(int i, vector<int>& cur) {",
    "  if (i == n) { ans.push_back(cur); return; }",
    "  cur.push_back(nums[i]);   // choose",
    "  dfs(i + 1, cur);          // explore",
    "  cur.pop_back();           // un-choose",
    "  dfs(i + 1, cur);          // skip nums[i]",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "1,2,3" }],
  generate: ({ nums }) => {
    const a = clampLen(parseNums(nums), 4);
    const f: Frame[] = [], ans: string[] = [], cur: number[] = [];
    const fmt = (x: number[]) => `[${x.join(",")}]`;
    const dfs = (i: number) => {
      const callStack = `dfs(${i})`;
      if (i === a.length) {
        ans.push(fmt(cur));
        f.push({ message: `Reached the end → record subset ${fmt(cur)}`, line: 1, arrays: [{ label: "nums", values: a, pointers: {} }],
          stacks: [{ label: "cur", items: [...cur] }, { label: "answers", items: [...ans], kind: "queue" }], vars: { i, call: callStack } });
        return;
      }
      cur.push(a[i]);
      f.push({ message: `Choose nums[${i}] = ${a[i]} → cur = ${fmt(cur)}`, line: 2, arrays: [{ label: "nums", values: a, tones: { [i]: "found" }, pointers: { i } }],
        stacks: [{ label: "cur", items: [...cur] }, { label: "answers", items: [...ans], kind: "queue" }], vars: { i } });
      dfs(i + 1);
      cur.pop();
      f.push({ message: `Back-track: un-choose ${a[i]} → cur = ${fmt(cur)}, now skip it`, line: 4, arrays: [{ label: "nums", values: a, tones: { [i]: "muted" }, pointers: { i } }],
        stacks: [{ label: "cur", items: [...cur] }, { label: "answers", items: [...ans], kind: "queue" }], vars: { i } });
      dfs(i + 1);
    };
    dfs(0);
    f.push({ message: `All ${ans.length} subsets generated (2^${a.length}).`, stacks: [{ label: "answers", items: ans, kind: "queue" }], result: ans.join(" ") });
    return f;
  },
};

export const nQueens: Visualizer = {
  slug: "n-queens",
  title: "N-Queens — Backtracking",
  category: "Recursion & Backtracking",
  description: "Place one queen per row; if a square is attacked, try the next column; if a row has no safe column, back-track.",
  code: [
    "void solve(int row) {",
    "  if (row == n) { record(board); return; }",
    "  for (int c = 0; c < n; c++) {",
    "    if (!safe(row, c)) continue;",
    "    place(row, c);",
    "    solve(row + 1);",
    "    remove(row, c);      // back-track",
    "  }",
    "}",
  ],
  inputs: [{ key: "n", label: "n (4-6)", type: "number", defaultValue: "4" }],
  generate: ({ n }) => {
    const N = Math.min(6, Math.max(4, parseNum(n, 4)));
    const f: Frame[] = [];
    const q: number[] = Array(N).fill(-1);
    let found = false;
    const board = (tone?: { r: number; c: number; t: "compare" | "warn" | "found" }) => {
      const rows = Array.from({ length: N }, (_, r) => Array.from({ length: N }, (_, c) => (q[r] === c ? "♛" : "")));
      const tones: Record<string, "compare" | "warn" | "found" | "window"> = {};
      for (let r = 0; r < N; r++) for (let c = 0; c < N; c++) if ((r + c) % 2) tones[`${r},${c}`] = "window";
      q.forEach((c, r) => { if (c >= 0) tones[`${r},${c}`] = "found"; });
      if (tone) tones[`${tone.r},${tone.c}`] = tone.t;
      return { rows, tones, rowLabels: rows.map((_, i) => `r${i}`), colLabels: rows.map((_, i) => `c${i}`) };
    };
    const safe = (r: number, c: number) => {
      for (let pr = 0; pr < r; pr++) { const pc = q[pr]; if (pc === c || Math.abs(pc - c) === r - pr) return false; }
      return true;
    };
    const solve = (r: number) => {
      if (f.length > 400) return;
      if (r === N) { found = true; f.push({ message: `All ${N} queens placed — solution found!`, line: 1, table: board(), result: q.map((c, r) => `(r${r},c${c})`).join(" ") }); return; }
      for (let c = 0; c < N && !found; c++) {
        if (!safe(r, c)) { f.push({ message: `Row ${r}, col ${c}: attacked by an earlier queen → skip`, line: 3, table: board({ r, c, t: "warn" }), vars: { row: r, col: c } }); continue; }
        q[r] = c;
        f.push({ message: `Row ${r}, col ${c} is safe → place queen`, line: 4, table: board({ r, c, t: "compare" }), vars: { row: r, col: c } });
        solve(r + 1);
        if (found) return;
        q[r] = -1;
        f.push({ message: `Dead end below → remove queen from (${r}, ${c}) and try next column`, line: 6, table: board(), vars: { row: r, col: c } });
      }
    };
    solve(0);
    return f;
  },
};
