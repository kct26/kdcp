"use client";
import { useEffect, useRef } from "react";
import { EditorView, basicSetup } from "codemirror";
import { keymap } from "@codemirror/view";
import { EditorState, Prec } from "@codemirror/state";
import { indentWithTab } from "@codemirror/commands";
import { indentUnit, HighlightStyle, syntaxHighlighting } from "@codemirror/language";
import { tags as t } from "@lezer/highlight";
import { cpp } from "@codemirror/lang-cpp";

/** C++ code editor (CodeMirror 6): auto-indent, Tab / Shift+Tab, bracket closing, line numbers. */
export function CodeEditor({
  value,
  onChange,
  onSubmit,
  className = "",
}: {
  value: string;
  onChange: (v: string) => void;
  onSubmit: () => void;
  className?: string;
}) {
  const host = useRef<HTMLDivElement>(null);
  const view = useRef<EditorView | null>(null);
  const callbacks = useRef({ onChange, onSubmit });
  callbacks.current = { onChange, onSubmit };

  useEffect(() => {
    const v = new EditorView({
      parent: host.current!,
      state: EditorState.create({
        doc: value,
        extensions: [
          basicSetup,
          Prec.highest(
            keymap.of([
              { key: "Mod-Enter", run: () => (callbacks.current.onSubmit(), true) },
              indentWithTab,
            ]),
          ),
          cpp(),
          indentUnit.of("    "),
          EditorState.tabSize.of(4),
          EditorView.updateListener.of((u) => {
            if (u.docChanged) callbacks.current.onChange(u.state.doc.toString());
          }),
          EditorView.theme({
            "&": { fontSize: "14px", backgroundColor: "var(--code-bg)", color: "var(--tok-plain)", height: "100%" },
            "&.cm-focused": { outline: "none" },
            ".cm-scroller": { fontFamily: "var(--font-mono)", lineHeight: "1.65", overflow: "auto" },
            ".cm-content": { padding: "10px 0" },
            ".cm-gutters": { backgroundColor: "var(--panel)", color: "var(--line-no)", border: "none", borderRight: "1px solid var(--line)" },
            ".cm-activeLine": { backgroundColor: "var(--cm-active)" },
            ".cm-activeLineGutter": { backgroundColor: "var(--hover)", color: "var(--fg)" },
            ".cm-cursor": { borderLeftColor: "var(--fg)" },
            "&.cm-focused .cm-selectionBackground, .cm-selectionBackground, ::selection": { backgroundColor: "var(--cm-select) !important" },
            ".cm-matchingBracket": { backgroundColor: "var(--hover) !important", outline: "1px solid var(--grip)" },
          }),
          // colours come from CSS variables, so the editor follows light/dark mode
          syntaxHighlighting(
            HighlightStyle.define([
              { tag: [t.keyword, t.definitionKeyword, t.modifier, t.operatorKeyword, t.self, t.bool, t.null, t.standard(t.typeName)], color: "var(--tok-keyword)" },
              { tag: [t.controlKeyword, t.processingInstruction, t.meta], color: "var(--tok-control)" },
              { tag: [t.typeName, t.className, t.namespace], color: "var(--tok-type)" },
              { tag: [t.function(t.variableName), t.function(t.propertyName), t.macroName], color: "var(--tok-func)" },
              { tag: [t.variableName, t.propertyName], color: "var(--tok-var)" },
              { tag: [t.string, t.character, t.special(t.string)], color: "var(--tok-string)" },
              { tag: t.number, color: "var(--tok-number)" },
              { tag: [t.comment, t.lineComment, t.blockComment], color: "var(--tok-comment)" },
            ]),
          ),
        ],
      }),
    });
    view.current = v;
    return () => v.destroy();
    // the editor is created once; later value changes are synced below
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, []);

  // Apply outside changes (saved code loaded, Reset) without disturbing normal typing.
  useEffect(() => {
    const v = view.current;
    if (v && v.state.doc.toString() !== value)
      v.dispatch({ changes: { from: 0, to: v.state.doc.length, insert: value } });
  }, [value]);

  return (
    <div ref={host} aria-label="C++ source code" className={`min-h-0 overflow-hidden ${className}`} />
  );
}
