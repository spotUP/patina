#!/usr/bin/env python3
"""test_theme_text_after_pens.py -- a terminal does not keep a colour of the old theme after Enter on a theme (THEME-ENTER-OLD-COLOUR).

  python3 -I tests/test_theme_text_after_pens.py

A console picks its pens when it reads the theme file, the nearest pen when the Workbench has none free. The file written before the
Workbench pens carry the new colours makes it pick from the old ones. patina/gthemes_dos.c is Amiga-only code no host binary links, so
this checks the structure: in every function that does both, the theme text goes out after the last pen change. Exit 1 otherwise."""
import pathlib, re, sys

SRC = (pathlib.Path(__file__).resolve().parents[1] / 'patina' / 'gthemes_dos.c').read_text()
SEND = r'gt_dos_term_(?:send|put)\('
PENS = r'(?:gt_dos_desk_restore|desk_preview_theme|desk_dos_flat_preview|desk_dos_apply|wb_pens_apply|ipd_recolour)\('
for name in ('gt_dos_preview_model', 'gt_dos_preview_send', 'gt_dos_apply_saved'):
    m = re.search(r'^(?:static )?\w+ %s\([^;{]*\)\n\{.*?^\}' % name, SRC, re.S | re.M)
    if not m:
        sys.exit('FAIL: gthemes_dos.c has no ' + name)
    body = re.sub(r'/\*.*?\*/', '', m.group(0), flags=re.S)
    send, pens = [x.start() for x in re.finditer(SEND, body)], [x.start() for x in re.finditer(PENS, body)]
    if not send or not pens or min(send) < max(pens):
        sys.exit('FAIL: %s hands the consoles the theme before the Workbench pens have its colours' % name)
print('PASS: the consoles get the theme after the Workbench pens')
