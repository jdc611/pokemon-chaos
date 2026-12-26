"""Original GBA chapter prototype. Python+Pillow; no external game engine, game assets or music."""
import json,struct,sys
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
D=Path(__file__).parent
cat=json.loads((D/'catalog.json').read_text());partners=cat['partners'];moves=cat['moves']
asset=Path(sys.argv[1]);old=Path(sys.argv[2]).read_bytes();out=Path(sys.argv[3])
fonts=Path('/usr/share/fonts/truetype/dejavu')
def font(s,b=False): return ImageFont.truetype(str(fonts/('DejaVuSans-Bold.ttf' if b else 'DejaVuSans.ttf')),s)
def txt(d,x,y,t,s=9,col='#e5eff7',b=False):d.text((x,y),t,font=font(s,b),fill=col,anchor='lt')
def box(d,x,y,w,h,c='#24324a'):d.rectangle((x,y,x+w-1,y+h-1),fill=c)
def rgb15(p):return p[0]//8|(p[1]//8)<<5|(p[2]//8)<<10
def pack(im):return struct.pack('<%dH'%(im.width*im.height),*(rgb15(p) for p in im.getdata()))
def screen(title,sub=''):
 im=Image.new('RGB',(240,160),'#111a28');d=ImageDraw.Draw(im)
 box(d,0,0,240,24,'#23374b');txt(d,7,5,title,11,b=True)
 if sub:txt(d,7,27,sub,8,'#86cbca')
 return im,d
def para(d,lines,x=10,y=42,step=13):
 for t in lines:txt(d,x,y,t,9);y+=step
def footer(d,t):box(d,0,141,240,19,'#263b50');txt(d,7,146,t,8,'#acf0dd',True)
def sprite(i,mod,view):return Image.open(asset/(['001-morfex','002-ursarok','003-solraith'][i])/'battle'/((('mod' if mod else 'base')+'_'+view+'.png'))).convert('RGBA')
pages=[]
im,d=screen('PROJECT CHIMERA','ASTERREACH / GREYWAKE OUTPOST')
para(d,['Keeper Maelin Voss:','The old stations have gone quiet.','Our scouts need a Warden who','can reach the eastern relay.','Choose a Ling. One bond.','Make it yours.'],y=43)
footer(d,'A  BEGIN FIELD LICENSING');pages.append(pack(im))
for i,p in enumerate(partners):
 im,d=screen('CHOOSE YOUR PARTNER','Your bond is permanent for this run.')
 sp=sprite(i,0,'front');im.paste(sp,(10,47),sp)
 txt(d,84,44,p['name'].upper(),13,'#f4d38c',True);txt(d,84,61,' / '.join(p['standard_types']),9)
 txt(d,84,76,'Signature modification:',8,'#9db4c9');txt(d,84,87,p['mod'],9,'#86dbd3',True)
 txt(d,84,104,['Balanced defender','Physical bruiser','Spectral specialist'][i],8)
 txt(d,12,122,'<   '+str(i+1)+' / 3   >',9,'#c8e5f4')
 footer(d,'LEFT / RIGHT  Browse     A  Bond');pages.append(pack(im))
names=['Renn Calder','Nia Sable','Keeper Voss'];foes=['LING 004 / PLACEHOLDER','LING 005 / PLACEHOLDER','LING 006 / PLACEHOLDER'];zones=['Greywake Yard','Glassfen Crossing','East Relay']
for i in range(3):
 im,d=screen('ASTERREACH / FIELD TRAIL',f'Next: {zones[i]}')
 # Original schematic overhead trail with three outposts.
 box(d,6,41,228,74,'#263f42')
 for y in range(44,113,9):
  for x in range(11,230,12):
   if ((x*13+y*7)%19)<5:d.rectangle((x,y,x+2,y+3),fill='#42605b')
 d.line([(31,91),(76,62),(119,91),(173,60),(206,78)],fill='#889582',width=4)
 for k,(x,y) in enumerate([(31,91),(119,91),(206,78)]):
  d.rectangle((x-9,y-9,x+9,y+9),fill='#203548',outline='#d7d49e')
  d.rectangle((x-6,y-5,x+6,y+6),fill=['#6e95ac','#9aa66b','#ad8465'][k])
  if k==i:d.ellipse((x-4,y-4,x+4,y+4),fill='#ffdf8d')
  elif k<i:d.line((x-4,y,x-1,y+4,x+5,y-5),fill='#9df2bb',width=2)
 txt(d,10,120,names[i]+'  /  Trial '+str(i+1),9,'#dce9e8',True)
 footer(d,'A  Trial    B  Partner    SELECT  Mod');pages.append(pack(im))
