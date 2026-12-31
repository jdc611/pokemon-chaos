#include "global.h"
#include "pokemon.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/pokemon.h"
#include "event_data.h"
#include "constants/vars.h"
#include "constants/flags.h"
#include "caps.h"
#include "ironmon.h"
#include "malloc.h"
#include "random.h"
#include "script.h"
#include "script_menu.h"
#include "list_menu.h"
#include "string_util.h"
#include "task.h"
#include "fusion/relics.h"
#include "fusion/core.h"

#define RELIC_MAX 999
#define RELIC_CANCEL 127
#define FUSION_MASTER_CHAMPION_BIT (1u << 15)

struct LegacyParent { enum Species species; u8 price; bool8 postgame; };
static const struct LegacyParent sLegacyParents[] = {
    {SPECIES_AEGISLASH, 2, FALSE},
    {SPECIES_AERODACTYL, 2, FALSE},
    {SPECIES_AGGRON, 2, FALSE},
    {SPECIES_ARCANINE, 2, FALSE},
    {SPECIES_BAXCALIBUR, 3, FALSE},
    {SPECIES_CERULEDGE, 2, FALSE},
    {SPECIES_CHANDELURE, 2, FALSE},
    {SPECIES_GALLADE, 2, FALSE},
    {SPECIES_GENGAR, 2, FALSE},
    {SPECIES_GRIMMSNARL, 2, FALSE},
    {SPECIES_GYARADOS, 2, FALSE},
    {SPECIES_HYDREIGON, 3, FALSE},
    {SPECIES_INFERNAPE, 2, FALSE},
    {SPECIES_KINGAMBIT, 2, FALSE},
    {SPECIES_LUCARIO, 2, FALSE},
    {SPECIES_LYCANROC_MIDNIGHT, 2, FALSE},
    {SPECIES_MACHAMP, 2, FALSE},
    {SPECIES_MILOTIC, 2, FALSE},
    {SPECIES_OBSTAGOON, 2, FALSE},
    {SPECIES_RAMPARDOS, 2, FALSE},
    {SPECIES_SALAMENCE, 3, FALSE},
    {SPECIES_SCEPTILE, 2, FALSE},
    {SPECIES_SCIZOR, 2, FALSE},
    {SPECIES_SKARMORY, 2, FALSE},
    {SPECIES_SLAKING, 2, FALSE},
    {SPECIES_TALONFLAME, 2, FALSE},
    {SPECIES_TYPHLOSION, 2, FALSE},
    {SPECIES_TYRANITAR, 3, FALSE},
    {SPECIES_ZOROARK, 2, FALSE},
    {SPECIES_DARKRAI, 5, TRUE},
    {SPECIES_GROUDON, 5, TRUE},
    {SPECIES_KYOGRE, 5, TRUE},
    {SPECIES_MEWTWO, 5, TRUE},
    {SPECIES_RAYQUAZA, 5, TRUE},
};
// Research replacements do not return a consumed individual. They are new,
// untrained individuals, available only after the second championship and
// only for a species already recorded as caught. Keep the original stock IDs.
static const struct LegacyParent sResearchParents[] = {
    {SPECIES_AEVORYN, 9, TRUE},
    {SPECIES_AUREVANT, 5, TRUE},
    {SPECIES_ECHORYN, 9, TRUE},
    {SPECIES_ENTROVAR, 9, TRUE},
    {SPECIES_GRAVARYN, 5, TRUE},
    {SPECIES_GUSTAVORE, 9, TRUE},
    {SPECIES_MIRRATH, 9, TRUE},
    {SPECIES_NIGHFANG, 5, TRUE},
    {SPECIES_NIMBLO, 5, TRUE},
    {SPECIES_OBLIVYRE, 5, TRUE},
    {SPECIES_OCULYRA, 9, TRUE},
    {SPECIES_OLFACTYR, 9, TRUE},
    {SPECIES_ONEIRATH, 9, TRUE},
    {SPECIES_PRISMORPH, 5, TRUE},
    {SPECIES_SENSARITH, 9, TRUE},
    {SPECIES_SOMNIMBUS, 9, TRUE},
    {SPECIES_TERRAFROND, 5, TRUE},
};
#define FUSION_STOCK_COUNT (ARRAY_COUNT(sLegacyParents) + ARRAY_COUNT(sResearchParents))
static const struct LegacyParent *GetStock(u32 index)
{
    if (index < ARRAY_COUNT(sLegacyParents)) return &sLegacyParents[index];
    if (index < FUSION_STOCK_COUNT) return &sResearchParents[index - ARRAY_COUNT(sLegacyParents)];
    return NULL;
}
// Zero is the unselected state (EWRAM is zero-initialized).
static EWRAM_DATA u16 sSelected;

