import { type Frame, type Tone, type Visualizer, parseNums, clampLen } from "../types";

type Item = { v: number; id: number };
const parse = (nums: string) => {
  const a = clampLen(parseNums(nums), 14);
  if (a.length < 2) throw new Error("Enter at least two numbers.");
  return a.map((v, id) => ({ v, id }));
};
const view = (a: Item[], tones: Record<number, Tone> = {}, pointers: Record<string, number> = {}, label?: string) => ({
  label, values: a.map((x) => x.v), ids: a.map((x) => x.id), tones, pointers, bars: true,
});
const sortedTones = (from: number, to: number) => {
  const t: Record<number, Tone> = {};
  for (let k = from; k <= to; k++) t[k] = "done";
  return t;
};

export const bubbleSort: Visualizer = {
  slug: "bubble-sort",
  title: "Bubble Sort",
  category: "Sorting",
  description: "Repeatedly swap adjacent out-of-order pairs; the largest value bubbles to the end each pass.",
  code: [
    "for (int i = 0; i < n - 1; i++) {",
    "  bool swapped = false;",
    "  for (int j = 0; j < n - 1 - i; j++)",
    "    if (a[j] > a[j + 1]) {",
    "      swap(a[j], a[j + 1]); swapped = true;",
    "    }",
    "  if (!swapped) break;   // already sorted",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "5,1,4,2,8,3,7" }],
  generate: ({ nums }) => {
    const a = parse(nums), n = a.length, f: Frame[] = [];
    for (let i = 0; i < n - 1; i++) {
      let swapped = false;
      for (let j = 0; j < n - 1 - i; j++) {
        f.push({ message: `Pass ${i + 1}: compare a[${j}]=${a[j].v} and a[${j + 1}]=${a[j + 1].v}`, line: 3,
          arrays: [view(a, { ...sortedTones(n - i, n - 1), [j]: "compare", [j + 1]: "compare" }, { j })], vars: { i, j, swapped } });
        if (a[j].v > a[j + 1].v) {
          [a[j], a[j + 1]] = [a[j + 1], a[j]]; swapped = true;
          f.push({ message: `${a[j + 1].v} > ${a[j].v} → swap`, line: 4, arrays: [view(a, { ...sortedTones(n - i, n - 1), [j]: "active", [j + 1]: "active" }, { j })], vars: { i, j, swapped } });
        }
      }
      f.push({ message: `End of pass ${i + 1}: ${a[n - 1 - i].v} is in its final place.`, line: 6, arrays: [view(a, sortedTones(n - 1 - i, n - 1))], vars: { i, swapped } });
      if (!swapped) { f.push({ message: "No swaps this pass → array is sorted. Early exit!", line: 6, arrays: [view(a, sortedTones(0, n - 1))] }); break; }
    }
    f.push({ message: "Sorted.", arrays: [view(a, sortedTones(0, n - 1))], result: a.map((x) => x.v).join(", ") });
    return f;
  },
};

export const insertionSort: Visualizer = {
  slug: "insertion-sort",
  title: "Insertion Sort",
  category: "Sorting",
  description: "Grow a sorted prefix: take the next card and slide it left into its correct spot.",
  code: [
    "for (int i = 1; i < n; i++) {",
    "  int key = a[i], j = i - 1;",
    "  while (j >= 0 && a[j] > key) {",
    "    a[j + 1] = a[j]; j--;     // shift right",
    "  }",
    "  a[j + 1] = key;",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "12,11,13,5,6,2" }],
  generate: ({ nums }) => {
    const a = parse(nums), n = a.length, f: Frame[] = [];
    const prefix = (k: number) => { const t: Record<number, Tone> = {}; for (let x = 0; x <= k; x++) t[x] = "window"; return t; };
    f.push({ message: "a[0] alone is a sorted prefix.", line: 0, arrays: [view(a, prefix(0))] });
    for (let i = 1; i < n; i++) {
      const key = a[i].v; let j = i - 1;
      f.push({ message: `Pick key = a[${i}] = ${key}`, line: 1, arrays: [view(a, { ...prefix(i - 1), [i]: "active" }, { i, j })], vars: { i, j, key } });
      while (j >= 0 && a[j].v > key) {
        [a[j], a[j + 1]] = [a[j + 1], a[j]];
        f.push({ message: `${a[j + 1].v} > ${key} → shift ${a[j + 1].v} right`, line: 3, arrays: [view(a, { ...prefix(i), [j]: "active", [j + 1]: "compare" }, { j })], vars: { i, j, key } });
        j--;
      }
      f.push({ message: `Insert ${key} at index ${j + 1}. Prefix [0..${i}] sorted.`, line: 5, arrays: [view(a, { ...prefix(i), [j + 1]: "found" })], vars: { i, j, key } });
    }
    f.push({ message: "Sorted.", arrays: [view(a, sortedTones(0, n - 1))], result: a.map((x) => x.v).join(", ") });
    return f;
  },
};

