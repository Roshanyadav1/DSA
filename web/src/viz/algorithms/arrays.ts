import { type Frame, type Tone, type Visualizer, parseNums, parseNum, clampLen } from "../types";

const rangeTones = (l: number, r: number, tone: Tone, base: Record<number, Tone> = {}) => {
  const t: Record<number, Tone> = { ...base };
  for (let k = l; k <= r; k++) t[k] ??= tone;
  return t;
};

/* ------------------------------ Kadane ------------------------------ */
export const kadane: Visualizer = {
  slug: "kadane",
  title: "Kadane's Algorithm — Maximum Subarray",
  category: "Arrays",
  description: "Extend the current subarray while it helps; restart when the running sum would drag us down.",
  code: [
    "int cur = nums[0], best = nums[0];",
    "for (int i = 1; i < n; i++) {",
    "  // extend previous run or start fresh at i",
    "  cur = max(nums[i], cur + nums[i]);",
    "  best = max(best, cur);",
    "}",
    "return best;",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "-2,1,-3,4,-1,2,1,-5,4" }],
  generate: ({ nums }) => {
    const a = clampLen(parseNums(nums), 16);
    if (!a.length) throw new Error("Enter at least one number.");
    const f: Frame[] = [];
    let cur = a[0], best = a[0], start = 0, bs = 0, be = 0;
    const snap = (i: number, msg: string, line: number) =>
      f.push({
        message: msg, line,
        arrays: [{ values: a, tones: rangeTones(bs, be, "found", rangeTones(start, i, "window", { [i]: "active" })), pointers: { i } }],
        vars: { cur, best, start, bestRange: `[${bs}..${be}]` },
      });
    snap(0, `Start: cur = best = nums[0] = ${a[0]}`, 0);
    for (let i = 1; i < a.length; i++) {
      if (a[i] > cur + a[i]) {
        cur = a[i]; start = i;
        snap(i, `nums[${i}]=${a[i]} alone beats cur+nums[i] → restart the run at index ${i}. cur = ${cur}`, 3);
      } else {
        cur = cur + a[i];
        snap(i, `Extend the run with nums[${i}]=${a[i]} → cur = ${cur}`, 3);
      }
      if (cur > best) { best = cur; bs = start; be = i; snap(i, `cur (${cur}) > best → best = ${best}, range [${bs}..${be}]`, 4); }
    }
    f.push({ message: `Done. Maximum subarray sum = ${best}`, line: 6, arrays: [{ values: a, tones: rangeTones(bs, be, "found") }], vars: { best }, result: `${best} (indices ${bs}..${be})` });
    return f;
  },
};

/* ---------------------------- Prefix sum ---------------------------- */
export const prefixSum: Visualizer = {
  slug: "prefix-sum",
  title: "Prefix Sum — Range Sum Query",
  category: "Arrays",
  description: "Pre-compute running totals once, then answer any range sum in O(1).",
  code: [
    "prefix[0] = 0;",
    "for (int i = 0; i < n; i++)",
    "  prefix[i + 1] = prefix[i] + nums[i];",
    "",
    "// sum of nums[l..r]",
    "return prefix[r + 1] - prefix[l];",
  ],
  inputs: [
    { key: "nums", label: "nums", type: "numbers", defaultValue: "3,-1,4,1,5,9,2,6" },
    { key: "l", label: "l", type: "number", defaultValue: "2" },
    { key: "r", label: "r", type: "number", defaultValue: "5" },
  ],
  generate: ({ nums, l, r }) => {
    const a = clampLen(parseNums(nums), 14);
    const L = parseNum(l), R = parseNum(r);
    if (!a.length) throw new Error("Enter numbers.");
    if (L < 0 || R >= a.length || L > R) throw new Error(`Need 0 ≤ l ≤ r < ${a.length}.`);
    const p: (number | string)[] = [0, ...a.map(() => "")];
    const f: Frame[] = [];
    f.push({ message: "prefix[0] = 0 (sum of zero elements)", line: 0, arrays: [{ label: "nums", values: a }, { label: "prefix", values: [...p], tones: { 0: "found" } }] });
    for (let i = 0; i < a.length; i++) {
      p[i + 1] = (p[i] as number) + a[i];
      f.push({ message: `prefix[${i + 1}] = prefix[${i}] + nums[${i}] = ${p[i]} + ${a[i]} = ${p[i + 1]}`, line: 2,
        arrays: [{ label: "nums", values: a, tones: { [i]: "active" } }, { label: "prefix", values: [...p], tones: { [i]: "compare", [i + 1]: "found" } }] });
    }
    const ans = (p[R + 1] as number) - (p[L] as number);
    f.push({ message: `Query sum(${L}..${R}) = prefix[${R + 1}] − prefix[${L}] = ${p[R + 1]} − ${p[L]} = ${ans}`, line: 5,
      arrays: [{ label: "nums", values: a, tones: rangeTones(L, R, "window") }, { label: "prefix", values: p, tones: { [L]: "compare", [R + 1]: "found" } }],
      result: String(ans) });
    return f;
  },
};

