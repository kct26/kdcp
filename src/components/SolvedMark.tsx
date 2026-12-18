"use client";
import { useProgress } from "@/lib/progress";

/** LeetCode-style status of a judge problem: "Solved" once a Submit was accepted, "Attempted" after a
 *  Submit that was not, nothing before any Submit. */
export function SolvedMark({ id, className = "" }: { id: string; className?: string }) {
  const { solved, attempted } = useProgress();
  if (solved[id])
    return (
      <span title="Accepted" className={`inline-flex items-center gap-1 rounded-full bg-accent/15 px-2 py-0.5 align-middle text-[11px] font-bold text-accent ${className}`}>
        <svg viewBox="0 0 16 16" className="size-3" fill="none" stroke="currentColor" strokeWidth="2.2" strokeLinecap="round" strokeLinejoin="round" aria-hidden>
          <path d="M3 8.5l3.2 3L13 4.5" />
        </svg>
        Solved
      </span>
    );
  if (attempted[id])
    return (
      <span title="Submitted, not accepted yet" className={`inline-flex items-center gap-1 rounded-full bg-medium/15 px-2 py-0.5 align-middle text-[11px] font-bold text-medium ${className}`}>
        <svg viewBox="0 0 16 16" className="size-3" fill="none" stroke="currentColor" strokeWidth="2" aria-hidden>
          <circle cx="8" cy="8" r="5.5" />
          <path d="M8 2.5a5.5 5.5 0 0 1 0 11z" fill="currentColor" stroke="none" />
        </svg>
        Attempted
      </span>
    );
  return null;
}