void FusionRelicAward(u16 amount)
{
    VarSet(VAR_FUSION_RELIC_BALANCE, min(RELIC_MAX, (u32)VarGet(VAR_FUSION_RELIC_BALANCE) + amount));
}

// Claim-once ledger: preserve existing badge and rematch progression.
static void SyncRewards(void)
{
    u16 claimed = VarGet(VAR_FUSION_RELIC_REWARDS);
    u16 rematches = VarGet(VAR_CHAOS_REMATCHES);
    for (u32 i = 0; i < 8; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i) && !(claimed & (1u << i)))
        {
            claimed |= 1u << i;
            FusionRelicAward(1);
        }
    }
    for (u32 i = 0; i < 3; i++)
    {
        u16 bit = 1u << (8 + i);
        if ((rematches & (1u << i)) && !(claimed & bit))
        {
            claimed |= bit;
            FusionRelicAward(2);
        }
    }
    if (FlagGet(FLAG_SYS_GAME_CLEAR) && !(claimed & (1u << 11)))
    {
        claimed |= 1u << 11;
        FusionRelicAward(5);
    }
    VarSet(VAR_FUSION_RELIC_REWARDS, claimed);
}

void FusionRelicBalance(void)
{
    SyncRewards();
    ConvertIntToDecimalStringN(gStringVar1, VarGet(VAR_FUSION_RELIC_BALANCE), STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = IsIronmonRun() ? 1 : 0;
}

// Three one-time exploration caches, independent of gym milestone claims.
void FusionRelicCache(void)
{
    u16 index = gSpecialVar_0x8004;
    u16 claimed = VarGet(VAR_FUSION_RELIC_REWARDS);
    gSpecialVar_Result = 0;
    if (index >= 3 || (claimed & (1u << (12 + index))))
        return;
    VarSet(VAR_FUSION_RELIC_REWARDS, claimed | (1u << (12 + index)));
    FusionRelicAward(1);
    gSpecialVar_Result = 1;
}

// Repeatable fallback so every recipe can be obtained without exhausting relics.
void FusionRelicAwardVictory(void)
{
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || IsIronmonRun())
        return;
    u16 progress = VarGet(VAR_FUSION_RELIC_PROGRESS) + 1;
    if (progress >= 10)
    {
        FusionRelicAward(1);
        progress = 0;
    }
    VarSet(VAR_FUSION_RELIC_PROGRESS, progress);
}

static void MenuFailed(u8 task)
{
    gSpecialVar_Result = RELIC_CANCEL;
    ScriptContext_Enable();
    DestroyTask(task);
}

static bool32 Unlocked(u32 index)
{
    const struct LegacyParent *parent = GetStock(index);
    if (parent == NULL || (parent->postgame && !FlagGet(FLAG_SYS_GAME_CLEAR)))
        return FALSE;
    if (index >= ARRAY_COUNT(sLegacyParents))
        return (VarGet(VAR_FUSION_RELIC_REWARDS) & FUSION_MASTER_CHAMPION_BIT)
            && GetSetPokedexFlag(SpeciesToNationalPokedexNum(parent->species), FLAG_GET_CAUGHT);
    return TRUE;
}

