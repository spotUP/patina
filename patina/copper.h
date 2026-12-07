/* copper.h -- the bar's copper band (PATINA-COPPER-BANDS steps 2-3): on a native screen of up to 32 colours the
   bar's lines carry its theme colours through a piccopper slot; elsewhere it draws with the nearest stock pens. */
#ifndef PATINA_COPPER_H
#define PATINA_COPPER_H
#include <intuition/intuition.h>

/* the AM-COPPER setting (0 off, 1 bar, 2 bar+title, 3 bar+title+backdrop); takes effect at the next cop_bar */
void cop_want(int setting);
/* sets or refreshes the band under win (the bar) and the pens it draws with; cheap when nothing moved.
   Returns 1 when the pens changed and the bar must repaint. */
int cop_bar(struct Window *win);
/* drops the band; call before the bar's window closes */
void cop_close(void);
/* COP_* code for STATUS copper= */
long cop_status(void);
#endif
