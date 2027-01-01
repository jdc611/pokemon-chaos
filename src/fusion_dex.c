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
#include "constants/species.h"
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

// A caught earlier stage may be shown as a clue, but never counts as the exact parent.
// Closest evolution first; these links are checked against the custom evolution data.
static const struct { u16 parent; u16 caughtStage; } sParentClues[] =
{
    {SPECIES_VIREXAL, SPECIES_VIREGARDE},
    {SPECIES_VIREXAL, SPECIES_VIREMITE},
    {SPECIES_CHAOSSAL, SPECIES_CINDROCK},
    {SPECIES_TERRAMOLE, SPECIES_BURROWBIT},
    {SPECIES_RESONARCH, SPECIES_STRIDUNE},
    {SPECIES_RESONARCH, SPECIES_CHITTER},
    {SPECIES_OBLIVYRE, SPECIES_NOCTYRON},
    {SPECIES_OBLIVYRE, SPECIES_SHADELET},
    {SPECIES_MAGMARAUD, SPECIES_PYROCLAST},
    {SPECIES_MAGMARAUD, SPECIES_CINDLET},
    {SPECIES_RAMMIR, SPECIES_CRAGKID},
    {SPECIES_SPECTRANTIS, SPECIES_MURKWISP},
    {SPECIES_SPECTRANTIS, SPECIES_WISPLET},
    {SPECIES_ECHOVANE, SPECIES_SONIBAT},
    {SPECIES_WISPOLLEN, SPECIES_TUFTSEED},
    {SPECIES_LUMIFLY, SPECIES_FLICKERLET},
    {SPECIES_NIGHFANG, SPECIES_GORGONUB},
    {SPECIES_RIVETIDE, SPECIES_RIVFIN},
    {SPECIES_GLACIROX, SPECIES_TUSKLET},
    {SPECIES_AEROKICK, SPECIES_GALECREST},
    {SPECIES_AEROKICK, SPECIES_PIPRUFF},
    {SPECIES_FERROSTAG, SPECIES_CLAMPOD},
    {SPECIES_FERROSTAG, SPECIES_RIVETGRUB},
    {SPECIES_VOLTFLARE, SPECIES_VOLTRAZE},
    {SPECIES_VOLTFLARE, SPECIES_VOLTICK},
    {SPECIES_VERDAFROST, SPECIES_FLORAVINE},
    {SPECIES_VERDAFROST, SPECIES_SPROUTAIL},
    {SPECIES_TERRAFROND, SPECIES_FERNODON},
    {SPECIES_VITRISCORP, SPECIES_GEMSTING},
    {SPECIES_HITMONORRIS, SPECIES_KICKLET},
    {SPECIES_ARCFRILL, SPECIES_ZIPTOE},
    {SPECIES_DRIFTOTTER, SPECIES_OTTLET},
    {SPECIES_VOLTSTREAM, SPECIES_SPARKFRY},
    {SPECIES_SILTANDER, SPECIES_MUDPUP},
    {SPECIES_DUNERIB, SPECIES_RIBBUL},
    {SPECIES_TIDECLASP, SPECIES_CRABLET},
    {SPECIES_AEROMANTA, SPECIES_MANTLET},
    {SPECIES_PRISMORPH, SPECIES_BITRIX},
    {SPECIES_PRISMORPH, SPECIES_PIXIT},
    {SPECIES_CHROMANCE, SPECIES_CHAMIN},
    {SPECIES_VENOMELLA, SPECIES_JELLUME},
    {SPECIES_ABYSSFANG, SPECIES_LURKLUME},
    {SPECIES_CARRIONYX, SPECIES_DUSKCHICK},
    {SPECIES_GLACISEAL, SPECIES_FLOEPUFF},
    {SPECIES_PRISMAPH, SPECIES_GLIMPEBBLE},
    {SPECIES_MYCOVOID, SPECIES_SPORELET},
    {SPECIES_NOCTOVIS, SPECIES_OWLUME},
    {SPECIES_MEADOWMUNCH, SPECIES_NIBLET},
    {SPECIES_BOUGHMUNK, SPECIES_NUTCHIP},
    {SPECIES_CHROMAPOD, SPECIES_INKWISP},
    {SPECIES_SOMNIMBUS, SPECIES_FLUFFLET},
    {SPECIES_FLEECELYN, SPECIES_LAMBELLE},
};

