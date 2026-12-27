# Bondbound world: first complete campaign route

A native, original map expansion of the existing project-chimera branch. The
eight required encounters are placed in Greywake, Ashline Market, Tidebridge,
Hollow Archive, Stormreach, Redglass Ridge, Iron Gate and Quiet Spire.
Walking onto a road threshold moves to the next region after the local encounter
is won. Backtracking stays available. Field stations allow practice, build edits,
moves, instincts and accessories, but cannot advance the main story remotely.

The Field Yard gives every current partner one ability challenge. Six additional
optional areas can be reached with capability-specific interactions. Each cache
has one persistent reward, using reserved bond-event bits 16–27. No required
story gate depends on species, a modification or an optional reward. The two
field opportunities per partner each grant 3 and 4 bond points; the latter also
unlocks an existing accessory early.

Capabilities are data-driven in field.c, not tied to battle typing or to map
scripts. A future species can reuse a capability or add another one by extending
the capability enum/table and site data. The starter list pages automatically and the move eligibility mask supports up
to 64 species. Starter move slots are species data, and sprite/palette packing
reads ordered asset folders. Adding partners still requires normal battle data,
move pools, palettes and four original sprites. The separate learned-move mask
currently supports up to 64 distinct moves.

The native maps use the existing original Greywake tileset with newly authored
16x16 terrain, humanoid markers, doors and field obstacles. They are simple
original static character markers, not animated overworld NPCs. The existing
native movement and map pipeline are retained. No original game story map or
music is used in the new route. The old region-map and other legacy UI outside
the new world are not redesigned by this change.

Run python3 bondbound/world/build_world.py at the repository root to regenerate
the world and check reachability. This requires Pillow solely for the exact
indexed tile sheet packing. The native compile workflow tests all source modules,
the core systems, map generation and reachability. A successful native link is
not equivalent to an emulator playthrough; the first actual route playtest
should begin with a new save.
