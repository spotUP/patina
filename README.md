# Patina

Patina is the desktop layer for AmigaOS 3, made for [UP-Term](https://github.com/spotUP/UP-Term-releases). One key, the Left Amiga key (called Super), opens a menu that lists every program, setting and action on the machine.

![Patina desktop](docs/patina-desktop.png)

## What it does

- **One menu for everything.** Press Super to open it. Arrow keys and Return, or the mouse. Escape closes a level.
- **Window tiling.** Snap a window to a half or a corner of the screen, centre it, zoom it, save its position and size.
- **Themes.** 23 colour themes change colours, pointer, fonts and backdrop at once. The choice is kept for the next start.
- **Flat look.** Icons and window frames in a flat style, from the Phosphor and Lucide icon sets.
- **Screen capture.** Region, whole screen or active window, saved as IFF in `RAM:Shots` and put on the clipboard.
- **Status bar.** Clock, memory and other segments at the top of the screen, set in `ENVARC:Patina/bar.conf`.
- **App index, notifier and AmTile.**
- **Every key can be changed** in the keymap file.

![Patina menu](docs/patina-menu.png)

![Patina theme list](docs/patina-menu-themes.png)

Both lists scroll: the menu is at most 70% of the screen high, so the last row of each list shows only a part.

## Install

Patina comes in two archives. `up-flat.lha` is the flat look on its own: `patina-flat`, `patina-icons`, `patina-gui`, the colour themes and the icon sets. It needs no UP-Term and runs on a plain Workbench. `up-patina.lha` is the rest of the desktop layer (Patina, `patina-menu`, the app index, the notifier and AmTile); it needs UP-Term and Flat.

Flat only:

1. Download `up-flat.lha` from the [latest Patina release](../../releases/latest) and unpack it on the Amiga.
2. Double-click `Install` and pick a drawer (default `SYS:Flat`).

The installer copies everything into that drawer and assigns it as `Flat:`. It adds a guarded `Flat` block before `IPrefs` in `S:Startup-Sequence` (it assigns `Flat:` and starts `Flat:patina-flat BOOT`) and a `Flat-Pens` block to `S:User-Startup`.

The full desktop layer:

1. Install the base package UP-Term 1.2 or newer: [spotUP/UP-Term-releases releases](https://github.com/spotUP/UP-Term-releases/releases/latest).
2. Install `up-flat.lha` as above.
3. Download `up-patina.lha` from the same release, unpack it and double-click its `Install`.

up-patina copies its programs to `UP-Term:bin` and the icons to `SYS:WBStartup`. Over an up-patina 1.2 install, Flat's installer takes out the old `Patina-Flat` and `Patina-Pens` blocks and up-patina's installer deletes the old copies under `UP-Term:`.

Package manager users take the `up-flat` and `up-patina` `.ipk` files instead; `up-patina` depends on `up-flat`.

## Uninstall

Each archive has an `Uninstall` beside its `Install`. up-patina's quits Patina and removes its programs and icons; Flat stays. Flat's removes its startup blocks and the files it copied, then its drawer when it is empty. Your settings in `ENVARC:Patina` and your own themes stay.

## Requirements

- AmigaOS 3.0 or newer and a 68020 or better. A 68000 or 68010 is not supported.
- Flat: nothing else.
- up-patina: UP-Term 1.2 or newer and Flat.

## Themes

catppuccin, catppuccin-latte, ethereal, everforest, flexoki-light, gruvbox, hackerman, jade-horse, kanagawa, last-horizon, lumon, lupine, matte-black, miasma, nord, retro-82, ristretto, rose-pine, solitude, starship, tokyo-night, vantablack, white.

## Source

The source is in this repository, with the UP-Term files it shares copied into `upcore/`. The programs are built with vbcc and the NDK 3.2 headers; the rules are in `Makefile` and `patina.mk`. `make test` runs the host tests.

## Licence

MIT, Copyright (c) 2026 spotUP. The Phosphor icons are MIT, the Lucide icons ISC, the colour themes keep their own licences. See `LICENSES.txt` in the package.

The window manager and its user manual moved to the dovetail repository.