static u16 DiscoveredParent(u16 parent)
{
    if (OwnedSpecies(parent, NULL))
        return parent;
    for (u32 i = 0; i < ARRAY_COUNT(sParentClues); i++)
        if (sParentClues[i].parent == parent && OwnedSpecies(sParentClues[i].caughtStage, NULL))
            return sParentClues[i].caughtStage;
    return SPECIES_NONE;
}

static u8 *CopyParentClue(u8 *dst, u16 parent)
{
    u16 discovered = DiscoveredParent(parent);
    u8 *end = StringCopy(dst, discovered == SPECIES_NONE ? sUnknown : GetSpeciesName(discovered));
    if (discovered != SPECIES_NONE && discovered != parent)
        end = StringCopy(end, COMPOUND_STRING("!"));
    return end;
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
        out = ConvertIntToDecimalStringN(out, recipes[i].count, STR_CONV_MODE_LEFT_ALIGN, 1);
        // Keep the result hidden until registered. Surface one known parent in the list;
        // selecting a row shows every parent independently, without exposing unknown ones.
        if (!OwnedSpecies(recipes[i].output, NULL))
        {
            for (u32 p = 0; p < recipes[i].count; p++)
            {
                if (DiscoveredParent(recipes[i].parents[p]) != SPECIES_NONE)
                {
                    out = StringCopy(out, COMPOUND_STRING(" "));
                    CopyParentClue(out, recipes[i].parents[p]);
                    break;
                }
            }
        }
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
    gSpecialVar_0x8004 = selected;
    gSpecialVar_Result = 0;
    if (selected < FUSION_DEX_MENU_BASE || selected - FUSION_DEX_MENU_BASE >= count)
        return;
    const struct FusionRecipe *recipe = &recipes[selected - FUSION_DEX_MENU_BASE];
    CopyParentClue(gStringVar1, recipe->parents[0]);
    CopyParentClue(gStringVar2, recipe->parents[1]);
    if (recipe->count >= 3)
        CopyParentClue(gStringVar3, recipe->parents[2]);
    else
        StringCopy(gStringVar3, OwnedSpecies(recipe->output, NULL) ? GetSpeciesName(recipe->output) : sUnknown);
    gSpecialVar_Result = recipe->count;
}

void FusionDexDetailFive(void)
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    u16 selected = gSpecialVar_0x8004;
    if (selected < FUSION_DEX_MENU_BASE || selected - FUSION_DEX_MENU_BASE >= count)
        return;
    const struct FusionRecipe *recipe = &recipes[selected - FUSION_DEX_MENU_BASE];
    if (recipe->count != 5)
        return;
    CopyParentClue(gStringVar1, recipe->parents[3]);
    CopyParentClue(gStringVar2, recipe->parents[4]);
    StringCopy(gStringVar3, OwnedSpecies(recipe->output, NULL) ? GetSpeciesName(recipe->output) : sUnknown);
}

/* Overworld rumors reveal a type, never a missing parent's name. They use
 * the live recipe table, so future custom-to-custom recipes work too. */
static const u8 sHintTypeNames[TYPE_FAIRY + 1][10] =
{
    [TYPE_NORMAL] = _("NORMAL"),
    [TYPE_FIRE] = _("FIRE"),
    [TYPE_WATER] = _("WATER"),
    [TYPE_ELECTRIC] = _("ELECTRIC"),
    [TYPE_GRASS] = _("GRASS"),
    [TYPE_ICE] = _("ICE"),
    [TYPE_FIGHTING] = _("FIGHTING"),
    [TYPE_POISON] = _("POISON"),
    [TYPE_GROUND] = _("GROUND"),
    [TYPE_FLYING] = _("FLYING"),
    [TYPE_PSYCHIC] = _("PSYCHIC"),
    [TYPE_BUG] = _("BUG"),
    [TYPE_ROCK] = _("ROCK"),
    [TYPE_GHOST] = _("GHOST"),
    [TYPE_DRAGON] = _("DRAGON"),
    [TYPE_DARK] = _("DARK"),
    [TYPE_STEEL] = _("STEEL"),
    [TYPE_FAIRY] = _("FAIRY"),
};

