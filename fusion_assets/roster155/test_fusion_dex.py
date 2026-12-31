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
    assert "mask & 1 ? GetSpeciesName" in native and "mask & 2 ? GetSpeciesName" in native
    assert "recipe->count == 3 && (mask & 4)" in native
    assert "FUSION_DEX_MENU_BASE 256" in native and "FUSION_DEX_CANCEL 127" in native
    assert "MENU_ACTION_FUSION_DEX" in menu and "ScriptContext_SetupScript(EventScript_FusionDex)" in menu
    assert "goto_if_eq VAR_RESULT, 127, FusionDexExit" in script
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
    print("Fusion Dex and seven adaptive hint NPCs validated.")

if __name__ == "__main__":
    test_fusion_dex()