void FusionRelicMenu(void)
{
    u32 count = 0, n = 0;
    sSelected = 0;
    if (IsIronmonRun()) {CreateTask(MenuFailed, 0); return;}
    SyncRewards();
    for (u32 i = 0; i < FUSION_STOCK_COUNT; i++)
        if (Unlocked(i)) count++;
    struct ListMenuItem *items = AllocZeroed(count * sizeof(*items));
    if (items == NULL) {CreateTask(MenuFailed, 0); return;}
    for (u32 i = 0; i < FUSION_STOCK_COUNT; i++)
    {
        if (!Unlocked(i)) continue;
        u8 *name = AllocZeroed(40);
        if (name == NULL)
        {
            for (u32 j = 0; j < n; j++) Free((void *)items[j].name);
            Free(items);
            CreateTask(MenuFailed, 0);
            return;
        }
        u8 *out = StringCopy(name, GetSpeciesName(GetStock(i)->species));
        out = StringCopy(out, COMPOUND_STRING("  "));
        out = ConvertIntToDecimalStringN(out, GetStock(i)->price, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(out, COMPOUND_STRING("R"));
        items[n].name = name;
        items[n++].id = i;
    }
    if (!ScriptMenu_MultichoiceDynamic(1, 4, count, items, FALSE, 6, 0, 0))
        CreateTask(MenuFailed, 0);
}

void FusionRelicPreview(void)
{
    u16 choice = gSpecialVar_Result;
    sSelected = 0;
    gSpecialVar_Result = 1;
    if (!Unlocked(choice) || IsIronmonRun())
        return;
    sSelected = choice + 1;
    StringCopy(gStringVar1, GetSpeciesName(GetStock(choice)->species));
    ConvertIntToDecimalStringN(gStringVar2, GetStock(choice)->price, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = 0;
}

void FusionRelicBuy(void)
{
    u16 choice = sSelected ? sSelected - 1 : RELIC_CANCEL;
    sSelected = 0;
    gSpecialVar_Result = 3;
    if (!Unlocked(choice) || IsIronmonRun())
        return;
    SyncRewards();
    const struct LegacyParent *parent = GetStock(choice);
    u16 balance = VarGet(VAR_FUSION_RELIC_BALANCE);
    if (balance < parent->price) {gSpecialVar_Result = 1; return;}
    struct Pokemon mon;
    u8 level = min(30, GetCurrentLevelCap());
    CreateMonWithIVs(&mon, parent->species, level, Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&mon);
    TrySetMonAbilityToActiveRunFilter(&mon);
    if (!DoesMonMatchActiveRunFilter(&mon)) {gSpecialVar_Result = 4; return;}
    if (GiveScriptedMonToPlayer(&mon, PARTY_SIZE) == MON_CANT_GIVE) {gSpecialVar_Result = 2; return;}
    VarSet(VAR_FUSION_RELIC_BALANCE, balance - parent->price);
    StringCopy(gStringVar1, GetSpeciesName(parent->species));
    gSpecialVar_Result = 0;
}

static u16 MasterAssignmentMask(u16 index);

/* First master victory awards two relics; later wins remain repeatable. */
void FusionPostgameGymWin(void)
{
    u16 index = gSpecialVar_0x8004;
    u16 completed = VarGet(VAR_FUSION_POSTGAME_GYMS);
    gSpecialVar_Result = 0;
    u16 assignmentMask = MasterAssignmentMask(index);
    if (!assignmentMask || !FlagGet(FLAG_SYS_GAME_CLEAR) || (completed & (1u << index))
     || (VarGet(VAR_FUSION_GIFTS) & assignmentMask) != assignmentMask)
        return;
    VarSet(VAR_FUSION_POSTGAME_GYMS, completed | (1u << index));
    FusionRelicAward(2);
    gSpecialVar_Result = 1;
}

u16 FusionOakChampionAce(void)
{
    u16 ace = VarGet(VAR_FUSION_OAK_ACE);
    if (ace >= 1 && ace <= 3)
        return ace;
    // Compatibility for existing saves without the new selection record.
    switch (VarGet(VAR_CHAOS_RIVAL_STARTER))
    {
    case SPECIES_CINDLET: return 3;
    case SPECIES_WISPLET: return 2;
    case SPECIES_SPROUTAIL: return 1;
    default: return (VarGet(VAR_STARTER_MON) % 3) + 1;
    }
}

void FusionTowerRecords(void)
{
    ConvertIntToDecimalStringN(gStringVar1, VarGet(VAR_FUSION_TOWER_CLEARS), STR_CONV_MODE_LEFT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar2, VarGet(VAR_FUSION_TOWER_FLOORS), STR_CONV_MODE_LEFT_ALIGN, 4);
}

void FusionOriginCaptured(void)
{
    u16 index = gSpecialVar_0x8004;
    u16 progress = VarGet(VAR_FUSION_ORIGIN_PROGRESS);
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || index >= 4 || !(progress & 256) || (progress & (1u << index))) return;
    VarSet(VAR_FUSION_ORIGIN_PROGRESS, progress | (1u << index));
    FusionRelicAward(1);
}

void FusionOriginCompletion(void)
{
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || VarGet(VAR_FUSION_ORIGIN_PROGRESS) != 271 || VarGet(VAR_FUSION_ROAMER_CAUGHT) != 31) return;
    VarSet(VAR_FUSION_ORIGIN_PROGRESS, 783);
    FusionRelicAward(10);
}

