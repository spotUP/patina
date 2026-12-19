# Patina stand-alone build. patina.mk holds the Amiga targets (kept diffable
# against the vtcon copy it came from); this file adds the generators the
# fragment expects from its includer and the host test suite.
#
#   make amiga      the 8 Amiga programs (needs vbcc + NDK, see CLAUDE.md)
#   make test       host suite, ONLY=<name> runs one case
#   make dist-patina  release kit build/dist/up-patina.lha
#
# UPTERM_ROOT (default ..) must hold upterm-ports for the upkgui pin.

BUILD := build
PATINA := $(CURDIR)
UPCORE := $(PATINA)/upcore

include patina.mk

# Version header, written at read time and only when its text changes (the
# vtcon.mk UPTERM_VERSION_WRITE pattern), so `make -q` stays stable and a
# version bump in dist/package.txt rebuilds the 8 programs. Their $$VER
# strings use PATINA_VERSION and PATINA_DATE.
# Release and dev builds are one form (no -DUP_FLAT_RELEASE since owner 2026-12-02: flat theme on again,
# upcore/prefs/prefs_ui.h), so the header carries no release marker and a dev/dist switch rebuilds nothing.
PATINA_VERSION_H := $(BUILD)/amiga/patina_version.h
PATINA_VERSION_WRITE := $(shell mkdir -p $(dir $(PATINA_VERSION_H)) && printf '\#define PATINA_VERSION "%s"\n\#define PATINA_DATE "%s"\n' "$$(python3 tools/pkgs.py get patina version)" "$$(date +%d.%m.%y)" >$(PATINA_VERSION_H).new && if cmp -s $(PATINA_VERSION_H).new $(PATINA_VERSION_H); then rm $(PATINA_VERSION_H).new; else mv $(PATINA_VERSION_H).new $(PATINA_VERSION_H); fi)
PATINA_INC += -I$(BUILD)/amiga

.DEFAULT_GOAL := amiga

AMIGA_PROGS := Patina patina-menu patina-gui patina-index patina-flat \
               patina-icons amnotify AmTile

.PHONY: amiga test clean
amiga: $(addprefix $(BUILD)/amiga/,$(AMIGA_PROGS))
$(addprefix $(BUILD)/amiga/,$(AMIGA_PROGS)): $(PATINA_VERSION_H)

# --- generated headers -------------------------------------------------------

$(AMHELP_INC): dist/patina.help $(UPCORE)/dist/keymap tools/gen_patina_help.py
	@mkdir -p $(@D)
	python3 tools/gen_patina_help.py dist/patina.help $(UPCORE)/dist/keymap $@

VENV_PY := .venv/bin/python
VENV_FONTTOOLS := .venv/.fonttools-installed
$(VENV_FONTTOOLS):
	python3 -m venv .venv
	$(VENV_PY) -m pip install -q fonttools && touch $@

NERDFONTS_VER ?= 3.5.1
NERDFONTS_SHA256 ?= 01172f37db8543edb102e5cb5c64101c9f4686630804d49b419aa07b23a69996
SYMBOLS_TTF_SHA256 ?= fe471e538392f51910faab985fa8e192a39dd3426125edd15b71b3680df0e749
SYMBOLS_ARCHIVE := $(BUILD)/symbolsnerd/NerdFontsSymbolsOnly-$(NERDFONTS_VER).tar.xz
SYMBOLS_TTF := $(BUILD)/symbolsnerd/SymbolsNerdFontMono-Regular.ttf

$(SYMBOLS_ARCHIVE):
	@mkdir -p $(@D)
	curl -fsSL -o $@.part https://github.com/ryanoasis/nerd-fonts/releases/download/v$(NERDFONTS_VER)/NerdFontsSymbolsOnly.tar.xz
	echo "$(NERDFONTS_SHA256)  $@.part" | shasum -a 256 -c -
	mv $@.part $@

