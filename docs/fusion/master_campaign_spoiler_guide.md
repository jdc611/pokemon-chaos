# Master Campaign — internal spoiler atlas

**SPOILERS: read only when debugging or when the player asks for help.**
This file belongs in developer documentation only. Do not link it in the public README, in-game menus, journal, release notes or player-facing help unless the player explicitly requests it. It is not an access-control mechanism.

## Status and maintenance

- Current working branch: `pokemon-fusion`.
- Existing native postgame gym teams and second-league battles are registered. All eight assignment gates and nine field interactions are now implemented on existing maps; new area layouts below remain proposed, and runtime verification is pending. See the implemented field placement appendix for actual map and tile coordinates.
- At each map implementation, replace the corresponding proposed graph with actual map IDs, tile dimensions, entrance and exit coordinates, warp indices, path directions, required flags, NPC object IDs, item coordinates and encounter species/level. Record the tested commit and update the guide before declaring a map playable.
- Keep this atlas versioned. Never tell a player that a proposed direction is a verified route.
- For help requests, reveal only the next useful hint by default, then exact directions if asked. Never reveal the other secrets or full atlas unprompted.

## Campaign state

1. Before the first championship win, all new entrances and assignments are inaccessible. Existing main-story layout and progression are unchanged.
2. After first championship win, Oak provides the Master Challenge Journal. It records assignment descriptions, completion state, and gym eligibility, but NOT secret locations, exact solutions or hidden encounter identities.
3. Speak with each gym leader: their requirement is fixed, not chosen from a menu. The leader explains the task and later acknowledges completion.
4. Completion flags and gym victory flags are separate. A completed assignment stays complete even after leaving the area; a rematch only becomes available after its requirement is met. Fly is never removed. Avoid irreversible consumption of quest items or unique creatures.
5. All eight gym rematch victories unlock the final league challenge: first pair Lorelei/Bruno, second pair Agatha/Lance, then Oak with the existing starter-dependent ace. The first league remains singles.
6. Ordinary trainers: selectively add optional Master Trainers and regional challenges, not a reset of all existing trainer flags. Reward relics only on the first victory against a particular Master Trainer. Existing fusion parent eligibility remains level 40, full evolution (except explicitly approved exceptions), 15 active victories, exact recipe, distinct individuals and permanent consumption only after confirmation.

## Regional assignments (approved concept, exact implementation pending)

| Leader | Task | Hints only (journal) | Completion event |
|---|---|---|---|
| Brock | Defeat fossil specialist in Titan's Hollow | Mt. Moon researcher requests help | Win fossil specialist battle |
| Misty | Investigate aquatic sighting near Sea Cottage | Check the shore and speak to research trainer | Win aquatic research battle; report to Misty |
| Lt. Surge | Retrieve damaged energy core from Magnetic Depths; defeat its guardian trainer | Power Plant research tunnel | Obtain quest core and deliver to Surge |
| Erika | Recover rare botanical specimen in Verdant Sanctum | Search forest research area | Obtain specimen and deliver to Erika |
| Koga | Beat three distinct hidden ninja trainers | Fuchsia-area training circuits | Three dedicated one-time wins |
| Sabrina | Resolve spectral disturbance in Forgotten Sanctuary | Lavender supernatural research | Win spectral trainer battle |
| Blaine | Show a registered Fire-type fusion | Fusion laboratory; non-unique parents allowed | Implemented: party check, permanent completion bit, no consumption; existing rematch victories remain valid. Runtime test pending. |
| Giovanni | Defeat rogue research commander | Follow postgame intelligence from Giovanni | Win commander battle; report |

Proposed reward: assignment Master Trainers award relics once; gym reward remains separate. Never require a legendary capture to unlock a mandatory gym. If an optional boss is unusually strong, provide an ordinary route back out before its arena.

## Original postgame area design atlas

Legend: `E` entry/exit to familiar location; `J` junction; `T` trainer; `Q` quest interaction; `L` legendary encounter; `R` optional reward. All graph positions and cardinal paths are design targets; exact tiles/warps must be recorded after map implementation.

### Verdant Sanctum
- Proposed entrance: newly opened woodland trail in Viridian Forest, post-champion only.
- Graph: E north to J; east to T and Q (botanical specimen); west to R; north to a secluded clearing L/optional encounter.
- Intended shortest assignment route: E → J → east → researcher/specimen → J → south → E. Return to Erika. No mandatory capture.
- Optional secret: western alcove contains relic; clearing may host an optional rare encounter, identity not assigned until roster review.
- Exit safety: return by junction; no one-way ledges on the mandatory route.

