import katex from "katex";
import { Marked, type TokenizerAndRendererExtension } from "marked";
import { createHighlighter, type Highlighter } from "shiki";

/** Math in TeX: $x^2$ inline, and $$ … $$ on lines of their own for a centred formula.
 *  Rendered to HTML at build time by KaTeX; a mistake in the TeX fails the build. */
const tex = (src: string, displayMode: boolean) => {
  // Plain words inside math come out as squashed italic letters ("andthesumof…"):
  // words belong outside the $…$, or inside \text{…} / \mathit{…}.
  const bare = src.replace(/\\(?:text|mathit|mathrm|operatorname|mathbf|begin|end)\{[^}]*\}/g, " ").replace(/\\[a-zA-Z]+/g, " ");
  const word = bare.match(/[a-zA-Z]{3,}/);
  if (word) throw new Error(`Plain word "${word[0]}" inside math: $${src}$`);
  return katex.renderToString(src, { displayMode, throwOnError: true });
};
/** Math written without $…$ (like k_i or 2^n) would show up raw: fail the build instead. */
function checkRawMath(md: string) {
  const prose = md
    .replace(/^```[\s\S]*?^```/gm, "")
    .replace(/^\$\$\n[\s\S]*?\n\$\$/gm, "")
    .replace(/`[^`\n]*`/g, "")
    .replace(/\$[^$\n]+\$/g, "")
    .replace(/\]\([^)]*\)/g, "]");
  const raw = prose.match(/.{0,30}(?:\b[a-zA-Z]_[a-zA-Z0-9{]|\b\w\^[\w{(]).{0,30}/);
  if (raw) throw new Error(`Math outside $…$: "${raw[0]}"`);
}
const mathBlock: TokenizerAndRendererExtension = {
  name: "mathBlock",
  level: "block",
  start: (src) => src.match(/^\$\$/m)?.index,
  tokenizer(src) {
    const m = /^\$\$\n([\s\S]+?)\n\$\$(?:\n|$)/.exec(src);
    if (m) return { type: "mathBlock", raw: m[0], text: m[1].trim() };
  },
  renderer: (token) => `<div class="math-block">${tex(token.text, true)}</div>\n`,
};
const mathInline: TokenizerAndRendererExtension = {
  name: "mathInline",
  level: "inline",
  start: (src) => src.indexOf("$"),
  tokenizer(src) {
    // the punctuation right after the formula is taken along, so "." never wraps onto a line by itself
    const m = /^\$(?!\$)((?:\\.|[^\\$\n])+?)\$([.,;:!?)]*)/.exec(src);
    if (m) return { type: "mathInline", raw: m[0], text: m[1], punct: m[2] };
  },
  renderer: (token) => {
    const html = tex(token.text, false) + token.punct;
    return token.text.length <= 30 ? `<span class="nobr">${html}</span>` : html;
  },
};
/** Keep short formula and code chips on the same line as the word before them, so no line holds just a chip. */
const glueChips = (html: string) =>
  html
    .replace(/(\s)<code>([^<]{1,24})<\/code>([.,;:!?)]*)/g, (_m, _s, code, punct) => `&nbsp;<span class="nobr"><code>${code}</code>${punct}</span>`)
    .replace(/ <span class="nobr">/g, '&nbsp;<span class="nobr">');

import { isDiagram, renderDiagram } from "./diagrams";

let hl: Promise<Highlighter> | undefined;

export async function renderMarkdown(md: string): Promise<string> {
  checkRawMath(md);
  const h = await (hl ??= createHighlighter({ themes: ["github-light", "dark-plus"], langs: ["cpp", "bash", "python"] }));
  const escape = (s: string) => s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
  const marked: Marked = new Marked({
    extensions: [mathBlock, mathInline],
    renderer: {
      code({ text, lang }): string {
        // ```array / ```tree / ```graph become SVG diagrams
        if (lang && isDiagram(lang)) return renderDiagram(lang, text, (c: string): string => glueChips(marked.parseInline(c) as string));
        // Sample data blocks (```input / ```output) are shown as plain text
        if (lang === "input" || lang === "output") {
          return `<div class="sample"><div class="sample-head"><span class="sample-label">${lang === "input" ? "Input" : "Output"}</span><button type="button" class="copy" data-copy>Copy</button></div><pre class="sample-box"><code>${escape(text)}</code></pre></div>`;
        }
        const shell = lang === "bash" || lang === "sh";
        const python = lang === "python" || lang === "py";
        const html = h.codeToHtml(text, { lang: shell ? "bash" : python ? "python" : lang || "cpp", themes: { light: "github-light", dark: "dark-plus" } });
        return `<div class="code${shell ? " shell" : ""}">
  <div class="code-bar">
    <span class="code-lang">${shell ? "Terminal" : python ? "Python" : "C++"}</span>
    <button type="button" class="copy" data-copy>Copy</button>
  </div>${html}</div>`;
      },
    },
  });
  const html = glueChips(marked.parse(md) as string);
  // wrap tables so they scroll horizontally on small screens
  return html.replace(/<table>/g, '<div class="table"><table>').replace(/<\/table>/g, "</table></div>");
}
