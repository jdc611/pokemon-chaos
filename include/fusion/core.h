#ifndef FUSION_CORE_H
#define FUSION_CORE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define FUSION_MIN_LEVEL 40
#define FUSION_MIN_VICTORIES 15
#define FUSION_MAX_PARENTS 5
#define FUSION_PARTY_CAPACITY 6

// identity is a save-stable, nonzero individual identifier supplied by the game adapter.
struct FusionIndividual {
    uint32_t identity;
    uint16_t species;
    uint16_t activeVictories;
    uint8_t level;
    bool fullyEvolved;
    bool egg;
};
struct FusionRecipe { uint16_t output; uint8_t count; uint16_t parents[FUSION_MAX_PARENTS]; };
struct FusionResult { uint16_t species; uint8_t level; };
enum FusionError {
    FUSION_OK, FUSION_BAD_COUNT, FUSION_DUPLICATE, FUSION_NOT_ELIGIBLE,
    FUSION_NO_RECIPE, FUSION_LOCKED, FUSION_BAD_SLOT, FUSION_CANCELLED
};

const struct FusionRecipe *FusionRecipeTable(size_t *count);
typedef bool (*FusionOwnedSpecies)(uint16_t species, void *ctx);
// One bit per recipe slot; duplicate-species slots reveal together.
uint8_t FusionRecipeKnownMask(const struct FusionRecipe *recipe, FusionOwnedSpecies owned, void *ctx);
void FusionRecordVictory(struct FusionIndividual *mon, bool won, bool tookActiveAction);
enum FusionError FusionPreview(const struct FusionIndividual *const *parents, size_t count, bool champion, struct FusionResult *out);
// Applies to a temporary party model. The native party adapter must commit atomically only after
// constructing the actual output creature, returning held items and persisting its new identity.
enum FusionError FusionCommitModel(struct FusionIndividual party[FUSION_PARTY_CAPACITY], size_t *partyCount,
    const size_t *slots, size_t count, bool champion, bool confirmed, uint32_t newIdentity, struct FusionResult *out);

// Random choice provided by adapter; must return an unbiased index in [0, bound).
typedef unsigned (*FusionRandomBelow)(unsigned bound, void *ctx);
// typeEffect returns effectiveness in quarter-units (2 = 0.5x, 0 = immune).
typedef unsigned (*FusionTypeEffect)(uint8_t attack, uint8_t defense, void *ctx);
uint8_t FusionAdaptiveType(uint8_t current, uint8_t attack, const uint8_t *types, size_t count,
    bool qualifyingHit, FusionTypeEffect typeEffect, void *ctx);
bool FusionWinterbloom(bool qualifyingHit, uint8_t attack, uint8_t ice, int8_t *speedStage);
bool FusionHasStab(uint8_t moveType, uint8_t type1, uint8_t type2, bool primordial, uint8_t water, bool chaosPulse);
unsigned FusionWeatherPercent(bool primordial, bool activeWeather);
uint8_t FusionChaosPulseType(const uint8_t *types, size_t count, FusionRandomBelow randomBelow, void *ctx);
#endif
