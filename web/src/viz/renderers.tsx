"use client";

import { motion } from "framer-motion";
import type {
  ArrayState, GraphState, ListState, MapState, StackState, TableState, Tone, TreeState,
} from "./types";

export const toneClass = (t?: Tone) => (t ? `tone-${t}` : "tone-none");

/* ------------------------------ Array ------------------------------ */
export function ArrayView({ s }: { s: ArrayState }) {
  const nums = s.values.map((v) => (typeof v === "number" ? v : 0));
  const max = Math.max(1, ...nums.map(Math.abs));
  const ptrByIdx: Record<number, string[]> = {};
  Object.entries(s.pointers ?? {}).forEach(([name, idx]) => {
    if (idx === undefined || idx < 0 || idx >= s.values.length) return;
    (ptrByIdx[idx] ??= []).push(name);
  });
  return (
    <div className="viz-block">
      {s.label && <div className="viz-label">{s.label}</div>}
      <div className="flex flex-wrap items-start gap-1.5">
        {s.values.map((v, i) => {
          const id = s.ids?.[i] ?? i;
          return (
            <motion.div layout key={id} transition={{ type: "spring", stiffness: 400, damping: 32 }}
              className="flex flex-col items-center gap-1">
              {s.bars ? (
                <div className="flex h-[140px] items-end">
                  <div className={`viz-bar ${toneClass(s.tones?.[i])}`}
                    style={{ height: `${18 + (Math.abs(nums[i]) / max) * 118}px` }}>
                    <span>{v}</span>
                  </div>
                </div>
              ) : (
                <div className={`viz-cell ${toneClass(s.tones?.[i])}`}>{String(v)}</div>
              )}
              <div className="viz-index">{i}</div>
              <div className="viz-ptrs">
                {(ptrByIdx[i] ?? []).map((p) => (
                  <motion.span layoutId={`ptr-${s.label ?? ""}-${p}`} key={p} className="viz-ptr">
                    ▲ {p}
                  </motion.span>
                ))}
              </div>
            </motion.div>
          );
        })}
      </div>
    </div>
  );
}

