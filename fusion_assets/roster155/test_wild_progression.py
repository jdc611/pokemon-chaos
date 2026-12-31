"""Validate encounter progression without changing map or encounter-level layouts."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
STRONG_MIN_LEVEL = {
    "BLINDRAKE": 28,
    "FULGHEIST": 30,
    "THANORVE": 34,
    "WICKWRAITH": 30,
    "DUNESLITH": 30,
    "CHROMAPOD": 30,
    "DUALTHANE": 34
}

def test_wild_progression():
    dex = json.loads((ROOT / "fusion_assets/roster155/custom_dex.json").read_text())
    custom = {entry["species"] for entry in dex["entries"]}
    groups = json.loads((ROOT / "src/data/wild_encounters.json").read_text())["wild_encounter_groups"]
    rates = {}
    data = (ROOT / "src/data/pokemon/species_info/fusion_species.h").read_text()
    for match in re.finditer(r"\[SPECIES_([A-Z0-9_]+)\] = \{([\s\S]*?)(?=\n    \[SPECIES_|$)", data):
        rate = re.search(r"\.catchRate = (\d+)", match[2])
        if rate:
            rates[match[1]] = int(rate[1])
    seen = set()
    for encounter in groups[0]["encounters"]:
        if not re.search(r"FireRed|LeafGreen", encounter["base_label"], re.I):
            continue
        for table in encounter.values():
            if not isinstance(table, dict) or "mons" not in table:
                continue
            for slot in table["mons"]:
                species = slot["species"].removeprefix("SPECIES_")
                assert species in custom, (encounter["map"], species)
                assert slot["min_level"] >= STRONG_MIN_LEVEL.get(species, 1), (encounter["map"], species)
                assert 1 <= rates[species] <= 255
                seen.add(species)
    assert STRONG_MIN_LEVEL.keys() <= seen
    assert len({rates[s] for s in seen}) >= 12
    assert rates["NIBLET"] == 255
    assert rates["DUALTHANE"] <= 60
    print(f"{len(seen)} custom wild species; gated powerful singles and diversified capture rates")

if __name__ == "__main__":
    test_wild_progression()
