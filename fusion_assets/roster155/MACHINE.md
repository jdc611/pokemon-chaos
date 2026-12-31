# Native fusion machine integration

Two existing map interactions now open the same fusion terminal: a research technician in Celadon City's Pokémon Center and the computer in Cinnabar's research room. The layout and all existing Chaos services remain unchanged.

Selection uses the existing party picker. The portable recipe/eligibility core supplies the output and minimum parent level. The adapter prevents duplicate slots, non-final forms, eggs, fainted parents, insufficient levels or active victories, unsupported recipes and premature triple fusion. Held items must be removed first. Preview is non-destructive, and confirmation revalidates identities before constructing the new creature and synchronously replacing the selected parents with it. Nonparents retain their complete records and order.

Active wins accrue once per individual in a won non-link career battle if the mon actually announces a selected move; loss, catch, escape, mere participation and Exp Share do not award progress. The count saturates at fifteen using previously unused bits of the existing encrypted monster record. No save structure expands. Original parent IDs and recipes remain unchanged.

Output receives its native species stats, initial level-up moves, random IVs and personality, and zero active victories. Three-parent fusion is gated by the existing game-clear flag and the exact recipe. Party UI, build and save/reload must be playtested before release.


The legendary five-parent convergence is offered at the same terminals only after the first championship and when all five exact guardians are present in the party. The preview selects their distinct slots, validates the normal eligibility rules, and identifies the result. Confirmation explicitly warns of permanent consumption; the commit rechecks every identity and preserves any sixth party member. The Fusion Dex displays all five parent slots across two pages, revealing only caught species. Omniscience bypasses ordinary accuracy/evasion checks and prevents critical hits against its bearer; it does not bypass Protect, type immunity, or semi-invulnerability. Native compilation and emulator testing are tracked separately.
