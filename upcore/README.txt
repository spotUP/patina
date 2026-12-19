Shared UP-Term sources Patina compiles, copied from vtcon main at e706b87e
(list: vtcon tools/patina-upcore.txt plus its include closure, plus
engine/vtengine.c for the host harness). Edit upstream in vtcon, then re-copy.
install/upupdate.c, install/updiff.[ch], tty/cpucheck.c, tty/bmsg.[ch] added from vtcon
main at 257e54e8 (the kit's upupdate).
copper/, claude/util.[ch], install/fssm.h and install/hardvol.[ch] went with the window manager
to winner (flat-repo split step 4); the copper bar band lives there now.
tests/data/flat_glyph_golden.inc is newer here than in vtcon (Patina a746c2a, thin close cross);
keep it on re-copy until vtcon takes it.
config/upconf.h, config/upconf_rows.c, handler/menu_ids.h, handler/slash.c, prefs/prefs_core.[ch],
prefs/prefs_ui.h, prefs/settings_def.[ch] re-copied from vtcon main at 65d19a6b (PFP-8, scroll-mode setting).
Still older than vtcon main (non-contract, left as is): engine/vtengine.h,
render/amiga_render.h.
config/app_names.h, config/amconf_core.[ch], config/amconf_keys.c, prefs/prefs_core.[ch],
prefs/settings_def.[ch] re-copied from UP-Term split/prefs-keys (prefs split: owner tag per key, merge-save,
WM keys in ENV(ARC):Winner/prefs). Patina builds -DAMCONF_OWN=5 (look and shared keys only).
config/amconf_dos.c (reads with requesters off, PFP-18) and install/updiff.c (pattern characters escaped,
files kept when another copy part delivers them) re-copied from UP-Term main at 2282a6a9.
