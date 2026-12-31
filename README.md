# MegaHack Mobile — PC-inspired mobile menu

Android64 Geode mod project for Geometry Dash 2.2091.

## Launcher and menu
- The supplied `mh_logo.png` is used as a floating menu button at the bottom-left during gameplay.
- Tap the logo once to open the menu; tap it again to close the menu.
- The menu uses a dark, multi-column PC-inspired layout with a pink header and open/close animation.

## Prototype features
- Noclip-style death prevention toggle (not true collision bypass).
- Adjustable scheduler speed control (0.25x–3.0x).
- Category headings and placeholder entries for the requested sections.

## Important limitations
This is an original PC-inspired interface, not an exact copy of Mega Hack's proprietary interface or code.
Most category entries are visual placeholders, not implemented hacks. Only the listed prototype controls have behavior.
The source has the two-argument PlayLayer::init signature reported by the Geometry Dash 2.2091 bindings, but this revision has not been compiled or tested. Run GitHub Actions and share any errors.
