#!/usr/bin/env python3
"""Source and asset checks for the exclusive starter line. Does not certify ROM execution."""
import re, struct, zlib
from pathlib import Path
root=Path(__file__).resolve().parents[2]
def read(p):return (root/p).read_text()
def png(p, expected):
    raw=p.read_bytes(); assert raw[:8]==b'\x89PNG\r\n\x1a\n'; i=8; chunks={}
    while i<len(raw):
        l=struct.unpack_from('>I',raw,i)[0]; k=raw[i+4:i+8]; data=raw[i+8:i+8+l]
        assert zlib.crc32(k+data)&0xffffffff==struct.unpack_from('>I',raw,i+8+l)[0]
        chunks[k]=chunks.get(k,b'')+data;i+=l+12
    w,h,depth,mode=struct.unpack_from('>IIBB',chunks[b'IHDR'])
    assert (w,h)==expected and depth==4 and mode==3 and len(chunks[b'PLTE'])==48 and chunks[b'tRNS'][0]==0
    return chunks[b'PLTE']
names=['lunimp','veylup','nocthar','nocthar_mega']
for name in names:
    folder=root/'graphics/pokemon/nocthar_line'/name
    assert png(folder/'front.png',(64,64))==png(folder/'back.png',(64,64))
    png(folder/'icon.png',(32,64))
    for palette in ['normal.pal','shiny.pal']:
        assert len((folder/palette).read_text().splitlines())==19
png(root/'graphics/items/icons/noctharite.png',(24,24))
s=read('src/data/pokemon/nocthar_species.inc')
for name,bst in zip(['LUNIMP','VEYLUP','NOCTHAR','NOCTHAR_MEGA'],[310,420,560,660]):
    block=s.split('[SPECIES_'+name+'] =')[1].split('\n    },')[0]
    assert sum(map(int,re.findall(r'\.base(?:HP|Attack|Defense|SpAttack|SpDefense|Speed)\s*=\s*(\d+)',block)))==bst
    assert 'MON_TYPES(TYPE_DARK, TYPE_PSYCHIC)' in block
assert 'EVO_LEVEL, 16, SPECIES_VEYLUP' in s and 'EVO_LEVEL, 36, SPECIES_NOCTHAR' in s
s=read('src/data/pokemon/nocthar_data.h')
assert 'FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_NOCTHAR_MEGA, ITEM_NOCTHARITE' in s
assert '{FORM_CHANGE_END_BATTLE, SPECIES_NOCTHAR}' in s
assert 'MOVE_PSYCHO_REND' in s
s=read('src/starter_choose.c')
assert 'starter.species = SPECIES_LUNIMP;' in s and 'gSpecialVar_0x8005 = SPECIES_LUNIMP;' in s
s=read('src/pokemon.c')
assert 'if (species == SPECIES_LUNIMP) return SPECIES_VEYLUP;' in s
assert 'if (species == SPECIES_VEYLUP) return SPECIES_NOCTHAR;' in s
assert '!(species >= SPECIES_LUNIMP && species <= SPECIES_NOCTHAR_MEGA)' in s
s=read('src/random_mon_generation.c')
assert 'if (species >= SPECIES_LUNIMP && species <= SPECIES_NOCTHAR_MEGA)' in s
s=read('data/maps/PalletTown_ProfessorOaksLab_Frlg/scripts.inc')
assert 'call_if_set FLAG_BADGE04_GET, NoctharStory_Relic' in s
t=read('data/maps/PalletTown_ProfessorOaksLab_Frlg/nocthar_story.inc')
assert 'giveitem ITEM_NOCTHARITE, 1' in t and 'setflag FLAG_NOCTHAR_RELIC' in t
print('PASS: 8 battle sprites, 4 party icons, relic icon; BSTs, learnset, starter, evolution, form, randomizer and story wiring.')
