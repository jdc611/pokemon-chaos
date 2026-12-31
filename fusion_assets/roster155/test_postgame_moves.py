"""Validate native movesets in the three postgame circuits and the tower."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def read(p):return (ROOT/p).read_text()
def test_postgame_moves():
    learn=read('src/data/pokemon/species_info/fusion_graphics_learnsets.h')
    def check(species, moves):
        allowed={z for arr in re.findall(r'sFusion\w*_'+species+r'\[\] = \{(.*?)\};',learn,re.S) for z in re.findall(r'MOVE_(\w+)',arr)}
        if allowed:assert len(set(moves))==4 and set(moves)<=allowed,(species,set(moves)-allowed)
    party=read('src/data/trainers_frlg.party')
    for _,b in re.findall(r'^=== (TRAINER_FUSION_(?:POSTGYM|MASTER|FINALGYM)_\w+|TRAINER_ELITE_FOUR_\w+_2|TRAINER_CHAMPION_REMATCH_\w+) ===\n(.*?)(?=^===|\Z)',party,re.M|re.S):
        for n,m in re.findall(r'^SPECIES_(\w+)(.*?)(?=^SPECIES_|\Z)',b,re.M|re.S):
            check(n,re.findall(r'^- MOVE_(\w+)',m,re.M))
    tower=read('src/trainer_tower.c')
    for n,item,ms in re.findall(r'\{SPECIES_(\w+), (ITEM_\w+), \{([^}]+)\}\}',tower):
        check(n,re.findall(r'MOVE_(\w+)',ms))
    print("Postgame gym, master, League and tower custom movesets passed native learnset checks.")
if __name__=='__main__':test_postgame_moves()
