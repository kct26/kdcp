/**
 * Tiny diagram languages for lessons, rendered to inline SVG at build time.
 * Colours come from CSS classes (globals.css), so diagrams follow light/dark mode.
 *
 * ```array                       one or more rows of cells
 * index 1                        number the columns from 1 (or 0)
 * a: 3 2 5 4 5                   a row; "a:" is an optional label, "." is an empty cell
 * hl 1 3                         highlight columns 1 and 3 (0-based) in every row; "r:c" for one cell
 * hl2 4                          second highlight colour
 * dim 0                          grey out
 * ptr 1 l                        arrow under column 1 labelled l
 * range 1 3 window               bracket under columns 1..3 with a label
 * cap Some caption
 * ```
 *
 * ```tree                        (label child child ...), () is an empty slot, "a b" for spaces
 * (8 (3 (1) (6 (4) (7))) (10 () (14 (13))))
 * hl 6
 * hl2 4
 * cap ...
 * ```
 *
 * ```graph
 * node 1@0,0 2@1,1 3@2,0         id@column,row
 * edge 1-2 2>3 1-3:5             - undirected, > directed, :w weight
 * hl 1 2-3                       nodes and edges
 * hl2 3
 * cap ...
 * ```
 */

const esc = (s: string) => s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");
const textW = (s: string) => Math.max(1, [...s].length) * 8.6;

type Marks = { hl: Set<string>; hl2: Set<string>; dim: Set<string>; used: Set<string> };
const markClass = (m: Marks, ...keys: string[]) => {
  for (const k of keys) if (m.hl.has(k) || m.hl2.has(k) || m.dim.has(k)) m.used.add(k);
  return keys.some((k) => m.hl.has(k)) ? " dg-hl" : keys.some((k) => m.hl2.has(k)) ? " dg-hl2" : keys.some((k) => m.dim.has(k)) ? " dg-dim" : "";
};
/** A highlight that matches no cell, node or edge is a typo: fail the build instead of drawing nothing. */
const checkMarks = (m: Marks, kind: string) => {
  const unused = [...m.hl, ...m.hl2, ...m.dim].filter((k) => !m.used.has(k));
  if (unused.length) throw new Error(`${kind} diagram: highlight matches nothing: ${unused.join(", ")}`);
};

function parseLines(src: string) {
  const marks: Marks = { hl: new Set(), hl2: new Set(), dim: new Set(), used: new Set() };
  let cap = "";
  const rest: string[] = [];
  for (const raw of src.split("\n")) {
    const line = raw.trim();
    if (!line) continue;
    const cmd = line.split(/\s+/)[0];
    // arguments may be "quoted labels with spaces"
    const args = [...line.slice(cmd.length).matchAll(/"([^"]*)"|(\S+)/g)].map((m) => m[1] ?? m[2]);
    if (cmd === "hl" || cmd === "hl2" || cmd === "dim") args.forEach((a) => marks[cmd].add(a));
    else if (cmd === "cap") cap = line.slice(4).trim();
    else rest.push(line);
  }
  return { marks, cap, rest };
}

function svg(w: number, h: number, body: string) {
  return `<svg class="dg" viewBox="0 0 ${w} ${h}" width="${w}" height="${h}" role="img" xmlns="http://www.w3.org/2000/svg">${body}</svg>`;
}

/* ---------- array / grid ---------- */