# battle pages start 7, page = 7 + trial*6+species*2+mod
for j in range(3):
 for i,p in enumerate(partners):
  for m in range(2):
   im,d=screen('FIELD TRIAL / '+str(j+1),names[j])
   box(d,0,37,240,76,'#a5bac6');box(d,0,72,240,41,'#d0dbdf')
   d.ellipse((145,77,229,95),fill='#8195a0');d.ellipse((9,97,95,110),fill='#a5b8bd')
   # Intentionally generic field hologram placeholder, to be replaced with approved new Ling.
   c=['#54667a','#596c5a','#6a586b'][j]
   d.polygon([(172,82),(161,65),(165,46),(178,40),(187,50),(204,40),(217,53),(217,72),(209,83)],fill=c,outline='#293b49')
   d.rectangle((175,61,179,64),fill='#f3d48e');d.rectangle((200,61,204,64),fill='#f3d48e')
   sp=sprite(i,m,'back');im.paste(sp,(20,47),sp)
   box(d,5,38,108,27,'#273a4c');txt(d,9,41,foes[j],6,'#f0f0de',True)
   box(d,9,51,100,5,'#0d1725')
   box(d,121,91,114,21,'#273a4c');txt(d,125,92,p['name'].upper()+('+' if m else ''),8,b=True)
   box(d,125,104,100,5,'#0d1725')
   box(d,0,114,240,46,'#142335');txt(d,7,116,'CHOOSE MOVE   /   A confirm   B retreat',7,'#b5d9d9')
   for x,y in [(7,128),(126,128),(7,144),(126,144)]:box(d,x,y,107,14,'#24374b')
   pages.append(pack(im))
offer_page=len(pages)
im,d=screen('RESONANCE LEARNED','Choose ONE move. The other is lost.')
para(d,['Your partner has gained a level.','These are the two discovered moves.'],y=48)
box(d,10,82,220,18,'#253b4b');box(d,10,103,220,18,'#253b4b')
footer(d,'LEFT / RIGHT   Select      A   Learn');pages.append(pack(im))
end_page=len(pages);im,d=screen('CHAPTER ONE COMPLETE','EAST RELAY')
para(d,['Voss: The relay is active again.','But the signal was not a fault.','Something out there is answering.','','Field license awarded.','Your journey will continue.'],y=45)
footer(d,'A  Return to title');pages.append(pack(im))
lose_page=len(pages);im,d=screen('TRIAL INTERRUPTED','Your Ling is safe.')
para(d,['A field medic recalls your partner.','There is no penalty in this test.','Regroup at the trail and try again.'],y=54)
footer(d,'A  Return to trail');pages.append(pack(im))
summary_start=len(pages)
for i in range(3):
 for m in range(2):
  page=i*4+m;raw=old[-921600+page*76800:len(old)-921600+(page+1)*76800]
  im=Image.new('RGB',(240,160));im.putdata([tuple((v>>k&31)*8 for k in (0,5,10)) for v in struct.unpack('<38400H',raw)]);d=ImageDraw.Draw(im)
  box(d,0,136,240,24,'#10182b');txt(d,7,145,'A  MOD   B  TRAIL',8,'#edf4fe',True);pages.append(pack(im))
# Each name strip 96x10 pixels; two smaller dynamic info strips, fixed dimensions.
strips=[]
for m in moves:
 im=Image.new('RGB',(96,10),'#24374b');d=ImageDraw.Draw(im);txt(d,1,0,m['name']+'  '+str(m['power']),8,'#f8e4a9' if m['tier']=='epic' else '#edf4fe');strips.append(pack(im))
