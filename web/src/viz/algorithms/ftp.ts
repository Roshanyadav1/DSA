import { type Frame, type GraphState, type StackState, type Tone, type Visualizer, parseNums, parseNum, clampLen } from "../types";

const rng = (l: number, r: number, t: Tone, base: Record<number, Tone> = {}) => {
  const o: Record<number, Tone> = { ...base };
  for (let k = l; k <= r; k++) o[k] ??= t;
  return o;
};
const need = (a: number[], min = 1) => { if (a.length < min) throw new Error(`Enter at least ${min} number(s).`); return a; };

/* ----------------------------- Arrays ----------------------------- */
export const findMaxMin: Visualizer = {
  slug: "find-max-min", title: "Largest, Smallest & Second Largest — One Pass", category: "Arrays",
  description: "Scan once, keeping the best values seen so far. Second largest updates whenever the largest is dethroned.",
  code: [
    "int mx = INT_MIN, second = INT_MIN, mn = INT_MAX;",
    "for (int x : a) {",
    "  if (x > mx) { second = mx; mx = x; }",
    "  else if (x > second && x != mx) second = x;",
    "  mn = min(mn, x);",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "12,35,1,10,34,1,7" }],
  generate: ({ nums }) => {
    const a = need(clampLen(parseNums(nums), 16));
    const f: Frame[] = [];
    let mx = -Infinity, sec = -Infinity, mn = Infinity, imx = -1, isec = -1, imn = -1;
    const show = (v: number) => (Number.isFinite(v) ? v : v > 0 ? "+∞" : "−∞");
    const tones = (i: number): Record<number, Tone> => ({ ...(isec >= 0 ? { [isec]: "compare" as Tone } : {}), ...(imn >= 0 ? { [imn]: "done" as Tone } : {}), ...(imx >= 0 ? { [imx]: "found" as Tone } : {}), [i]: "active" });
    a.forEach((x, i) => {
      let msg: string, line: number;
      if (x > mx) { sec = mx; isec = imx; mx = x; imx = i; msg = `${x} beats max → old max becomes second, max = ${x}`; line = 2; }
      else if (x > sec && x !== mx) { sec = x; isec = i; msg = `${x} is between second and max → second = ${x}`; line = 3; }
      else { msg = `${x} doesn't change max/second`; line = 3; }
      if (x < mn) { mn = x; imn = i; msg += `; new min = ${x}`; }
      f.push({ message: msg, line, arrays: [{ values: a, tones: tones(i), pointers: { i } }], vars: { max: show(mx), second: show(sec), min: show(mn) } });
    });
    f.push({ message: "Done — one pass, O(n) time, O(1) space.", arrays: [{ values: a, tones: tones(-1) }], vars: { max: show(mx), second: show(sec), min: show(mn) }, result: `max=${show(mx)}, second=${show(sec)}, min=${show(mn)}` });
    return f;
  },
};

export const reverseArray: Visualizer = {
  slug: "reverse-array", title: "Reverse an Array — Two Pointers", category: "Arrays",
  description: "Swap the ends and walk inward until the pointers meet.",
  code: ["int l = 0, r = n - 1;", "while (l < r) {", "  swap(a[l], a[r]);", "  l++; r--;", "}"],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "1,2,3,4,5,6,7" }],
  generate: ({ nums }) => {
    const v = need(clampLen(parseNums(nums), 16));
    const a = v.map((x, id) => ({ x, id })); const f: Frame[] = []; const done: Record<number, Tone> = {};
    const view = (t: Record<number, Tone>, p: Record<string, number>) => ({ values: a.map((o) => o.x), ids: a.map((o) => o.id), tones: t, pointers: p });
    let l = 0, r = a.length - 1;
    while (l < r) {
      f.push({ message: `Swap a[${l}]=${a[l].x} and a[${r}]=${a[r].x}`, line: 2, arrays: [view({ ...done, [l]: "active", [r]: "active" }, { l, r })] });
      [a[l], a[r]] = [a[r], a[l]]; done[l] = "found"; done[r] = "found";
      f.push({ message: "Swapped. Move both pointers inward.", line: 3, arrays: [view({ ...done }, { l, r })] });
      l++; r--;
    }
    f.push({ message: "Pointers met — reversed in place.", arrays: [view(rng(0, a.length - 1, "found"), {})], result: a.map((o) => o.x).join(", ") });
    return f;
  },
};

export const rotateArray: Visualizer = {
  slug: "rotate-array", title: "Rotate Array by k — Reversal Algorithm", category: "Arrays",
  description: "Right-rotate by k with three reversals: whole array, first k, remaining n−k. O(n) time, O(1) space.",
  code: ["k %= n;", "reverse(a, 0, n - 1);   // whole", "reverse(a, 0, k - 1);   // first k", "reverse(a, k, n - 1);   // rest"],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "1,2,3,4,5,6,7" }, { key: "k", label: "k", type: "number", defaultValue: "3" }],
  generate: ({ nums, k }) => {
    const v = need(clampLen(parseNums(nums), 14)); const n = v.length; const K = ((parseNum(k, 3) % n) + n) % n;
    const a = v.map((x, id) => ({ x, id })); const f: Frame[] = [];
    const view = (t: Record<number, Tone> = {}) => ({ values: a.map((o) => o.x), ids: a.map((o) => o.id), tones: t });
    f.push({ message: `k = ${parseNum(k, 3)} % ${n} = ${K}. Goal: last ${K} elements move to the front.`, line: 0, arrays: [view(rng(n - K, n - 1, "window"))] });
    const rev = (l: number, r: number, line: number, label: string) => {
      f.push({ message: `Reverse ${label} [${l}..${r}]`, line, arrays: [view(rng(l, r, "compare"))] });
      while (l < r) { [a[l], a[r]] = [a[r], a[l]]; f.push({ message: `swap positions ${l} and ${r}`, line, arrays: [view({ ...rng(l + 1, r - 1, "compare"), [l]: "active", [r]: "active" })] }); l++; r--; }
    };
    if (K === 0) { f.push({ message: "k is 0 — nothing to do.", arrays: [view()], result: v.join(", ") }); return f; }
    rev(0, n - 1, 1, "whole array"); rev(0, K - 1, 2, "first k"); rev(K, n - 1, 3, "the rest");
    f.push({ message: "Rotated!", arrays: [view(rng(0, n - 1, "found"))], result: a.map((o) => o.x).join(", ") });
    return f;
  },
};

