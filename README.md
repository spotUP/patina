# Patina 2.0

Patina is the look of an AmigaOS 3 desktop: flat gadgets and window frames, colour themes and icon sets. It runs on a plain Workbench and needs no other package.

The window manager that used to live here (the Super-key menu, window tiling, status bar, screen capture, app index, notifier and AmTile) moved to [Winner](https://github.com/spotUP/winner), with its user manual. Patina 2.0 keeps the look programs only.

## What it does

- **Themes.** 23 colour themes change colours, pointer, fonts and backdrop at once. The choice is kept for the next start.
- **Flat look.** Icons and window frames in a flat style, from the Phosphor and Lucide icon sets.

## Programs

- `patina-flat` applies the flat look to gadgets and window frames. `patina-flat BOOT` is what the startup sequence runs.
- `patina-icons` makes and changes the icon sets.
- `patina-gui` is the preferences and theme editor. It reads and writes `ENVARC:Patina/prefs`.

## Install

1. Download `upkg-patina.lha` from the [latest Patina release](../../releases/latest) and unpack it on the Amiga.
2. Double-click `Install` and pick a drawer (default `SYS:Flat`).

The installer copies everything into that drawer and assigns it as `Flat:`. It adds a guarded `Flat` block before `IPrefs` in `S:Startup-Sequence` (it assigns `Flat:` and starts `Flat:patina-flat BOOT`) and a `Flat-Pens` block to `S:User-Startup`.

Package manager users take the `upkg-patina` `.ipk` file instead.

## Uninstall

Double-click `Uninstall` beside `Install`. It removes the startup blocks and the files it copied, then the drawer when it is empty. Your settings in `ENVARC:Patina` and your own themes stay.

## Requirements

AmigaOS 3.0 or newer and a 68020 or better. A 68000 or 68010 is not supported.

## Themes

catppuccin, catppuccin-latte, ethereal, everforest, flexoki-light, gruvbox, hackerman, jade-horse, kanagawa, last-horizon, lumon, lupine, matte-black, miasma, nord, retro-82, ristretto, rose-pine, solitude, starship, tokyo-night, vantablack, white.

## Source

The source is in this repository, with the UP-Term files it shares copied into `upcore/`. The programs are built with vbcc and the NDK 3.2 headers; the rules are in `Makefile` and `patina.mk`. `make test` runs the host tests.

## Licence

MIT, Copyright (c) 2026 spotUP. The Phosphor icons are MIT, the Lucide icons ISC, the colour themes keep their own licences. See `LICENSES.txt` in the package.