$(SYMBOLS_TTF): $(SYMBOLS_ARCHIVE)
	tar -xJmf $(SYMBOLS_ARCHIVE) -C $(BUILD)/symbolsnerd SymbolsNerdFontMono-Regular.ttf
	echo "$(SYMBOLS_TTF_SHA256)  $@" | shasum -a 256 -c -

$(MENU_ICONS_INC): tools/gen_menu_icons.py $(UPCORE)/tools/gen_emoji.py dist/menu-icons $(SYMBOLS_TTF) | $(VENV_FONTTOOLS)
	@mkdir -p $(@D)
	PYTHONPATH=$(UPCORE)/tools $(VENV_PY) tools/gen_menu_icons.py dist/menu-icons $(SYMBOLS_TTF) $@

# --- host test suite ---------------------------------------------------------

HOSTCC ?= cc
HOSTCFLAGS := -std=c89 -pedantic -D_GNU_SOURCE -Wno-long-long -Wno-format-truncation -Wall -Wextra -Werror -O1 -g \
              -fsanitize=address,undefined -DVT_CHECK_USED

PATINA_HOST_SRC := \
  $(UPCORE)/claude/util.c \
  $(UPCORE)/config/amconf_core.c \
  $(UPCORE)/config/amconf_keys.c \
  config/cxdesc.c \
  $(UPCORE)/config/keymap.c \
  $(UPCORE)/config/upconf_rows.c \
  $(UPCORE)/config/upconf.c \
  $(UPCORE)/config/win_core.c \
  $(UPCORE)/engine/vtengine.c \
  $(UPCORE)/handler/be32.c \
  $(UPCORE)/handler/pubscr_core.c \
  $(UPCORE)/handler/kcmode.c \
  $(UPCORE)/handler/keymap_act.c \
  $(UPCORE)/handler/slash.c \
  patina/bar_core.c \
  patina/barconf_core.c \
  patina/borderblank_core.c \
  patina/clips_core.c \
  patina/demo_core.c \
  patina/dopusenv_core.c \
  patina/dopustb_bank_core.c \
  patina/dopustb_core.c \
  patina/flat_glyph.c \
  patina/flat_role_core.c \
  patina/help_core.c \
  patina/iclabel_core.c \
  patina/icon_core.c \
  patina/iconapply_core.c \
  patina/iconfile_core.c \
  patina/index_core.c \
  patina/index_load.c \
  patina/inst_core.c \
  patina/job_core.c \
  patina/leaf_core.c \
  patina/leaf_pkg.c \
  patina/menu_core.c \
  patina/menu_fontspec_core.c \
  patina/menu_geom.c \
  patina/menu_icon.c \
  patina/menu_text_core.c \
  patina/menu_theme.c \
  patina/menu_tree.c \
  patina/menusrv_core.c \
  patina/note_core.c \
  patina/pkgs_core.c \
  patina/richaa_core.c \
  patina/ssblock_core.c \
  patina/roundaa_core.c \
  patina/shot_core.c \
  patina/status_core.c \
  patina/themeprev_core.c \
  patina/tick_core.c \
  patina/tile_core.c \
  patina/wbmode_core.c \
  patina/wbreset_core.c \
  $(UPCORE)/prefs/prefs_core.c \
  $(UPCORE)/prefs/settings_def.c \
  render/desk_core.c \
  $(UPCORE)/render/emoji.c \
  render/flat_core.c \
  render/gthemes_core.c \
  render/iconpen_core.c \
  $(UPCORE)/render/ttf.c \
  $(UPCORE)/render/unifont.c \
  $(UPCORE)/tests/harness.c \
  tests/test_amconf_patina.c \
  tests/test_bar.c \
  tests/test_barconf.c \
  tests/test_borderblank.c \
  tests/test_clips.c \
  tests/test_demo_core.c \
  tests/test_desk.c \
  tests/test_dopusenv.c \
  tests/test_dopustb_bank.c \
  tests/test_dopustb.c \
  tests/test_flat_core.c \
  tests/test_flat_core_patina.c \
  tests/test_flat_role_core.c \
  tests/test_ssblock.c \
  tests/test_gthemes.c \
  tests/test_gthemes_patina.c \
  tests/test_help_core.c \
  tests/test_iclabel.c \
  tests/test_iconapply.c \
  tests/test_iconfile.c \
  tests/test_iconpen.c \
  tests/test_pen_layout.c \
  tests/test_inst.c \
  tests/test_job.c \
  tests/test_keymap_patina.c \
  tests/test_main_patina.c \
  tests/test_menu_fontspec.c \
  tests/test_menu_text.c \
  tests/test_menusrv.c \
  tests/test_note_core.c \
  tests/test_pkgs.c \
  tests/test_richaa.c \
  tests/test_settings_def_patina.c \
  tests/test_shot_core.c \
  tests/test_status_core.c \
  tests/test_themeprev.c \
  tests/test_tick.c \
  tests/test_tile.c \
  tests/test_wbmode.c \
  tests/test_wbreset.c