export const moveZeroes: Visualizer = {
  slug: "move-zeroes", title: "Move Zeros to End — Write Pointer", category: "Arrays",
  description: "Keep a write pointer w for the next non-zero slot; swap every non-zero into it. Relative order is preserved.",
  code: ["int w = 0;", "for (int r = 0; r < n; r++)", "  if (a[r] != 0)", "    swap(a[w++], a[r]);"],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "0,1,0,3,12,0,5" }],
  generate: ({ nums }) => {
    const v = need(clampLen(parseNums(nums), 16)); const a = v.map((x, id) => ({ x, id })); const f: Frame[] = [];
    const view = (t: Record<number, Tone>, p: Record<string, number>) => ({ values: a.map((o) => o.x), ids: a.map((o) => o.id), tones: t, pointers: p });
    let w = 0;
    for (let r = 0; r < a.length; r++) {
      if (a[r].x !== 0) {
        f.push({ message: `a[${r}]=${a[r].x} is non-zero → swap into slot w=${w}`, line: 3, arrays: [view({ ...rng(0, w - 1, "found"), [r]: "active", [w]: "compare" }, { w, r })] });
        [a[w], a[r]] = [a[r], a[w]]; w++;
      } else {
        f.push({ message: `a[${r}] is 0 → skip, w stays at ${w}`, line: 2, arrays: [view({ ...rng(0, w - 1, "found"), [r]: "muted" }, { w, r })] });
      }
    }
    f.push({ message: "All non-zeros are packed at the front; zeros end up at the back.", arrays: [view({ ...rng(0, w - 1, "found"), ...rng(w, a.length - 1, "muted") }, { w })], result: a.map((o) => o.x).join(", ") });
    return f;
  },
};

export const mooreVoting: Visualizer = {
  slug: "moore-voting", title: "Majority Element — Boyer-Moore Voting", category: "Arrays",
  description: "Pair off different elements; the majority (> n/2) can't be fully cancelled, so it survives as the candidate.",
  code: ["int cand = 0, count = 0;", "for (int x : a) {", "  if (count == 0) cand = x;", "  count += (x == cand) ? 1 : -1;", "}", "return cand;  // verify if majority not guaranteed"],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "2,2,1,1,1,2,2" }],
  generate: ({ nums }) => {
    const a = need(clampLen(parseNums(nums), 16)); const f: Frame[] = [];
    let cand: number | null = null, count = 0;
    a.forEach((x, i) => {
      if (count === 0) { cand = x; f.push({ message: `count is 0 → pick new candidate ${x}`, line: 2, arrays: [{ values: a, tones: { [i]: "compare" }, pointers: { i } }], vars: { cand, count } }); }
      const same = x === cand; count += same ? 1 : -1;
      f.push({ message: same ? `${x} == candidate → vote +1` : `${x} ≠ ${cand} → they cancel, vote −1`, line: 3, arrays: [{ values: a, tones: { [i]: same ? "found" : "warn" }, pointers: { i } }], vars: { cand, count } });
    });
    const occ = a.filter((x) => x === cand).length;
    f.push({ message: `Candidate ${cand} appears ${occ} times (n/2 = ${Math.floor(a.length / 2)}) → ${occ > a.length / 2 ? "majority ✓" : "no majority"}`, line: 5,
      arrays: [{ values: a, tones: Object.fromEntries(a.map((x, i) => [i, x === cand ? "found" : "muted"])) as Record<number, Tone> }], result: occ > a.length / 2 ? String(cand) : "none" });
    return f;
  },
};

export const dutchNationalFlag: Visualizer = {
  slug: "dutch-national-flag", title: "Sort 0s, 1s, 2s — Dutch National Flag", category: "Arrays",
  description: "Three regions: [0..low) are 0s, [low..mid) are 1s, (high..n) are 2s. mid scans the unknown zone.",
  code: ["int low = 0, mid = 0, high = n - 1;", "while (mid <= high) {", "  if (a[mid] == 0) swap(a[low++], a[mid++]);", "  else if (a[mid] == 1) mid++;", "  else swap(a[mid], a[high--]);  // don't move mid!", "}"],
  inputs: [{ key: "nums", label: "nums (0/1/2)", type: "numbers", defaultValue: "2,0,2,1,1,0,1,2,0" }],
  generate: ({ nums }) => {
    const v = clampLen(parseNums(nums).filter((x) => x === 0 || x === 1 || x === 2), 16); need(v);
    const a = v.map((x, id) => ({ x, id })); const f: Frame[] = [];
    let low = 0, mid = 0, high = a.length - 1;
    const tones = (): Record<number, Tone> => ({ ...rng(0, low - 1, "warn"), ...rng(low, mid - 1, "compare"), ...rng(high + 1, a.length - 1, "done") });
    const view = (extra: Record<number, Tone> = {}) => ({ values: a.map((o) => o.x), ids: a.map((o) => o.id), tones: { ...tones(), ...extra }, pointers: { low, mid, high } });
    f.push({ message: "Red = 0s zone, blue = 1s zone, purple = 2s zone. Everything between mid and high is unknown.", line: 0, arrays: [view()] });
    while (mid <= high) {
      const x = a[mid].x;
      if (x === 0) { f.push({ message: `a[mid]=0 → swap with low, advance low & mid`, line: 2, arrays: [view({ [mid]: "active", [low]: "active" })] }); [a[low], a[mid]] = [a[mid], a[low]]; low++; mid++; }
      else if (x === 1) { f.push({ message: `a[mid]=1 → already in the middle zone, mid++`, line: 3, arrays: [view({ [mid]: "active" })] }); mid++; }
      else { f.push({ message: `a[mid]=2 → swap with high, high-- (re-check the new a[mid])`, line: 4, arrays: [view({ [mid]: "active", [high]: "active" })] }); [a[mid], a[high]] = [a[high], a[mid]]; high--; }
      f.push({ message: "", line: 1, arrays: [view()] }); f[f.length - 1].message = `low=${low}, mid=${mid}, high=${high}`;
    }
    f.push({ message: "Sorted in a single pass.", arrays: [view()], result: a.map((o) => o.x).join(", ") });
    return f;
  },
};

