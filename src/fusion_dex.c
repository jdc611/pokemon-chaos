// Fusion research journal. Dex ownership is permanent; no new save fields.
#include "global.h"
#include "pokemon.h"
#include "pokedex.h"
#include "event_data.h"
#include "ironmon.h"
#include "malloc.h"
#include "script.h"
#include "script_menu.h"
#include "list_menu.h"
#include "string_util.h"
#include "task.h"
#include "constants/pokemon.h"
#include "constants/pokedex.h"
#include "constants/flags.h"
#include "fusion/core.h"

#define FUSION_DEX_CANCEL 127
#define FUSION_DEX_MENU_BASE 256

static const u8 sUnknown[] = _("???");

static bool OwnedSpecies(uint16_t species, void *unused)
{
    (void)unused;
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT) != 0;
}

static u8 KnownCount(const struct FusionRecipe *recipe)
{
    u8 mask = FusionRecipeKnownMask(recipe, OwnedSpecies, NULL);
    u8 count = 0;
    for (u32 i = 0; i < recipe->count; i++)
        if (mask & (1u << i))
            count++;
    return count;
}

void FusionDexSummary(void)
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    u32 solved = 0, completed = 0;
    for (u32 i = 0; i < count; i++)
    {
        if (KnownCount(&recipes[i]) == recipes[i].count)
            solved++;
        if (OwnedSpecies(recipes[i].output, NULL))
            completed++;
    }
    ConvertIntToDecimalStringN(gStringVar1, solved, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, completed, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, count, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static void FusionDexMenuFailed(u8 task)
{
    gSpecialVar_Result = FUSION_DEX_CANCEL;
    ScriptContext_Enable();
    DestroyTask(task);
}

void FusionDexMenu(void)
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    if (IsIronmonRun() || count == 0 || count > 255)
    {
        CreateTask(FusionDexMenuFailed, 0);
        return;
    }
    struct ListMenuItem *items = AllocZeroed(count * sizeof(*items));
    if (items == NULL)
    {
        CreateTask(FusionDexMenuFailed, 0);
        return;
    }
    for (u32 i = 0; i < count; i++)
    {
        u8 *label = AllocZeroed(48);
        if (label == NULL)
        {
            for (u32 j = 0; j < i; j++) Free((void *)items[j].name);
            Free(items);
            CreateTask(FusionDexMenuFailed, 0);
            return;
        }
        u8 *out = ConvertIntToDecimalStringN(label, i + 1, STR_CONV_MODE_LEADING_ZEROS, 3);
        out = StringCopy(out, COMPOUND_STRING(" "));
        out = StringCopy(out, OwnedSpecies(recipes[i].output, NULL) ? GetSpeciesName(recipes[i].output) : sUnknown);
        out = StringCopy(out, COMPOUND_STRING("  "));
        out = ConvertIntToDecimalStringN(out, KnownCount(&recipes[i]), STR_CONV_MODE_LEFT_ALIGN, 1);
        out = StringCopy(out, COMPOUND_STRING("/"));
        ConvertIntToDecimalStringN(out, recipes[i].count, STR_CONV_MODE_LEFT_ALIGN, 1);
        items[i].name = label;
        items[i].id = FUSION_DEX_MENU_BASE + i;
    }
    if (!ScriptMenu_MultichoiceDynamic(1, 1, count, items, FALSE, 6, 0, 0))
        CreateTask(FusionDexMenuFailed, 0);
}

void FusionDexDetail(void)
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    u16 selected = gSpecialVar_Result;
    gSpecialVar_Result = 0;
    if (selected < FUSION_DEX_MENU_BASE || selected - FUSION_DEX_MENU_BASE >= count)
        return;
    const struct FusionRecipe *recipe = &recipes[selected - FUSION_DEX_MENU_BASE];
    u8 mask = FusionRecipeKnownMask(recipe, OwnedSpecies, NULL);
    StringCopy(gStringVar1, mask & 1 ? GetSpeciesName(recipe->parents[0]) : sUnknown);
    StringCopy(gStringVar2, mask & 2 ? GetSpeciesName(recipe->parents[1]) : sUnknown);
    StringCopy(gStringVar3, recipe->count == 3 && (mask & 4) ? GetSpeciesName(recipe->parents[2]) : sUnknown);
    gSpecialVar_Result = recipe->count;
}
