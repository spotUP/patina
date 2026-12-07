/* copper_core.h -- pure part of the bar's copper band (PATINA-COPPER-BANDS): pick pens for the bar's colours with
   cb_pick, build the band for the pens whose stock colour differs. Host-tested by tests/test_copper_core.c. */
#ifndef PATINA_COPPER_CORE_H
#define PATINA_COPPER_CORE_H
#include "copper/cband.h"

/* STATUS copper= values */
#define COP_OFF       0  /* setting off */
#define COP_ON        1  /* band set (or no band needed: every colour is in the stock palette) */
#define COP_NOSLOT    2  /* piccopper's 4 slots are taken; the bar uses the nearest stock pens */
#define COP_NOTNATIVE 3  /* RTG, truecolour or 64+ colours: no copper colour changes */
#define COP_FAIL      4  /* piccopper refused the band or ran out of memory */

#define COP_MAXC 8       /* most colours one band carries */

/* Picks a pen for each of the n wanted colours (pen_out) from the stock palette, then writes the band for lines
   y0..y1 into out: the pens whose stock colour differs from the wanted colour are set to it on those lines. A pen
   shared by two colours (pens ran out) carries the first one. Returns the entry count, 0 when no pen needs a change,
   -1 when n is too big or cap too small. */
LONG cop_plan(const ULONG *want, WORD n, const ULONG *stock, WORD pens, cb_dist_fn dist, WORD y0, WORD y1, WORD lace,
              unsigned char *pen_out, struct PcpEnt *out, LONG cap);
#endif
