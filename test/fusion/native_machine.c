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


TEST("Fusion: three-parent native transaction is champion-gated and order independent")
{
    ZeroPlayerPartyMons();
    FlagClear(FLAG_SYS_GAME_CLEAR);
    MakeParent(0, SPECIES_KYOGRE, 54, 1, 15);
    MakeParent(1, SPECIES_CINDLET, 20, 2, 4);
    MakeParent(2, SPECIES_RAYQUAZA, 60, 3, 15);
    MakeParent(3, SPECIES_GROUDON, 50, 4, 15);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8005 = 3;
    gSpecialVar_0x8006 = 0;
    gSpecialVar_0x8007 = 2;
    gSpecialVar_0x8008 = 3;
    FusionMachinePreview();
    EXPECT_EQ(gSpecialVar_Result, FUSION_LOCKED);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_CANCELLED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 4);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    FusionMachinePreview();
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_TERRALIDON);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 50);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_PERSONALITY), 2);
}

TEST("Fusion: five-parent native transaction preserves the sixth party member")
{
    ZeroPlayerPartyMons();
    FlagSet(FLAG_SYS_GAME_CLEAR);
    MakeParent(0, SPECIES_GUSTAVORE, 50, 1, 15);
    MakeParent(1, SPECIES_CINDLET, 20, 2, 4);
    MakeParent(2, SPECIES_OCULYRA, 55, 3, 15);
    MakeParent(3, SPECIES_ECHORYN, 60, 4, 15);
    MakeParent(4, SPECIES_OLFACTYR, 52, 5, 15);
    MakeParent(5, SPECIES_SENSARITH, 49, 6, 14);
    CalculatePlayerPartyCount();
    FusionMachineFiveAvailable();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    FusionMachinePreviewFive();
    EXPECT_EQ(gSpecialVar_Result, FUSION_NOT_ELIGIBLE);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_CANCELLED);
    EXPECT_EQ(CalculatePlayerPartyCount(), 6);
    u8 wins = 15;
    SetMonData(&gParties[B_TRAINER_PLAYER][5], MON_DATA_FUSION_VICTORIES, &wins);
    FusionMachinePreviewFive();
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    FusionMachineCommit();
    EXPECT_EQ(gSpecialVar_Result, FUSION_OK);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_OMNISENT);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 49);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_PERSONALITY), 2);
    FusionMachineFiveAvailable();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
}

TEST("Fusion: actual move participation counts once per victory and not on losses")
{
    ZeroPlayerPartyMons();
    FlagClear(FLAG_SYS_GAME_CLEAR);
    MakeParent(0, SPECIES_VIREXAL, 45, 1, 0);
    MakeParent(1, SPECIES_CHAOSSAL, 45, 2, 0);
    gBattleTypeFlags = 0;
    gBattlerAttacker = 0;
    gChosenActionByBattler[0] = B_ACTION_USE_MOVE;
    gBattlerPartyIndexes[0] = 0;
    FusionBattleBegin();
    FusionBattleNoteMove();
    FusionBattleNoteMove();
    gBattleOutcome = B_OUTCOME_WON;
    FusionBattleFinish();
    FusionBattleFinish();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FUSION_VICTORIES), 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FUSION_VICTORIES), 0);
    FusionBattleBegin();
    gBattlerPartyIndexes[0] = 1;
    FusionBattleNoteMove();
    gBattleOutcome = B_OUTCOME_LOST;
    FusionBattleFinish();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FUSION_VICTORIES), 0);
    FusionBattleBegin();
    gBattleTypeFlags = BATTLE_TYPE_LINK;
    FusionBattleNoteMove();
    gBattleOutcome = B_OUTCOME_WON;
    FusionBattleFinish();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FUSION_VICTORIES), 0);
    gBattleTypeFlags = 0;
}
