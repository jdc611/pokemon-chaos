# Fusion roster completion — original content pack

Snapshot of the user's original custom roster, reconciled against **pokemon-fusion** at
`96bdfb34cfa3d03f6c114649c6b5dd38b1da10d0`.

## Assets and data

- 182 permanent custom species and six alternate form records (188 total).
- 376 approved 64×64 front/back images. All visible normal pixels are unchanged. Thirty previously 8-bit-indexed PNGs were losslessly re-encoded to four-bit indexed PNG storage, retaining their original files under `original_encodings/`.
- 376 matching 64×64 shiny images, plus 188 two-frame 32×32 party icon sheets and 188 matching shiny icon sheets. Each party sheet has two different frames (a one-pixel bob), indexed with transparent index zero. These are derived native pixel assets, not newly illustrated designs. The shiny colorways are newly drafted, not previously approved.
- 376 GBA-friendly 4bpp tiled icon sheets, and separate 32-byte normal/shiny battle/icon RGB555 palette exports. The target engine's shared icon palette slots still need to be mapped or extended.
- `registry.json` provides stats, typing, abilities, levels and teachable moves, catch/EXP/EV/gender/growth/breeding fields, regional Dex descriptions, categories and measurements, asset references and status/provenance.
- `recipes.json` preserves nine registered custom recipes and prepares 23 more, with parent identities recovered from prior records and exact saved parent sheets. The 17 older fusion references and earlier evolutionary-family reference are separately retained without changing their requirements.
- Previously approved stats, forms, parent pairings, abilities and types remain intact where recovered. Fifteen fusions needed newly authored balance values or ability details; these are explicitly marked **new balance proposal**. New Dex descriptions, measurements, move lists and other supporting fields for unregistered species are integration proposals. Existing native stats and native ability IDs are preserved.
- Mimiko/Omnimiko: the last recorded native Mimiko ability remains Adaptability; Omnimiko's recovered Protean mechanic is in the reference implementation. The earlier base-Mimiko request is flagged for reconciliation rather than silently changing the existing species.
- The earlier reference roster has intended abilities that differ from native analogues. They are identified in the previous audit, and the intended effects and native identifiers are separated in the registry. This pack does not certify those native hooks.

## Validation and implementation boundary

`python test_reference.py` validates every registry record, all indexed assets and hashes, 32 custom recipes (exact unordered parent selection, distinct individuals, level and victory eligibility, cancellation, atomic consumption, lowest-parent level), the six shared Dex form mappings, 23 pending ability profiles and four previously registered bespoke mechanics. It also exercises Hero Mode and five-turn gravity/dream fields. The special five-parent Omnisent recipe and base-Mimiko/self-fusion exceptions are explicit. `python export_native_tiles.py` exports and validates the palette and tile formats.

Reference rules are intentionally not an emulator or a complete game engine. Native integration requires registering the remaining 23 species and one form, appending the Dex entries and recipes, mapping party palettes, integrating ability/evolution hooks into the existing code, and compiling and testing on an actual emulator. No claim of a playable updated cartridge is made. Existing cries, footprints, no-egg-move records and the earlier provisional native ability substitutions remain as audited; the new graphics and data pack does not silently replace them.

No commercial game ROM, existing commercial character graphics, music or maps are included. The source files are the user's original custom creature artwork and original adapter/reference code.
