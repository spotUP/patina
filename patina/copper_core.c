/* copper_core.c -- see copper_core.h */
#include "copper_core.h"

LONG cop_plan(const ULONG *want, WORD n, const ULONG *stock, WORD pens, cb_dist_fn dist, WORD y0, WORD y1, WORD lace,
              unsigned char *pen_out, struct PcpEnt *out, LONG cap)
{
    unsigned char bp[COP_MAXC];
    ULONG brgb[COP_MAXC];
    WORD i, k, m = 0;
    if (n > COP_MAXC)
        return -1;
    cb_pick(want, n, stock, pens, dist, pen_out);
    for (i = 0; i < n; i++) {
        if (stock[pen_out[i]] == want[i])
            continue;
        for (k = 0; k < m && bp[k] != pen_out[i]; k++)
            ;
        if (k < m)
            continue; /* shared pen: the first colour keeps it */
        /* insert in ascending pen order (one line's entries ascend) */
        for (k = m; k > 0 && bp[k - 1] > pen_out[i]; k--) {
            bp[k] = bp[k - 1];
            brgb[k] = brgb[k - 1];
        }
        bp[k] = pen_out[i];
        brgb[k] = want[i];
        m++;
    }
    return m ? cb_band(y0, y1, bp, brgb, m, lace, out, cap) : 0;
}
