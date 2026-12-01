---
date: 2026-11-30
topic: Patina adapting the OS 3.2 UI to pixel aspect (stretched vs square pixels)
ledger: PATINA-ASPECT-OS32
status: research done, no code changed, no rig used
---

# Patina + OS 3.2 UI settings per pixel aspect

Sources: NDK 3.2R4 (`vtcon/vendor/ndk-3.2r4-Include_H`, `~/Code/Reference/NDK3.2R4/ReleaseNotes`), owner's 3.2 tree
(`~/Downloads/AmigaOS-3.2-full (1)`, the rig `--os32` source, `vtcon/tools/rig/README.md:23`), its IControl editor strings
and `Locale/Help/english/Sys/Prefs/icontrol.help.Z`, and Patina sources under `vtcon/patina`, `vtcon/render`.
[V] = verified at the cited place, [U] = unverified (knowledge or inference).

## Headline

OS 3.2 Intuition already has an **automatic per-screen aspect mode** for window border gadgets: "Square Proportional Look"
(50/67/75/100 % of title bar), "sizes computed relative to both the window titlebar height and the actual proportions of
screen pixels ... applies to all resolutions, including low res and super high res with or without interlacing"
[V intuition-RelNotes:564-571]. So for borders Patina does **not** need to switch settings per resolution: pick that mode
once on 3.2 and Intuition adapts every screen itself (Workbench and app screens). Per-resolution switching only earns its
keep for the few settings that are in plain pixels (title bar extra height, fonts) and for Patina's own drawing (already done).

## 1. OS 3.2 settings that change the look per pixel aspect

| Setting | Where | What it does | Square (aspect_q8 256) | Tall 2:1 (512, PAL hires 640x256) |
|---|---|---|---|---|
| Right/Bottom Window Borders: Legacy / 18x14 (9:7) / 18x16 (9:8) / 18x18 (1:1) | `icontrol.prefs` ICTL `ic_Flags` ICF_CORRECT_RATIO (bit 5) + ICF_RATIO_MASK bits 17-18 (9_7=0, 9_8=1, 1_1=2, 8_9=3) [V prefs/icontrol.h:56-83]; needs intuition 47.28+ [V IControl-RelNotes:90-91, intuition-RelNotes:330-335] | horizontal border thickness 2/3/4/4 px, size gadget 18xN [V icontrol.help:64-81] | 18x18 (1:1) or 18x16 | Legacy (bit 5 off). Fixed-pixel ratios look squashed on 2:1 [U, follows from the px sizes] |
| Square Proportional Look 50/67/75/100 % of title bar | `icontrol.prefs` ICTL, encoding [U]: most likely `ic_GUIGeometry[4]` (header only says "Titlebar and border geometry", prefs/icontrol.h:52) | border gadget size from title height AND pixel proportions, every resolution [V intuition-RelNotes:564-571, icontrol.help:83-85] | any % | same setting works; this is the per-aspect auto mode |
| Title Bar Extra Height: Screen 0..16, Window 0..16 px | `ic_GUIGeometry` [V for window byte 1: Patina writes it, render/desk_core.c:1085-1099, desk_core.h:198-204; screen byte index U] | adds pixels to screen/window title bars [V icontrol.help:87-95]; width of title gadgets not scaled [V intuition-RelNotes:573-577] | +2..+4 reads well with bigger fonts [U] | 0 (each pixel is a tall row; +n is twice as visible) [U] |
| GUI exception list (IEXC chunks): Compatible Title Bar Height / Compatible Window Borders | `icontrol.prefs` IEXC chunks [V prefs/icontrol.h:89-95, IControl-RelNotes:132-147] | per program/screen opt-out of the above | user's own; Patina must pass them through (it does, desk_core.h:192-195) | same |
| Fonts: Workbench, System (screen), Icon | `font.prefs` (prefs/font.h) [V file exists]; Patina already writes it (menu_theme.c:151, desk_dos.c) | text height in rows | larger size (e.g. 11-13) [U] | 8 px Topaz-class (rows are tall) [U] |
| Screen bar / menu contour (BARCONTOURPEN) | DrawInfo pens, DRI_VERSION 3 [V intuition-RelNotes:378-393] | 3D vs flat menu edges, 1 px lines | 1 px fine | 1 px horizontal lines look thin on 2:1 [U]; colour only, no aspect knob |
| Pointer resolution | `pointer.prefs`, POINTERYRESN_HIGHASPECT / SCREENRESASPECT [V intuition/pointerclass.h:91-113] | pointer doubled vertically on tall-pixel screens | SCREENRESASPECT handles both [U] | same |
| ScreenMode | `screenmode.prefs` (prefs/screenmode.h); help shows "Pixel Aspect" [V screenmode.help:39-40] | the input, not a look setting | | |

No other 3.2 prefs editor (Workbench, ReAction, WBPattern, Pointer) exposes an aspect knob [V grep of the help files: only
screenmode.help mentions pixel aspect]. ReAction/bevel images follow Intuition's frames [U].

## 2. Detection

- Patina's one per-screen aspect source already exists: `menu_screen_aspect()` `vtcon/patina/menu_font.c:17-27`
  (GetVPModeID -> GetDisplayInfoData DTAG_DISP -> Resolution x/y), mapped by `flat_side_px()` `vtcon/render/flat_core.c:1647`
  (1 square, 2 hires, 4 superhires) [V]. Use it; do NOT pull in up-mcc. up-mcc's `up_pixel_aspect_q8()`
  (`~/Code/UpRough/makerelease/amiga/vendor/up-mcc/src/up_metrics.c:53-61`, fed from `dri_Resolution` at `src/mui_aa_draw.c:334`)
  computes the same thing from the same DisplayInfo ticks (22x44 -> 512) but lives in another repo [V]. If a q8 value is
  wanted, it is `ry*256/rx` on menu_screen_aspect's output: one line, not a second lookup.
