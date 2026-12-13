import { type Frame, type GraphState, type Tone, type TreeNode, type TreeState, type Visualizer, parseNums, parseNum, clampLen } from "../types";

/** Build a tree from LeetCode-style level order: "1,2,3,null,4" */
export function buildTree(s: string): TreeState {
  const vals = s.split(/[\s,]+/).filter(Boolean).slice(0, 15).map((x) => (/^null$/i.test(x) ? null : Number(x)));
  const nodes: Record<string, TreeNode> = {};
  if (!vals.length || vals[0] === null || Number.isNaN(vals[0])) return { root: null, nodes };
  let id = 0;
  const mk = (v: number) => { const n = { id: `t${id++}`, value: v, left: null, right: null }; nodes[n.id] = n; return n; };
  const root = mk(vals[0] as number);
  const q: TreeNode[] = [root];
  let i = 1;
  while (q.length && i < vals.length) {
    const cur = q.shift()!;
    const l = vals[i++];
    if (l !== null && l !== undefined && !Number.isNaN(l)) { const n = mk(l); cur.left = n.id; q.push(n); }
    if (i >= vals.length) break;
    const r = vals[i++];
    if (r !== null && r !== undefined && !Number.isNaN(r)) { const n = mk(r); cur.right = n.id; q.push(n); }
  }
  return { root: root.id, nodes };
}

export const treeTraversal: Visualizer = {
  slug: "tree-traversal",
  title: "Binary Tree Traversals (DFS)",
  category: "Trees",
  description: "Preorder = Node-Left-Right, Inorder = Left-Node-Right, Postorder = Left-Right-Node.",
  code: [
    "void dfs(TreeNode* node) {",
    "  if (!node) return;",
    "  /* pre  */ visit(node);",
    "  dfs(node->left);",
    "  /* in   */ visit(node);",
    "  dfs(node->right);",
    "  /* post */ visit(node);",
    "}",
  ],
  inputs: [
    { key: "tree", label: "tree (level order)", type: "text", defaultValue: "1,2,3,4,5,null,6" },
    { key: "order", label: "pre | in | post", type: "text", defaultValue: "in" },
  ],
  generate: ({ tree, order }) => {
    const t = buildTree(tree);
    if (!t.root) throw new Error("Tree is empty.");
    const mode = (["pre", "in", "post"].includes(order.trim()) ? order.trim() : "in") as "pre" | "in" | "post";
    const visitLine = { pre: 2, in: 4, post: 6 }[mode];
    const out: (number | string)[] = [], tones: Record<string, Tone> = {}, stack: string[] = [], f: Frame[] = [];
    const snap = (msg: string, line: number, cur?: string) =>
      f.push({ message: msg, line, tree: { ...t, tones: { ...tones, ...(cur ? { [cur]: "active" } : {}) } },
        arrays: [{ label: `${mode}order output`, values: [...out] }], stacks: [{ label: "call stack", items: [...stack] }] });
    const dfs = (id: string | null | undefined) => {
      if (!id) return;
      const n = t.nodes[id];
      stack.push(`dfs(${n.value})`); tones[id] = "window";
      snap(`Enter node ${n.value}`, 0, id);
      if (mode === "pre") { out.push(n.value); tones[id] = "found"; snap(`Visit ${n.value} (before children)`, visitLine, id); }
      dfs(n.left);
      if (mode === "in") { out.push(n.value); tones[id] = "found"; snap(`Visit ${n.value} (after left subtree)`, visitLine, id); }
      dfs(n.right);
      if (mode === "post") { out.push(n.value); tones[id] = "found"; snap(`Visit ${n.value} (after both children)`, visitLine, id); }
      stack.pop();
      snap(`Return from ${n.value}`, 7);
    };
    dfs(t.root);
    f.push({ message: `${mode}order complete`, tree: { ...t, tones }, arrays: [{ label: `${mode}order output`, values: out }], result: out.join(", ") });
    return f;
  },
};

