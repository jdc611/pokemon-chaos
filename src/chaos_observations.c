#include "global.h"
#include "chaos_observations.h"
#include "pokemon_storage_system.h"
#include "battle.h"
#include "battle_util.h"
#include "pokemon.h"
#include "main.h"
#include "constants/battle.h"

#define OBSERVATION_MAGIC 0x434F4231
#define OBSERVATION_VERSION 4

static u8 *SeenByte(u32 species)
{
    u32 byte = species >> 3;
    if (byte < sizeof(gSaveBlock1Ptr->chaosObservedSpeciesLow))
        return &gSaveBlock1Ptr->chaosObservedSpeciesLow[byte];
    byte -= sizeof(gSaveBlock1Ptr->chaosObservedSpeciesLow);
    if (byte < sizeof(gSaveBlock2Ptr->chaosObservedSpeciesHigh))
        return &gSaveBlock2Ptr->chaosObservedSpeciesHigh[byte];
    byte -= sizeof(gSaveBlock2Ptr->chaosObservedSpeciesHigh);
    if (byte < sizeof(gSaveBlock3Ptr->fusionObservedSpecies))
        return &gSaveBlock3Ptr->fusionObservedSpecies[byte];
    return &gPokemonStoragePtr->fusionRosterObservedSpecies[byte - sizeof(gSaveBlock3Ptr->fusionObservedSpecies)];
}

// Older internal saves may occupy the newly reserved Dex or ledger slots.
void ChaosObservationsPrepareFusionProgress(void)
{
    struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    if (journal->magic == OBSERVATION_MAGIC && journal->count > CHAOS_OBSERVATION_CAPACITY && journal->count <= 256)
    {
        journal->count = CHAOS_OBSERVATION_CAPACITY;
        journal->full = TRUE;
    }
    if (journal->fusionProgressMagic == FUSION_PROGRESS_MAGIC) return;
    memset(journal->fusionProgressVars, 0, sizeof(journal->fusionProgressVars));
    journal->fusionProgressReserved = 0;
    journal->fusionProgressMagic = FUSION_PROGRESS_MAGIC;
}

void ChaosObservationsReset(void)
{
    memset(&gPokemonStoragePtr->observations, 0, offsetof(struct ChaosObservationJournal, fusionDexSeen));
    memset(gSaveBlock1Ptr->chaosObservedSpeciesLow, 0, sizeof(gSaveBlock1Ptr->chaosObservedSpeciesLow));
    memset(gSaveBlock2Ptr->chaosObservedSpeciesHigh, 0, sizeof(gSaveBlock2Ptr->chaosObservedSpeciesHigh));
    memset(gSaveBlock3Ptr->fusionObservedSpecies, 0, sizeof(gSaveBlock3Ptr->fusionObservedSpecies));
    memset(gPokemonStoragePtr->fusionRosterObservedSpecies, 0, sizeof(gPokemonStoragePtr->fusionRosterObservedSpecies));
}

bool32 ChaosHasObservedSpecies(u32 species)
{
    ChaosObservationsPrepareFusionProgress();
    const struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    if (species == SPECIES_NONE || species >= NUM_SPECIES || journal->magic != OBSERVATION_MAGIC
     || journal->seed != gSaveBlock3Ptr->worldSeed || journal->count > CHAOS_OBSERVATION_CAPACITY)
        return FALSE;
    if (journal->version == OBSERVATION_VERSION || (journal->version == 3 && species < SPECIES_ABYSSFANG)
     || (journal->version == 2 && species < SPECIES_DREADDON))
        return (*SeenByte(species) & (1 << (species & 7))) != 0;
    // Read older internal checkpoint saves without mutating them in the UI.
    if (journal->version == 1)
        for (u32 i = 0; i < journal->count; i++)
            if (journal->facts[i].species == species && journal->facts[i].fact == CHAOS_OBS_SEEN)
                return TRUE;
    return FALSE;
}


// The ledger's pre-existing reserved word identifies the new Dex format.
// Its offset and the campaign variable offsets remain unchanged.
void FusionDexReset(void)
{
    struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    memset(journal->fusionDexSeen, 0, sizeof(journal->fusionDexSeen));
    memset(journal->fusionDexCaught, 0, sizeof(journal->fusionDexCaught));
    journal->fusionDexReserved = 0;
    journal->fusionProgressReserved = FUSION_DEX_SAVE_MAGIC;
}

static void FusionDexRecoverSpecies(struct ChaosObservationJournal *journal, u32 species, bool32 owned)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return;
    u32 dex = SpeciesToNationalPokedexNum(species);
    if (dex < FUSION_DEX_FIRST || dex >= NATIONAL_DEX_CUSTOM_END)
        return;
    u32 index = dex - FUSION_DEX_FIRST;
    journal->fusionDexSeen[index >> 3] |= 1 << (index & 7);
    if (owned)
        journal->fusionDexCaught[index >> 3] |= 1 << (index & 7);
}