function renderArray(src: string): { svg: string; cap: string } {
  const { marks, cap, rest } = parseLines(src);
  const rows: { label: string; cells: string[] }[] = [];
  let index: number | null = null;
  const ptrs: { col: number; label: string }[] = [];
  const ranges: { a: number; b: number; label: string }[] = [];
  for (const line of rest) {
    const [cmd, ...args] = line.split(/\s+/);
    if (cmd === "index") index = Number(args[0] ?? 0);
    else if (cmd === "ptr") ptrs.push({ col: Number(args[0]), label: args.slice(1).join(" ") });
    else if (cmd === "range") ranges.push({ a: Number(args[0]), b: Number(args[1]), label: args.slice(2).join(" ") });
    else {
      const m = line.match(/^([^\s:]+):\s*(.*)$/);
      rows.push(m ? { label: m[1], cells: m[2].split(/\s+/) } : { label: "", cells: line.split(/\s+/) });
    }
  }
  if (!rows.length) throw new Error("array diagram needs at least one row");
  const cols = Math.max(...rows.map((r) => r.cells.length));
  // rows of different lengths usually mean a typo, or a row label with a space in it ("left sums:")
  const short = rows.find((r) => r.cells.length !== cols);
  if (short) throw new Error(`array diagram: row "${short.label || short.cells.join(" ")}" has ${short.cells.length} cells, expected ${cols}`);
  const cellW = Math.max(44, ...rows.flatMap((r) => r.cells.map((c) => textW(c) + 18)));
  const cellH = 40;
  const labelW = rows.some((r) => r.label) ? Math.max(...rows.map((r) => textW(r.label))) + 16 : 0;
  const top = index !== null ? 22 : 4;
  let out = "";
  if (index !== null)
    for (let c = 0; c < cols; c++)
      out += `<text class="dg-idx" x="${labelW + c * cellW + cellW / 2}" y="${top - 8}">${index + c}</text>`;
  rows.forEach((r, ri) => {
    const y = top + ri * cellH;
    if (r.label) out += `<text class="dg-label" x="${labelW - 10}" y="${y + cellH / 2}">${esc(r.label)}</text>`;
    r.cells.forEach((v, c) => {
      const cls = markClass(marks, String(c), `${ri}:${c}`);
      const x = labelW + c * cellW;
      out += `<rect class="dg-cell${cls}" x="${x}" y="${y}" width="${cellW}" height="${cellH}"/>`;
      if (v !== ".") out += `<text class="dg-val${cls}" x="${x + cellW / 2}" y="${y + cellH / 2}">${esc(v)}</text>`;
    });
  });
  let y = top + rows.length * cellH + 6;
  // pointers: stack labels that share a column
  const byCol = new Map<number, string[]>();
  for (const p of ptrs) byCol.set(p.col, [...(byCol.get(p.col) ?? []), p.label]);
  let ptrH = 0;
  for (const [col, labels] of byCol) {
    const x = labelW + col * cellW + cellW / 2;
    out += `<path class="dg-arrow" d="M${x} ${y + 16} L${x} ${y + 2} M${x - 5} ${y + 8} L${x} ${y + 2} L${x + 5} ${y + 8}"/>`;
    out += `<text class="dg-ptr" x="${x}" y="${y + 30}">${esc(labels.join(", "))}</text>`;
    ptrH = 40;
  }
  y += ptrH;
  for (const r of ranges) {
    const x1 = labelW + r.a * cellW + 4, x2 = labelW + (r.b + 1) * cellW - 4;
    out += `<path class="dg-range" d="M${x1} ${y} L${x1} ${y + 8} L${x2} ${y + 8} L${x2} ${y}"/>`;
    out += `<text class="dg-ptr" x="${(x1 + x2) / 2}" y="${y + 24}">${esc(r.label)}</text>`;
    y += 34;
  }
  const w = labelW + cols * cellW + 2;
  checkMarks(marks, "array");
  return { svg: svg(w, y + 2, out), cap };
}

/* ---------- tree ---------- */

type TNode = { label: string; kids: (TNode | null)[]; x: number; depth: number };

function parseTree(s: string): TNode {
  let i = 0;
  const skip = () => { while (i < s.length && /\s/.test(s[i])) i++; };
  const node = (depth: number): TNode | null => {
    skip();
    if (s[i] !== "(") throw new Error(`tree diagram: expected "(" at ${i} in ${s}`);
    i++;
    skip();
    if (s[i] === ")") { i++; return null; }
    let label = "";
    if (s[i] === '"') { const j = s.indexOf('"', i + 1); label = s.slice(i + 1, j); i = j + 1; }
    else { while (i < s.length && !/[\s()]/.test(s[i])) label += s[i++]; }
    const kids: (TNode | null)[] = [];
    skip();
    while (s[i] === "(") { kids.push(node(depth + 1)); skip(); }
    if (s[i] !== ")") throw new Error(`tree diagram: expected ")" at ${i} in ${s}`);
    i++;
    return { label, kids, x: 0, depth };
  };
  const root = node(0);
  if (!root) throw new Error("tree diagram is empty");
  return root;
}

function renderTree(src: string): { svg: string; cap: string } {
  const { marks, cap, rest } = parseLines(src);
  const root = parseTree(rest.join(" "));
  let leaf = 0, maxDepth = 0, maxLabel = 1;
  // leaves take consecutive slots (an empty child takes a slot too); parents sit above their children
  const place = (n: TNode | null): number => {
    if (!n) return leaf++;
    maxDepth = Math.max(maxDepth, n.depth);
    maxLabel = Math.max(maxLabel, [...n.label].length);
    if (!n.kids.length) return (n.x = leaf++);
    const xs = n.kids.map(place);
    const real = n.kids.map((k, j) => (k ? xs[j] : null)).filter((v): v is number => v !== null);
    const all = real.length ? real : xs;
    return (n.x = (Math.min(...xs) + Math.max(...xs)) / 2 || all[0]);
  };
  place(root);
  const nodeW = Math.max(36, textW("m".repeat(Math.min(maxLabel, 14))) + 16);
  const slot = nodeW + 14, levelH = 70, pad = 6;
  const pos = (n: TNode) => [pad + n.x * slot + nodeW / 2, pad + 20 + n.depth * levelH] as const;
  let edges = "", nodes = "";
  const draw = (n: TNode) => {
    const [x, y] = pos(n);
    for (const k of n.kids) {
      if (!k) continue;
      const [kx, ky] = pos(k);
      edges += `<line class="dg-edge${markClass(marks, `${n.label}-${k.label}`)}" x1="${x}" y1="${y}" x2="${kx}" y2="${ky}"/>`;
      draw(k);
    }
    const cls = markClass(marks, n.label);
    const w = [...n.label].length <= 3 ? 36 : textW(n.label) + 16;
    nodes += w === 36
      ? `<circle class="dg-node${cls}" cx="${x}" cy="${y}" r="18"/>`
      : `<rect class="dg-node${cls}" x="${x - w / 2}" y="${y - 17}" width="${w}" height="34" rx="10"/>`;
    nodes += `<text class="dg-val${cls}" x="${x}" y="${y}">${esc(n.label)}</text>`;
  };
  draw(root);
  const w = pad * 2 + leaf * slot - 14, h = pad * 2 + 40 + maxDepth * levelH;
  checkMarks(marks, "tree");
  return { svg: svg(Math.max(w, nodeW + pad * 2), h, edges + nodes), cap };
}

