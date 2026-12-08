up-patina: Patina, the UP-Term Workbench desktop layer, for AmigaOS 3

Needs up-term.lha 1.2 or newer, and up-flat.lha installed first (Flat brings the flat look, the themes and the icon
sets; the install stops with a message if Flat is missing). See Flat's own README for those.

Install copies Patina, patina-menu, patina-index, amnotify and AmTile to UP-Term:bin, bar.conf to ENVARC:Patina
(and ENV:Patina), the manual page to UP-Term:share/man/man1, and two icons, Patina and patina-index, to
SYS:WBStartup so Patina starts at boot. Over an up-patina 1.2 install it also deletes the old copies of Flat's
files under UP-Term:.

Keys: type "man patina" in a Shell for the Left Amiga key list and what each key does.

Status bar: its settings are in ENVARC:Patina/bar.conf. Install writes bar.conf only when none exists, so your
edits survive an update. Edit it with any text editor; "man patina" lists the settings.

Uninstall (beside Install) quits Patina, removes the five programs, the manual page and the two WBStartup icons.
Flat stays (it has its own Uninstall). Your settings (ENVARC:Patina/bar.conf and your own themes) stay.
