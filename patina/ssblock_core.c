/* PFP-4a: see ssblock_core.h. */
#include <string.h>
#include "ssblock_core.h"

static const char ssb_tag[] = ";BEGIN UP-Term ";
static const char ssb_end[] = ";END UP-Term ";

static int lc(int c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

/* the line [p, e) is exactly a followed by b */
static int line_is(const char *p, const char *e, const char *a, const char *b)
{
    size_t la = strlen(a), lb = strlen(b);
    return (size_t)(e - p) == la + lb && memcmp(p, a, la) == 0 && memcmp(p + la, b, lb) == 0;
}

static int runs_cmd(const char *p, const char *e, const char *cmd)
{
    size_t k, n = strlen(cmd);
    while (p < e && (*p == ' ' || *p == '\t'))
        p++;
    if (e - p >= 2 && lc((unsigned char)p[0]) == 'c' && p[1] == ':')
        p += 2;
    if (n == 0 || (size_t)(e - p) < n)
        return 0;
    for (k = 0; k < n; k++)
        if (lc((unsigned char)p[k]) != lc((unsigned char)cmd[k]))
            return 0;
    return p + n == e || p[n] == ' ' || p[n] == '\t';
}

static const char *line_end(const char *p, const char *e)
{
    const char *q = (const char *)memchr(p, '\n', (size_t)(e - p));
    return q ? q : e;
}

/* appends n bytes of s (and a '\n' when nl) to out; 0 when it does not fit */
static int put(char *out, size_t cap, size_t *at, const char *s, size_t n, int nl)
{
    if (*at + n + (size_t)nl > cap)
        return 0;
    memcpy(out + *at, s, n);
    *at += n;
    if (nl)
        out[(*at)++] = '\n';
    return 1;
}

size_t ssblock_add_cap(size_t n, const char *name, const char *const *lines, int nlines)
{
    size_t c = n + sizeof ssb_tag + sizeof ssb_end + 2 * strlen(name);
    int i;
    for (i = 0; i < nlines; i++)
        c += strlen(lines[i]) + 1;
    return c;
}

int ssblock_add(const char *in, size_t n, const char *name, const char *cmd, const char *const *lines, int nlines,
                char *out, size_t cap, size_t *outlen)
{
    const char *p = in, *e = in + n, *hit = 0, *le;
    size_t at = 0;
    int i;
    for (; p < e; p = le + 1) {
        le = line_end(p, e);
        if (line_is(p, le, ssb_tag, name))
            return SSB_SAME;
        if (!hit && runs_cmd(p, le, cmd))
            hit = p;
        if (le == e)
            break;
    }
    if (!hit)
        return SSB_NOLINE;
    if (!put(out, cap, &at, in, (size_t)(hit - in), 0) || !put(out, cap, &at, ssb_tag, sizeof ssb_tag - 1, 0) ||
        !put(out, cap, &at, name, strlen(name), 1))
        return SSB_FULL;
    for (i = 0; i < nlines; i++)
        if (!put(out, cap, &at, lines[i], strlen(lines[i]), 1))
            return SSB_FULL;
    if (!put(out, cap, &at, ssb_end, sizeof ssb_end - 1, 0) || !put(out, cap, &at, name, strlen(name), 1) ||
        !put(out, cap, &at, hit, (size_t)(e - hit), 0))
        return SSB_FULL;
    *outlen = at;
    return SSB_CHANGED;
}

int ssblock_del(const char *in, size_t n, const char *name, char *out, size_t cap, size_t *outlen)
{
    const char *p = in, *e = in + n, *le;
    size_t at = 0;
    int skip = 0, hit = 0;
    for (; p < e; p = le + 1) {
        le = line_end(p, e);
        if (line_is(p, le, ssb_tag, name) || line_is(p, le, ";BEGIN ", name))
            skip = hit = 1;
        else if (line_is(p, le, ssb_end, name) || line_is(p, le, ";END ", name))
            skip = 0;
        else if (!skip && !put(out, cap, &at, p, (size_t)(le - p) + (le < e), 0))
            return SSB_FULL;
        if (le == e)
            break;
    }
    if (!hit)
        return SSB_SAME;
    *outlen = at;
    return SSB_CHANGED;
}