/* ------------------------- Valid palindrome ------------------------- */
export const validPalindrome: Visualizer = {
  slug: "valid-palindrome",
  title: "Valid Palindrome — Two Pointers",
  category: "Strings",
  description: "Walk inward from both ends, skipping non-alphanumerics, comparing lowercase characters.",
  code: [
    "int l = 0, r = s.size() - 1;",
    "while (l < r) {",
    "  if (!isalnum(s[l])) { l++; continue; }",
    "  if (!isalnum(s[r])) { r--; continue; }",
    "  if (tolower(s[l]) != tolower(s[r])) return false;",
    "  l++; r--;",
    "}",
    "return true;",
  ],
  inputs: [{ key: "s", label: "s", type: "text", defaultValue: "A man, a plan, a canal: Panama" }],
  generate: ({ s }) => {
    const chars = [...s.slice(0, 32)].map((c) => (c === " " ? "␣" : c));
    const isAl = (c: string) => /[a-z0-9]/i.test(c);
    const f: Frame[] = [];
    const done: Record<number, Tone> = {};
    let l = 0, r = chars.length - 1;
    const snap = (msg: string, line: number, extra: Record<number, Tone> = {}) =>
      f.push({ message: msg, line, arrays: [{ values: chars, tones: { ...done, ...extra }, pointers: { l, r } }], vars: { l, r } });
    snap("Place l at the start and r at the end.", 0);
    while (l < r) {
      if (!isAl(chars[l])) { done[l] = "muted"; snap(`'${chars[l]}' is not alphanumeric → skip (l++)`, 2, { [l]: "muted" }); l++; continue; }
      if (!isAl(chars[r])) { done[r] = "muted"; snap(`'${chars[r]}' is not alphanumeric → skip (r--)`, 3, { [r]: "muted" }); r--; continue; }
      if (chars[l].toLowerCase() !== chars[r].toLowerCase()) {
        snap(`'${chars[l]}' ≠ '${chars[r]}' → not a palindrome`, 4, { [l]: "warn", [r]: "warn" });
        f[f.length - 1].result = "false";
        return f;
      }
      snap(`'${chars[l]}' == '${chars[r]}' (case-insensitive) ✓ move both inward`, 5, { [l]: "found", [r]: "found" });
      done[l] = "done"; done[r] = "done"; l++; r--;
    }
    snap("Pointers met — every pair matched.", 7);
    f[f.length - 1].result = "true";
    return f;
  },
};