export const trappingRainWater: Visualizer = {
  slug: "trapping-rain-water", title: "Trapping Rain Water — Two Pointers", category: "Arrays",
  description: "Water above a bar = min(maxLeft, maxRight) − height. Move the side with the smaller max: that max is the true limit.",
  code: ["int l = 0, r = n - 1, lmax = 0, rmax = 0, water = 0;", "while (l < r) {", "  if (h[l] < h[r]) {", "    lmax = max(lmax, h[l]); water += lmax - h[l]; l++;", "  } else {", "    rmax = max(rmax, h[r]); water += rmax - h[r]; r--;", "  }", "}"],
  inputs: [{ key: "h", label: "heights", type: "numbers", defaultValue: "0,1,0,2,1,0,1,3,2,1,2,1" }],
  generate: ({ h }) => {
    const a = need(clampLen(parseNums(h).map((x) => Math.max(0, x)), 16), 2); const n = a.length; const f: Frame[] = [];
    const water: (number | string)[] = a.map(() => 0);
    let l = 0, r = n - 1, lmax = 0, rmax = 0, total = 0;
    const snap = (msg: string, line: number, extra: Record<number, Tone> = {}) => f.push({ message: msg, line,
      arrays: [{ label: "bar heights", values: a, bars: true, tones: { ...extra }, pointers: { l, r } }, { label: "water trapped above each bar", values: [...water], tones: Object.fromEntries(water.map((w, i) => [i, (w as number) > 0 ? "compare" : "none"]).filter(([, t]) => t !== "none")) as Record<number, Tone> }],
      vars: { lmax, rmax, water: total } });
    snap("Start with pointers at both ends.", 0);
    while (l < r) {
      if (a[l] < a[r]) {
        lmax = Math.max(lmax, a[l]); const w = lmax - a[l]; water[l] = w; total += w;
        snap(`h[l]=${a[l]} < h[r]=${a[r]} → left side is the limit. lmax=${lmax}, water here = ${w}`, 3, { [l]: "active", [r]: "muted" }); l++;
      } else {
        rmax = Math.max(rmax, a[r]); const w = rmax - a[r]; water[r] = w; total += w;
        snap(`h[r]=${a[r]} ≤ h[l]=${a[l]} → right side is the limit. rmax=${rmax}, water here = ${w}`, 5, { [r]: "active", [l]: "muted" }); r--;
      }
    }
    snap(`Total trapped water = ${total}`, 7); f[f.length - 1].result = String(total);
    return f;
  },
};

/* ------------------------------ Stack ------------------------------ */
export const stockSpan: Visualizer = {
  slug: "stock-span", title: "Stock Span — Monotonic Stack", category: "Stack & Queue",
  description: "Span = days since the previous higher price. Pop every smaller-or-equal price; the stack top is the previous greater.",
  code: ["stack<int> st; // indices, prices decreasing", "for (int i = 0; i < n; i++) {", "  while (!st.empty() && p[st.top()] <= p[i]) st.pop();", "  span[i] = st.empty() ? i + 1 : i - st.top();", "  st.push(i);", "}"],
  inputs: [{ key: "nums", label: "prices", type: "numbers", defaultValue: "100,80,60,70,60,75,85" }],
  generate: ({ nums }) => {
    const p = need(clampLen(parseNums(nums), 14)); const span: (number | string)[] = p.map(() => ""); const st: number[] = []; const f: Frame[] = [];
    const s = () => st.map((k) => `${p[k]} (d${k})`);
    p.forEach((x, i) => {
      f.push({ message: `Day ${i}: price ${x}`, line: 1, arrays: [{ label: "prices", values: p, tones: { [i]: "active" }, pointers: { i } }, { label: "span", values: [...span] }], stacks: [{ label: "stack", items: s() }] });
      while (st.length && p[st[st.length - 1]] <= x) {
        const k = st.pop()!;
        f.push({ message: `${p[k]} ≤ ${x} → pop day ${k} (it's covered by today's span)`, line: 2, arrays: [{ label: "prices", values: p, tones: { [i]: "active", [k]: "muted" }, pointers: { i } }, { label: "span", values: [...span] }], stacks: [{ label: "stack", items: s() }] });
      }
      span[i] = st.length ? i - st[st.length - 1] : i + 1;
      st.push(i);
      f.push({ message: st.length > 1 ? `Previous higher price is day ${st[st.length - 2]} → span = ${span[i]}` : `No higher price before → span = ${span[i]}`, line: 3,
        arrays: [{ label: "prices", values: p, tones: { ...rng(i - (span[i] as number) + 1, i, "window"), [i]: "found" }, pointers: { i } }, { label: "span", values: [...span], tones: { [i]: "found" } }], stacks: [{ label: "stack", items: s(), tones: { [st.length - 1]: "active" } }] });
    });
    f.push({ message: "Each index is pushed and popped at most once → O(n).", arrays: [{ label: "span", values: span }], result: span.join(", ") });
    return f;
  },
};

