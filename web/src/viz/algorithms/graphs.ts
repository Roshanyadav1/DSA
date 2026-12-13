import { type Frame, type GraphState, type Tone, type Visualizer } from "../types";

type Edge = { from: string; to: string; weight?: number };
function parseGraph(s: string) {
  const edges: Edge[] = [];
  const ids = new Set<string>();
  s.split(/[\s,]+/).filter(Boolean).slice(0, 24).forEach((tok) => {
    const m = tok.match(/^([A-Za-z0-9]+)-([A-Za-z0-9]+)(?::(-?\d+))?$/);
    if (!m) throw new Error(`Bad edge "${tok}". Use A-B or A-B:4`);
    edges.push({ from: m[1], to: m[2], weight: m[3] !== undefined ? Number(m[3]) : undefined });
    ids.add(m[1]); ids.add(m[2]);
  });
  const list = [...ids].sort();
  if (list.length > 12) throw new Error("Use at most 12 nodes.");
  const nodes = list.map((id, i) => {
    const ang = (2 * Math.PI * i) / list.length - Math.PI / 2;
    return { id, x: 50 + 46 * Math.cos(ang), y: 50 + 46 * Math.sin(ang) };
  });
  const adj: Record<string, { to: string; w: number }[]> = {};
  list.forEach((id) => (adj[id] = []));
  edges.forEach((e) => { adj[e.from].push({ to: e.to, w: e.weight ?? 1 }); adj[e.to].push({ to: e.from, w: e.weight ?? 1 }); });
  Object.values(adj).forEach((a) => a.sort((x, y) => x.to.localeCompare(y.to)));
  return { nodes, edges, adj };
}

const G = (base: ReturnType<typeof parseGraph>, nodeTones: Record<string, Tone>, edgeTones: Record<string, Tone> = {}, badges?: Record<string, string>): GraphState =>
  ({ nodes: base.nodes, edges: base.edges, nodeTones: { ...nodeTones }, edgeTones: { ...edgeTones }, badges });

const DEFAULT_EDGES = "A-B,A-C,B-D,C-D,C-E,D-F,E-F,F-G";

export const bfsGraph: Visualizer = {
  slug: "bfs-graph",
  title: "Breadth-First Search",
  category: "Graphs",
  description: "Explore in rings: all neighbours at distance 1, then distance 2, ... using a FIFO queue.",
  code: [
    "queue<int> q; q.push(src); visited[src] = true;",
    "while (!q.empty()) {",
    "  int u = q.front(); q.pop();",
    "  for (int v : adj[u])",
    "    if (!visited[v]) {",
    "      visited[v] = true; dist[v] = dist[u] + 1;",
    "      q.push(v);",
    "    }",
    "}",
  ],
  inputs: [
    { key: "edges", label: "edges", type: "text", defaultValue: DEFAULT_EDGES, help: "A-B,B-C,..." },
    { key: "start", label: "start", type: "text", defaultValue: "A" },
  ],
  generate: ({ edges, start }) => {
    const g = parseGraph(edges); const s = start.trim();
    if (!g.adj[s]) throw new Error(`Start node ${s} not in graph.`);
    const f: Frame[] = [], tones: Record<string, Tone> = {}, et: Record<string, Tone> = {}, dist: Record<string, string> = {};
    const q = [s]; tones[s] = "window"; dist[s] = "0";
    const order: string[] = [];
    f.push({ message: `Enqueue ${s}, mark visited`, line: 0, graph: G(g, tones, et, dist), stacks: [{ label: "queue", items: [...q], kind: "queue" }] });
    while (q.length) {
      const u = q.shift()!; order.push(u); tones[u] = "found";
      f.push({ message: `Dequeue ${u} (distance ${dist[u]})`, line: 2, graph: G(g, { ...tones, [u]: "active" }, et, dist), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "visit order", values: [...order] }] });
      for (const { to: v } of g.adj[u]) {
        if (tones[v]) { f.push({ message: `${v} already visited → skip`, line: 4, graph: G(g, { ...tones, [u]: "active", [v]: tones[v] === "found" ? "found" : "window" }, { ...et, [`${u}-${v}`]: "muted" }, dist), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "visit order", values: [...order] }] }); continue; }
        tones[v] = "window"; dist[v] = String(Number(dist[u]) + 1); q.push(v); et[`${u}-${v}`] = "found";
        f.push({ message: `Discover ${v}: dist = ${dist[v]}, enqueue`, line: 6, graph: G(g, { ...tones, [u]: "active" }, et, dist), stacks: [{ label: "queue", items: [...q], kind: "queue" }], arrays: [{ label: "visit order", values: [...order] }] });
      }
    }
    f.push({ message: "Queue empty. Green edges form the BFS tree (shortest paths in unweighted graphs).", graph: G(g, tones, et, dist), arrays: [{ label: "visit order", values: order }], result: order.join(" → ") });
    return f;
  },
};

