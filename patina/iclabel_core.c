/* iclabel_core -- see iclabel_core.h. C89, no OS calls. */
#include <string.h>
#include <stddef.h>
#include "iclabel_core.h"
#include "render/iconpen_core.h"
#include "render/flat_core.h"
#include "render/aa_ink_rule.h"
#include "render/gthemes_core.h"   /* DK_ROLES */

int icl_aa_screen_ok(int depth)
{
    if (depth > 8)
        return 1;
    /* owner 2026-12-01: 16 colours (8 shade pens after DK_ROLES) still looks poor, so on from 32 colours */
    return depth >= 5 && (1L << depth) - DK_ROLES >= AA_INK_SHADES_LOW;
}

int icl_accept(int aa_on, int mode, int apen, int bpen, int x, int y, int w, int h, int il, int it, int ir, int ib)
{
    if (!aa_on)
        return 0;
    if (mode & (ICL_COMPLEMENT | ICL_INVERSVID))
        return 0;
    if (apen == bpen)
        return 0;
    if (w <= 0 || h <= 0 || w > ICL_MAXW || h > ICL_MAXH || (long)w * h > ICL_MAXPX)
        return 0;
    if (x < il || y < it || x + w - 1 > ir || y + h - 1 > ib)
        return 0;
    return 1;
}

static long icl_rgbdist(uint32_t a, uint32_t b)
{
    long dr = (long)((a >> 16) & 0xFF) - (long)((b >> 16) & 0xFF);
    long dg = (long)((a >> 8) & 0xFF) - (long)((b >> 8) & 0xFF);
    long db = (long)(a & 0xFF) - (long)(b & 0xFF);
    return dr * dr + dg * dg + db * db;
}

int icl_mask(int jam2, int exact, const uint32_t *before, const uint32_t *after, uint32_t apen, uint32_t bpen, int n,
             uint8_t *mask)
{
    int i, glyph = 0;
    for (i = 0; i < n; i++) {
        int g;
        if (jam2) {
            if (exact)
                g = after[i] == apen;
            else
                g = icl_rgbdist(after[i], apen) < icl_rgbdist(after[i], bpen);
        } else {
            g = after[i] != before[i];
        }
        mask[i] = (uint8_t)(g ? 1 : 0);
        glyph += g;
    }
    return glyph;
}

/* coverage of the empty pixel (x, y): how many inner glyph corners it sits in (S62-FLAT-RF-TX-BUDGET: per pixel keeps
 * icl_coverage's frame small; it runs inside the Text hook) */
static int icl_corners(const uint8_t *mask, int w, int h, int x, int y)
{
    const uint8_t *m = mask + y * w + x;
    int nn = y > 0 && m[-w], ss = y < h - 1 && m[w], ww = x > 0 && m[-1], ee = x < w - 1 && m[1];
    return (nn && ee) + (nn && ww) + (ss && ee) + (ss && ww);
}

int icl_coverage(const uint8_t *mask, int w, int h, uint8_t *cov)
{
    int x, y, i = 0, corners, partial = 0;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++, i++) {
            if (mask[i]) {
                cov[i] = 255;
                continue;
            }
            corners = icl_corners(mask, w, h, x, y);
            cov[i] = (uint8_t)(corners == 0 ? 0 : corners == 1 ? ICL_COV_ONE : ICL_COV_TWO);
            if (corners)
                partial++;
        }
    return partial;
}

int icl_fg(const uint8_t *mask, const uint32_t *after, int n, uint32_t *fg)
{
    int i;
    for (i = 0; i < n; i++)
        if (mask[i]) {
            *fg = after[i];
            return 1;
        }
    return 0;
}

int icl_blend_rgb(const uint8_t *cov, const uint32_t *after, uint32_t fg, int n, uint32_t *out)
{
    int i, blended = 0;
    for (i = 0; i < n; i++) {
        uint32_t a = after[i];
        if (cov[i] > 0 && cov[i] < 255) {
            out[i] = (uint32_t)ce_mix((vt_u32)(fg & 0xFFFFFFu), (vt_u32)(a & 0xFFFFFFu), cov[i]);
            blended++;
        } else {
            out[i] = a;
        }
    }
    return blended;
}

uint32_t icl_pen_target(uint32_t fg_rgb, uint32_t bg_rgb, int k, int n)
{
    return (uint32_t)ce_mix((vt_u32)fg_rgb, (vt_u32)bg_rgb, aa_ink_level(k, n));
}

int icl_pen_choice(int k, int n, int pen, long d_pen, long d_fg, long d_bg, int fgpen, int bgpen)
{
    if (pen >= 0 && aa_ink_shade_accept(d_pen, d_fg, d_bg))
        return pen;
    return 2 * k >= n + 1 ? fgpen : bgpen;
}

