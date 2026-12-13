"use client";

import Link from "next/link";
import { useEffect, useState } from "react";
import { fmt, readSound, readTimer, secondsLeft, settle, subscribe, writeSound } from "./store";
import * as sound from "./sound";

/** Header pill: shows the running focus timer from any page and drives the focus sound. */
export default function HeaderTimer() {
  const [state, setState] = useState<{ running: boolean; left: number; mode: string; soundOn: boolean; blocked: boolean } | null>(null);

  useEffect(() => {
    const tick = () => {
      settle();
      const t = readTimer(); const pref = readSound();
      const running = t.endAt !== null;
      // sound follows the timer: plays while a session runs (if enabled), fades out otherwise
      if (running && pref.on) sound.play(pref.kind, pref.volume);
      else if (!sound.isPreviewing() && sound.isPlaying()) sound.stop();
      setState({ running, left: secondsLeft(t), mode: t.mode, soundOn: pref.on, blocked: running && pref.on && sound.isBlocked() });
    };
    tick();
    const id = setInterval(tick, 1000);
    const unsub = subscribe(tick);
    return () => { clearInterval(id); unsub(); };
  }, []);

  if (!state?.running) {
    return <Link href="/focus" className="btn !rounded-full !px-3 text-xs" title="Focus Garden study timer">🌱 Focus</Link>;
  }
  const toggleSound = () => { sound.unlock(); const p = readSound(); writeSound({ ...p, on: state.blocked ? true : !p.on }); };
  return (
    <span className="flex items-center gap-1">
      <Link href="/focus" className="btn !rounded-full !border-[var(--success)] !px-3 font-mono text-xs tabular-nums !text-[var(--success)]" title="Focus timer running">
        {state.mode === "focus" ? "🌱" : "☕"} {fmt(state.left)}
      </Link>
      <button onClick={toggleSound} className="btn !rounded-full !px-2 text-xs"
        aria-label={state.soundOn && !state.blocked ? "Turn focus sound off" : "Turn focus sound on"}
        title={state.blocked ? "Tap to start the sound" : state.soundOn ? "Sound on (tap to mute)" : "Sound off (tap to play)"}>
        {state.soundOn && !state.blocked ? "🔊" : "🔇"}
      </button>
    </span>
  );
}
