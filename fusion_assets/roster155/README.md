# Fusion roster: native integration pass

This content extends the existing pokemon-fusion branch of Chaos. No new battle engine or overworld was introduced.

- Preserves existing 32 custom enum IDs and their native balance records, including the fusion recipes. Adds 123 IDs (150 custom species plus five form records total).
- Adds 310 indexed 64x64 approved battle sprite images and 155 two-frame 32x32 native party icons, mapped to existing icon palettes.
- New species have typed native stats, level-up learnsets, teachable moves and applicable standard level evolutions. Custom ability analogues are provisional; native hooks, bespoke ability and transformation implementations are not complete.
- Replaces species in 4,400 ordinary encounter slots across 125 original FireRed/LeafGreen map identifiers (all 44 planned wild base species present); retains table rates, slots, levels and map layouts. Other regions and randomizer behavior remain unchanged.
- All original fusion parent species and recipe data remain intact; this does not replace them or invent alternate parents.
- Mimiko is the one-time Celadon rooftop gift; all 18 types evolve through 10 standard stones and eight dedicated elemental stones sold at the Celadon department store. New stones share existing item icon references pending original icon art. Helix and Dome revive Fernodon and Gorgonub; the lab supplies the missing fossil after the first revival. 
- Native relic merchant, first/mid/postgame gym teams, Oak Champion, postgame League challenge, and Trainer Tower upgrade are integrated. Research aides offer six milestone-gated one-time partners: Nimblo (badge 3), Triavon (badge 5), Shadelet (badge 6), and Aurevant, Pixit and Gravaryn after the League. Gifts preserve run filters, level caps, and party/PC capacity. Remaining: native Dex indexing, further Origin plot, difficulty playtests, custom ability hooks, and required overworld NPC art.
- Validation performed: static count, native enum collisions, native constants, level evolution references, graphic dimensions and indexed palettes, all wild base species reachable in static slots. The Origin, Tower, research-gift and battle-form integration passed native compilation and fusion-core validation. No complete emulator-tested release is asserted.

`native_manifest.json` records the provisional native balance decisions.

Oblivyre learns Eclipse Burst at level 48: 105 special power, 100 accuracy, 10 PP; uniformly rolls one of 18 ordinary types per actual execution, honors type resistances and immunities, and grants Oblivyre 1.5x STAB regardless of the roll. AI previews use Dark without consuming random rolls; actual new types are rolled in battle, including called moves. Uses an existing animation until a custom effect is made.

Save layout note: the 10 new campaign variables occupy four former observation-log entries (capacity 252 instead of 256); the journal footprint and all other save offsets remain unchanged. Start a new save because older development saves may contain conflicting progression values in legacy variable slots.

Kai's native optional research-rival battles are now scripted on Route 3, Route 10, Fuchsia City and Cinnabar Island, with a repeatable post-League master challenge on Cinnabar. His partner evolves from Pixit to Bitrix to Prismorph. These use existing safe NPC placements and temporary native trainer/overworld sprite references; bespoke Kai graphics are pending. Lab dialogue introduces him and the research premise.

Ordinary Kanto trainer rebalance: 1526 original roster slots across 604 trainer teams replaced with the custom wild families and their level-appropriate evolutions. Original level sequence, trainer IDs, party sizes, IVs, items, story flags, AI settings and special boss/rematch teams retained. Selected explicit move sets rebuilt using the custom level-up and teachable move lists. The rival's original starter-family template slots are intentionally preserved so Chaos's existing runtime custom-starter counter selection can evolve the correct partner. All four initial Elite Four teams now use doubles, as do postgame rematches; single usable party member and Ironmon retain the native safe singles fallback.

### League format (revised)
- First League: four individual singles battles, then Oak.
- After Hall of Fame and all eight gym rematches: Lorelei + Bruno, then Agatha + Lance, each a native two-opponent double battle with three monsters per opponent. Ironmon retains its existing sequential singles compatibility.
- Lobby begins a fresh challenge; paired victories unlock both rooms. A trainer with fewer than two healthy partners may retreat to the lobby and restart.

### Native regional Dex
- 150 permanent custom entries, ordered with starter families first. Nimblo's four weather forms and Triavon's hero form share their base entries; all 18 Mimiko evolutions count independently. The National Dex retains parent species and their prior IDs.
- Separate 256-entry seen/caught bitmaps, native sorting and acquisition hooks (including fusion creation). Legacy save offsets and campaign ledger unchanged. The detailed observation journal now holds 241 rather than 252 facts; migration keeps the first 241 and reconstructs custom seen/owned flags from surviving observations and actual party/box specimens. Previously consumed or released creatures cannot be reliably recovered.
- Descriptions and measurements are initial design values; heights and weights are now species-specific and affect weight-based battle moves. Gameplay and Dex visual testing remain necessary.