int icl_blend_pens(const uint8_t *cov, const uint32_t *after, int fgpen, int n, icl_pen_fn pen_for, void *u, int count,
                   uint32_t *out)
{
    int i, changed = 0;
    for (i = 0; i < count; i++) {
        uint32_t a = after[i];
        int c = cov[i], k, p;
        out[i] = a;
        if (c == 0 || c == 255)
            continue;
        k = aa_ink_index(c, n);
        if (k <= 0)
            continue;
        p = k >= n + 1 ? fgpen : pen_for(u, fgpen, (int)a, k);
        if (p >= 0 && (uint32_t)p != a) {
            out[i] = (uint32_t)p;
            changed++;
        }
    }
    return changed;
}

int icl_mask8(int jam2, const uint8_t *before, const uint8_t *after, int stride, int w, int h, int apen, uint8_t *mask)
{
    int x, y, fg = -1;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            int g = jam2 ? after[x] == apen : after[x] != before[x];
            mask[x] = (uint8_t)g;
            if (g && fg < 0)
                fg = after[x];
        }
        mask += w; after += stride; before += jam2 ? 0 : stride;
    }
    return fg;
}

/* The pen for an edge pixel over pen bg, c = 1 when more than one glyph corner reaches it. e->p keeps pen_for's answers over the
 * pen e->bg (-2 = not asked). */
static int edge_pen(icl_edge *e, int bg, int c)
{
    if (e->k[c] <= 0)
        return -1;
    if (bg != e->bg) {
        e->bg = bg;
        e->p[0] = e->p[1] = -2;
    }
    if (e->p[c] == -2)
        e->p[c] = e->k[c] >= e->n + 1 ? e->fgpen : e->pen_for(e->u, e->fgpen, bg, e->k[c]);
    return e->p[c];
}

/* One row of pixels: m its mask, up and dn the masks of the rows beside it */
static int edges_row8(icl_edge *e, uint8_t *px, const uint8_t *m, const uint8_t *up, const uint8_t *dn)
{
    int x, v, changed = 0;
    for (x = 0; x < e->w; x++) {
        if (m[x] || !(v = up[x] + dn[x]))
            continue;
        v *= (x > 0 && m[x - 1]) + (x < e->w - 1 && m[x + 1]);      /* the inner glyph corners the pixel sits in (icl_corners) */
        if (!v)
            continue;
        e->partial = 1;
        v = edge_pen(e, px[x], v > 1);
        if (v >= 0 && v != px[x]) {
            px[x] = (uint8_t)v;
            changed++;
        }
    }
    return changed;
}

int icl_edges8(icl_edge *e)
{
    static const uint8_t none[ICL_MAXW];    /* the rows above the first and below the last */
    const uint8_t *m = e->mask;
    int y, c, changed = 0;
    e->bg = -1; e->partial = 0;
    e->k[0] = aa_ink_index(ICL_COV_ONE, e->n); e->k[1] = aa_ink_index(ICL_COV_TWO, e->n);
    e->y0 = e->h; e->y1 = -1;
    for (y = 0; y < e->h; y++, m += e->w) {
        c = edges_row8(e, e->px + y * e->stride, m, y ? m - e->w : none, y < e->h - 1 ? m + e->w : none);
        if (!c)
            continue;
        if (e->y1 < 0)
            e->y0 = y;
        e->y1 = y;
        changed += c;
    }
    return e->partial ? changed : -1;
}

void icl_cache_clear(icl_pencache *c)
{
    memset(c, 0, sizeof(*c));
}

int icl_cache_find(const icl_pencache *c, int fgpen, int bgpen, int k, uint32_t fg_rgb, uint32_t bg_rgb)
{
    int i;
    for (i = 0; i < ICL_CACHE; i++) {
        const icl_pen_entry *e = &c->e[i];
        if (e->used && e->fgpen == fgpen && e->bgpen == bgpen && e->k == k)
            return e->fg_rgb == fg_rgb && e->bg_rgb == bg_rgb ? e->pen : -1;
    }
    return -1;
}

int icl_cache_has_room(const icl_pencache *c, int fgpen, int bgpen, int k)
{
    int i;
    for (i = 0; i < ICL_CACHE; i++)
        if (!c->e[i].used || (c->e[i].fgpen == fgpen && c->e[i].bgpen == bgpen && c->e[i].k == k))
            return 1;
    return 0;
}