PATINA_HOST_OBJ := $(patsubst %.c,$(BUILD)/host-obj/%.o,$(subst $(UPCORE)/,upcore/,$(PATINA_HOST_SRC)))

$(BUILD)/host-obj/upcore/%.o: $(UPCORE)/%.c | $(MENU_ICONS_INC) $(AMHELP_INC)
	@mkdir -p $(@D)
	$(HOSTCC) $(HOSTCFLAGS) -DVT_COUNT_ALLOC -I$(PATINA) -I$(UPCORE) -I$(UPCORE)/tests -I$(UPCORE)/tests/exec_host -I$(BUILD)/amiga -MMD -MP -c -o $@ $<

$(BUILD)/host-obj/%.o: %.c | $(MENU_ICONS_INC) $(AMHELP_INC)
	@mkdir -p $(@D)
	$(HOSTCC) $(HOSTCFLAGS) -DVT_COUNT_ALLOC -I$(PATINA) -I$(UPCORE) -I$(UPCORE)/tests -I$(UPCORE)/tests/exec_host -I$(BUILD)/amiga -MMD -MP -c -o $@ $<

$(BUILD)/patina_host: $(PATINA_HOST_OBJ)
	$(HOSTCC) $(HOSTCFLAGS) -o $@ $^ -lm

-include $(PATINA_HOST_OBJ:.o=.d)

TEST_PY ?= python3.14
# Source guards moved from vtcon in S9; they pass at Patina main. The other tests/*.py are not in this list yet.
PATINA_PY_TESTS := \
  tests/test_ipd_no_dos_under_list.py \
  tests/test_dist_addons_patina.py \
  tests/test_dist_ports_path.py \
  tests/test_help_man_sync.py \
  tests/test_make_link_lists.py \
  tests/test_bar_font.py \
  tests/test_dist_addons_flat.py \
  tests/test_dist_patina_themes.py \
  tests/test_flat_clone_stack.py \
  tests/test_flat_hook_locks.py \
  tests/test_flat_icl_pens_persist.py \
  tests/test_flat_on_hang_wild_call.py \
  tests/test_flat_palette_quiet.py \
  tests/test_flat_pens_per_screen.py \
  tests/test_flat_prefs_notify.py \
  tests/test_flat_single_instance.py \
  tests/test_flat_unload_inflight.py \
  tests/test_gui_await_keys.py \
  tests/test_gui_chip_pens.py \
  tests/test_gui_wbr_drop.py \
  tests/test_ibase_lock_guard.py \
  tests/test_icons_skip_glue.py \
  tests/test_ipatch_guard.py \
  tests/test_menu_wbr_drop.py \
  tests/test_palette_write_closes_windows.py \
  tests/test_patina_restore_original_wiring.py \
  tests/test_revert_live_pens_deferred.py \
  tests/test_screens_page_name_guard.py \
  tests/test_uterm_wiring.py \
  tests/test_wb_absent_restore.py \
  tests/test_win_refresh.py

