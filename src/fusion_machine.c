// Native adapter for the approved order-independent fusion core.
#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "battle_controllers.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/pokedex.h"
#include "fusion/core.h"
#include "fusion/machine.h"
#include "fusion/relics.h"

// Extra UI result; portable model error codes are unchanged.
#define FUSION_REMOVE_ITEMS 8

struct FusionBattleIdentity
{
    u32 personality;
    u32 otId;
};

static EWRAM_DATA struct FusionBattleIdentity sActive[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sActiveCount = 0;
static EWRAM_DATA bool8 sPreviewReady = FALSE;
static EWRAM_DATA u8 sPreviewSlots[FUSION_MAX_PARENTS] = {0};
static EWRAM_DATA struct FusionBattleIdentity sPreviewIds[FUSION_MAX_PARENTS] = {0};
static EWRAM_DATA u8 sPreviewCount = 0;
static EWRAM_DATA struct FusionResult sPreviewResult = {0};

static struct FusionBattleIdentity Identity(struct Pokemon *mon)
{
    return (struct FusionBattleIdentity){
        GetMonData(mon, MON_DATA_PERSONALITY),
        GetMonData(mon, MON_DATA_OT_ID)
    };
}

static bool32 SameIndividual(struct FusionBattleIdentity a, struct FusionBattleIdentity b)
{
    return a.personality == b.personality && a.otId == b.otId;
}

static bool32 IsCareerBattle(void)
{
    return !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED
        | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_SAFARI
        | BATTLE_TYPE_CATCH_TUTORIAL | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL
        | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_GHOST | BATTLE_TYPE_POKEDUDE));
}

void FusionBattleBegin(void)
{
    sActiveCount = 0;
}

void FusionBattleNoteMove(void)
{
    if (!IsCareerBattle() || GetBattlerTrainer(gBattlerAttacker) != B_TRAINER_PLAYER
        || gChosenActionByBattler[gBattlerAttacker] != B_ACTION_USE_MOVE
        || gBattlerPartyIndexes[gBattlerAttacker] >= PARTY_SIZE)
        return;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gBattlerPartyIndexes[gBattlerAttacker]];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return;
    struct FusionBattleIdentity id = Identity(mon);
    for (u32 i = 0; i < sActiveCount; i++)
        if (SameIndividual(sActive[i], id))
            return;
    if (sActiveCount < PARTY_SIZE)
        sActive[sActiveCount++] = id;
}

void FusionBattleFinish(void)
{
    if (IsCareerBattle() && gBattleOutcome == B_OUTCOME_WON)
    {
        if (sActiveCount > 0) FusionRelicAwardVictory();
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
                continue;
            for (u32 j = 0; j < sActiveCount; j++)
            {
                if (SameIndividual(Identity(mon), sActive[j]))
                {
                    u8 wins = GetMonData(mon, MON_DATA_FUSION_VICTORIES);
                    if (wins < FUSION_MIN_VICTORIES)
                    {
                        wins++;
                        SetMonData(mon, MON_DATA_FUSION_VICTORIES, &wins);
                    }
                    break;
                }
            }
        }
    }
    // Idempotent if the end callback is reentered.
    sActiveCount = 0;
}

static bool32 FullyEvolved(enum Species species)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    if (evolutions != NULL)
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
            if (evolutions[i].method && SanitizeSpeciesId(evolutions[i].targetSpecies) != SPECIES_NONE)
                return FALSE;
    return TRUE;
}

// Specials use 0x8005..7 for selection, 0x8008 for count.
static u16 CheckParents(u8 slots[FUSION_MAX_PARENTS], u8 count, struct FusionResult *result)
{
    struct FusionIndividual individuals[FUSION_MAX_PARENTS];
    const struct FusionIndividual *parents[FUSION_MAX_PARENTS];
    u32 selected = 0;
    if (count != 2 && count != 3 && count != 5)
        return FUSION_BAD_COUNT;
    for (u32 i = 0; i < count; i++)
    {
        if (slots[i] >= PARTY_SIZE)
            return FUSION_BAD_SLOT;
        if (selected & (1u << slots[i]))
            return FUSION_DUPLICATE;
        selected |= 1u << slots[i];
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slots[i]];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_HP) == 0)
            return FUSION_NOT_ELIGIBLE;
        if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
            return FUSION_REMOVE_ITEMS;
        individuals[i] = (struct FusionIndividual){
            .identity = slots[i] + 1,
            .species = species,
            .activeVictories = GetMonData(mon, MON_DATA_FUSION_VICTORIES),
            .level = GetMonData(mon, MON_DATA_LEVEL),
            .fullyEvolved = FullyEvolved(species),
            .egg = FALSE
        };
        parents[i] = &individuals[i];
    }
    return FusionPreview(parents, count, FlagGet(FLAG_SYS_GAME_CLEAR), result);
}

