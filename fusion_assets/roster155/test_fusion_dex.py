"""Validate the native Fusion Dex and its seven overworld hint entry points."""
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()

def test_fusion_dex():
    native = read("src/fusion_dex.c")
    script = read("data/scripts/fusion_dex.inc")
    menu = read("src/start_menu.c")
    assert "FLAG_GET_CAUGHT" in native
    assert "FusionRecipeTable(&count)" in native
    assert "OwnedSpecies(recipes[i].output, NULL) ? GetSpeciesName" in native
    assert "CopyParentClue(gStringVar1, recipe->parents[0])" in native
    assert "CopyParentClue(gStringVar2, recipe->parents[1])" in native
    assert "CopyParentClue(gStringVar3, recipe->parents[2])" in native
    assert "if (OwnedSpecies(parent, NULL))" in native
    assert "OwnedSpecies(sParentClues[i].caughtStage, NULL)" in native
    assert "discovered == SPECIES_NONE ? sUnknown : GetSpeciesName(discovered)" in native
    assert "FusionRecipeKnownMask(recipe, OwnedSpecies, NULL)" in native
    assert "Result: {STR_VAR_3}" in script
    assert "! means evolve" in script
    assert "FUSION_DEX_MENU_BASE 256" in native and "FUSION_DEX_CANCEL 127" in native
    assert "MENU_ACTION_FUSION_DEX" in menu and "ScriptContext_SetupScript(EventScript_FusionDex)" in menu
    assert "goto_if_eq VAR_RESULT, 127, FusionDexExit" in script
    assert "FusionDexDetailFive" in native and "FusionDexFiveParents" in script
    assert "CopyParentClue(gStringVar1, recipe->parents[3])" in native
    assert "CopyParentClue(gStringVar2, recipe->parents[4])" in native
    assert "15 active wins" in script and "Lv.40" in script
    hint = native.split("void FusionDexHint(void)", 1)[1]
    assert "KnownCount(recipe)" in hint and "OwnedSpecies(recipe->output, NULL)" in hint
    assert "GetSpeciesName(recipe->parents[knownSlot])" in hint
    assert "GetSpeciesName(recipe->parents[missingSlot])" not in hint
    assert "FLAG_SYS_GAME_CLEAR" in hint
    assert "FLAG_SET_CAUGHT" not in hint
    assert "FusionDexOverworldHint::" in script
    for i, map_name in enumerate(("PewterCity_Museum_1F", "VermilionCity", "LavenderTown", "CeladonCity", "FuchsiaCity", "SaffronCity", "CinnabarIsland")):
        map_script = read(f"data/maps/{map_name}_Frlg/scripts.inc")
        assert re.search(rf"setvar VAR_0x8004, {i}\s+call FusionDexOverworldHint", map_script)
    machine = read("src/fusion_machine.c")
    terminal = read("data/maps/CeladonCity_PokemonCenter_1F_Frlg/scripts.inc")
    assert "FindFiveGuardians" in machine and "PreviewSlots(slots, 5)" in machine
    assert "recipes[r].output != SPECIES_OMNISENT" in machine
    assert "CheckParents(sPreviewSlots, sPreviewCount" in machine
    assert "SameIndividual(sPreviewIds[i]" in machine
    assert "special FusionMachinePreviewFive" in terminal
    assert "All five will be consumed" in terminal
    battle = read("src/battle_util.c")
    assert battle.count("ctx->abilities[ctx->battlerDef] == ABILITY_OMNISCIENCE") == 2
    assert "cv->abilities[battlerAtk] == ABILITY_OMNISCIENCE" in battle
    assert "cv->abilities[battlerDef] == ABILITY_OMNISCIENCE" not in battle
    print("Fusion Dex, seven adaptive hint NPCs, and five-parent terminal checks passed.")

if __name__ == "__main__":
    test_fusion_dex()