# patina/copper_core.c with the copied piccopper.c/cband.c (gnu99 like vtcon's test_cband) for ONLY=copper
$(BUILD)/copper_host: tests/test_copper_core.c patina/copper_core.c patina/copper_core.h upcore/copper/cband.c upcore/copper/cband.h upcore/copper/piccopper.c upcore/copper/piccopper.h
	@mkdir -p $(BUILD)
	$(HOSTCC) -std=gnu99 -Wall -Wextra -Werror -Wno-unused-parameter -O1 -g -Iupcore -o $@ tests/test_copper_core.c

test: $(BUILD)/patina_host $(BUILD)/copper_host
	@if [ "$(ONLY)" != copper ]; then ./$(BUILD)/patina_host $(ONLY); fi
	@if [ -z "$(ONLY)" ] || [ "$(ONLY)" = copper ]; then ./$(BUILD)/copper_host; fi
	@if [ -z "$(ONLY)" ]; then set -e; for t in $(PATINA_PY_TESTS); do $(TEST_PY) -I $$t; done; fi

clean:
	rm -rf $(BUILD)

# --- release kit: make dist-patina -------------------------------------------
# Ported from the vtcon dist-patina rule. Builds build/dist/up-patina.lha with
# tools/mkkit.py from dist/package.txt and dist/addons/patina.
#
# Every addon kit ships upupdate (the installer's Update runs Files/upupdate).
# It is built here from the upcore copy of vtcon's sources, same rule as vtcon's.
UPUPDATE ?= $(BUILD)/amiga/upupdate

# The 68020 check (upcore/tty/cpucheck.c, built for the 68000) linked in front of
# the program's main, renamed up_main.
$(BUILD)/amiga/obj/cpuchk-%.o: $(UPCORE)/tty/cpucheck.c $(UPCORE)/tty/bmsg.h $(UPCORE)/tty/bmsg.c
	@mkdir -p $(@D)
	$(subst -cpu=$(CPU),-cpu=68000,$(VC)) -DUP_PROG=$* -c -o $@ $<

$(BUILD)/amiga/upupdate: $(UPCORE)/install/upupdate.c $(UPCORE)/install/updiff.c $(UPCORE)/install/updiff.h $(UPCORE)/tty/qmark.h $(BUILD)/amiga/obj/cpuchk-upupdate.o
	@mkdir -p $(@D)
	$(VC) -Dmain=up_main -dontwarn=153,65 -o $@ $(UPCORE)/install/upupdate.c $(UPCORE)/install/updiff.c $(BUILD)/amiga/obj/cpuchk-upupdate.o
KIT_patina := $(BUILD)/dist/up-patina
KIT_flat := $(BUILD)/dist/up-flat

# Patched host lha (the -lh5- prestart fix the Amiga side needs), built from
# the pinned jca02266/lha revision.
LHA := $(CURDIR)/$(BUILD)/host/lha
LHA_REV := $(strip $(shell cat tools/lha/lha.rev))
$(LHA): tools/lha/lha.rev tools/lha/lh-prestart.patch
	rm -rf $(BUILD)/host/lha-src && mkdir -p $(BUILD)/host
	git clone -q https://github.com/jca02266/lha.git $(BUILD)/host/lha-src
	git -C $(BUILD)/host/lha-src checkout -q $(LHA_REV)
	git -C $(BUILD)/host/lha-src apply "$(CURDIR)/tools/lha/lh-prestart.patch"
	cd $(BUILD)/host/lha-src && autoreconf -fi >/dev/null 2>&1 && ./configure -q >/dev/null && $(MAKE) -s -C src >/dev/null
	cp $(BUILD)/host/lha-src/src/lha $@
	rm -rf $(BUILD)/host/lha-src
	@echo "[OK] patched lha $(LHA_REV): $@"