export const mergeSort: Visualizer = {
  slug: "merge-sort",
  title: "Merge Sort",
  category: "Sorting",
  description: "Divide in halves until single elements, then merge sorted halves back together.",
  code: [
    "void mergeSort(a, l, r) {",
    "  if (l >= r) return;",
    "  int m = (l + r) / 2;",
    "  mergeSort(a, l, m);",
    "  mergeSort(a, m + 1, r);",
    "  merge(a, l, m, r);   // two-pointer merge",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "38,27,43,3,9,82,10" }],
  generate: ({ nums }) => {
    const a = parse(nums), f: Frame[] = [];
    const rng = (l: number, r: number, tone: Tone) => { const t: Record<number, Tone> = {}; for (let k = l; k <= r; k++) t[k] = tone; return t; };
    const rec = (l: number, r: number, depth: number) => {
      if (l >= r) { f.push({ message: `[${l}] is a single element — already sorted.`, line: 1, arrays: [view(a, rng(l, r, "done"), { l, r })], vars: { l, r, depth } }); return; }
      const m = Math.floor((l + r) / 2);
      f.push({ message: `Split [${l}..${r}] into [${l}..${m}] and [${m + 1}..${r}]`, line: 2, arrays: [view(a, { ...rng(l, m, "window"), ...rng(m + 1, r, "compare") }, { l, m, r })], vars: { l, m, r, depth } });
      rec(l, m, depth + 1);
      rec(m + 1, r, depth + 1);
      const left = a.slice(l, m + 1), right = a.slice(m + 1, r + 1);
      let i = 0, j = 0, k = l;
      const merged: Item[] = [];
      while (i < left.length || j < right.length) {
        const takeLeft = j >= right.length || (i < left.length && left[i].v <= right[j].v);
        merged.push(takeLeft ? left[i++] : right[j++]);
        k++;
      }
      merged.forEach((x, idx) => (a[l + idx] = x));
      f.push({ message: `Merge → [${l}..${r}] = ${merged.map((x) => x.v).join(", ")}`, line: 5, arrays: [view(a, rng(l, r, "found"), { l, r })], vars: { l, m, r, depth, k } });
    };
    rec(0, a.length - 1, 0);
    f.push({ message: "Sorted.", arrays: [view(a, sortedTones(0, a.length - 1))], result: a.map((x) => x.v).join(", ") });
    return f;
  },
};

export const quickSort: Visualizer = {
  slug: "quick-sort",
  title: "Quick Sort (Lomuto partition)",
  category: "Sorting",
  description: "Pick a pivot, move smaller items to its left, then recurse on both sides.",
  code: [
    "int partition(a, lo, hi) {",
    "  int pivot = a[hi], i = lo;",
    "  for (int j = lo; j < hi; j++)",
    "    if (a[j] < pivot) swap(a[i++], a[j]);",
    "  swap(a[i], a[hi]);     // pivot to final spot",
    "  return i;",
    "}",
    "quickSort(lo, p - 1); quickSort(p + 1, hi);",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "10,80,30,90,40,50,70" }],
  generate: ({ nums }) => {
    const a = parse(nums), f: Frame[] = [];
    const final: Record<number, Tone> = {};
    const qs = (lo: number, hi: number) => {
      if (lo > hi) return;
      if (lo === hi) { final[lo] = "done"; f.push({ message: `[${lo}] single element is in place.`, line: 7, arrays: [view(a, { ...final })] }); return; }
      const pivot = a[hi].v; let i = lo;
      f.push({ message: `Partition [${lo}..${hi}] with pivot = ${pivot}`, line: 1, arrays: [view(a, { ...final, [hi]: "warn" }, { lo, hi })], vars: { lo, hi, pivot, i } });
      for (let j = lo; j < hi; j++) {
        f.push({ message: `Is a[${j}]=${a[j].v} < ${pivot}?`, line: 3, arrays: [view(a, { ...final, [hi]: "warn", [j]: "compare" }, { i, j })], vars: { pivot, i, j } });
        if (a[j].v < pivot) {
          [a[i], a[j]] = [a[j], a[i]];
          f.push({ message: `Yes → swap into the "smaller" zone at i=${i}`, line: 3, arrays: [view(a, { ...final, [hi]: "warn", [i]: "active" }, { i, j })], vars: { pivot, i: i + 1, j } });
          i++;
        }
      }
      [a[i], a[hi]] = [a[hi], a[i]];
      final[i] = "done";
      f.push({ message: `Place pivot ${pivot} at index ${i} — its final position.`, line: 4, arrays: [view(a, { ...final, [i]: "found" }, { p: i })], vars: { p: i } });
      qs(lo, i - 1); qs(i + 1, hi);
    };
    qs(0, a.length - 1);
    f.push({ message: "Sorted.", arrays: [view(a, sortedTones(0, a.length - 1))], result: a.map((x) => x.v).join(", ") });
    return f;
  },
};
