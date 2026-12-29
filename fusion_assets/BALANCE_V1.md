# Fusion roster balance v1 — 32 sprite-ready creatures

**Draft for Jack's approval.** This is the canonical proposed tuning sheet, not code implementation. Earlier per-species readmes remain historical design notes. Existing decisions on art, core mechanics, and eligibility are preserved; new values, recipe substitutions, and edge cases are proposals.

## Balance structure
- Starter final BST around 550–555, secret 600; Prismorph 500 because Adaptive Shift is exceptionally strong.
- Standard two-parent fusions 580–635. Hard-to-get legendary-parent fusions 640–650. Terralidon 780 as a postgame-only triple fusion.
- Full evolution, level 40+, 15 active battle victories per individual parent; consume all parents permanently and use lowest parent level. Registered recipes only.

## Fusion stats
| Name | Typing | HP | Atk | Def | SpA | SpD | Spe | BST | Abilities |
|---|---|---:|---:|---:|---:|---:|---:|---:|---|
| Dreaddon | Rock/Steel | 100 | 140 | 150 | 55 | 100 | 55 | 600 | Filter |
| Cinderwing | Fire/Steel | 85 | 115 | 100 | 90 | 75 | 125 | 590 | Flame Body / Flash Fire |
| Ignisaper | Fire/Fighting | 90 | 135 | 105 | 65 | 90 | 115 | 600 | Tough Claws / Battle Armor |
| Revenyx | Bug/Ghost | 75 | 145 | 90 | 65 | 80 | 135 | 590 | Sharpness / Technician |
| Dreadmaul | Fighting/Ghost | 95 | 140 | 100 | 70 | 85 | 90 | 580 | Iron Fist / No Guard |
| Malgrum | Dark/Fairy | 130 | 135 | 95 | 65 | 90 | 70 | 585 | Intimidate |
| Vexyron | Psychic/Dark | 90 | 75 | 80 | 150 | 100 | 145 | 640 | Illusion |
| Vyrnox | Grass/Ghost | 80 | 75 | 80 | 135 | 100 | 130 | 600 | Infiltrator / Flash Fire |
| Vultherion | Fire/Flying | 100 | 140 | 90 | 95 | 85 | 120 | 630 | Intimidate / Flash Fire |
| Glaciember | Fire/Ice | 110 | 125 | 90 | 115 | 80 | 80 | 600 | Thermal Exchange / Snow Warning |
| Cragstrike | Rock/Flying | 90 | 145 | 90 | 55 | 80 | 120 | 580 | Rock Head / Sheer Force |
| Nexarion | Psychic/Ghost | 80 | 145 | 85 | 95 | 105 | 140 | 650 | Sharpness |
| Hydreigar | Ghost/Dragon | 95 | 85 | 90 | 150 | 100 | 115 | 635 | Levitate |
| Aqualyss | Water/Dragon | 115 | 85 | 95 | 115 | 125 | 70 | 605 | Marvel Scale / Competitive |
| Auralith | Fighting/Steel | 85 | 135 | 100 | 80 | 85 | 115 | 600 | Inner Focus / Sharpness |
| Fenroth | Rock/Dark | 100 | 135 | 95 | 55 | 85 | 115 | 585 | Tough Claws / Guts |
| Terralidon | Ground/Dragon | 125 | 145 | 130 | 145 | 125 | 110 | 780 | Primordial Balance |

## Fusion recipes, roles and moves
First four moves are initial fusion kit, further moves learn at 45, 50, 55, 60, 65 as applicable; eligible moves may be recalled. TM lists are desired compatibility candidates, not claims about which moves are available as TMs in the current engine. Final explicit TM bitsets to be mapped during implementation.

### Dreaddon
- Recipe: Aggron + Tyranitar. Physical tank.
- Starting moves: Iron Head, Rock Slide, Crunch, Iron Defense.
- Level-up: 45 Stone Edge; 50 Heavy Slam; 55 Earthquake; 60 Body Press.
- TM compatibility candidates: Protect, Earthquake, Rock Slide, Stone Edge, Bulldoze, Dragon Tail, Iron Head, Rest, Stealth Rock, Thunder Wave.
- Approved prototype spread; Filter replaces redundant Solid Rock option.

