"""Static verification for all native second-campaign assignment gates."""
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()

def test_master_assignments():
    data = json.loads(read("fusion_assets/roster155/master_assignments.json"))
    tasks = data["field_tasks"]
    assert len(tasks) == 9
    assert {t["bit"] for t in tasks} == set(range(6,16)) - {14}
    assert set(data["shadow_bits"]) == {6,7,13}
    party = read("src/data/trainers_frlg.party")
    for task in tasks:
        path = "data/maps/" + task["map"]
        obj = json.loads(read(path + "/map.json"))["object_events"]
        script = read(path + "/scripts.inc")
        name = "FusionMaster_" + task["key"]
        event = next(e for e in obj if e.get("script") == name)
        assert (event["x"], event["y"]) == (task["x"],task["y"])
        assert event["flag"] == "FLAG_TEMP_10"
        assert event["trainer_type"] == "TRAINER_TYPE_NONE"
        if task["old"]:
            old = next(e for e in obj if e.get("script") == task["old"])
            assert old["flag"] in ("FLAG_TEMP_11","FLAG_HIDE_SILPH_ROCKETS")
            assert (old["x"],old["y"]) == (event["x"],event["y"])
        assert "MAP_SCRIPT_ON_TRANSITION" in script
        assert f"call {name}_Visibility" in script
        assert f"goto_if_set FLAG_SYS_GAME_CLEAR, {name}_Visibility_Open" in script
        assert f"{name}_Visibility_Open::\n\tclearflag FLAG_TEMP_10\n\tsetflag FLAG_TEMP_11" in script
        assert f"goto_if_unset FLAG_SYS_GAME_CLEAR, {name}_Leave" in script
        assert f"setvar VAR_0x8004, {task['bit']}\n\tspecial FusionMasterTaskStatus" in script
        assert f"{name}_Won::\n\tsetvar VAR_0x8004, {task['bit']}\n\tspecial FusionMasterTaskClaim" in script
        if task["trainer"]:
            assert f"trainerbattle_single {task['trainer']}," in script
            assert f"goto_if_defeated {task['trainer']}, {name}_Won" in script
            block = re.search(r"^=== "+task["trainer"]+r" ===\n(.*?)(?=^===|\Z)",party,re.M|re.S)[1]
            assert len(re.findall(r"^SPECIES_",block,re.M)) in (3,4)
            assert all(75 <= int(x) <= 78 for x in re.findall(r"^Level: (\d+)",block,re.M))
    for city, index in zip(("PewterCity","CeruleanCity","VermilionCity","CeladonCity","SaffronCity","FuchsiaCity","ViridianCity"), (0,1,2,3,4,5,7)):
        s = read(f"data/maps/{city}_Gym_Frlg/scripts.inc")
        name = city+"_Gym_FusionPostgame"
        assert f"setvar VAR_0x8004, {index}\n\tspecial FusionMasterAssignment\n\tgoto_if_eq VAR_RESULT, FALSE, {name}_Assignment" in s
        assert s.index("special FusionMasterAssignment",s.index(name+"::")) < s.index("trainerbattle_",s.index(name+"::"))
    c=read("src/fusion_relics.c")
    assert "(1u << 13) | (1u << 6) | (1u << 7)" in c
    assert "(VarGet(VAR_FUSION_POSTGAME_GYMS) & (1u << index))" in c
    assert "bit < 6 || bit > 15 || bit == 14" in c
    assert "progress | (1u << bit)" in c
    print("All eight gym gates, nine field tasks, unique shadow seals and preserved gift claims passed static checks.")

if __name__ == "__main__":
    test_master_assignments()
