"""Static regression: first league is singles, second league is two 3+3 pairs."""
from pathlib import Path
import re
import json

ROOT = Path(__file__).resolve().parents[2]
party = (ROOT / "src/data/trainers_frlg.party").read_text()
teams = dict(re.findall(r"^=== (TRAINER_[A-Z0-9_]+) ===\n(.*?)(?=^=== |\Z)", party, re.M | re.S))
members = ("LORELEI", "BRUNO", "AGATHA", "LANCE")
for name in members:
    first = teams["TRAINER_ELITE_FOUR_" + name]
    second = teams["TRAINER_ELITE_FOUR_" + name + "_2"]
    assert "Double Battle: No" in first, name
    assert "Double Battle: Yes" in second, name
    assert len(re.findall(r"^SPECIES_", second, re.M)) == 3, name

for room, a, b in (("Loreleis", "LORELEI", "BRUNO"), ("Agathas", "AGATHA", "LANCE")):
    folder = ROOT / ("data/maps/PokemonLeague_" + room + "Room_Frlg")
    script = (folder / "scripts.inc").read_text()
    events = json.loads((folder / "map.json").read_text())["object_events"]
    assert "goto_if_set FLAG_SYS_GAME_CLEAR" in script
    assert "PLAYER_HAS_TWO_USABLE_MONS" in script
    assert "specialvar VAR_RESULT, IsIronmonRun" in script
    battle = next(l for l in script.splitlines() if l.strip().startswith("trainerbattle LOCALID_NONE"))
    assert "TRAINER_ELITE_FOUR_" + a + "_2" in battle
    assert "TRAINER_ELITE_FOUR_" + b + "_2" in battle
    assert battle.endswith("TRUE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE")
    assert "setflag FLAG_DEFEATED_" + a in script and "setflag FLAG_DEFEATED_" + b in script
    assert events[1]["graphics_id"] == "OBJ_EVENT_GFX_" + b
    assert events[1]["flag"] == "FLAG_TEMP_6"

for room, name in (("Brunos", "BRUNO"), ("Lances", "LANCE")):
    script = (ROOT / ("data/maps/PokemonLeague_" + room + "Room_Frlg/scripts.inc")).read_text()
    assert "trainerbattle_no_intro TRAINER_ELITE_FOUR_" + name + "_2" not in script
    assert "FusionPairAlreadyFought" in script

lobby = (ROOT / "data/maps/IndigoPlateau_PokemonCenter_1F_Frlg/scripts.inc").read_text()
assert "VAR_FUSION_POSTGAME_GYMS, 255" in lobby
for name in members:
    assert "clearflag FLAG_DEFEATED_" + name in lobby
champ = (ROOT / "data/maps/PokemonLeague_ChampionsRoom_Frlg/scripts.inc").read_text()
assert "call_if_set FLAG_SYS_GAME_CLEAR, PokemonLeague_ChampionsRoom_EventScript_Rematch" in champ
print("League format static checks passed.")

# Room layout floor and script checks are separate from live gameplay testing.