/* --------------------------- Two Sum (hash) --------------------------- */
export const twoSumHashmap: Visualizer = {
  slug: "two-sum-hashmap",
  title: "Two Sum — Hash Map",
  category: "Hashing",
  description: "For each number, ask the map: have I already seen target − num?",
  code: [
    "unordered_map<int,int> seen; // value -> index",
    "for (int i = 0; i < n; i++) {",
    "  int need = target - nums[i];",
    "  if (seen.count(need))",
    "    return {seen[need], i};",
    "  seen[nums[i]] = i;",
    "}",
  ],
  inputs: [
    { key: "nums", label: "nums", type: "numbers", defaultValue: "2,7,11,15,3,6" },
    { key: "target", label: "target", type: "number", defaultValue: "9" },
  ],
  generate: ({ nums, target }) => {
    const a = clampLen(parseNums(nums), 14), t = parseNum(target);
    const seen = new Map<number, number>();
    const f: Frame[] = [];
    const entries = () => [...seen.entries()].map(([k, v]) => [String(k), v] as [string, number]);
    f.push({ message: "Start with an empty map of value → index.", line: 0, arrays: [{ values: a }], maps: [{ label: "seen", entries: [] }] });
    for (let i = 0; i < a.length; i++) {
      const need = t - a[i];
      f.push({ message: `i=${i}: need = ${t} − ${a[i]} = ${need}. Is ${need} in the map?`, line: 2,
        arrays: [{ values: a, tones: { [i]: "active" }, pointers: { i } }], maps: [{ label: "seen", entries: entries() }], vars: { i, need } });
      if (seen.has(need)) {
        const j = seen.get(need)!;
        f.push({ message: `Yes! ${need} was seen at index ${j}. Answer = [${j}, ${i}]`, line: 4,
          arrays: [{ values: a, tones: { [i]: "found", [j]: "found" }, pointers: { i } }], maps: [{ label: "seen", entries: entries(), highlight: String(need) }], result: `[${j}, ${i}]` });
        return f;
      }
      seen.set(a[i], i);
      f.push({ message: `No. Store ${a[i]} → ${i} and move on.`, line: 5,
        arrays: [{ values: a, tones: { [i]: "done" }, pointers: { i } }], maps: [{ label: "seen", entries: entries(), highlight: String(a[i]) }], vars: { i, need } });
    }
    f.push({ message: "No pair adds up to the target.", arrays: [{ values: a }], maps: [{ label: "seen", entries: entries() }], result: "[]" });
    return f;
  },
};

/* ---------------------- Two pointers on sorted array ---------------------- */
export const twoPointersPairSum: Visualizer = {
  slug: "two-pointers-pair-sum",
  title: "Two Sum II — Two Pointers on a Sorted Array",
  category: "Two Pointers",
  description: "Sum too small → move left up. Too big → move right down. Sortedness makes each move safe.",
  code: [
    "int l = 0, r = n - 1;",
    "while (l < r) {",
    "  int sum = a[l] + a[r];",
    "  if (sum == target) return {l, r};",
    "  if (sum < target) l++;   // need bigger",
    "  else r--;                // need smaller",
    "}",
  ],
  inputs: [
    { key: "nums", label: "sorted nums", type: "numbers", defaultValue: "1,3,4,6,8,11,14" },
    { key: "target", label: "target", type: "number", defaultValue: "17" },
  ],
  generate: ({ nums, target }) => {
    const a = clampLen(parseNums(nums), 16).sort((x, y) => x - y), t = parseNum(target);
    const f: Frame[] = [];
    let l = 0, r = a.length - 1;
    const elim: Record<number, Tone> = {};
    while (l < r) {
      const sum = a[l] + a[r];
      f.push({ message: `a[${l}] + a[${r}] = ${a[l]} + ${a[r]} = ${sum}`, line: 2,
        arrays: [{ values: a, tones: { ...elim, [l]: "active", [r]: "active" }, pointers: { l, r } }], vars: { l, r, sum, target: t } });
      if (sum === t) {
        f.push({ message: `Found it: ${sum} == ${t}`, line: 3, arrays: [{ values: a, tones: { ...elim, [l]: "found", [r]: "found" }, pointers: { l, r } }], result: `[${l}, ${r}]` });
        return f;
      }
      if (sum < t) { elim[l] = "muted"; f.push({ message: `${sum} < ${t}: a[${l}] can't pair with anything → l++`, line: 4, arrays: [{ values: a, tones: { ...elim }, pointers: { l, r } }] }); l++; }
      else { elim[r] = "muted"; f.push({ message: `${sum} > ${t}: a[${r}] is too big for any partner → r--`, line: 5, arrays: [{ values: a, tones: { ...elim }, pointers: { l, r } }] }); r--; }
    }
    f.push({ message: "Pointers crossed — no pair found.", arrays: [{ values: a, tones: elim }], result: "none" });
    return f;
  },
};

