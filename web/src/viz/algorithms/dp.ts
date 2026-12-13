import { type Frame, type Tone, type Visualizer, parseNums, parseNum, clampLen } from "../types";

export const climbingStairs: Visualizer = {
  slug: "climbing-stairs",
  title: "Climbing Stairs — 1D DP",
  category: "Dynamic Programming",
  description: "Ways to reach step i = ways(i−1) + ways(i−2): your last move was a 1-step or a 2-step.",
  code: [
    "dp[0] = 1; dp[1] = 1;",
    "for (int i = 2; i <= n; i++)",
    "  dp[i] = dp[i - 1] + dp[i - 2];",
    "return dp[n];",
  ],
  inputs: [{ key: "n", label: "n (≤ 15)", type: "number", defaultValue: "7" }],
  generate: ({ n }) => {
    const N = Math.min(15, Math.max(1, parseNum(n, 7)));
    const dp: (number | string)[] = Array(N + 1).fill("");
    dp[0] = 1; dp[1] = 1;
    const f: Frame[] = [];
    f.push({ message: "Base cases: 1 way to stand at step 0, 1 way to reach step 1.", line: 0, arrays: [{ label: "dp[i] = ways to reach step i", values: [...dp], tones: { 0: "found", 1: "found" } }] });
    for (let i = 2; i <= N; i++) {
      f.push({ message: `dp[${i}] = dp[${i - 1}] + dp[${i - 2}] = ${dp[i - 1]} + ${dp[i - 2]}`, line: 2, arrays: [{ label: "dp[i] = ways to reach step i", values: [...dp], tones: { [i - 1]: "compare", [i - 2]: "compare", [i]: "active" }, pointers: { i } }] });
      dp[i] = (dp[i - 1] as number) + (dp[i - 2] as number);
      f.push({ message: `dp[${i}] = ${dp[i]}`, line: 2, arrays: [{ label: "dp[i] = ways to reach step i", values: [...dp], tones: { [i]: "found" }, pointers: { i } }] });
    }
    f.push({ message: `Answer dp[${N}] = ${dp[N]}`, line: 3, arrays: [{ label: "dp", values: dp, tones: { [N]: "found" } }], result: String(dp[N]) });
    return f;
  },
};

export const coinChange: Visualizer = {
  slug: "coin-change",
  title: "Coin Change — Minimum Coins (unbounded)",
  category: "Dynamic Programming",
  description: "dp[a] = fewest coins summing to a. Try every coin as the last coin: dp[a] = min(dp[a − coin] + 1).",
  code: [
    "vector<int> dp(amount + 1, INF); dp[0] = 0;",
    "for (int a = 1; a <= amount; a++)",
    "  for (int c : coins)",
    "    if (c <= a && dp[a - c] != INF)",
    "      dp[a] = min(dp[a], dp[a - c] + 1);",
    "return dp[amount] == INF ? -1 : dp[amount];",
  ],
  inputs: [
    { key: "coins", label: "coins", type: "numbers", defaultValue: "1,3,4" },
    { key: "amount", label: "amount (≤ 20)", type: "number", defaultValue: "6" },
  ],
  generate: ({ coins, amount }) => {
    const cs = clampLen(parseNums(coins).filter((c) => c > 0), 5), A = Math.min(20, Math.max(0, parseNum(amount, 6)));
    if (!cs.length) throw new Error("Enter positive coin values.");
    const dp: number[] = Array(A + 1).fill(Infinity); dp[0] = 0;
    const show = () => dp.map((v) => (v === Infinity ? "∞" : v));
    const f: Frame[] = [];
    f.push({ message: "dp[0] = 0 coins; everything else starts at ∞ (unreachable).", line: 0, arrays: [{ label: "dp[amount]", values: show(), tones: { 0: "found" } }], vars: { coins: cs.join(",") } });
    for (let a = 1; a <= A; a++) {
      for (const c of cs) {
        if (c > a) continue;
        const cand = dp[a - c] + 1;
        const better = cand < dp[a];
        f.push({ message: `a=${a}, coin ${c}: dp[${a - c}] + 1 = ${dp[a - c] === Infinity ? "∞" : cand}${better ? " → better!" : " (no improvement)"}`, line: 4,
          arrays: [{ label: "dp[amount]", values: show(), tones: { [a - c]: "compare", [a]: "active" }, pointers: { a, "a-c": a - c } }], vars: { a, coin: c } });
        if (better) dp[a] = cand;
      }
      f.push({ message: `dp[${a}] = ${dp[a] === Infinity ? "∞" : dp[a]}`, line: 4, arrays: [{ label: "dp[amount]", values: show(), tones: { [a]: "found" } }] });
    }
    const ans = dp[A] === Infinity ? -1 : dp[A];
    f.push({ message: `Answer: ${ans}`, line: 5, arrays: [{ label: "dp[amount]", values: show(), tones: { [A]: "found" } }], result: String(ans) });
    return f;
  },
};

