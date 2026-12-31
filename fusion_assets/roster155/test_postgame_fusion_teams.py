"""Guard the workshop integration and postgame-only roster split."""
import json, re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def read(p):return (ROOT/p).read_text()
roster=read('src/data/trainers_frlg.party')
teams=dict(re.findall(r'^=== (\w+) ===\n([\s\S]*?)(?=^===|\Z)',roster,re.M))
recipes=json.loads(read('fusion_assets/roster155/custom_recipes.json'))
custom={r['output'] for r in recipes}
assert len(custom)==len(recipes)
gym_names=('BROCK','MISTY','LT_SURGE','ERIKA','SABRINA','KOGA','BLAINE','GIOVANNI')
mega_stones = {'AERODACTYLITE', 'GYARADOSITE', 'MANECTITE', 'SCEPTILITE', 'GALLADITE', 'GENGARITE', 'SALAMENCITE', 'TYRANITARITE'}
mega_pairs = dict(zip(gym_names, ('AERODACTYL AERODACTYLITE','GYARADOS GYARADOSITE','MANECTRIC MANECTITE','SCEPTILE SCEPTILITE','GALLADE GALLADITE','GENGAR GENGARITE','SALAMENCE SALAMENCITE','TYRANITAR TYRANITARITE')))
regional = {r['species'] for r in json.loads(read('fusion_assets/roster155/custom_dex.json'))['entries']}
for gym in gym_names:
    original=teams['TRAINER_LEADER_'+gym]
    original_species=set(re.findall(r'^SPECIES_(\w+)',original,re.M))
    assert original_species and original_species <= regional and not original_species & custom
    assert not re.findall(r'@ ITEM_(\w+)',original,re.M) or not set(re.findall(r'@ ITEM_(\w+)',original,re.M)) & mega_stones
    team=teams['TRAINER_FUSION_POSTGYM_'+gym]
    assert len(re.findall(r'^SPECIES_',team,re.M))==6
    assert set(re.findall(r'^SPECIES_(\w+)',team,re.M)) & custom,gym
    assert len([item for item in re.findall(r'@ ITEM_(\w+)',team,re.M) if item in mega_stones]) == 1,gym
    species, stone = mega_pairs[gym].split()
    assert f'SPECIES_{species} @ ITEM_{stone}' in team
for leader in ('LORELEI','BRUNO','AGATHA','LANCE'):
    assert 'Double Battle: Yes' in teams['TRAINER_ELITE_FOUR_'+leader+'_2']
    assert 'Double Battle: No' in teams['TRAINER_ELITE_FOUR_'+leader]
    assert set(re.findall(r'^SPECIES_(\w+)',teams['TRAINER_ELITE_FOUR_'+leader+'_2'],re.M)) & custom
for name in ('PewterCity','CeruleanCity','VermilionCity','CeladonCity','SaffronCity','FuchsiaCity','CinnabarIsland','ViridianCity'):
    script=read(f'data/maps/{name}_Gym_Frlg/scripts.inc')
    assert re.search(r'goto_if_set FLAG_SYS_GAME_CLEAR, \w+FusionPostgame',script),name
new_species = {
    "ABYSSWING": "TRAINER_FUSION_POSTGYM_MISTY",
    "BRAMBLEBUCK": "TRAINER_FUSION_POSTGYM_ERIKA",
    "SPOREGEIST": "TRAINER_FUSION_POSTGYM_SABRINA",
    "CRYSTALSEAL": "TRAINER_ELITE_FOUR_LORELEI_2",
}
for species, party in new_species.items():
    assert {name for name, team in teams.items() if not name.startswith(("TRAINER_FUSION_MASTER_", "TRAINER_FUSION_FINALGYM_")) and re.search(rf"^SPECIES_{species} @", team, re.M)} == {party}
for species, expected in {
    "ONEIROCEAN": {"TRAINER_FUSION_POSTGYM_MISTY"},
    "DREAMFLEECE": {"TRAINER_FUSION_POSTGYM_SABRINA"},
    "GRAVITROVAR": {"TRAINER_ELITE_FOUR_LANCE_2"},
    "ETERNYX": {"TRAINER_CHAMPION_REMATCH_" + s for s in ("SQUIRTLE", "BULBASAUR", "CHARMANDER")},
}.items():
    assert {name for name, team in teams.items() if not name.startswith(("TRAINER_FUSION_MASTER_", "TRAINER_FUSION_FINALGYM_")) and re.search(rf"^SPECIES_{species} @", team, re.M)} == expected
for name, team in teams.items():
    if name.startswith("TRAINER_FUSION_MASTER_"):
        assert set(re.findall(r'^SPECIES_(\w+)',team,re.M)) & custom,name
print('First gyms use nonfused customs; all eight second gyms have one Mega and workshop fusions; second League fusions remain present.')
