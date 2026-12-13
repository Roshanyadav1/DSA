/** A visual "tone" used to colour an element in a frame. */
export type Tone = "active" | "compare" | "found" | "done" | "muted" | "warn" | "window";

export interface ArrayState {
  label?: string;
  values: (number | string)[];
  tones?: Record<number, Tone>;
  /** pointer name -> index (rendered as arrows under the cell) */
  pointers?: Record<string, number | undefined>;
  /** draw as bar chart instead of boxes */
  bars?: boolean;
  /** stable identities for animated swaps (defaults to index) */
  ids?: (string | number)[];
}

export interface TableState {
  label?: string;
  rows: (number | string | null)[][];
  rowLabels?: string[];
  colLabels?: string[];
  tones?: Record<string, Tone>; // key "r,c"
}

export interface ListNode {
  id: string;
  value: number | string;
}
export interface ListState {
  nodes: ListNode[]; // in memory order (layout order)
  next: Record<string, string | null>;
  pointers?: Record<string, string | null>;
  tones?: Record<string, Tone>;
}

export interface TreeNode {
  id: string;
  value: number | string;
  left?: string | null;
  right?: string | null;
}
export interface TreeState {
  root: string | null;
  nodes: Record<string, TreeNode>;
  tones?: Record<string, Tone>;
  /** small labels shown next to nodes */
  badges?: Record<string, string>;
}

export interface GraphState {
  nodes: { id: string; label?: string; x: number; y: number }[]; // x,y in 0..100
  edges: { from: string; to: string; weight?: number }[];
  directed?: boolean;
  nodeTones?: Record<string, Tone>;
  edgeTones?: Record<string, Tone>; // key "from-to"
  badges?: Record<string, string>;
}

export interface StackState {
  label: string;
  items: (number | string)[];
  kind?: "stack" | "queue";
  tones?: Record<number, Tone>;
}

export interface MapState {
  label: string;
  entries: [string, string | number][];
  highlight?: string;
}

export interface Frame {
  message: string;
  /** 0-based index into the visualizer's `code` lines */
  line?: number;
  arrays?: ArrayState[];
  table?: TableState;
  list?: ListState;
  tree?: TreeState;
  graph?: GraphState;
  stacks?: StackState[];
  maps?: MapState[];
  vars?: Record<string, string | number | boolean | null>;
  result?: string;
}

export interface VisualizerInputField {
  key: string;
  label: string;
  type: "numbers" | "number" | "text" | "grid";
  defaultValue: string;
  help?: string;
}

export interface Visualizer {
  slug: string;
  title: string;
  category: string;
  description: string;
  /** pseudo-code / C++-ish lines; frames point at a line to highlight */
  code: string[];
  inputs: VisualizerInputField[];
  generate: (input: Record<string, string>) => Frame[];
}

/* ---------- helpers used by algorithms ---------- */
export const parseNums = (s: string): number[] =>
  s
    .split(/[\s,]+/)
    .map((x) => x.trim())
    .filter(Boolean)
    .map(Number)
    .filter((n) => Number.isFinite(n));

export const parseNum = (s: string, fallback = 0) => {
  const n = Number(s);
  return Number.isFinite(n) ? n : fallback;
};

export const clampLen = <T,>(arr: T[], max: number) => arr.slice(0, max);