static const u8 *HintTypeName(enum Type type)
{
    if (type == TYPE_NONE || type == TYPE_MYSTERY || type > TYPE_FAIRY)
        return sUnknown;
    return sHintTypeNames[type];
}

static const u8 sHintThemes[][3] =
{
    {TYPE_ROCK, TYPE_GROUND, TYPE_STEEL},     // Pewter museum
    {TYPE_WATER, TYPE_ELECTRIC, TYPE_FLYING}, // Vermilion
    {TYPE_GHOST, TYPE_DARK, TYPE_PSYCHIC},    // Lavender
    {TYPE_GRASS, TYPE_FAIRY, TYPE_POISON},    // Celadon
    {TYPE_BUG, TYPE_FIGHTING, TYPE_NORMAL},   // Fuchsia
    {TYPE_PSYCHIC, TYPE_STEEL, TYPE_DARK},    // Saffron
    {TYPE_FIRE, TYPE_DRAGON, TYPE_ICE},       // Cinnabar
};

void FusionDexHint(void)
{
    size_t count;
    const struct FusionRecipe *recipes = FusionRecipeTable(&count);
    u32 site = gSpecialVar_0x8004;
    gSpecialVar_Result = 0;
    if (!FlagGet(FLAG_SYS_POKEDEX_GET) || IsIronmonRun() || site >= ARRAY_COUNT(sHintThemes) || !count)
        return;
    u32 best = count, bestScore = 0;
    for (u32 n = 0; n < count; n++)
    {
        u32 i = (site * 3 + n) % count;
        const struct FusionRecipe *recipe = &recipes[i];
        u8 known = KnownCount(recipe);
        if (OwnedSpecies(recipe->output, NULL) || known == recipe->count
         || (recipe->count >= 3 && !FlagGet(FLAG_SYS_GAME_CLEAR)))
            continue;
        // Prefer a regional theme and progress on partially uncovered recipes.
        u32 score = 1 + known * 4;
        for (u32 j = 0; j < ARRAY_COUNT(sHintThemes[0]); j++)
            if (GetSpeciesType(recipe->output, 0) == sHintThemes[site][j]
             || GetSpeciesType(recipe->output, 1) == sHintThemes[site][j])
            {
                score += 8;
                break;
            }
        if (score > bestScore)
        {
            best = i;
            bestScore = score;
        }
    }
    if (best == count)
        return;

    const struct FusionRecipe *recipe = &recipes[best];
    u8 mask = FusionRecipeKnownMask(recipe, OwnedSpecies, NULL);
    u32 knownSlot = recipe->count, missingSlot = recipe->count, otherMissing = recipe->count;
    for (u32 i = 0; i < recipe->count; i++)
    {
        if (mask & (1u << i))
        {
            if (knownSlot == recipe->count)
                knownSlot = i;
        }
        else if (missingSlot == recipe->count)
            missingSlot = i;
        else if (otherMissing == recipe->count)
            otherMissing = i;
    }
    if (missingSlot == recipe->count)
        return;
    ConvertIntToDecimalStringN(gStringVar1, best + 1, STR_CONV_MODE_LEADING_ZEROS, 3);
    if (knownSlot != recipe->count)
    {
        StringCopy(gStringVar2, GetSpeciesName(recipe->parents[knownSlot]));
        StringCopy(gStringVar3, HintTypeName(GetSpeciesType(recipe->parents[missingSlot], 0)));
        gSpecialVar_Result = recipe->count == 5 ? 6 : recipe->count == 3 ? 4 : 2;
    }
    else if (otherMissing != recipe->count)
    {
        StringCopy(gStringVar2, HintTypeName(GetSpeciesType(recipe->parents[missingSlot], 0)));
        StringCopy(gStringVar3, HintTypeName(GetSpeciesType(recipe->parents[otherMissing], 0)));
        gSpecialVar_Result = recipe->count == 5 ? 5 : recipe->count == 3 ? 3 : 1;
    }
}
