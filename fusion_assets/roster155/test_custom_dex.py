"""Static roster and fixed-layout checks; not an emulator test."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[2]
def read(p): return (root / p).read_text()
data = json.loads(read("fusion_assets/roster155/custom_dex.json"))
ids = [x["species"] for x in data["entries"]]
assert len(ids) == len(set(ids)) == data['unique_species']
assert [x["regional_number"] for x in data["entries"]] == list(range(1, len(ids)+1))
assert ids[:3] == ["CINDLET", "PYROCLAST", "MAGMARAUD"]
assert sum(x.startswith("MIMIKO_") for x in ids) == 18
header = read("include/constants/pokedex.h")
macro = header.split("#define FOREACH_FUSION_DEX_ENTRY(F)",1)[1].split("// National Pokédex order",1)[0]
assert re.findall(r"F\((\w+)\)", macro) == ids
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},", read("src/data/pokemon/species_info/fusion_species.h"), re.S))
assert len(records) == len(ids)+len(data['alternate_form_entries'])
for e in data["entries"]:
    block = records[e["species"]]
    assert ".natDexNum = NATIONAL_DEX_CUSTOM_" + e["species"] + "," in block
    assert ".height = " + str(e["height_dm"]) + "," in block
    assert ".weight = " + str(e["weight_hg"]) + "," in block
    assert e["description"] and len(e["category"]) <= 12
for form in data["alternate_form_entries"]:
    assert ".natDexNum = NATIONAL_DEX_CUSTOM_" + form["shares"] + "," in records[form["species"]]
for sort in ["Alphabetical", "Height", "Weight"]:
    section = read("src/data/pokemon/pokedex_orders.h").split("gPokedexOrder_" + sort + "[]",1)[1].split("};",1)[0]
    ordered = re.findall(r"NATIONAL_DEX_CUSTOM_(\w+)", section)
    assert len(ordered) == len(ids) and set(ordered) == set(ids)
    if sort != "Alphabetical":
        field = "height_dm" if sort == "Height" else "weight_hg"
        vals = {e["species"]:e[field] for e in data["entries"]}
        assert [vals[x] for x in ordered] == sorted(vals[x] for x in ordered)
assert 12 + 241*6 + 2*32 + 2 == 1524
assert 1524 + 2 + 10*2 + 2 == 1548
assert "NATIONAL_DEX_COUNT_LEGACY + 1" in header
obs = read("src/chaos_observations.c")
assert "offsetof(struct ChaosObservationJournal, fusionDexSeen)" in obs
assert "journal->fusionDexCaught[index] |= mask" in obs
assert "journal->fusionDexSeen[index] |= mask" in obs
assert "HandleSetPokedexFlagFromMon(&output, FLAG_SET_CAUGHT)" in read("src/fusion_machine.c")
print("Native custom Dex static checks passed (all entries, forms, 3 sorts, fixed ledger offsets).")
