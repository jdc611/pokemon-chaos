# Bondbound original game-logic core — first implementation

This C99 module is independent of legacy game content and lives in the Bondbound branch.
It is the tested gameplay foundation, NOT a linked or emulator-tested ROM yet.
Existing native build and artwork viewer are unchanged. Invoke from the native game's
original UI and save adapters in the next integration step.

## Implemented
- Six original partners, separate build flags, seed-stable small stat variance, positive
  initial HP, type changes, skill retention, level-window modification unlock.
- 47 original move definitions with category, power, accuracy, level, rarity and tags;
  unique seeded two-choice offers at milestones, save-stable, learned history, re-equip.
  Early epic offer probability is approximately 0.5% per offer roll.
- Specialization training budget (1 point per 5 levels; max 4 per stat), rest-point
  reallocation, five instincts, four equipable accessories, event-limited bond and
  maximum-bond cosmetic palettes for both views/builds. HP fraction preserved when
  stats change. All 24 source sprites are the approved original indexed assets.
- Tidal Wave: first damaging attack attempt, 30% relative accuracy reduction,
  exactly 1.5x same-type bonus and 2x type multiplier on first hit; even on miss consumes
  the opening effect. Type immunity overridden for opening hit. Tidal Barrier:
  only first incoming damaging hit, including first hit of multi-hit; miss/status
  never consumes it. No regeneration.
- Separate persistent rival/friend/ally builds; 8 sequential test encounter slots,
  including 4 dedicated paired battles and rival rematches; original core AI chooses
  moves from its equipped slots and retargets if opponent faints. All NPCs retain
  identities. First trial opponent differs from starter and starts at level 3.
- Victory advances checkpoint once, grants XP and bond; defeat allows retry, no repeated
  milestone reward. Optional level-capped practice bouts grant XP only, not bond.
- Versioned little-endian checksummed partner and campaign serialization; rejects
  malformed/out-of-range data. No raw C struct saves. Explicit battle session API.

## Interface wiring
- Menu: bb_campaign_init(), bb_stat(), bb_move_offer(), bb_learn(), bb_train(),
  bb_instinct_offer(), bb_equip_instinct(), bb_equip_item(), bb_mod(), bb_color().
- Render: use approved 64x64 indexed sprite matching species/mod and view;
  bb_palette() chooses corresponding normal or alternate RGB555 palette. Index 0
  remains transparent; no second sprite design required.
- Encounters: bb_campaign_begin()/bb_practice_begin(), bb_battle_turn(),
  bb_campaign_finish(). Return from turn: 0 continuing, 1 win, 2 loss, 3 simultaneous
  defeat; -1 invalid input. Battle state and NPC copies are temporary; player build
  and checkpoint persist. Restore partner HP at rest/retry.
- Save: bb_campaign_save()/bb_campaign_load(), BB_CAMPAIGN_SAVE_BYTES. Keep separate
  versioned storage; never overwrite another engine's save layout.
- Native compiler needs bb.c, bb_palettes.c and bb.h; do not compile test_bb.c into
  handheld runtime. Original renderer, button handling, maps/scripts, animations
  and integration of original battle UI are separate work.

## Test
`make test` from this directory; C99 compiler required.
`node palettes.js` regenerates palette tables from original source PNGs.
`gcc -std=c99 -O1 -g -Wall -Wextra -fsanitize=undefined bb.c bb_palettes.c test_bb.c -o /tmp/bb_test && /tmp/bb_test`

Local validation: 29,392 passing assertions in both optimized and UBSan builds.
Coverage includes 600 seeded starter instances, move offer persistence, training,
mod unlock toggles, bond color and training limits, ability interactions, companion
progress, trial identity, 2v2 combat, retry and replay reward limits, checksummed save.

## Limitations / balance
Numbers and alternate palettes are provisional creative defaults, not user-approved
final balance. A deliberately simple AI stress-test completed 43 of 120 seeded
eight-encounter loops with up to six attempts per stage, before practice support.
This exposed difficulty walls; practice is now available to earn capped levels.
Human playtesting and native UX verification are still necessary. Ability names
for partners other than Tiderook and basic tag bonuses are provisional; several
planned unique effects (e.g. spectral, ooze, storm) remain to be implemented.
No real overworld, story dialogue, music, legacy gimmicks, UI or animations are
included in this module. No existing ROM was modified or generated.
