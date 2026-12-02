#!/bin/bash
# Render docs/MANUAL.md to a PDF. Usage: build-manual-pdf.sh [version] [outdir]
# (defaults: 1.2, docs/). Prints the PDF path.
# Re-run after retaking shots; images are read from disk as-is. Missing images are skipped with a warning.
set -euo pipefail
DOCS="$(cd "$(dirname "$0")" && pwd)"
VER="${1:-1.2}"
OUT="${2:-$DOCS}"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT   # the HTML step stays out of the repo
PY=/opt/homebrew/bin/python3.11   # the python with the markdown module (weasyprint's own)
mkdir -p "$OUT"
"$PY" - "$DOCS" "$VER" "$TMP/manual.html" <<'PYEOF'
import sys, re, html, pathlib, markdown
docs, ver, out = pathlib.Path(sys.argv[1]), sys.argv[2], sys.argv[3]
md = (docs / "MANUAL.md").read_text()
md = re.sub(r"^# .*\n", "", md, count=1)                        # title page replaces H1
md = re.sub(r"^## Contents\n.*?(?=^## )", "", md, flags=re.S | re.M)  # generated TOC replaces it
body = markdown.markdown(md, extensions=["tables", "toc", "sane_lists"])
missing = []
def fig(m):
    alt, src = m.group(1), m.group(2)
    if not (docs / src).is_file():
        missing.append(src); return ""
    return f'<figure><img src="{html.escape((docs / src).as_uri())}" alt="{alt}"><figcaption>{alt}</figcaption></figure>'
body = re.sub(r'<p><img alt="([^"]*)" src="([^"]*)"\s*/?></p>', fig, body)
heads = re.findall(r'<h2 id="([^"]+)">(.*?)</h2>', body)
toc = "".join(f'<li><a href="#{i}">{t}</a></li>' for i, t in heads)
doc = (f'<!DOCTYPE html><html><head><meta charset="utf-8"><title>Patina {ver} Manual</title>'
       f'<link rel="stylesheet" href="{(docs / "manual.css").as_uri()}"></head><body>'
       f'<section class="title" data-ver="{ver}"><h1>Patina</h1><p>User Manual, version {ver}</p></section>'
       f'<section class="toc"><h2>Contents</h2><ol>{toc}</ol></section>{body}</body></html>')
pathlib.Path(out).write_text(doc)
for s in missing: print("WARNING: image missing, skipped:", s, file=sys.stderr)
PYEOF
weasyprint -q "$TMP/manual.html" "$OUT/Patina-$VER-Manual.pdf"
echo "$OUT/Patina-$VER-Manual.pdf"
