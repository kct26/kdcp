"use client";
// Which judge problems you have solved (all tests accepted on Submit).
// Always kept in this browser (localStorage); when you are signed in it is also kept in your account
// (Firestore kdcpProgress/{uid}), and on sign-in the two are merged so nothing is lost.
import { useEffect, useState, useSyncExternalStore } from "react";
import type { User } from "firebase/auth";

type Solved = Record<string, number>; // problem id -> time it was first solved (ms)
type State = { ready: boolean; user: User | null; verified: boolean; solved: Solved; attempted: Solved; syncError: string | null };

const KEY = "kdcp:solved";
let state: State = { ready: false, user: null, verified: false, solved: {}, attempted: {}, syncError: null };
const TRIED = "kdcp:attempted";
const listeners = new Set<() => void>();
const set = (s: Partial<State>) => {
  state = { ...state, ...s };
  listeners.forEach((l) => l());
};

function readLocal(key = KEY): Solved {
  try {
    return JSON.parse(localStorage.getItem(key) || "{}");
  } catch {
    return {};
  }
}
function writeLocal(s: Solved, key = KEY) {
  try {
    localStorage.setItem(key, JSON.stringify(s));
  } catch {}
}
// keep the earliest solve time of each problem
function merge(a: Solved, b: Solved): Solved {
  const out = { ...a };
  for (const [k, t] of Object.entries(b)) out[k] = k in out ? Math.min(out[k], t) : t;
  return out;
}


// Follow the signed-in account: push this browser's progress, then keep both in sync.
// The database only accepts writes from accounts with a verified email (Google accounts always are).
let stopRemote: (() => void) | null = null;
async function attach(user: User | null) {
  stopRemote?.();
  stopRemote = null;
  set({ user, ready: true, syncError: null, verified: !!user?.emailVerified });
  if (!user) return;
  const [{ db }, { doc, onSnapshot, setDoc }] = await Promise.all([import("@/lib/firebase"), import("firebase/firestore")]);
  const ref = doc(db, "kdcpProgress", user.uid);
  if (user.emailVerified) {
    try {
      const local = readLocal();
      const tried = readLocal(TRIED);
      if (Object.keys(local).length || Object.keys(tried).length) await setDoc(ref, { solved: local, attempted: tried }, { merge: true });
      uploadLocalSubmissions(user.uid);
    } catch (e) {
      set({ syncError: (e as Error).message });
    }
  }
  stopRemote = onSnapshot(
    ref,
    (snap) => {
      const all = merge(readLocal(), (snap.data()?.solved ?? {}) as Solved);
      writeLocal(all);
      const tried = merge(readLocal(TRIED), (snap.data()?.attempted ?? {}) as Solved);
      writeLocal(tried, TRIED);
      set({ solved: all, attempted: tried, syncError: null });
    },
    (e) => set({ syncError: e.message }),
  );
}

/** After the person clicks the link in the verification email: refresh the account and start saving to it. */
export async function recheckVerification(): Promise<boolean> {
  const user = state.user;
  if (!user) return false;
  await user.reload();
  await user.getIdToken(true); // the database sees the new "verified" only with a fresh token
  await attach(user);
  return user.emailVerified;
}

let started = false;
function start() {
  if (started || typeof window === "undefined") return;
  started = true;
  set({ solved: readLocal(), attempted: readLocal(TRIED) });
  // another tab solved something
  window.addEventListener("storage", (e) => {
    if (e.key === KEY) set({ solved: merge(state.solved, readLocal()) });
    if (e.key === TRIED) set({ attempted: merge(state.attempted, readLocal(TRIED)) });
  });

  (async () => {
    const [{ auth }, { onAuthStateChanged }] = await Promise.all([import("@/lib/firebase"), import("firebase/auth")]);
    onAuthStateChanged(auth, (user) => attach(user));
  })();
}

/** Record an accepted submission: in this browser now, and in the account if signed in. */
export async function markSolved(id: string) {
  start();
  if (state.solved[id]) return;
  const t = Date.now();
  const solved = { ...readLocal(), [id]: t };
  writeLocal(solved);
  set({ solved: merge(state.solved, solved) });
  if (!state.user || !state.verified) return;
  try {
    const [{ db }, { doc, setDoc }] = await Promise.all([import("@/lib/firebase"), import("firebase/firestore")]);
    await setDoc(doc(db, "kdcpProgress", state.user.uid), { solved: { [id]: t } }, { merge: true });
  } catch (e) {
    set({ syncError: (e as Error).message });
  }
}

const subscribe = (l: () => void) => {
  start();
  listeners.add(l);
  return () => listeners.delete(l);
};
const SERVER: State = { ready: false, user: null, verified: false, solved: {}, attempted: {}, syncError: null };

/** The signed-in user (or null) and the solved problems, kept up to date. */
export function useProgress(): State {
  return useSyncExternalStore(subscribe, () => state, () => SERVER);
}

