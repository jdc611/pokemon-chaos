# Native battle integration — Project Chimera

This is an integration in the existing engine, not a standalone viewer or alternate RPG. The original three partners have six debug-only records for testing the standard and modified visuals side by side. They share the species display name and are not evolutions. Do not use these IDs as a permanent save/progression model.

## Test in the existing engine
- Build the project from your authorized local source tree as you normally do.
- Boot normally. Use a disposable test save in normal/non-Ironmon mode. From the overworld, hold R and press START (existing debug-menu shortcut).
- First menu entry: **Chimera Battle Lab**. Select Morfex, Ursarok or Solraith, Base or Mod.
- The native single-battle engine shows the rear and front sprite of that exact variant together at level 25. Each has four temporary engine moves. All stats and types come from the approved Chimera catalogue. The test trainer is a generic Warden. The player party is restored on the normal exit callback; other save mutations are not guaranteed to be isolated. Avoid saving this test over a valued game.
- Idle motion is only a temporary OAM draw offset, with no changes to battle-state coordinates or callback identities. Native entry/attack animations remain intact. Solraith floats with a larger offset. Energy palette pulsing from the standalone preview has not been ported yet.
- The previous standalone artwork viewer is optional: hold L+R at boot. Ordinary boot skips it.

## Asset format
All six front sheets contain two copies of the original 64x64 frame; all six backs are 64x64. Each pair has a common 16-entry palette, index 0 transparent. The existing engine's INCGFX pipeline supplies 4bpp Smol data and palette. Ursarok and Solraith preserve all source RGB555 values. Morfex's front and rear had independently quantized palettes, so a joint RGB555 palette is necessary for this engine convention; source PNGs remain untouched, only native packed colors differ. The small test icons are placeholders because the existing icon palette is independent.

Regenerate assets: python3 chimera_game/native/pack_native.py chimera_art/lings graphics/chimera

## Next milestones
- Replace test variant IDs with one real partner ID plus persistent mod data. Modify sprite/palette/stat/type lookups without changing learned moves. Ensure save versioning.
- Implement original starting settlement and original map/character scripts using existing native map and event engine, with a permanent one-partner roster and Warden training trial. The existing campaign blueprint is in chimera_game/campaign.json. Avoid copying or simply renaming existing game-specific content.
- Implement random learning, ability/item tags, trainer build logic, balance, saves, and original dialogue, maps, audio and assets before a full original campaign release.
- Native engine compilation and emulator/device test remain necessary. No complete ROM is distributed by this integration.
