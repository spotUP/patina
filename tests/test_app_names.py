#!/usr/bin/env python3
"""PATINA-ENVARC-OVERRIDE: upcore/config/app_names.h defaults to Patina's names for its own files and
to Winner's for the window manager's port and app, icon and clip files, and -DAPP_NAME/-DAPP_ENV_DIR/-DAPP_PORT
on the compiler line move the ENV/ENVARC paths, message ports and window titles (Winner builds this core that way);
the look's theme drawer (APP_LOOK_DIR) stays Patina, and -DMN_PATINA_BIN moves the WM binary patina-gui probes.
Compiles a probe against clips_core.h, menusrv_core.h and upcore/config/win_core.c twice: plain and overridden."""
import os, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
PROBE = r'''
#include <stdio.h>
#include "patina/clips_core.h"
#include "patina/menusrv_core.h"
#include "patina/menu_core.h"
#include "patina/index_core.h"
#include "render/gthemes_core.h"
int win_is_patina(const char *title);
int main(int argc, char **argv)
{
    (void)argc;
    printf("%s|%s|%s|%s|%d|%d|%s|%s|%s\n", CLIPS_PATH, MS_PORT, GS_PORT, IX_CACHE_PATH,
           win_is_patina(argv[1]), win_is_patina("Patina"), GT_USER_DIR, GT_ENV_DIR, MN_PATINA_BIN);
    return 0;
}
'''
CASES = [
    ([], 'Patina', 'ENV:Winner/clips|WINNER.MENUSRV|WINNER.GUISRV|ENVARC:Winner/apps|1|1|'
     'ENVARC:Patina/themes|ENV:Patina/themes|UP-Term:bin/Winner'),
    (['-DAPP_NAME="Winner"', '-DAPP_ENV_DIR="Winner"', '-DAPP_PORT="WINNER"',
      '-DMN_PATINA_BIN="UP-Term:bin/Winner"'], 'Winner bar',
     'ENV:Winner/clips|WINNER.MENUSRV|WINNER.GUISRV|ENVARC:Winner/apps|1|0|'
     # the look's theme drawer stays Patina's whatever APP_ENV_DIR says
     'ENVARC:Patina/themes|ENV:Patina/themes|UP-Term:bin/Winner'),
]


def main():
    cc = os.environ.get('CC', 'cc')
    with tempfile.TemporaryDirectory() as d:
        src = os.path.join(d, 'probe.c')
        open(src, 'w').write(PROBE)
        for defs, title, want in CASES:
            exe = os.path.join(d, 'probe')
            subprocess.run([cc, '-std=c89', '-Wall', '-Werror', '-I', ROOT, '-I', os.path.join(ROOT, 'upcore')] + defs +
                           ['-o', exe, src, os.path.join(ROOT, 'upcore', 'config', 'win_core.c')], check=True)
            got = subprocess.run([exe, title], capture_output=True, text=True, check=True).stdout.strip()
            if got != want:
                print('[ERROR] app_names %s: got %s, want %s' % (defs or 'defaults', got, want))
                return 1
    print('[OK] app_names defaults and -D override')
    return 0


if __name__ == '__main__':
    sys.exit(main())