### Abyssal Grotto
- Proposed entrance: an accessible postgame opening off the Seafoam Islands water area. The Misty assignment remains near Sea Cottage; grotto is a separate optional legendary destination unless later explicitly connected.
- Graph: E north to dry landing J; east via optional water loop to R; north across traversable ledges to T; beyond is L.
- Proposed static: Somnimbus (currently housed in Seafoam Islands B4F, see verified table below).
- Navigation: use Surf only after landing; keep a dry return path for the player. From L, return south through trainer room to J, south to E. Add an exit shortcut after first discovery if appropriate.

### Titan's Hollow
- Proposed entrance: newly opened side passage in Mt. Moon.
- Graph: E north to J; west to fossil dig R; east to T (fossil specialist); north to optional deep chamber.
- Assignment: enter, take eastern branch, defeat specialist, return via J to E then report to Brock.
- Optional secret: fossil/relic collection in west branch; deep chamber is not required for rematch. Static identity not assigned.
- Exit: backtrack to J and main passage. Include readable floor markers so no maze guessing is necessary.

### Temporal Ruins
- Proposed entrance: a newly opened passage linked to Cerulean Cave's postgame exploration route.
- Graph: E → J; west/east wings each lead to optional relic chambers R; main north path leads to L. Avoid compulsory dual puzzles unless explicitly approved.
- Proposed static: Entrovar (currently Cerulean Cave B1F).
- Exit: from L, south to J and E. No puzzle can lock the main path after completion.
- Optional secrets: lore inscriptions in both wings; distinct time-themed ambience and original map features.

### Astral Summit
- Proposed entrance: an accessible new mountain trail from Victory Road.
- Graph: E north to ridge J; west scenic alcove R; east optional peak guardian T; north to L.
- Proposed static: Aevoryn (currently Mt. Ember summit).
- Exit: follow the main ridge south to E; optional shortcut unlocked after visiting L. Do not require a new HM or unique held item.
- Summit encounter is optional and not a condition of final league qualification.

### Forgotten Sanctuary
- Proposed entrance: postgame access through a new passage connected to Pokémon Tower (Lavender Town).
- Graph: E → J; east to T (spectral specialist); west to lore/R; north to L.
- Assignment: defeat specialist in eastern chamber; leave and report to Sabrina. No legendary capture required.
- Proposed static: Oneirath (currently a postgame Oak lab encounter).
- Return south through J to E. Keep a conspicuous exit landmark. If battle fails, return normally and retry.

### Magnetic Depths
- Proposed entrance: postgame secured research tunnel in Power Plant.
- Graph: E → J; west optional relic R; east to T and Q (damaged energy core); north to L.
- Assignment: defeat guardian and collect core; return west to J and south to E; hand core to Lt. Surge.
- Proposed static: Mirrath (currently Power Plant).
- The core is a separate quest-state object, not a consumable crafting item. Defeating/catching L is not needed for Surge.
- Exit: main junction to entrance remains passable regardless of trainer, core or legendary state.

## Existing verified static encounter locations (source before new-map work)

These are current source-script locations, NOT instructions for the future areas. Use this section until the replacement is compiled and verified. Exact activation conditions should be read from corresponding map scripts before giving specific directions.

| Species | Current map script | Level |
|---|---|---|
| Mirrath | PowerPlant_Frlg | 75 |
| Somnimbus | SeafoamIslands_B4F_Frlg | 75 |
| Aevoryn | MtEmber_Summit_Frlg | 80 |
| Entrovar | CeruleanCave_B1F_Frlg | 80 |
| Oneirath | PalletTown_ProfessorOaksLab_Frlg | 80 |

Do not duplicate these unique encounters when relocating. Move the relevant scripts and shared encounter/capture flags together, or explicitly retire the old activation route. The original five sense roamers are separate from statics. Legendary fusion outputs should not be freely obtainable as wild statics; preserve exact parent recipes.

## Verification checklist for each implemented area

- Verify both entering and exiting at the intended tile/warp with the current postgame flag and ordinary Fly access.
- Check entrance remains closed during first playthrough; no existing main-story path is broken.
- Verify solved and unsolved quest/guardian states, loss, escape, repeat visit and save/reload.
- Verify legendary KO/escape allows a retry; successful capture sets the one-time caught flag and prevents duplicates.
- Verify all non-traded required fusion parents remain obtainable and no unique parent must be consumed for gym access.
- Verify trainer parties and move/ability references, level caps, relic rewards and no duplicate quest rewards.
- Check path from every room to a usable exit without a rare or single-use resource.
- Record a small ASCII tile map or room schematic, screenshots if useful (developer-only), exact cardinal steps, important interactions and current commit; mark as verified only after native gameplay test.


## Implemented field placement appendix (native scripts; emulator pending)

