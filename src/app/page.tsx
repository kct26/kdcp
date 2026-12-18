import { phases } from "@/content/roadmap";
import { examMonths, getTopic } from "@/lib/content";
import { Roadmap } from "@/components/Roadmap";

export default function Home() {
  const exams = new Set(examMonths());
  const data = phases.map((p) => ({
    name: p.name,
    range: p.range,
    months: p.months.map((m) => ({
      n: m.n,
      title: m.title,
      topics: m.topics.map((slug) => ({ slug, title: getTopic(slug).title })),
      exam: exams.has(m.n),
    })),
  }));

  return (
    <main className="mx-auto max-w-6xl px-4 pt-10 pb-16 sm:px-6 sm:pt-14">
      <h1 className="max-w-xl text-3xl font-bold tracking-tight text-balance sm:text-4xl">
        Competitive Programming Roadmap
      </h1>
      <Roadmap phases={data} />
    </main>
  );
}
