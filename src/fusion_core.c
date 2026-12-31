#include "fusion/core.h"
#include "constants/species.h"

static const struct FusionRecipe sRecipes[] = {
#include "fusion/recipes.inc"
};

const struct FusionRecipe *FusionRecipeTable(size_t *count)
{
    if (count) *count = sizeof(sRecipes) / sizeof(sRecipes[0]);
    return sRecipes;
}
uint8_t FusionRecipeKnownMask(const struct FusionRecipe *recipe, FusionOwnedSpecies owned, void *ctx)
{
    uint8_t mask = 0;
    if (!recipe || !owned || recipe->count < 2 || recipe->count > FUSION_MAX_PARENTS)
        return 0;
    for (size_t i = 0; i < recipe->count; i++)
        if (owned(recipe->parents[i],ctx))
            mask |= 1u << i;
    return mask;
}

void FusionRecordVictory(struct FusionIndividual *mon, bool won, bool tookActiveAction)
{
    if (mon && mon->identity && !mon->egg && won && tookActiveAction && mon->activeVictories < UINT16_MAX)
        ++mon->activeVictories;
}
enum FusionError FusionPreview(const struct FusionIndividual *const *parents, size_t count, bool champion, struct FusionResult *out)
{
    size_t i, j, r, recipeCount;
    uint8_t low = 100;
    const struct FusionRecipe *recipes = FusionRecipeTable(&recipeCount);
    if (!parents || (count != 2 && count != 3 && count != 5)) return FUSION_BAD_COUNT;
    bool mimikoPair = count == 2 && parents[0] && parents[1] && parents[0]->species == SPECIES_MIMIKO && parents[1]->species == SPECIES_MIMIKO;
    for (i = 0; i < count; i++) {
        const struct FusionIndividual *p = parents[i];
        if (!p || !p->identity || p->egg || (!p->fullyEvolved && !mimikoPair) || p->level < FUSION_MIN_LEVEL
            || p->level > 100 || p->activeVictories < FUSION_MIN_VICTORIES)
            return FUSION_NOT_ELIGIBLE;
        for (j = 0; j < i; j++) if (parents[j]->identity == p->identity) return FUSION_DUPLICATE;
        if (p->level < low) low = p->level;
    }
    for (r = 0; r < recipeCount; r++) {
        const struct FusionRecipe *recipe = &recipes[r];
        unsigned used = 0;
        if (recipe->count != count) continue;
        for (i = 0; i < count; i++) {
            for (j = 0; j < count; j++)
                if (!(used & (1u << j)) && parents[i]->species == recipe->parents[j]) break;
            if (j == count) break;
            used |= 1u << j;
        }
        if (i != count) continue;
        if ((count >= 3 || recipe->output == SPECIES_OMNIMIKO || recipe->output == SPECIES_TRIAVON_ASCENDANT) && !champion) return FUSION_LOCKED;
        if (out) { out->species = recipe->output; out->level = low; }
        return FUSION_OK;
    }
    return FUSION_NO_RECIPE;
}
enum FusionError FusionCommitModel(struct FusionIndividual party[FUSION_PARTY_CAPACITY], size_t *partyCount,
    const size_t *slots, size_t count, bool champion, bool confirmed, uint32_t newIdentity, struct FusionResult *out)
{
    const struct FusionIndividual *parents[FUSION_MAX_PARENTS];
    struct FusionIndividual next[FUSION_PARTY_CAPACITY] = {{0}};
    struct FusionResult result;
    size_t i, j, n = 0, first;
    unsigned selected = 0;
    enum FusionError err;
    if (!confirmed) return FUSION_CANCELLED;
    if (!party || !partyCount || !slots || *partyCount > FUSION_PARTY_CAPACITY || (count != 2 && count != 3 && count != 5))
        return FUSION_BAD_COUNT;
    if (!newIdentity) return FUSION_BAD_SLOT;
    first = *partyCount;
    for (i = 0; i < count; i++) {
        j = slots[i];
        if (j >= *partyCount) return FUSION_BAD_SLOT;
        if (selected & (1u << j)) return FUSION_DUPLICATE;
        selected |= 1u << j;
        parents[i] = &party[j];
        if (j < first) first = j;
    }
    for (i = 0; i < *partyCount; i++) if (party[i].identity == newIdentity) return FUSION_DUPLICATE;
    err = FusionPreview(parents, count, champion, &result);
    if (err != FUSION_OK) return err;
    for (i = 0; i < *partyCount; i++) {
        if (i == first) next[n++] = (struct FusionIndividual){newIdentity,result.species,0,result.level,true,false};
        if (!(selected & (1u << i))) next[n++] = party[i];
    }
    for (i = 0; i < FUSION_PARTY_CAPACITY; i++) party[i] = next[i];
    *partyCount = n;
    if (out) *out = result;
    return FUSION_OK;
}
/* Keep an existing resistance; otherwise favor the incoming type, then
 * the first valid resistance. Zero denotes no eligible adaptation. */
uint8_t FusionAdaptiveType(uint8_t current, uint8_t attack, const uint8_t *types, size_t count,
    bool qualifyingHit, FusionTypeEffect effect, void *ctx)
{
    size_t i;
    bool validAttack = false, validCurrent = false;
    if (!qualifyingHit || !types || !effect) return 0;
    for (i = 0; i < count; i++) {
        if (types[i] == attack) validAttack = true;
        if (types[i] == current) validCurrent = true;
    }
    if (!validAttack) return 0;
    if (validCurrent && effect(attack,current,ctx) == 2) return current;
    if (effect(attack,attack,ctx) == 2) return attack;
    for (i = 0; i < count; i++) if (effect(attack,types[i],ctx) == 2) return types[i];
    return 0;
}
bool FusionWinterbloom(bool qualifyingHit, uint8_t attack, uint8_t ice, int8_t *speedStage)
{
    if (!qualifyingHit || attack != ice || !speedStage) return false;
    if (*speedStage < 6) ++*speedStage;
    return true;
}
bool FusionHasStab(uint8_t moveType, uint8_t type1, uint8_t type2, bool primordial, uint8_t water, bool chaosPulse)
{
    return chaosPulse || moveType == type1 || moveType == type2 || (primordial && moveType == water);
}
unsigned FusionWeatherPercent(bool primordial, bool activeWeather)
{
    return primordial && activeWeather ? 120 : 100;
}
uint8_t FusionChaosPulseType(const uint8_t *types, size_t count, FusionRandomBelow randomBelow, void *ctx)
{
    if (!types || !count || !randomBelow) return 0;
    unsigned i = randomBelow(count,ctx);
    return types[i < count ? i : 0];
}
