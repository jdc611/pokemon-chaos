# Bondbound's eight affinities

An arrow means the attacker has a 1.5x affinity multiplier:
Aqua → Flame → Alloy → Mind → Force → Surge → Aqua.
The reverse direction is 0.75x except Flame → Aqua, which is immune (0x).
Force → Force is 1.5x. Radiance and Void are strong against each other (1.5x)
and neutral against every other affinity, including themselves. All additional
matchups are neutral (1x). Dual defending affinities multiply independently;
duplicates are counted once. STAB remains 1.5x. The Tidal Wave ability
overrides affinity for the first damaging hit, including an immunity, and
reduces accuracy as previously implemented.

| Partner | Base | Modified |
|---|---|---|
| Morfex | Mind / Alloy | Mind / Force |
| Ursarok | Force | Void / Alloy |
| Solraith | Void | Void / Radiance |
| Tiderook | Aqua | Aqua |
| Veyrion | Surge | Surge |
| Cindervex | Flame | Flame |

Existing move and partner IDs are unchanged. Universal basic Force moves
provide coverage against Aqua. The battle display uses the same affinity
calculation as damage to show an up arrow, down arrow, neutral dash or X
(immunity). Status moves show no indicator. With Tidal Wave ready, the
indicator describes the first hit; a barrier, guard, accuracy, or recoil
may still change the actual result.
