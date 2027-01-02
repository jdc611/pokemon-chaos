"""Regression checks for incremental discoveries, original 4bpp icons and tailored learnsets."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()

species = read("src/data/pokemon/species_info/fusion_species.h")
graphics = read("src/data/pokemon/species_info/fusion_graphics_learnsets.h")
icons = read("src/data/pokemon/species_info/fusion_icons.h")
native = read("src/fusion_dex.c")
moves = set(re.findall(r"\bMOVE_[A-Z0-9_]+\b", read("include/constants/moves.h")))
records = dict(re.findall(r"\[SPECIES_(\w+)\] = \{(.*?)\n    \},", species, re.S))
learnsets = {
    name: [(int(level), move) for level, move in re.findall(r"LEVEL_UP_MOVE\((\d+), (MOVE_\w+)\)", block)]
    for name, block in re.findall(r"sFusionLearn_(\w+)\[\] = \{(.*?)\};", graphics, re.S)
}
assert len(records) == len(learnsets) == json.loads(read("fusion_assets/roster155/native_manifest.json"))["count"]
assert records.keys() == learnsets.keys()
for name, rows in learnsets.items():
    assert rows, name
    assert rows == sorted(rows, key=lambda row: row[0]), name
    assert len({move for _, move in rows}) == len(rows), name
    assert all(1 <= level <= 100 and move in moves for level, move in rows), name
assert sum(any(move == "MOVE_WORK_UP" for _, move in rows) for rows in learnsets.values()) <= 5
assert sum(any(move == "MOVE_TACKLE" for _, move in rows) for rows in learnsets.values()) <= 40
assert sum(any(move == "MOVE_AGILITY" for _, move in rows) for rows in learnsets.values()) <= 25
manifest = json.loads(read("fusion_assets/roster155/native_manifest.json"))
for record in manifest["native_records"]:
    assert record["learnset"] == [list(row) for row in learnsets[record["native_id"].removeprefix("SPECIES_")]], record["native_id"]

# Both frames must exist in native 32x32 tile order with an intact transparent margin.
icon_data = dict(re.findall(r"sFusionIcon_(\w+)\[\][^=]*=\s*\{(.*?)\};", icons, re.S))
assert icon_data.keys() == records.keys()
for name, block in icon_data.items():
    data = bytes(int(n, 16) for n in re.findall(r"0x([A-Fa-f0-9]{2})", block))
    assert len(data) == 1024 and data[:512] != data[512:], name
    def pixels(frame):
        return [
            (frame[((y // 8) * 4 + x // 8) * 32 + (y % 8) * 4 + (x % 8) // 2] >> ((x % 2) * 4)) & 15
            for y in range(32) for x in range(32)
        ]
    for frame in (data[:512], data[512:]):
        px = pixels(frame)
        assert any(px) and max(px) <= 15, name
        assert all(not px[y*32+x] for y in range(32) for x in range(32) if x in (0,31) or y in (0,31)), name

# Clues only name caught stages in valid, directed custom evolution families.
edges = {
    name: set(re.findall(r"\{EVO_\w+,\s*[^,}]+,\s*SPECIES_(\w+)\}", block))
    for name, block in records.items()
}
def reaches(start, goal, visited=None):
    visited = set() if visited is None else visited
    if start in visited:
        return False
    if start == goal:
        return True
    return any(reaches(n, goal, visited | {start}) for n in edges.get(start, ()))
clues = re.findall(r"\{SPECIES_(\w+), SPECIES_(\w+)\}", native.split("sParentClues[] =", 1)[1].split("};", 1)[0])
assert len(clues) == len(set(clues)) and ("RESONARCH", "STRIDUNE") in clues and ("RESONARCH", "CHITTER") in clues
assert all(parent != stage and reaches(stage, parent) for parent, stage in clues)
assert "OwnedSpecies(recipes[i].output, NULL) ? GetSpeciesName" in native
assert "if (OwnedSpecies(parent, NULL))" in native
assert "OwnedSpecies(sParentClues[i].caughtStage, NULL)" in native
assert "discovered == SPECIES_NONE ? sUnknown : GetSpeciesName(discovered)" in native
assert "FLAG_SET_CAUGHT" not in native
print(f"Fusion quality: {len(records)} distinct icon animations, {len(learnsets)} validated learnsets and spoiler-safe recipe clues.")
