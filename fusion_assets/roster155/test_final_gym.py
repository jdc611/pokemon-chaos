"""Verify final mastery tier is separated from both initial and regional circuits."""
import json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def read(p): return (ROOT/p).read_text()
def test_final_gym():
    teams=json.loads(read('fusion_assets/roster155/final_gym_rosters.json'))
    parties=read('src/data/trainers_frlg.party')
    ids=read('include/constants/opponents_frlg.h')
    dex={r['species'] for r in json.loads(read('fusion_assets/roster155/custom_dex.json'))['entries']}
    for i,(key,city) in enumerate(zip(teams,['PewterCity','CeruleanCity','VermilionCity','CeladonCity','SaffronCity','FuchsiaCity','CinnabarIsland','ViridianCity'])):
        trainer='TRAINER_FUSION_FINALGYM_'+key
        assert f'#define {trainer} {655+i}\n' in ids
        block=re.search(r'^=== '+trainer+r' ===\n(.*?)(?=^===|\Z)',parties,re.M|re.S)[1]
        assert re.findall(r'^SPECIES_(\w+) @',block,re.M)==teams[key]
        assert len(set(teams[key]))==6 and set(teams[key])<=dex
        assert list(map(int,re.findall(r'^Level: (\d+)',block,re.M)))==[94,95,96,97,98,100]
        assert len(re.findall(r'^- MOVE_',block,re.M))==24
        assert ('Double Battle: Yes' in block)==(key=='KOGA')
        script=read('data/maps/'+city+'_Gym_Frlg/scripts.inc')
        assert 'special FusionFinalGymStatus' in script and 'goto_if_defeated '+trainer in script
        assert 'special FusionFinalGymWin' in script and 'trainerbattle_'+('double' if key=='KOGA' else 'single')+' '+trainer in script
        assert 'TRAINER_FUSION_POSTGYM_'+key in script
    assert '#define TRAINERS_COUNT_FRLG 663' in ids
    assert len(re.findall(r'^#define TRAINER_FUSION_MASTER_\w+ 65[0-4]$|^#define TRAINER_FUSION_MASTER_\w+ 64[7-9]$',ids,re.M))==8
    c=read('src/fusion_relics.c')
    assert 'FUSION_MASTER_CHAMPION_BIT (1u << 15)' in c
    assert 'VarGet(VAR_FUSION_POSTGAME_GYMS) != 255' in c
    assert 'FlagGet(TRAINER_FLAGS_START + trainer)' in c
    assert 'special FusionMasterChampionWin' in read('data/maps/PokemonLeague_ChampionsRoom_Frlg/scripts.inc')
    assert 'call FusionFinalOakBrief' in read('data/maps/PalletTown_ProfessorOaksLab_Frlg/scripts.inc')
    tower=read('src/trainer_tower.c')
    assert 'CURR_FLOOR.challengeType == CHALLENGE_TYPE_DOUBLE || floor < 4 ? 2 : 4' in tower
    assert 'FusionRelicAward(3)' in tower and 'VAR_FUSION_TOWER_CLEARS' in tower
    print('Final mastery circuit: eight distinct teams, stable IDs, unlock, completion flags and tower format checks pass.')
if __name__=='__main__':test_final_gym()