/* ----------------------- Fixed-size sliding window ----------------------- */
export const slidingWindowMaxSum: Visualizer = {
  slug: "sliding-window-max-sum",
  title: "Max Sum Subarray of Size K — Sliding Window",
  category: "Sliding Window",
  description: "Slide a window of k: add the element entering, subtract the one leaving.",
  code: [
    "int sum = 0, best = INT_MIN;",
    "for (int r = 0; r < n; r++) {",
    "  sum += a[r];                 // grow",
    "  if (r >= k - 1) {",
    "    best = max(best, sum);",
    "    sum -= a[r - k + 1];       // shrink",
    "  }",
    "}",
  ],
  inputs: [
    { key: "nums", label: "nums", type: "numbers", defaultValue: "2,1,5,1,3,2,7,1" },
    { key: "k", label: "k", type: "number", defaultValue: "3" },
  ],
  generate: ({ nums, k }) => {
    const a = clampLen(parseNums(nums), 16), K = parseNum(k, 3);
    if (K < 1 || K > a.length) throw new Error(`k must be between 1 and ${a.length}.`);
    const f: Frame[] = [];
    let sum = 0, best = -Infinity, bl = 0;
    for (let r = 0; r < a.length; r++) {
      sum += a[r];
      const l = Math.max(0, r - K + 1);
      f.push({ message: `Add a[${r}]=${a[r]} → window sum = ${sum}`, line: 2,
        arrays: [{ values: a, tones: rangeTones(l, r, "window", { [r]: "active" }), pointers: { l, r } }], vars: { sum, best: best === -Infinity ? "-∞" : best } });
      if (r >= K - 1) {
        if (sum > best) { best = sum; bl = l; }
        f.push({ message: `Window [${l}..${r}] has size k. best = ${best}`, line: 4,
          arrays: [{ values: a, tones: rangeTones(bl, bl + K - 1, "found", rangeTones(l, r, "window")), pointers: { l, r } }], vars: { sum, best } });
        sum -= a[l];
        f.push({ message: `Remove a[${l}]=${a[l]} as it leaves the window → sum = ${sum}`, line: 5,
          arrays: [{ values: a, tones: rangeTones(l + 1, r, "window", { [l]: "muted" }), pointers: { l: l + 1, r } }], vars: { sum, best } });
      }
    }
    f.push({ message: `Best window sum = ${best}`, arrays: [{ values: a, tones: rangeTones(bl, bl + K - 1, "found") }], result: `${best} at [${bl}..${bl + K - 1}]` });
    return f;
  },
};

/* ---------------- Variable window: longest substring w/o repeat ---------------- */
export const longestSubstringNoRepeat: Visualizer = {
  slug: "longest-substring-no-repeat",
  title: "Longest Substring Without Repeating Characters",
  category: "Sliding Window",
  description: "Grow the window on the right; when a duplicate enters, shrink from the left until it's unique again.",
  code: [
    "unordered_set<char> win; int l = 0, best = 0;",
    "for (int r = 0; r < n; r++) {",
    "  while (win.count(s[r])) {",
    "    win.erase(s[l]); l++;      // shrink",
    "  }",
    "  win.insert(s[r]);            // grow",
    "  best = max(best, r - l + 1);",
    "}",
  ],
  inputs: [{ key: "s", label: "s", type: "text", defaultValue: "abcabcbb" }],
  generate: ({ s }) => {
    const c = [...s.slice(0, 20)];
    const f: Frame[] = [];
    const win = new Set<string>();
    let l = 0, best = 0, bl = 0;
    for (let r = 0; r < c.length; r++) {
      f.push({ message: `Look at s[${r}]='${c[r]}'`, line: 1, arrays: [{ values: c, tones: rangeTones(l, r - 1, "window", { [r]: "active" }), pointers: { l, r } }],
        stacks: [{ label: "window set", items: [...win], kind: "queue" }], vars: { l, r, best } });
      while (win.has(c[r])) {
        win.delete(c[l]);
        f.push({ message: `'${c[r]}' already in window → remove s[${l}]='${c[l]}', l++`, line: 3,
          arrays: [{ values: c, tones: rangeTones(l + 1, r - 1, "window", { [l]: "warn", [r]: "active" }), pointers: { l: l + 1, r } }],
          stacks: [{ label: "window set", items: [...win], kind: "queue" }], vars: { l: l + 1, r, best } });
        l++;
      }
      win.add(c[r]);
      if (r - l + 1 > best) { best = r - l + 1; bl = l; }
      f.push({ message: `Add '${c[r]}'. Window "${c.slice(l, r + 1).join("")}" length ${r - l + 1}; best = ${best}`, line: 6,
        arrays: [{ values: c, tones: rangeTones(l, r, "window"), pointers: { l, r } }], stacks: [{ label: "window set", items: [...win], kind: "queue" }], vars: { l, r, best } });
    }
    f.push({ message: `Longest = "${c.slice(bl, bl + best).join("")}"`, arrays: [{ values: c, tones: rangeTones(bl, bl + best - 1, "found") }], result: String(best) });
    return f;
  },
};

