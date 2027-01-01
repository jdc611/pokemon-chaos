"""Keep Fusion's mystery eggs restricted to original, unevolved partners."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()

source = read("src/chaos_v2.c")
species = read("src/data/pokemon/species_info/fusion_species.h")
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},", species, re.S))
incoming = set()
for block in records.values():
    incoming.update(re.findall(r"\{EVO_\w+,\s*[^,}]+,\s*SPECIES_(\w+)\}", block))
dex = json.loads(read("fusion_assets/roster155/custom_dex.json"))
custom = {entry["species"] for entry in dex["entries"]}
pools = {}
for label in ("Baby", "Starter", "Regional"):
    block = re.search(rf"static const u16 s{label}Eggs\[\] = \{{([^}}]+)\}};", source)[1]
    items = re.findall(r"SPECIES_(\w+)", block)
    assert len(items) == len(set(items))
    assert set(items) <= custom
    assert not set(items) & incoming
    assert all(".evolutions = EVOLUTION(" in records[x] for x in items)
    pools[label] = set(items)
assert len(pools["Baby"]) == 7 and len(pools["Regional"]) == 8
assert pools["Starter"] == {"CINDLET", "WISPLET", "SPROUTAIL"}
assert not pools["Baby"] & pools["Regional"]
assert "GetMoney(&gSaveBlock1Ptr->money) < 5000" in source
assert "MON_CANT_GIVE) return;" in source
assert "RemoveMoney(&gSaveBlock1Ptr->money, 5000)" in source
assert "flags | (1u << vendor)" in source
scripts = read("data/scripts/surf.inc").split("Text_ChaosMysteryEggBaby::", 1)[1].split("Text_ChaosMysteryEggOffer::", 1)[0]
assert all(x in scripts for x in pools["Baby"] | pools["Starter"])
assert not any(x in scripts for x in ("TOGEPI","BULBASAUR","ZORUA","PALDEA"))
print("Fusion mystery eggs: custom first-stage pools, purchase safeguards and dialogue passed.")
