from pathlib import Path
import struct,sys
rom=Path(sys.argv[1]).read_bytes()
data,ptable,btable=map(int,(Path(__file__).parent/'anim_metadata.txt').read_text().split())
r=[0]*16;pc=0x08000000;z=False;c=False;vram=bytearray(76800);display=0;keys=0xffff;cycles=0
def read(addr,sz):
 if 0x08000000<=addr<0x08000000+len(rom): return int.from_bytes(rom[addr-0x08000000:addr-0x08000000+sz],'little')
 if addr==0x04000130:return keys
 if addr==0x04000006:return (cycles//1232)%228
 raise RuntimeError(hex(addr))
def write(addr,v,sz):
 global display
 if addr==0x04000000:display=v;return
 assert 0x06000000<=addr<0x06000000+76800
 i=addr-0x06000000;vram[i:i+sz]=v.to_bytes(sz,'little')
def step():
 global pc,z,c,cycles
 cycles+=3
 ins=read(pc,4);cur=pc;pc+=4;cond=ins>>28
 if cond==0 and not z or cond==1 and z or cond==2 and not c or cond==3 and c:return
 assert cond in (0,1,2,3,14)
 if (ins&0x0e000000)==0x0a000000:
  n=ins&0xffffff;n=n-(1<<24) if n&(1<<23) else n;pc=cur+8+n*4;return
 rn=(ins>>16)&15;rd=(ins>>12)&15;rm=ins&15
 if (ins&0x0ff000f0) in (0x01c000b0,0x01d000b0):
  if ins&(1<<20):r[rd]=read(r[rn],2)
  else:write(r[rn],r[rd]&65535,2)
  return
 if (ins&0x0c000000)==0x04000000:
  base=cur+8 if rn==15 else r[rn]
  off=ins&4095;pre=bool(ins&(1<<24));addr=base+off if pre else base
  if ins&(1<<20):r[rd]=read(addr,4)
  else:write(addr,r[rd],4)
  if not pre:r[rn]=base+off
  return
 op=(ins>>21)&15
 if ins&(1<<25):
  n=ins&255;rot=((ins>>8)&15)*2;b=((n>>rot)|(n<<(32-rot)))&0xffffffff if rot else n
 else:b=(r[rm]<<((ins>>7)&31))&0xffffffff
 a=r[rn]
 result={0:lambda:a&b,1:lambda:a^b,2:lambda:a-b,4:lambda:a+b,8:lambda:a&b,10:lambda:a-b,13:lambda:b}[op]()&0xffffffff
 if op not in (8,10):r[rd]=result
 if (ins&(1<<20)) or op in (8,10):
  z=result==0
  if op in (2,10):c=a>=b
def until(fn,limit=5000000):
 for i in range(limit):
  step()
  if fn():return
 raise AssertionError((r,hex(pc),cycles))
def page(p):return rom[data+p*76800:data+(p+1)*76800]
def press(mask,p):
 global keys
 keys=0xffff ^ mask
 until(lambda:r[4]==p and display==0x0403 and bytes(vram)==page(p))
 keys=0xffff
 until(lambda:r[8]==7)
def patch_expected(p,k):
 a=bytearray(page(p));ptr=struct.unpack_from('<I',rom,ptable+(p*8+k)*4)[0]-0x08000000
 for x,y,x2,y2 in [(150,24,222,90),(18,66,96,136)]:
  for y0 in range(y,y2):
   w=(x2-x)*2;j=(y0*240+x)*2
   a[j:j+w]=rom[ptr:ptr+w];ptr+=w
 return a
until(lambda:display==0x0403 and bytes(vram)==page(0))
press(2,2)
for p,mask in [(2,None),(3,1),(7,4),(6,1),(10,4),(11,1)]:
 if mask:press(mask,p)
 target=patch_expected(p,1);assert target!=page(p)
 until(lambda:r[10]==1 and bytes(vram)==target)
 print('PASS animated page',p)
press(4,3)
press(2,1)
print('PASS all six battle animations + input navigation')