static void FusionDexPrepare(void)
{
    struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    ChaosObservationsPrepareFusionProgress();
    if (journal->fusionProgressReserved == FUSION_DEX_SAVE_MAGIC)
        return;

    // Older builds had no custom caught flags. Recover what can be proven
    // from observations and the player's actual party and PC, never invent
    // ownership of released or consumed specimens.
    FusionDexReset();
    for (u32 species = SPECIES_DREADDON; species < NUM_SPECIES; species++)
        if (ChaosHasObservedSpecies(species))
            FusionDexRecoverSpecies(journal, species, FALSE);

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!GetMonData(mon, MON_DATA_IS_EGG))
            FusionDexRecoverSpecies(journal, GetMonData(mon, MON_DATA_SPECIES), TRUE);
    }
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (u32 slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            u32 species = GetBoxMonDataAt(box, slot, MON_DATA_SPECIES);
            if (species != SPECIES_NONE && !GetBoxMonDataAt(box, slot, MON_DATA_IS_EGG))
                FusionDexRecoverSpecies(journal, species, TRUE);
        }
}

s8 FusionDexGetSet(u32 dexIndex, u8 caseID)
{
    if (dexIndex >= FUSION_DEX_COUNT || dexIndex >= FUSION_DEX_CAPACITY)
        return 0;
    FusionDexPrepare();
    struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    u32 index = dexIndex >> 3;
    u8 mask = 1 << (dexIndex & 7);
    switch (caseID)
    {
    case FLAG_GET_SEEN: return (journal->fusionDexSeen[index] & mask) != 0;
    case FLAG_GET_CAUGHT: return (journal->fusionDexCaught[index] & mask) != 0;
    case FLAG_SET_SEEN: journal->fusionDexSeen[index] |= mask; break;
    case FLAG_SET_CAUGHT:
        journal->fusionDexSeen[index] |= mask;
        journal->fusionDexCaught[index] |= mask;
        break;
    }
    return 0;
}

const struct ChaosObservationJournal *ChaosObservationsRead(void)
{
    ChaosObservationsPrepareFusionProgress();
    const struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    if (journal->magic != OBSERVATION_MAGIC || (journal->version != OBSERVATION_VERSION && journal->version != 3 && journal->version != 2 && journal->version != 1)
     || journal->seed != gSaveBlock3Ptr->worldSeed || journal->count > CHAOS_OBSERVATION_CAPACITY)
        return NULL;
    for (u32 i = 0; i < journal->count; i++)
    {
        const struct ChaosObservation *record = &journal->facts[i];
        u32 kind = record->fact & 0xF000, value = record->fact & 0xFFF;
        if (record->species == SPECIES_NONE || record->species >= NUM_SPECIES || record->count == 0
         || (kind == CHAOS_OBS_SEEN && value != 0)
         || ((kind == CHAOS_OBS_MOVE || kind == CHAOS_OBS_DAMAGE) && (value == MOVE_NONE || value >= MOVES_COUNT))
         || (kind == CHAOS_OBS_ABILITY && (value == ABILITY_NONE || value >= ABILITIES_COUNT))
         || (kind == CHAOS_OBS_STAT && ((value >> 4) == STAT_HP || (value >> 4) >= NUM_BATTLE_STATS || (value & 15) > MAX_STAT_STAGE))
         || (kind == CHAOS_OBS_BATTLE && (value == 0 || value > B_OUTCOME_FORFEITED))
         || (kind != CHAOS_OBS_SEEN && kind != CHAOS_OBS_MOVE && kind != CHAOS_OBS_ABILITY
          && kind != CHAOS_OBS_DAMAGE && kind != CHAOS_OBS_STAT && kind != CHAOS_OBS_BATTLE))
            return NULL;
    }
    return journal;
}

static bool32 Eligible(u32 battler)
{
    return gMain.inBattle && battler < gBattlersCount
        && GetBattlerSide(battler) == B_SIDE_OPPONENT
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED));
}

static u32 VisibleSpecies(u32 battler)
{
    // Read an already established disguise; do not initialize/alter Illusion.
    if (gBattleStruct->illusion[battler].state == ILLUSION_ON
     && gBattleStruct->illusion[battler].mon != NULL)
        return GetMonData(gBattleStruct->illusion[battler].mon, MON_DATA_SPECIES);
    return gBattleMons[battler].species;
}