export const treeLevelOrder: Visualizer = {
  slug: "tree-level-order",
  title: "Level Order Traversal (BFS)",
  category: "Trees",
  description: "Process the tree level by level using a queue; the queue size at the start of a level = nodes in it.",
  code: [
    "queue<TreeNode*> q; q.push(root);",
    "while (!q.empty()) {",
    "  int sz = q.size(); vector<int> level;",
    "  for (int i = 0; i < sz; i++) {",
    "    auto n = q.front(); q.pop(); level.push_back(n->val);",
    "    if (n->left) q.push(n->left);",
    "    if (n->right) q.push(n->right);",
    "  }",
    "  ans.push_back(level);",
    "}",
  ],
  inputs: [{ key: "tree", label: "tree (level order)", type: "text", defaultValue: "3,9,20,null,null,15,7" }],
  generate: ({ tree }) => {
    const t = buildTree(tree);
    if (!t.root) throw new Error("Tree is empty.");
    const f: Frame[] = [], tones: Record<string, Tone> = {}, levels: string[] = [];
    const q: string[] = [t.root];
    const qv = () => q.map((id) => t.nodes[id].value);
    tones[t.root] = "window";
    f.push({ message: "Push the root into the queue.", line: 0, tree: { ...t, tones: { ...tones } }, stacks: [{ label: "queue", items: qv(), kind: "queue" }] });
    let depth = 0;
    while (q.length) {
      const sz = q.length; const level: (number | string)[] = [];
      f.push({ message: `Level ${depth}: queue has ${sz} node(s) → process exactly ${sz}`, line: 2, tree: { ...t, tones: { ...tones } }, stacks: [{ label: "queue", items: qv(), kind: "queue" }, { label: "levels", items: [...levels], kind: "queue" }], vars: { sz, depth } });
      for (let i = 0; i < sz; i++) {
        const id = q.shift()!; const n = t.nodes[id]; level.push(n.value); tones[id] = "found";
        if (n.left) { q.push(n.left); tones[n.left] = "window"; }
        if (n.right) { q.push(n.right); tones[n.right] = "window"; }
        f.push({ message: `Pop ${n.value}, add to level; enqueue its children`, line: 4, tree: { ...t, tones: { ...tones, [id]: "active" } }, stacks: [{ label: "queue", items: qv(), kind: "queue" }, { label: "levels", items: [...levels, `[${level.join(",")}]`], kind: "queue" }], vars: { sz, i, depth } });
      }
      levels.push(`[${level.join(",")}]`); depth++;
    }
    f.push({ message: "Queue empty — done.", tree: { ...t, tones }, stacks: [{ label: "levels", items: levels, kind: "queue" }], result: `[${levels.join(", ")}]` });
    return f;
  },
};

export const bstInsert: Visualizer = {
  slug: "bst-insert",
  title: "Binary Search Tree — Insert & Search",
  category: "Binary Search Tree",
  description: "Smaller goes left, larger goes right. Each insert walks one root-to-leaf path: O(h).",
  code: [
    "TreeNode* insert(TreeNode* root, int x) {",
    "  if (!root) return new TreeNode(x);",
    "  if (x < root->val) root->left = insert(root->left, x);",
    "  else root->right = insert(root->right, x);",
    "  return root;",
    "}",
  ],
  inputs: [{ key: "nums", label: "insert in order", type: "numbers", defaultValue: "50,30,70,20,40,60,80,35" }],
  generate: ({ nums }) => {
    const vals = clampLen(parseNums(nums), 14);
    const t: TreeState = { root: null, nodes: {} };
    const f: Frame[] = [];
    vals.forEach((x, k) => {
      const id = `b${k}`;
      if (!t.root) { t.nodes[id] = { id, value: x, left: null, right: null }; t.root = id; f.push({ message: `Tree empty → ${x} becomes the root`, line: 1, tree: { ...t, nodes: { ...t.nodes }, tones: { [id]: "found" } }, vars: { insert: x } }); return; }
      let cur = t.root; const path: Record<string, Tone> = {};
      for (;;) {
        const n = t.nodes[cur]; path[cur] = "compare";
        const goLeft = x < (n.value as number);
        f.push({ message: `${x} ${goLeft ? "<" : "≥"} ${n.value} → go ${goLeft ? "left" : "right"}`, line: goLeft ? 2 : 3, tree: { ...t, nodes: { ...t.nodes }, tones: { ...path, [cur]: "active" } }, vars: { insert: x, at: n.value } });
        const nxt = goLeft ? n.left : n.right;
        if (!nxt) {
          t.nodes[id] = { id, value: x, left: null, right: null };
          t.nodes[cur] = { ...n, [goLeft ? "left" : "right"]: id };
          f.push({ message: `Empty spot → attach ${x} as ${goLeft ? "left" : "right"} child of ${n.value}`, line: 1, tree: { ...t, nodes: { ...t.nodes }, tones: { ...path, [id]: "found" } }, vars: { insert: x } });
          break;
        }
        cur = nxt;
      }
    });
    const ino: (number | string)[] = [];
    const walk = (id?: string | null) => { if (!id) return; walk(t.nodes[id].left); ino.push(t.nodes[id].value); walk(t.nodes[id].right); };
    walk(t.root);
    f.push({ message: "Inorder traversal of a BST is sorted ✓", tree: t, arrays: [{ label: "inorder", values: ino }], result: ino.join(", ") });
    return f;
  },
};

