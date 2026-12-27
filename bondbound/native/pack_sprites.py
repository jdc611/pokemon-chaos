"""Pack original approved indexed sprites without changing their artwork."""
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[1]
data=bytearray()
folders=sorted(f for f in (root/'core/assets').iterdir() if f.is_dir())
assert 4<=len(folders)<=64
for folder in folders:
 for state in ('base','mod'):
  for view in ('front','back'):
   im=Image.open(folder/f'{state}_{view}.png')
   assert im.size==(64,64) and im.mode=='P' and im.info['transparency']==0
   p=list(im.getdata()); assert max(p)<16
   data.extend(p[i]|(p[i+1]<<4) for i in range(0,4096,2))
assert len(data)==len(folders)*4*2048
(root/'native/sprites.bin').write_bytes(data)