export const largestRectangleHistogram: Visualizer = {
  slug: "largest-rectangle-histogram", title: "Largest Rectangle in Histogram", category: "Stack & Queue",
  description: "Keep an increasing stack. When a shorter bar arrives, each popped bar's rectangle is bounded on both sides.",
  code: ["stack<int> st; int best = 0;", "for (int i = 0; i <= n; i++) {", "  int h = (i == n) ? 0 : a[i];", "  while (!st.empty() && a[st.top()] > h) {", "    int height = a[st.top()]; st.pop();", "    int width = st.empty() ? i : i - st.top() - 1;", "    best = max(best, height * width);", "  }", "  st.push(i);", "}"],
  inputs: [{ key: "nums", label: "heights", type: "numbers", defaultValue: "2,1,5,6,2,3" }],
  generate: ({ nums }) => {
    const a = need(clampLen(parseNums(nums).map((x) => Math.max(0, x)), 14)); const n = a.length; const st: number[] = []; const f: Frame[] = [];
    let best = 0, bl = -1, br = -1;
    for (let i = 0; i <= n; i++) {
      const h = i === n ? 0 : a[i];
      f.push({ message: i === n ? "Sentinel height 0 flushes the stack" : `Bar ${i} (height ${h})`, line: 2, arrays: [{ values: a, bars: true, tones: { ...(bl >= 0 ? rng(bl, br, "found") : {}), ...(i < n ? { [i]: "active" } : {}) }, pointers: i < n ? { i } : {} }], stacks: [{ label: "stack (increasing heights)", items: st.map((k) => `${a[k]} (i${k})`) }], vars: { best } });
      while (st.length && a[st[st.length - 1]] > h) {
        const top = st.pop()!; const height = a[top]; const left = st.length ? st[st.length - 1] + 1 : 0; const width = i - left; const area = height * width;
        const better = area > best; if (better) { best = area; bl = left; br = i - 1; }
        f.push({ message: `Pop bar ${top} (h=${height}): spans [${left}..${i - 1}], width ${width} → area ${area}${better ? " ★ new best" : ""}`, line: 6,
          arrays: [{ values: a, bars: true, tones: { ...rng(left, i - 1, better ? "found" : "window"), [top]: "compare" } }], stacks: [{ label: "stack (increasing heights)", items: st.map((k) => `${a[k]} (i${k})`) }], vars: { height, width, area, best } });
      }
      if (i < n) st.push(i);
    }
    f.push({ message: `Largest rectangle = ${best}`, arrays: [{ values: a, bars: true, tones: bl >= 0 ? rng(bl, br, "found") : {} }], result: String(best) });
    return f;
  },
};

/* ----------------------------- Strings ----------------------------- */
export const kmp: Visualizer = {
  slug: "kmp", title: "KMP Pattern Search — LPS Array", category: "Strings",
  description: "Pre-compute LPS (longest proper prefix that is also a suffix). On a mismatch, jump j back to lps[j−1] instead of restarting.",
  code: ["// build lps", "for (int i = 1, len = 0; i < m; )", "  if (p[i] == p[len]) lps[i++] = ++len;", "  else if (len) len = lps[len - 1];", "  else lps[i++] = 0;", "// search", "for (int i = 0, j = 0; i < n; ) {", "  if (t[i] == p[j]) { i++; j++; if (j == m) { match(i - m); j = lps[j - 1]; } }", "  else if (j) j = lps[j - 1];  // reuse matched prefix", "  else i++;", "}"],
  inputs: [{ key: "text", label: "text", type: "text", defaultValue: "ababcabcabababd" }, { key: "pat", label: "pattern", type: "text", defaultValue: "ababd" }],
  generate: ({ text, pat }) => {
    const t = [...text.slice(0, 22)], p = [...pat.slice(0, 10)]; const n = t.length, m = p.length;
    if (!m || !n) throw new Error("Text and pattern must be non-empty.");
    const lps: (number | string)[] = p.map(() => ""); lps[0] = 0; const f: Frame[] = [];
    let i = 1, len = 0;
    f.push({ message: "Phase 1: build the LPS table for the pattern. lps[0] = 0.", line: 0, arrays: [{ label: "pattern", values: p }, { label: "lps", values: [...lps], tones: { 0: "found" } }] });
    while (i < m) {
      if (p[i] === p[len]) { len++; lps[i] = len; f.push({ message: `p[${i}]='${p[i]}' == p[${len - 1}] → lps[${i}] = ${len}`, line: 2, arrays: [{ label: "pattern", values: p, tones: { [i]: "found", [len - 1]: "compare" }, pointers: { i, len: len - 1 } }, { label: "lps", values: [...lps], tones: { [i]: "found" } }] }); i++; }
      else if (len) { f.push({ message: `Mismatch '${p[i]}' vs '${p[len]}' → len = lps[${len - 1}] = ${lps[len - 1]}`, line: 3, arrays: [{ label: "pattern", values: p, tones: { [i]: "warn", [len]: "warn" }, pointers: { i, len } }, { label: "lps", values: [...lps] }] }); len = lps[len - 1] as number; }
      else { lps[i] = 0; f.push({ message: `No prefix matches → lps[${i}] = 0`, line: 4, arrays: [{ label: "pattern", values: p, tones: { [i]: "muted" }, pointers: { i } }, { label: "lps", values: [...lps], tones: { [i]: "muted" } }] }); i++; }
    }
    const matches: number[] = []; let j = 0; i = 0;
    const view = (extra: Record<number, Tone>, msg: string, line: number) => {
      const shown = t.map(() => "") as string[]; p.forEach((c, k) => { if (i - j + k < n && i - j + k >= 0) shown[i - j + k] = c; });
      const ttones: Record<number, Tone> = {}; matches.forEach((s) => Object.assign(ttones, rng(s, s + m - 1, "done")));
      f.push({ message: msg, line, arrays: [{ label: "text", values: t, tones: { ...ttones, ...extra }, pointers: { i } }, { label: "pattern (aligned)", values: shown, tones: Object.fromEntries(Object.entries(extra).map(([k, v]) => [k, v])) as Record<number, Tone> }, { label: "lps", values: lps }], vars: { i, j } });
    };
    view({}, "Phase 2: scan the text. i never moves backwards.", 5);
    while (i < n) {
      if (t[i] === p[j]) {
        view({ ...rng(i - j, i - 1, "window"), [i]: "found" }, `t[${i}]='${t[i]}' matches p[${j}] → advance both`, 7);
        i++; j++;
        if (j === m) { matches.push(i - m); view(rng(i - m, i - 1, "found"), `Full match at index ${i - m}! j = lps[${j - 1}] = ${lps[j - 1]}`, 7); j = lps[j - 1] as number; }
      } else if (j) { view({ ...rng(i - j, i - 1, "window"), [i]: "warn" }, `Mismatch at t[${i}] → keep ${lps[j - 1]} matched chars: j = lps[${j - 1}] = ${lps[j - 1]}`, 8); j = lps[j - 1] as number; }
      else { view({ [i]: "warn" }, `Mismatch with j = 0 → move i forward`, 9); i++; }
    }
    f.push({ message: matches.length ? `Matches at ${matches.join(", ")} — O(n + m) total.` : "No match.", arrays: [{ label: "text", values: t, tones: Object.assign({}, ...matches.map((s) => rng(s, s + m - 1, "found"))) }], result: matches.length ? `[${matches.join(", ")}]` : "[]" });
    return f;
  },
};

