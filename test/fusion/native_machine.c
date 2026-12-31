#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "fusion/relics.h"
#include "constants/items.h"
#include "fusion/core.h"
#include "fusion/machine.h"
#include "test/test.h"

static void MakeParent(u32 slot, enum Species species, u8 level, u32 personality, u8 wins)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    CreateMonWithIVs(mon, species, level, personality, OTID_STRUCT_PRESET(123), 15);
    SetMonData(mon, MON_DATA_FUSION_VICTORIES, &wins);
}

static void PreviewPair(u16 first, u16 second)
{
    gSpecialVar_0x8005 = first;
    gSpecialVar_0x8006 = second;
    gSpecialVar_0x8008 = 2;
    FusionMachinePreview();
}

TEST("Fusion: native party commit consumes only the chosen parents")
{
    ZeroPlayerPartyMons();
    MakeParent(0, SPECIES_VIREXAL, 45, 1, 15);
    MakeParent(1, SPECIES_CINDLET, 20, 2, 4);
    MakeParent(2, SPECIES_CHAOSSAL, 40, 3, 15);
    CalculatePlayerPartyCount();
    struct Pokemon survivor = gParties[B_TRAINER_PLAYER][1];
    PreviewPair(2, 0);
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MAGMAVEX);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 40);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FUSION_VICTORIES), 0);
    EXPECT_EQ(memcmp(&gParties[B_TRAINER_PLAYER][1], &survivor, sizeof(survivor)), 0);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_CANCELLED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
}

TEST("Fusion: native preview rejects untrained parents and stale confirmations")
{
    ZeroPlayerPartyMons();
    MakeParent(0, SPECIES_VIREXAL, 45, 1, 14);
    MakeParent(1, SPECIES_CHAOSSAL, 40, 2, 15);
    CalculatePlayerPartyCount();
    PreviewPair(0, 1);
    EXPECT_EQ(gSpecialVar_Result, FUSION_NOT_ELIGIBLE);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_CANCELLED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    u8 wins = 15;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FUSION_VICTORIES, &wins);
    PreviewPair(0, 0);
    EXPECT_EQ(gSpecialVar_Result, FUSION_DUPLICATE);
    PreviewPair(0, 1);
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    MakeParent(1, SPECIES_CHAOSSAL, 40, 3, 15);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_CANCELLED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_VIREXAL);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_PERSONALITY), 3);
}

TEST("Fusion: individual battle credit survives boxed data round trip and clamps at fifteen")
{
    struct Pokemon before, after;
    CreateMonWithIVs(&before, SPECIES_VIREXAL, 45, 123, OTID_STRUCT_PRESET(456), 15);
    u8 wins = 12;
    SetMonData(&before, MON_DATA_FUSION_VICTORIES, &wins);
    struct BoxPokemon stored = before.box;
    BoxMonToMon(&stored, &after);
    EXPECT_EQ(GetMonData(&after, MON_DATA_FUSION_VICTORIES), 12);
    EXPECT_EQ(GetMonData(&after, MON_DATA_SPECIES), SPECIES_VIREXAL);
    EXPECT_EQ(GetMonData(&after, MON_DATA_PERSONALITY), 123);
    wins = 255;
    SetMonData(&after, MON_DATA_FUSION_VICTORIES, &wins);
    EXPECT_EQ(GetMonData(&after, MON_DATA_FUSION_VICTORIES), 15);
    EXPECT_EQ(GetMonData(&before, MON_DATA_FUSION_VICTORIES), 12);
}

TEST("Fusion: rare replacement requires the second championship and a caught species")
{
    // The first research entry follows the 34 original vendor entries.
    const u16 aevorynStockId = 34;
    FlagSet(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_RELIC_REWARDS, 0);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_AEVORYN), FLAG_SET_CAUGHT);
    gSpecialVar_Result = aevorynStockId;
    FusionRelicPreview();
    EXPECT_EQ(gSpecialVar_Result, 1);
    VarSet(VAR_FUSION_RELIC_REWARDS, 1u << 15);
    gSpecialVar_Result = aevorynStockId;
    FusionRelicPreview();
    EXPECT_EQ(gSpecialVar_Result, 0);
    // The next uncaught entry must remain hidden even after mastery.
    gSpecialVar_Result = aevorynStockId + 1;
    FusionRelicPreview();
    EXPECT_EQ(gSpecialVar_Result, 1);
}