/* ---------------------- Min-heap: k-th largest ---------------------- */
const heapTree = (h: number[], tones: Record<number, Tone> = {}): TreeState => {
  const nodes: Record<string, TreeNode> = {};
  h.forEach((v, i) => (nodes[`h${i}`] = { id: `h${i}`, value: v, left: 2 * i + 1 < h.length ? `h${2 * i + 1}` : null, right: 2 * i + 2 < h.length ? `h${2 * i + 2}` : null }));
  const tt: Record<string, Tone> = {};
  Object.entries(tones).forEach(([k, v]) => (tt[`h${k}`] = v));
  return { root: h.length ? "h0" : null, nodes, tones: tt };
};

export const heapPushPop: Visualizer = {
  slug: "heap-push-pop",
  title: "K-th Largest — Min-Heap of size k",
  category: "Heaps",
  description: "Keep the k largest seen so far in a min-heap; its top is the k-th largest. Watch sift-up and sift-down.",
  code: [
    "priority_queue<int, vector<int>, greater<int>> pq;",
    "for (int x : nums) {",
    "  pq.push(x);            // sift up",
    "  if (pq.size() > k)",
    "    pq.pop();            // remove smallest, sift down",
    "}",
    "return pq.top();",
  ],
  inputs: [
    { key: "nums", label: "nums", type: "numbers", defaultValue: "3,2,1,5,6,4,8,7" },
    { key: "k", label: "k", type: "number", defaultValue: "3" },
  ],
  generate: ({ nums, k }) => {
    const a = clampLen(parseNums(nums), 12), K = Math.max(1, parseNum(k, 3));
    if (K > a.length) throw new Error("k must be ≤ number of elements.");
    const h: number[] = [], f: Frame[] = [];
    const snap = (msg: string, line: number, tones: Record<number, Tone> = {}, x?: number) =>
      f.push({ message: msg, line, tree: heapTree(h, tones), arrays: [{ label: "heap array", values: [...h], tones }, ...(x !== undefined ? [{ label: "nums", values: a, tones: { [x]: "active" as Tone } }] : [])], vars: { size: h.length, k: K } });
    a.forEach((x, idx) => {
      h.push(x); let i = h.length - 1;
      snap(`Push ${x} at the bottom (index ${i})`, 2, { [i]: "active" }, idx);
      while (i > 0) {
        const p = (i - 1) >> 1;
        if (h[p] <= h[i]) break;
        [h[p], h[i]] = [h[i], h[p]];
        snap(`Sift up: ${h[i]} > ${h[p]} → swap with parent`, 2, { [p]: "active", [i]: "compare" }, idx);
        i = p;
      }
      if (h.length > K) {
        const top = h[0];
        h[0] = h[h.length - 1]; h.pop();
        snap(`Size > k → pop min ${top}; move last to root`, 4, { 0: "warn" }, idx);
        let j = 0;
        for (;;) {
          const l = 2 * j + 1, r = 2 * j + 2; let s = j;
          if (l < h.length && h[l] < h[s]) s = l;
          if (r < h.length && h[r] < h[s]) s = r;
          if (s === j) break;
          [h[s], h[j]] = [h[j], h[s]];
          snap(`Sift down: swap with smaller child ${h[j]}`, 4, { [s]: "active", [j]: "compare" }, idx);
          j = s;
        }
      }
    });
    snap(`Heap holds the ${K} largest. Top = ${h[0]} is the ${K}-th largest.`, 6, { 0: "found" });
    f[f.length - 1].result = String(h[0]);
    return f;
  },
};

