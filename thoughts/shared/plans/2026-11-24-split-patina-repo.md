---
date: 2026-11-24
session: up-term-4c
ledger: thoughts/spot/todos.md SPLIT-PATINA-REPO (line 688)
status: step 1 plan (read-only); owner decisions D1-D16 pending
source: Opus plan agent aa731960, read-only, 25 tool calls
---

# Split Patina into its own repository (SPLIT-PATINA-REPO)

Owner 2026-11-22: "Split into two repos now". Nothing has changed yet.
Tracked file count under patina/ is 178 (the ledger row said 199).

## 1. Dependency map (vtcon HEAD 90dab826)

### 1.1 Patina needs vtcon (build side)
- Headers: 43 distinct vtcon headers. Include lines: config/ 60, render/ 58, handler/ 31, tty/ 8, prefs/ 7, claude/ 3, install/ 1. Counted with `git grep '#include "../' -- patina`. Most used: config/amconf_dos.h (16), render/gthemes_core.h (12), config/amconf_core.h (9), tty/qmark.h (8), render/iconpen_core.h, render/desk_core.h, config/win_core.h, config/keymap.h (7 each).
- Linked sources: 40 vtcon .c files go into the 8 patina programs (Patina, patina-menu, patina-gui, patina-index, patina-flat, patina-icons, amnotify, AmTile). Counted from PATINA_*_SRC, AMTILE_SRC and PATINA_LEAF_DEPS in the Makefile (lines 1139-1332).
  - claude/util.c
  - config/: amconf_core, amconf_dos, amconf_keys, cxdesc, keymap, keymap_load, upconf, upconf_rows, win_core
  - handler/: be32, clip, clipfmt, frontscr, kcmode, keymap_act, pubscr, pubscr_core, slash, upactive, upmru, upreq
  - install/hardvol.c
  - prefs/: prefs_asl, prefs_core, prefs_dos, settings_def
  - render/: aa_ink, desk_core, emoji, flat_core, fontpair, gthemes_core, gthemes_scan_dos, iconpen_core, otag, outline, pens_amiga, ttf, unifont
- Generated inputs in $(BUILD)/amiga:
  - From vtcon tools: $(KEYMAP_DEFAULT_INC) and the version header.
  - From patina tools: $(AMHELP_INC) (tools/gen_patina_help.py), the menu icon page (tools/gen_menu_icons.py, which uses tools/gen_emoji.py), LUCIDE_DAT and OUTLINE_DAT (tools/gen_lucide_icons.py), JetBrains Mono (tools/gen_jbmono.py).
- Makefile variables used by the patina programs:
  - VC, VTCON_NETINCLUDE, UPTERM_ROOT, UPTERM_PORTS, MAIN_CHECKOUT.
  - UPKGUI_REV, UPKGUI_HOME, UPKGUI_SYS. patina-menu links libupkgui, libncursesw and libixcompat.
  - PATINA_LEAF_DEPS, PATINA_NOBREAK, CHKABORT_PROGRAMS, STKPROBE_SRC, STKPROBE_FLAGS, FLAT_BUDGET_ASM.
  - LHA, ADDON_STAGE, pkg, KIT_patina, LAUNCHER.
- libupkgui comes from upterm-ports at the commit in tools/upkgui.rev (f91ec286). Its sysroot is built once per revision in build/upkgui/<rev> of the main checkout. Patina needs the same mechanism.

