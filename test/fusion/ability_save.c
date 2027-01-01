#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "pokedex.h"
#include "party_menu.h"
#include "coins.h"
#include "event_data.h"
#include "load_save.h"
#include "save.h"
#include "chaos_observations.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/pokedex.h"
#include "test/test.h"

TEST("Fusion: native ability choice clears the arcade hidden marker and honors both ordinary slots")
{
    struct Pokemon mon;
    CreateMonWithIVs(&mon, SPECIES_CHAMIN, 20, 123, OTID_STRUCT_PRESET(456), 15);
    u8 hidden = 2;
    u16 marker = CHAOS_ABILITY_NATIVE_HIDDEN;
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &hidden);
    SetMonData(&mon, MON_DATA_CHAOS_STARTER_ABILITY, &marker);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_MAGIC_GUARD);
    PartyMenuSetNativeAbilitySlot(&mon, 0);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_SOUNDPROOF);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_CHAOS_STARTER_ABILITY), ABILITY_NONE);
    PartyMenuSetNativeAbilitySlot(&mon, 1);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_SYNCHRONIZE);
    PartyMenuSetNativeAbilitySlot(&mon, 2);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_MAGIC_GUARD);
    u16 species = SPECIES_CHROMANCE;
    SetMonData(&mon, MON_DATA_SPECIES, &species);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_MAGIC_GUARD);
}

TEST("Fusion: native save and reload retain party, training, coins, custom Dex and quest ledger")
{
    if (!gFlashMemoryPresent)
        CheckForFlashMemory();
    EXPECT_EQ(gFlashMemoryPresent, TRUE);
    Save_ResetSaveCounters();
    ZeroPlayerPartyMons();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    CreateMonWithIVs(mon, SPECIES_VIREXAL, 45, 123, OTID_STRUCT_PRESET(456), 15);
    PartyMenuSetNativeAbilitySlot(mon, 2);
    u8 victories = 12;
    SetMonData(mon, MON_DATA_FUSION_VICTORIES, &victories);
    CalculatePlayerPartyCount();
    SetCoins(2345);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_POSTGAME_GYMS, 5);
    VarSet(VAR_FUSION_RELIC_BALANCE, 17);
    VarSet(VAR_FUSION_ORIGIN_PROGRESS, 271);
    FusionDexReset();
    FusionDexGetSet(181, FLAG_SET_CAUGHT);
    HandleSavingData(SAVE_NORMAL);
    EXPECT_EQ(gDamagedSaveSectors, 0);
    ZeroPlayerPartyMons();
    SetCoins(0);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_FUSION_POSTGAME_GYMS, 0);
    VarSet(VAR_FUSION_RELIC_BALANCE, 0);
    VarSet(VAR_FUSION_ORIGIN_PROGRESS, 0);
    FusionDexReset();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_VIREXAL);
    EXPECT_EQ(GetMonData(mon, MON_DATA_FUSION_VICTORIES), 12);
    EXPECT_EQ(GetMonAbility(mon), ABILITY_HEATPROOF);
    EXPECT_EQ(GetCoins(), 2345);
    EXPECT_EQ(FlagGet(FLAG_SYS_GAME_CLEAR), TRUE);
    EXPECT_EQ(VarGet(VAR_FUSION_POSTGAME_GYMS), 5);
    EXPECT_EQ(VarGet(VAR_FUSION_RELIC_BALANCE), 17);
    EXPECT_EQ(VarGet(VAR_FUSION_ORIGIN_PROGRESS), 271);
    EXPECT_EQ(FusionDexGetSet(181, FLAG_GET_CAUGHT), TRUE);
}
