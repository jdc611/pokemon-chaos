# Project Chimera artwork library

Keep original art and derived assets together by Ling, separate from engine-specific generated graphics.

## Layout

- `lings/001-morfex/master/` — original reference and approved clean sprite sheet.
- `lings/001-morfex/battle/` — base_front.png, base_back.png, mod_front.png, mod_back.png; 64×64 indexed PNG, 15 visible colors plus transparency.
- `lings/001-morfex/portraits/` — base.png and mod.png; target 112×112 pending engine validation.
- `lings/001-morfex/previews/` — enlarged nearest-neighbor previews.

Use the same layout for future Lings. Preserve master art unchanged; derive game assets from it. One signature modification per Ling; no evolution. Keep engine integration separate and verify palettes and in-game rendering before release.

Morfex: Bulwark base; Energy Blades modification. Artwork files pending import.