/* ---------- submissions: every Submit, with its code (like LeetCode's Submissions tab) ---------- */
// Browser: localStorage "kdcp:subs:<problem>" (newest first, at most MAX_LOCAL).
// Account: kdcpProgress/{uid}/problems/{problem}/submissions/{sid}, so listing one problem needs no extra index.

export type Submission = {
  sid: string; // unique id, the same in the browser and in the account
  problem: string;
  at: number; // ms
  verdict: "AC" | "WA" | "TLE" | "RE" | "CE";
  passed: number;
  total: number;
  ms: number | null; // slowest test
  failedTest: string | null;
  code: string;
};

const SUBS = (problem: string) => `kdcp:subs:${problem}`;
const MAX_LOCAL = 50;
const MAX_CODE = 100_000;
const subListeners = new Set<() => void>();
const emitSubs = () => subListeners.forEach((l) => l());

function readSubs(problem: string): Submission[] {
  try {
    return JSON.parse(localStorage.getItem(SUBS(problem)) || "[]");
  } catch {
    return [];
  }
}
function writeSubs(problem: string, list: Submission[]) {
  try {
    localStorage.setItem(SUBS(problem), JSON.stringify(list.slice(0, MAX_LOCAL)));
  } catch {}
}

async function uploadSub(uid: string, s: Submission) {
  const [{ db }, { doc, setDoc }] = await Promise.all([import("@/lib/firebase"), import("firebase/firestore")]);
  await setDoc(doc(db, "kdcpProgress", uid, "problems", s.problem, "submissions", s.sid), s);
}

/** Save one finished Submit (and mark the problem solved if it was accepted). */
export async function saveSubmission(s: Omit<Submission, "sid" | "at" | "code"> & { code: string }) {
  start();
  const sub: Submission = { ...s, sid: `${Date.now().toString(36)}-${Math.random().toString(36).slice(2, 8)}`, at: Date.now(), code: s.code.slice(0, MAX_CODE) };
  writeSubs(sub.problem, [sub, ...readSubs(sub.problem)]);
  emitSubs();
  if (!state.attempted[sub.problem]) {
    const tried = { ...readLocal(TRIED), [sub.problem]: sub.at };
    writeLocal(tried, TRIED);
    set({ attempted: merge(state.attempted, tried) });
    if (state.user && state.verified)
      import("@/lib/firebase").then(async ({ db }) => {
        const { doc, setDoc } = await import("firebase/firestore");
        await setDoc(doc(db, "kdcpProgress", state.user!.uid), { attempted: { [sub.problem]: sub.at } }, { merge: true });
      }).catch(() => {});
  }
  if (sub.verdict === "AC") markSolved(sub.problem);
  if (state.user && state.verified) {
    try {
      await uploadSub(state.user.uid, sub);
    } catch (e) {
      set({ syncError: (e as Error).message });
    }
  }
}

// On sign-in, copy this browser's submissions to the account (same sid, so repeating it is harmless).
export async function uploadLocalSubmissions(uid: string) {
  const keys: string[] = [];
  try {
    for (let i = 0; i < localStorage.length; i++) {
      const k = localStorage.key(i);
      if (k?.startsWith("kdcp:subs:")) keys.push(k.slice("kdcp:subs:".length));
    }
  } catch {}
  for (const p of keys) for (const s of readSubs(p)) await uploadSub(uid, s).catch(() => {});
}

/** The submissions of one problem: this browser's, plus the account's when signed in. Newest first. */
export function useSubmissions(problem: string) {
  const { user } = useProgress();
  const [local, setLocal] = useState<Submission[]>([]);
  const [remote, setRemote] = useState<Submission[]>([]);
  const [loading, setLoading] = useState(false);

  useEffect(() => {
    const load = () => setLocal(readSubs(problem));
    load();
    subListeners.add(load);
    const onStorage = (e: StorageEvent) => e.key === SUBS(problem) && load();
    window.addEventListener("storage", onStorage);
    return () => {
      subListeners.delete(load);
      window.removeEventListener("storage", onStorage);
    };
  }, [problem]);

  useEffect(() => {
    setRemote([]);
    if (!user) return;
    let stop: (() => void) | undefined;
    let cancelled = false;
    setLoading(true);
    (async () => {
      const [{ db }, fs] = await Promise.all([import("@/lib/firebase"), import("firebase/firestore")]);
      if (cancelled) return;
      const q = fs.query(fs.collection(db, "kdcpProgress", user.uid, "problems", problem, "submissions"), fs.orderBy("at", "desc"), fs.limit(100));
      stop = fs.onSnapshot(
        q,
        (snap) => {
          setRemote(snap.docs.map((d) => d.data() as Submission));
          setLoading(false);
        },
        () => setLoading(false),
      );
    })();
    return () => {
      cancelled = true;
      stop?.();
    };
  }, [user, problem]);

  const byId = new Map<string, Submission>();
  for (const s of [...remote, ...local]) byId.set(s.sid, s);
  return { list: [...byId.values()].sort((a, b) => b.at - a.at), loading, signedIn: !!user };
}
