import fs from "node:fs";
import path from "node:path";
import { months, order } from "@/content/roadmap";
import type { Level, Problem, Topic } from "@/content/types";

const DIR = path.join(process.cwd(), "src/content/topics");
const cache = new Map<string, Topic>();

function judgeOf(url: string): string {
  const host = new URL(url).hostname;
  if (host.includes("codeforces")) return "Codeforces";
  if (host.includes("cses")) return "CSES";
  if (host.includes("atcoder")) return "AtCoder";
  if (host.includes("kattis")) return "Kattis";
  if (host.includes("spoj")) return "SPOJ";
  if (host.includes("hackerrank")) return "HackerRank";
  if (host.includes("vnoi")) return "VNOJ";
  if (host.includes("codechef")) return "CodeChef";
  if (host.includes("vjudge")) return "UVa";
  if (host.includes("dmoj")) return "DMOJ";
  return host.replace(/^www\./, "");
}

function parse(slug: string, raw: string): Topic {
  const fm = raw.match(/^---\n([\s\S]*?)\n---\n([\s\S]*)$/);
  if (!fm) throw new Error(`${slug}.md: missing front matter`);
  const meta: Record<string, string> = {};
  for (const line of fm[1].split("\n")) {
    const i = line.indexOf(":");
    if (i > 0) meta[line.slice(0, i).trim()] = line.slice(i + 1).trim();
  }
  const [body, list = ""] = fm[2].split(/^## Problems\s*$/m);
  const problems: Problem[] = [];
  for (const line of list.split("\n")) {
    const m = line.match(/^- \[(.+?)\]\((\S+?)\)\s+(Easy|Medium|Hard)\s*$/);
    if (m) problems.push({ name: m[1], url: m[2], level: m[3] as Level, judge: judgeOf(m[2]), solution: solutionKeyFor(slug, m[2]) });
    else if (line.trim()) throw new Error(`${slug}.md: bad problem line "${line}"`);
  }
  return { slug, title: meta.title, summary: meta.summary, body: body.trim(), problems };
}

/* ---------- worked solutions for lesson problems (src/content/solutions/<key>.md + <key>.cpp|py) ---------- */

export interface Solution {
  key: string;
  /** the problem's name and link, as written in the lesson's problem list */
  name: string;
  url: string;
  lesson: string;
  /** the idea, in markdown */
  body: string;
  code: string;
  lang: "cpp" | "python";
  /** who wrote the code: TopAlgo's reference code, or this project's own */
  by: "topalgo" | "kdcp";
}

const SOL_DIR = path.join(process.cwd(), "src/content/solutions");
let solCache: Solution[] | null = null;

function frontMatter(raw: string, where: string) {
  const fm = raw.match(/^---\n([\s\S]*?)\n---\n([\s\S]*)$/);
  if (!fm) throw new Error(`${where}: missing front matter`);
  const meta: Record<string, string> = {};
  for (const line of fm[1].split("\n")) {
    const i = line.indexOf(":");
    if (i > 0) meta[line.slice(0, i).trim()] = line.slice(i + 1).trim();
  }
  return { meta, body: fm[2].trim() };
}

export function getSolutions(): Solution[] {
  if (solCache) return solCache;
  if (!fs.existsSync(SOL_DIR)) return (solCache = []);
  solCache = fs
    .readdirSync(SOL_DIR)
    .filter((f) => f.endsWith(".md"))
    .map((f) => {
      const key = f.replace(/\.md$/, "");
      const { meta, body } = frontMatter(fs.readFileSync(path.join(SOL_DIR, f), "utf8"), `solutions/${f}`);
      const py = path.join(SOL_DIR, `${key}.py`);
      const lang = fs.existsSync(py) ? "python" : "cpp";
      const code = fs.readFileSync(lang === "python" ? py : path.join(SOL_DIR, `${key}.cpp`), "utf8").trimEnd();
      if (!order.includes(meta.lesson)) throw new Error(`solutions/${f}: unknown lesson "${meta.lesson}"`);
      return { key, name: meta.name, url: meta.url, lesson: meta.lesson, body, code, lang, by: meta.by === "kdcp" ? "kdcp" : "topalgo" } as Solution;
    });
  return solCache;
}

function solutionKeyFor(lesson: string, url: string): string | undefined {
  return getSolutions().find((s) => s.lesson === lesson && s.url === url)?.key;
}

/** The written idea and reference code of a judge problem (judge/problems/<id>/solution.md, topalgo.cpp|py). */
export function judgeSolution(id: string) {
  const dir = path.join(process.cwd(), "judge/problems", id);
  const read = (f: string) => (fs.existsSync(path.join(dir, f)) ? fs.readFileSync(path.join(dir, f), "utf8").trimEnd() : "");
  const idea = read("solution.md");
  for (const [f, lang] of [["topalgo.cpp", "cpp"], ["topalgo.py", "python"]] as const) {
    const code = read(f);
    if (code) return { idea, code, lang, by: "topalgo" as const };
  }
  return { idea, code: read("solution.cpp"), lang: "cpp" as const, by: "kdcp" as const };
}

export function getTopic(slug: string): Topic {
  let t = cache.get(slug);
  if (!t) {
    t = parse(slug, fs.readFileSync(path.join(DIR, `${slug}.md`), "utf8"));
    cache.set(slug, t);
  }
  return t;
}


export function neighbours(slug: string) {
  const i = order.indexOf(slug);
  const at = (j: number) => (j >= 0 && j < order.length ? { slug: order[j], title: getTopic(order[j]).title } : null);
  return { prev: at(i - 1), next: at(i + 1) };
}

/* ---------- extra practice problems (judge/problems/<id>/statement.md) ---------- */

export interface Extra {
  id: string;
  title: string;
  session: number;
  /** month number when the problem comes from that month's exam */
  exam?: number;
  order: number;
  lesson: string;
  body: string;
}

const EXTRA_DIR = path.join(process.cwd(), "judge/problems");
let extrasCache: Extra[] | null = null;

export function getExtras(): Extra[] {
  if (extrasCache) return extrasCache;
  extrasCache = fs
    .readdirSync(EXTRA_DIR)
    .filter((id) => fs.existsSync(path.join(EXTRA_DIR, id, "statement.md")))
    .map((id) => {
      const raw = fs.readFileSync(path.join(EXTRA_DIR, id, "statement.md"), "utf8");
      const fm = raw.match(/^---\n([\s\S]*?)\n---\n([\s\S]*)$/);
      if (!fm) throw new Error(`${id}/statement.md: missing front matter`);
      const meta: Record<string, string> = {};
      for (const line of fm[1].split("\n")) {
        const i = line.indexOf(":");
        if (i > 0) meta[line.slice(0, i).trim()] = line.slice(i + 1).trim();
      }
      if (!order.includes(meta.lesson)) throw new Error(`${id}: unknown lesson "${meta.lesson}"`);
      return { id, title: meta.title, session: Number(meta.session), exam: meta.exam ? Number(meta.exam) : undefined, order: Number(meta.order ?? 0), lesson: meta.lesson, body: fm[2].trim() };
    })
    .sort((a, b) => a.session - b.session || a.order - b.order);
  return extrasCache;
}

// exam problems are listed on their own revision page, not under a lesson
export const extrasFor = (lesson: string) => getExtras().filter((e) => e.lesson === lesson && !e.exam);
export const examProblems = (month: number) =>
  getExtras().filter((e) => e.exam === month).sort((a, b) => a.order - b.order);
export const examMonths = () => [...new Set(getExtras().flatMap((e) => (e.exam ? [e.exam] : [])))].sort((a, b) => a - b);
