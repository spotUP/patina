/* copper.c -- see copper.h. The pure pick and band build live in copper_core.c. */
#include <exec/types.h>
#include <graphics/gfx.h>
#include <graphics/view.h>
#include <intuition/intuition.h>
#include <intuition/screens.h>
#include <proto/graphics.h>
#include <string.h>
#include "copper.h"
#include "copper_core.h"
#include "copper/piccopper.h"
#include "themewin.h"
#include "menu_theme.h"
#include "render/gthemes_core.h"

#define COP_CAP 1024  /* entries: 3 pens x (bar lines, LACE pairs rounded up); a 300-line bar still fits */
#define COP_NC 3      /* the bar's roles: background, text, accent */

static const int g_role[COP_NC] = { MT_BG, MT_TEXT, MT_THEME_ACCENT };
static int g_want;
static long g_code = COP_OFF;
static WORD g_slot = -1;
static struct Screen *g_cscr;
static ULONG g_key[COP_NC + 4]; /* the last plan's inputs: colours, top, bottom, lace, stock sum */
static struct PcpEnt g_ent[COP_CAP];

static long dist(ULONG a, ULONG b) { return (long)gt_rgb_dist2((uc_u32)a, (uc_u32)b); }

void cop_want(int setting) { g_want = setting; }
long cop_status(void) { return g_code; }

void cop_close(void)
{
    if (g_slot >= 0)
        pcpClose(g_slot);
    g_slot = -1;
    g_cscr = 0;
    memset(g_key, 0, sizeof g_key);
    tw_override(0, 0);
}

/* the bar falls back to the theme's pens; returns 1 when it drew with copper pens before */
static int fall_back(long code)
{
    int was = g_code == COP_ON;
    if (g_slot >= 0 || g_cscr || was)
        cop_close();
    g_code = code;
    return was;
}

int cop_bar(struct Window *win)
{
    struct Screen *scr;
    struct BitMap *bm;
    ULONG tab[32 * 3], stock[32], want[COP_NC], key[COP_NC + 4];
    unsigned char pen[COP_NC];
    long pens[MT_ROLES];
    WORD depth, n, i, lace;
    LONG ne, r;
    if (!win)
        return 0;
    scr = win->WScreen;
    if (!g_want)
        return fall_back(COP_OFF);
    bm = scr->RastPort.BitMap;
    depth = (WORD)GetBitMapAttr(bm, BMA_DEPTH);
    if (!(GetBitMapAttr(bm, BMA_FLAGS) & BMF_STANDARD) || depth < 1 || depth > 5)
        return fall_back(COP_NOTNATIVE);
    n = (WORD)(1 << depth);
    GetRGB32(scr->ViewPort.ColorMap, 0, (ULONG)n, tab);
    lace = (scr->ViewPort.Modes & LACE) ? 1 : 0;
    memset(key, 0, sizeof key);
    for (i = 0; i < n; i++) {
        stock[i] = ((tab[i * 3] >> 24) << 16) | ((tab[i * 3 + 1] >> 24) << 8) | (tab[i * 3 + 2] >> 24);
        key[COP_NC + 3] = key[COP_NC + 3] * 31 + stock[i];
    }
    for (i = 0; i < COP_NC; i++)
        key[i] = want[i] = (ULONG)tw_rgb(g_role[i]);
    key[COP_NC] = (ULONG)win->TopEdge;
    key[COP_NC + 1] = (ULONG)(win->TopEdge + win->Height - 1);
    key[COP_NC + 2] = (ULONG)lace;
    if (scr == g_cscr && !memcmp(key, g_key, sizeof key))
        return 0; /* nothing moved */
    if (g_slot >= 0 && scr != g_cscr)
        cop_close();
    if (g_slot < 0) {
        g_slot = pcpOpen(&scr->ViewPort);
        if (g_slot < 0)
            return fall_back(COP_NOSLOT); /* piccopper full: STATUS copper=2, nearest stock pens */
        g_cscr = scr;
    }
    ne = cop_plan(want, COP_NC, stock, n, dist, (WORD)key[COP_NC], (WORD)key[COP_NC + 1], lace, pen, g_ent, COP_CAP);
    r = ne < 0 ? PCP_FAIL : pcpSet(g_slot, g_ent, ne);
    if (r == PCP_FAIL || r == PCP_NOMEM)
        return fall_back(COP_FAIL);
    if (r != PCP_YIELD) /* YIELD: piccopper asks to wait; the next poll tick tries again */
        memcpy(g_key, key, sizeof key);
    for (i = 0; i < MT_ROLES; i++)
        pens[i] = -1;
    for (i = 0; i < COP_NC; i++)
        pens[g_role[i]] = pen[i];
    tw_override(win, pens);
    g_code = COP_ON;
    return 1;
}
