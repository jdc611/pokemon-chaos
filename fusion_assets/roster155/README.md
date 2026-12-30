# Fusion roster: native integration pass

This content extends the existing pokemon-fusion branch of Chaos. No new battle engine or overworld was introduced.

- Preserves existing 32 custom enum IDs and their native balance records, including the fusion recipes. Adds 123 IDs (150 custom species plus five form records total).
- Adds 310 indexed 64x64 approved battle sprite images and 155 two-frame 32x32 native party icons, mapped to existing icon palettes.
- New species have typed native stats, level-up learnsets, teachable moves and applicable standard level evolutions. Custom ability analogues are provisional; native hooks, bespoke ability and transformation implementations are not complete.
- Replaces species in 4,400 ordinary encounter slots across 125 original FireRed/LeafGreen map identifiers (all 44 planned wild base species present); retains table rates, slots, levels and map layouts. Other regions and randomizer behavior remain unchanged.
- All original fusion parent species and recipe data remain intact; this does not replace them or invent alternate parents.
- Mimiko has ten provisional existing stone mappings; eight additional dedicated stone paths and acquisition still require integration. 
- Remaining: native Dex indexing, gifts/fossils/legendary events, Kai/Oak/story scripting, trainer rosters and difficulty tests, custom form/ability hooks, fusion-parent acquisition, any required overworld NPC art, and native compilation/emulator testing.
- Validation performed: static count, native enum collisions, native constants, level evolution references, graphic dimensions and indexed palettes, all wild base species reachable in static slots. No compiled or emulator-tested release is asserted.

`native_manifest.json` records the provisional native balance decisions.
