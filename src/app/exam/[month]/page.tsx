import Link from "next/link";
import { SolvedMark } from "@/components/SolvedMark";
import type { Metadata } from "next";
import { months } from "@/content/roadmap";
import { examMonths, examProblems } from "@/lib/content";
import { BackButton } from "@/components/BackButton";

type Props = { params: Promise<{ month: string }> };

export const dynamicParams = false;
export function generateStaticParams() {
  return examMonths().map((n) => ({ month: String(n) }));
}

export async function generateMetadata({ params }: Props): Promise<Metadata> {
  return { title: `Month ${(await params).month} Revision` };
}

export default async function ExamPage({ params }: Props) {
  const n = Number((await params).month);
  const month = months.find((m) => m.n === n)!;
  const problems = examProblems(n);

  return (
    <div className="mx-auto max-w-5xl px-4 pt-10 pb-24 sm:px-6">
      <main>
        <BackButton />
        <p className="mt-8 font-mono text-xs text-muted">
          Month {String(n).padStart(2, "0")} · {month.title}
        </p>
        <h1 className="mt-2 text-3xl font-bold tracking-tight">Month {n} Revision</h1>
        <p className="mt-2 text-base text-muted">
          The final exam of Month {n}: {problems.length} problems that mix every topic of the month. Each problem
          page does not say which topic it uses, so working that out is part of the exercise.
        </p>

        <section className="mt-10">
          <div className="lc-table overflow-hidden rounded-xl border border-line bg-card shadow-sm">
            <table className="w-full text-sm">
              <thead className="bg-head text-left text-[11px] uppercase tracking-wider text-head-fg">
                <tr>
                  <th className="w-10 py-2 pl-4 font-bold">#</th>
                  <th className="py-2 font-bold">Problem</th>
                  <th className="py-2 pr-4 text-right font-bold">Judge</th>
                </tr>
              </thead>
              <tbody className="divide-y divide-line">
                {problems.map((e, i) => (
                  <tr key={e.id} className="transition-colors hover:bg-soft">
                    <td className="py-2.5 pl-4 font-mono text-xs text-muted">{i + 1}</td>
                    <td className="py-2.5 pr-3">
                      <Link href={`/extra/${e.id}`} className="text-link hover:underline hover:underline-offset-4">
                        {e.title}
                      </Link>
                      <SolvedMark id={e.id} className="ml-2" />
                    </td>
                    <td className="py-2.5 pr-4 text-right">
                      <span className="local inline-block rounded-full bg-head px-2.5 py-0.5 text-[11px] font-medium text-head-fg">
                        Local
                      </span>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
        </section>
      </main>
    </div>
  );
}