static void PreviewSlots(u8 slots[FUSION_MAX_PARENTS], u8 count)
{
    struct FusionResult result;
    sPreviewReady = FALSE;
    gSpecialVar_Result = CheckParents(slots, count, &result);
    if (gSpecialVar_Result != FUSION_OK)
        return;
    sPreviewCount = count;
    for (u32 i = 0; i < count; i++)
    {
        sPreviewSlots[i] = slots[i];
        sPreviewIds[i] = Identity(&gParties[B_TRAINER_PLAYER][slots[i]]);
    }
    sPreviewResult = result;
    sPreviewReady = TRUE;
    StringCopy(gStringVar1, GetSpeciesName(result.species));
}

static bool32 FindFiveGuardians(u8 slots[FUSION_MAX_PARENTS])
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return FALSE;
    for (size_t r = 0; r < count; r++)
    {
        if (recipes[r].output != SPECIES_OMNISENT || recipes[r].count != 5)
            continue;
        for (u32 i = 0; i < 5; i++)
        {
            slots[i] = PARTY_SIZE;
            for (u32 j = 0; j < PARTY_SIZE; j++)
                if (GetMonData(&gParties[B_TRAINER_PLAYER][j], MON_DATA_SPECIES) == recipes[r].parents[i])
                {
                    slots[i] = j;
                    break;
                }
            if (slots[i] == PARTY_SIZE)
                return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void FusionMachineFiveAvailable(void)
{
    u8 slots[FUSION_MAX_PARENTS];
    gSpecialVar_Result = FindFiveGuardians(slots);
}

void FusionMachinePreviewFive(void)
{
    u8 slots[FUSION_MAX_PARENTS];
    sPreviewReady = FALSE;
    if (!FindFiveGuardians(slots))
    {
        gSpecialVar_Result = FUSION_NO_RECIPE;
        return;
    }
    PreviewSlots(slots, 5);
}

void FusionMachinePreview(void)
{
    u16 values[3] = {gSpecialVar_0x8005, gSpecialVar_0x8006, gSpecialVar_0x8007};
    u8 slots[FUSION_MAX_PARENTS] = {0};
    u16 count = gSpecialVar_0x8008;
    sPreviewReady = FALSE;
    if (count != 2 && count != 3)
    {
        gSpecialVar_Result = FUSION_BAD_COUNT;
        return;
    }
    for (u32 i = 0; i < count; i++)
    {
        if (values[i] >= PARTY_SIZE)
        {
            gSpecialVar_Result = FUSION_BAD_SLOT;
            return;
        }
        slots[i] = values[i];
    }
    PreviewSlots(slots, count);
}

void FusionMachineCommit(void)
{
    struct FusionResult result;
    struct Pokemon next[PARTY_SIZE];
    struct Pokemon output;
    u32 selected = 0, first = PARTY_SIZE, n = 0;
    gSpecialVar_Result = FUSION_CANCELLED;
    if (!sPreviewReady)
        return;
    sPreviewReady = FALSE;
    gSpecialVar_Result = CheckParents(sPreviewSlots, sPreviewCount, &result);
    if (gSpecialVar_Result != FUSION_OK)
        return;
    gSpecialVar_Result = FUSION_CANCELLED;
    if (result.species != sPreviewResult.species || result.level != sPreviewResult.level)
        return;
    for (u32 i = 0; i < sPreviewCount; i++)
    {
        u8 slot = sPreviewSlots[i];
        if (!SameIndividual(sPreviewIds[i], Identity(&gParties[B_TRAINER_PLAYER][slot])))
            return;
        selected |= 1u << slot;
        if (slot < first)
            first = slot;
    }
    // Construct the new individual before changing any parent or party slot.
    CreateMonWithIVs(&output, result.species, result.level, Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&output);
    if (GetMonData(&output, MON_DATA_SPECIES) != result.species || GetMonData(&output, MON_DATA_HP) == 0)
        return;
    memset(next, 0, sizeof(next));
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (i == first)
            next[n++] = output;
        if (!(selected & (1u << i)) && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            next[n++] = gParties[B_TRAINER_PLAYER][i];
    }
    // Single synchronous commit: preserve all nonparents and clear consumed slots.
    memcpy(gParties[B_TRAINER_PLAYER], next, sizeof(next));
    CalculatePlayerPartyCount();
    HandleSetPokedexFlagFromMon(&output, FLAG_SET_SEEN);
    HandleSetPokedexFlagFromMon(&output, FLAG_SET_CAUGHT);
    StringCopy(gStringVar1, GetSpeciesName(result.species));
    gSpecialVar_Result = FUSION_OK;
}