# additional labels 96x10 in same strip palette
for t in ['MOD LOCKED','MOD AVAILABLE','MOD EQUIPPED','NEXT MOVE LV 2','NEXT MOVE LV 3','NEXT MOVE --']:
 im=Image.new('RGB',(96,10),'#24374b');d=ImageDraw.Draw(im);txt(d,1,0,t,8,'#a9e3dc',True);strips.append(pack(im))
# Compile ARM instructions. r9=RAM, r7=page table, r6=keys, r10=timing entropy, r11=display
ops=[];labels={};branches=[];lits=[]
def emit(i):ops.append(i)
def label(n):assert n not in labels,n;labels[n]=len(ops)
def j(n,c=14,link=False):branches.append((len(ops),n,c,link));emit(0)
def li(r,v):lits.append((len(ops),r,v));emit(0)
def dp(op,rd,rn,imm,s=False,c=14):assert imm<256;emit((c<<28)|0x02000000|(op<<21)|(int(s)<<20)|(rn<<16)|(rd<<12)|imm)
def reg(op,rd,rn,rm,shift=0,typ=0,s=False,c=14):emit((c<<28)|(op<<21)|(int(s)<<20)|(rn<<16)|(rd<<12)|(shift<<7)|(typ<<5)|rm)
def mov(r,v,c=14):dp(13,r,0,v,c=c)
def mv(r,s,c=14):reg(13,r,0,s,c=c)
def cmp(r,v):dp(10,0,r,v,True)
def cmpr(r,s):reg(10,0,r,s,s=True)
def add(r,a,v):dp(4,r,a,v)
def sub(r,a,v,s=False):dp(2,r,a,v,s)
def ar(r,a,b,shift=0):reg(4,r,a,b,shift)
def andi(r,a,v):dp(0,r,a,v)
def tst(r,v):dp(8,0,r,v,True)
def ldr(r,base,off=0):emit(0xe5900000|(base<<16)|(r<<12)|off)
def strr(r,base,off=0):emit(0xe5800000|(base<<16)|(r<<12)|off)
def ldrh(r,base):emit(0xe1d000b0|(base<<16)|(r<<12))
def strh(r,base):emit(0xe1c000b0|(base<<16)|(r<<12))
def ld(r,name):ldr(r,9,V[name])
def st(r,name):strr(r,9,V[name])
def setv(n,v):mov(0,v);st(0,n)
def ret():emit(0xe12fff1e) # bx lr
def bl(n):j(n,link=True)
vars=['phase','ling','mod','wins','unlock','hp','enemy','cursor','count','offer0','offer1','maxhp','jitter','seed','m0','m1','m2','m3']
V={n:i*4 for i,n in enumerate(vars)}
li(9,0x02000000);li(6,0x04000130);li(7,'pages');li(11,0x04000000);mov(10,0)
label('reset');mov(0,0)
for n in vars:st(0,n)
j('render')
# select page for current scene
label('render');ld(0,'phase');cmp(0,0);j('render_page',0);cmp(0,1);j('show_starter',0);cmp(0,2);j('show_hub',0);cmp(0,3);j('show_battle',0);cmp(0,4);j('show_offer',0);cmp(0,5);j('show_end',0);cmp(0,6);j('show_lose',0)
ld(0,'ling');reg(13,0,0,0,1);ld(1,'mod');ar(0,0,1);add(0,0,summary_start);j('render_page')
label('show_starter');ld(0,'ling');add(0,0,1);j('render_page')
label('show_hub');ld(0,'wins');add(0,0,4);j('render_page')
label('show_battle');ld(1,'wins');ar(0,1,1,1);reg(13,0,0,0,1);ld(1,'ling');ar(0,0,1,1);ld(1,'mod');ar(0,0,1);add(0,0,7);j('render_page')
label('show_offer');mov(0,offer_page);j('render_page')
label('show_end');mov(0,end_page);j('render_page')
label('show_lose');mov(0,lose_page)
label('render_page');mov(1,128);strh(1,11);ar(0,7,0,2);ldr(0,0);li(1,0x06000000);li(2,19200)
label('copy_page');emit(0xe4903004);emit(0xe4813004);sub(2,2,1,True);j('copy_page',1)
ld(0,'phase');cmp(0,3);j('battle_overlay',0);cmp(0,4);j('offer_overlay',0);cmp(0,2);j('hub_overlay',0);cmp(0,7);j('summary_overlay',0);j('visible')
def strip_load(idx,x,y):
 # r0 strip index, compute source using table
 if idx is not None:mov(0,idx)
 li(1,'strips');ar(0,1,0,2);ldr(0,0);li(1,0x06000000+(y*240+x)*2);mov(2,48);mov(3,10);bl('rectcopy')