// Aides rehome research partners only once, at their appropriate milestones.
// Stable native IDs and a separate claim ledger avoid randomizer substitutions.
struct FusionResearchGift { enum Species species; u16 requiredFlag; u8 aide; u8 level; };
static const struct FusionResearchGift sResearchGifts[] = {
    {SPECIES_NIMBLO, FLAG_BADGE03_GET, 0, 22},
    {SPECIES_TRIAVON, FLAG_BADGE05_GET, 1, 30},
    {SPECIES_SHADELET, FLAG_BADGE06_GET, 2, 25},
    {SPECIES_AUREVANT, FLAG_SYS_GAME_CLEAR, 0, 50},
    {SPECIES_PIXIT, FLAG_SYS_GAME_CLEAR, 1, 20},
    {SPECIES_GRAVARYN, FLAG_SYS_GAME_CLEAR, 2, 50},
};
static EWRAM_DATA u8 sGiftSelection;

void FusionResearchGiftPreview(void)
{
    u16 claimed = VarGet(VAR_FUSION_GIFTS);
    u16 aide = gSpecialVar_0x8004;
    sGiftSelection = 0;
    gSpecialVar_Result = FALSE;
    if (IsIronmonRun()) return;
    for (u32 i = 0; i < ARRAY_COUNT(sResearchGifts); i++)
    {
        const struct FusionResearchGift *gift = &sResearchGifts[i];
        if (gift->aide != aide || !FlagGet(gift->requiredFlag) || (claimed & (1u << i))) continue;
        sGiftSelection = i + 1;
        StringCopy(gStringVar1, GetSpeciesName(gift->species));
        gSpecialVar_Result = TRUE;
        return;
    }
}

void FusionResearchGiftClaim(void)
{
    u32 i = sGiftSelection ? sGiftSelection - 1 : ARRAY_COUNT(sResearchGifts);
    sGiftSelection = 0;
    gSpecialVar_Result = 3;
    if (i >= ARRAY_COUNT(sResearchGifts) || IsIronmonRun()) return;
    const struct FusionResearchGift *gift = &sResearchGifts[i];
    u16 claimed = VarGet(VAR_FUSION_GIFTS);
    if (!FlagGet(gift->requiredFlag) || (claimed & (1u << i))) return;
    struct Pokemon mon;
    CreateMonWithIVs(&mon, gift->species, min(gift->level, GetCurrentLevelCap()), Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&mon);
    TrySetMonAbilityToActiveRunFilter(&mon);
    if (!DoesMonMatchActiveRunFilter(&mon)) {gSpecialVar_Result = 4; return;}
    if (GiveScriptedMonToPlayer(&mon, PARTY_SIZE) == MON_CANT_GIVE) {gSpecialVar_Result = 2; return;}
    VarSet(VAR_FUSION_GIFTS, claimed | (1u << i));
    StringCopy(gStringVar1, GetSpeciesName(gift->species));
    gSpecialVar_Result = 0;
}

/* Repeatable adoption opens only after the first League victory.
 * Preserve the initial starter choice and the single rooftop Mimiko.
 */
void FusionResearchAdoptPartner(void)
{
    enum Species species = gSpecialVar_0x8004;
    u8 level;
    gSpecialVar_Result = 3;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || IsIronmonRun())
        return;
    switch (species)
    {
    case SPECIES_CINDLET:
    case SPECIES_WISPLET:
    case SPECIES_SPROUTAIL:
        level = 5;
        break;
    case SPECIES_TRIAVON:
        level = 30;
        break;
    case SPECIES_MIMIKO:
        if (!FlagGet(FLAG_GOT_EEVEE))
            return;
        level = 25;
        break;
    default:
        return;
    }

    struct Pokemon mon;
    CreateMonWithIVs(&mon, species, min(level, GetCurrentLevelCap()), Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&mon);
    TrySetMonAbilityToActiveRunFilter(&mon);
    if (!DoesMonMatchActiveRunFilter(&mon))
    {
        gSpecialVar_Result = 4;
        return;
    }
    if (GiveScriptedMonToPlayer(&mon, PARTY_SIZE) == MON_CANT_GIVE)
    {
        gSpecialVar_Result = 2;
        return;
    }
    StringCopy(gStringVar1, GetSpeciesName(species));
    gSpecialVar_Result = 0;
}