### 1.2 vtcon needs patina
- patina/nobreak.c ($(PATINA_NOBREAK)) is linked into 9 vtcon programs: upprefs, upgetty, top, allocwatch, patchcon, lvoprobe, frameprobe, sizewatch, gadprobe. See CHKABORT_PROGRAMS and tests/test_nobreak.py.
- Probes that link patina sources: shotprobe, jobprobe, rexxbound, wbrun, scrprobe. tests/amiga/iconpens.c and wincensus.c include patina headers.
- Host tests:
  - VTTEST_HOST_SRC (Makefile:464) links about 45 patina/*_core.c files into the one vttest_host binary. Suites are registered in tests/test_main.c.
  - 34 tests/test_*.c include patina headers. 5 of them are vtcon tests that also check patina: test_keymap.c (9 patina headers), test_gthemes.c (5), test_amconf.c, test_settings_def.c, test_flat_core.c (1 each).
  - 34 Python tests read patina/ paths. Many are in TEST_PY_ONLY (Makefile 240-358).
- Kit and dist:
  - dist-patina (Makefile 2249) stages up-patina.
  - dist-index needs dist-patina. dist-check needs every patina binary, flat-budget and tests/test_patina_docs.py.
  - `amiga:` builds the patina programs, and dist-base needs `amiga`.
  - dist/packages.txt line 55: `patina up-patina 1.0 1.2 - UP-Term:pkg/up-patina <13 Files paths> vtcon UP-Term:bin/Patina`. Consumes is `vtcon` today.
  - tools/pkgs.py lines 158 and 166.
  - dist/addons/patina/: install.dos, Install.installer, LICENSES.txt, parts.txt, README.txt, uninstall-body.dos.
  - The base dist/install.dos has 16 patina lines: the icon.library.patina-backup copy, the `;BEGIN UP-Term Patina-Flat` Startup-Sequence block, the leg W strip of old User-Startup blocks, and JetBrains Mono (the Patina menu font, installed by the base).
  - dist-base removes man/patina.1 from the base by hand.
- Patina-only data: dist/Patina, patina-themes, patina.help, bar.conf, instssblock.sh, lucide, lucide-icons, lucide-icons-outline, phosphor, menu-icons; man/patina.1. dist/dopus-toolbar* still to check.
- Patina-only tools: gen_patina_help.py, gen_patina_themes.py, gen_lucide_icons.py, preview_lucide_icons.py, gen_menu_icons.py, tools/test_rig_patina_conf.py. Owner of gen_dopus_* still to check.
- Shared tools that stay in vtcon and that patina calls: mkkit.py, mkicon.py, pkgs.py, mkversions.sh, gen_emoji.py, gen_jbmono.py, ilbm_decode.py.

### 1.3 handler.flags
Makefile 1908-1917 writes `DEBUG SERIAL PROF CPU DIRECT BUILD=$(GITREV)` and forces the vtcon-handler relink. Patina is not an input, so nothing changes. Patina binaries must stamp patina's own GITREV (check the $VER strings at S7).

### 1.4 desk_dos and uterm_dos
- patina/desk_dos.c (2315 lines) uses render/desk_core.c, render/flat_shared.h, render/iconpen_core.h, config/win_core.h, config/amconf_dos.h.
- upprefs (vtcon) links the same cores (desk_core, flat_core, iconpen_core, gthemes_core) to edit Patina settings. These cores are shared and must stay in one place (D13).
- patina/uterm_dos.c (72 lines) includes handler/tabprog.h and config/upassign.h. A Patina window runs exactly what a handler tab of the same kind runs. Guard: tests/test_uterm_wiring.py.
- Runtime contracts between the repos: KA_PATINA, KA_GUI, KA_BAR and others in handler/keymap_act.c; ENV:up-term/theme-active, read by handler/vtcon_handler.c; ARexx port names; the DOpus port check in handler/upactive.c.
- No vtcon header includes a patina header, so the dependency is one-way at build level.

### 1.5 Rig
- 36 tools/rig/patina_* files (including patina_geom.c and patina_tile_boxes.c), plus 19 more rig files that mention patina.
- Patina rig scripts import the shared modules ami, condev_rig, paths, verdicts, stage_rig and tabstate. sys.path is the script's own folder.
- rig.py install and start stage the patina binaries and themes from vtcon's build/ (tests/test_rig_themes_live.py, tools/test_rig_patina_conf.py).
- tools/rig/rig.py had an uncommitted change on 2026-11-24.

### 1.6 CI
vtcon has one workflow, .github/workflows/nas-image.yml (Docker image). No CI runs `make test` today. Patina CI is new work.

### 1.7 History
patina/ was created by 7d6bdb09 "Rename Amarchy to Patina" (2026-11-13). amarchy/ began at 392541d5 (2026-10-22) and has 685 commits. patina/ has 143 more.

## 2. New repo layout (D14)

Sibling checkout /Users/spot/Code/UP-Term/patina. It keeps vtcon's paths, so history reads the same and no moved file needs a path edit.

```
patina/            the 178 sources (history also holds amarchy/)
tests/             patina host tests (test_*.c, test_*.py), test_main_patina.c, tests/amiga/ patina probes
tools/rig/         patina_*.py, patina_geom.c, patina_tile_boxes.c
tools/             gen_patina_help.py, gen_patina_themes.py, gen_lucide_icons.py, preview_lucide_icons.py, gen_menu_icons.py
dist/              Patina/, patina-themes/, patina.help, bar.conf, instssblock.sh, lucide*/, phosphor/, menu-icons, addons/patina/
man/patina.1
Makefile           from vtcon's patina.mk (S5); `include $(VTCON)/vtcon.mk`
VERSION            patina's own <major>.<minor>
tools/vtcon.rev    vtcon commit for patina CI and standalone builds
tools/upkgui.rev   copy of vtcon's, or read $(VTCON)/tools/upkgui.rev
.github/workflows/test.yml
README.md, LICENSE
```

## 3. History: git filter-repo (D3)

Run on a fresh `git clone --no-local` of vtcon:

```
git filter-repo --paths-from-file patina-paths.txt
```

The path list holds `patina/`, `amarchy/` and every file in section 2.
- Not subtree: `git subtree split` follows one prefix. It loses the 685 amarchy/ commits and cannot carry tests/, tools/rig/ and dist/ files.
- filter-repo keeps every commit that touched those paths, with authors and dates. Installed at /opt/homebrew/bin/git-filter-repo.
- No --path-rename. Rename commit 7d6bdb09 stays a real commit, and `git log --follow` crosses it.
- vtcon history is not rewritten (D4).

## 4. How vtcon uses patina after the split (D1)

Recommended: a pinned revision, modelled on upkgui.rev.
- vtcon/tools/patina.rev holds a patina commit. A new `patina` target:
  1. `git -C $(UPTERM_ROOT)/patina archive $(PATINA_REV)` into $(MAIN_CHECKOUT)/build/patina/<rev>/src. Shared by every worktree; a stamp marks it built, as upkgui does.
  2. `$(MAKE) -C that VTCON=$(CURDIR) BUILD=... dist-patina`.
  3. Copy the up-patina archive and its staged tree into $(BUILD)/dist, where dist-index and dist-ipk already look.
- Standalone patina (developers, CI): `VTCON ?= $(UPTERM_ROOT)/vtcon`. CI checks out vtcon at tools/vtcon.rev. When vtcon drives the build it passes VTCON=$(CURDIR), so the two pins never loop.
- Not a submodule: many worktrees and parallel agents; submodules break `git worktree` habits and the worktree-ready flow. The upkgui.rev pattern already exists and is tested.
- Not a release artifact: `make dist` would download, and each change to the 40 shared sources would need a patina release before vtcon could test it. Possible later, once the shared surface stops moving.

## 5. How compiling and the kit keep working

- vtcon.mk (new, in vtcon): shared toolchain variables (section 1.1), PATINA_VTCON_SRC (the 40 shared .c files), PATINA_VTCON_HDR (the 43 headers), and the targets for generated headers. Patina's Makefile includes it; vtcon's Makefile includes it too. Check first whether the existing 45-line sources.mk can grow into this file.
- Includes: rewrite `#include "../<config|render|handler|prefs|tty|claude|install>/` to `#include "<dir>/` in patina/ and add `-I$(VTCON)` to the patina compiles. Scripted edit; a grep that returns nothing proves it.
- Generated headers: patina runs `$(MAKE) -C $(VTCON) BUILD=$(abspath $(BUILD)) <keymap-default-inc> <version-h>` instead of copying the rules.
- Kit:
  - mkkit.py and mkicon.py stay in vtcon. Patina calls `python3 $(VTCON)/tools/mkkit.py patina`.
  - The packages.txt row stays in vtcon (one index table). Consumes becomes `patina,vtcon`, so mkversions.sh writes a VERSIONS line for each repo.
  - New host test: the row version equals the pinned patina VERSION.
