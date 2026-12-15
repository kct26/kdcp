"""Check every lesson in src/content/topics:

1. every ```cpp block compiles (a block without #include is wrapped in main()),
2. the lesson follows src/content/LESSON_STYLE.md (sections and their order).

Usage: python judge/check_lessons.py [slug ...]
"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOPICS = ROOT / "src/content/topics"
CXX = os.environ.get("CXX", "g++")
WRAP = "#include <bits/stdc++.h>\nusing namespace std;\nusing ll = long long;\nint main() {\n%s\n}\n"
FIRST = {"How it works", "Operations", "Steps"}
# lessons that are only problem lists
LISTS = {"midterm-practice", "final-practice"}


def blocks(text: str):
    for m in re.finditer(r"^```cpp\n(.*?)^```", text, re.S | re.M):
        yield text.count("\n", 0, m.start()) + 1, m.group(1)


def compile_block(job):
    slug, line, code = job
    src = code if "#include" in code else WRAP % code
    with tempfile.TemporaryDirectory() as d:
        f = Path(d) / "a.cpp"
        f.write_bytes(src.encode())
        r = subprocess.run([CXX, "-std=c++17", "-fsyntax-only", "-w", str(f)], capture_output=True, text=True)
    if r.returncode:
        first = next((l for l in r.stderr.splitlines() if "error" in l), r.stderr[:300])
        return f"{slug}.md:{line}: code does not compile: {first.split('a.cpp:')[-1]}"


def structure(slug: str, text: str):
    errs = []
    body = re.sub(r"^```.*?^```", "", text, flags=re.S | re.M)
    h2 = re.findall(r"^## (.+)$", body, re.M)
    if slug in LISTS:
        return [] if h2 == ["Problems"] else [f"{slug}.md: a problem-list lesson should only have ## Problems"]
    if not h2 or h2[0] not in FIRST:
        errs.append(f"{slug}.md: first section must be one of {sorted(FIRST)}, got {h2[:1]}")
    if not any(h.startswith("Example: ") for h in h2):
        errs.append(f"{slug}.md: needs at least one '## Example: <problem>' section")
    if h2[-2:] != ["Common mistakes", "Problems"]:
        errs.append(f"{slug}.md: must end with '## Common mistakes' then '## Problems', got {h2[-2:]}")
    allowed = FIRST | {"Common mistakes", "Problems"}
    for h in h2:
        if h not in allowed and not h.startswith("Example: "):
            errs.append(f"{slug}.md: unexpected section '## {h}'")
    # operations are written as code
    ops = re.search(r"^## Operations\n(.*?)(?=^## )", body, re.S | re.M)
    if ops:
        for h3 in re.findall(r"^### (.+)$", ops.group(1), re.M):
            if not h3.startswith("`"):
                errs.append(f"{slug}.md: operation heading should be code: ### `{h3}`")
    # each example has Problem and Idea
    for ex in re.findall(r"^## Example: .*?(?=^## )", body, re.S | re.M):
        if "**Problem.**" not in ex or "**Idea.**" not in ex:
            errs.append(f"{slug}.md: '{ex.splitlines()[0]}' needs **Problem.** and **Idea.**")
    for m in re.finditer(r"\*\*([^*]+)\*\*", body):
        if m.group(1).lower().startswith("complexity") and m.group(1) != "Complexity:":
            errs.append(f"{slug}.md: write complexity as **Complexity:** (found **{m.group(1)}**)")
    # same rule as src/lib/markdown.ts: no plain words inside $...$ (diagram captions included)
    prose = re.sub(r"^```.*?^```", lambda m: "\n".join(l for l in m.group(0).split("\n") if l.startswith("cap ")),
                   text, flags=re.S | re.M)
    prose = re.sub(r"`[^`\n]*`", "", prose)
    for m in re.finditer(r"\$\$(.+?)\$\$|\$([^$\n]+?)\$", prose, re.S):
        src = m.group(1) or m.group(2)
        bare = re.sub(r"\\(?:text|mathit|mathrm|operatorname|mathbf|begin|end)\{[^}]*\}", " ", src)
        word = re.search(r"[a-zA-Z]{3,}", re.sub(r"\\[a-zA-Z]+", " ", bare))
        if word:
            errs.append(f"{slug}.md: plain word '{word.group(0)}' inside math ${src}$ (use code or \\mathit)")
    return errs


def main():
    slugs = sys.argv[1:] or sorted(p.stem for p in TOPICS.glob("*.md"))
    jobs, errs = [], []
    for slug in slugs:
        text = (TOPICS / f"{slug}.md").read_text(encoding="utf-8")
        errs += structure(slug, text)
        jobs += [(slug, line, code) for line, code in blocks(text)]
    with ThreadPoolExecutor(8) as ex:
        errs += [e for e in ex.map(compile_block, jobs) if e]
    for e in errs:
        print(e)
    print(f"{len(slugs)} lessons, {len(jobs)} code blocks, {len(errs)} problems")
    sys.exit(1 if errs else 0)


if __name__ == "__main__":
    main()
