"""Audit postgame access to every original regional custom species."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text(encoding="utf8")

def test_access():
    dex = json.loads(read("fusion_assets/roster155/custom_dex.json"))
    all_species = {entry["species"] for entry in dex["entries"]}
    wild = set(re.findall(r'"SPECIES_([A-Z0-9_]+)"', read("src/data/wild_encounters.json"))) & all_species
    data = read("src/data/pokemon/species_info/fusion_species.h")
    evolutions = {}
    for match in re.finditer(r"\[SPECIES_([A-Z0-9_]+)\] = \{([\s\S]*?)(?=\n    \[SPECIES_|$)", data):
        evo = re.search(r"\.evolutions = ([^\n]+)", match[2])
        if evo:
            evolutions[match[1]] = set(re.findall(r"SPECIES_([A-Z0-9_]+)", evo[1]))
    relics = read("src/fusion_relics.c")
    gifts = set(re.findall(r"\{SPECIES_([A-Z0-9_]+), FLAG_", relics))
    adopt = relics.split("void FusionResearchAdoptPartner(void)", 1)[1]
    assert "FLAG_SYS_GAME_CLEAR" in adopt and "IsIronmonRun()" in adopt
    assert "FLAG_GOT_EEVEE" in adopt
    assert "GetCurrentLevelCap()" in adopt
    assert "DoesMonMatchActiveRunFilter" in adopt
    assert "GiveScriptedMonToPlayer" in adopt
    adoption = set(re.findall(r"case SPECIES_([A-Z0-9_]+):", adopt))
    assert adoption == {"CINDLET", "WISPLET", "SPROUTAIL", "MIMIKO", "TRIAVON"}
    recipes = set(re.findall(r"\{SPECIES_([A-Z0-9_]+), [235],", read("include/fusion/recipes.inc")))
    vendors = set(re.findall(r"\{SPECIES_([A-Z0-9_]+), \d+, (?:TRUE|FALSE)\}", relics.split('static const struct LegacyParent sResearchParents[]')[0]))
    recipe_parents = set(re.findall(r"SPECIES_([A-Z0-9_]+)", read("include/fusion/recipes.inc"))) - recipes - {"NONE"}
    assert recipe_parents - all_species <= vendors
    recipe_rows = [(out, set(re.findall(r'SPECIES_([A-Z0-9_]+)', ps)) - {'NONE'}) for out, ps in re.findall(r'\{SPECIES_([A-Z0-9_]+), [235], \{([^}]+)\}', read('include/fusion/recipes.inc'))]
    lab = read("data/maps/PalletTown_ProfessorOaksLab_Frlg/scripts.inc")
    roof = read("data/maps/CeladonCity_Condominiums_RoofRoom_Frlg/scripts.inc")
    assert "goto_if_set FLAG_SYS_GAME_CLEAR, PalletTown_ProfessorOaksLab_EventScript_Aide1GameClear" in lab
    assert "special FusionResearchAdoptPartner" in lab
    assert "givemon SPECIES_MIMIKO, 25" in roof and "goto_if_unset FLAG_GOT_EEVEE" in roof
    assert "goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 783, FusionOneirathOffer" in lab
    assert "goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, FusionOneirathRetreat" in lab
    assert "setvar VAR_FUSION_ORIGIN_PROGRESS, 1807" in lab
    static = set()
    for map_name in ("PowerPlant", "SeafoamIslands_B4F", "MtEmber_Summit", "CeruleanCave_B1F", "PalletTown_ProfessorOaksLab"):
        static |= set(re.findall(r"setwildbattle SPECIES_([A-Z0-9_]+)", read(f"data/maps/{map_name}_Frlg/scripts.inc"))) & all_species
    roamers = set(re.findall(r"SPECIES_([A-Z0-9_]+)", read("src/roamer.c"))) & all_species
    fossils = set(re.findall(r"givemon SPECIES_([A-Z0-9_]+)", read("data/maps/CinnabarIsland_PokemonLab_ExperimentRoom_Frlg/scripts.inc"))) & all_species
    stock = read("data/maps/CeladonCity_DepartmentStore_4F_Frlg/scripts.inc")
    stones = set(re.findall(r"EVO_ITEM, (ITEM_[A-Z0-9_]+), SPECIES_MIMIKO_", data))
    assert len(stones) == 18 and all(stone in stock for stone in stones)
    # A captured-only replacement must never be counted as its own initial source.
    # Compute ordinary renewable sources independently of one-time gifts/statics.
    renewable = wild | adoption
    while True:
        expanded = renewable.union(*(evolutions.get(species, set()) for species in renewable))
        if expanded == renewable:
            break
        renewable = expanded
    research_stock = relics.split('static const struct LegacyParent sResearchParents[] = {', 1)[1].split('};', 1)[0]
    replacement = set(re.findall(r"SPECIES_([A-Z0-9_]+)", research_stock))
    assert replacement == (recipe_parents & all_species) - renewable
    assert all(re.search(rf'\{{SPECIES_{species}, 9, TRUE\}}', research_stock) for species in (static | roamers) & replacement)
    unlock = relics.split('static bool32 Unlocked', 1)[1].split('void FusionRelicMenu', 1)[0]
    assert 'FUSION_MASTER_CHAMPION_BIT' in unlock and 'FLAG_GET_CAUGHT' in unlock
    assert len(vendors | replacement) < 127
    seller = set(re.findall(r"givemon SPECIES_([A-Z0-9_]+)", read("data/maps/Route4_PokemonCenter_1F_Frlg/scripts.inc"))) & all_species
    assert seller == {"DREGFIN"} and not ({"DREGFIN", "RIPTITAN"} & wild)
    reached = wild | gifts | adoption | static | roamers | fossils | seller
    while True:
        expanded = reached.union(*(evolutions.get(species, set()) for species in reached))
        expanded |= {output for output, parents in recipe_rows if parents <= (expanded | vendors)}
        if expanded == reached:
            break
        reached = expanded
    assert reached == all_species, sorted(all_species - reached)
    print(f"{len(wild)} wild species, {len(recipes)} fusion recipes, {len(static)} static guardians, {len(roamers)} roamers; {len(reached)} reachable regional entries")

if __name__ == "__main__":
    test_access()
    import runpy
    runpy.run_path(str(Path(__file__).with_name("test_master_assignments.py")), run_name="__main__")
    runpy.run_path(str(Path(__file__).with_name("test_final_gym.py")), run_name="__main__")
    runpy.run_path(str(Path(__file__).with_name("test_chambers.py")), run_name="__main__")
    runpy.run_path(str(Path(__file__).with_name("test_postgame_moves.py")), run_name="__main__")
