---
date: 2026-11-26
session: up-term-b3
ledger: thoughts/spot/todos.md rows SPLIT-PATINA-REPO, SPLIT-PATINA-PLAN (UP-Term/thoughts/spot/todos.md)
status: plan for S5-S10 (read-only agent, nothing changed); S1-S4 merged on main as 44e85f60
supersedes: nothing; builds on thoughts/shared/plans/2026-11-24-split-patina-repo.md (D1-D16 approved 2026-11-24)
---

# Patina split: plan for the remaining steps (S5-S10)

Owner 2026-11-22: "Split into two repos now". vtcon/patina/ becomes its own repo and upkg package
with its own CI, releases and version. vtcon keeps the terminal.

The 2026-11-24 plan is approved (D1-D16, all recommended options). S1-S4 of it are on main (44e85f60):
- nobreak.c moved to handler/
- includes rewritten
- vtcon.mk carved out
- patina_host split from vttest_host

This file is the state at main 1ac07395 and the plan for S5-S10, written against the code as it is now.

## 0. Facts found that change the 2026-11-24 plan

1. **spotUP/patina already exists.** It is PUBLIC, created 2026-11-23 and has 2 commits: README.md, LICENSE, docs/ and screenshots. Its release v1.0 (Latest) holds up-patina.lha and up-patina_1.0_m68k-amigaos.ipk. S6 must join this history, not replace it. The join is unrelated-histories merge with no shared paths, so it has no conflicts and needs no force-push (section 3).
2. **Two owner decisions conflict.**
   - 2026-11-23 (vtcon-45, thoughts/spot/plans/2026-11-23-s95-extract-patina.md, ledger S95-EXTRACT): patina carries a vendor snapshot of the vtcon core plus a drift check. vtcon takes patina as a submodule at third_party/patina. 5 render cores and config/cxdesc.c move to patina.
   - 2026-11-24 (D1, D2, D13): a pinned rev, tools/patina.rev with no submodule. The shared sources stay in vtcon, and patina builds against a vtcon checkout (VTCON=).
   - S1-S4 were built on the 11-24 choice (vtcon.mk, PATINA_VTCON_SRC). Row S95-EXTRACT is still open. See DECISION 1.
3. **S0 status.**
   - v1.2 is shipped (spotUP/vtcon Latest).
   - No flat.c worktree is in `git worktree list` any more.
   - 5 vtcon worktrees change patina/ files compared with main: welcome-border (1 file), wt-c8scroll (1), wt-combo (3), wt-palleft2 (2), wt-prefsflat2 (2).
   - wt-firstopen, wt-quietpal and wt-rigfast change none.
   - The freeze (S5-S9) needs these merged or parked (DECISION 4).
4. **Plan file state on main.** The 2026-11-24 plan file is untracked on main. A stray untracked file named `--help` sits at the vtcon root. Commit the plan and delete the stray before S5.
5. **Version stamps.**
   - Only 4 patina programs carry a $VER, and theirs are hard-coded: amnotify 1.0, patina-flat 0.1, patina-icons 1.0, patina-index 1.0.
   - Patina, patina-menu, patina-gui and AmTile have none.
   - No patina file includes upterm_version.h, so no patina binary stamps GITREV. S7 adds the stamp (DECISION 7).
6. **History.** `git log -- patina amarchy` counts 870 commits. 166 pre-rename paths sit outside amarchy/: tools/rig/amarchy_* (36), dist/amarchy-themes/ (23), tests/ (19), tools/ (3), man/ (1), dist/ (2). thoughts/ (78) stays per D16. A prefix list of current paths alone would drop the history of every renamed file, so the path list must be made from `--follow` (section 3).
7. **Who owns the gen_dopus_\* tools** (open in the 11-24 plan): vtcon. They are used by dist-base (gen_dopus_filetype.py, Makefile 2119) and dist-dopus (gen_dopus_toolbar.py, dopus_iprefs_patch.py, 2210-2227). They read LUCIDE_TGZ and PHOSPHOR_TTF from build/. They do not read dist/lucide-icons.
8. **Free disk** at plan time: 7.7 GB. The vtcon .git is 129 MB (42.6 MiB pack), so a filter-repo clone costs about 150 MB of scratch.

## 1. Dependency map (main 1ac07395)

