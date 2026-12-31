"""Verify custom form learnsets and signature move accessibility."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
DATA = (ROOT / "src/data/pokemon/species_info/fusion_graphics_learnsets.h").read_text()
MOVES = (ROOT / "include/constants/moves.h").read_text()


def learn(species):
    block = re.search(rf"sFusionLearn_{species}\[\] = \{{(.*?)\}};", DATA, re.S)[1]
    rows = [(int(level), move) for level, move in re.findall(r"LEVEL_UP_MOVE\((\d+), (MOVE_\w+)\)", block)]
    assert rows == sorted(rows, key=lambda row: row[0])
    assert len({move for _, move in rows}) == len(rows)
    return rows


def teach(species):
    block = re.search(rf"sFusionTeach_{species}\[\] = \{{(.*?)\}};", DATA, re.S)[1]
    return set(re.findall(r"MOVE_\w+", block)) - {"MOVE_UNAVAILABLE"}


def test_signature_movesets():
    weather = {"MOVE_SUNNY_DAY", "MOVE_RAIN_DANCE", "MOVE_SANDSTORM", "MOVE_SNOWSCAPE", "MOVE_WEATHER_BALL"}
    nimblo = learn("NIMBLO")
    assert weather <= {m for _, m in nimblo}
    assert weather | {"MOVE_AURORA_VEIL", "MOVE_STEALTH_ROCK", "MOVE_ROCK_SLIDE", "MOVE_FLAMETHROWER", "MOVE_ICE_BEAM", "MOVE_SCALD"} <= teach("NIMBLO")
    for form in ("RAIN", "SUN", "SAND", "SNOW"):
        assert learn("NIMBLO_" + form) == nimblo
        assert teach("NIMBLO_" + form) == teach("NIMBLO")
    assert learn("TRIAVON") == learn("TRIAVON_HERO")
    assert teach("TRIAVON") == teach("TRIAVON_HERO")
    assert dict((m, l) for l, m in learn("TRIAVON"))["MOVE_U_TURN"] <= 30
    assert {"MOVE_SPIRIT_BREAK", "MOVE_PLAY_ROUGH", "MOVE_SWORDS_DANCE", "MOVE_DRAIN_PUNCH"} <= {m for _, m in learn("AUREVANT")}
    assert "MOVE_ECLIPSE_BURST" in {m for _, m in learn("OBLIVYRE")}
    assert len(teach("PRISMORPH")) >= 12
    for species in ("NIMBLO", "NIMBLO_RAIN", "NIMBLO_SUN", "NIMBLO_SAND", "NIMBLO_SNOW", "TRIAVON", "TRIAVON_HERO", "AUREVANT"):
        for move in teach(species) | {m for _, m in learn(species)}:
            assert re.search(rf"\b{move}\b", MOVES), (species, move)


if __name__ == "__main__":
    test_signature_movesets()
    battle = (ROOT / "src/battle_util.c").read_text()
    main = (ROOT / "src/battle_main.c").read_text()
    resolution = (ROOT / "src/battle_move_resolution.c").read_text()
    for flag in ("fusionWaterSpent", "fusionGuardSpent", "fusionMindsporeSpent"):
        assert flag in battle and flag + " = FALSE" in main
    assert "fusionWaterSpent = TRUE" in resolution
    assert "fusionGuardSpent = TRUE" in resolution
    assert "fusionMindsporeSpent = TRUE" in battle
    assert "RandomPercentage(RNG_EFFECT_SPORE, 30)" in battle
    assert "fusionDreamGuardSpent = FALSE" in main
    assert "FusionTryBlockStatus" in battle
    assert "FusionTryBlockStatus(effectBattler" in (ROOT / "src/battle_script_commands.c").read_text()
    assert "FusionTryBlockStatus(battler, ability)" in (ROOT / "src/battle_switch_in.c").read_text()
    stat = (ROOT / "src/battle_stat_change.c").read_text()
    assert "ABILITY_DREAMVEIL" in stat and "!st->onlyChecking" in stat
    end_turn = (ROOT / "src/battle_end_turn.c").read_text()
    assert "fusionGravityTimer--" in end_turn and "fusionDreamTimer--" in end_turn
    assert "fusionGravityTimer = 5" in battle and "fusionDreamTimer = 5" in battle
    assert "FusionTryBlockStatus(battler, ability)" in end_turn
    assert "fusionGravityTimer" in (ROOT / "src/battle_ai_switch.c").read_text()
    print("Signature move access, form consistency, entry guards and field hooks passed.")
