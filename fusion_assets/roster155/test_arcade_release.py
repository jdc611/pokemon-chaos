"""Fusion edition arcade routing and native roster graphics reference regression."""
import json
import re
from collections import Counter
from pathlib import Path

root = Path(__file__).resolve().parents[2]
def read(path):
    return (root / path).read_text()

dex = json.loads(read("fusion_assets/roster155/custom_dex.json"))
ids = {e["species"] for e in dex["entries"]}
forms = {e["species"] for e in dex["alternate_form_entries"]}
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},", read("src/data/pokemon/species_info/fusion_species.h"), re.S))
arcade = read("src/chaos_arcade_prizes.c")
stock = arcade.split("sPrizes[] = {", 1)[1].split("};", 1)[0]
prizes = dict((n, int(p)) for n, p in re.findall(r"\{SPECIES_(\w+), (\d+)\}", stock))
assert len(prizes) == 10
assert Counter(prizes.values()) == Counter([1500]*3 + [2000,3000] + [3500]*3 + [4000,4500])
wild = read("src/data/wild_encounters.json")
recipes = json.loads(read("fusion_assets/roster155/custom_recipes.json"))
for species in prizes:
    assert species in ids
    assert species not in {e["output"] for e in recipes}
    assert '"SPECIES_' + species + '"' in wild
    assert ".evolutions = EVOLUTION" in records[species]
for family, ability in [
    ("VIREMITE VIREGARDE VIREXAL", "HEATPROOF"),
    ("CINDROCK CHAOSSAL", "SOLID_ROCK"),
    ("VOLTICK VOLTRAZE VOLTFLARE", "FLASH_FIRE"),
]:
    for species in family.split():
        assert re.search(r"\.abilities = \{[^,]+, ABILITY_NONE, ABILITY_" + ability + r" \}", records[species])
folder = "data/maps/CeladonCity_GameCorner_Frlg/"
map_data = json.loads(read(folder + "map.json"))
scripts = read(folder + "scripts.inc")
events = {e.get("script") for k in ["object_events", "bg_events"] for e in map_data[k]}
for service in ["Host", "Checkers", "MemoryCabinet", "TypeCabinet", "RiskCabinet", "BerryCabinet"]:
    name = "ChaosArcade_" + service
    assert name in events and name + "::" in scripts
prize_scripts = read("data/maps/CeladonCity_GameCorner_PrizeRoom_Frlg/scripts.inc")
for name in ["ChaosArcadePrize_TierMenu", "ChaosArcadePrize_Confirm", "ChaosArcadeItemCounter", "ChaosArcadeCosmeticCounter"]:
    assert name + ":" in prize_scripts
assert 'FLAG_BADGE04_GET' in prize_scripts and 'ITEM_COIN_CASE' in prize_scripts
assert "I sure do fancy that VOLTICK!" in prize_scripts
graphics = read("src/data/pokemon/species_info/fusion_graphics_learnsets.h")
icons = read("src/data/pokemon/species_info/fusion_icons.h")
for kind in ["Front", "Back", "Pal", "ShinyPal"]:
    assert set(re.findall(r"sFusion" + kind + r"_(\w+)\[\]", graphics)) == ids | forms
icon_entries = dict(re.findall(r"sFusionIcon_(\w+)\[\][^=]*= \{([^}]+)\}", icons))
assert set(icon_entries) == ids | forms
assert all(len(re.findall(r"0x[0-9A-Fa-f]{2}\b", b)) == 1024 for b in icon_entries.values())
print(f"Arcade release audit passed: {len(prizes)} prize species, 6 routed arcade services, {len(ids|forms)} sprite/palette and party-icon declarations.")