/* ---------------------------- Recursion ---------------------------- */
export const towerOfHanoi: Visualizer = {
  slug: "tower-of-hanoi", title: "Tower of Hanoi — Recursion", category: "Recursion & Backtracking",
  description: "Move n−1 disks out of the way, move the biggest, then move the n−1 back on top. 2ⁿ − 1 moves.",
  code: ["void hanoi(int n, char from, char to, char via) {", "  if (n == 0) return;", "  hanoi(n - 1, from, via, to);   // clear the way", "  move(n, from, to);             // biggest disk", "  hanoi(n - 1, via, to, from);   // stack back on top", "}"],
  inputs: [{ key: "n", label: "disks (1-5)", type: "number", defaultValue: "3" }],
  generate: ({ n }) => {
    const N = Math.min(5, Math.max(1, parseNum(n, 3)));
    const pegs: Record<string, number[]> = { A: [], B: [], C: [] }; for (let d = N; d >= 1; d--) pegs.A.push(d);
    const f: Frame[] = []; let moves = 0; const calls: string[] = [];
    const disk = (d: number) => "▬".repeat(d) + ` ${d}`;
    const snap = (msg: string, line: number, hi?: string) => f.push({ message: msg, line, vars: { moves, minimum: 2 ** N - 1 },
      stacks: [
        ...["A", "B", "C"].map((k): StackState => ({ label: `peg ${k}`, items: pegs[k].map(disk), tones: hi === k && pegs[k].length ? { [pegs[k].length - 1]: "found" } : {} })),
        { label: "call stack", items: [...calls] },
      ] });
    snap(`Move all ${N} disks from A to C using B.`, 0);
    const rec = (k: number, from: string, to: string, via: string) => {
      if (k === 0) return;
      calls.push(`hanoi(${k},${from}→${to})`);
      if (k > 1) snap(`To move disk ${k}, first move the ${k - 1} smaller disk(s) ${from} → ${via}`, 2);
      rec(k - 1, from, via, to);
      pegs[to].push(pegs[from].pop()!); moves++;
      snap(`Move disk ${k}: ${from} → ${to}`, 3, to);
      rec(k - 1, via, to, from);
      calls.pop();
    };
    rec(N, "A", "C", "B");
    snap(`Done in ${moves} moves (= 2^${N} − 1).`, 5, "C"); f[f.length - 1].result = `${moves} moves`;
    return f;
  },
};

/* ------------------------------ Graphs ------------------------------ */
export const rottenOranges: Visualizer = {
  slug: "rotten-oranges", title: "Rotten Oranges — Multi-Source BFS", category: "Graphs",
  description: "Push ALL rotten oranges into the queue first; each BFS level is one minute of spreading.",
  code: ["queue<pair<int,int>> q;  // all rotten cells at time 0", "while (!q.empty() && fresh > 0) {", "  for (int sz = q.size(); sz--; ) {", "    auto [r, c] = q.front(); q.pop();", "    for (each 4-neighbour fresh cell) { rot it; fresh--; q.push(it); }", "  }", "  minutes++;", "}", "return fresh == 0 ? minutes : -1;"],
  inputs: [{ key: "grid", label: "grid (0 empty,1 fresh,2 rotten)", type: "grid", defaultValue: "211\n110\n011" }],
  generate: ({ grid }) => {
    const g = grid.trim().split(/\n+/).slice(0, 8).map((row) => [...row.trim().replace(/[^012]/g, "")].slice(0, 10).map(Number));
    if (!g.length || !g[0].length) throw new Error("Enter rows of 0/1/2.");
    const R = g.length, C = Math.max(...g.map((r) => r.length)); g.forEach((r) => { while (r.length < C) r.push(0); });
    const time: (number | null)[][] = g.map((r) => r.map((v) => (v === 2 ? 0 : null)));
    const f: Frame[] = []; let q: [number, number][] = []; let fresh = 0, minutes = 0;
    g.forEach((r, i) => r.forEach((v, j) => { if (v === 2) q.push([i, j]); if (v === 1) fresh++; }));
    const sym = (v: number, i: number, j: number) => (v === 0 ? "" : v === 1 ? "🍊" : `☠${time[i][j]}`);
    const snap = (msg: string, line: number, active: [number, number][] = []) => {
      const tones: Record<string, Tone> = {};
      g.forEach((r, i) => r.forEach((v, j) => { if (v === 1) tones[`${i},${j}`] = "found"; if (v === 2) tones[`${i},${j}`] = "warn"; if (v === 0) tones[`${i},${j}`] = "muted"; }));
      active.forEach(([i, j]) => (tones[`${i},${j}`] = "active"));
      f.push({ message: msg, line, table: { rows: g.map((r, i) => r.map((v, j) => sym(v, i, j))), tones }, vars: { minute: minutes, fresh, queue: q.length } });
    };
    snap(`${q.length} rotten orange(s) start in the queue together; ${fresh} fresh.`, 0, q);
    while (q.length && fresh > 0) {
      const next: [number, number][] = [];
      for (const [r, c] of q) for (const [dr, dc] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
        const nr = r + dr, nc = c + dc;
        if (nr >= 0 && nc >= 0 && nr < R && nc < C && g[nr][nc] === 1) { g[nr][nc] = 2; time[nr][nc] = minutes + 1; fresh--; next.push([nr, nc]); }
      }
      minutes++; q = next;
      snap(next.length ? `Minute ${minutes}: ${next.length} orange(s) rot. ${fresh} fresh left.` : "Nothing new rotted.", 4, next);
    }
    const ans = fresh === 0 ? minutes : -1;
    snap(fresh === 0 ? `All oranges rotten after ${minutes} minute(s).` : `${fresh} fresh orange(s) can never be reached → -1`, 8);
    f[f.length - 1].result = String(ans);
    return f;
  },
};

