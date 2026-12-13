"use client";

/**
 * Calm focus soundscapes, synthesized live with the Web Audio API (no audio files).
 * One shared engine for the whole app, so sound keeps playing across page navigations.
 */
export type SoundKind = "rain" | "ocean" | "forest" | "brown" | "hum";
export const SOUNDS: { kind: SoundKind; label: string; icon: string; desc: string }[] = [
  { kind: "rain", label: "Soft Rain", icon: "🌧", desc: "Gentle rainfall" },
  { kind: "ocean", label: "Ocean Waves", icon: "🌊", desc: "Slow rolling waves" },
  { kind: "forest", label: "Forest", icon: "🌲", desc: "Breeze and distant birds" },
  { kind: "brown", label: "Brown Noise", icon: "🟤", desc: "Deep, steady noise for focus" },
  { kind: "hum", label: "Calm Tones", icon: "🎐", desc: "Soft, slowly breathing chords" },
];

type Built = { kind: SoundKind; out: GainNode; stop: () => void };
let ctx: AudioContext | null = null;
let master: GainNode | null = null;
let current: Built | null = null;
let stopTimer: ReturnType<typeof setTimeout> | null = null;

function ensure(): AudioContext {
  if (!ctx) {
    const Ctx = window.AudioContext || (window as unknown as { webkitAudioContext: typeof AudioContext }).webkitAudioContext;
    ctx = new Ctx();
    master = ctx.createGain();
    master.gain.value = 0;
    master.connect(ctx.destination);
  }
  return ctx;
}

/** Call inside a click handler so the browser allows audio. */
export function unlock() { try { void ensure().resume(); } catch {} }
export const isBlocked = () => !!ctx && ctx.state === "suspended";
export const isPlaying = () => !!current;

function noise(c: AudioContext, type: "white" | "pink" | "brown", seconds = 8) {
  const len = c.sampleRate * seconds;
  const buf = c.createBuffer(2, len, c.sampleRate);
  for (let ch = 0; ch < 2; ch++) {
    const d = buf.getChannelData(ch);
    let b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0, last = 0;
    for (let i = 0; i < len; i++) {
      const w = Math.random() * 2 - 1;
      if (type === "white") d[i] = w * 0.5;
      else if (type === "pink") {
        b0 = 0.99886 * b0 + w * 0.0555179; b1 = 0.99332 * b1 + w * 0.0750759; b2 = 0.969 * b2 + w * 0.153852;
        b3 = 0.8665 * b3 + w * 0.3104856; b4 = 0.55 * b4 + w * 0.5329522; b5 = -0.7616 * b5 - w * 0.016898;
        d[i] = (b0 + b1 + b2 + b3 + b4 + b5 + b6 + w * 0.5362) * 0.11; b6 = w * 0.115926;
      } else { last = (last + 0.02 * w) / 1.02; d[i] = last * 3.5; }
    }
    // cross-fade the loop seam
    const f = Math.floor(c.sampleRate * 0.5);
    for (let i = 0; i < f; i++) { const a = i / f; d[len - f + i] = d[len - f + i] * (1 - a) + d[i] * a; }
  }
  const src = c.createBufferSource(); src.buffer = buf; src.loop = true; return src;
}
const lfo = (c: AudioContext, freq: number, depth: number, target: AudioParam) => {
  const o = c.createOscillator(); const g = c.createGain(); o.frequency.value = freq; g.gain.value = depth; o.connect(g).connect(target); o.start(); return o;
};
const filter = (c: AudioContext, type: BiquadFilterType, freq: number, q = 0.7) => { const f = c.createBiquadFilter(); f.type = type; f.frequency.value = freq; f.Q.value = q; return f; };