# Filled (Phosphor) and Outline (lucide-static) icon sets, rendered by
# tools/gen_lucide_icons.py. Tarballs are fetched once and SHA-256 checked.
PHOSPHOR_VER ?= 2.1.2
PHOSPHOR_SHA256 ?= 40e3096099ca818c047979cece6a3764944d5200c67b64092f7bcd8bcd1d2b08
PHOSPHOR_TTF_SHA256 ?= a53f5d2630cab5e3b7536ecb9d69d71519a2190298c22b1f8d770dd37bc2940a
PHOSPHOR_CSS_SHA256 ?= 555980683a582c1910a954648b4ae38f58d76e797f02bfdc2c5e817901e6d4fc
PHOSPHOR_TGZ := $(BUILD)/phosphor/web-$(PHOSPHOR_VER).tgz
PHOSPHOR_TTF := $(BUILD)/phosphor/Phosphor-Fill.ttf
PHOSPHOR_CP := $(BUILD)/phosphor/codepoints.json
LUCIDE_VER ?= 1.66.0
LUCIDE_SHA256 ?= 6a1debc19076123ece73f6729a9643ac90aab9c9db15f7c16debf72a9a02a82a
LUCIDE_TTF_SHA256 ?= c6355db6e4f0834f62193f9effde900dab785c5c18877cf95cd1a44fa62fa8d5
LUCIDE_CODEPOINTS_SHA256 ?= 7d6401da27c94468f2b5a2672b2826d6a041a3432b7d9ca6ca609ab5541b77b7
LUCIDE_TGZ := $(BUILD)/lucide/lucide-static-$(LUCIDE_VER).tgz
LUCIDE_TTF := $(BUILD)/lucide/lucide.ttf
LUCIDE_DAT := $(BUILD)/icons/lucide.dat
OUTLINE_DAT := $(BUILD)/icons/outline.dat

$(PHOSPHOR_TGZ):
	@mkdir -p $(@D)
	curl -sSfL -o $@.tmp https://registry.npmjs.org/@phosphor-icons/web/-/web-$(PHOSPHOR_VER).tgz
	echo "$(PHOSPHOR_SHA256)  $@.tmp" | shasum -a 256 -c -
	mv $@.tmp $@
$(PHOSPHOR_TTF): $(PHOSPHOR_TGZ)
	tar -xzmf $(PHOSPHOR_TGZ) -C $(BUILD)/phosphor --strip-components=3 package/src/fill/Phosphor-Fill.ttf package/src/fill/style.css
	echo "$(PHOSPHOR_TTF_SHA256)  $@" | shasum -a 256 -c -
	echo "$(PHOSPHOR_CSS_SHA256)  $(BUILD)/phosphor/style.css" | shasum -a 256 -c -
$(PHOSPHOR_CP): $(PHOSPHOR_TTF) tools/phosphor_codepoints.py
	python3 -I tools/phosphor_codepoints.py $(BUILD)/phosphor/style.css $@
$(LUCIDE_TGZ):
	@mkdir -p $(@D)
	curl -sSfL -o $@.tmp https://registry.npmjs.org/lucide-static/-/lucide-static-$(LUCIDE_VER).tgz
	echo "$(LUCIDE_SHA256)  $@.tmp" | shasum -a 256 -c -
	mv $@.tmp $@
$(LUCIDE_TTF): $(LUCIDE_TGZ)
	tar -xzmf $(LUCIDE_TGZ) -C $(BUILD)/lucide --strip-components=2 package/font/lucide.ttf package/font/codepoints.json
	echo "$(LUCIDE_TTF_SHA256)  $@" | shasum -a 256 -c -
	echo "$(LUCIDE_CODEPOINTS_SHA256)  $(BUILD)/lucide/codepoints.json" | shasum -a 256 -c -