/* ------------------------------ Table ------------------------------ */
export function TableView({ s }: { s: TableState }) {
  return (
    <div className="viz-block overflow-x-auto">
      {s.label && <div className="viz-label">{s.label}</div>}
      <table className="viz-table">
        {s.colLabels && (
          <thead>
            <tr>
              {s.rowLabels && <th />}
              {s.colLabels.map((c, i) => <th key={i}>{c}</th>)}
            </tr>
          </thead>
        )}
        <tbody>
          {s.rows.map((row, r) => (
            <tr key={r}>
              {s.rowLabels && <th>{s.rowLabels[r]}</th>}
              {row.map((v, c) => (
                <td key={c} className={toneClass(s.tones?.[`${r},${c}`])}>
                  {v === null ? "" : String(v)}
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

/* --------------------------- Linked list --------------------------- */
export function ListView({ s }: { s: ListState }) {
  const W = 84, H = 150, top = 52, boxW = 52, boxH = 36;
  const idx: Record<string, number> = {};
  s.nodes.forEach((n, i) => (idx[n.id] = i));
  const width = Math.max(1, s.nodes.length) * W + 60;
  const cx = (i: number) => 20 + i * W + boxW / 2;
  const ptrs: Record<string, string[]> = {};
  Object.entries(s.pointers ?? {}).forEach(([k, id]) => {
    const key = id ?? "__null";
    (ptrs[key] ??= []).push(k);
  });
  return (
    <div className="viz-block overflow-x-auto">
      <svg width={width} height={H} className="block">
        <defs>
          <marker id="arr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
            <path d="M0,0 L10,5 L0,10 z" fill="var(--viz-edge)" />
          </marker>
        </defs>
        {s.nodes.map((n, i) => {
          const to = s.next[n.id];
          if (to == null) return null;
          const j = idx[to];
          if (j === undefined) return null;
          const x1 = cx(i), x2 = cx(j), y = top + boxH / 2;
          let d: string;
          if (j === i + 1) d = `M${x1 + boxW / 2},${y} L${x2 - boxW / 2 - 2},${y}`;
          else if (j === i - 1) d = `M${x1 - boxW / 2},${y + 8} L${x2 + boxW / 2 + 2},${y + 8}`;
          else {
            const dir = j > i ? -1 : 1;
            const yy = top + (dir < 0 ? -2 : boxH + 2);
            d = `M${x1},${yy} C${x1},${yy + dir * 40} ${x2},${yy + dir * 40} ${x2},${yy}`;
          }
          return <motion.path key={`${n.id}-${to}`} d={d} fill="none" stroke="var(--viz-edge)" strokeWidth={2}
            markerEnd="url(#arr)" initial={{ pathLength: 0 }} animate={{ pathLength: 1 }} transition={{ duration: 0.35 }} />;
        })}
        {s.nodes.map((n, i) => (
          <g key={n.id}>
            <rect x={cx(i) - boxW / 2} y={top} width={boxW} height={boxH} rx={8}
              className={`viz-svg-node ${toneClass(s.tones?.[n.id])}`} />
            <text x={cx(i)} y={top + boxH / 2 + 5} textAnchor="middle" className="viz-svg-text">{n.value}</text>
            {(ptrs[n.id] ?? []).map((p, k) => (
              <text key={p} x={cx(i)} y={top - 10 - k * 14} textAnchor="middle" className="viz-svg-ptr">{p} ↓</text>
            ))}
          </g>
        ))}
        {ptrs.__null && (
          <text x={20} y={H - 8} className="viz-svg-ptr">{ptrs.__null.join(", ")} = null</text>
        )}
      </svg>
    </div>
  );
}

/* ------------------------------- Tree ------------------------------- */
export function TreeView({ s }: { s: TreeState }) {
  const pos: Record<string, { x: number; y: number }> = {};
  let counter = 0, maxDepth = 0;
  const walk = (id: string | null | undefined, depth: number) => {
    if (!id || !s.nodes[id]) return;
    walk(s.nodes[id].left, depth + 1);
    pos[id] = { x: counter++, y: depth };
    maxDepth = Math.max(maxDepth, depth);
    walk(s.nodes[id].right, depth + 1);
  };
  walk(s.root, 0);
  const n = Math.max(counter, 1);
  const GX = 52, GY = 70, R = 19;
  const width = n * GX + 40, height = (maxDepth + 1) * GY + 30;
  const P = (id: string) => ({ x: 20 + pos[id].x * GX + GX / 2, y: 30 + pos[id].y * GY });
  const edges: [string, string][] = [];
  Object.keys(pos).forEach((id) => {
    const nd = s.nodes[id];
    [nd.left, nd.right].forEach((c) => c && pos[c] && edges.push([id, c]));
  });
  return (
    <div className="viz-block overflow-x-auto">
      {s.root === null ? <div className="viz-label">(empty tree)</div> : (
        <svg width={width} height={height} className="mx-auto block">
          {edges.map(([a, b]) => (
            <motion.line key={`${a}-${b}`} initial={false} animate={{ x1: P(a).x, y1: P(a).y, x2: P(b).x, y2: P(b).y }}
              stroke="var(--viz-edge)" strokeWidth={2} />
          ))}
          {Object.keys(pos).map((id) => (
            <motion.g key={id} initial={{ opacity: 0, scale: 0.4 }} animate={{ opacity: 1, scale: 1, x: P(id).x, y: P(id).y }}
              transition={{ type: "spring", stiffness: 300, damping: 26 }}>
              <circle r={R} className={`viz-svg-node ${toneClass(s.tones?.[id])}`} />
              <text y={5} textAnchor="middle" className="viz-svg-text">{s.nodes[id].value}</text>
              {s.badges?.[id] && (
                <g transform={`translate(${R + 2},${-R + 2})`}>
                  <rect x={-2} y={-11} width={s.badges[id].length * 7 + 10} height={16} rx={8} className="viz-badge-pill" />
                  <text x={3} y={1} className="viz-badge-text">{s.badges[id]}</text>
                </g>
              )}
            </motion.g>
          ))}
        </svg>
      )}
    </div>
  );
}

/* ------------------------------- Graph ------------------------------ */
export function GraphView({ s }: { s: GraphState }) {
  const W = 520, H = 300, R = 20;
  const p = (id: string) => {
    const n = s.nodes.find((x) => x.id === id)!;
    return { x: 30 + (n.x / 100) * (W - 60), y: 30 + (n.y / 100) * (H - 60) };
  };
  return (
    <div className="viz-block overflow-x-auto">
      <svg viewBox={`-10 -14 ${W + 20} ${H + 24}`} className="mx-auto block w-full max-w-[600px]">
        <defs>
          <marker id="garr" viewBox="0 0 10 10" refX="10" refY="5" markerWidth="7" markerHeight="7" orient="auto">
            <path d="M0,0 L10,5 L0,10 z" fill="var(--viz-edge)" />
          </marker>
        </defs>
        {s.edges.map((e) => {
          const a = p(e.from), b = p(e.to);
          const dx = b.x - a.x, dy = b.y - a.y, len = Math.hypot(dx, dy) || 1;
          const x2 = b.x - (dx / len) * (R + 2), y2 = b.y - (dy / len) * (R + 2);
          const tone = s.edgeTones?.[`${e.from}-${e.to}`] ?? (s.directed ? undefined : s.edgeTones?.[`${e.to}-${e.from}`]);
          return (
            <g key={`${e.from}-${e.to}`}>
              <line x1={a.x} y1={a.y} x2={x2} y2={y2} className={`viz-svg-edge ${toneClass(tone)}`}
                markerEnd={s.directed ? "url(#garr)" : undefined} />
              {e.weight !== undefined && (
                <text x={(a.x + b.x) / 2 + 4} y={(a.y + b.y) / 2 - 4} className="viz-svg-weight">{e.weight}</text>
              )}
            </g>
          );
        })}
        {s.nodes.map((n) => {
          const { x, y } = p(n.id);
          return (
            <g key={n.id} transform={`translate(${x},${y})`}>
              <circle r={R} className={`viz-svg-node ${toneClass(s.nodeTones?.[n.id])}`} style={{ transition: "all .3s" }} />
              <text y={5} textAnchor="middle" className="viz-svg-text">{n.label ?? n.id}</text>
              {s.badges?.[n.id] !== undefined && (() => {
                const t = s.badges![n.id];
                const w = Math.max(22, t.length * 7 + 10);
                return (
                  <g transform={`translate(${R - 4},${-R - 4})`}>
                    <rect x={-w / 2} y={-9} width={w} height={18} rx={9} className="viz-badge-pill" />
                    <text y={4} textAnchor="middle" className="viz-badge-text">{t}</text>
                  </g>
                );
              })()}
            </g>
          );
        })}
      </svg>
    </div>
  );
}

/* --------------------------- Stack / Queue -------------------------- */
export function StackView({ s }: { s: StackState }) {
  const isQueue = s.kind === "queue";
  return (
    <div className="viz-block">
      <div className="viz-label">{s.label}</div>
      <div className={`flex gap-1.5 ${isQueue ? "flex-row items-center" : "flex-col-reverse items-start"} min-h-10`}>
        {s.items.length === 0 && <span className="text-xs opacity-60">(empty)</span>}
        {s.items.map((v, i) => (
          <motion.div key={`${i}-${v}`} layout initial={{ opacity: 0, y: isQueue ? 0 : -16, x: isQueue ? 16 : 0 }}
            animate={{ opacity: 1, y: 0, x: 0 }} className={`viz-cell ${toneClass(s.tones?.[i])}`}>
            {String(v)}
          </motion.div>
        ))}
      </div>
      <div className="mt-1 text-[11px] opacity-60">{isQueue ? "front → back" : "↑ top"}</div>
    </div>
  );
}

/* -------------------------------- Map -------------------------------- */
export function MapView({ s }: { s: MapState }) {
  return (
    <div className="viz-block">
      <div className="viz-label">{s.label}</div>
      <div className="flex flex-wrap gap-1.5">
        {s.entries.length === 0 && <span className="text-xs opacity-60">(empty)</span>}
        {s.entries.map(([k, v]) => (
          <motion.div layout key={k} initial={{ opacity: 0, scale: 0.6 }} animate={{ opacity: 1, scale: 1 }}
            className={`viz-kv ${k === s.highlight ? "tone-found" : "tone-none"}`}>
            <span className="font-semibold">{k}</span>
            <span className="opacity-60">→</span>
            <span>{String(v)}</span>
          </motion.div>
        ))}
      </div>
    </div>
  );
}