int icl_cache_put(icl_pencache *c, int fgpen, int bgpen, int k, uint32_t fg_rgb, uint32_t bg_rgb, int pen, uint32_t pen_rgb,
                  int obtained, int *old_pen)
{
    int i, slot = -1;
    *old_pen = -1;
    for (i = 0; i < ICL_CACHE; i++) {
        icl_pen_entry *e = &c->e[i];
        if (e->used && e->fgpen == fgpen && e->bgpen == bgpen && e->k == k) {
            if (e->obtained)
                *old_pen = e->pen;
            slot = i;
            break;
        }
        if (!e->used && slot < 0)
            slot = i;
    }
    if (slot < 0)
        return 0;
    c->e[slot].fgpen = (int16_t)fgpen;
    c->e[slot].bgpen = (int16_t)bgpen;
    c->e[slot].k = (int16_t)k;
    c->e[slot].pen = (int16_t)pen;
    c->e[slot].fg_rgb = fg_rgb;
    c->e[slot].bg_rgb = bg_rgb;
    c->e[slot].pen_rgb = pen_rgb;
    c->e[slot].obtained = (uint8_t)(obtained ? 1 : 0);
    c->e[slot].used = 1;
    return 1;
}

int icl_cache_drain(icl_pencache *c, int *out)
{
    int i, n = 0;
    for (i = 0; i < ICL_CACHE; i++)
        if (c->e[i].used && c->e[i].obtained)
            out[n++] = c->e[i].pen;
    icl_cache_clear(c);
    return n;
}

int icl_cache_bind(icl_pencache *c, const void *screen, unsigned epoch)
{
    if (screen && c->screen == screen && c->epoch == epoch)
        return 0;
    icl_cache_clear(c);                 /* another identity: forget, never release */
    c->screen = screen;
    c->epoch = epoch;
    return 1;
}

int icl_cache_verify(icl_pencache *c, int (*is_free)(void *ctx, int pen), void *ctx)
{
    /* The same test as ip_any_free over the obtained pens, without gathering them into an array: this runs inside the Text
     * hook on the drawing task's stack (S62-FLAT-RF-TX-BUDGET). */
    int i, any = 0;
    const void *screen = c->screen;
    unsigned epoch = c->epoch;
    for (i = 0; is_free && !any && i < ICL_CACHE; i++)
        if (c->e[i].used && c->e[i].obtained)       /* a fg/bg pen the entry merely names is not ours to probe */
            any = is_free(ctx, c->e[i].pen);
    if (!any)
        return 0;
    icl_cache_clear(c);                 /* the pens went with the old ColorMap: forget, never release */
    c->screen = screen;
    c->epoch = epoch;
    return 1;
}

int icl_cache_recoloured(icl_pencache *c, uint32_t (*rgb_of)(void *ctx, int pen), void *ctx, int *out)
{
    int i, n = 0;
    for (i = 0; rgb_of && i < ICL_CACHE; i++)
        if (c->e[i].used && c->e[i].obtained && rgb_of(ctx, c->e[i].pen) != c->e[i].pen_rgb) {
            out[n++] = c->e[i].pen;
            c->e[i].used = 0;
        }
    return n;
}

int icl_cache_release(icl_pencache *c, const void *screen, unsigned epoch, int *out)
{
    int n = 0;
    if (screen && c->screen == screen && c->epoch == epoch)
        n = icl_cache_drain(c, out);
    icl_cache_clear(c);
    return n;
}

/* ---- TE-10.6a: per-screen pen caches ---- */
static void slot_reset(icl_pencache *c)
{
    icl_cache_clear(c);
    c->screen = 0;
    c->epoch = 0;
}

void icl_tab_init(icl_pentab *t)
{
    int i;
    for (i = 0; i < ICL_TAB_SLOTS; i++)
        slot_reset(&t->slot[i]);
}

icl_pencache *icl_tab_for(icl_pentab *t, const void *screen, unsigned epoch)
{
    int i = flat_ident_slot(t->slot, sizeof t->slot[0], offsetof(icl_pencache, screen), offsetof(icl_pencache, epoch), ICL_TAB_SLOTS,
                            screen, epoch, 1);
    if (i < 0)
        return 0;
    icl_cache_bind(&t->slot[i], screen, epoch);     /* a free slot takes the identity; the slot of that identity is unchanged */
    return &t->slot[i];
}

const icl_pencache *icl_tab_find(const icl_pentab *t, const void *screen, unsigned epoch)
{
    int i = flat_ident_slot(t->slot, sizeof t->slot[0], offsetof(icl_pencache, screen), offsetof(icl_pencache, epoch), ICL_TAB_SLOTS,
                            screen, epoch, 0);
    return i < 0 ? 0 : &t->slot[i];
}

int icl_tab_reap(icl_pentab *t, int (*is_open)(void *ctx, const void *screen, unsigned epoch), void *ctx)
{
    int i, n = 0;
    for (i = 0; i < ICL_TAB_SLOTS; i++)
        if (t->slot[i].screen && !is_open(ctx, t->slot[i].screen, t->slot[i].epoch)) {
            slot_reset(&t->slot[i]);
            n++;
        }
    return n;
}