/* ---------------------------- Binary search ---------------------------- */
export const binarySearch: Visualizer = {
  slug: "binary-search",
  title: "Binary Search",
  category: "Binary Search",
  description: "Halve the search space every step by comparing with the middle element.",
  code: [
    "int lo = 0, hi = n - 1;",
    "while (lo <= hi) {",
    "  int mid = lo + (hi - lo) / 2;",
    "  if (a[mid] == target) return mid;",
    "  if (a[mid] < target) lo = mid + 1;",
    "  else hi = mid - 1;",
    "}",
    "return -1;",
  ],
  inputs: [
    { key: "nums", label: "sorted nums", type: "numbers", defaultValue: "2,5,8,12,16,23,38,56,72,91" },
    { key: "target", label: "target", type: "number", defaultValue: "23" },
  ],
  generate: ({ nums, target }) => {
    const a = clampLen(parseNums(nums), 20).sort((x, y) => x - y), t = parseNum(target);
    const f: Frame[] = [];
    let lo = 0, hi = a.length - 1;
    const dead = (lo: number, hi: number) => {
      const tn: Record<number, Tone> = {};
      a.forEach((_, k) => { if (k < lo || k > hi) tn[k] = "muted"; });
      return tn;
    };
    f.push({ message: `Search for ${t}. Whole array is the search space.`, line: 0, arrays: [{ values: a, tones: dead(lo, hi), pointers: { lo, hi } }], vars: { lo, hi } });
    while (lo <= hi) {
      const mid = lo + Math.floor((hi - lo) / 2);
      f.push({ message: `mid = ${lo} + (${hi} − ${lo}) / 2 = ${mid}; a[mid] = ${a[mid]}`, line: 2,
        arrays: [{ values: a, tones: { ...dead(lo, hi), [mid]: "compare" }, pointers: { lo, mid, hi } }], vars: { lo, mid, hi } });
      if (a[mid] === t) {
        f.push({ message: `a[${mid}] == ${t} → found!`, line: 3, arrays: [{ values: a, tones: { ...dead(lo, hi), [mid]: "found" }, pointers: { mid } }], result: `index ${mid}` });
        return f;
      }
      if (a[mid] < t) { lo = mid + 1; f.push({ message: `${a[mid]} < ${t} → discard left half, lo = ${lo}`, line: 4, arrays: [{ values: a, tones: dead(lo, hi), pointers: { lo, hi } }], vars: { lo, hi } }); }
      else { hi = mid - 1; f.push({ message: `${a[mid]} > ${t} → discard right half, hi = ${hi}`, line: 5, arrays: [{ values: a, tones: dead(lo, hi), pointers: { lo, hi } }], vars: { lo, hi } }); }
    }
    f.push({ message: `lo > hi — ${t} is not present.`, line: 7, arrays: [{ values: a, tones: dead(1, 0) }], result: "-1" });
    return f;
  },
};