# one generator run writes both files (make 3.81 has no grouped targets)
$(LUCIDE_DAT): tools/gen_lucide_icons.py tools/gen_menu_icons.py $(UPCORE)/tools/gen_emoji.py tools/mkicon.py dist/lucide-icons dist/lucide-icons-outline $(PHOSPHOR_TTF) $(PHOSPHOR_CP) $(LUCIDE_TTF) | $(VENV_FONTTOOLS)
	@mkdir -p $(@D)
	PYTHONPATH=$(UPCORE)/tools $(VENV_PY) tools/gen_lucide_icons.py dist/lucide-icons $(PHOSPHOR_TTF) $(LUCIDE_DAT) dist/lucide-icons-outline $(LUCIDE_TTF) $(OUTLINE_DAT)
$(OUTLINE_DAT): $(LUCIDE_DAT)

# Shared by every kit recipe: $(call kit-stage,<kit dir>) empties the kit and puts upupdate in;
# $(call kit-pack,<id>) adds the common files and writes the .lha and the Aminet readme (tools/mkkit.py).
define kit-stage
rm -rf $(1) && mkdir -p $(1)/Files
cp $(UPUPDATE) $(1)/Files/upupdate
endef
kit-pack = LHA=$(LHA) UPTERM_ROOT=$(UPTERM_ROOT) python3 tools/mkkit.py $(1)

# up-patina: Patina and what builds on Flat (it needs Flat installed: dist/package-depends.txt)
PATINA_KIT_PROGS := Patina patina-menu patina-index amnotify AmTile
# Flat (stand-alone, PFP-4): the flat look, the icon applier, the GUI/theme server, the themes and the icon sets
FLAT_KIT_PROGS := patina-flat patina-icons patina-gui

.PHONY: dist-patina
dist-patina: $(addprefix $(BUILD)/amiga/,$(PATINA_KIT_PROGS)) $(UPUPDATE) $(LHA)
	@test "$$(cat VERSION)" = "$$(python3 tools/pkgs.py get patina version)" || { echo "[ERROR] VERSION and dist/package.txt disagree"; exit 1; }
	$(call kit-stage,$(KIT_patina))
	cp $(addprefix $(BUILD)/amiga/,$(PATINA_KIT_PROGS)) dist/bar.conf $(KIT_patina)/Files/
	mkdir -p $(KIT_patina)/Files/man && cp man/patina.1 $(KIT_patina)/Files/man/
	mkdir -p $(KIT_patina)/Files/wbstartup
	python3 tools/mkicon.py $(KIT_patina)/Files/wbstartup/Patina.info --tool "UP-Term:bin/Patina" --plain --tooltype DONOTWAIT --tooltype STARTPRI=10
	python3 tools/mkicon.py $(KIT_patina)/Files/wbstartup/patina-index.info --tool "UP-Term:bin/patina-index" --plain --tooltype DONOTWAIT --tooltype STARTPRI=-10 --tooltype TOOLPRI=-5
	$(call kit-pack,patina)

.PHONY: dist-flat
dist-flat: $(addprefix $(BUILD)/amiga/,$(FLAT_KIT_PROGS)) $(UPUPDATE) $(LUCIDE_DAT) $(OUTLINE_DAT) $(LHA)
	$(call kit-stage,$(KIT_flat))
	cp $(addprefix $(BUILD)/amiga/,$(FLAT_KIT_PROGS)) $(KIT_flat)/Files/
	cp -R dist/patina-themes $(KIT_flat)/Files/patina-themes
	mkdir -p $(KIT_flat)/Files/lucide $(KIT_flat)/Files/phosphor && cp $(LUCIDE_DAT) $(OUTLINE_DAT) dist/lucide/LICENSE dist/lucide/SOURCE.txt $(KIT_flat)/Files/lucide/ && cp dist/phosphor/LICENSE dist/phosphor/SOURCE.txt $(KIT_flat)/Files/phosphor/
	$(call kit-pack,flat)

# the release assets: build/up-patina.lha, build/up-flat.lha and build/ipk/{up-patina,up-flat}_<version>_<arch>.ipk
# (vtcon's tools/patina_assets.py globs up-patina*: Flat needs its own fetch there, ledger PFP-4)
.PHONY: release-assets
release-assets: dist-patina dist-flat
	python3 tools/pkgs.py ipk $(BUILD)
