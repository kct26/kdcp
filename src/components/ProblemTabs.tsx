"use client";
import { useState } from "react";

type Tab = "problem" | "solution" | "submissions";

/** "Problem" / "Solution" / "Submissions" tabs for the left panel of a problem page. */
export function ProblemTabs({ problem, solution, submissions }: { problem: React.ReactNode; solution: React.ReactNode; submissions?: React.ReactNode }) {
  const [tab, setTab] = useState<Tab>("problem");
  const tabClass = (t: Tab) =>
    `border-b-2 pb-2 transition-colors ${tab === t ? "border-accent font-bold text-fg" : "border-transparent text-muted hover:text-fg"}`;
  const tabs: [Tab, string][] = [["problem", "Problem"], ["solution", "Solution"], ...(submissions ? ([["submissions", "Submissions"]] as [Tab, string][]) : [])];
  return (
    <>
      <nav role="tablist" className="-mb-px mt-3 flex gap-6 px-6 text-sm">
        {tabs.map(([t, label]) => (
          <button key={t} type="button" role="tab" aria-selected={tab === t} onClick={() => setTab(t)} className={tabClass(t)}>
            {label}
          </button>
        ))}
      </nav>
      <div className="border-t border-line">{tab === "problem" ? problem : tab === "solution" ? solution : submissions}</div>
    </>
  );
}
