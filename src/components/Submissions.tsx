"use client";
import { useState } from "react";
import { useSubmissions, type Submission } from "@/lib/progress";

const LABEL: Record<Submission["verdict"], string> = {
  AC: "Accepted",
  WA: "Wrong Answer",
  TLE: "Time Limit Exceeded",
  RE: "Runtime Error",
  CE: "Compilation Error",
};

function when(at: number) {
  const s = Math.round((Date.now() - at) / 1000);
  if (s < 60) return "just now";
  if (s < 3600) return `${Math.floor(s / 60)} min ago`;
  if (s < 86400) return `${Math.floor(s / 3600)} h ago`;
  return new Date(at).toLocaleString(undefined, { year: "numeric", month: "short", day: "numeric", hour: "2-digit", minute: "2-digit" });
}

/** The Submissions tab of a problem page: every Submit, newest first, with its code. */
export function Submissions({ id }: { id: string }) {
  const { list, loading, signedIn } = useSubmissions(id);
  const [open, setOpen] = useState<string | null>(null);
  const [loaded, setLoaded] = useState<string | null>(null);

  const load = (s: Submission) => {
    window.dispatchEvent(new CustomEvent("kdcp:load-code", { detail: { id, code: s.code } }));
    setLoaded(s.sid);
    setTimeout(() => setLoaded((x) => (x === s.sid ? null : x)), 2000);
  };

  return (
    <div className="px-6 py-6">
      <p className="text-sm text-muted">
        {signedIn
          ? "Every Submit is saved to your account."
          : "Every Submit is saved in this browser. Sign in to keep them in your account and see them on any device."}
      </p>

      {list.length === 0 ? (
        <p className="mt-6 text-sm text-muted">{loading ? "Loading…" : "No submissions yet. Press Submit Code to judge your solution on all tests."}</p>
      ) : (
        <ul className="mt-4 divide-y divide-line overflow-hidden rounded-lg border border-line bg-card">
          {list.map((s) => (
            <li key={s.sid}>
              <button
                type="button"
                onClick={() => setOpen(open === s.sid ? null : s.sid)}
                aria-expanded={open === s.sid}
                className="flex w-full items-center gap-3 px-4 py-3 text-left text-sm transition-colors hover:bg-soft"
              >
                <span className={`w-40 shrink-0 font-bold ${s.verdict === "AC" ? "text-easy" : "text-hard"}`}>{LABEL[s.verdict]}</span>
                <span className="w-16 shrink-0 font-mono text-xs text-muted">
                  {s.passed}/{s.total}
                </span>
                <span className="w-16 shrink-0 font-mono text-xs text-muted">{s.ms !== null ? `${Math.round(s.ms)} ms` : ""}</span>
                <span className="ml-auto text-xs text-muted">{when(s.at)}</span>
              </button>
              {open === s.sid && (
                <div className="border-t border-line bg-panel px-4 pb-4 pt-3">
                  <div className="flex flex-wrap items-center gap-3 text-xs text-muted">
                    {s.failedTest && <span>Failed on {s.failedTest}</span>}
                    <button
                      type="button"
                      onClick={() => load(s)}
                      className="ml-auto rounded-md border border-line bg-card px-3 py-1 font-medium text-fg transition-colors hover:bg-soft"
                    >
                      {loaded === s.sid ? "Loaded into the editor" : "Load into editor"}
                    </button>
                  </div>
                  <pre className="mt-3 max-h-96 overflow-auto rounded-md border border-line bg-[var(--code-bg)] p-3 font-mono text-xs leading-relaxed">{s.code}</pre>
                </div>
              )}
            </li>
          ))}
        </ul>
      )}
    </div>
  );
}