export const lcs: Visualizer = {
  slug: "lcs",
  title: "Longest Common Subsequence — 2D DP",
  category: "Dynamic Programming",
  description: "If characters match, extend the diagonal; otherwise take the better of skipping one char from either string.",
  code: [
    "for (int i = 1; i <= n; i++)",
    "  for (int j = 1; j <= m; j++)",
    "    if (a[i-1] == b[j-1])",
    "      dp[i][j] = dp[i-1][j-1] + 1;",
    "    else",
    "      dp[i][j] = max(dp[i-1][j], dp[i][j-1]);",
    "return dp[n][m];",
  ],
  inputs: [
    { key: "a", label: "text1", type: "text", defaultValue: "abcde" },
    { key: "b", label: "text2", type: "text", defaultValue: "ace" },
  ],
  generate: ({ a, b }) => {
    const A = a.slice(0, 9), B = b.slice(0, 9), n = A.length, m = B.length;
    if (!n || !m) throw new Error("Both strings must be non-empty.");
    const dp: (number | null)[][] = Array.from({ length: n + 1 }, (_, i) => Array.from({ length: m + 1 }, (_, j) => (i === 0 || j === 0 ? 0 : null)));
    const f: Frame[] = [];
    const tbl = (tones: Record<string, Tone>) => ({ rows: dp.map((r) => [...r]), rowLabels: ["∅", ...A], colLabels: ["∅", ...B], tones });
    f.push({ message: "Row 0 and column 0 are 0: LCS with an empty string is 0.", line: 0, table: tbl({}) });
    for (let i = 1; i <= n; i++)
      for (let j = 1; j <= m; j++) {
        if (A[i - 1] === B[j - 1]) {
          dp[i][j] = (dp[i - 1][j - 1] as number) + 1;
          f.push({ message: `'${A[i - 1]}' == '${B[j - 1]}' → diagonal + 1 = ${dp[i][j]}`, line: 3, table: tbl({ [`${i - 1},${j - 1}`]: "compare", [`${i},${j}`]: "found" }), vars: { i, j } });
        } else {
          dp[i][j] = Math.max(dp[i - 1][j] as number, dp[i][j - 1] as number);
          f.push({ message: `'${A[i - 1]}' ≠ '${B[j - 1]}' → max(up ${dp[i - 1][j]}, left ${dp[i][j - 1]}) = ${dp[i][j]}`, line: 5, table: tbl({ [`${i - 1},${j}`]: "compare", [`${i},${j - 1}`]: "compare", [`${i},${j}`]: "active" }), vars: { i, j } });
        }
      }
    // backtrack to reconstruct
    let i = n, j = m; const path: Record<string, Tone> = {}; const out: string[] = [];
    while (i > 0 && j > 0) {
      path[`${i},${j}`] = "window";
      if (A[i - 1] === B[j - 1]) { out.unshift(A[i - 1]); path[`${i},${j}`] = "found"; i--; j--; }
      else if ((dp[i - 1][j] as number) >= (dp[i][j - 1] as number)) i--; else j--;
    }
    f.push({ message: `Trace back from dp[${n}][${m}]: green cells are matches → "${out.join("")}"`, line: 6, table: tbl(path), result: `${dp[n][m]} ("${out.join("")}")` });
    return f;
  },
};
