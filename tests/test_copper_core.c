/* test_copper_core.c -- host test of patina/copper_core.c (the bar band's pen pick and band build);
   `make test ONLY=copper` */
#include <stdio.h>
#define PCP_HOST
#include "../upcore/copper/piccopper.c"
#include "../upcore/copper/cband.c"
#include "../patina/copper_core.c"

static int fails;
static void check(int ok, const char *what) { if (!ok) { fails++; printf("[ERROR] %s\n", what); } }

static long d2(ULONG a, ULONG b)
{
    long dr = (long)((a >> 16) & 255) - (long)((b >> 16) & 255), dg = (long)((a >> 8) & 255) - (long)((b >> 8) & 255),
         db = (long)(a & 255) - (long)(b & 255);
    return dr * dr + dg * dg + db * db;
}

static struct PcpEnt e[1024];

int main(void)
{
    /* stock: grey, black, white, blue (the 4-colour Workbench) */
    static const ULONG stock[4] = {0xaaaaaa, 0x000000, 0xffffff, 0x6688bb};
    static const ULONG exact[3] = {0xaaaaaa, 0x000000, 0x6688bb}, theme[3] = {0x202830, 0xe0e0e0, 0xff8800};
    unsigned char pen[3];
    LONG n, i;
    n = cop_plan(exact, 3, stock, 4, d2, 200, 211, 0, pen, e, 1024);
    check(n == 0 && pen[0] == 0 && pen[1] == 1 && pen[2] == 3, "stock colours: their own pens, no band");
    n = cop_plan(theme, 3, stock, 4, d2, 200, 211, 0, pen, e, 1024);
    check(n == 12 * 3 && pcpValid(e, n), "theme colours: 3 pens on 12 lines, valid");
    check(pen[0] != pen[1] && pen[1] != pen[2] && pen[0] != pen[2], "theme colours: a pen each");
    for (i = 1; i < 3; i++) check(e[i].reg > e[i - 1].reg, "band: a line's pens ascend");
    check(e[0].line == 200 && e[n - 1].line == 211, "band: covers the bar's lines");
    n = cop_plan(theme, 3, stock, 2, d2, 200, 211, 0, pen, e, 1024);
    check(n >= 0 && pcpValid(e, n) && (n == 0 || n % 12 == 0), "2 pens: a shared pen, still valid");
    check(cop_plan(theme, 3, stock, 4, d2, 200, 211, 0, pen, e, 10) == -1, "too small a cap is refused");
    check(cop_plan(theme, COP_MAXC + 1, stock, 4, d2, 200, 211, 0, pen, e, 1024) == -1, "too many colours refused");
    n = cop_plan(theme, 3, stock, 4, d2, 201, 210, 1, pen, e, 1024);
    check(n > 0 && pcpValid(e, n) && e[0].line == 200 && e[n - 1].line == 211, "lace: whole line pairs");
    if (fails) { printf("[ERROR] test_copper_core: %d failed\n", fails); return 1; }
    printf("[OK] test_copper_core\n");
    return 0;
}
