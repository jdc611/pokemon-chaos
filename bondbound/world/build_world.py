"""Generate original native map layouts, static field art and event scripts.
Run from repository root. Only original Bondbound maps / unused Greywake tiles are modified.
"""
import json, struct, textwrap, collections, pathlib, re
from PIL import Image
ROOT=pathlib.Path(__file__).resolve().parents[2]
HERE=pathlib.Path(__file__).resolve().parent
REGIONS=json.loads((HERE/'regions.json').read_text())
SITES=json.loads((HERE/'field_sites.json').read_text())
def ident(name): return 'MAP_CHIMERA_GREYWAKE' if name=='ChimeraGreywake' else 'MAP_'+re.sub(r'(?<!^)(?=[A-Z])','_',name).upper()
def layout(name):return ident(name).replace('MAP_','LAYOUT_',1)
def write(p,data): 
 p=ROOT/p;p.parent.mkdir(parents=True,exist_ok=True)
 if isinstance(data,bytes):p.write_bytes(data)
 else:p.write_text(data)
def jwrite(p,x):write(p,json.dumps(x,indent=2)+'\n')
def msg(label,content):
 lines=textwrap.wrap(content,width=30,break_long_words=False,break_on_hyphens=False)
 return label+':\n'+''.join('\t.string "'+s+('\\n' if i%2==0 else '\\p')+'"\n' for i,s in enumerate(lines[:-1]))+'\t.string "'+lines[-1]+'$"\n'
def sign(x,y,script):return dict(type='sign',x=x,y=y,elevation=3,player_facing_dir='BG_EVENT_PLAYER_FACING_ANY',script=script)
def trigger(x,y,script):return dict(type='trigger',x=x,y=y,elevation=3,var='VAR_TEMP_0',var_value='0',script=script)
def block(tile,solid=False):return 0x3000|tile|(0x400 if solid else 0)
def put(g,x,y,t,solid=False):g[y][x]=block(t,solid)
themes={
 'hall':(0,1,2,10),'market':(11,12,13,14),'coast':(15,16,13,17),
 'archive':(18,19,2,20),'storm':(13,21,2,22),'ridge':(23,19,13,14),
 'gate':(18,21,2,22),'spire':(18,20,2,22)
}
def newgrid(w,h,terrain):
 floor,wall,path,accent=themes[terrain]
 g=[[block(floor) for x in range(w)]for y in range(h)]
 for y in range(h):
  for x in range(w):
   if x in (0,w-1) or y in (0,h-1):put(g,x,y,wall,True)
   elif y==h//2 or x==w//2:put(g,x,y,path)
   elif (x*17+y*11)%13==0:put(g,x,y,accent)
 return g
def obstacle(g,area,tile):
 for x,y in area: put(g,x,y,tile,True)
def rect(x,y,w,h):return [(a,b) for b in range(y,y+h) for a in range(x,x+w)]
def main_grid(i,terrain):
 w,h=25,21;g=newgrid(w,h,terrain);floor,wall,path,accent=themes[terrain]
 patterns=[
  [(2,2,5,3),(18,2,5,3),(2,17,5,2),(19,17,4,2)],
  [(3,3,4,3),(16,3,6,3),(2,16,5,2),(13,16,2,3)],
  [(3,2,7,5),(16,2,6,5),(2,15,4,4),(13,17,5,2)],
  [(2,2,6,4),(16,2,6,4),(2,16,5,3),(13,17,4,2)],
  [(3,3,5,3),(16,2,6,4),(2,16,4,3),(14,17,4,2)],
  [(2,2,7,4),(16,3,6,3),(3,16,4,3),(13,17,4,2)],
  [(2,2,7,4),(16,2,7,4),(2,16,5,3),(14,17,5,2)],
  [(2,2,7,4),(16,2,7,4),(3,16,4,3),(15,17,5,2)]
 ]
 for a in patterns[i]:obstacle(g,rect(*a),wall)
 for x in range(1,w-1):put(g,x,10,path)
 for y in range(6,15):put(g,12,y,path)
 return g
