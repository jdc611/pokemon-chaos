# Project Chimera — original GBA RPG

## Core contract
One partner per handler. No captures, parties or evolutions. Players choose an original starter once. Each species has one optional signature modification, changing its look and offering real tradeoffs, sometimes including type or ability. Modification timing is seeded per playthrough, not tied to identical story beats. Moves acquired remain when equipping or removing mods. Trainers similarly have one partner with their own seed-driven build.

## World and narrative
An original setting in the fractured frontier of Asterreach. The protagonist becomes a licensed Warden alongside their Ling and travels from the survey outpost of Greywake. The first chapter follows contact with old resonance stations after strange interference begins. Keeper Maelin Voss oversees the field trials; trainees Renn Calder and Nia Sable have distinct motives and approaches. Later regions will have original maps and new settlements; route names, NPC dialogue, creatures, art and music must be original. Do not copy another game's locations, characters, dialogue, levels, musical material or art.

## Progression
- Independent baseline stat ranges with deterministic seed-based variance; total balance by species. No nature system.
- Base and mod are the same partner ID; equipped flag determines stat/type/ability overrides and sprite pair. No move replacement on toggle.
- Learn events are visible in summary: two offers from an eligible pool. Eligibility combines level band, compatibility and rarity; no duplicates. Rare early rolls should be exciting but exceptionally uncommon; 1/128 for epic in the chapter prototype. Don't make a superior move always the correct choice: accuracy, recovery, energy cost, conditional benefits and type coverage can differentiate.
- A run stores its seed, all owned moves, active mod, unlock flag, stats, checkpoint, and next offer level. Offers are locked when generated, preventing reroll on reopening. Save schema/version and deterministic validation needed before full release.
- Later trainer profiles use comparable progression rules, with difficulty curve, encounter roles and seed-driven mod availability. Every placeholder must be replaced by original Ling art and reviewed stat baselines prior to release.
- Existing move behaviours can be represented as familiar broad mechanical archetypes while retaining an original name, effect tuning, and presentation. No copied move descriptions, graphics, music or game data.

## Move taxonomy
Canonical tags are independent of element and physical/special/status category. A move may have several tags; contact is independent from a slash or punch. Store type, category, power, accuracy, resource cost, priority, effect ID, target, tags, tier, level band and eligible species in data. Effects may be damage, recovery, stat modification, status, terrain, guard, multi-hit, recoil or conditional damage. Tag-based ability/item modifiers apply once per modifier even when multiple tags match. Document stacking order and caps before enabling them; use query_moves.py for tag or modifier lookups. Design example: slash attacks can receive Keen Edge; punch attacks Iron Knuckle. A beam can be non-contact and special. 
## Animation
Four native indexed PNGs per species. Idle uses sprite placement, small height change and energy palette pulses; attack lunge/recoil and status flashes can later use same engine. The standalone animation viewer retains approved base artwork.

## Scope of chapter prototype
Original scripted trail map, introductory narrative, starter selection, three field trials against placeholder Lings, one partner per fight, actual HP/damage and move selection, randomly selected upgrade unlock, randomized two-move choices, partner summary views, retries, and chapter end. This is a development slice: no full overworld walking, save persistence, full type chart, status effects, abilities/items or entire campaign. Specs and roster hooks allow extending them without abandoning the original viewer or copying an existing game. Battle art animations are validated separately in test 004. Final balance, player progression and integrated animation remain future implementation work.
