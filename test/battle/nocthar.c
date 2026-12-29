#include "global.h"
#include "pokemon.h"
#include "event_data.h"
#include "run_settings.h"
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

extern void GiveChaosOakStarter(void);
extern void ResolveChaosOakStarters(void);

TEST("Nocthar custom line: Oak starter resolves and is granted at level 5")
{
    ZeroPlayerPartyMons();
    gSaveBlock3Ptr->starterMode = RUN_STARTER_KANTO;
    gSpecialVar_0x8004 = 0;
    ResolveChaosOakStarters();
    EXPECT_EQ(gSpecialVar_0x8005, SPECIES_LUNIMP);
    GiveChaosOakStarter();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_LUNIMP);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 5);
}
