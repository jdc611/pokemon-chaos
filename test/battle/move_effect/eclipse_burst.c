#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Fusion: Eclipse Burst rolls a new type when executed, including immunity")
{
    GIVEN {
        PLAYER(SPECIES_OBLIVYRE) { Speed(100); }
        OPPONENT(SPECIES_NIMBLO) { Speed(20); MaxHP(250); HP(250); }
    } WHEN {
        TURN { MOVE(player, MOVE_ECLIPSE_BURST, WITH_RNG(RNG_ECLIPSE_BURST, 13)); }
    } THEN {
        // Index 13 is Ghost; normal-form Nimblo is immune.
        EXPECT_EQ(opponent->hp, 250);
    }
}

SINGLE_BATTLE_TEST("Fusion: Eclipse Burst can roll a super-effective non-Dark type")
{
    GIVEN {
        PLAYER(SPECIES_OBLIVYRE) { Speed(100); }
        OPPONENT(SPECIES_CINDLET) { Speed(20); MaxHP(250); HP(250); }
    } WHEN {
        TURN { MOVE(player, MOVE_ECLIPSE_BURST, WITH_RNG(RNG_ECLIPSE_BURST, 2)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ECLIPSE_BURST, player);
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
    }
}