- When: Patina has **no ScreenNotify** [V flat.c:4604-4606 comment]. Screen changes are seen by the 1 s tick comparing the
  WB screen pointer and depth (pens_sync, flat.c:4600-4612) and by `aspect_update` keyed per screen + mode ID
  (flat.c:2500-2526, called from flat.c:4833) [V]. wbmode.c polls `screenmode.prefs` vs the screen on the same tick
  (wbmode_core.h:1-5) [V]. Hook point: the place aspect_update notes a new mode ID for the Workbench screen, plus theme apply
  (desk_dos_apply, desk_dos.c:747-842).

## 3. How to apply, live vs restart

- Write path exists: `dk_icontrol` (desk_dos.c:228-240) reads ENV:/ENVARC: `Sys/icontrol.prefs`, `desk_icontrol`
  (render/desk_core.c:1101-1158) keeps every chunk (IEXC too), sets ICF_VERSIONED, version 2, and the 4 geometry bytes;
  snapshot/restore and "is ours" logic in desk_icontrol_decide/is_ours (desk_core.h:308-314) [V]. Adding ic_Flags ratio bits
  is a small extension of the same writer.
- Live: writing ENV:Sys/icontrol.prefs -> IPrefs change notice -> SetPrefs/IControl update; IPrefs resets the Workbench
  when the aspect setting changes [V IPrefs-RelNotes:188-193; Patina's own note "every IPrefs-watched ENV: write resets the
  Workbench", desk_dos.c:180-185]. Border/title changes apply to windows opened after the change [U; Intuition sizes borders
  at OpenWindow]. Workbench windows come back right through the reset; other apps' open windows keep old borders until reopened [U].
- No reboot on 3.2 with IPrefs running, except under Directory Opus: Patina's rule is ENVARC: only while DOpus runs
  (dk_arc_only, desk_dos.c:178-196, AGA-BOOT-DEADLOCK), so there the change lands at next boot [V].
- No public live API for these settings besides SetPrefs-through-IPrefs [U]; IntuitionControlA() exists (intuition-RelNotes:328)
  but its tags are undocumented in the local NDK [U, not grepped further].

## 4. What Patina does today, and the smallest plan

Today [V]: Patina's own drawing is fully aspect-aware (flat.c FLAT-ASPECT-BORDERS 2500-2526, S69-ARROW/KNOB-ASPECT
flat_glyph.c:152,224,329; gui.c:2135-2139; dopustb_dos.c:31-62; menu_geom.c:6). For the OS settings it writes only
`ic_GUIGeometry` byte 1 = theme bar height - 11 (thin = -1) (desk_core.c:1085-1099), **with no aspect input**, and font.prefs
with no aspect input. It never touches the ratio bits.

Smallest plan:
1. **Map the bytes first (one rig turn, owner-free):** on `--os32`, save IControl with each Appearance option (Legacy, 9:7,
   9:8, 1:1, 50/67/75/100 %, screen +4, window +4) and diff `ENVARC:Sys/icontrol.prefs` ICTL bytes 20-37. Without this the
   "Square Proportional" encoding stays [U]. Record in this file.
2. On intuition.library >= 47 (exact minor for proportional mode [U], between 47.29 and 47.40 per intuition-RelNotes:399-601):
   desk_icontrol sets the proportional mode (e.g. 67 %) once at theme apply. That alone makes borders right on square
   and 2:1 screens, so no per-mode rewrite and no WB-reset loop.
3. Make the title bar extra height aspect-aware in desk_geometry_bar: pass `flat_side_px` of the WB screen and use
   `up_rows`-style rounding (bar_height in visual px / side). One new argument, one test row in tests/test_desk.c.
4. Only if 2 is not enough: on a WB mode-ID change seen by aspect_update, re-run desk_icontrol_decide; it already returns
   DK_IC_NONE when bytes match, which is the loop guard (write -> IPrefs reset -> new screen -> same bytes -> no write).
5. Optional: font.prefs size per aspect (theme picks two sizes). Skip until asked.

Risks:
- OS 3.1 / 3.1.4: no ICF_VERSIONED/geometry/ratio support; 3.1.4 reads bit 5 as "1:1 size gadget using hires images"
  [V intuition-RelNotes:21-29, 45.4]; extra bytes are ignored by older IPrefs/Intuition [V IControl-RelNotes:143-147].
  Gate the ratio and proportional writes on intuition >= 47 (Patina already has a 47+ gate style: desk_pointer_editor_ok,
  desk_dos.c:225).
- User overrides: a user who set IControl Appearance by hand gets it overwritten. Reuse the snapshot/is-ours rule: write
  only when the live file is stock or Patina's own; else leave it and say so in the theme window.
- Every icontrol write resets the Workbench (closes/reopens WB windows) [V desk_dos.c:180-185]: never write on every tick,
  only on a real change; never while DOpus runs (ENVARC: only).
- Hard-coded apps look worse; the IEXC exception list exists for that and Patina must keep passing it through [V].
- Patina's own `bar_height` (title height) and the OS proportional gadget size interact: the border gadgets scale with
  the title height, so a theme's bar height now also sets gadget size on 3.2 [U, follows from help text].
