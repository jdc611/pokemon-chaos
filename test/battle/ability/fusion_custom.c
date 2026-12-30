#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Fusion: Triavon becomes heroic after switching out and returning")
{
    GIVEN {
        PLAYER(SPECIES_TRIAVON) { Ability(ABILITY_ZERO_TO_HERO); }
        PLAYER(SPECIES_CINDLET);
        OPPONENT(SPECIES_NIMBLO);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TRIAVON_HERO);
    }
}

SINGLE_BATTLE_TEST("Fusion: Nimblo changes to its corresponding weather form")
{
    enum Move move;
    enum Species expected;
    PARAMETRIZE { move = MOVE_SUNNY_DAY; expected = SPECIES_NIMBLO_SUN; }
    PARAMETRIZE { move = MOVE_RAIN_DANCE; expected = SPECIES_NIMBLO_RAIN; }
    PARAMETRIZE { move = MOVE_SANDSTORM; expected = SPECIES_NIMBLO_SAND; }
    PARAMETRIZE { move = MOVE_SNOWSCAPE; expected = SPECIES_NIMBLO_SNOW; }
    GIVEN {
        PLAYER(SPECIES_NIMBLO) { Ability(ABILITY_FORECAST); }
        OPPONENT(SPECIES_TRIAVON);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } THEN {
        EXPECT_EQ(player->species, expected);
    }
}

SINGLE_BATTLE_TEST("Fusion: Adaptive Guard resists incoming attacks and retains the new type")
{
    GIVEN {
        PLAYER(SPECIES_PRISMORPH) { Ability(ABILITY_ADAPTIVE_GUARD); Speed(100); }
        OPPONENT(SPECIES_CINDLET) { Speed(50); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_EMBER); }
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_FIRE);
        EXPECT_EQ(player->types[1], TYPE_FIRE);
    }
}

SINGLE_BATTLE_TEST("Fusion: Adaptive Guard ignores status moves")
{
    GIVEN {
        PLAYER(SPECIES_PRISMORPH) { Ability(ABILITY_ADAPTIVE_GUARD); }
        OPPONENT(SPECIES_CINDLET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_NORMAL);
    }
}
