/** A potted plant that grows with `progress` (0 → 1) and blooms at the end. Pure SVG. */
export default function Plant({ progress, color, bloom, size = 260 }: { progress: number; color: string; bloom: boolean; size?: number }) {
  const p = Math.min(1, Math.max(0, progress));
  const ease = 1 - Math.pow(1 - p, 2);
  const base = 196;
  const h = 8 + ease * 128; // stem height
  const top = base - h;
  const leaf = (on: boolean, y: number, side: 1 | -1, s = 1) => (
    <g style={{ transform: `translate(120px, ${y}px) scale(${on ? s : 0})`, transition: "transform .9s cubic-bezier(.2,1.4,.4,1)" }}>
      <path d={`M0 0 C ${side * 18} -18, ${side * 40} -10, ${side * 46} 4 C ${side * 30} 12, ${side * 12} 10, 0 0 Z`} fill="url(#leaf)" />
      <path d={`M0 0 Q ${side * 22} -2 ${side * 42} 3`} stroke="#2f7a3a" strokeWidth="1" fill="none" opacity=".5" />
    </g>
  );
  const petals = Array.from({ length: 8 }, (_, i) => i * 45);
  return (
    <svg viewBox="0 0 240 300" width={size} height={(size * 300) / 240} role="img" aria-label={`Plant ${Math.round(p * 100)}% grown${bloom ? ", in bloom" : ""}`}>
      <defs>
        <linearGradient id="pot" x1="0" x2="1">
          <stop offset="0" stopColor="#b85c38" /><stop offset=".5" stopColor="#d9794f" /><stop offset="1" stopColor="#a44f2f" />
        </linearGradient>
        <linearGradient id="leaf" x1="0" x2="1" y1="0" y2="1">
          <stop offset="0" stopColor="#6cc76f" /><stop offset="1" stopColor="#2e8b3d" />
        </linearGradient>
        <radialGradient id="soil" cx=".5" cy=".4"><stop offset="0" stopColor="#6b4a32" /><stop offset="1" stopColor="#3f2a1c" /></radialGradient>
      </defs>
      {/* shadow */}
      <ellipse cx="120" cy="291" rx="70" ry="6" fill="#000" opacity=".12" />
      {/* plant (sways gently) */}
      <g className="plant-sway" style={{ transformOrigin: `120px ${base}px` }}>
        {p < 0.04 ? (
          <ellipse cx="120" cy={base - 2} rx="6" ry="4" fill="#8b5a2b" />
        ) : (
          <path d={`M120 ${base} C ${118 - ease * 6} ${base - h * 0.4}, ${122 + ease * 6} ${base - h * 0.7}, 120 ${top}`}
            stroke="#3d9a4a" strokeWidth={3 + ease * 2.5} strokeLinecap="round" fill="none" style={{ transition: "d .6s" }} />
        )}
        {leaf(p > 0.12, base - h * 0.28, -1, 0.75)}
        {leaf(p > 0.3, base - h * 0.45, 1, 0.85)}
        {leaf(p > 0.5, base - h * 0.62, -1, 0.9)}
        {leaf(p > 0.68, base - h * 0.76, 1, 0.8)}
        {/* bud → bloom */}
        <g style={{ transform: `translate(120px, ${top}px)` }}>
          <g style={{ transform: `scale(${bloom ? 1 : 0})`, transition: "transform 1.2s cubic-bezier(.2,1.5,.4,1)" }}>
            {petals.map((a) => (
              <ellipse key={a} cx="0" cy="-15" rx="9" ry="16" fill={color} opacity=".95" transform={`rotate(${a})`} />
            ))}
            {petals.map((a) => (
              <ellipse key={`i${a}`} cx="0" cy="-9" rx="5" ry="9" fill="#fff" opacity=".25" transform={`rotate(${a + 22.5})`} />
            ))}
            <circle r="9" fill="#fcd34d" /><circle r="9" fill="url(#soil)" opacity=".15" />
          </g>
          <g style={{ transform: `scale(${!bloom && p > 0.85 ? 1 : 0})`, transition: "transform .8s" }}>
            <ellipse cx="0" cy="-6" rx="7" ry="10" fill="#4caf50" />
            <ellipse cx="0" cy="-9" rx="4" ry="6" fill={color} opacity=".85" />
          </g>
        </g>
      </g>
      {/* pot */}
      <ellipse cx="120" cy="199" rx="62" ry="9" fill="url(#soil)" />
      <path d="M62 206 L178 206 L164 288 Q120 296 76 288 Z" fill="url(#pot)" />
      <rect x="54" y="194" width="132" height="18" rx="6" fill="#c96a42" />
      <rect x="54" y="194" width="132" height="6" rx="3" fill="#e08a62" opacity=".6" />
      <path d="M80 232 Q120 240 160 232" stroke="#fff" strokeOpacity=".12" strokeWidth="6" fill="none" />
    </svg>
  );
}

/** Tiny bloomed flower for the garden shelf. */
export function MiniFlower({ color, title }: { color: string; title?: string }) {
  return (
    <svg viewBox="0 0 40 56" width="34" height="48" aria-label={title} role="img">
      <title>{title}</title>
      <path d="M20 54 L20 24" stroke="#3d9a4a" strokeWidth="2.5" />
      <path d="M20 42 C 12 36, 6 40, 5 44 C 10 46, 16 45, 20 42 Z" fill="#4caf50" />
      {[0, 60, 120, 180, 240, 300].map((a) => <ellipse key={a} cx="20" cy="12" rx="4.5" ry="8" fill={color} transform={`rotate(${a} 20 20)`} />)}
      <circle cx="20" cy="20" r="4.5" fill="#fcd34d" />
    </svg>
  );
}