export const dfsGraph: Visualizer = {
  slug: "dfs-graph",
  title: "Depth-First Search",
  category: "Graphs",
  description: "Go as deep as possible along one path, then back-track. The recursion is an implicit stack.",
  code: [
    "void dfs(int u) {",
    "  visited[u] = true;",
    "  for (int v : adj[u])",
    "    if (!visited[v]) dfs(v);",
    "  // finished u (back-track)",
    "}",
  ],
  inputs: [
    { key: "edges", label: "edges", type: "text", defaultValue: DEFAULT_EDGES },
    { key: "start", label: "start", type: "text", defaultValue: "A" },
  ],
  generate: ({ edges, start }) => {
    const g = parseGraph(edges); const s = start.trim();
    if (!g.adj[s]) throw new Error(`Start node ${s} not in graph.`);
    const f: Frame[] = [], tones: Record<string, Tone> = {}, et: Record<string, Tone> = {}, stack: string[] = [], order: string[] = [];
    const dfs = (u: string) => {
      tones[u] = "window"; stack.push(u); order.push(u);
      f.push({ message: `Visit ${u}`, line: 1, graph: G(g, { ...tones, [u]: "active" }, et), stacks: [{ label: "call stack", items: [...stack] }], arrays: [{ label: "visit order", values: [...order] }] });
      for (const { to: v } of g.adj[u]) {
        if (tones[v]) continue;
        et[`${u}-${v}`] = "found";
        f.push({ message: `${v} unvisited → go deeper from ${u}`, line: 3, graph: G(g, { ...tones, [u]: "active", [v]: "compare" }, et), stacks: [{ label: "call stack", items: [...stack] }], arrays: [{ label: "visit order", values: [...order] }] });
        dfs(v);
      }
      tones[u] = "found"; stack.pop();
      f.push({ message: `${u} has no unvisited neighbours → back-track`, line: 4, graph: G(g, tones, et), stacks: [{ label: "call stack", items: [...stack] }], arrays: [{ label: "visit order", values: [...order] }] });
    };
    dfs(s);
    f.push({ message: "DFS complete.", graph: G(g, tones, et), arrays: [{ label: "visit order", values: order }], result: order.join(" → ") });
    return f;
  },
};

export const dijkstra: Visualizer = {
  slug: "dijkstra",
  title: "Dijkstra's Shortest Path",
  category: "Graphs",
  description: "Always finalize the closest unfinished node (min-heap), then relax its edges.",
  code: [
    "dist[src] = 0; pq.push({0, src});",
    "while (!pq.empty()) {",
    "  auto [d, u] = pq.top(); pq.pop();",
    "  if (d > dist[u]) continue;      // stale entry",
    "  for (auto [v, w] : adj[u])",
    "    if (dist[u] + w < dist[v]) {",
    "      dist[v] = dist[u] + w; pq.push({dist[v], v});",
    "    }",
    "}",
  ],
  inputs: [
    { key: "edges", label: "weighted edges", type: "text", defaultValue: "A-B:4,A-C:2,B-C:1,B-D:5,C-D:8,C-E:10,D-E:2,D-F:6,E-F:2" },
    { key: "start", label: "source", type: "text", defaultValue: "A" },
  ],
  generate: ({ edges, start }) => {
    const g = parseGraph(edges); const s = start.trim();
    if (!g.adj[s]) throw new Error(`Source ${s} not in graph.`);
    if (g.edges.some((e) => (e.weight ?? 1) < 0)) throw new Error("Dijkstra needs non-negative weights.");
    const dist: Record<string, number> = {}; Object.keys(g.adj).forEach((k) => (dist[k] = Infinity)); dist[s] = 0;
    const parent: Record<string, string> = {};
    const done: Record<string, Tone> = {}, f: Frame[] = [];
    let pq: [number, string][] = [[0, s]];
    const badges = () => Object.fromEntries(Object.entries(dist).map(([k, v]) => [k, v === Infinity ? "∞" : String(v)]));
    const treeEdges = () => Object.fromEntries(Object.entries(parent).map(([v, u]) => [`${u}-${v}`, "found" as Tone]));
    const pqView = () => pq.map(([d, u]) => `${u}:${d}`);
    f.push({ message: `dist[${s}] = 0, everything else ∞`, line: 0, graph: G(g, { [s]: "window" }, {}, badges()), stacks: [{ label: "min-heap (node:dist)", items: pqView(), kind: "queue" }] });
    while (pq.length) {
      pq.sort((a, b) => a[0] - b[0]);
      const [d, u] = pq.shift()!;
      if (d > dist[u] || done[u]) { f.push({ message: `Pop ${u}:${d} — stale (already have ${dist[u]}) → skip`, line: 3, graph: G(g, done, treeEdges(), badges()), stacks: [{ label: "min-heap (node:dist)", items: pqView(), kind: "queue" }] }); continue; }
      done[u] = "found";
      f.push({ message: `Pop ${u} with dist ${d} — this is final`, line: 2, graph: G(g, { ...done, [u]: "active" }, treeEdges(), badges()), stacks: [{ label: "min-heap (node:dist)", items: pqView(), kind: "queue" }] });
      for (const { to: v, w } of g.adj[u]) {
        if (done[v]) continue;
        const nd = dist[u] + w;
        if (nd < dist[v]) {
          dist[v] = nd; parent[v] = u; pq.push([nd, v]);
          f.push({ message: `Relax ${u}→${v}: ${dist[u]} + ${w} = ${nd} is better → update`, line: 6, graph: G(g, { ...done, [u]: "active", [v]: "compare" }, { ...treeEdges(), [`${u}-${v}`]: "active" }, badges()), stacks: [{ label: "min-heap (node:dist)", items: pqView(), kind: "queue" }] });
        } else {
          f.push({ message: `${u}→${v}: ${dist[u]} + ${w} = ${nd} ≥ ${dist[v]} → no improvement`, line: 5, graph: G(g, { ...done, [u]: "active", [v]: "muted" }, { ...treeEdges(), [`${u}-${v}`]: "muted" }, badges()), stacks: [{ label: "min-heap (node:dist)", items: pqView(), kind: "queue" }] });
        }
      }
    }
    f.push({ message: "All reachable nodes finalized. Green edges = shortest-path tree.", graph: G(g, done, treeEdges(), badges()), result: Object.entries(dist).map(([k, v]) => `${k}=${v === Infinity ? "∞" : v}`).join("  ") });
    return f;
  },
};

