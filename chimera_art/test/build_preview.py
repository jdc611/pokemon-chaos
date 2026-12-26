"""Generate original Project Chimera art test screens and a standalone ARM7TDMI GBA viewer.
Run from repository root: python3 chimera_art/test/build_preview.py
Requires Pillow. No game assets, BIOS, game code or audio are included.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import struct
from itertools import groupby
ROOT=Path(__file__).resolve().parents[1]
ASSET=ROOT/'lings/001-morfex'
OUT=ROOT/'test'
fontdir=Path('/usr/share/fonts/truetype/dejavu')
def font(size,bold=False):
 try: return ImageFont.truetype(str(fontdir/('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf')),size)
 except OSError: return ImageFont.load_default(size=size)
def txt(d,xy,s,size=9,col='#edf4fe',bold=False): d.text(xy,s,font=font(size,bold),fill=col,anchor='lt')
def rgb15(p): return (p[0]>>3)|((p[1]>>3)<<5)|((p[2]>>3)<<10)
def rle(words):
 result=[]
 for v,g in groupby(words):
  n=sum(1 for _ in g)
  while n:
   k=min(n,65535); result.extend((k,v));n-=k
 result.extend((0,0))
 return struct.pack('<%dH'%len(result),*result)
def load_sprite(f):
 im=Image.open(ASSET/'battle'/f)
 assert im.size==(64,64) and im.mode=='P' and max(im.getdata())<16 and im.info.get('transparency')==0
 return im.convert('RGBA')
master=Image.open(ASSET/'master/morfex_reference.jpg').convert('RGB')
assert master.size==(1536,1024)
# Extract only source portraits; white background stays intentional.
for mode,box in [('base',(165,10,715,390)),('mod',(160,470,707,895))]:
 portrait=master.crop(box);portrait.thumbnail((108,108),Image.Resampling.LANCZOS)
 target=Image.new('RGB',(112,112),'white');target.paste(portrait,((112-portrait.width)//2,(112-portrait.height)//2))
 target.save(ASSET/'portraits'/f'{mode}.png')
frames=[]
lings=[
 ('001-morfex','MORFEX','ENERGY BLADES',('PSYCHIC','PSYCHIC / FIGHT'),([90,85,110,75,90,50],[90,115,75,75,70,75]),('#b791fa','#57dcf2')),
 ('002-ursarok','URSAROK','OOZE ARMOR',('NORMAL','POISON / STEEL'),([95,110,85,45,75,90],[95,120,100,45,80,60]),('#9dacb9','#a9ea37')),
 ('003-solraith','SOLRAITH','DIVINE RADIANCE',('GHOST','GHOST / FAIRY'),([70,40,60,125,110,95],[70,40,60,110,140,80]),('#c8b9e9','#f4d179')),
]
for folder,name,mod_name,types,stats,colors in lings:
 ASSET=ROOT/'lings'/folder
 for fight in (False,True):
  for mod in (False,True):
   state='mod' if mod else 'base'; accent=colors[mod]
   im=Image.new('RGB',(240,160),'#172039');d=ImageDraw.Draw(im)
   d.rectangle((0,0,239,23),fill='#10182b')
   txt(d,(7,5),'CHIMERA / '+name,11,bold=True)
   txt(d,(233,7),'BATTLE' if fight else 'SUMMARY',8,accent,True) if False else None
   d.text((233,8),'BATTLE' if fight else 'SUMMARY',font=font(8,True),fill=accent,anchor='rt')
   if fight:
    d.rectangle((0,24,239,135),fill='#e2e9f1')
    d.rectangle((0,24,239,61),fill='#c4d5e6')
    d.ellipse((143,65,233,87),fill='#b3c4d1')
    d.ellipse((8,119,108,133),fill='#b3c4d1')
    im.paste(load_sprite(state+'_front.png'),(155,24),load_sprite(state+'_front.png'))
    im.paste(load_sprite(state+'_back.png'),(23,68),load_sprite(state+'_back.png'))
    d.rounded_rectangle((5,29,116,57),radius=3,fill='#28344a')
    txt(d,(10,32),name+' / FRONT',8,bold=True)
    d.rectangle((10,44,109,49),fill='#131c2d');d.rectangle((11,45,108,48),fill='#55c994')
    d.rounded_rectangle((122,103,234,131),radius=3,fill='#28344a')
    txt(d,(127,106),name+' / BACK',8,bold=True)
    d.rectangle((127,118,227,123),fill='#131c2d');d.rectangle((128,119,226,122),fill='#55c994')
    txt(d,(120,90),mod_name if mod else 'STANDARD',8,'#26334b',True)
   else:
    im.paste(Image.open(ASSET/'portraits'/f'{state}.png'),(5,24))
    d.rectangle((122,24,239,135),fill='#212c43')
    txt(d,(127,28),mod_name if mod else 'STANDARD',9,accent,True)
    txt(d,(127,41),types[mod],8,'#d8e2f0')
    vals=stats[mod]
    for i,(label,v) in enumerate(zip(('HP','ATK','DEF','SP.A','SP.D','SPD'),vals)):
     y=54+i*11
     txt(d,(127,y),label,8,'#d8e2f0',True)
     d.rectangle((157,y+2,211,y+6),fill='#121d30')
     d.rectangle((157,y+2,157+(v*54//(140 if name=="SOLRAITH" else 130)),y+6),fill=accent)
     d.text((233,y),str(v),font=font(8,True),fill='white',anchor='rt')
    txt(d,(127,124),'TOTAL 500',8,'#d8e2f0',True)
   d.rectangle((0,136,239,159),fill='#10182b')
   txt(d,(7,140),'A  MOD',9,accent,True)
   txt(d,(69,140),'B  VIEW',9,'#edf4fe',True)
   txt(d,(130,140),'SELECT LING',9,'#edf4fe',True)
   txt(d,(7,151),'START exits integrated build',7,'#a6b3c8')
   words=[rgb15(p) for p in im.getdata()]
   assert len(words)==38400
   frm=struct.pack('<38400H',*words);frames.append(frm)
   # Preview from actual RGB555 values, not source RGB888.
   rgb=[((v&31)*255//31,((v>>5)&31)*255//31,((v>>10)&31)*255//31) for v in words]
   img=Image.new('RGB',(240,160));img.putdata(rgb);img.save(OUT/f'{name.lower()}_{state}_{"battle" if fight else "summary"}.png')
# Store packed direct-color screens for the existing engine, with count/color pairs.
for index,frm in enumerate(frames):
 words=struct.unpack('<38400H',frm)
 (OUT/f'frame{index}.rle').write_bytes(rle(words))
# A tiny original ARM-mode GBA viewer uses twelve uncompressed pages.
# Minimal ARM encoder, no external toolchain.
ops=[];labels={};branches=[];literals=[]
def emit(x): ops.append(x)
def label(n): labels[n]=len(ops)
def jump(n,cond=14): branches.append((len(ops),n,cond));emit(0)
def li(r,v): literals.append((len(ops),r,v));emit(0)
def dp(op,rd,rn,imm,s=False): emit(0xe2000000|(op<<21)|(int(s)<<20)|(rn<<16)|(rd<<12)|imm)
def mov(rd,imm): dp(13,rd,0,imm)
def cmp(r,imm): dp(10,0,r,imm,True)
def andi(rd,rn,imm): dp(0,rd,rn,imm)
def eori(rd,rn,imm): dp(1,rd,rn,imm)
def tst(r,imm): dp(8,0,r,imm,True)
def strh(rd,rn): emit(0xe1c000b0|(rn<<16)|(rd<<12))
def ldrh(rd,rn): emit(0xe1d000b0|(rn<<16)|(rd<<12))
def addreg(rd,rn,rm,shift=0):emit(0xe0800000|(rn<<16)|(rd<<12)|(shift<<7)|rm)
# r4 currently selected page; r5 display control; r6 keys; r7 frame table.
li(5,0x04000000);li(6,0x04000130);li(7,'table');mov(4,0)
label('render')
li(0,0x0080);strh(0,5) # force blank
addreg(0,7,4,2);emit(0xe5900000) # ldr r0,[r0]
li(1,0x06000000);li(2,19200)
label('copy')
emit(0xe4903004);emit(0xe4813004) # 32-bit copy, post-increment
dp(2,2,2,1,True);jump('copy',1)
li(0,0x0403);strh(0,5)
label('release');ldrh(0,6);andi(0,0,7);cmp(0,7);jump('release',1)
label('press');ldrh(0,6);andi(0,0,7);cmp(0,7);jump('press',0)
tst(0,1);jump('button_b',1);eori(4,4,1);jump('render')
label('button_b');tst(0,2);jump('button_select',1);eori(4,4,2);jump('render')
label('button_select');dp(4,4,4,4);tst(4,8);jump('render',0);tst(4,4);jump('render',0);dp(2,4,4,12);jump('render')
# literal pool follows code; then pointer table and page data
code_offset=0xc0
poolpos=len(ops)
tablepos=code_offset+4*(len(ops)+len(literals))
framepos=tablepos+4*len(frames)
for i,n,cond in branches: ops[i]=(cond<<28)|0x0a000000|((labels[n]-i-2)&0xffffff)
for j,(i,r,v) in enumerate(literals):
 offset=(poolpos+j-i-2)*4
 assert 0<=offset<4096
 ops[i]=0xe59f0000|(r<<12)|offset
 ops.append(0x08000000+tablepos if v=='table' else v)
rom=bytearray(code_offset)
struct.pack_into('<I',rom,0,0xea00002e) # branch to offset 0xc0
# Logo bytes intentionally omitted: standalone emulator test, no Nintendo BIOS/logo assets.
rom[0xa0:0xac]=b'CHIMERA TEST'
rom[0xac:0xb0]=b'CMRE';rom[0xb0:0xb2]=b'00';rom[0xb2]=0x96
rom[0xbd]=(-sum(rom[0xa0:0xbd])-0x19)&255
rom+=struct.pack('<%dI'%len(ops),*ops)
assert len(rom)==tablepos
rom+=struct.pack('<%dI'%len(frames),*[0x08000000+framepos+i*76800 for i in range(len(frames))])
rom+=b''.join(frames)
(OUT/'Project_Chimera_Ling_Test_003.gba').write_bytes(rom)
assert (sum(rom[0xa0:0xbe])+0x19)%256==0
# Test each packed frame reconstructs exact original pixels.
for i,frm in enumerate(frames):
 data=struct.unpack('<%dH'%((OUT/f'frame{i}.rle').stat().st_size//2),(OUT/f'frame{i}.rle').read_bytes())
 reconstructed=[]
 for n,v in zip(data[::2],data[1::2]): reconstructed.extend([v]*n)
 assert struct.pack('<38400H',*reconstructed)==frm
print('Built',len(rom),'bytes; twelve RGB555 screens verified.')

