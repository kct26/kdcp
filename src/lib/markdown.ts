import katex from "katex";
import { Marked, type TokenizerAndRendererExtension } from "marked";
import { createHighlighter, type Highlighter } from "shiki";

/** Math in TeX: $x^2$ inline, and $$ … $$ on lines of their own for a centred formula.
 *  Rendered to HTML at build time by KaTeX; a mistake in the TeX fails the build. */
const tex = (src: string, displayMode: boolean) => katex.renderToString(src, { displayMode, throwOnError: true });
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
    const m = /^\$(?!\$)((?:\\.|[^\\$\n])+?)\$/.exec(src);
    if (m) return { type: "mathInline", raw: m[0], text: m[1] };
  },
  renderer: (token) => tex(token.text, false),
};

/** Colours of the Kattis code editor (Ace "Tomorrow Night"). */
let hl: Promise<Highlighter> | undefined;

export async function renderMarkdown(md: string): Promise<string> {
  const h = await (hl ??= createHighlighter({ themes: ["github-light"], langs: ["cpp", "bash"] }));
  const escape = (s: string) => s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
  const marked = new Marked({
    extensions: [mathBlock, mathInline],
    renderer: {
      code({ text, lang }) {
        // Sample data blocks (```input / ```output) are shown as plain text
        if (lang === "input" || lang === "output") {
          return `<p class="sample-label">${lang === "input" ? "Input" : "Output"}</p><pre class="sample-box"><code>${escape(text)}</code></pre>`;
        }
        const shell = lang === "bash" || lang === "sh";
        const html = h.codeToHtml(text, { lang: shell ? "bash" : lang || "cpp", theme: "github-light" });
        return `<div class="code${shell ? " shell" : ""}">
  <div class="code-bar">
    <span class="code-lang">${shell ? "Terminal" : "C++"}</span>
    <button type="button" class="copy" data-copy>Copy</button>
  </div>${html}</div>`;
      },
    },
  });
  const html = marked.parse(md) as string;
  // wrap tables so they scroll horizontally on small screens
  return html.replace(/<table>/g, '<div class="table"><table>').replace(/<\/table>/g, "</table></div>");
}