function parseDirected(s: string) {
  const edges: { from: string; to: string; weight?: number }[] = []; const ids = new Set<string>();
  s.split(/[\s,]+/).filter(Boolean).slice(0, 24).forEach((tok) => {
    const m = tok.match(/^([A-Za-z0-9]+)(?:[->]|->)([A-Za-z0-9]+)(?::(-?\d+))?$/);
    if (!m) throw new Error(`Bad edge "${tok}". Use A>B (directed) or A-B`);
    edges.push({ from: m[1], to: m[2], weight: m[3] !== undefined ? Number(m[3]) : undefined }); ids.add(m[1]); ids.add(m[2]);
  });
  const list = [...ids].sort(); if (list.length > 12) throw new Error("Use at most 12 nodes.");
  const nodes = list.map((id, i) => { const a = (2 * Math.PI * i) / list.length - Math.PI / 2; return { id, x: 50 + 46 * Math.cos(a), y: 50 + 46 * Math.sin(a) }; });
  return { nodes, edges, list };
}

export const topologicalSort: Visualizer = {
  slug: "topological-sort", title: "Topological Sort — Kahn's Algorithm", category: "Graphs",
  description: "Repeatedly take a node with in-degree 0 (no remaining prerequisites) and remove its outgoing edges. Leftovers ⇒ cycle.",
  code: ["for (u : nodes) if (indeg[u] == 0) q.push(u);", "while (!q.empty()) {", "  int u = q.front(); q.pop(); order.push_back(u);", "  for (int v : adj[u])", "    if (--indeg[v] == 0) q.push(v);", "}", "if (order.size() < n) → cycle!"],
  inputs: [{ key: "edges", label: "directed edges (A>B = A before B)", type: "text", defaultValue: "A>C,B>C,B>D,C>E,D>E,E>F" }],
  generate: ({ edges }) => {
    const g = parseDirected(edges); const indeg: Record<string, number> = {}; const adj: Record<string, string[]> = {};
    g.list.forEach((u) => { indeg[u] = 0; adj[u] = []; }); g.edges.forEach((e) => { adj[e.from].push(e.to); indeg[e.to]++; });
    const f: Frame[] = []; const tones: Record<string, Tone> = {}; const et: Record<string, Tone> = {}; const order: string[] = [];
    const q = g.list.filter((u) => indeg[u] === 0); q.forEach((u) => (tones[u] = "window"));
    const graph = (extra: Record<string, Tone> = {}): GraphState => ({ nodes: g.nodes, edges: g.edges, directed: true, nodeTones: { ...tones, ...extra }, edgeTones: { ...et }, badges: Object.fromEntries(g.list.map((u) => [u, `in:${indeg[u]}`])) });
    f.push({ message: `Nodes with in-degree 0 go into the queue: ${q.join(", ") || "none"}`, line: 0, graph: graph(), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "order", values: [] }] });
    while (q.length) {
      const u = q.shift()!; order.push(u); tones[u] = "found";
      f.push({ message: `Take ${u} — all its prerequisites are done`, line: 2, graph: graph({ [u]: "active" }), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "order", values: [...order] }] });
      for (const v of adj[u]) {
        indeg[v]--; et[`${u}-${v}`] = "muted";
        const ready = indeg[v] === 0; if (ready) { q.push(v); tones[v] = "window"; }
        f.push({ message: `Remove edge ${u}→${v}: in-degree of ${v} becomes ${indeg[v]}${ready ? " → ready, enqueue" : ""}`, line: 4, graph: graph({ [u]: "active", [v]: ready ? "compare" : "warn" }), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "order", values: [...order] }] });
      }
    }
    const cyc = order.length < g.list.length;
    f.push({ message: cyc ? `Only ${order.length}/${g.list.length} nodes processed → the rest form a cycle!` : "Every node processed → valid topological order.", line: 6, graph: graph(Object.fromEntries(g.list.filter((u) => !order.includes(u)).map((u) => [u, "warn" as Tone]))), arrays: [{ label: "order", values: order }], result: cyc ? "cycle detected" : order.join(" → ") });
    return f;
  },
};

export const unionFind: Visualizer = {
  slug: "union-find", title: "Disjoint Set Union (Union-Find)", category: "Graphs",
  description: "Each set is a tree; find() walks to the root (with path compression), union() links roots by rank. Nearly O(1) per op.",
  code: ["int find(int x) {", "  return parent[x] == x ? x : parent[x] = find(parent[x]);", "}", "bool unite(int a, int b) {", "  a = find(a); b = find(b);", "  if (a == b) return false;        // already connected → cycle", "  if (rank[a] < rank[b]) swap(a, b);", "  parent[b] = a; if (rank[a] == rank[b]) rank[a]++;", "  return true;", "}"],
  inputs: [{ key: "n", label: "n (≤ 10)", type: "number", defaultValue: "7" }, { key: "ops", label: "unions a-b", type: "text", defaultValue: "0-1,2-3,1-3,4-5,5-6,0-2,3-6" }],
  generate: ({ n, ops }) => {
    const N = Math.min(10, Math.max(2, parseNum(n, 7)));
    const pairs = ops.split(/[\s,]+/).filter(Boolean).slice(0, 14).map((t) => { const m = t.match(/^(\d+)-(\d+)$/); if (!m || +m[1] >= N || +m[2] >= N) throw new Error(`Bad union "${t}" (use a-b with 0 ≤ a,b < n)`); return [+m[1], +m[2]] as [number, number]; });
    const parent = Array.from({ length: N }, (_, i) => i), rank = Array(N).fill(0); const f: Frame[] = [];
    const nodes = Array.from({ length: N }, (_, i) => { const a = (2 * Math.PI * i) / N - Math.PI / 2; return { id: String(i), x: 50 + 46 * Math.cos(a), y: 50 + 46 * Math.sin(a) }; });
    const graph = (tones: Record<string, Tone> = {}): GraphState => ({ nodes, directed: true, edges: parent.map((p, i) => ({ from: String(i), to: String(p) })).filter((e) => e.from !== e.to), nodeTones: { ...Object.fromEntries(parent.map((p, i) => [String(i), p === i ? "done" as Tone : "none" as Tone]).filter(([, t]) => t !== "none")), ...tones } });
    const arrs = (hi: Record<number, Tone> = {}) => [{ label: "parent", values: [...parent], tones: hi }, { label: "rank", values: [...rank] }];
    f.push({ message: "Every element starts as its own set (its own root, shown purple). Arrows point to parents.", line: 0, graph: graph(), arrays: arrs() });
    let comps = N;
    const find = (x: number, path: number[]): number => { path.push(x); if (parent[x] === x) return x; const r = find(parent[x], path); parent[x] = r; return r; };
    for (const [a, b] of pairs) {
      const pa: number[] = [], pb: number[] = [];
      const ra = find(a, pa), rb = find(b, pb);
      f.push({ message: `unite(${a}, ${b}): find(${a}) = ${ra} via ${pa.join("→")}, find(${b}) = ${rb} via ${pb.join("→")} (paths compressed)`, line: 4,
        graph: graph(Object.fromEntries([...pa, ...pb].map((x) => [String(x), "compare" as Tone]).concat([[String(ra), "active"], [String(rb), "active"]]))), arrays: arrs({ [a]: "compare", [b]: "compare" }), vars: { components: comps } });
      if (ra === rb) { f.push({ message: `Same root ${ra} → already connected (this edge would form a cycle)`, line: 5, graph: graph({ [String(ra)]: "warn" }), arrays: arrs(), vars: { components: comps } }); continue; }
      let A = ra, B = rb; if (rank[A] < rank[B]) [A, B] = [B, A];
      parent[B] = A; if (rank[A] === rank[B]) rank[A]++; comps--;
      f.push({ message: `Attach root ${B} under root ${A} (union by rank). Components: ${comps}`, line: 7, graph: graph({ [String(A)]: "found", [String(B)]: "found" }), arrays: arrs({ [B]: "found" }), vars: { components: comps } });
    }
    const groups: Record<number, number[]> = {}; for (let i = 0; i < N; i++) (groups[find(i, [])] ??= []).push(i);
    f.push({ message: `${comps} connected component(s).`, graph: graph(), arrays: arrs(), result: Object.values(groups).map((g) => `{${g.join(",")}}`).join(" ") });
    return f;
  },
};

