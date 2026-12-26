"""Original Project Chimera Mode 3 animated art viewer.
Input: previous standalone 12-screen viewer, original indexed sprites.
No external game code or data. Native 240x160 GBA; partial VBlank writes.
"""
from pathlib import Path
from PIL import Image,ImageDraw
import struct, math, sys
old=Path(sys.argv[1]).read_bytes()
assets=Path(sys.argv[2])
output=Path(sys.argv[3])
frames=[old[-921600+i*76800:len(old)-921600+(i+1)*76800] for i in range(12)]
assert all(len(f)==76800 for f in frames)
def rgb15(p): return (p[0]>>3)|((p[1]>>3)<<5)|((p[2]>>3)<<10)
def rgb(p): return tuple((p>>s&31)*8 for s in (0,5,10))
def pack(im):return struct.pack('<%dH'%(im.width*im.height),*(rgb15(p) for p in im.getdata()))
def unpack(frame):
 im=Image.new('RGB',(240,160));im.putdata([rgb(w) for w in struct.unpack('<38400H',frame)]);return im
# Two aligned patch rectangles. Their bounds exclude labels and HUD.
rects=[(150,24,222,90),(18,66,96,136)]
patches=[]
for page,frame in enumerate(frames):
 if not page&2: patches.extend([None]*8);continue
 species=page//4;state='mod' if page&1 else 'base'
 folder=assets/('001-morfex','002-ursarok','003-solraith')[species]/'battle'
 sprites=[Image.open(folder/f'{state}_{view}.png').convert('RGBA') for view in ('front','back')]
 original=unpack(frame)
 bg=original.copy();d=ImageDraw.Draw(bg)
 # restore underlying exact original background including arenas
 d.rectangle((0,24,239,135),fill='#e2e9f1')
 d.rectangle((0,24,239,61),fill='#c4d5e6')
 d.ellipse((143,65,233,87),fill='#b3c4d1')
 d.ellipse((8,119,108,133),fill='#b3c4d1')
 for k in range(8):
  # Neutral pose is exactly original.
  if k==0:
   patches.append(b''.join(pack(original.crop(r)) for r in rects));continue
  canvas=bg.copy()
  for sp,(x,y) in zip(sprites,[(155,24),(23,68)]):
   # Full-size canvas and bottom anchored silhouettes; no art repaint.
   dy=0;dx=0;stretch=0
   if species==0:
    stretch=[0,-1,-1,0,1,1,0,0][k]
   elif species==1:
    stretch=[0,0,-1,-2,-2,-1,0,0][k]
   else:
    dy=[0,1,2,3,2,1,0,0][k];dx=[0,0,1,1,0,-1,-1,0][k]
   px=sp.copy()
   # Palette-only luminance changes, confined to actual energy colors.
   glow=[0,5,12,21,25,18,10,3][k]
   data=[]
   for r,g,b,a in px.getdata():
    active=(species==0 and (g>r*1.25 and b>r*1.3) or species==1 and (g>r*1.25 and g>b*1.4) or species==2 and page&1 and r>g and g>b*1.25)
    if active: r=min(255,r+glow//2);g=min(255,g+glow);b=min(255,b+glow//2)
    data.append((r,g,b,a))
   px.putdata(data)
   if stretch:px=px.resize((64,64+stretch),Image.Resampling.NEAREST)
   canvas.paste(px,(x+dx,y+dy-stretch),px)
  # Lower front/back patches never erase UI.
  patches.append(b''.join(pack(canvas.crop(r)) for r in rects))
assert len(patches)==96
# ARM7TDMI assembler. Register state: r4 page; r5 display; r6 keys; r7 base table;
# r8 last key state; r9 delay; r10 phase; r11 VCOUNT; r12 patch table.
ops=[]; labels={}; branches=[]; literals=[]
def emit(x):ops.append(x)
def label(n):labels[n]=len(ops)
def jump(n,cond=14,link=False):branches.append((len(ops),n,cond,link));emit(0)
def li(r,v):literals.append((len(ops),r,v));emit(0)
def dp(op,rd,rn,imm,s=False):emit(0xe2000000|(op<<21)|(int(s)<<20)|(rn<<16)|(rd<<12)|imm)
def reg(op,rd,rn,rm,shift=0,s=False):emit(0xe0000000|(op<<21)|(int(s)<<20)|(rn<<16)|(rd<<12)|(shift<<7)|rm)
def mov(rd,imm):dp(13,rd,0,imm)
def cmp(r,imm):dp(10,0,r,imm,True)
def tst(r,imm):dp(8,0,r,imm,True)
def strh(rd,rn):emit(0xe1c000b0|(rn<<16)|(rd<<12))
def ldrh(rd,rn):emit(0xe1d000b0|(rn<<16)|(rd<<12))
def ldr(rd,rn):emit(0xe5900000|(rn<<16)|(rd<<12))
def addreg(rd,rn,rm,shift=0):reg(4,rd,rn,rm,shift)
li(5,0x04000000);li(6,0x04000130);li(7,'base_table');li(11,0x04000006);li(12,'patch_table');mov(4,0);mov(8,7)
label('render')
li(0,0x0080);strh(0,5)
addreg(0,7,4,2);ldr(0,0);li(1,0x06000000);li(2,19200)
label('copy');emit(0xe4903004);emit(0xe4813004);dp(2,2,2,1,True);jump('copy',1)
li(0,0x0403);strh(0,5);mov(9,0);mov(10,0)
# Once per vertical blank.
label('wait_visible');ldrh(0,11);cmp(0,160);jump('wait_visible',2)
label('wait_blank');ldrh(0,11);cmp(0,160);jump('wait_blank',3)
ldrh(0,6);dp(0,0,0,7);reg(10,0,8,0,s=True);jump('anim',0)
reg(13,8,0,0);cmp(0,7);jump('anim',0)
tst(0,1);jump('button_b',1);dp(1,4,4,1);jump('render')
label('button_b');tst(0,2);jump('button_select',1);dp(1,4,4,2);jump('render')
label('button_select');dp(4,4,4,4);tst(4,8);jump('render',0);tst(4,4);jump('render',0);dp(2,4,4,12);jump('render')
label('anim');tst(4,2);jump('wait_visible',0);dp(4,9,9,1);cmp(9,8);jump('wait_visible',1)
mov(9,0);dp(4,10,10,1);dp(0,10,10,7)
# page*8 + phase then pointer
reg(13,0,0,4,3);addreg(0,0,10);addreg(0,12,0,2);ldr(0,0)
# copy each row of patch data; no stack required.
for j,(x,y,x2,y2) in enumerate(rects):
 w=x2-x;h=y2-y;li(1,0x06000000+(y*240+x)*2);mov(2,h)
 label('row'+str(j));mov(14,w//2)
 label('pix'+str(j));emit(0xe4903004);emit(0xe4813004);dp(2,14,14,1,True);jump('pix'+str(j),1)
 li(3,(240-w)*2);addreg(1,1,3);dp(2,2,2,1,True);jump('row'+str(j),1)
jump('wait_visible')
off=0xc0;pool=len(ops);base_table=off+4*(len(ops)+len(literals));patch_table=base_table+48;data=patch_table+384
for i,n,c,l in branches:ops[i]=(c<<28)|0x0a000000|(int(l)<<24)|((labels[n]-i-2)&0xffffff)
for j,(i,r,v) in enumerate(literals):
 delta=(pool+j-i-2)*4;assert 0<=delta<4096
 ops[i]=0xe59f0000|(r<<12)|delta
 ops.append(0x08000000+({'base_table':base_table,'patch_table':patch_table}[v]) if isinstance(v,str) else v)
rom=bytearray(off);struct.pack_into('<I',rom,0,0xea00002e)
rom[0xa0:0xac]=b'CHIMERA ANIM';rom[0xac:0xb0]=b'CMA4';rom[0xb0:0xb2]=b'00';rom[0xb2]=0x96;rom[0xbd]=(-sum(rom[0xa0:0xbd])-0x19)&255
rom+=struct.pack('<%dI'%len(ops),*ops);assert len(rom)==base_table
rom+=struct.pack('<12I',*[0x08000000+data+i*76800 for i in range(12)])
pos=data+12*76800;ptr=[]
for p in patches:
 ptr.append(0 if p is None else 0x08000000+pos)
 if p is not None:pos+=len(p)
rom+=struct.pack('<96I',*ptr);assert len(rom)==data
rom+=b''.join(frames)+b''.join(p for p in patches if p is not None)
output.write_bytes(rom)
print(f'{len(rom)} bytes; 12 original pages, 48 animation patches.')
# Test neutral images and patch bounds.
for i in range(12):
 assert rom[data+i*76800:data+(i+1)*76800]==frames[i]
 if i&2:assert all(len(patches[i*8+k])==2*sum((r[2]-r[0])*(r[3]-r[1]) for r in rects) for k in range(8))
# Host test artifacts used by a machine-code harness.
(Path(__file__).parent/'anim_metadata.txt').write_text(f'{data} {patch_table} {base_table}')
