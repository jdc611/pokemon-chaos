#ifndef GUARD_CHAOS_OBSERVATIONS_H
#define GUARD_CHAOS_OBSERVATIONS_H
#include "constants/pokedex.h"

// Fixed-size save extension. Never evict facts during play or borrow PC boxes.
// Preserve the existing ledger offsets. Reserve 11 more fact slots for 256
// independent custom Dex seen/caught flags. Old full logs retain the first 241 facts.
#define CHAOS_OBSERVATION_CAPACITY 241
#define FUSION_DEX_SAVE_MAGIC 0xD6E2
#define FUSION_PROGRESS_MAGIC 0xF731
#define CHAOS_OBS_SEEN 0
#define CHAOS_OBS_MOVE 0x1000
#define CHAOS_OBS_ABILITY 0x2000
#define CHAOS_OBS_DAMAGE 0x3000
#define CHAOS_OBS_STAT 0x4000
#define CHAOS_OBS_BATTLE 0x5000
struct __attribute__((packed, aligned(2))) ChaosObservation
{
    u16 species;
    u16 fact;
    u16 count;
};
struct ChaosObservationJournal
{
    u32 magic;
    u32 seed;
    u16 count;
    u8 version;
    bool8 full;
    struct ChaosObservation facts[CHAOS_OBSERVATION_CAPACITY];
    u8 fusionDexSeen[FUSION_DEX_FLAG_BYTES];
    u8 fusionDexCaught[FUSION_DEX_FLAG_BYTES];
    u16 fusionDexReserved;
    u16 fusionProgressMagic;
    u16 fusionProgressVars[10];
    u16 fusionProgressReserved;
};

const struct ChaosObservationJournal *ChaosObservationsRead(void);
bool32 ChaosHasObservedSpecies(u32 species);
void ChaosObservationsReset(void);
void ChaosObservationsPrepareFusionProgress(void);
void FusionDexReset(void);
s8 FusionDexGetSet(u32 dexIndex, u8 caseID);
void ChaosObserveOpponents(void);
void ChaosObserveMove(u32 battler, u32 move);
void ChaosObserveAbility(u32 battler, u32 ability);
void ChaosObserveDamage(u32 attacker, u32 defender, u32 move, u32 damage);
void ChaosObserveStat(u32 battler, u32 stat, u32 stage);
void ChaosObserveBattleEnd(void);
#endif