These are the current field locations, not entrances to the proposed new map extensions. The temporary flags hide the new characters before the initial championship, and original displaced actors are preserved on the first journey. Quest evidence is permanent and is not a Bag item. No legendary capture is required.

| Task | Map | Tile (x,y) | Interaction |
|---|---|---|---|
| BROCK | MtMoon_1F_Frlg | 27,36 | TRAINER_FUSION_MASTER_BROCK |
| MISTY | Route25_Frlg | 49,11 | TRAINER_FUSION_MASTER_MISTY |
| SURGE | PowerPlant_Frlg | 24,26 | TRAINER_FUSION_MASTER_SURGE |
| ERIKA | ViridianForest_Frlg | 16,5 | Specimen handoff |
| SABRINA | PokemonTower_3F_Frlg | 10,14 | TRAINER_FUSION_MASTER_SABRINA |
| NINJA1 | Route13_Frlg | 16,5 | TRAINER_FUSION_MASTER_NINJA1 |
| NINJA2 | Route14_Frlg | 8,9 | TRAINER_FUSION_MASTER_NINJA2 |
| NINJA3 | Route15_Frlg | 37,14 | TRAINER_FUSION_MASTER_NINJA3 |
| GIOVANNI | SilphCo_11F_Frlg | 16,12 | TRAINER_FUSION_MASTER_GIOVANNI |

On report to the gym master, the corresponding persistent bit(s) unlock the rematch. The three shadow seals are independent. Defeat or cancellation does not award evidence. Return through the same map entrance or normal traversal; no new warp is used. The proposed new legendary extensions are a separate future map milestone.


## Final mastery circuit

After the paired League and second Oak championship, the previously unused high bit of the relic milestones ledger unlocks the final gym circuit. Each final gym has a separate one-time trainer flag and six level 94–100 custom creatures. Three relics for each win. Koga remains doubles. After all eight final gym flags, Oak acknowledges the achievement in his lab without interrupting Project Origin. The tower remains repeatable. Native compile and runtime verification are tracked separately.

## Implemented legendary chambers (native maps; emulator pending)

The following four original map extensions replace the shrine’s direct encounter with a post-champion passage. An exit statue is always reachable near the spawn point, even after capture. Seafoam and the summit return to their existing ladder/exit tile; the other two return next to the entrance. No mandatory gym task requires a capture. All directions below are tile-path calculations, not emulator-tested.

### FusionMagneticDepths_Frlg
- Host: PowerPlant_Frlg; map ID: MAP_FUSION_MAGNETIC_DEPTHS; layout: LAYOUT_FUSION_MAGNETIC_DEPTHS (24×23).
- Spawn (12, 19); guardian (11, 3); exit (12, 21); lore NPC (18, 12).
- Walk from spawn to statue: E 1, N 2, E 3, N 9, W 5, N 4; face the guardian. Reverse the path to return to spawn; the exit statue is two tiles south.
- Static: MIRRATH level 75; return destination (5, 12).

### FusionAbyssalGrotto_Frlg
- Host: SeafoamIslands_B4F_Frlg; map ID: MAP_FUSION_ABYSSAL_GROTTO; layout: LAYOUT_FUSION_ABYSSAL_GROTTO (26×24).
- Spawn (13, 20); guardian (12, 3); exit (13, 22); lore NPC (6, 11).
- Walk from spawn to statue: E 1, N 2, E 3, N 9, W 5, N 5; face the guardian. Reverse the path to return to spawn; the exit statue is two tiles south.
- Static: SOMNIMBUS level 75; return destination (15, 9).

### FusionEmberVault_Frlg
- Host: MtEmber_Summit_Frlg; map ID: MAP_FUSION_EMBER_VAULT; layout: LAYOUT_FUSION_EMBER_VAULT (25×23).
- Spawn (12, 19); guardian (12, 2); exit (12, 21); lore NPC (19, 8).
- Walk from spawn to statue: E 2, N 5, E 3, N 7, W 5, N 4; face the guardian. Reverse the path to return to spawn; the exit statue is two tiles south.
- Static: AEVORYN level 80; return destination (9, 15).

### FusionTemporalRuins_Frlg
- Host: CeruleanCave_B1F_Frlg; map ID: MAP_FUSION_TEMPORAL_RUINS; layout: LAYOUT_FUSION_TEMPORAL_RUINS (28×25).
- Spawn (14, 21); guardian (13, 3); exit (14, 23); lore NPC (7, 13).
- Walk from spawn to statue: E 1, N 2, E 3, N 10, W 5, N 5; face the guardian. Reverse the path to return to spawn; the exit statue is two tiles south.
- Static: ENTROVAR level 80; return destination (7, 13).