def cursor(x,y):
 li(1,0x06000000+(y*240+x)*2);li(0,0x4bfd4bfd);mov(2,2);mov(3,8);bl('solid')
label('battle_overlay')
# Draw HP meters as one-pixel units; solid helper widths words, ceil hp/2.
for name,x,y,col in [('enemy',9,51,0x2d5f),('hp',125,104,0x3f0a)]:
 ld(2,name);add(2,2,1);reg(13,2,0,2,1,1);cmp(2,50);mov(2,50,8);cmp(2,0);j('skipbar'+name,0)
 li(1,0x06000000+(y*240+(x-1))*2);li(0,col|(col<<16));mov(3,4);bl('solid');label('skipbar'+name)
# draw four moves, if available
for i,(x,y) in enumerate([(15,130),(134,130),(15,146),(134,146)]):
 # even x for word write
 x+=x%2;ld(0,'count');cmp(0,i+1);j('slot_skip'+str(i),3);ld(0,'m'+str(i));strip_load(None,x,y);ld(0,'cursor');cmp(0,i);j('slot_skip'+str(i),1);cursor(x-8,y);label('slot_skip'+str(i))
j('visible')
label('offer_overlay')
for i,y in enumerate([86,107]):
 ld(0,'offer'+str(i));strip_load(None,24,y);ld(0,'cursor');cmp(0,i);j('offskip'+str(i),1);cursor(14,y+1);label('offskip'+str(i))
j('visible')
label('hub_overlay');ld(0,'wins');ld(1,'unlock');cmpr(0,1);mov(0,16,3);j('hub_label',3);ld(0,'mod');add(0,0,17)
label('hub_label');strip_load(None,136,132);j('visible')
label('summary_overlay');ld(0,'wins');add(0,0,19);strip_load(None,130,144);j('visible')
label('visible');li(0,0x0403);strh(0,11)
label('release');ldrh(0,6);andi(0,0,255);add(10,10,1);cmp(0,255);j('release',1)
label('press');ldrh(0,6);andi(0,0,255);add(10,10,1);cmp(0,255);j('press',0);dp(1,8,0,255)
ld(0,'phase')
for i,n in enumerate(['intro','starter','hub','battle','offer','end','lose','summary']):
 cmp(0,i);j(n,0)