### Cinderwing
- Recipe: Skarmory + Talonflame. Fast pivot.
- Starting moves: Fire Fang, Steel Wing, Acrobatics, U-turn.
- Level-up: 45 Flare Blitz; 50 Brave Bird; 55 Iron Head; 60 Roost.
- TM compatibility candidates: Protect, Flamethrower, Overheat, Steel Wing, Flash Cannon, U-turn, Roost, Will-O-Wisp, Taunt, Aerial Ace.
- Existing prototype spread; flying moves are coverage, not STAB.

### Ignisaper
- Recipe: Infernape + Aegislash. Physical duelist.
- Starting moves: Fire Punch, Brick Break, Metal Claw, Protect.
- Level-up: 45 Flare Blitz; 50 Close Combat; 55 Sacred Sword; 60 King's Shield; 65 Swords Dance.
- TM compatibility candidates: Protect, Fire Punch, Flamethrower, Brick Break, Earthquake, Swords Dance, Rock Slide, Shadow Claw, Thunder Punch, Iron Head.
- Existing prototype.

### Revenyx
- Recipe: Scizor + Ceruledge. Fast blade sweeper.
- Starting moves: Shadow Claw, X-Scissor, Night Slash, Agility.
- Level-up: 45 Bitter Blade; 50 Psycho Cut; 55 Swords Dance; 60 Leech Life.
- TM compatibility candidates: Protect, X-Scissor, Shadow Claw, U-turn, Aerial Ace, Swords Dance, Night Slash, Poison Jab, Brick Break.
- Confirmed fully evolved recipe: Scizor + Ceruledge. Kleavor option not registered. Existing prototype spread.

### Dreadmaul
- Recipe: Machamp + Gengar. Heavy brawler.
- Starting moves: Shadow Punch, Drain Punch, Knock Off, Bulk Up.
- Level-up: 45 Close Combat; 50 Shadow Claw; 55 Ice Punch; 60 Thunder Punch.
- TM compatibility candidates: Protect, Brick Break, Shadow Claw, Poison Jab, Earthquake, Bulk Up, Rock Slide, Thunder Punch, Ice Punch, Will-O-Wisp.
- Proposed recipe from original concept.

### Malgrum
- Recipe: Grimmsnarl + Slaking. Bulky bruiser.
- Starting moves: Crunch, Spirit Break, Hammer Arm, Taunt.
- Level-up: 45 Play Rough; 50 Sucker Punch; 55 Earthquake; 60 Bulk Up.
- TM compatibility candidates: Protect, Crunch, Play Rough, Brick Break, Earthquake, Bulk Up, Taunt, Thunder Wave, Reflect, Light Screen.
- No Truant; avoid Prankster and huge Slaking Attack simultaneously.

### Vexyron
- Recipe: Mewtwo + Zoroark. Illusion-based special sweeper.
- Starting moves: Psyshock, Dark Pulse, Shadow Ball, Calm Mind.
- Level-up: 45 Psychic; 50 Flamethrower; 55 Thunderbolt; 60 Focus Blast.
- TM compatibility candidates: Protect, Psychic, Psyshock, Dark Pulse, Shadow Ball, Thunderbolt, Flamethrower, Ice Beam, Focus Blast, Calm Mind, Taunt.
- Legendary-parent fusion; no Recover on this draft.

### Vyrnox
- Recipe: Sceptile + Chandelure. Fast special attacker.
- Starting moves: Leaf Storm, Flamethrower, Nasty Plot, Focus Blast.
- Level-up: 45 Leaf Storm; 50 Poltergeist; 55 Flamethrower; 60 Nasty Plot.
- TM compatibility candidates: Protect, Energy Ball, Giga Drain, Shadow Ball, Flamethrower, Focus Blast, Will-O-Wisp, Sunny Day, Solar Beam, Taunt.
- Fast but vulnerable to physical hits.

### Vultherion
- Recipe: Arcanine + Salamence. Aerial physical sweeper.
- Starting moves: Fire Fang, Aerial Ace, Crunch, Dragon Claw.
- Level-up: 45 Flare Blitz; 50 Brave Bird; 55 Extreme Speed; 60 Dragon Dance.
- TM compatibility candidates: Protect, Flamethrower, Fire Fang, Dragon Claw, Earthquake, Aerial Ace, Rock Slide, Roost, Will-O-Wisp.
- No Moxie initially; 4x Rock weakness remains.