static void Observe(u32 species, u32 fact, u32 amount, bool32 maximum)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES) return;
    struct ChaosObservationJournal *journal = &gPokemonStoragePtr->observations;
    if (!ChaosObservationsRead())
    {
        ChaosObservationsReset();
        journal->magic = OBSERVATION_MAGIC;
        journal->seed = gSaveBlock3Ptr->worldSeed;
        journal->version = OBSERVATION_VERSION;
    }
    else if (journal->version == 3)
    {
        // Existing fusion saves have no extended bitmap; preserve all previous facts.
        memset(gPokemonStoragePtr->fusionRosterObservedSpecies, 0, sizeof(gPokemonStoragePtr->fusionRosterObservedSpecies));
        journal->version = OBSERVATION_VERSION;
    }
    else if (journal->version == 2)
    {
        memset(gSaveBlock3Ptr->fusionObservedSpecies, 0, sizeof(gSaveBlock3Ptr->fusionObservedSpecies));
        memset(gPokemonStoragePtr->fusionRosterObservedSpecies, 0, sizeof(gPokemonStoragePtr->fusionRosterObservedSpecies));
        journal->version = OBSERVATION_VERSION;
    }
    else if (journal->version == 1)
    {
        memset(gSaveBlock1Ptr->chaosObservedSpeciesLow, 0, sizeof(gSaveBlock1Ptr->chaosObservedSpeciesLow));
        memset(gSaveBlock2Ptr->chaosObservedSpeciesHigh, 0, sizeof(gSaveBlock2Ptr->chaosObservedSpeciesHigh));
        memset(gSaveBlock3Ptr->fusionObservedSpecies, 0, sizeof(gSaveBlock3Ptr->fusionObservedSpecies));
        memset(gPokemonStoragePtr->fusionRosterObservedSpecies, 0, sizeof(gPokemonStoragePtr->fusionRosterObservedSpecies));
        for (u32 i = 0; i < journal->count; i++)
            if (journal->facts[i].fact == CHAOS_OBS_SEEN)
                *SeenByte(journal->facts[i].species) |= 1 << (journal->facts[i].species & 7);
        journal->version = OBSERVATION_VERSION;
    }
    *SeenByte(species) |= 1 << (species & 7);
    for (u32 i = 0; i < journal->count; i++)
    {
        struct ChaosObservation *record = &journal->facts[i];
        if (record->species == species && record->fact == fact)
        {
            if (amount)
                record->count = maximum ? max(record->count, min(amount, 0xFFFF)) : min((u32)record->count + amount, 0xFFFF);
            return;
        }
    }
    if (journal->count == CHAOS_OBSERVATION_CAPACITY)
    {
        journal->full = TRUE;
        return;
    }
    journal->facts[journal->count++] = (struct ChaosObservation){species, fact, max(1, min(amount, 0xFFFF))};
}

void ChaosObserveOpponents(void)
{
    for (u32 battler = 0; battler < gBattlersCount; battler++)
        if (Eligible(battler) && gBattleMons[battler].hp != 0)
            Observe(VisibleSpecies(battler), CHAOS_OBS_SEEN, 0, FALSE);
}

void ChaosObserveMove(u32 battler, u32 move)
{
    if (!Eligible(battler) || move == MOVE_NONE || move >= MOVES_COUNT) return;
    u32 species = VisibleSpecies(battler);
    Observe(species, CHAOS_OBS_SEEN, 0, FALSE);
    Observe(species, CHAOS_OBS_MOVE | move, 1, FALSE);
}

void ChaosObserveAbility(u32 battler, u32 ability)
{
    if (!Eligible(battler) || ability == ABILITY_NONE || ability >= ABILITIES_COUNT) return;
    u32 species = VisibleSpecies(battler);
    Observe(species, CHAOS_OBS_SEEN, 0, FALSE);
    Observe(species, CHAOS_OBS_ABILITY | ability, 0, FALSE);
}

void ChaosObserveDamage(u32 attacker, u32 defender, u32 move, u32 damage)
{
    // Exact damage is observable against the player's numeric HP display.
    // Never turn the opponent's hidden maximum HP into tracker information.
    if (!Eligible(attacker) || defender >= gBattlersCount || GetBattlerSide(defender) != B_SIDE_PLAYER
     || damage == 0 || move == MOVE_NONE || move >= MOVES_COUNT) return;
    u32 species = VisibleSpecies(attacker);
    Observe(species, CHAOS_OBS_SEEN, 0, FALSE);
    Observe(species, CHAOS_OBS_DAMAGE | move, damage, TRUE);
}

void ChaosObserveStat(u32 battler, u32 stat, u32 stage)
{
    if (!Eligible(battler) || stat == STAT_HP || stat >= NUM_BATTLE_STATS || stage > MAX_STAT_STAGE) return;
    u32 species = VisibleSpecies(battler);
    Observe(species, CHAOS_OBS_SEEN, 0, FALSE);
    Observe(species, CHAOS_OBS_STAT | (stat << 4) | stage, 1, FALSE);
}

void ChaosObserveBattleEnd(void)
{
    u32 outcome = gBattleOutcome & 0x7F;
    if (outcome == 0 || outcome > B_OUTCOME_FORFEITED) return;
    for (u32 battler = 0; battler < gBattlersCount; battler++)
    {
        if (!Eligible(battler)) continue;
        u32 species = VisibleSpecies(battler);
        bool32 duplicate = FALSE;
        for (u32 earlier = 0; earlier < battler; earlier++)
            if (Eligible(earlier) && VisibleSpecies(earlier) == species) duplicate = TRUE;
        if (!duplicate)
        {
            Observe(species, CHAOS_OBS_SEEN, 0, FALSE);
            Observe(species, CHAOS_OBS_BATTLE | outcome, 1, FALSE);
        }
    }
}
