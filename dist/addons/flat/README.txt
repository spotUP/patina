Flat: the flat look of Patina for the AmigaOS 3 Workbench, on its own

Contents: patina-flat (the flat look of windows, gadgets and icons), patina-icons (the icon applier), patina-gui
(the Flat Look settings and theme chooser), the colour themes and the Phosphor and Lucide icon sets.

To open the settings, run Flat:patina-gui (no argument needed; it opens the same window as patina-gui menu).

Needs no UP-Term: it installs on a plain Workbench. Install asks for one drawer (SYS:Flat unless you pick
another), copies everything there and assigns it as Flat:. It adds a Flat block to S:Startup-Sequence before IPrefs
(Assign Flat: to the drawer, then Flat:patina-flat BOOT; guarded: it runs only while the drawer holds patina-flat)
and a Flat-Pens block to S:User-Startup (Flat:patina-flat PENS before LoadWB). It takes out the Patina-Flat and
Patina-Pens blocks an up-patina 1.2 install left. upkg-winner (the Winner window manager) needs Flat and installs on top.

Uninstall (beside Install) stops patina-flat, takes both blocks out and deletes the files it copied. Your settings
(ENVARC:Patina/prefs and your own themes in ENVARC:Patina/themes) stay.