/* -------------------------------- DP -------------------------------- */
export const knapsack01: Visualizer = {
  slug: "knapsack-01", title: "0/1 Knapsack — 2D DP Table", category: "Dynamic Programming",
  description: "dp[i][w] = best value using the first i items with capacity w. Either skip item i, or take it (if it fits).",
  code: ["for (int i = 1; i <= n; i++)", "  for (int w = 0; w <= W; w++) {", "    dp[i][w] = dp[i-1][w];                          // skip", "    if (wt[i-1] <= w)", "      dp[i][w] = max(dp[i][w], val[i-1] + dp[i-1][w - wt[i-1]]); // take", "  }", "return dp[n][W];"],
  inputs: [{ key: "wt", label: "weights", type: "numbers", defaultValue: "1,3,4,5" }, { key: "val", label: "values", type: "numbers", defaultValue: "1,4,5,7" }, { key: "W", label: "capacity (≤ 10)", type: "number", defaultValue: "7" }],
  generate: ({ wt, val, W }) => {
    const w = clampLen(parseNums(wt), 5), v = clampLen(parseNums(val), 5), C = Math.min(10, Math.max(1, parseNum(W, 7)));
    if (!w.length || w.length !== v.length) throw new Error("weights and values must have the same length.");
    const n = w.length; const dp: (number | null)[][] = Array.from({ length: n + 1 }, (_, i) => Array.from({ length: C + 1 }, () => (i === 0 ? 0 : null)));
    const f: Frame[] = []; const tbl = (t: Record<string, Tone>) => ({ rows: dp.map((r) => [...r]), rowLabels: ["∅", ...w.map((x, i) => `i${i + 1} w${x} v${v[i]}`)], colLabels: Array.from({ length: C + 1 }, (_, i) => `${i}`), tones: t });
    f.push({ message: "Row 0: with no items, value is 0 for every capacity.", line: 0, table: tbl({}) });
    for (let i = 1; i <= n; i++) for (let c = 0; c <= C; c++) {
      const skip = dp[i - 1][c] as number;
      if (w[i - 1] <= c) {
        const take = v[i - 1] + (dp[i - 1][c - w[i - 1]] as number); dp[i][c] = Math.max(skip, take);
        f.push({ message: `cap ${c}, item ${i} (w${w[i - 1]}, v${v[i - 1]}): skip = ${skip}, take = ${v[i - 1]} + ${dp[i - 1][c - w[i - 1]]} = ${take} → ${dp[i][c]}`, line: 4, table: tbl({ [`${i - 1},${c}`]: "compare", [`${i - 1},${c - w[i - 1]}`]: "window", [`${i},${c}`]: take > skip ? "found" : "active" }) });
      } else { dp[i][c] = skip; f.push({ message: `cap ${c}: item ${i} (w${w[i - 1]}) doesn't fit → copy from above (${skip})`, line: 2, table: tbl({ [`${i - 1},${c}`]: "compare", [`${i},${c}`]: "muted" }) }); }
    }
    const path: Record<string, Tone> = {}; const chosen: number[] = []; let c = C;
    for (let i = n; i >= 1; i--) { path[`${i},${c}`] = "window"; if (dp[i][c] !== dp[i - 1][c]) { chosen.unshift(i); path[`${i},${c}`] = "found"; c -= w[i - 1]; } }
    f.push({ message: `Best value = ${dp[n][C]}. Trace back: items ${chosen.join(", ")} were taken (green).`, line: 6, table: tbl(path), result: `${dp[n][C]} (items ${chosen.join(", ")})` });
    return f;
  },
};

