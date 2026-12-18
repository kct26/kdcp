import Link from "next/link";
import type { Metadata } from "next";
import { getSolutions, getTopic } from "@/lib/content";
import { renderMarkdown } from "@/lib/markdown";
import { BackButton } from "@/components/BackButton";

type Props = { params: Promise<{ key: string }> };

export const dynamicParams = false;
export function generateStaticParams() {
  return getSolutions().map((s) => ({ key: s.key }));
}

const find = (key: string) => getSolutions().find((s) => s.key === key)!;

export async function generateMetadata({ params }: Props): Promise<Metadata> {
  return { title: `${find((await params).key).name} · Solution` };
}

export default async function SolutionPage({ params }: Props) {
  const { key } = await params;
  const s = find(key);
  const lesson = getTopic(s.lesson);
  const ideaHtml = await renderMarkdown(s.body);
  const codeHtml = await renderMarkdown("```" + s.lang + "\n" + s.code + "\n```");

  return (
    <main>
      <BackButton />
      <p className="mt-8 font-mono text-xs text-muted">
        Solution ·{" "}
        <Link href={`/learn/${s.lesson}`} className="hover:text-fg hover:underline hover:underline-offset-4">
          {lesson.title}
        </Link>
      </p>
      <h1 className="mt-2 text-4xl font-bold tracking-tight">{s.name}</h1>
      <p className="mt-3 text-sm">
        <a href={s.url} target="_blank" rel="noreferrer" className="text-link hover:underline hover:underline-offset-4">
          Open the problem ↗
        </a>
      </p>

      <article className="prose mt-10" dangerouslySetInnerHTML={{ __html: ideaHtml }} />

      <p className="mt-10 text-sm text-muted">
        {s.by === "topalgo" ? "TopAlgo's reference code" : "Reference code"} is hidden below. Try the problem yourself first.
      </p>
      <details className="group mt-4 overflow-hidden rounded-lg border border-line bg-card">
        <summary className="flex cursor-pointer list-none items-center justify-between gap-3 bg-panel px-4 py-3 text-sm font-bold transition-colors hover:bg-hover [&::-webkit-details-marker]:hidden">
          <span className="flex items-center gap-2">
            <svg viewBox="0 0 16 16" className="size-4 text-accent" fill="none" stroke="currentColor" strokeWidth="1.8" strokeLinecap="round" strokeLinejoin="round" aria-hidden>
              <path d="M5.5 4.5L2 8l3.5 3.5M10.5 4.5L14 8l-3.5 3.5" />
            </svg>
            <span className="group-open:hidden">Show full solution</span>
            <span className="hidden group-open:inline">Hide full solution</span>
          </span>
          <svg viewBox="0 0 16 16" className="size-4 text-muted transition-transform group-open:rotate-180" fill="none" stroke="currentColor" strokeWidth="1.8" strokeLinecap="round" strokeLinejoin="round" aria-hidden>
            <path d="M4 6l4 4 4-4" />
          </svg>
        </summary>
        <div className="prose border-t border-line px-4 pb-4" dangerouslySetInnerHTML={{ __html: codeHtml }} />
      </details>
    </main>
  );
}
