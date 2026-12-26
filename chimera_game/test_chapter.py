"""Instruction-level test of the emitted ARM ROM, including actual framebuffer writes."""
import struct,json,sys
from pathlib import Path
rom=Path(sys.argv[1]).read_bytes();meta=json.loads((Path(__file__).parent/'chapter_meta.json').read_text());V=meta['vars'];labels=meta['labels']
class CPU:
 def __init__(self):
  self.r=[0]*16;self.pc=0x08000000;self.z=False;self.c=False;self.mem=bytearray(256);self.vram=bytearray(76800);self.disp=0;self.keys=65535
 def read(self,a,n):
  if 0x08000000<=a<0x08000000+len(rom):return int.from_bytes(rom[a-0x08000000:a-0x08000000+n],'little')
  if a==0x04000130:return self.keys
  if 0x02000000<=a<0x02000100:return int.from_bytes(self.mem[a-0x02000000:a-0x02000000+n],'little')
  raise ValueError(hex(a))
 def write(self,a,v,n):
  v=v&((1<<(n*8))-1)
  if a==0x04000000:self.disp=v;return
  if 0x02000000<=a<0x02000100:self.mem[a-0x02000000:a-0x02000000+n]=v.to_bytes(n,'little');return
  assert 0x06000000<=a<=0x06000000+76800-n,(hex(a),n)
  assert n!=4 or a%4==0,hex(a)
  self.vram[a-0x06000000:a-0x06000000+n]=v.to_bytes(n,'little')
 def step(self):
  r=self.r;cur=self.pc;ins=self.read(cur,4);self.pc+=4;cond=ins>>28;z=self.z;c=self.c
  if not {0:z,1:not z,2:c,3:not c,8:c and not z,9:not c or z,14:True}[cond]:return
  if (ins&0x0ffffff0)==0x012fff10:self.pc=r[ins&15]&~1;return
  if (ins&0x0e000000)==0x0a000000:
   n=ins&0xffffff;n=n-(1<<24) if n&(1<<23) else n
   if ins&(1<<24):r[14]=cur+4
   self.pc=cur+8+n*4;return
  rn=(ins>>16)&15;rd=(ins>>12)&15;rm=ins&15
  if (ins&0x0ff000f0) in (0x01c000b0,0x01d000b0):
   if ins&(1<<20):r[rd]=self.read(r[rn],2)
   else:self.write(r[rn],r[rd],2)
   return
  if (ins&0x0c000000)==0x04000000:
   base=cur+8 if rn==15 else r[rn];off=ins&4095;pre=bool(ins&(1<<24));addr=base+off if pre else base
   if ins&(1<<20):r[rd]=self.read(addr,4)
   else:self.write(addr,r[rd],4)
   if not pre:r[rn]=base+off
   return
  op=(ins>>21)&15
  if ins&(1<<25):
   n=ins&255;rot=((ins>>8)&15)*2;b=((n>>rot)|(n<<(32-rot)))&0xffffffff if rot else n
  else:
   sh=(ins>>7)&31;typ=(ins>>5)&3
   b=(r[rm]<<sh)&0xffffffff if typ==0 else r[rm]>>sh if typ==1 else None
   assert b is not None
  a=r[rn]
  if op==0:result=a&b
  elif op==1:result=a^b
  elif op==2 or op==10:result=a-b
  elif op==4:result=a+b
  elif op==8:result=a&b
  elif op==13:result=b
  else:raise ValueError(hex(ins))
  if op not in (8,10):r[rd]=result&0xffffffff
  if ins&(1<<20) or op in (8,10):
   self.z=(result&0xffffffff)==0
   if op in (2,10):self.c=a>=b
 def until(self,fn,limit=250000):
  for i in range(limit):
   self.step()
   if fn():return
  raise AssertionError((hex(self.pc),self.r,self.get('phase')))
 def get(self,k):return self.read(0x02000000+V[k],4)
 def at(self,label):return self.pc==0x08000000+labels[label]
 def wait(self):self.until(lambda:self.at('press'))
 def press(self,k,delay=0):
  assert self.at('press')
  for i in range(delay):self.step()
  self.keys=65535^k
  self.until(lambda:self.at('release'))
  self.keys=65535
  self.wait()
 def phase(self,p):assert self.get('phase')==p,(self.get('phase'),p)
for i in range(3):
 c=CPU();c.wait();c.phase(0);c.press(1);c.phase(1)
 for j in range(i):c.press(16)
 assert c.get('ling')==i
 c.press(1,19+13*i);c.phase(2);assert c.get('count')==2
 print('starter',i,'unlock',c.get('unlock'),'HP',c.get('maxhp'))
 c.press(2);c.phase(7);c.press(1);assert c.get('mod')==0;c.press(2);c.phase(2)
 for trial in range(3):
  if trial>=c.get('unlock') and not c.get('mod'):c.press(4);assert c.get('mod')==1
  c.press(1);c.phase(3)
  # choose strongest damage among moves, using true selected species damage
  choices=[c.get('m'+str(j)) for j in range(c.get('count'))]
  damages=[meta['damage'][(i*2+c.get('mod'))*16+m] for m in choices]
  best=max(range(len(choices)),key=lambda j:damages[j])
  for k in range(best):c.press(16)
  for turn in range(10):
   c.press(1)
   if c.get('phase')!=3:break
  assert c.get('phase')==(5 if trial==2 else 4),(i,trial,c.get('phase'),c.get('hp'),c.get('enemy'))
  assert c.get('wins')==trial+1
  if trial<2:
   a,b=c.get('offer0'),c.get('offer1');assert a!=b and a not in choices and b not in choices,(a,b,choices)
   c.press(16);c.press(1);c.phase(2);assert c.get('count')==trial+3
   assert c.get('m'+str(trial+2))==b
  print(' PASS trial',trial+1, 'moves',choices)
 c.press(1);c.phase(0)
print('All three starter paths, mod toggles, summary, move offers, three wins and restart passed.')