- Rig: patina rig scripts add `$(VTCON)/tools/rig` to sys.path. rig.py install takes patina files from build/patina/<rev>/ (or PATINA_BUILD) instead of build/amiga.

## 6. Ordered steps

Each step is one commit or a short series. vtcon must pass `make test`, `make dist` and dist-check before the next step.

- S0 Preconditions: flat.c worktree merged; v1.2 shipped; rig.py change committed; freeze notice for patina/ edits from S5 to S9 in the ledger. Verify: `git -C vtcon status` clean; `git worktree list` shows no worktree that touches patina/.
- S1 Move patina/nobreak.c to handler/nobreak.c (vtcon). Rename PATINA_NOBREAK to NOBREAK. Update tests/test_nobreak.py in the same commit. Verify: make test, `make chkabort-check`, make amiga.
- S2 Rewrite patina includes (vtcon) and add -I$(CURDIR) to the 8 patina compile lines and the host test compile. Verify: `git grep -E '#include "\.\./(config|render|handler|prefs|tty|claude|install)/' -- patina` prints nothing; make amiga and make test pass; Patina, patina-gui and patina-flat sizes unchanged.
- S3 Carve vtcon.mk from the Makefile (vtcon). Verify: make test, make dist, dist-check, same up-patina file list (`lha l`).
- S4 Split host tests (vtcon). Move patina assertions out of the 5 mixed tests into tests/test_*_patina.c. Add PATINA_TESTS and a second binary $(BUILD)/patina_host with tests/test_main_patina.c; take the patina cores out of VTTEST_HOST_SRC; patina Python tests go to PATINA_TEST_PY. `make test` still runs everything. Verify: suite count of both binaries equals the old count; `ONLY=` works for every moved name.
- S5 Gather the patina build into patina.mk (vtcon): 8 programs, probes, flat-budget, dist-patina, patina generator rules, patina test lists. Write tools/patina-paths.txt (includes amarchy/). Verify: make test and make dist pass; every listed path exists (or exists in history for amarchy/); no line outside patina.mk names patina/, except vtcon.mk, dist-index, the include line, the packages.txt row and pkgs.py.
- S6 Create the patina repo: clone vtcon, filter-repo with patina-paths.txt, `git mv patina.mk Makefile`, add VERSION, tools/vtcon.rev, README, LICENSE. Verify: `git log --oneline -- amarchy patina | wc -l` at least 828; `git log --follow patina/patina.c` reaches 392541d5; `make test VTCON=../vtcon` passes; `make dist-patina` gives vtcon's file list.
- S7 Patina repo stands alone: `VTCON ?=`, upkgui.rev handling, $VER/GITREV stamp from the patina repo; CI runs host tests on ubuntu with vtcon at vtcon.rev. Verify: CI green; VERSIONS shows patina and vtcon lines; patina-menu links libupkgui.
- S8 Build patina from the pin (vtcon): tools/patina.rev and the `patina` target; dist-patina uses it while patina/ is still in the tree. Verify: pin build and tree build give up-patina archives with the same file list; only version stamps differ.
- S9 Remove patina from vtcon: `git rm` everything in patina-paths.txt except amarchy/ (history only); drop the patina.mk include and the patina programs from `amiga:`; dist-check uses the pinned build; rig.py staging uses build/patina; consumes `patina,vtcon`. Verify: make test; make dist and dist-check; upkg-index.txt lists up-patina; `rig.py install` then one patina rig smoke row passes; base kit installs and boots.
- S10 Release flow: patina bumps VERSION, tags vX.Y, `make dist-patina`, `gh release` in the patina repo. vtcon bumps tools/patina.rev and the packages.txt version in one commit (the version test keeps them equal). Update the ledger row.

