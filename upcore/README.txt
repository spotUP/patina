Shared UP-Term sources Patina compiles, copied from vtcon main at e706b87e
(list: vtcon tools/patina-upcore.txt plus its include closure, plus
engine/vtengine.c for the host harness). Edit upstream in vtcon, then re-copy.
install/upupdate.c, install/updiff.[ch], tty/cpucheck.c, tty/bmsg.[ch] added from vtcon
main at 257e54e8 (the kit's upupdate).
copper/cband.[ch], copper/piccopper.[ch] added from vtcon main at e1f3ba31 (the bar band,
patina/copper.c).
tests/data/flat_glyph_golden.inc is newer here than in vtcon (Patina a746c2a, thin close cross);
keep it on re-copy until vtcon takes it.
