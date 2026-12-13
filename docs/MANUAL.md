# Patina 1.6 User Manual

Patina is the Workbench desktop layer for [UP-Term](https://github.com/spotUP/vtcon) on AmigaOS 3. It puts the whole machine under one key, the Left Amiga key, which Patina calls Super. One menu lists every program, setting and action. Patina also tiles windows, changes colour themes for the whole desktop, draws a status bar and takes screenshots.

Patina 1.6 needs UP-Term 1.2 or newer, up-flat, AmigaOS 3.0 or newer and a 68020 or better. Without Patina, UP-Term boots and works as before.

![The Patina desktop in a true colour theme](release-1.2/rtg-theme-tokyo-night.png)

## Contents

1. What's new in 1.6
2. What's new in 1.5
3. Install
4. Uninstall
5. The menu
6. Keys and the keymap file
7. Windows and tiling
8. Themes
9. Screens: RTG and AGA
10. The status bar
11. Screen capture
12. Notices
13. The app index
14. Icons
15. Settings
16. Welcome window and Help
17. Directory Opus
18. ARexx
19. Known issues
20. Licence

## What's new in 1.6

- In the Theme Editor, **Open Other** now lists Patina's installed themes (`Flat:Themes`, the shipped themes and `ENVARC:Patina/themes`). Before, it listed UP-Term terminal themes, so no Patina theme could be opened.
- **Save As** with no theme open now says `no theme is open: use Open or Open Other first` instead of doing nothing.

## What's new in 1.5

- On a 68000 or 68010, Patina and patina-flat print `needs a 68020 or better` and stop, instead of crashing.
- The uninstallers of up-patina and up-flat wait for Patina and patina-flat to quit.

## What's new since 1.2

- The flat look (flat window frames and gadgets), the themes, the icon sets and the settings program patina-gui are in their own package, up-flat. up-patina needs it. up-flat also works alone, without UP-Term.
- The menu hotkey finds patina-gui in the `Flat:` drawer.
- No `Please insert volume Flat` requester when `Flat:` is not assigned.
- A theme applied while Patina is not running takes effect at once.

## Install

1. Install UP-Term 1.2 or newer first: [spotUP/vtcon releases](https://github.com/spotUP/vtcon/releases/latest).
2. Download `up-flat.lha` and `up-patina.lha` from the [Patina releases](https://github.com/spotUP/patina/releases/latest) and unpack both on the Amiga.
3. Double-click `Install` in up-flat and pick a drawer (default `SYS:Flat`).
4. Double-click `Install` in up-patina.

The up-flat installer copies patina-flat, patina-icons, patina-gui, the colour themes and the icon sets to its drawer, and assigns that drawer as `Flat:`.

The up-patina installer copies:

- the programs (Patina, patina-menu, patina-index, amnotify, AmTile) to `UP-Term:bin`;
- the start-up icons for Patina and the app index to `SYS:WBStartup`;
- a default `bar.conf` to `ENVARC:Patina`, but only if you have none yet.

Patina starts at the next boot. Reboot once after installing. Package manager users take the up-flat and up-patina `.ipk` files instead.

## Uninstall

Each archive has an `Uninstall` beside its `Install`.

- up-patina's quits Patina and removes its programs, start-up entries and icons. Flat stays.
- up-flat's removes its startup blocks and the files it copied, then its drawer when it is empty.

Your settings in `ENVARC:Patina` (including `bar.conf`) and your own themes stay.

## The menu

Press **Super+Space** to open the menu. It lists every program, setting and action on the machine, in groups.

- Arrow keys move, Return opens or runs, Escape closes one level.
- The mouse works the same way.
- Type to filter the list in the text menu.
- **Super+Shift+Space** opens the Apps list directly.
- **Super+K** shows every key binding.
- Both lists scroll. The menu is at most 70 percent of the screen high, so the last row may show only in part.

Main groups include Style (themes, fonts, window size, preferences), Settings, Apps, System (Super+Esc opens it directly, with Safe to switch off), Window and Capture actions.

Menu styles (Settings, Patina page, Menu mode):

| Mode | What it looks like |
| --- | --- |
| Drawn | A borderless window with an icon before each row (default). |
| Text | The terminal-style menu. |
| Minimal | Plain text rows, no border, no icons, two colours. |

Menu in terminal chooses Text or Graphical when the menu opens over an UP-Term window. On a full screen it is always Text. App icons can be Generic (drawn glyphs), Amiga (the `.info` icons of apps and games) or None. Menu font picks the font of the menu.

![The Patina menu](release-1.2/rtg-menu.png)

![The menu in text mode on an AGA screen](release-1.2/aga16-menu.png)

## Keys and the keymap file

Every key is one line in `ENVARC:up-term/keymap`. A line reads:

    super+t = tab:new ; New tab | window

That is: the key, the action, the label the viewer shows, and its category. Patina takes only the keys in the file. Every other Left Amiga key goes to the program as before. Super+M, Super+N and Super plus the mouse are never bound, and a press with Right Amiga down is never taken, so the reset keys stay safe.

Put your own lines in `ENVARC:up-term/keymap.user`. A line there replaces the shipped line for the same key, and `super+t = none` removes one. An Install replaces the shipped keymap (the old file is saved as `keymap.bak`) but never your `keymap.user`. After an edit, copy it to `ENV:up-term/keymap.user`, reboot, or run the ARexx command RELOAD.

Actions: `menu:id`, `viewer`, `tab:new`, `tab:close`, `tab:next`, `tab:prev`, `tab:goto N`, `menuid:NAME`, `slash:/command`, `run:command`, `open:uterm`, `rexx:script`, `cap:kind` and `win:verb [argument]`.

Common keys:

| Key | Action |
| --- | --- |
| Super+Space | Menu |
| Super+Shift+Space | Apps |
| Super+K | List every key |
| Super+T / Super+W | New tab / close tab |
| Super+1 to 9 | Go to tab |
| Super+comma, Super+period | Previous, next tab |
| Super+Q | Close window |
| Super+Help | Screenshot of a region |
| Super+B | Status bar on or off |
| Super+Shift+Slash | Patina Help |
| Super+Ctrl+Shift+Q | Quit Patina |

To pause Patina without quitting, open Exchange and Disable PATINA. Every Left Amiga key then behaves as before.

![The key list](release-1.2/rtg-keys.png)

## Windows and tiling

Patina places windows of any program, not only UP-Term.

**Snapping and moving**

- Super+Ctrl+Shift+Left, Right, Up, Down: snap the window to a half of the screen.
- Super+Ctrl+Shift+1, 2, 3, 4: snap to top left, top right, bottom left, bottom right.
- Super+Ctrl+Shift+C: centre.
- Super+Shift+arrow: move the window. Super+Ctrl+arrow: make it narrower, wider, shorter or taller.
- Super+arrow: move focus to the neighbouring window.
- Super+O brings a window to the front, Super+Ctrl+O sends it back, Super+Z zooms or restores, Super+Ctrl+F gives full width.
- Super+Ctrl+S saves the window position and size, Super+Ctrl+R restores them.
- Super+Ctrl+Tab and Super+Ctrl+Shift+Tab cycle windows. Super+Tab switches screens. Super+Ctrl+B hides or shows the title bar.

**Automatic tiling with AmTile**

AmTile arranges the windows of a screen by itself and keeps them arranged as windows open and close. Super+Ctrl+T turns it on and off. The state is remembered for the next start.

- Layouts: dwindle (default), master-stack, mirrored master-stack, columns, rows, grid and monocle. Super+Ctrl+1 to 7 pick one, Super+Ctrl+L goes to the next.
- Super+Ctrl+minus and plus change the master width (default 55 percent, limits 20 to 80).
- Super+Ctrl+J and K change the number of master windows.
- Super+Ctrl+Return promotes the focused window to master. Super+Ctrl+comma and period cycle through tiled windows.
- Super+Ctrl+Shift+T floats the focused window or puts it back in the tiling. Floating windows are left alone.
- Super+Ctrl+Shift+H, J, K, L swap the focused window with its neighbour.
- The gap between tiles defaults to 4 pixels (`tile-gap` in `ENVARC:Patina/prefs`).
- Windows without a resizable border, backdrop windows and the Patina menu are never tiled. A file of patterns can exclude other windows by title.

AmTile also takes commands in a Shell: `AmTile TOGGLE`, `AmTile LAYOUT grid`, `AmTile RATIO +5`, `AmTile STATUS` and others.

![Windows tiled in the dwindle layout](release-1.2/rtg-tiling.png)

![Tiling on a 16-colour AGA screen](release-1.2/aga16-tiling.png)

## Themes

A theme changes colours, pointer, fonts and backdrop of the whole desktop at once. The change applies immediately and is kept for the next start. Choose it with **Style > Patina theme** in the menu.

Patina 1.6 ships 23 themes:

catppuccin, catppuccin-latte, ethereal, everforest, flexoki-light, gruvbox, hackerman, jade-horse, kanagawa, last-horizon, lumon, lupine, matte-black, miasma, nord, retro-82, ristretto, rose-pine, solitude, starship, tokyo-night, vantablack and white.

Notes:

- The default theme of the drawn menu is tokyo-night.
- The menu theme can also be set in UP-Term Prefs on the Patina page (Menu theme). It applies the next time the menu opens.
- The terminal's own colours are separate: Super+Shift+T opens the terminal theme list.
- Your own themes: copy an Omarchy `colors.toml` (keys accent, background, foreground, dark_foreground, optional `mode = "light"`) into `ENVARC:Patina/themes` under the new name, for example `mine.theme`. A file with the same name as a shipped theme wins. A theme that cannot be read falls back to tokyo-night.
- Finer control: the keys `desktop-theme`, `desktop-palette`, `desktop-backdrop`, `desktop-pointer`, `desktop-labels` and `screen-themes` in `ENVARC:Patina/prefs` switch single parts of the theme (palette, backdrop, pointer, icon labels, per-screen themes) on or off.

![Theme list in the menu](release-1.2/rtg-themes.png)

![Tokyo Night on a true colour screen](release-1.2/rtg-theme-tokyo-night.png)

![Nord on a true colour screen](release-1.2/rtg-theme-nord.png)

![Gruvbox on a true colour screen](release-1.2/rtg-theme-gruvbox.png)

![Catppuccin Latte, a light theme](release-1.2/rtg-theme-catppuccin-latte.png)

## Screens: RTG and AGA

Patina works on graphics card (RTG) screens and on native AGA screens, but the number of colours decides how a theme can look.

**RTG, true colour.** Every theme shows its exact colours. Text is smoothed (anti-aliased).

**AGA, 256 colours.** The theme palette is fitted into the available pens. Colours are close, not exact. Text is smoothed.

**AGA, 16 colours and 8 colours.** The theme is reduced to the few pens the screen has, so several theme colours may share a pen and some themes look alike. Text is not smoothed: on 8 and 16 colours smoothing turns off, and it is on from 32 colours. Pick a theme with strong contrast on these screens (for example vantablack, white or hackerman).

Black screen border: on native screens the area outside the picture is black instead of colour 0 (setting `border-blank`, default on).

![RTG, Tokyo Night](release-1.2/rtg-theme-tokyo-night.png)

![AGA 256 colours](release-1.2/aga256-desktop.png)

![AGA 16 colours, Nord](release-1.2/aga16-theme-nord.png)

![AGA 16 colours, white](release-1.2/aga16-theme-white.png)

![AGA 8 colours](release-1.2/aga8-desktop.png)

![AGA 8 colours, hackerman](release-1.2/aga8-theme-hackerman.png)

## The status bar

A bar along the top of the front screen. Super+B turns it on and off.

Segments, with what they show and do:

| Segment | Place | Shows | Click |
| --- | --- | --- | --- |
| screens | left | one entry per public screen | brings that screen to the front |
| clock | centre | the time | flips to the date and back |
| tray | right | one entry per `run` row of `bar.conf` | starts its command |
| cpu | right | CPU load in percent | nothing |
| network | right | emulated, none, or the first interface up or down | nothing |
| ram | right | free chip and fast memory | nothing |
| agents | right | the Agents panel | opens the panel; right click starts an agent |
| system | right | the System panel | opens the panel |

On a narrow bar the right group gives way in this order: network, CPU, RAM, Agents, then all tray entries. System and the clock never drop. Extra screens fold into a `+N` marker. No two segments overlap at any width.

Settings are in `ENVARC:Patina/bar.conf`. A copy in `ENV:Patina/bar.conf` is read first. One row a line, `;` or `#` starts a comment, a bad row is ignored:

    start on
    clock %a %H:%M
    clockalt %a %d %b %Y
    left screens
    right system tray
    segment cpu off
    run Shell NewShell

- `start on|off`: bar at start.
- `clock` and `clockalt`: clock text. Codes: %a day name, %d day, %b month, %Y year, %H hour, %M minute, %% a percent sign.
- `left`, `centre`, `right`: order of that group.
- `segment NAME on|off`: show or hide one segment.
- `run LABEL COMMAND`: a tray entry (up to 8; label up to 15 characters).

The installer never overwrites an existing `bar.conf`.

![The status bar](release-1.2/rtg-statusbar.png)

![The status bar on an AGA screen](release-1.2/aga16-statusbar.png)

## Screen capture

| Key | Captures |
| --- | --- |
| Super+Help | a region you drag |
| Super+Shift+Help | the whole screen |
| Super+Ctrl+Help | the active window |

The picture is saved as an IFF file in `RAM:Shots` (change with `shot-dir` in `ENVARC:Patina/prefs`) and is also put on the clipboard.

![Region capture](release-1.2/rtg-capture.png)

## Notices

A notice is a short message that a script or program sends to Patina. Patina 1.6 queues notices but does not draw them yet. On-screen notices come in a later version.

To queue one from a script:

    amnotify -t 3 Done "build ok"

The title is required, the body is optional, `-t` is the time in seconds (0 to 3600; 0 stays until dismissed). Return code 0 means queued, 5 means Patina is not running, 10 means bad arguments.

Safe to switch off (System menu, or Super+Esc) writes every disk volume out without restarting.

## The app index

`patina-index` scans every hard disk volume for icons and builds the list that fills the Apps menu: a tool icon is an app, a project icon whose default tool is WHDLoad is a game. It starts at boot from `SYS:WBStartup` at low priority, and writes `ENVARC:Patina/apps`. Patina itself never scans.

- Network volumes are left out unless you list their names in `patina-index-volumes`.
- `patina-index-skip` leaves drawers out (comma separated path prefixes).
- `patina-music-drawers`, `patina-demo-drawers` and `patina-hide-drawers` add drawers to the Music and Demos lists or hide drawers (Settings, Patina page).
- Ctrl-C stops a scan in a Shell.

![Apps menu](release-1.2/rtg-apps.png)

## Icons

Menu rows and Workbench use the Phosphor and Lucide icon sets, shipped with up-flat. Phosphor is MIT, Lucide is ISC; licences are in `LICENSES.txt`.

`patina-icons` changes the Workbench default icons (disk, drawer, tool, project, trash can, RAM disk):

- `patina-icons APPLY` puts the new icon images over the default icons. Your originals are saved in `SYS:Storage/Icons/Patina`.
- `patina-icons RESTORE` puts the originals back byte for byte.
- `patina-icons STATUS` shows what the last run did.

Icon style is Filled (solid) or Outline (thin lines).

![Workbench with Patina icons](release-1.2/rtg-icons.png)

![Icons on a 16-colour screen](release-1.2/aga16-icons.png)

## Settings

Patina settings are in UP-Term Prefs, Patina page (menu: Settings, or Super+P). They are stored in `ENVARC:Patina/prefs`:

| Setting | Meaning |
| --- | --- |
| Music, Demo, Hidden drawers | extra and hidden drawers in menu lists |
| App icons | Generic, Amiga or None |
| Menu mode | Drawn, Text or Minimal |
| Menu in terminal | Text or Graphical over a terminal window |
| Menu theme | colours of the drawn menu |
| Menu font | font of the menu |

Hidden keys, edited by hand in the file: `tile-gap`, `tile-layout`, `tile-ratio`, `tile-nmaster`, `shot-dir`, `ai-agent`, `patina-index-skip`, `patina-index-volumes` and the `desktop-*` keys.

![Prefs, Patina page](release-1.2/rtg-settings.png)

![Prefs on a 16-colour screen](release-1.2/aga16-settings.png)

## Welcome window and Help

At the first start a welcome window explains the main keys. Tick "Don't show this again" to stop it. To see it again, delete the `welcome-shown` line from `ENVARC:Patina/prefs`, or run `patina-gui welcome`. The Help view opens with Super+Shift+Slash, the Help row of the menu, or `patina-gui help`. `man patina` shows the full manual page.

![Welcome window](release-1.2/rtg-welcome.png)

## Directory Opus

When Directory Opus 5 runs, the DOpus group of the menu works and three keys drive it: Super+Shift+D opens a new lister, Super+Shift+O opens a lister at the current folder, Super+D brings Directory Opus to the front. Without Directory Opus these keys do nothing. Install it with `upkg install dopus`.

## ARexx

Port PATINA: STATUS, RELOAD, RUN n, SHOW, QUIT, BAR (STATUS, ON, OFF, TOGGLE, TEXT, PENS), NOTES.
Port PATINA.NOTIFY: NOTIFY title|body|seconds, COUNT, CLEAR.
Port AMTILE: see the AmTile commands above.

    rx "address PATINA RELOAD"

## Known issues

- Patina repaints its theme colours over a palette set in Palette preferences. To keep a palette of your own, turn off the `desktop-palette` key (set it to `off` in `ENVARC:Patina/prefs`).
- On 8-colour and 16-colour screens several theme colours share a pen, so some themes look alike.

## Licence

MIT, Copyright (c) 2026 spotUP. Phosphor icons MIT, Lucide icons ISC; colour themes keep their own licences (see `LICENSES.txt`).