/* ------------------------------- Trie ------------------------------- */
export const trieInsert: Visualizer = {
  slug: "trie-insert",
  title: "Trie — Insert & Search Words",
  category: "Tries",
  description: "Each edge is a character; shared prefixes share a path. ★ marks end-of-word.",
  code: [
    "void insert(string w) {",
    "  Node* cur = root;",
    "  for (char c : w) {",
    "    if (!cur->child[c]) cur->child[c] = new Node();",
    "    cur = cur->child[c];",
    "  }",
    "  cur->isEnd = true;",
    "}",
  ],
  inputs: [
    { key: "words", label: "words", type: "text", defaultValue: "car,cat,cart,dog,do" },
    { key: "query", label: "search", type: "text", defaultValue: "cart" },
  ],
  generate: ({ words, query }) => {
    const ws = words.split(/[\s,]+/).filter(Boolean).slice(0, 7).map((w) => w.toLowerCase().slice(0, 8));
    type N = { id: string; ch: string; kids: Record<string, string>; end: boolean; parent?: string };
    const T: Record<string, N> = { root: { id: "root", ch: "•", kids: {}, end: false } };
    let cnt = 0;
    const f: Frame[] = [];
    const layout = (tones: Record<string, Tone>): GraphState => {
      const depth: Record<string, number> = {}, x: Record<string, number> = {};
      let leaf = 0, maxD = 0;
      const walk = (id: string, d: number) => {
        depth[id] = d; maxD = Math.max(maxD, d);
        const kids = Object.keys(T[id].kids).sort().map((c) => T[id].kids[c]);
        if (!kids.length) { x[id] = leaf++; return; }
        kids.forEach((k) => walk(k, d + 1));
        x[id] = (x[kids[0]] + x[kids[kids.length - 1]]) / 2;
      };
      walk("root", 0);
      const W = Math.max(1, leaf - 1), D = Math.max(1, maxD);
      return {
        nodes: Object.values(T).map((n) => ({ id: n.id, label: n.ch, x: leaf === 1 ? 50 : (x[n.id] / W) * 100, y: (depth[n.id] / D) * 100 })),
        edges: Object.values(T).flatMap((n) => Object.values(n.kids).map((k) => ({ from: n.id, to: k }))),
        directed: true,
        nodeTones: { ...Object.fromEntries(Object.values(T).filter((n) => n.end).map((n) => [n.id, "done" as Tone])), ...tones },
        badges: Object.fromEntries(Object.values(T).filter((n) => n.end).map((n) => [n.id, "★"])),
      };
    };
    for (const w of ws) {
      let cur = "root";
      f.push({ message: `Insert "${w}" — start at root`, line: 1, graph: layout({ root: "active" }), vars: { word: w } });
      for (let i = 0; i < w.length; i++) {
        const c = w[i];
        if (!T[cur].kids[c]) {
          const id = `n${cnt++}`; T[id] = { id, ch: c, kids: {}, end: false, parent: cur }; T[cur].kids[c] = id;
          cur = id;
          f.push({ message: `'${c}' missing → create node`, line: 3, graph: layout({ [cur]: "found" }), vars: { word: w, char: c } });
        } else {
          cur = T[cur].kids[c];
          f.push({ message: `'${c}' exists → reuse shared prefix`, line: 4, graph: layout({ [cur]: "compare" }), vars: { word: w, char: c } });
        }
      }
      T[cur].end = true;
      f.push({ message: `Mark end of "${w}" ★`, line: 6, graph: layout({ [cur]: "found" }), vars: { word: w } });
    }
    const q = query.trim().toLowerCase();
    if (q) {
      let cur = "root"; const path: Record<string, Tone> = { root: "compare" };
      for (const c of q) {
        const nx = T[cur].kids[c];
        if (!nx) { f.push({ message: `Search "${q}": '${c}' not found → false`, graph: layout(path), result: "false" }); return f; }
        cur = nx; path[cur] = "compare";
        f.push({ message: `Search "${q}": follow '${c}'`, graph: layout({ ...path, [cur]: "active" }) });
      }
      const ok = T[cur].end;
      f.push({ message: ok ? `Reached end-marked node → "${q}" is a word` : `Path exists but no ★ → "${q}" is only a prefix`, graph: layout({ ...path, [cur]: ok ? "found" : "warn" }), result: String(ok) });
    }
    return f;
  },
};