export const editDistance: Visualizer = {
  slug: "edit-distance", title: "Edit Distance (Levenshtein)", category: "Dynamic Programming",
  description: "dp[i][j] = min edits to turn the first i chars of A into the first j chars of B. Match → diagonal; else 1 + min(insert, delete, replace).",
  code: ["dp[i][0] = i; dp[0][j] = j;", "for i, j:", "  if (a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1];", "  else dp[i][j] = 1 + min({ dp[i-1][j],     // delete", "                           dp[i][j-1],     // insert", "                           dp[i-1][j-1] }); // replace"],
  inputs: [{ key: "a", label: "word1", type: "text", defaultValue: "horse" }, { key: "b", label: "word2", type: "text", defaultValue: "ros" }],
  generate: ({ a, b }) => {
    const A = a.slice(0, 8), B = b.slice(0, 8), n = A.length, m = B.length;
    const dp: (number | null)[][] = Array.from({ length: n + 1 }, (_, i) => Array.from({ length: m + 1 }, (_, j) => (i === 0 ? j : j === 0 ? i : null)));
    const f: Frame[] = []; const tbl = (t: Record<string, Tone>) => ({ rows: dp.map((r) => [...r]), rowLabels: ["∅", ...A], colLabels: ["∅", ...B], tones: t });
    f.push({ message: "Base cases: turning i chars into \"\" takes i deletions; \"\" into j chars takes j inserts.", line: 0, table: tbl({}) });
    for (let i = 1; i <= n; i++) for (let j = 1; j <= m; j++) {
      if (A[i - 1] === B[j - 1]) { dp[i][j] = dp[i - 1][j - 1]; f.push({ message: `'${A[i - 1]}' == '${B[j - 1]}' → no edit, copy diagonal ${dp[i][j]}`, line: 2, table: tbl({ [`${i - 1},${j - 1}`]: "compare", [`${i},${j}`]: "found" }) }); }
      else {
        const del = dp[i - 1][j] as number, ins = dp[i][j - 1] as number, rep = dp[i - 1][j - 1] as number; dp[i][j] = 1 + Math.min(del, ins, rep);
        const op = rep <= del && rep <= ins ? "replace" : del <= ins ? "delete" : "insert";
        f.push({ message: `'${A[i - 1]}' ≠ '${B[j - 1]}' → 1 + min(del ${del}, ins ${ins}, rep ${rep}) = ${dp[i][j]} (${op})`, line: 3, table: tbl({ [`${i - 1},${j}`]: "compare", [`${i},${j - 1}`]: "compare", [`${i - 1},${j - 1}`]: "compare", [`${i},${j}`]: "active" }) });
      }
    }
    f.push({ message: `Minimum edits = ${dp[n][m]}`, line: 1, table: tbl({ [`${n},${m}`]: "found" }), result: String(dp[n][m]) });
    return f;
  },
};

export const lis: Visualizer = {
  slug: "lis", title: "Longest Increasing Subsequence — O(n²) DP", category: "Dynamic Programming",
  description: "dp[i] = length of the longest increasing subsequence ending at i. Look back at every smaller element j < i.",
  code: ["vector<int> dp(n, 1);", "for (int i = 1; i < n; i++)", "  for (int j = 0; j < i; j++)", "    if (a[j] < a[i])", "      dp[i] = max(dp[i], dp[j] + 1);", "return *max_element(dp.begin(), dp.end());"],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "10,9,2,5,3,7,101,18" }],
  generate: ({ nums }) => {
    const a = need(clampLen(parseNums(nums), 10)); const n = a.length; const dp = Array(n).fill(1); const prev = Array(n).fill(-1); const f: Frame[] = [];
    f.push({ message: "Every element alone is an increasing subsequence of length 1.", line: 0, arrays: [{ label: "nums", values: a }, { label: "dp (LIS ending here)", values: [...dp] }] });
    for (let i = 1; i < n; i++) for (let j = 0; j < i; j++) {
      const ok = a[j] < a[i]; const better = ok && dp[j] + 1 > dp[i];
      if (better) { dp[i] = dp[j] + 1; prev[i] = j; }
      f.push({ message: ok ? `${a[j]} < ${a[i]} → extend: dp[${j}]+1 = ${dp[j] + (better ? 0 : 1)}${better ? ` → dp[${i}] = ${dp[i]}` : " (no improvement)"}` : `${a[j]} ≥ ${a[i]} → can't extend`, line: ok ? 4 : 3,
        arrays: [{ label: "nums", values: a, tones: { [i]: "active", [j]: ok ? "compare" : "muted" }, pointers: { i, j } }, { label: "dp (LIS ending here)", values: [...dp], tones: { [i]: better ? "found" : "active", [j]: "compare" } }] });
    }
    let best = 0; dp.forEach((d, i) => { if (d > dp[best]) best = i; });
    const seq: number[] = []; const t: Record<number, Tone> = {}; for (let k = best; k >= 0; k = prev[k]) { seq.unshift(a[k]); t[k] = "found"; }
    f.push({ message: `LIS length = ${dp[best]}: ${seq.join(" < ")}`, line: 5, arrays: [{ label: "nums", values: a, tones: t }, { label: "dp", values: dp, tones: { [best]: "found" } }], result: `${dp[best]} (${seq.join(", ")})` });
    return f;
  },
};

export const uniquePaths: Visualizer = {
  slug: "unique-paths", title: "Unique Paths — Grid DP", category: "Dynamic Programming",
  description: "You can only move right or down, so paths to a cell = paths from above + paths from the left.",
  code: ["dp[0][*] = dp[*][0] = 1;   // one straight path", "for (int r = 1; r < m; r++)", "  for (int c = 1; c < n; c++)", "    dp[r][c] = dp[r-1][c] + dp[r][c-1];", "return dp[m-1][n-1];"],
  inputs: [{ key: "m", label: "rows (≤ 7)", type: "number", defaultValue: "3" }, { key: "n", label: "cols (≤ 8)", type: "number", defaultValue: "7" }],
  generate: ({ m, n }) => {
    const R = Math.min(7, Math.max(1, parseNum(m, 3))), C = Math.min(8, Math.max(1, parseNum(n, 7)));
    const dp: (number | null)[][] = Array.from({ length: R }, (_, r) => Array.from({ length: C }, (_, c) => (r === 0 || c === 0 ? 1 : null)));
    const f: Frame[] = []; const tbl = (t: Record<string, Tone>) => ({ rows: dp.map((x) => [...x]), tones: t });
    f.push({ message: "First row and column: only one way (all right or all down).", line: 0, table: tbl({}) });
    for (let r = 1; r < R; r++) for (let c = 1; c < C; c++) {
      dp[r][c] = (dp[r - 1][c] as number) + (dp[r][c - 1] as number);
      f.push({ message: `dp[${r}][${c}] = up ${dp[r - 1][c]} + left ${dp[r][c - 1]} = ${dp[r][c]}`, line: 3, table: tbl({ [`${r - 1},${c}`]: "compare", [`${r},${c - 1}`]: "compare", [`${r},${c}`]: "active" }) });
    }
    f.push({ message: `${dp[R - 1][C - 1]} unique paths from top-left to bottom-right.`, line: 4, table: tbl({ [`${R - 1},${C - 1}`]: "found", "0,0": "found" }), result: String(dp[R - 1][C - 1]) });
    return f;
  },
};