def save_map(name,title,g,signs,triggers):
 h,w=len(g),len(g[0]);lid=layout(name)
 border='data/layouts/ChimeraGreywake/border.bin'
 folder='data/layouts/'+name
 write(folder+'/map.bin',struct.pack('<'+'H'*(w*h),*(v for row in g for v in row)))
 obj=dict(id=ident(name),name=name,layout=lid,music='MUS_DUMMY',region='REGION_KANTO',region_map_section='MAPSEC_VIRIDIAN_CITY',requires_flash=False,weather='WEATHER_NONE',map_type='MAP_TYPE_INDOOR',allow_cycling=False,allow_escaping=False,allow_running=True,show_map_name=False,floor_number=0,battle_scene='MAP_BATTLE_SCENE_NORMAL',connections=None,object_events=[],warp_events=[],coord_events=triggers,bg_events=signs)
 jwrite('data/maps/'+name+'/map.json',obj)
 maps.append(name);layouts.append(dict(id=lid,name=name+'_Layout',width=w,height=h,border_width=2,border_height=2,primary_tileset='gTileset_ChimeraGreywake',secondary_tileset='gTileset_ChimeraGreywakeSecondary',border_filepath=border,blockdata_filepath=folder+'/map.bin',layout_version='frlg'))
 # Verify all transitions and interactable markers can be reached from the arrival location.
 start=(2,h//2) if name!='ChimeraGreywake' else (8,10)
 seen={start};q=collections.deque([start])
 while q:
  x,y=q.popleft()
  for a,b in [(x-1,y),(x+1,y),(x,y-1),(x,y+1)]:
   if 0<=a<w and 0<=b<h and not g[b][a]&0x400 and (a,b) not in seen:seen.add((a,b));q.append((a,b))
 for t in triggers:assert (t['x'],t['y']) in seen,(name,t)
 for s in signs:assert any((s['x']+dx,s['y']+dy) in seen for dx,dy in [(1,0),(-1,0),(0,1),(0,-1)]),(name,s)
 assert len(seen)>w*h//3,(name,len(seen))
def script_header(name):return name+'_MapScripts::\n\t.byte 0\n\n'
def talk(label,t):return f'{label}::\n\tlockall\n\tmsgbox {label}_Text, MSGBOX_DEFAULT\n\treleaseall\n\tend\n'+msg(label+'_Text',t)+'\n'
def warp(label,dest,x,y,required=None):
 s=f'{label}::\n\tlockall\n'
 if required is not None:s+=f'\tspecialvar VAR_RESULT, BondboundCheckpoint\n\tcompare VAR_RESULT, {required}\n\tgoto_if_lt BB_RoadClosed\n'
 return s+f'\twarpsilent {ident(dest)}, {x}, {y}\n\twaitstate\n\treleaseall\n\tend\n\n'
def story(i,r):
 label='BB_Story'+str(i)
 return f'''{label}::
\tlockall
\tspecialvar VAR_RESULT, BondboundCheckpoint
\tcompare VAR_RESULT, {i+1}
\tgoto_if_lt BB_RoadClosed
\tgoto_if_gt {label}_After
\tmsgbox {label}_Intro, MSGBOX_YESNO
\tcompare VAR_RESULT, 1
\tgoto_if_ne BB_Close
\tclosemessage
\tsetvar VAR_0x8004, {i}
\tspecial BondboundOpenStory
\twaitstate
\tspecialvar VAR_RESULT, BondboundCheckpoint
\tcompare VAR_RESULT, {i+2}
\tgoto_if_lt BB_Close
{label}_After:
\tmsgbox {label}_AfterText, MSGBOX_DEFAULT
\treleaseall
\tend
'''+msg(label+'_Intro',r['intro']+' Ready?')+msg(label+'_AfterText',r['after'])+'\n'
def side_gate(i,site,x,y):
 l='BB_FieldGate'+str(i)
 return f'''{l}::
\tlockall
\tmsgbox {l}_Text, MSGBOX_YESNO
\tcompare VAR_RESULT, 1
\tgoto_if_ne BB_Close
\tsetvar VAR_0x8004, {i+6}
\tspecialvar VAR_RESULT, BondboundFieldCheck
\tcompare VAR_RESULT, 0
\tgoto_if_eq BB_FieldDenied
\tmsgbox {l}_Success, MSGBOX_DEFAULT
\twarpsilent {ident(site['map'])}, 2, 6
\twaitstate
\treleaseall
\tend
'''+msg(l+'_Text',site['obstacle']+' Try your partner?')+msg(l+'_Success',site['success'])+'\n'
maps=[];layouts=[]
common='''BB_Service::
\tlockall
\tspecial BondboundOpenRelay
\twaitstate
\treleaseall
\tend
BB_Close::
\treleaseall
\tend
BB_RoadClosed::
\tmsgbox BB_RoadText, MSGBOX_DEFAULT
\treleaseall
\tend
BB_FieldDenied::
\tmsgbox BB_FieldDeniedText, MSGBOX_DEFAULT
\treleaseall
\tend
'''+msg('BB_RoadText','The path is closed for now. Complete the local story encounter first.')+msg('BB_FieldDeniedText','Your partner cannot open this passage. Other paths remain available.')+'\n'
for i,r in enumerate(REGIONS):
 name=r['map'];g=main_grid(i,r['terrain']);signs=[];triggers=[];sc=script_header(name)+(common if i==0 else '')
 # Static original humanoid markers; deliberately no proprietary NPC artwork.
 put(g,12,7,r['npc_tile'],True);signs.append(sign(12,7,'BB_Story'+str(i)));sc+=story(i,r)
 if i==0:
  sc=sc.replace('BB_Story0_After:\n', 'BB_Story0_After:\n\tspecialvar VAR_RESULT, BondboundCheckpoint\n\tcompare VAR_RESULT, 9\n\tgoto_if_eq BB_Epilogue\n')
  sc+='BB_Epilogue::\n\tmsgbox BB_EpilogueText, MSGBOX_DEFAULT\n\treleaseall\n\tend\n'+msg('BB_EpilogueText','Voss: The relays are working again. Nia, Renn and Ivo told me what you did. Your partner chose well. Greywake will always be your home.')+'\n'
 put(g,5,13,2,True);signs.append(sign(5,13,'BB_Service'))
 put(g,8,7,29,True);signs.append(sign(8,7,'BB_Lore'+str(i)));sc+=talk('BB_Lore'+str(i),r['lore'])
 put(g,12,2,10,True);signs.append(sign(12,2,'BB_Place'+str(i)));sc+=talk('BB_Place'+str(i),r['name']+'. '+r['chapter']+'. Field station at the southwest.')
 if i>0:
  put(g,1,10,30);triggers.append(trigger(1,10,'BB_Back'+str(i)));sc+=warp('BB_Back'+str(i),REGIONS[i-1]['map'],22,10)
 if i<7:
  put(g,23,10,30);triggers.append(trigger(23,10,'BB_Forward'+str(i)));sc+=warp('BB_Forward'+str(i),REGIONS[i+1]['map'],2,10,i+2)
 else:
  put(g,23,10,31,True);signs.append(sign(23,10,'BB_End'));sc+=talk('BB_End','The spire overlooks the whole valley. The road home remains open. Return to Greywake when you are ready.')
 if i==0:
  put(g,8,10,2);put(g,8,11,3,True);signs.append(sign(8,11,'BB_Service'))
  put(g,18,13,30,True);signs.append(sign(18,13,'BB_YardGate'));sc+=warp('BB_YardGate','BondboundFieldYard',2,6,1)
 for j,site in enumerate(SITES):
  if site['region']==i:
   x=18 if j!=2 else 8;y=14 if j!=2 else 16
   put(g,x,y,32+j,True);signs.append(sign(x,y,'BB_FieldGate'+str(j)));sc+=side_gate(j,site,x,y)
 save_map(name,r['name'],g,signs,triggers)
 write('data/maps/'+name+'/scripts.inc',sc)
# Training yard: each species has one equal opportunity to use a field ability early.
name='BondboundFieldYard';g=newgrid(17,13,'hall');signs=[];sc=script_header(name)
put(g,1,6,30);triggers=[trigger(1,6,'BB_YardBack')];sc+=warp('BB_YardBack','ChimeraGreywake',17,13)
for i,site in enumerate(SITES):
 x=4+(i%3)*4;y=3+(i//3)*6;put(g,x,y,32+i,True);l='BB_Yard'+str(i);signs.append(sign(x,y,l))
 sc+=f'''{l}::
\tlockall
\tsetvar VAR_0x8004, {i}
\tspecialvar VAR_RESULT, BondboundFieldAction
\tcompare VAR_RESULT, 0
\tgoto_if_eq BB_FieldDenied
\tcompare VAR_RESULT, 2
\tgoto_if_eq {l}_Repeat
\tmsgbox {l}_Text, MSGBOX_DEFAULT
\tgoto BB_Close
{l}_Repeat:
\tmsgbox BB_AlreadyExplored, MSGBOX_DEFAULT
\tgoto BB_Close
'''+msg(l+'_Text',site['success']+' Your bond grew.')+'\n'
sc+=msg('BB_AlreadyExplored','You have already explored this spot with your partner.')
save_map(name,'Field Yard',g,signs,triggers);write('data/maps/'+name+'/scripts.inc',sc)
for i,site in enumerate(SITES):
 name=site['map'];g=newgrid(17,13,site['terrain']);signs=[];sc=script_header(name)
 put(g,1,6,30);triggers=[trigger(1,6,'BB_SideBack'+str(i))]
 x=18 if i!=2 else 8;y=14 if i!=2 else 16
 sc+=warp('BB_SideBack'+str(i),REGIONS[site['region']]['map'],x-1,y)
 put(g,12,6,31,True);l='BB_Cache'+str(i);signs.append(sign(12,6,l))
 sc+=f'''{l}::
\tlockall
\tsetvar VAR_0x8004, {i+6}
\tspecialvar VAR_RESULT, BondboundFieldAction
\tcompare VAR_RESULT, 0
\tgoto_if_eq BB_FieldDenied
\tcompare VAR_RESULT, 2
\tgoto_if_eq {l}_Repeat
\tmsgbox {l}_Text, MSGBOX_DEFAULT
\tgoto BB_Close
{l}_Repeat:
\tmsgbox BB_AlreadyExplored, MSGBOX_DEFAULT
\tgoto BB_Close
'''+msg(l+'_Text','You recovered a '+site['item']+'. Your bond grew. Equip the accessory at any field station.')+'\n'
 put(g,8,3,10,True);signs.append(sign(8,3,'BB_CacheLore'+str(i)));sc+=talk('BB_CacheLore'+str(i),site['name']+'. Only a partner with the right field ability can reach this place.')
 save_map(name,site['name'],g,signs,triggers);write('data/maps/'+name+'/scripts.inc',sc)
# Merge only original new world entries, retaining the underlying native project.
groups=json.loads((ROOT/'data/maps/map_groups.json').read_text())
group=groups['gMapGroup_KantoShared']
for name in maps:
 if name not in group:group.append(name)
jwrite('data/maps/map_groups.json',groups)
original=json.loads((ROOT/'data/layouts/layouts.json').read_text())
existing={a['id']:a for a in original['layouts']}
for l in layouts:existing[l['id']]=l
original['layouts']=list(existing.values());jwrite('data/layouts/layouts.json',original)
p=ROOT/'data/event_scripts.s';events=p.read_text()
for name in maps[1:]:
 line='\t.include "data/maps/'+name+'/scripts.inc"'
 if line not in events:events+='\n'+line+'\n'
write('data/event_scripts.s',events)
# Original new 16x16 metatile pixel patterns packed into unused tile slots.
# Existing 0..10 tile graphics and palette are preserved without alteration.
tilesdir=ROOT/'data/tilesets/primary/chimera_greywake';im=Image.open(tilesdir/'tiles.png');assert im.mode=='P' and im.size==(128,320)
metas=bytearray((tilesdir/'metatiles.bin').read_bytes())
def px(t,x,y):
 # Simple terrain palettes; deterministic cluster patterns at native resolution.
 noise=(x*17+y*31+x*y*7)%23
 if t==11:return 12 if noise<6 else 3
 if t==12:return 12 if (x-8)**2+(y-8)**2<60 else 3
 if t==13:return 5 if x%8==0 or y%8==0 else 4 if noise<4 else 3
 if t==14:return 14 if noise<3 else 12 if noise<9 else 3
 if t==15:return 8 if (y+x//4)%6<2 else 4
 if t==16:return 9 if (y+x//3)%6<2 else 8
 if t==17:return 15 if noise<5 else 14
 if t==18:return 2 if x%8==0 or y%8==0 else 3
 if t==19:return 4 if (x+y)%8==0 else 2 if noise<12 else 3
 if t==20:return 10 if (x+y)%7<3 else 2
 if t==21:return 5 if x%7==0 or y%7==0 else 2
 if t==22:return 9 if x in (3,12) or y in (3,12) else 2
 if t==23:return 14 if noise<6 else 3
 if 24<=t<=29:
  cloak=[5,11,13,10,8,14][t-24]
  if 5<=x<=10 and 1<=y<=5:return 15 if y>2 else 2
  if 4<=x<=11 and 6<=y<=12:return cloak if x not in (4,11) else 1
  if y in (13,14) and x in (5,6,9,10):return 1
  return 3
 if t==30:return 9 if x in (2,13) or (x>5 and x<10 and y in (4,5,10,11)) else 3
 if t==31:return 15 if 3<=x<=12 and 4<=y<=11 and (x in (3,12) or y in (4,6,11)) else 14 if 3<=x<=12 and 4<=y<=11 else 3
 if t==32:return 5 if x in (3,12) or y in (4,11) else 9 if 6<=x<=9 and 6<=y<=9 else 2
 if t==33:return 5 if noise<6 else 4 if 2<=x<=13 and 2<=y<=13 else 3
 if t==34:return 11 if (x+y)%5==0 else 10 if 2<x<13 else 2
 if t==35:return 9 if (y+x//3)%6<2 else 8
 if t==36:return 9 if x in (7,8) or y in (7,8) else 5 if 2<x<13 and 2<y<13 else 2
 if t==37:return 7 if (x+y)%5==0 else 6 if 2<x<13 and 2<y<13 else 3
 return 3
for tile in range(11,38):
 ids=[]
 for sy in (0,8):
  for sx in (0,8):
   idx=45+(tile-11)*4+len(ids);ids.append(idx)
   x0=(idx%16)*8;y0=(idx//16)*8
   for yy in range(8):
    for xx in range(8):im.putpixel((x0+xx,y0+yy),px(tile,sx+xx,sy+yy))
 struct.pack_into('<8H',metas,tile*16,*ids,0,0,0,0)
im.save(tilesdir/'tiles.png');(tilesdir/'metatiles.bin').write_bytes(metas)
print('PASS: generated',len(maps),'original native maps; all gates, NPC markers and field sites reachable.')