j('release')
label('intro');tst(8,1);j('release',0);setv('phase',1);j('render')
label('starter');tst(8,1);j('bond',1);ld(0,'ling');tst(8,16);j('starter_left',0);add(0,0,1);cmp(0,3);mov(0,0,0);st(0,'ling');j('render')
label('starter_left');tst(8,32);j('release',0);cmp(0,0);mov(0,3,0);sub(0,0,1);st(0,'ling');j('render')
label('bond')
# timing entropy; independent small variation for HP and damage
andi(0,10,7);ld(1,'ling');cmp(1,0);dp(4,0,0,93,c=0);cmp(1,1);dp(4,0,0,96,c=0);cmp(1,2);dp(4,0,0,85,c=0);st(0,'maxhp');andi(0,10,3);st(0,'jitter');reg(13,0,0,10,3,1);andi(0,0,1);add(0,0,1);st(0,'unlock');st(10,'seed')
ld(0,'ling');li(1,'startermoves');ar(1,1,0,3);ldr(0,1);st(0,'m0');ldr(0,1,4);st(0,'m1')
setv('count',2);setv('phase',2);j('render')
label('hub');tst(8,4);j('modtoggle',1);tst(8,2);j('to_summary',1);tst(8,1);j('release',0)
ld(0,'maxhp');st(0,'hp');ld(0,'wins');ar(0,0,0,1);reg(13,0,0,0,2);add(0,0,72);st(0,'enemy');setv('cursor',0);setv('phase',3);j('render')
label('modtoggle');ld(0,'wins');ld(1,'unlock');cmpr(0,1);j('release',3);ld(0,'mod');dp(1,0,0,1);st(0,'mod');j('render')
label('to_summary');setv('phase',7);j('render')
label('summary');tst(8,1);j('modtoggle',1);tst(8,2);j('release',0);setv('phase',2);j('render')
label('battle');tst(8,1);j('attack',1);tst(8,2);j('retreat',1)
ld(0,'cursor');ld(1,'count');tst(8,16);j('battle_left',0);add(0,0,1);cmpr(0,1);mov(0,0,0);st(0,'cursor');j('render')
label('battle_left');tst(8,32);j('release',0);cmp(0,0);mv(0,1,0);sub(0,0,1);st(0,'cursor');j('render')
label('retreat');setv('phase',2);j('render')
label('attack')
# locate selected move, use species-specific physical/special damage table.
ld(0,'cursor');add(1,9,V['m0']);ar(1,1,0,2);ldr(4,1)
ld(0,'ling');reg(13,0,0,0,1);ld(1,'mod');ar(0,0,1)
reg(13,0,0,0,4);ar(0,0,4);li(1,'damage');ar(1,1,0,2);ldr(0,1)
ld(1,'jitter');ar(0,0,1);ld(1,'enemy');reg(2,1,1,0,s=True);j('won',9);st(1,'enemy')
# Enemy strike scales with trial. Losing does not delete run.
ld(0,'ling');reg(13,0,0,0,1);ld(1,'mod');ar(0,0,1);ar(0,0,0,1);ld(1,'wins');ar(0,0,1);li(1,'enemy_damage');ar(0,1,0,2);ldr(0,0);ld(1,'hp');reg(2,1,1,0,s=True);j('lost',9);st(1,'hp');j('render')
label('lost');setv('phase',6);j('render')
label('won');ld(0,'wins');add(0,0,1);st(0,'wins');cmp(0,3);j('complete',0)
# A deterministic xorshift seeded from timing generates two independent choices.
ld(0,'seed');reg(1,0,0,0,13);reg(1,0,0,0,17,1);reg(1,0,0,0,5);st(0,'seed')
ld(3,'wins');cmp(3,2);j('late_offers',0)
andi(1,0,3);add(1,1,4)
# second offer avoid previously acquired offer in each four/three pool
ld(2,'m2');cmpr(1,2);j('firstok',1);add(1,1,1);cmp(1,8);mov(1,4,0)
label('firstok');st(1,'offer0');reg(13,1,0,0,7,1);andi(1,1,3);cmp(1,3);mov(1,2,0);add(1,1,9)
andi(2,0,127);cmp(2,0);mov(1,8,0)
ld(2,'m2');cmpr(1,2);j('secondok',1);add(1,1,1);cmp(1,12);mov(1,9,0)
label('secondok');st(1,'offer1');j('offers_ready')
label('late_offers');andi(1,0,1);add(1,1,12);st(1,'offer0');reg(13,1,0,0,7,1);andi(1,1,1);add(1,1,14);andi(2,0,127);cmp(2,0);mov(1,8,0);ld(2,'m2');cmpr(2,1);mov(1,15,0);st(1,'offer1')
label('offers_ready');setv('cursor',0);setv('phase',4);j('render')
label('complete');setv('phase',5);j('render')
label('offer');tst(8,1);j('learn',1);tst(8,48);j('release',0);ld(0,'cursor');dp(1,0,0,1);st(0,'cursor');j('render')
label('learn');ld(0,'cursor');add(1,9,V['offer0']);ar(1,1,0,2);ldr(0,1);ld(1,'count');add(2,9,V['m0']);ar(2,2,1,2);strr(0,2);add(1,1,1);st(1,'count');setv('phase',2);j('render')
label('end');tst(8,1);j('release',0);j('reset')
label('lose');tst(8,1);j('release',0);setv('phase',2);j('render')
# rectangle helpers, input r0 source/color r1 dst r2 width in words r3 height. r4/r5/r12 scratch.
label('rectcopy');mv(4,2);label('rcrow');mv(5,4);label('rccol');emit(0xe490c004);emit(0xe481c004);sub(5,5,1,True);j('rccol',1);li(12,480);reg(2,12,12,4,2);ar(1,1,12);sub(3,3,1,True);j('rcrow',1);ret()
label('solid');mv(4,2);label('srow');mv(5,4);label('scol');emit(0xe4810004);sub(5,5,1,True);j('scol',1);li(12,480);reg(2,12,12,4,2);ar(1,1,12);sub(3,3,1,True);j('srow',1);ret()
# damage data: balanced demo scaling, actual power plus baseline physical/special and stable typing bonus
damage=[]
for i,p in enumerate(partners):
 for state in ('base','modified'):
  stt=p[state+'_stats'];types=p['standard_types' if state=='base' else 'modified_types']
  for m in moves:
   stat=stt[1 if m['category']=='physical' else 3];damage.append(max(12,(m['power']*(80+stat)//170)*(110 if m['type'] in types else 100)//100))
enemy_damage=[]
for p in partners:
 for state in ('base','modified'):
  stats=p[state+'_stats'];guard=(stats[2]+stats[4])//2
  for trial in range(3):enemy_damage.append(max(10,15+trial*4+(90-guard)//8))
# assemble and pack
off=0xc0;pool=len(ops);base=off+(len(ops)+len(lits))*4
startmoves=base+len(pages)*4+len(strips)*4;dampos=startmoves+24;enemypos=dampos+len(damage)*4;data=enemypos+len(enemy_damage)*4
strip_data=data+len(pages)*76800
positions={'pages':base,'strips':base+len(pages)*4,'startermoves':startmoves,'damage':dampos,'enemy_damage':enemypos}
for i,n,c,l in branches:ops[i]=(c<<28)|0x0a000000|(int(l)<<24)|((labels[n]-i-2)&0xffffff)
for k,(i,r,v) in enumerate(lits):
 offset=(pool+k-i-2)*4;assert 0<=offset<4096,(i,offset)
 ops[i]=0xe59f0000|(r<<12)|offset;ops.append(0x08000000+positions[v] if isinstance(v,str) else v)
rom=bytearray(off);struct.pack_into('<I',rom,0,0xea00002e);rom[0xa0:0xac]=b'CHIMERA RPG ';rom[0xac:0xb0]=b'CMR1';rom[0xb0:0xb2]=b'00';rom[0xb2]=0x96;rom[0xbd]=(-sum(rom[0xa0:0xbd])-0x19)&255
rom+=struct.pack('<%dI'%len(ops),*ops);assert len(rom)==base
rom+=struct.pack('<%dI'%len(pages),*[0x08000000+data+i*76800 for i in range(len(pages))])
rom+=struct.pack('<%dI'%len(strips),*[0x08000000+strip_data+i*1920 for i in range(len(strips))])
rom+=struct.pack('<6I',*[v for p in partners for v in p['starter_moves']]);rom+=struct.pack('<%dI'%len(damage),*damage);rom+=struct.pack('<%dI'%len(enemy_damage),*enemy_damage)
assert len(rom)==data
rom+=b''.join(pages)+b''.join(strips);out.write_bytes(rom)
(D/'chapter_meta.json').write_text(json.dumps({'data':data,'pages':len(pages),'vars':V,'labels':{n:off+v*4 for n,v in labels.items()},'damage':damage}))
print('Created',len(rom),'bytes,',len(pages),'screens and',len(damage),'damage entries')