## 7. Owner decisions (recommendation first, then trade-off)

- D1 How vtcon uses patina: pinned revision. Trade-off: patina changes reach the kit only after a rev bump. Submodule breaks worktree habits; release artifact means downloads and a release for every shared change.
- D2 The 40 shared sources and 43 headers stay in vtcon; patina compiles them through VTCON. Trade-off: patina cannot build without a vtcon checkout. A third "uplib" repo needs a third pin; copies drift.
- D3 History tool: git filter-repo. Trade-off: new hashes; commit references in thoughts/ point into vtcon. Subtree loses 685 amarchy commits.
- D4 vtcon history: keep patina/ and amarchy/ history in vtcon. Trade-off: vtcon clone stays its size. A purge rewrites shared history under every worktree.
- D5 Repo name, remote, visibility: sibling `patina`, same GitHub owner and visibility as vtcon.
- D6 Archive name: keep `up-patina` with needs-base and the record at UP-Term:pkg, so upkg upgrades keep working. Trade-off: patina stays tied to the UP-Term base.
- D7 Version: patina's VERSION is the authority and continues from 1.x; packages.txt must equal it (test). Trade-off: the version lives in two places, held by a test.
- D8 Upkg index: one index, built in vtcon. Trade-off: a patina release reaches users only after vtcon rebuilds the index.
- D9 Rig scripts: move the 36 patina_* files to patina; they import vtcon's shared rig modules. Trade-off: they break if a shared rig module changes API.
- D10 CI scope: host tests on ubuntu only. Trade-off: no Amiga build in CI; the release build stays local.
- D11 Timing: after v1.2 ships and the flat.c worktree merges. Trade-off: the split waits.
- D12 Patina lines in the base install.dos (icon.library backup, Patina-Flat reassign, leg W strip, JetBrains Mono): keep them in the base. Trade-off: the base installer still knows patina names.
- D13 upprefs editing Patina settings through desk_core, flat_core, iconpen_core, gthemes_core: keep upprefs and those cores in vtcon. Trade-off: patina's look rules partly live in vtcon.
- D14 Layout: mirror vtcon's paths. Trade-off: root holds tests/, tools/, dist/ rather than src/.
- D15 The 5 mixed host tests: split into *_patina.c files. Trade-off: a few duplicated fixtures.
- D16 thoughts/ plans about patina stay in vtcon, linked from patina's README. Trade-off: patina's design history sits in the other repo.

