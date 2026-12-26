# Greywake initiation (native engine)

A first original story location in Project Chimera. The native new-game field callback loads Greywake rather than the old opening map. Existing saves are not migrated. Use a new save for testing.

- North console: Warden Maelin Voss.
- Three central terminals: Morfex, Ursarok, Solraith (left to right). One permanent choice, at level 5, with a randomized individual and a small starter move kit. Binding refuses a nonempty party or a prior choice.
- Southeast console: one-on-one training echo; a loss permits retry. A victory advances the persisted story state without replacing the player's partner.
- Southwest console: Nia Sable and the first relay clue. The hall is intentionally a closed chapter slice until an original connecting area is added.

The original tile graphics are original indexed 4bpp art. The engine's existing UI, debug trainer renderer, legacy title/setup, world map section, move identifiers, and debug battle implementation are retained in this source slice. The trial uses debug battle infrastructure; its XP and return flow need emulator verification before treating it as final progression. No global one-partner enforcement, randomized move learning, modification unlocks, or evolution removal is claimed here.
