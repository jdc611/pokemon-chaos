"""Check six engine-ready native sheets against the approved artwork masks."""
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[2]
for folder in ('001-morfex','002-ursarok','003-solraith'):
 for state in ('base','mod'):
  path=root/'graphics/chimera'/(folder[4:]+'_'+state)
  front=Image.open(path/'anim_front.png');back=Image.open(path/'back.png')
  assert front.mode==back.mode=='P' and front.size==(64,128) and back.size==(64,64)
  assert front.getpalette()==back.getpalette()
  assert front.info.get('transparency')==back.info.get('transparency')==0
  assert front.crop((0,0,64,64)).tobytes()==front.crop((0,64,64,128)).tobytes()
  pal=path.joinpath('normal.pal').read_text().splitlines()
  assert pal[:3]==['JASC-PAL','0100','16'] and len(pal)==19
  for v,a in [('front',front.crop((0,0,64,64))),('back',back)]:
   original=Image.open(root/'chimera_art/lings'/folder/'battle'/f'{state}_{v}.png').convert('RGBA')
   assert all((p[3]==0)==(i==0) for i,p in zip(a.getdata(),original.getdata()))
   assert max(a.getdata())<=15
print('PASS: all six native pairs, 16-entry palettes and exact transparency masks.')
