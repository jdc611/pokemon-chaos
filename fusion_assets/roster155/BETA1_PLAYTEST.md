# Fusion Beta 1 — developer playtest handoff

**Status: compile-tested candidate, not a complete-playthrough certification.**

Pinned game-code revision: `b3532b9ff051a630472c6ba85e8ecafbb9dca5c4`

- Production compile: [passed](https://github.com/jdc611/pokemon-chaos/actions/runs/53063611884).
- Native mGBA regression suite: [26 passed](https://github.com/jdc611/pokemon-chaos/actions/runs/53063611835).
- Flash save/reload test: party, individual victories, hidden ability, coins, custom Dex, game-clear flag and quest ledger restored.
- Production link: 27,876,508 bytes of ROM region used (83.08% of the 32 MiB capacity).
- The workflows saved logs, not a downloadable game binary.

## Scope

182 regional entries, six alternate forms; 49 recipes; original custom roster and story additions, three gym circuits, gated rematches, legendary content, relic exchange, arcade, battle tower, and regular/hidden ability options.

## Non-spoiler playtest matrix

Start a fresh save; retain a backup of any older save. This is a beta and older-save compatibility is not certified.

| Priority | Exercise | Acceptance |
|---|---|---|
| P0 | New game, starter menu and all offered ordinary starters | Sprite, name, selection, battle, and save are consistent. |
| P0 | First route and first three badges | No blockers; progression, trainer levels, cap, healing and encounters feel fair. |
| P0 | First fusion machine visit | Invalid or undertrained parents rejected; eligible preview clear; cancellation non-destructive; confirmed fusion consumes only chosen parents. |
| P0 | Full first League and championship | Singles, victory flags, return and postgame unlock work. |
| P0 | Second gym assignments | Each gate is announced, incomplete tasks block access, completion is remembered and rematches use the intended teams. |
| P0 | Second League and championship | Two paired doubles battles precede the final champion; mastery unlocks persist. |
| P0 | Save and reload after each major milestone | Party, coins, ability slots, custom Dex, victories, relics and assignment progress persist. |
| P1 | Arcade | All games, coin refill, prize preview, normal/shiny/hidden tiers, cancellation, party/PC delivery. |
| P1 | Custom graphics | Front/back orientation, outlines, palette, animation, party icon and shiny display. |
| P1 | Evolution and ability changes | Evolution timing, capsule selection, patch acquisition, special transformation behavior. |
| P1 | Legendary quest | Gates, navigation and return paths; no location spoilers in this document. |
| P1 | Final gym circuit and tower | Challenge escalation, reward once-only behavior, repeatable tower progression. |

## Defect report

Record game-code revision, emulator/version, current milestone, map or NPC, party, expected result and actual result. Include a screenshot and save if available. Prioritize crashes, save corruption and blocked progression before cosmetic fixes. Detailed hidden-location documentation remains separate.