/* ---------- graph ---------- */

function renderGraph(src: string): { svg: string; cap: string } {
  const { marks, cap, rest } = parseLines(src);
  const at = new Map<string, [number, number]>();
  const edges: { a: string; b: string; dir: boolean; w: string }[] = [];
  for (const line of rest) {
    const [cmd, ...args] = line.split(/\s+/);
    if (cmd === "node")
      for (const a of args) {
        const m = a.match(/^(.+)@(-?[\d.]+),(-?[\d.]+)$/);
        if (!m) throw new Error(`graph diagram: bad node "${a}" (use id@col,row)`);
        at.set(m[1], [Number(m[2]), Number(m[3])]);
      }
    else if (cmd === "edge")
      for (const a of args) {
        const m = a.match(/^([^->:]+)([->])([^:]+)(?::(.+))?$/);
        if (!m) throw new Error(`graph diagram: bad edge "${a}"`);
        edges.push({ a: m[1], b: m[3], dir: m[2] === ">", w: m[4] ?? "" });
      }
    else throw new Error(`graph diagram: unknown line "${line}"`);
  }
  const step = 92, r = 19, pad = 26;
  const p = (id: string) => {
    const c = at.get(id);
    if (!c) throw new Error(`graph diagram: unknown node "${id}"`);
    return [pad + c[0] * step + r, pad + c[1] * step + r] as const;
  };
  let out = "";
  for (const e of edges) {
    const [x1, y1] = p(e.a), [x2, y2] = p(e.b);
    const len = Math.hypot(x2 - x1, y2 - y1), ux = (x2 - x1) / len, uy = (y2 - y1) / len;
    const sx = x1 + ux * r, sy = y1 + uy * r, ex = x2 - ux * (r + (e.dir ? 2 : 0)), ey = y2 - uy * (r + (e.dir ? 2 : 0));
    const cls = markClass(marks, `${e.a}-${e.b}`, `${e.b}-${e.a}`, `${e.a}>${e.b}`);
    out += `<line class="dg-edge${cls}" x1="${sx}" y1="${sy}" x2="${ex}" y2="${ey}"/>`;
    if (e.dir) {
      const hx = ex - ux * 10, hy = ey - uy * 10;
      out += `<path class="dg-head${cls}" d="M${ex} ${ey} L${hx - uy * 5} ${hy + ux * 5} L${hx + uy * 5} ${hy - ux * 5} Z"/>`;
    }
    if (e.w) {
      const mx = (x1 + x2) / 2 - uy * 13, my = (y1 + y2) / 2 + ux * 13;
      out += `<text class="dg-weight" x="${mx}" y="${my}">${esc(e.w)}</text>`;
    }
  }
  for (const [id] of at) {
    const [x, y] = p(id);
    const cls = markClass(marks, id);
    out += `<circle class="dg-node${cls}" cx="${x}" cy="${y}" r="${r}"/><text class="dg-val${cls}" x="${x}" y="${y}">${esc(id)}</text>`;
  }
  const xs = [...at.values()].map((c) => c[0]), ys = [...at.values()].map((c) => c[1]);
  checkMarks(marks, "graph");
  return { svg: svg(pad * 2 + Math.max(...xs) * step + 2 * r, pad * 2 + Math.max(...ys) * step + 2 * r, out), cap };
}

const RENDER = { array: renderArray, tree: renderTree, graph: renderGraph } as const;
export const isDiagram = (lang: string): lang is keyof typeof RENDER => lang in RENDER;

export function renderDiagram(lang: keyof typeof RENDER, src: string, renderCaption: (s: string) => string): string {
  const { svg, cap } = RENDER[lang](src);
  return `<figure class="diagram"><div class="diagram-box">${svg}</div>${cap ? `<figcaption>${renderCaption(cap)}</figcaption>` : ""}</figure>`;
}