### 1.1 Makefile (2431 lines, 184 patina lines) and vtcon.mk (99 lines)
- **vtcon.mk** (already shared)
  - VTCON ?= $(CURDIR), UPTERM_ROOT, UPTERM_PORTS, MAIN_CHECKOUT, VENDOR
  - VBCC cfg, VC, VTCON_NDK, VTCON_NETINCLUDE
  - GITREV, UPTERM_VERSION_H with its write at parse time, UPKGUI_REV/HOME/SYS, KEYMAP_DEFAULT_INC
  - NOBREAK (handler/nobreak.c), PATINA_VTCON_SRC, PATINA_VTCON_HDR
- **Patina blocks still in the Makefile** (they move to patina.mk in S5)
  - line 59-61: PATINA_TESTS, 35 C files, which include the 5 *_patina.c halves and patina/menu_fontspec_core.c
  - line 461-477: PATINA_HOST_CORE (39 patina/*_core.c and similar), PATINA_HOST_SRC, PATINA_HOST_OBJ, and the $(BUILD)/patina_host link
  - line 1114: PATINA_LEAF_DEPS
  - line 1130-1250: PATINA_SRC, PATINA_MENU_SRC, PATINA_GUI_SRC, PATINA_INDEX_SRC, the patina-flat, patina-icons, amnotify and AmTile rules
  - line 1253-1258: FLAT_BUDGET_ASM and flat-budget
  - line 555-570: AMHELP_INC (gen_patina_help.py) and MENU_ICONS_INC (gen_menu_icons.py)
  - line 623-661: LUCIDE_DAT and OUTLINE_DAT (gen_lucide_icons.py)
  - line 2231-2245: dist-patina
  - line 2377-2393: in dist-check, test_patina_docs and test_patina_stack/test_patina_frames on 9 binaries
  - TEST_PY_ONLY (line 235): the patina python suites
- **vtcon targets that pull patina in** (S9 cuts or redirects each)
  - `amiga:` (937) lists Patina, patina-gui, patina-index, patina-flat, patina-icons, amnotify and AmTile
  - `test:` and test-one run patina_host (238-241, 1185)
  - line 469: both host object sets depend on MENU_ICONS_INC
  - `dist:` (2070) and `dist-index:` (2349) need dist-patina
  - `dist-check:` (2372) needs 5 patina binaries and flat-budget
  - dist-base (2121) leaves man/patina.1 out of the base
- **handler.flags** (writes DEBUG SERIAL PROF CPU DIRECT BUILD=$(GITREV)): patina is not an input, so nothing changes.

### 1.2 Tests
- **C:** patina_host has 33 suites (tests/test_main_patina.c); vttest_host has 93. There are 26 tracked tests/*patina* files, and 22 tests/amiga/ probes mention patina.
- **Python:** 74 tests/*.py read patina paths. 52 of them do not carry "patina" in the name (list in the ledger agent's grep). They fall into 3 kinds:
  - patina-only (gui_*, menu_*, flat_*, wb_*, dopus_toolbar, gen_lucide_icons)
  - kit tests that check every package (dist_addons, dist_manifest, dist_stack, dist_installer, dist_iconlib, make_link_lists)
  - vtcon tests with a patina guard (uterm_wiring, nobreak, chkabort_suite, qmark_commands)
- **Sorting rule for S5:** a test moves when every path it reads is in the move set. A kit test stays in vtcon and reads the pinned build. A mixed test is split the way S4 split the C tests. The starting list is thoughts/spot/plans/2026-11-23-s95-extract-classification.md (61 patina-only, 8 shared, 8 vtcon-only, unverified by reading).

### 1.3 Kit, dist and the upkg index
- **dist/packages.txt line 55:** `patina up-patina 1.0 1.2 - UP-Term:pkg/up-patina <13 Files paths> vtcon UP-Term:bin/Patina`. Consumes is `vtcon` today.
- **tools/pkgs.py 161** has the description; **line 169** names up-patina among the non-slim archives.
- **mkkit.py, mkicon.py, mkversions.sh** stay in vtcon. dist-patina calls them by path.
- **dist/install.dos** (base) has 16 patina lines that stay in the base (D12): the icon.library backup, the Patina-Flat Startup-Sequence block, the leg W strip and JetBrains Mono.
- **dist/instssblock.sh is a base file** (dist-base, line 2084), and dist-patina copies it. It stays in vtcon, and patina reads $(VTCON)/dist/instssblock.sh.
- **Patina-only dist** (40 tracked files): dist/Patina, patina-themes, patina.help, bar.conf, lucide, lucide-icons, lucide-icons-outline, phosphor, menu-icons, addons/patina/ and man/patina.1.
- **The feed is the spotUP/vtcon release.** dist/upkg.conf reads releases/latest/download. up-patina.lha and its ipk must stay among vtcon's release assets (D8), which held 44 on v1.1. The spotUP/patina release is a copy of those 2 assets.

### 1.4 desk_dos / uterm_dos coupling (unchanged from the 11-24 plan)
- **patina/desk_dos.c** uses render/desk_core, flat_shared.h, iconpen_core, config/win_core and amconf_dos. upprefs links the same cores, which stay in vtcon (D13).
- **patina/uterm_dos.c** includes handler/tabprog.h and config/upassign.h. The guard is tests/test_uterm_wiring.py. That test is mixed: split it, keep the vtcon half and move the patina half.
- **Runtime contracts:**
  - KA_PATINA, KA_GUI and KA_BAR in handler/keymap_act.c
  - ENV:up-term/theme-active
  - the ARexx port names
  - the DOpus port check in handler/upactive.c
- Contract changes after the split need a vtcon commit and a patina rev bump together (risk R2).

### 1.5 Shared headers
- Patina includes `<dir>/x.h` through -I$(VTCON) (S2 done). The surface is PATINA_VTCON_HDR in vtcon.mk.
- No vtcon header includes a patina header.

### 1.6 Rig
- **36 tools/rig/patina_\* files** move (D9). They import ami, condev_rig, paths, verdicts, stage_rig and tabstate from vtcon's tools/rig through a sys.path insert of $VTCON/tools/rig.
- **19 other rig files mention patina.** They stay in vtcon and need redirected paths only: rig.py, stage_rig.py, a1200_drift.py, install_rig.py, installer_rig.py, dopus_rig.py, keymap_rig.py, upkg_rig.py, tutorial_rig.py, user_startup.py, wbpenprobe_rig.py and others.
- **rig.py places that read patina from vtcon's tree**, which S9 redirects:
  - line 1849 stages Patina, patina-menu, patina-gui, patina-index and AmTile from build/amiga
  - stage_patina_assets (1863) reads dist/patina-themes
  - line 436-448 PATINA_ASSETS_BOOT
  - program_pairs/ensure_built (1651) rebuild stale build/amiga programs, patina ones included
  - a1200_drift.DIST_SOURCES (line 29-33) reads dist/Patina and patina-themes
- **What S9 changes:** one variable, PATINA_BUILD in paths.py, defaulting to $(MAIN_CHECKOUT)/build/patina/<rev>, for the binaries and the dist data.

### 1.7 CI
- vtcon has only .github/workflows/nas-image.yml, a Docker image build. No CI runs host tests in either repo.
- Patina CI is new (S7).

## 2. What moves and what stays

**Moves to spotUP/patina** (same paths, D14):
- patina/ (178 files)
- the patina_host suites:
  - tests/test_main_patina.c
  - the PATINA_TESTS C files
  - the patina-only python tests
  - the tests/amiga/ patina probes
- the 36 tools/rig/patina_* files and tools/test_rig_patina_conf.py
- tools: gen_patina_help.py, gen_patina_themes.py, gen_lucide_icons.py, preview_lucide_icons.py, gen_menu_icons.py
- dist: the 40 patina-only files and directories listed in 1.3
- the patina.mk that S5 writes becomes the Makefile

The repo also gets new files: VERSION, tools/vtcon.rev and .github/workflows/test.yml.

**Stays in vtcon:**
- every vtcon source, including the 40 shared .c files, the 43 headers, the 5 render cores and upprefs (D2, D13)
- vtcon.mk, mkkit.py, mkicon.py, pkgs.py, mkversions.sh, gen_emoji.py, gen_jbmono.py, ilbm_decode.py, the gen_dopus_* tools
- dist/instssblock.sh and the base install.dos
- packages.txt with the up-patina row, so there is one index (D8)
- the kit tests, the shared rig modules and thoughts/ (D16)
- the history of patina/ and amarchy/ (D4: no purge)

## 3. History-preserving method (git filter-repo)

`git subtree split` is ruled out. It follows one prefix, so it loses amarchy/ and the renamed tests/rig/dist files.

**S5 writes tools/patina-paths.txt** with a script, so the list is exact and keeps renames:
```
# every current path of the move set, then every earlier name of each (follows renames)
for f in $(cat move-set.txt); do echo "$f"; git log --follow --name-only --format= -- "$f"; done | sort -u > tools/patina-paths.txt
echo 'amarchy/' >> tools/patina-paths.txt        # history-only prefix
```
Verify the list with a second, independent count:
- `git log --oneline -- $(cat tools/patina-paths.txt) | wc -l` is at least 870
- no path under thoughts/ or docs/ is in the list

**S6 runs in a scratch clone.** It never touches vtcon or the shared object store.
```
S=/private/tmp/claude-501/<session>/scratchpad/patinasplit
git clone --no-local /Users/spot/Code/UP-Term/vtcon $S/patina-filter
cd $S/patina-filter
git filter-repo --paths-from-file /Users/spot/Code/UP-Term/vtcon/tools/patina-paths.txt
git log --oneline | wc -l                               # >= 870
git log --follow --format='%ad %s' --date=short patina/patina.c | tail -1   # reaches the 2026-10-22 amarchy start (392541d5 in vtcon)
git mv patina.mk Makefile && echo 1.0 > VERSION && git -C /Users/spot/Code/UP-Term/vtcon rev-parse HEAD > tools/vtcon.rev
git add Makefile VERSION tools/vtcon.rev && git commit -m "Build Patina stand-alone against a pinned vtcon checkout"
# join the existing page history (README, LICENSE, docs/; no shared paths, no conflict, no force-push)
git remote add origin https://github.com/spotUP/patina.git && git fetch origin
git merge --allow-unrelated-histories origin/main -m "Join the Patina page history with the source history from vtcon"
git push origin HEAD:main                               # fast-forward over origin/main: origin/main is a parent
```
Then clone the result to the sibling checkout /Users/spot/Code/UP-Term/patina (D14) and delete $S/patina-filter.

## 4. CI and release

**S7: patina CI.** It goes in .github/workflows/test.yml in spotUP/patina and runs on ubuntu-latest:
1. checkout patina
2. checkout spotUP/vtcon at $(cat tools/vtcon.rev) into ../vtcon (public, so no token is needed)
3. pip install fontTools (VENV_FONTTOOLS)
4. `make test VTCON=../vtcon`

It runs host tests only (D10). There is no Amiga build in CI. The release build stays local.

**S7: version stamp.**
- Add a patina_version.h, generated at parse time like UPTERM_VERSION_H: PATINA_VERSION from VERSION, plus PATINA_GITREV from the patina repo.
- Use it in a $VER for all 8 programs.
- A host test checks VERSION == the packages.txt row (vtcon side, D7).

**S10: patina release flow** (new, in spotUP/patina):
1. Bump VERSION and commit. Tag `vX.Y`.
2. In vtcon: `make dist-patina` against the pinned rev, which is the same bytes as the kit.
3. Run `gh release create vX.Y -R spotUP/patina --draft` with up-patina.lha and the ipk, check the asset count, then `gh release edit --draft=false --latest`.

**S10: vtcon kit release recipe changes** (memory vtcon-release-recipe):
- Step 0 (new): tools/patina.rev points at the tagged patina release. The packages.txt row version equals patina VERSION (the test holds this).
- Step 1: `make amiga` no longer builds patina. Add `make patina` (the pin build) before `make dist`. Check that build/patina/<rev>/amiga/*.flags (or the $VER) shows the pinned rev with no -dirty, the same way handler.flags is checked.
- Step 2: the asset count stays 44, because up-patina.lha and its ipk still go to the spotUP/vtcon release (the feed).
- Step 4: the source tag goes in spotUP/UP-Term as now. The patina tag goes in spotUP/patina (S10).

## 5. Step order (each step: one commit or a short series; gate before the next)

The gate runs only the subset the step can reach. The step's last commit also runs the full `make test` and `make dist` + `dist-check` before merge (stated reason: the split is a global build change). All builds go through `~/.claude/bin/buildq --purpose "<session>: <task>" --result <file> -- nice -n 19 make <target>`, with one build per app.

- **S0b Housekeeping (vtcon).**
  - Do: commit thoughts/shared/plans/2026-11-24-split-patina-repo.md and this file; remove the stray `--help`; merge or park the 5 worktrees that touch patina/ (DECISION 4); announce the freeze in the ledger.
  - Gate: `git status` is clean; `for w in worktrees: git diff --name-only main... | grep -c ^patina/` is 0 or the worktree is parked.
- **S5 patina.mk (vtcon).**
  - Do: move every block in 1.1 into patina.mk and include it from the Makefile. Patina paths go through `PATINA ?= $(CURDIR)` so they work from either repo. Write tools/patina-paths.txt (section 3) and tools/patina-move-set.txt.
  - Gate:
    - `make test ONLY=` for every patina_host suite (`patina_host --has`) plus the vtcon suites that share the cores (flat_core, keymap, amconf, gthemes, settings_def, prefs)
    - `make amiga`; `make dist-patina` gives the same `lha l` list as before
    - `grep -n patina Makefile` hits only the include line, dist-index, the `amiga:` list and the dist-check hook
    - the history count in section 3 is at least 870
- **S6 Create the repo** (scratch clone, section 3).
  - Gate:
    - commit count is at least 870
    - `--follow` reaches 2026-10-22
    - in the sibling checkout, `make test VTCON=../vtcon` (patina suites) passes
    - `make dist-patina VTCON=../vtcon` gives the S5 `lha l` list
    - origin/main still holds the README and screenshot commits
- **S7 Patina stands alone** (patina repo).
  - Do: `VTCON ?= $(UPTERM_ROOT)/vtcon`; read UPKGUI_REV from $(VTCON)/tools/upkgui.rev; add the version header; rig scripts insert $VTCON/tools/rig into sys.path; add CI.
  - Gate:
    - CI green on the first push
    - `make test` runs locally
    - patina-menu links libupkgui (`make build/amiga/patina-menu` rc 0)
    - `Version` strings name the patina VERSION
- **S8 Pinned build (vtcon).**
  - Do: add tools/patina.rev and a `patina` target: `git -C $(UPTERM_ROOT)/patina archive $(PATINA_REV)` into $(MAIN_CHECKOUT)/build/patina/<rev>/src with a stamp (the upkgui pattern), then `$(MAKE) -C ... VTCON=$(CURDIR) dist-patina`. dist-patina takes its output while patina/ is still in the tree.
  - Gate: up-patina from the pin and from the tree have the same `lha l` list and differ only in version stamps; tests/test_dist_ipk.py passes.
- **S9 Remove patina from vtcon.**
  - Do:
    - `git rm` the move set (not amarchy/, which is history only); drop the patina.mk include and the patina entries in `amiga:`
    - dist-check calls `$(MAKE) -C <pin> dist-check-patina`
    - rig.py and a1200_drift read PATINA_BUILD (1.6)
    - consumes becomes `patina,vtcon`
    - split the mixed python tests
  - Gate:
    - `make test` (vtcon only) passes
    - `make dist` + `dist-check`; upkg-index.txt lists up-patina
    - `rig.py install` plus one patina rig smoke row (purpose "up-term-b3: patina split smoke")
    - the base kit installs and boots on a rig (owner eye check: name the rig and the screen)
- **S10 Release flow** (section 4).
  - Do: tag patina v1.1 (or the next version) with the S10 recipe, bump vtcon's tools/patina.rev and the packages.txt version in one commit, update memory vtcon-release-recipe, and close S95-EXTRACT as superseded.
  - Gate: the version test passes; the patina release has 2 assets; the vtcon feed still serves up-patina.

## 6. Risks

- **R1. The pin falls behind.** The 40 shared sources change for vtcon reasons, and a patina pin can lag behind them. The fix is vtcon's `make dist`, which builds patina from the pin against the current vtcon tree, so a break shows at dist time, not on users' machines. Also run patina CI against vtcon main nightly (optional, DECISION 6).
- **R2. Contract changes span 2 repos.** KA_* actions, ENV names and ARexx ports need 2 commits and a rev bump, so the order matters: vtcon first, then patina, then the pin.
- **R3. The freeze has a cost.** Every worktree that touches patina/ during S5-S9 blocks or needs porting. The paths are the same (D14), so `git format-patch main..branch -- patina/ | git -C ../patina am` ports a late branch with little effort.
- **R4. filter-repo loses history if the list is wrong.** That happens if the path list misses a renamed file. The --follow script and the commit-count gate (at least 870) catch it. The clone is scratch, so it can be redone at no cost.
- **R5. spotUP/patina is public and has a Latest release.** A wrong push is visible at once. The mitigation is a push only after the S6 gate, as a fast-forward (no force) over the 2 page commits.
- **R6. Rig staging paths change in S9.** tests/test_rig_themes_live.py, test_rig_patina_conf.py and test_stage_rig.py must move or change in the same commit.
- **R7. Disk.** The scratch clone (about 150 MB) and build/patina/<rev> (one Amiga patina build per rev) add up. Delete the clone after the push, and keep only the current rev drawer.
- **R8. Kit tests that check every archive** (dist_manifest, dist_addons, dist_stack) must find up-patina in $(BUILD)/dist after S9. S8 already puts it there.

## 7. Not checked

- I did not read the 52 python tests that carry no "patina" in the name to sort them into the 3 kinds. Use the s95 classification file and the rule in 1.2.
- I did not check whether `make test` in the patina repo needs any vtcon python test helper beyond tests/harness.c.
- I did not check whether CI on ubuntu has everything VENV_FONTTOOLS and gen_lucide_icons need (a Phosphor TTF download).
- Nothing was built or run.

## 8. Owner decisions

- DECISION 1: Which split design holds: the 11-24 pinned rev with cores staying in vtcon, or the 11-23 vendor snapshot with a submodule and render cores moving to patina? | options: (a) 11-24 pinned rev, cores in vtcon, close S95-EXTRACT as superseded; (b) 11-23 vendor snapshot and submodule; redo S3 | recommended: (a). S1-S4 are built on it, and there is no copy to drift.
- DECISION 2: How to treat the existing spotUP/patina history (2 page commits, v1.0 release)? | options: (a) merge with --allow-unrelated-histories, no force-push, keep v1.0; (b) force-push the filtered history and re-add the README (destroys 2 public commits) | recommended: (a)
- DECISION 3: Patina VERSION after the split? | options: (a) 1.1 at the first release from the new repo (row says 1.0 now, v1.0 already published); (b) 2.0 to mark the stand-alone repo | recommended: (a)
- DECISION 4: The 5 worktrees that change patina/ (welcome-border, wt-c8scroll, wt-combo, wt-palleft2, wt-prefsflat2) before the freeze? | options: (a) merge to main or park each before S5; port late ones afterwards with format-patch | am into the patina repo; (b) freeze now and port all of them after S6 | recommended: (a)
- DECISION 5: Where do the kit-wide tests that check every archive (dist_manifest, dist_addons, dist_stack, make_link_lists) live? | options: (a) stay in vtcon and read the pinned build's up-patina; (b) copy patina's part into patina | recommended: (a)
- DECISION 6: Patina CI scope? | options: (a) host tests on push against tools/vtcon.rev (D10); (b) also a nightly job against vtcon main to catch R1 early | recommended: (a) now, (b) once the pin has fallen behind once
- DECISION 7: Version stamp in patina binaries? | options: (a) generated patina_version.h (VERSION + patina GITREV) in all 8 programs' $VER; (b) leave the 4 hard-coded $VER strings | recommended: (a)
- DECISION 8: Where up-patina releases are served from? | options: (a) both: the vtcon release stays the feed (upkg.conf) and the patina release mirrors the 2 assets; (b) move the feed to patina's release (needs upkg.conf to support 2 feeds) | recommended: (a)
- DECISION 9: Does the S6 push to the public repo, and the S10 release, need a separate go each time? | options: (a) yes, each is an owner-approved step; (b) one approval for S6-S10 | recommended: (a)

## Owner answers (2026-11-26 23:20)

- DECISION 1: neither option. Owner: "it should not depend on vtcon". Patina must build and release with no vtcon pin, snapshot or submodule. Plan S5-S10 must be redone for a stand-alone patina (shared sources owned by patina or by a third shared package that both repos consume). DECISIONS 5, 6, 8 depend on this and are re-asked after the re-plan.
- DECISION 2: (a) merge with --allow-unrelated-histories, no force-push, keep v1.0.
- DECISION 4: (a) merge or park each of the 5 worktrees before S5; late ones ported with format-patch | am.
- DECISIONS 3, 7, 9: not asked yet.
