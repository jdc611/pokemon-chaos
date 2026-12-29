#include "global.h"
#include "pokemon.h"
#include "move.h"
#include "test/test.h"
#include "test/battle.h"

TEST("Nocthar custom line: native typing, abilities, fixed level evolutions")
{
    struct Pokemon mon;
    bool32 canStop = FALSE;
    EXPECT_EQ(GetSpeciesType(SPECIES_LUNIMP, 0), TYPE_DARK);
    EXPECT_EQ(GetSpeciesType(SPECIES_NOCTHAR_MEGA, 1), TYPE_PSYCHIC);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_NOCTHAR, 0), ABILITY_STRONG_JAW);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_NOCTHAR_MEGA, 0), ABILITY_TOUGH_CLAWS);
    CreateRandomMonWithIVs(&mon, SPECIES_LUNIMP, 15, 0);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), SPECIES_NONE);
    CreateRandomMonWithIVs(&mon, SPECIES_LUNIMP, 16, 0);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), SPECIES_VEYLUP);
    CreateRandomMonWithIVs(&mon, SPECIES_VEYLUP, 35, 0);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), SPECIES_NONE);
    CreateRandomMonWithIVs(&mon, SPECIES_VEYLUP, 36, 0);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), SPECIES_NOCTHAR);
    EXPECT_EQ(GetRandomEvolutionTargetForSettings(SPECIES_LUNIMP, 0, 12345), SPECIES_VEYLUP);
}

TEST("Nocthar custom line: Psycho Rend is physical Psychic damage")
{
    EXPECT_EQ(GetMoveType(MOVE_PSYCHO_REND), TYPE_PSYCHIC);
    EXPECT_EQ(GetMoveCategory(MOVE_PSYCHO_REND), DAMAGE_CATEGORY_PHYSICAL);
    EXPECT_EQ(GetMovePower(MOVE_PSYCHO_REND), 90);
}

SINGLE_BATTLE_TEST("Nocthar custom line: Noctharite enables Mega Evolution")
{
    GIVEN {
        PLAYER(SPECIES_NOCTHAR) { Item(ITEM_NOCTHARITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_NOCTHAR_MEGA);
    }
}