export const numberOfIslands: Visualizer = {
  slug: "number-of-islands",
  title: "Number of Islands — Flood Fill",
  category: "Graphs",
  description: "Scan the grid; each unvisited land cell starts a new island, then DFS sinks all connected land.",
  code: [
    "for each cell (r, c):",
    "  if (grid[r][c] == '1') {",
    "    islands++;",
    "    dfs(r, c);   // sink the whole island",
    "  }",
    "void dfs(r, c): if out of bounds or water return;",
    "  grid[r][c] = '0'; dfs(4 neighbours);",
  ],
  inputs: [{ key: "grid", label: "grid (rows of 0/1)", type: "grid", defaultValue: "11000\n11010\n00100\n00011" }],
  generate: ({ grid }) => {
    const g = grid.trim().split(/\n+/).slice(0, 8).map((row) => [...row.trim().replace(/[^01]/g, "")].slice(0, 10).map(Number));
    if (!g.length || !g[0].length) throw new Error("Enter rows of 0/1.");
    const R = g.length, C = Math.max(...g.map((r) => r.length));
    const label: (number | string | null)[][] = g.map((row) => Array.from({ length: C }, (_, c) => (row[c] ? "1" : "0")));
    const tones: Record<string, Tone> = {};
    const f: Frame[] = [];
    let islands = 0;
    const colorFor = (k: number): Tone => (["found", "compare", "window", "done", "warn"] as Tone[])[k % 5];
    const snap = (msg: string, line: number, cur?: [number, number]) =>
      f.push({ message: msg, line, table: { rows: label.map((r) => [...r]), tones: { ...tones, ...(cur ? { [`${cur[0]},${cur[1]}`]: "active" } : {}) } }, vars: { islands } });
    const seen = g.map((r) => r.map(() => false));
    const dfs = (r: number, c: number, k: number) => {
      if (r < 0 || c < 0 || r >= R || c >= C || !g[r][c] || seen[r][c]) return;
      seen[r][c] = true; tones[`${r},${c}`] = colorFor(k); label[r][c] = `#${k}`;
      snap(`Sink (${r},${c}) into island #${k}`, 6, [r, c]);
      dfs(r + 1, c, k); dfs(r - 1, c, k); dfs(r, c + 1, k); dfs(r, c - 1, k);
    };
    snap("Scan the grid row by row.", 0);
    for (let r = 0; r < R; r++)
      for (let c = 0; c < C; c++)
        if (g[r][c] && !seen[r][c]) {
          islands++;
          snap(`Unvisited land at (${r},${c}) → new island #${islands}`, 2, [r, c]);
          dfs(r, c, islands);
        }
    snap(`Scan complete: ${islands} island(s).`, 0);
    f[f.length - 1].result = String(islands);
    return f;
  },
};