// Upper ten bits of the research gift ledger are reserved for master assignments.
// The lower six bits remain the one-time research gift claims.
#define FUSION_BLAINE_ASSIGNMENT_BIT (1u << 14)
void FusionBlaineAssignment(void)
{
    u16 progress = VarGet(VAR_FUSION_GIFTS);
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    // Existing saves that already won this gym retain their eligibility.
    if ((progress & FUSION_BLAINE_ASSIGNMENT_BIT) || (VarGet(VAR_FUSION_POSTGAME_GYMS) & (1u << 6)))
    {
        VarSet(VAR_FUSION_GIFTS, progress | FUSION_BLAINE_ASSIGNMENT_BIT);
        gSpecialVar_Result = TRUE;
        return;
    }
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (GetSpeciesType(species, 0) != TYPE_FIRE && GetSpeciesType(species, 1) != TYPE_FIRE)
            continue;
        for (size_t j = 0; j < count; j++)
            if (recipes[j].output == species)
            {
                VarSet(VAR_FUSION_GIFTS, progress | FUSION_BLAINE_ASSIGNMENT_BIT);
                gSpecialVar_Result = 2;
                return;
            }
    }
}

// High ten bits of the existing gift ledger are master assignment evidence.
// Bits 6 and 7 are the extra shadow seals, bits 8-15 correspond to gym indices.
// Do not change the save size or the original six gift claims.
static u16 MasterAssignmentMask(u16 index)
{
    if (index >= 8)
        return 0;
    if (index == 5)
        return (1u << 13) | (1u << 6) | (1u << 7);
    return 1u << (8 + index);
}

void FusionMasterAssignment(void)
{
    u16 index = gSpecialVar_0x8004;
    u16 mask = MasterAssignmentMask(index);
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || !mask)
        return;
    if ((VarGet(VAR_FUSION_POSTGAME_GYMS) & (1u << index))
     || (VarGet(VAR_FUSION_GIFTS) & mask) == mask)
        gSpecialVar_Result = TRUE;
}

void FusionMasterTaskStatus(void)
{
    u16 bit = gSpecialVar_0x8004;
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || bit < 6 || bit > 15 || bit == 14)
        return;
    gSpecialVar_Result = (VarGet(VAR_FUSION_GIFTS) & (1u << bit)) != 0;
}

void FusionMasterTaskClaim(void)
{
    u16 bit = gSpecialVar_0x8004;
    u16 progress = VarGet(VAR_FUSION_GIFTS);
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || bit < 6 || bit > 15 || bit == 14
     || (progress & (1u << bit)))
        return;
    VarSet(VAR_FUSION_GIFTS, progress | (1u << bit));
    FusionRelicAward(1);
    gSpecialVar_Result = TRUE;
}

// Final championship uses the previously unused top bit of the relic reward ledger.
// Keep the low fifteen milestone/cache bits and the eight second-gym bits intact.
void FusionMasterChampionWin(void)
{
    u16 progress = VarGet(VAR_FUSION_RELIC_REWARDS);
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || VarGet(VAR_FUSION_POSTGAME_GYMS) != 255)
        return;
    VarSet(VAR_FUSION_RELIC_REWARDS, progress | FUSION_MASTER_CHAMPION_BIT);
}

void FusionFinalGymStatus(void)
{
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR)
     || !(VarGet(VAR_FUSION_RELIC_REWARDS) & FUSION_MASTER_CHAMPION_BIT))
        return;
    gSpecialVar_Result = TRUE;
    for (u16 trainer = TRAINER_FUSION_FINALGYM_BROCK; trainer <= TRAINER_FUSION_FINALGYM_GIOVANNI; trainer++)
        if (!FlagGet(TRAINER_FLAGS_START + trainer))
            return;
    gSpecialVar_Result = 2;
}

void FusionFinalGymWin(void)
{
    FusionFinalGymStatus();
    if (gSpecialVar_Result != FALSE)
        FusionRelicAward(3);
}


