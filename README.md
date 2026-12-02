# Patina

Patina is the desktop layer for AmigaOS 3, made for [UP-Term](https://github.com/spotUP/vtcon). One key, the Left Amiga key (called Super), opens a menu that lists every program, setting and action on the machine.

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

1. Install the base package UP-Term 1.2 or newer: [spotUP/vtcon releases](https://github.com/spotUP/vtcon/releases/latest).
2. Download `up-patina.lha` from the [latest Patina release](../../releases/latest) and unpack it on the Amiga.
3. Double-click `Install`.

The installer copies the programs to `UP-Term:bin`, the themes and icons to `UP-Term:Patina` and the icons to `SYS:WBStartup`. It adds a guarded `Patina-Flat` block to `S:Startup-Sequence`; the block runs only while `UP-Term:bin/patina-flat` exists.

Package manager users take `up-patina_1.0_m68k-amigaos.ipk` instead.

## Uninstall

Double-click `Uninstall` beside `Install`. It quits Patina and removes the programs, the startup block and the icons. Your settings in `ENVARC:Patina` and your own themes stay.

## Requirements

- AmigaOS 3.0 or newer (m68k).
- UP-Term 1.2 or newer.

## Themes

catppuccin, catppuccin-latte, ethereal, everforest, flexoki-light, gruvbox, hackerman, jade-horse, kanagawa, last-horizon, lumon, lupine, matte-black, miasma, nord, retro-82, ristretto, rose-pine, solitude, starship, tokyo-night, vantablack, white.

## Source

Patina is built inside the UP-Term tree, in the `patina/` directory: [spotUP/UP-Term](https://github.com/spotUP/UP-Term) at tag `v1.2`. This repository holds the project page, the releases and the issues. Moving the source here is planned.

## Licence

MIT, Copyright (c) 2026 spotUP. The Phosphor icons are MIT, the Lucide icons ISC, the colour themes keep their own licences. See `LICENSES.txt` in the package.

User manual: [docs/MANUAL.md](docs/MANUAL.md)
