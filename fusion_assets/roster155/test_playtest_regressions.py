"""Fusion playtest regression checks. Source assertions, not emulator coverage."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()

menu = read("src/start_menu.c")
fade_gate = menu.split("if (gMenuCallback != StartMenuSaveCallback", 1)[1].split("FadeScreen(FADE_TO_BLACK", 1)[0]
assert "gMenuCallback != StartMenuFusionDex" in fade_gate
script = read("data/scripts/fusion_dex.inc")
assert re.search(r"special FusionDexMenu\s+waitstate\s+goto_if_eq VAR_RESULT, 127", script)

nav = read("src/dexnav.c")
assert "waterMethods[i] |= method" in nav
assert "waterSpecies[i] == species &&" not in nav
assert "DrawCaughtMarker(species" in nav
marker = nav.split("static u8 DrawCaughtMarker(", 1)[1].split("static void DrawSpeciesIcons", 1)[0]
assert "FLAG_GET_CAUGHT" in marker and "SpeciesToNationalPokedexNum(species)" in marker
assert "waterCaughtIconIds[slot] = DrawCaughtMarker" in nav
assert "DestroySprite(&gSprites[oldMarker])" in nav

species = read("src/data/pokemon/species_info/fusion_species.h")
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},", species, re.S))
edges = {
    key: re.findall(r"\{(EVO_\w+),\s*([^,}]+),\s*SPECIES_(\w+)\}", value)
    for key, value in records.items()
}
for key, expected in {
    "CHITTER": ("EVO_LEVEL", "14", "STRIDUNE"),
    "STRIDUNE": ("EVO_LEVEL", "37", "RESONARCH"),
    "INKWISP": ("EVO_LEVEL", "36", "CHROMAPOD"),
    "FLUFFLET": ("EVO_LEVEL", "34", "SOMNIMBUS"),
    "DREGFIN": ("EVO_LEVEL", "30", "RIPTITAN"),
}.items():
    assert edges[key] == [expected], key
assert len(records) == 190
for name, value in edges.items():
    for method, threshold, target in value:
        assert target in records and target != name, (name, target)
        if method == "EVO_LEVEL":
            assert 1 <= int(threshold) <= 100
            for method2, threshold2, _ in edges[target]:
                if method2 == "EVO_LEVEL":
                    assert int(threshold2) > int(threshold), (name, target)
def visit(name, lineage):
    assert name not in lineage, (name, lineage)
    for _, _, target in edges[name]:
        visit(target, lineage | {name})
for name in records:
    visit(name, set())
manifest = json.loads(read("fusion_assets/roster155/native_manifest.json"))
for entry in manifest["native_records"]:
    expected = ["{" + ", ".join((method, threshold, "SPECIES_" + target)) + "}" for method, threshold, target in edges[entry["id"].upper()]]
    assert expected == entry["evolutions"], entry["id"]

battle = read("src/battle_script_commands.c")
capture = battle.split("static void Cmd_givecaughtmon(void)\n{", 1)[1].split("static void Cmd_trysetcaughtmondexflags(void)\n{", 1)[0]
assert "if (gBattleControllerExecFlags || gPaletteFade.active)" in capture
assert "if (gSelectedMonPartyId >= PARTY_SIZE)" in capture
assert "if (gSelectedMonPartyId != PARTY_SIZE)" not in capture
assert "BufferBattlePartyCurrentOrderBySide(gBattlerAttacker, 0)" in capture
assert "HandleBattleWindow(YESNOBOX_X_Y, WINDOW_CLEAR);" in capture
assert "if (delivery == MON_CANT_GIVE)" in capture
assert "B_MSG_STORAGE_FULL" in capture
pc = read("src/pokemon.c").split("u8 CopyMonToPC(struct Pokemon *mon)\n{", 1)[1].split("u8 CalculatePartyCount", 1)[0]
assert "offset < TOTAL_BOXES_COUNT" in pc
assert "startBox >= TOTAL_BOXES_COUNT" in pc
assert "preferredBox >= TOTAL_BOXES_COUNT" in pc
assert "checkingMon != NULL" in pc
assert "while (boxNo != StorageGetCurrentBox())" not in pc
print("Fusion playtest source regression checks passed: menu, caught markers, 190 evolution records, capture delivery.")
