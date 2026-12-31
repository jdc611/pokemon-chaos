#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/opponents.h"
#include "fusion/relics.h"
#include "test/test.h"

// These functions are the same specials called by the actual field scripts.
static u16 Assignment(u16 index)
{
    gSpecialVar_0x8004 = index;
    FusionMasterAssignment();
    return gSpecialVar_Result;
}
static u16 Claim(u16 bit)
{
    gSpecialVar_0x8004 = bit;
    FusionMasterTaskClaim();
    return gSpecialVar_Result;
}
static u16 GymWin(u16 index)
{
    gSpecialVar_0x8004 = index;
    FusionPostgameGymWin();
    return gSpecialVar_Result;
}

TEST("Fusion: master circuit requires assignments and preserves one-time rewards")
{
    FlagClear(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_GIFTS, 0x3F); // All six original research gifts claimed.
    VarSet(VAR_FUSION_POSTGAME_GYMS, 0);
    VarSet(VAR_FUSION_RELIC_BALANCE, 0);
    VarSet(VAR_FUSION_RELIC_REWARDS, 0x0FFF);
    EXPECT_EQ(Assignment(0), FALSE);
    EXPECT_EQ(Claim(8), FALSE);
    EXPECT_EQ(GymWin(0), FALSE);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT_EQ(GymWin(0), FALSE);
    EXPECT_EQ(Claim(8), TRUE);
    EXPECT_EQ(Claim(8), FALSE);
    EXPECT_EQ(Assignment(0), TRUE);
    EXPECT_EQ(GymWin(0), TRUE);
    EXPECT_EQ(GymWin(0), FALSE);
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_BALANCE), 3);
    EXPECT_EQ(VarGet(VAR_FUSION_GIFTS) & 0x3F, 0x3F);
    EXPECT_EQ(Claim(13), TRUE);
    EXPECT_EQ(Claim(6), TRUE);
    EXPECT_EQ(Assignment(5), FALSE);
    EXPECT_EQ(GymWin(5), FALSE);
    EXPECT_EQ(Claim(7), TRUE);
    EXPECT_EQ(Assignment(5), TRUE);
    EXPECT_EQ(GymWin(5), TRUE);
    EXPECT_EQ(Claim(14), FALSE); // Blaine uses a specimen, not a generic task.
    EXPECT_EQ(Claim(16), FALSE);
    EXPECT_EQ(Assignment(8), FALSE);
    EXPECT_EQ(GymWin(8), FALSE);
    EXPECT_EQ(VarGet(VAR_FUSION_POSTGAME_GYMS), (1u << 0) | (1u << 5));
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_BALANCE), 8);
    FusionMasterChampionWin();
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_REWARDS), 0x0FFF);
    FusionFinalGymStatus();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    // The other masters have now been defeated as well.
    VarSet(VAR_FUSION_POSTGAME_GYMS, 255);
    FusionMasterChampionWin();
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_REWARDS), 0x8FFF);
    for (u16 trainer = TRAINER_FUSION_FINALGYM_BROCK; trainer <= TRAINER_FUSION_FINALGYM_GIOVANNI; trainer++)
        FlagClear(TRAINER_FLAGS_START + trainer);
    FusionFinalGymStatus();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    for (u16 trainer = TRAINER_FUSION_FINALGYM_BROCK; trainer < TRAINER_FUSION_FINALGYM_GIOVANNI; trainer++)
        FlagSet(TRAINER_FLAGS_START + trainer);
    FusionFinalGymStatus();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    FlagSet(TRAINER_FLAGS_START + TRAINER_FUSION_FINALGYM_GIOVANNI);
    FusionFinalGymStatus();
    EXPECT_EQ(gSpecialVar_Result, 2);
}

TEST("Fusion: specimen assignment accepts only a fire fusion and records it permanently")
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_GIFTS, 0x3F);
    VarSet(VAR_FUSION_POSTGAME_GYMS, 0);
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gParties[B_TRAINER_PLAYER][0], SPECIES_CINDLET, 40, 1, OTID_STRUCT_PRESET(123), 15);
    FusionBlaineAssignment();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(Assignment(6), FALSE);
    CreateMonWithIVs(&gParties[B_TRAINER_PLAYER][0], SPECIES_MAGMAVEX, 40, 2, OTID_STRUCT_PRESET(123), 15);
    FusionBlaineAssignment();
    EXPECT_EQ(gSpecialVar_Result, 2);
    EXPECT_EQ(Assignment(6), TRUE);
    ZeroPlayerPartyMons();
    FusionBlaineAssignment();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(VarGet(VAR_FUSION_GIFTS), 0x403F);
}

TEST("Fusion: Origin quest rejects early claims and requires every guardian")
{
    FlagClear(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_ORIGIN_PROGRESS, 256);
    VarSet(VAR_FUSION_ROAMER_CAUGHT, 0);
    VarSet(VAR_FUSION_RELIC_BALANCE, 0);
    gSpecialVar_0x8004 = 0;
    FusionOriginCaptured();
    EXPECT_EQ(VarGet(VAR_FUSION_ORIGIN_PROGRESS), 256);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    for (u16 i = 0; i < 4; i++)
    {
        gSpecialVar_0x8004 = i;
        FusionOriginCaptured();
        FusionOriginCaptured();
    }
    EXPECT_EQ(VarGet(VAR_FUSION_ORIGIN_PROGRESS), 271);
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_BALANCE), 4);
    gSpecialVar_0x8004 = 4;
    FusionOriginCaptured();
    VarSet(VAR_FUSION_ROAMER_CAUGHT, 30);
    FusionOriginCompletion();
    EXPECT_EQ(VarGet(VAR_FUSION_ORIGIN_PROGRESS), 271);
    VarSet(VAR_FUSION_ROAMER_CAUGHT, 31);
    FusionOriginCompletion();
    FusionOriginCompletion();
    EXPECT_EQ(VarGet(VAR_FUSION_ORIGIN_PROGRESS), 783);
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_BALANCE), 14);
}