### Glaciember
- Recipe: Baxcalibur + Typhlosion. Mixed attacker.
- Starting moves: Ice Fang, Flame Wheel, Ice Shard, Flame Charge.
- Level-up: 45 Icicle Crash; 50 Ice Beam; 55 Flare Blitz; 60 Flamethrower; 65 Earthquake.
- TM compatibility candidates: Protect, Ice Beam, Blizzard, Flamethrower, Overheat, Earthquake, Rock Slide, Brick Break, Thunder Punch, Snowscape.
- 4x Rock weakness remains; no automatic weather combination.

### Cragstrike
- Recipe: Aerodactyl + Rampardos. Fast physical impact attacker.
- Starting moves: Rock Slide, Wing Attack, Crunch, Take Down.
- Level-up: 45 Head Smash; 50 Brave Bird; 55 Earthquake; 60 Stone Edge.
- TM compatibility candidates: Protect, Rock Slide, Stone Edge, Earthquake, Aerial Ace, Crunch, Dragon Claw, Stealth Rock, Taunt.
- Rock Head negates recoil, so avoid giving it setup initially.

### Nexarion
- Recipe: Darkrai + Gallade. Nightmare duelist.
- Starting moves: Psycho Cut, Shadow Claw, Night Slash, Swords Dance.
- Level-up: 45 Sacred Sword; 50 Leaf Blade; 55 Close Combat; 60 Shadow Sneak.
- TM compatibility candidates: Protect, Psycho Cut, Shadow Claw, Brick Break, Aerial Ace, Leaf Blade, X-Scissor, Swords Dance, Will-O-Wisp, Taunt.
- Genderless; late legendary fusion; no sleep-spam gimmick.

### Hydreigar
- Recipe: Hydreigon + Gengar. Special nightmare sweeper.
- Starting moves: Dragon Pulse, Shadow Ball, Dark Pulse, Will-O-Wisp.
- Level-up: 45 Draco Meteor; 50 Sludge Bomb; 55 Flamethrower; 60 Nasty Plot.
- TM compatibility candidates: Protect, Dragon Pulse, Draco Meteor, Shadow Ball, Dark Pulse, Flamethrower, Sludge Bomb, Focus Blast, Will-O-Wisp, Taunt.
- Premium pseudo-legendary fusion; no speed boosting ability.

### Aqualyss
- Recipe: Gyarados + Milotic. Special tank.
- Starting moves: Surf, Dragon Pulse, Ice Beam, Aqua Ring.
- Level-up: 45 Hydro Pump; 50 Dragon Tail; 55 Recover; 60 Haze.
- TM compatibility candidates: Protect, Surf, Waterfall, Ice Beam, Dragon Pulse, Rain Dance, Aqua Tail, Dragon Tail, Rest, Scald.
- Strong utility; no simultaneous offensive and defensive proc ability.

### Auralith
- Recipe: Lucario + Kingambit. Armored physical duelist.
- Starting moves: Metal Claw, Brick Break, Bullet Punch, Detect.
- Level-up: 45 Iron Head; 50 Sacred Sword; 55 Close Combat; 60 Swords Dance.
- TM compatibility candidates: Protect, Flash Cannon, Iron Head, Aura Sphere, Brick Break, Shadow Claw, Rock Slide, Swords Dance, Poison Jab.
- Confirmed fully evolved recipe: Lucario + Kingambit.

### Fenroth
- Recipe: Midnight Lycanroc + Obstagoon. Primal physical predator.
- Starting moves: Crunch, Rock Slide, Slash, Taunt.
- Level-up: 45 Stone Edge; 50 Close Combat; 55 Sucker Punch; 60 Facade.
- TM compatibility candidates: Protect, Rock Slide, Stone Edge, Crunch, Facade, Brick Break, Earthquake, Rock Tomb, Taunt, Bulk Up.
- Proposed original recipe; 4x Fighting weakness remains.

### Terralidon
- Recipe: Groudon + Kyogre + Rayquaza. Postgame three-parent apex.
- Starting moves: Earth Power, Dragon Pulse, Surf, Air Slash.
- Level-up: 45 Earthquake; 50 Hydro Pump; 55 Draco Meteor; 60 Hurricane.
- TM compatibility candidates: Protect, Earthquake, Earth Power, Dragon Pulse, Draco Meteor, Surf, Hydro Pump, Ice Beam, Thunderbolt, Flamethrower, Hurricane, Rock Slide.
- 780 BST; special triple recipe, proposed postgame only. Approved Water STAB in addition to Ground and Dragon; ability benefits from every active weather (proposed 20% direct attack damage increase).