## 8. Risks
- The 40 shared sources change for vtcon reasons, and a patina pin can fall behind. vtcon's dist builds patina against the current vtcon, so breaks show at dist time.
- The S5-S9 freeze blocks patina work; keep it short.
- Rig staging paths change in S9. tests/test_rig_themes_live.py and tools/test_rig_patina_conf.py must move with them.
- tools/rig/rig.py had an uncommitted change on 2026-11-24, and S9 edits it.

## 9. Not checked by the plan agent
Contents of sources.mk; patina $VER strings; owner of gen_dopus_*; that vbcc finds "config/x.h" through -I$(VTCON). Nothing was built.

## Critical files
- vtcon/Makefile (lines 464, 1139-1340, 2085, 2175, 2249-2260, 2364-2392)
- vtcon/dist/packages.txt (line 55), vtcon/tools/pkgs.py (lines 158, 166)
- vtcon/tools/mkkit.py, vtcon/tools/mkversions.sh
- vtcon/tests/test_main.c (suite registry)
- vtcon/tools/rig/rig.py, vtcon/tools/upkgui.rev

## 10. Owner answers (2026-11-24, all recommended options)
D1 pinned rev (tools/patina.rev). D2 shared sources stay in vtcon. D3 git filter-repo. D4 keep vtcon history. D5 spotUP/patina, same visibility as vtcon. D6+D8 keep up-patina, one index built in vtcon. D7 patina VERSION is the authority, host test keeps packages.txt equal. D9 rig scripts move to patina. D10 CI host tests on ubuntu only. D11 start after v1.2 ships and the flat.c worktree merges. D12+D13 base install.dos patina lines, upprefs and shared cores stay in vtcon. D14 mirror vtcon paths. D15 split the 5 mixed tests. D16 thoughts/ stays in vtcon.
Status: plan approved; blocked on S0 (v1.2 release, flat.c merge).