function build(kind: SoundKind): Built {
  const c = ensure();
  const out = c.createGain(); out.connect(master!);
  const sources: AudioScheduledSourceNode[] = [];
  const timers: ReturnType<typeof setTimeout>[] = [];
  const start = (s: AudioScheduledSourceNode) => { s.start(); sources.push(s); return s; };

  if (kind === "rain") {
    const n = start(noise(c, "pink")); const hp = filter(c, "highpass", 450); const lp = filter(c, "lowpass", 6500); const g = c.createGain(); g.gain.value = 0.9;
    n.connect(hp).connect(lp).connect(g).connect(out);
    const n2 = start(noise(c, "white")); const bp = filter(c, "bandpass", 2600, 0.9); const g2 = c.createGain(); g2.gain.value = 0.12;
    n2.connect(bp).connect(g2).connect(out); sources.push(lfo(c, 0.31, 0.05, g2.gain), lfo(c, 0.47, 0.04, g2.gain));
  } else if (kind === "ocean") {
    const n = start(noise(c, "brown")); const lp = filter(c, "lowpass", 650); const g = c.createGain(); g.gain.value = 0.55;
    n.connect(lp).connect(g).connect(out); sources.push(lfo(c, 0.085, 0.42, g.gain), lfo(c, 0.085, 280, lp.frequency));
    const n2 = start(noise(c, "pink")); const hp = filter(c, "bandpass", 1800, 0.5); const g2 = c.createGain(); g2.gain.value = 0.06;
    n2.connect(hp).connect(g2).connect(out); sources.push(lfo(c, 0.085, 0.05, g2.gain));
  } else if (kind === "forest") {
    const n = start(noise(c, "pink")); const bp = filter(c, "bandpass", 520, 0.45); const g = c.createGain(); g.gain.value = 0.42;
    n.connect(bp).connect(g).connect(out); sources.push(lfo(c, 0.06, 220, bp.frequency), lfo(c, 0.11, 0.12, g.gain));
    const chirp = () => {
      const t0 = c.currentTime + 0.05; const count = 2 + Math.floor(Math.random() * 3); const base = 2600 + Math.random() * 1400;
      for (let k = 0; k < count; k++) {
        const o = c.createOscillator(); const eg = c.createGain(); const pan = c.createStereoPanner(); pan.pan.value = Math.random() * 1.6 - 0.8;
        const t = t0 + k * (0.16 + Math.random() * 0.08);
        o.type = "sine"; o.frequency.setValueAtTime(base, t); o.frequency.exponentialRampToValueAtTime(base * 1.45, t + 0.07); o.frequency.exponentialRampToValueAtTime(base * 0.9, t + 0.13);
        eg.gain.setValueAtTime(0.0001, t); eg.gain.exponentialRampToValueAtTime(0.035, t + 0.02); eg.gain.exponentialRampToValueAtTime(0.0001, t + 0.14);
        o.connect(eg).connect(pan).connect(out); o.start(t); o.stop(t + 0.16);
      }
      timers.push(setTimeout(chirp, 3500 + Math.random() * 6500));
    };
    timers.push(setTimeout(chirp, 2500));
  } else if (kind === "brown") {
    const n = start(noise(c, "brown")); const lp = filter(c, "lowpass", 420); const g = c.createGain(); g.gain.value = 0.9;
    n.connect(lp).connect(g).connect(out);
  } else {
    // Calm tones: a soft F-major chord with slow "breathing" + faint brown-noise bed
    [174.61, 261.63, 349.23, 440].forEach((f, i) => {
      const o = c.createOscillator(); o.type = "sine"; o.frequency.value = f; o.detune.value = (i - 1.5) * 3;
      const g = c.createGain(); g.gain.value = 0.05 / (1 + i * 0.4);
      o.connect(g).connect(out); start(o); sources.push(lfo(c, 0.05 + i * 0.013, 0.02 / (1 + i * 0.4), g.gain));
    });
    const n = start(noise(c, "brown")); const lp = filter(c, "lowpass", 300); const g = c.createGain(); g.gain.value = 0.18; n.connect(lp).connect(g).connect(out);
  }
  return {
    kind, out,
    stop: () => { timers.forEach(clearTimeout); sources.forEach((s) => { try { s.stop(); } catch {} }); try { out.disconnect(); } catch {} },
  };
}

/** Start (or switch to) a soundscape, fading in smoothly. volume: 0..1 */
export function play(kind: SoundKind, volume: number) {
  const c = ensure();
  if (c.state === "suspended") void c.resume();
  if (stopTimer) { clearTimeout(stopTimer); stopTimer = null; }
  if (current && current.kind !== kind) {
    const old = current; const t = c.currentTime;
    old.out.gain.setTargetAtTime(0, t, 0.4); setTimeout(() => old.stop(), 2000); current = null;
  }
  if (!current) { current = build(kind); current.out.gain.setValueAtTime(0, c.currentTime); current.out.gain.setTargetAtTime(1, c.currentTime, 0.6); }
  setVolume(volume);
}
export function setVolume(volume: number) {
  if (!ctx || !master) return;
  master.gain.setTargetAtTime(Math.max(0, Math.min(1, volume)) * 0.7, ctx.currentTime, 0.5);
}
/** Fade out and release everything. */
export function stop() {
  if (!ctx || !master || !current) return;
  master.gain.setTargetAtTime(0, ctx.currentTime, 0.4);
  const c = current;
  stopTimer = setTimeout(() => { c.stop(); if (current === c) current = null; stopTimer = null; }, 2200);
}

/* preview mode lets the picker play a sample while no timer is running */
let previewing = false;
let previewTimer: ReturnType<typeof setTimeout> | null = null;
export const isPreviewing = () => previewing;
export function preview(kind: SoundKind, volume: number, seconds = 10) {
  unlock(); previewing = true; play(kind, volume);
  if (previewTimer) clearTimeout(previewTimer);
  previewTimer = setTimeout(() => { previewing = false; stop(); }, seconds * 1000);
}
export function endPreview() { if (previewTimer) clearTimeout(previewTimer); previewing = false; stop(); }