## Starter stats
| Name | Typing | HP | Atk | Def | SpA | SpD | Spe | BST | Abilities |
|---|---|---:|---:|---:|---:|---:|---:|---:|---|
| Cindlet | Fire | 48 | 67 | 52 | 42 | 48 | 53 | 310 | Blaze |
| Pyroclast | Fire/Steel | 65 | 92 | 78 | 52 | 65 | 73 | 425 | Blaze |
| Magmaraud | Fire/Steel | 85 | 125 | 105 | 65 | 80 | 95 | 555 | Blaze / Filter |
| Wisplet | Water | 42 | 45 | 42 | 65 | 49 | 67 | 310 | Torrent |
| Murkwisp | Water/Ghost | 58 | 55 | 58 | 90 | 65 | 89 | 415 | Torrent |
| Spectrantis | Water/Ghost | 75 | 65 | 75 | 125 | 85 | 125 | 550 | Torrent / Infiltrator |
| Sproutail | Grass | 52 | 42 | 52 | 59 | 60 | 45 | 310 | Overgrow |
| Floravine | Grass/Dragon | 70 | 54 | 72 | 82 | 85 | 57 | 420 | Overgrow |
| Verdafrost | Grass/Dragon | 105 | 65 | 95 | 115 | 105 | 70 | 555 | Winterbloom |
| Shadelet | Dark | 45 | 40 | 45 | 75 | 45 | 65 | 315 | Infiltrator |
| Noctyron | Dark/Psychic | 65 | 55 | 60 | 100 | 70 | 90 | 440 | Infiltrator |
| Oblivyre | Dark/Psychic | 80 | 70 | 80 | 145 | 95 | 130 | 600 | Infiltrator |
| Pixit | Normal | 44 | 42 | 40 | 60 | 44 | 55 | 285 | Adaptive Shift |
| Bitrix | Normal | 60 | 55 | 55 | 80 | 55 | 75 | 380 | Adaptive Shift |
| Prismorph | Normal | 80 | 75 | 75 | 100 | 75 | 95 | 500 | Adaptive Shift |

## Starter lines and moves
All five lines use proposed level 16/36 evolutions; the three ordinary starters start at level 5. Shared family learnsets below; respect evolution availability. No automatic fusion material consumption for natural evolution.

### Cindlet
- Lab fusion: Charmander + Aron (proposed updated steel recipe; originally Machop). Physical tank/brawler; Filter is hidden final-stage candidate only.
- Level-up: 5 Ember; 8 Scratch; 12 Metal Claw; 16 Flame Charge; 20 Fire Fang; 25 Iron Defense; 30 Iron Head; 36 Fire Punch; 42 Flare Blitz; 48 Heavy Slam; 54 Earthquake.
- TM shortlist: Flamethrower, Brick Break, Rock Slide, Earthquake, Protect, Will-O-Wisp, Swords Dance.

### Wisplet
- Lab fusion: Froakie + Gastly. Fast special ninja with no evasion boosting gimmick.
- Level-up: 5 Water Gun; 8 Quick Attack; 12 Astonish; 16 Water Pulse; 20 Confuse Ray; 25 Hex; 30 Swift; 36 Shadow Ball; 42 Surf; 48 Hydro Pump; 54 Dark Pulse.
- TM shortlist: Ice Beam, Scald, Sludge Bomb, U-turn, Taunt, Protect, Calm Mind.

### Sproutail
- Lab fusion: Tropius + Dreepy. Bulky special support; Winterbloom activates on final evolution only.
- Level-up: 5 Absorb; 8 Growth; 12 Twister; 16 Mega Drain; 20 Leech Seed; 25 Dragon Breath; 30 Giga Drain; 36 Dragon Pulse; 42 Synthesis; 48 Energy Ball; 54 Leaf Storm.
- TM shortlist: Air Slash, Solar Beam, Protect, Earth Power, Reflect, Light Screen.

### Shadelet
- Secret lab fusion; no normal recipe, post-Champion unlock proposed. Fast special offense; genderless.
- Level-up: 5 Pursuit; 8 Confusion; 12 Swift; 16 Psybeam; 20 Feint Attack; 25 Shadow Ball; 30 Psyshock; 36 Dark Pulse; 42 Psychic; 50 Chaos Pulse; 56 Aura Sphere.
- TM shortlist: Thunderbolt, Ice Beam, Flamethrower, Energy Ball, Taunt, Protect. no Nasty Plot/reliable recovery initially

