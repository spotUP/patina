/* app_names.h - the app-identity names the shared core puts in ENV/ENVARC paths,
 * window titles and message-port names. Defaults are Patina's; a product that
 * vendors this core (Dovetail) overrides them on the compiler line, e.g.
 *   -DAPP_NAME='"Dovetail"' -DAPP_ENV_DIR='"Dovetail"' -DAPP_PORT='"DOVETAIL"'
 * APP_LOOK_DIR is not overridable. Every use concatenates string literals, so the result stays a compile-time constant. */
#ifndef UPCORE_APP_NAMES_H
#define UPCORE_APP_NAMES_H

#ifndef APP_NAME
#define APP_NAME "Patina"        /* window titles and user-facing messages */
#endif
#ifndef APP_ENV_DIR
#define APP_ENV_DIR "Patina"     /* the drawer under ENV: and ENVARC: */
#endif
#ifndef APP_PORT
#define APP_PORT "PATINA"        /* ARexx host and message-port prefix */
#endif

#define APP_ENV    "ENV:" APP_ENV_DIR
#define APP_ENVARC "ENVARC:" APP_ENV_DIR

/* The look's drawer (themes, screen-themes, desk-original, pending-revert). Fixed on purpose, not tied to APP_ENV_DIR:
 * the look (Patina) owns these files, and a product that renames its own drawer still reads and writes the look's. */
#define APP_LOOK_DIR    "Patina"
#define APP_LOOK_ENV    "ENV:" APP_LOOK_DIR
#define APP_LOOK_ENVARC "ENVARC:" APP_LOOK_DIR

#endif
