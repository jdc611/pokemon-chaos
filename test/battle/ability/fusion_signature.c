#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Fusion: Winterbloom absorbs a damaging Ice move and raises Speed")
{
    GIVEN {
        PLAYER(SPECIES_VERDAFROST) { Ability(ABILITY_WINTERBLOOM); }
        OPPONENT(SPECIES_PIXIT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ICE_BEAM); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_WINTERBLOOM);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        MESSAGE("Verdafrost's Speed rose!");
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Fusion: Nimblo can enter all four weather forms")
{
    enum Move weather;
    enum Species form;
    PARAMETRIZE { weather = MOVE_SUNNY_DAY; form = SPECIES_NIMBLO_SUN; }
    PARAMETRIZE { weather = MOVE_RAIN_DANCE; form = SPECIES_NIMBLO_RAIN; }
    PARAMETRIZE { weather = MOVE_SANDSTORM; form = SPECIES_NIMBLO_SAND; }
    PARAMETRIZE { weather = MOVE_SNOWSCAPE; form = SPECIES_NIMBLO_SNOW; }
    GIVEN {
        PLAYER(SPECIES_NIMBLO) { Ability(ABILITY_FORECAST); }
        OPPONENT(SPECIES_PIXIT);
    } WHEN {
        TURN { MOVE(player, weather); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FORECAST);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, form);
    }
}

SINGLE_BATTLE_TEST("Fusion: Triavon becomes its hero form only after being withdrawn")
{
    GIVEN {
        PLAYER(SPECIES_TRIAVON) { Ability(ABILITY_ZERO_TO_HERO); }
        PLAYER(SPECIES_PIXIT);
        OPPONENT(SPECIES_PIXIT);
    } WHEN {
        TURN { MOVE(player, MOVE_U_TURN); SEND_OUT(player, 1); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_U_TURN, player);
        ABILITY_POPUP(player, ABILITY_ZERO_TO_HERO);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TRIAVON_HERO);
    }
}

SINGLE_BATTLE_TEST("Fusion: Adaptive Guard retains the type of its last damaging attack resistance")
{
    GIVEN {
        PLAYER(SPECIES_PRISMORPH) { Ability(ABILITY_ADAPTIVE_GUARD); }
        OPPONENT(SPECIES_PIXIT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_FLAMETHROWER); }
        TURN { MOVE(player, MOVE_FLAMETHROWER); MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAMETHROWER, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAMETHROWER, player);
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_FIRE);
        EXPECT_EQ(player->types[1], TYPE_FIRE);
    }
}

SINGLE_BATTLE_TEST("Fusion: Adaptive Guard re-adapts on another damaging attack, not on status moves")
{
    GIVEN {
        PLAYER(SPECIES_PRISMORPH) { Ability(ABILITY_ADAPTIVE_GUARD); }
        OPPONENT(SPECIES_PIXIT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_FLAMETHROWER); }
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_WATER);
        EXPECT_EQ(player->types[1], TYPE_WATER);
    }
}
