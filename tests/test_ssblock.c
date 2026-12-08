/* PFP-4a: patina-flat SSBLOCK's block editor (patina/ssblock_core.c), the rules of vtcon's instssblock.sh and unstartup.sh. */
#include <string.h>
#include "../patina/ssblock_core.h"
#include "harness.h"

static const char *body[] = { "If EXISTS Flat:patina-flat", "  Run >NIL: Flat:patina-flat BOOT", "EndIf" };
static const char ss[] = "C:SetPatch QUIET\nC:AddDataTypes REFRESH\nc:iprefsx\n  ipREFS  QUIET\nC:IPrefs\nLoadWB";
static const char block[] = ";BEGIN UP-Term Flat\nIf EXISTS Flat:patina-flat\n  Run >NIL: Flat:patina-flat BOOT\nEndIf\n"
                            ";END UP-Term Flat\n";

static int add(const char *in, size_t n, const char *cmd, char *out, size_t cap, size_t *len)
{
    return ssblock_add(in, n, "Flat", cmd, body, 3, out, cap, len);
}

static void s1_add_before_first_match(void)
{
    char out[512], want[512];
    size_t len = 0, cap = ssblock_add_cap(strlen(ss), "Flat", body, 3);
    CHECK(cap <= sizeof out);
    /* "c:iprefsx" is another command; "  ipREFS  QUIET" (blanks, any case, arguments) is the first IPrefs line */
    CHECK_INT(add(ss, strlen(ss), "IPrefs", out, cap, &len), SSB_CHANGED);
    strcpy(want, "C:SetPatch QUIET\nC:AddDataTypes REFRESH\nc:iprefsx\n");
    strcat(want, block);
    strcat(want, "  ipREFS  QUIET\nC:IPrefs\nLoadWB");
    CHECK_INT((int)len, (int)strlen(want));
    CHECK(memcmp(out, want, len) == 0);
    /* "C:" prefix on a last line without '\n' */
    CHECK_INT(add("Echo hi\nC:LoadWB", 16, "loadwb", out, sizeof out, &len), SSB_CHANGED);
    CHECK(len > 28 && memcmp(out, "Echo hi\n;BEGIN UP-Term Flat\n", 28) == 0 && memcmp(out + len - 9, "\nC:LoadWB", 9) == 0);
}

static void s2_add_idempotent_noline_full(void)
{
    char in[512], out[512];
    const char *other = ";BEGIN UP-Term Flat-Pens\n;END UP-Term Flat-Pens\nIPrefs\n";
    size_t len = 7;
    strcpy(in, "SetPatch\n");
    strcat(in, block);
    strcat(in, "IPrefs\n");
    CHECK_INT(add(in, strlen(in), "IPrefs", out, sizeof out, &len), SSB_SAME);
    CHECK_INT((int)len, 7);
    CHECK_INT(add("SetPatch\nIPrefsX\nLoadWB\n", 24, "IPrefs", out, sizeof out, &len), SSB_NOLINE);
    CHECK_INT(add("", 0, "IPrefs", out, sizeof out, &len), SSB_NOLINE);
    CHECK_INT(add(ss, strlen(ss), "IPrefs", out, 20, &len), SSB_FULL);
    /* ";BEGIN UP-Term Flat-Pens" is another block, not Flat */
    CHECK_INT(add(other, strlen(other), "IPrefs", out, sizeof out, &len), SSB_CHANGED);
}

static void s3_del(void)
{
    char in[512], out[512];
    size_t len = 0;
    strcpy(in, "SetPatch\n");
    strcat(in, block);
    strcat(in, "IPrefs\n;BEGIN Patina-Pens\nX\n;END Patina-Pens\n;BEGIN UP-Term Flat-Pens\nY\n;END UP-Term Flat-Pens\nEnd");
    CHECK_INT(ssblock_del(in, strlen(in), "Flat", out, sizeof out, &len), SSB_CHANGED);
    out[len] = 0;
    CHECK(strcmp(out, "SetPatch\nIPrefs\n;BEGIN Patina-Pens\nX\n;END Patina-Pens\n;BEGIN UP-Term Flat-Pens\nY\n;END UP-Term Flat-Pens\nEnd") == 0);
    /* unstartup.sh also takes ";BEGIN <name>" */
    CHECK_INT(ssblock_del(in, strlen(in), "Patina-Pens", out, sizeof out, &len), SSB_CHANGED);
    out[len] = 0;
    CHECK(strstr(out, "Patina-Pens") == 0 && strstr(out, "\nX\n") == 0 && strstr(out, "Flat-Pens\nY\n") != 0);
    CHECK_INT(ssblock_del(in, strlen(in), "Patina-Flat", out, sizeof out, &len), SSB_SAME);
    CHECK_INT(ssblock_del(in, strlen(in), "Flat", out, 10, &len), SSB_FULL);
    /* ADD then DEL gives the file back byte for byte */
    CHECK_INT(add(ss, strlen(ss), "IPrefs", in, sizeof in, &len), SSB_CHANGED);
    CHECK_INT(ssblock_del(in, len, "Flat", out, sizeof out, &len), SSB_CHANGED);
    CHECK_INT((int)len, (int)strlen(ss));
    CHECK(memcmp(out, ss, len) == 0);
}

void suite_ssblock(void)
{
    s1_add_before_first_match();
    s2_add_idempotent_noline_full();
    s3_del();
}
