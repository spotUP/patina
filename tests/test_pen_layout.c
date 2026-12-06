/* MODE-PEN-LAYOUT (v1.1.1, S10-EMBOSS-INVERTED): for every shipped theme, the palette.prefs desk_palette writes keeps the stock
 * Workbench pen order (pen 1 darker than pen 0, pen 2 lighter) at 4, 8 and 16 colours, so 4-colour icons, window bevels and DOpus
 * borders are not inverted; SHINEPEN is lighter than BACKGROUNDPEN, SHADOWPEN darker, and TEXTPEN keeps the v1.1 contrast. */
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include "../render/desk_core.h"
#include "harness.h"

#define PL_BODY (26 + 8)   /* FORM + PRHD (desk_core.c DK_HDR), then the PALT chunk header */
#define PL_COLORS 144
#define PL_4PENS 16
#define PL_8PENS 80

static int entry_luma(const unsigned char *pal, int entry)
{
    const unsigned char *e = pal + PL_BODY + PL_COLORS + 8 * entry;
    return gt_luma(((uc_u32)e[2] << 16) | ((uc_u32)e[4] << 8) | e[6]);
}

static int slot_pen(const unsigned char *pal, int depth, int slot)
{
    const unsigned char *p = pal + PL_BODY + (depth <= 2 ? PL_4PENS : PL_8PENS) + 2 * slot;
    return (p[0] << 8) | p[1];
}

/* strict order, except where the face sits at the luma end (white.theme, vantablack) and nothing can be beyond it */
static int above(int hi, int face) { return face >= 255 ? hi >= face : hi > face; }
static int below(int lo, int face) { return face <= 0 ? lo <= face : lo < face; }

static void check_theme(const char *name, const gtheme *t)
{
    unsigned char pens[DK_SLOTS], pal[DK_PALETTE_SIZE];
    int depth, l0, l1, l2, ok;
    gt_roles r;
    gt_roles_of(t, &r);
    desk_pen_set_light(t->light);   /* gt_dos_load_current does this for the current theme */
    desk_pens_for(desk_pen_light(), 0, pens);          /* flat off: the bevel pens are real */
    for (depth = 2; depth <= 4; depth++) {
        int bg, shine, shadow, text;
        CHECK_INT(desk_palette(t, 0, depth == 2 ? 4 : 8, pens, pal, sizeof pal), DK_PALETTE_SIZE);
        l0 = entry_luma(pal, 0);
        l1 = entry_luma(pal, 1);
        l2 = entry_luma(pal, 2);
        ok = below(l1, l0) && above(l2, l0);
        if (!ok)
            printf("  %s depth %d: pen1 %d pen0 %d pen2 %d\n", name, depth, l1, l0, l2);
        CHECK(ok);
        bg = slot_pen(pal, depth, DK_BACKGROUND);
        shine = slot_pen(pal, depth, DK_SHINE);
        shadow = slot_pen(pal, depth, DK_SHADOW);
        text = slot_pen(pal, depth, DK_TEXT);
        CHECK(bg < 4 && shine < 4 && shadow < 4 && text < 4);   /* every bevel and text pen is a stock entry 0-3, at every depth */
        if (bg < 4 && shine < 4 && shadow < 4 && text < 4) {
            const unsigned char *e = pal + PL_BODY + PL_COLORS + 8 * text, *b = pal + PL_BODY + PL_COLORS + 8 * bg;
            uc_u32 tc = ((uc_u32)e[2] << 16) | ((uc_u32)e[4] << 8) | e[6], bc = ((uc_u32)b[2] << 16) | ((uc_u32)b[4] << 8) | b[6];
            CHECK(above(entry_luma(pal, shine), entry_luma(pal, bg)));
            CHECK(below(entry_luma(pal, shadow), entry_luma(pal, bg)));
            /* v1.1 drew TEXTPEN in the text role on the surface role: the new layout must not lose contrast */
            CHECK(gt_contrast(tc, bc) >= gt_contrast(r.c[GR_TEXT], r.c[GR_SURFACE]));
        }
    }
}

static void test_shipped_themes_keep_stock_pen_order(void)
{
    DIR *d = opendir("dist/patina-themes");
    struct dirent *e;
    static char buf[UC_MAX_FILE];
    int n = 0;
    CHECK(d != NULL);
    if (!d)
        return;
    while ((e = readdir(d)) != NULL) {
        char path[512];
        FILE *f;
        long len;
        gtheme t;
        size_t l = strlen(e->d_name);
        if (l < 7 || strcmp(e->d_name + l - 6, ".theme"))
            continue;
        snprintf(path, sizeof path, "dist/patina-themes/%s", e->d_name);
        if (!(f = fopen(path, "rb")))
            continue;
        len = (long)fread(buf, 1, sizeof buf, f);
        fclose(f);
        gt_builtin(&t);
        gt_parse(buf, len, &t);
        check_theme(e->d_name, &t);
        n++;
    }
    closedir(d);
    desk_pen_set_light(0);
    CHECK(n >= 10);
}

static void test_layout_table_round_trips(void)
{
    int light, role;
    for (light = 0; light <= 1; light++)
        for (role = DK_BG; role < DK_ROLES; role++)
            if (!(light && role == DK_GREEN))
                CHECK_INT(desk_pen_role(light, desk_role_pen(light, role)), role);
    CHECK_INT(desk_role_pen(1, DK_FG), 1);
    CHECK_INT(desk_pen_role(1, 2), DK_SHINE_ROLE);
    CHECK_INT(desk_role_pen(0, DK_DARKER), 1);
    CHECK_INT(desk_role_pen(0, DK_FG), 2);
}

void suite_pen_layout(void)
{
    test_shipped_themes_keep_stock_pen_order();
    test_layout_table_round_trips();
}