### Pixit
- Kai's unique lab experiment; possible Eevee + Porygon inspiration only, no normal recipe. Reactive defensive pivot with manually chosen coverage, no guaranteed offensive STAB.
- Level-up: 5 Tackle; 8 Swift; 12 Charge Beam; 16 Psybeam; 20 Water Pulse; 25 Shock Wave; 30 Signal Beam; 36 Tri Attack; 42 Power Gem; 48 Discharge; 54 Hyper Voice.
- TM shortlist: Flamethrower, Ice Beam, Thunderbolt, Surf, Energy Ball, Earth Power, Psychic, Shadow Ball, Dark Pulse, Flash Cannon, Aura Sphere, Dragon Pulse, Dazzling Gleam, Power Gem, Protect. no recovery or offensive setup initially

## Custom battle mechanics
- **Winterbloom:** Verdafrost only; a successful damaging Ice move deals zero damage and raises Speed by one stage. No activation if blocked, immune by another effect, or missed. No activation on status moves.
- **AdaptiveShift:** Pixit, Bitrix, Prismorph. Before a damaging opponent move resolves, after accuracy and protection checks, select uniformly among single types with 0.5x effectiveness against its actual type, excluding 0x immunities. If none, retain current type. Apply change before immunity and damage checks; once per incoming move, not per hit. Status, fixed-damage, residual and ally/self attacks do not trigger. Retain type while active; proposed reset to Normal when switching or leaving battle. Regular STAB only if the attack's own type matches current type. No automatic offensive conversion.
- **PrimordialBalance:** Terralidon only. Ground/Dragon defensive typing. Water moves receive full 1.5x STAB as if Water were a third offensive type; Ground and Dragon use normal STAB. No extra Flying STAB. In every active weather condition, proposed 1.2x direct attack damage multiplier, including sun, rain, sandstorm, snow/hail and other supported weather variants. This stacks multiplicatively with normal STAB and weather effects; no additional boost in clear weather, no automatic weather or extra defensive typing. Weather boost magnitude is proposed pending playtesting.
- **Chaos Pulse:** 110 power, 100 accuracy, 10 PP, special; uniform Fire/Ice/Electric/Grass/Water/Ghost/Dark/Psychic/Ground/Dragon; guaranteed ordinary 1.5x STAB regardless of type, normal effectiveness, no secondary effect. Learned by Oblivyre at level 50.

## Acquisition and other defaults
- commonFusions: as soon as all eligible parents are available and machine unlocked.
- legendaryParentFusions: late-game as parents become available.
- Terralidon: proposed post-Champion.
- regularStarters: choose one at level 5, lab-made, no machine requirement.
- Shadelet: proposed unlock after first Champion clear.
- Pixit: Kai exclusive, proposed later reward after his postgame storyline.
- catchability: machine or scripted reward only; no wild spawns in initial release.
- breeding: initially undiscoverable egg group so no bypass of fusion requirements.
- gender: fusion species genderless by default as a provisional simplification; starter normal gender ratios except Shadelet and Pixit lines genderless.
- growthRate: Medium Slow for starter lines and most fusions; Slow for fusion BST >= 630.
- evYield: 2 for fused species (highest role stat), 3 for Terralidon and legendary-parent fusions; first/mid/final starter stage yields 1/2/3.
- abilities: slash means standard alternatives unless described as hidden; assign deterministic first slot for initial testing, then support alternate slot in final.
- moves: first four fusion moves are starting level-40 kit; later moves spaced by five levels from level 45, also accessible through reminder once eligible. Starter level entries shared across line; evolution-only moves available once evolved. Existing engine TM compatibility to be mapped before integration..

## Decisions pending before implementation
- Confirm Midnight Lycanroc + Obstagoon for Fenroth, Charmander + Aron for Cindlet, and provisional Dreadmaul/legendary recipes. Fully evolved Scizor and Kingambit recipes confirmed.
- Terralidon: Ground/Dragon defensive type, Water STAB and benefit from all weather confirmed. Confirm proposed 20% weather damage boost, postgame access, and 780 BST during balance review.
- Confirm Adaptive Shift switch reset, hit order, non-triggering effects, and random resisting type selection.
- Confirm starter abilities, evolution levels, move availability and final TM bitsets against actual engine; in-game balance playtest remains required.
- Armored canine concept is excluded (no approved sprites, overlaps Auralith pairing); saved/unfinished Gravitron and Aqualith concepts also excluded. No assumption that these are playable or that current ROM is built.
