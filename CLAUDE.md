# Patina

Patina is a flat, modern desktop layer for AmigaOS 3.x Workbench: a commodity (`Patina`) with drawn menus (`patina-menu`), a GUI/prefs and theme server (`patina-gui`), an app index (`patina-index`), the flat gadget patch (`patina-flat`), icon tools (`patina-icons`), notifications (`amnotify`) and tiling (`AmTile`). Written in C89, cross-built with vbcc for m68k. Split out of UP-Term/vtcon on 2026-12-01 (step S6, history kept via git filter-repo); shared UP-Term sources it compiles are copied under `upcore/` (see `upcore/README.txt`). GitHub: spotUP/patina. Personal repo: act as GitHub user `spotUP`; never push or release without a separate owner go (D5). No AI attribution lines in commits. No emojis anywhere.

## Commands

- Build all Amiga programs: `~/.claude/bin/buildq --purpose "<session>: <task>" --result <scratchpad>/<task>.rc -- nice -n 19 make UPTERM_ROOT=/Users/spot/Code/UP-Term amiga` (one target: `make build/amiga/patina-gui`). UPTERM_ROOT must hold `upterm-ports` (the upkgui pin in `tools/upkgui.rev`).
- NDK: `vendor/ndk-3.2r4-Include_H` (git-ignored; locally a symlink to `/Users/spot/Code/UP-Term/vtcon/vendor/ndk-3.2r4-Include_H`), or pass `NDK=<path>`.
- Host tests: `nice -n 19 make test` (all), `make test ONLY=<case>` (one case). Run only the cases the change reaches.
- Type-check / lint: n/a (C; host build uses `-Werror -pedantic` with ASan/UBSan).
- Clean: `make clean`
- Rig tests (emulated Amiga) stay in vtcon (D6): `python3 /Users/spot/Code/UP-Term/vtcon/tools/rig/rig.py start --idle-minutes 15 --purpose "<session>: <task>"`; stop with `rig.py stop --keep`. One rig per session; rig starts never queue. Debug with wasabi first (`/Users/spot/Code/UP-Term/vtcon/build/wasabi/wasabi`).

## Freeze rule (N3)

From the S6 cut, Patina code is edited here only. `patina/`, `render/` Patina files and `patina.mk` inside vtcon are frozen; vtcon consumes Patina releases. Shared code in `upcore/` is a copy: fix it upstream in vtcon, then re-copy.

## Release flow (D7)

1. Bump `VERSION`, commit, tag `vX.Y`.
2. `make release-assets` (runs `dist-patina`, then `tools/pkgs.py ipk`): writes `build/up-patina.lha` and `build/ipk/up-patina_*.ipk`.
3. `gh release create vX.Y -R spotUP/patina --draft`; attach `build/up-patina.lha` and `build/ipk/up-patina_*.ipk` (vtcon's `patina_assets.py` fetches `up-patina*`, one .lha and one .ipk); check both are attached.
4. `gh release edit vX.Y -R spotUP/patina --draft=false --latest`.
5. vtcon pins it through `tools/patina.rev`; its release keeps serving up-patina.lha + ipk via `dist/upkg.conf`.
Each release needs its own owner go.

## Docs and ledger

- Ledger: `thoughts/spot/todos.md` (rows moved from UP-Term 2026-12-01; Patina rows naming vtcon builds, kits, rigs or DOpus stayed in /Users/spot/Code/UP-Term/thoughts/spot/todos.md, IDs listed at the top of this ledger). Tick a row with proof the moment it finishes.
- Split plan and status: `thoughts/spot/plans/2026-11-28-split-patina-repo.md`, `thoughts/spot/patina-s5-status.md`.
- Plans, research, handoffs from vtcon: `thoughts/shared/{plans,research,handoffs}/`; per-person notes and rig findings: `thoughts/spot/`; Patina sections of mixed UP-Term notes: `thoughts/spot/from-up-term-notes.md`.
- `thoughts/spot/` is git-ignored (per-person); commit shareable docs under `thoughts/shared/`.
