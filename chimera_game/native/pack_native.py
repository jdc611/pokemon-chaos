"""Pack approved original sprites into the native engine's indexed asset convention.
Front/back must share one hardware palette. Preserve approved source PNGs unchanged.
"""
from pathlib import Path
from PIL import Image
from collections import Counter
import math,sys,json
source=Path(sys.argv[1]); dest=Path(sys.argv[2])
def quant(p):return tuple((int(x)>>3)*8 for x in p[:3])
def dist(a,b):return sum((a[i]-b[i])**2 for i in range(3))
report=[]
for folder in ('001-morfex','002-ursarok','003-solraith'):
 for state in ('base','mod'):
  name=folder[4:]+'_'+state;out=dest/name;out.mkdir(parents=True,exist_ok=True)
  source_images=[Image.open(source/folder/'battle'/f'{state}_{v}.png') for v in ('front','back')]
  counts=Counter(quant(p) for im in source_images for p in im.convert('RGBA').getdata() if p[3])
  if len(counts)<=15:colors=list(counts)
  else:
   # RGB555-weighted palette, initialized with Pillow median-cut, then tuned by nearest RGB distance.
   im=Image.new('RGB',(sum(counts.values()),1));im.putdata([c for c,n in counts.items() for _ in range(n)])
   q=im.quantize(colors=15,method=Image.Quantize.MEDIANCUT)
   colors=[quant(q.getpalette()[i*3:i*3+3]) for i in range(15)]
   for _ in range(8):
    groups=[[] for c in colors]
    for c,n in counts.items():groups[min(range(len(colors)),key=lambda j:dist(c,colors[j]))].append((c,n))
    colors=[tuple(min(248,round(sum(c[ch]*n for c,n in group)/sum(n for _,n in group)/8)*8) for ch in range(3)) if group else colors[i] for i,group in enumerate(groups)]
  # Use transparent magenta index 0, regardless of opaque black usage.
  palette=[(248,0,248)]+colors
  while len(palette)<16:palette.append((0,0,0))
  (out/'normal.pal').write_text('JASC-PAL\n0100\n16\n'+'\n'.join(' '.join(str(v) for v in c) for c in palette)+'\n')
  rms=[]
  for v,src in zip(('front','back'),source_images):
   im=Image.new('P',(64,64));im.putpalette([v for c in palette for v in c])
   pixels=list(src.convert('RGBA').getdata());indices=[0 if not p[3] else 1+min(range(len(colors)),key=lambda i:dist(quant(p),colors[i])) for p in pixels];im.putdata(indices);im.info['transparency']=0
   assert all((i==0)==(p[3]==0) for i,p in zip(indices,pixels))
   rms.append(round(math.sqrt(sum(dist(quant(p),palette[i]) for p,i in zip(pixels,indices) if i)/max(1,3*sum(i!=0 for i in indices))),2))
   if v=='front':
    sheet=Image.new('P',(64,128));sheet.putpalette(im.getpalette());sheet.paste(im,(0,0));sheet.paste(im,(0,64));sheet.info['transparency']=0;sheet.save(out/'anim_front.png',bits=4)
    icon=im.resize((32,32),Image.Resampling.NEAREST);sheet=Image.new('P',(32,64));sheet.putpalette(im.getpalette());sheet.paste(icon,(0,0));sheet.paste(icon,(0,32));sheet.info['transparency']=0;sheet.save(out/'icon.png',bits=4)
   else:im.save(out/'back.png',bits=4)
  report.append({'variant':name,'unique_source_rgb555':len(counts),'rgb_channel_rmse':rms})
print(json.dumps(report,indent=2))
