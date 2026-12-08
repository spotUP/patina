/* gthemes_cur_dos: the small DOS half of the theme loader (read a theme file, name the current theme, load it), split out of
 * gthemes_dos.c so patina-flat can read the current theme at its start (FLAT-BOOT-THEME-FIELDS) without linking the
 * Directory Opus, Workbench-pen and requester code of gthemes_dos.c. Declarations: gthemes_dos.h. */
#include <string.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include "gthemes_dos.h"
#include "config/amconf_dos.h"

long gt_dos_read(void *ctx, const char *path, char *buf, long cap)
{
    struct Process *me = (struct Process *)FindTask(0);
    APTR oldwin = me->pr_WindowPtr;
    BPTR f;
    LONG got;
    (void)ctx;
    me->pr_WindowPtr = (APTR)-1;    /* PFP-3b: an absent Flat: or UP-Term: assign is a missing theme, not a requester */
    f = Open((STRPTR)path, MODE_OLDFILE);
    me->pr_WindowPtr = oldwin;
    if (!f)
        return -1;
    got = Read(f, buf, cap);
    Close(f);
    return got < 0 ? 0 : got;
}

static int gt_quiet_list(const char *dir, void (*add)(void *ud, const char *file), void *ud)
{
    struct Process *me = (struct Process *)FindTask(0);
    APTR oldwin = me->pr_WindowPtr;
    int r;
    me->pr_WindowPtr = (APTR)-1;
    r = amconf_dos_io()->list(dir, add, ud);
    me->pr_WindowPtr = oldwin;
    return r;
}

const amconf_io *gt_dos_io(void)
{
    static amconf_io io;
    if (!io.read) {
        io = *amconf_dos_io();
        io.read = gt_dos_read;
        io.list = gt_quiet_list;
    }
    return &io;
}

void gt_dos_load(const char *name, gtheme *out)
{
    gt_load(gt_dos_read, 0, name, out);
}

void gt_dos_current(char *out, int cap)
{
    am_prefs *ap;
    const char *v;
    ap = amconf_borrow();
    v = ap->val[AM_GTHEME];
    if (!*v || (int)strlen(v) >= cap)
        v = GT_DEFAULT;
    strcpy(out, v);
    amconf_return(ap);
}

void gt_dos_load_current(gtheme *out)
{
    char name[GT_NAME];
    gt_dos_current(name, sizeof name);
    gt_dos_load(name, out);
    desk_pen_set_light(out->light); /* MODE-PEN-LAYOUT: the theme-less pen maps follow the current theme's mode */
}
