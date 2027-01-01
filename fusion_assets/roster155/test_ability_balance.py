"""Check native ability choices without changing signature transformations."""
import json, re
from pathlib import Path
root = Path(__file__).resolve().parents[2]
def read(path): return (root/path).read_text()
balance = json.loads(read("fusion_assets/roster155/ability_balance.json"))["species"]
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},",read("src/data/pokemon/species_info/fusion_species.h"),re.S))
abilities = read("src/data/abilities.h")
for name, slots in balance.items():
    assert len(slots) == 3 and slots[0] != "ABILITY_NONE" and slots[2] != "ABILITY_NONE"
    assert len(set(x for x in slots if x != "ABILITY_NONE")) == sum(x != "ABILITY_NONE" for x in slots)
    assert all(a == "ABILITY_NONE" or "[" + a + "]" in abilities for a in slots)
    assert ".abilities = { " + ", ".join(slots) + " }" in records[name]
    for evo in re.findall(r"\{EVO_\w+,\s*\d+,\s*SPECIES_(\w+)\}",records[name]):
        if evo in balance:
            assert balance[evo][2] == slots[2], (name,evo)
for name, ab in [
 ("VERDAFROST","WINTERBLOOM"), ("PRISMORPH","ADAPTIVE_GUARD"), ("TRIAVON","ZERO_TO_HERO"),
 ("TRIAVON_HERO","ZERO_TO_HERO"), ("NIMBLO","FORECAST"), ("NIMBLO_RAIN","FORECAST"),
 ("TERRALIDON","PRIMORDIAL_BALANCE"), ("TRIAVON_ASCENDANT","HERO_AWAKENING"),
 ("OMNISENT","OMNISCIENCE"), ("OMNIMIKO","PROTEAN")
]:
    assert ".abilities = { ABILITY_" + ab + ", ABILITY_NONE, ABILITY_NONE }" in records[name]
stock = read("src/chaos_arcade_prizes.c").split("sPrizes[] = {",1)[1].split("};",1)[0]
for species in re.findall(r"\{SPECIES_(\w+), \d+\}",stock):
    assert species in balance and balance[species][2] != "ABILITY_NONE"
store = read("data/maps/CeladonCity_DepartmentStore_4F_Frlg/scripts.inc")
assert "ITEM_ABILITY_CAPSULE" in store and "ITEM_ABILITY_PATCH" in store
print(f"Ability balance: {len(balance)} hidden abilities; {sum(s[1]!='ABILITY_NONE' for s in balance.values())} two-normal-ability entries; all ten arcade prizes have hidden abilities.")
