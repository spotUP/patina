/* PFP-4a: the marked startup block editor behind "patina-flat SSBLOCK" (the C twin of dist/instssblock.sh and vtcon's
 * dist/unstartup.sh). A block is ";BEGIN UP-Term <name>" .. body lines .. ";END UP-Term <name>".
 * Pure: no OS call, no allocation, no globals. Lines end in '\n'; a last line without one is kept byte for byte. */
#ifndef PATINA_SSBLOCK_CORE_H
#define PATINA_SSBLOCK_CORE_H

#include <stddef.h>

#define SSB_SAME 0      /* nothing to change: the block is already there (ADD) or absent (DEL); out untouched */
#define SSB_CHANGED 1   /* out holds the new file, *outlen bytes */
#define SSB_NOLINE 10   /* ADD: no line runs the before-command; out untouched */
#define SSB_FULL 20     /* out too small */

/* The out size ADD needs for an n-byte file: n + the block (plus two spare bytes). */
size_t ssblock_add_cap(size_t n, const char *name, const char *const *lines, int nlines);

/* Inserts the block before the first line that runs cmd: after leading blanks, cmd matched without regard to case,
 * with or without a "C:" prefix, alone or followed by a blank and arguments. SSB_SAME when ";BEGIN UP-Term <name>"
 * is a line of the file already. */
int ssblock_add(const char *in, size_t n, const char *name, const char *cmd, const char *const *lines, int nlines,
                char *out, size_t cap, size_t *outlen);

/* Removes every block named name, ";BEGIN UP-Term <name>" or ";BEGIN <name>" through the matching END line
 * (unstartup.sh's rule). out needs n bytes. */
int ssblock_del(const char *in, size_t n, const char *name, char *out, size_t cap, size_t *outlen);

#endif
