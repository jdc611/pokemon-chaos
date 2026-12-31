#!/usr/bin/env python3
"""Generate the native roster from the approved original fusion art and balance data."""
import json, re, sys, pathlib
from PIL import Image
ROOT=pathlib.Path(__file__).resolve().parents[2]
def read(p): return (ROOT/p).read_text()
def write(p,s):
    p=ROOT/p
    p.parent.mkdir(parents=True,exist_ok=True)
    p.write_text(s)
def ident(s): return re.sub(r'[^A-Z0-9]+','_',s.upper().replace("'",''))
def sym(prefix,s): return prefix+ident(s)
def verify_sprite(p):
    data=p.read_bytes()
    assert data[24:26]==bytes([4,3]), f"Not 4-bit indexed: {p}"
    im=Image.open(p)
    assert im.mode=='P' and im.size==(64,64),p
    assert len(im.getpalette())==48,p
    assert im.info.get('transparency')==0, (p,im.info)
    assert im.convert('RGBA').getbbox(),p
    return im
d=json.loads(read('fusion_assets/balance_v1.json'))
all_species=d['fusions']+d['starters']
assert len(all_species)==32
assert len({x['name'] for x in all_species})==32
lines={x['line']:x for x in d['starterLines']}
move_constants=set(re.findall(r'\bMOVE_[A-Z0-9_]+\b',read('include/constants/moves.h')))
ability_constants=set(re.findall(r'\bABILITY_[A-Z0-9_]+\b',read('include/constants/abilities.h')))
species_constants=set(re.findall(r'\bSPECIES_[A-Z0-9_]+\b',read('include/constants/species.h')))
pending_abilities={'Adaptive Shift'}
pending_moves={'Chaos Pulse'}
defs=['/* Generated from fusion_assets/balance_v1.json and indexed original artwork. */']
info=['/* Generated fusion species entries. */']
ids=['/* Original fusion species, append-only. */']
recipes=['/* Generated exact species recipes. */']
def move(s):
    assert sym('MOVE_',s) in move_constants, f'Unknown move {s}'
    return sym('MOVE_',s)
def ability(s):
    if s in pending_abilities: return 'ABILITY_NONE'
    assert sym('ABILITY_',s) in ability_constants,s
    return sym('ABILITY_',s)
def parent(s):
    s={'Midnight Lycanroc':'Lycanroc Midnight'}.get(s,s)
    a=sym('SPECIES_',s)
    assert a in species_constants,a
    return a
def cstr(s): return json.dumps(s,ensure_ascii=True)
for x in all_species:
    n=x['name']; tag=ident(n); p=pathlib.Path('fusion_assets')
    starter='line' in x
    if starter: p=p/'starters'/(x['line'].lower()+'_line')/n.lower()
    else: p=p/n.lower()
    a,b=verify_sprite(ROOT/p/'front.png'),verify_sprite(ROOT/p/'back.png')
    assert a.getpalette()==b.getpalette(),n
    assert sum(x['stats'])==x['bst'] and all(0<k<=255 for k in x['stats']),n
    assert len(n)<=12,n
    rgb=a.getpalette(); colors=[(rgb[i]>>3)|((rgb[i+1]>>3)<<5)|((rgb[i+2]>>3)<<10) for i in range(0,48,3)]
    # Keep the native 4-bit bytes and shared palette. Portraits use the existing generic party icon during alpha.
    defs.extend([f'static const u32 sFusionFront_{tag}[] = INCGFX_U32("{p}/front.png", ".4bpp.smol");',
        f'static const u32 sFusionBack_{tag}[] = INCGFX_U32("{p}/back.png", ".4bpp.smol");',
        f'static const u16 sFusionPal_{tag}[] = {{'+', '.join(f'0x{c:04X}' for c in colors)+'};'])
    if starter:
        line=lines[x['line']]
        learn=[(i['level'],i['move']) for i in line['learn'] if i['move'] not in pending_moves]
        tms=line['tms']
    else:
        learn=[(1,m) for m in x['initialMoves']]+[(i['level'],i['move']) for i in x['levelUp']]
        tms=x['tmCandidates']
        parents=[parent(y) for y in x['parents']]
        assert len(set(parents))==len(parents) and (len(parents) in (2,3) or (len(parents)==5 and output=="SPECIES_OMNISENT"))
        recipes.append('    {SPECIES_'+tag+', '+str(len(parents))+', {'+', '.join(parents+['SPECIES_NONE']*(3-len(parents)))+'}},')
    defs.append('static const struct LevelUpMove sFusionLearn_'+tag+'[] = {')
    defs.extend('    LEVEL_UP_MOVE('+str(lvl)+', '+move(m)+'),' for lvl,m in learn)
    defs.append('    LEVEL_UP_END\n};')
    defs.append('static const u16 sFusionTeach_'+tag+'[] = {'+', '.join(move(m) for m in dict.fromkeys(tms))+', MOVE_UNAVAILABLE};')
    stats=x['stats']; ab=[ability(k) for k in x['ability']]
    if n in ('Magmaraud','Spectrantis') and len(ab)==2: ab.insert(1,'ABILITY_NONE')
    ab=(ab+['ABILITY_NONE']*3)[:3]
    ids.append('    SPECIES_'+tag+',')
    ev=['HP','Attack','Defense','SpAttack','SpDefense','Speed'][stats.index(max(stats))]
    evn=1 if starter and x['line']==n else 2 if starter and x['evolvesTo'] else 3 if starter or x['bst']>=640 else 2
    gender='PERCENT_FEMALE(12.5)' if starter and x['line'] not in ('Shadelet','Pixit') else 'MON_GENDERLESS'
    growth='GROWTH_SLOW' if not starter and x['bst']>=630 else 'GROWTH_MEDIUM_SLOW'
    ty=', '.join(sym('TYPE_',z) for z in x['type'])
    desc='An experimental fusion species.' if not starter else 'A lab-born fusion partner.'
    info.extend([f'    [SPECIES_{tag}] = {{',
         f'        .baseHP = {stats[0]}, .baseAttack = {stats[1]}, .baseDefense = {stats[2]},',
         f'        .baseSpeed = {stats[5]}, .baseSpAttack = {stats[3]}, .baseSpDefense = {stats[4]},',
         f'        .types = MON_TYPES({ty}), .catchRate = 3, .expYield = {max(40,x["bst"]//2)},',
         f'        .evYield_{ev} = {evn}, .genderRatio = {gender}, .eggCycles = 20,',
         f'        .friendship = STANDARD_FRIENDSHIP, .growthRate = {growth}, .eggGroups = MON_EGG_GROUPS(EGG_GROUP_NO_EGGS_DISCOVERED),',
         '        .abilities = { '+', '.join(ab)+' },',
         f'        .bodyColor = BODY_COLOR_BLACK, .speciesName = _({cstr(n)}), .cryId = CRY_NONE,',
         '        .natDexNum = NATIONAL_DEX_NONE, .categoryName = _("Fusion"), .height = 10, .weight = 100,',
         f'        .description = COMPOUND_STRING({cstr(desc)}), .pokemonScale = 256, .trainerScale = 256,',
         f'        .frontPic = sFusionFront_{tag}, .frontPicSize = MON_COORDS_SIZE(64, 64), .frontPicYOffset = 0,',
         '        .frontAnimFrames = sAnims_SingleFramePlaceHolder,',
         f'        .backPic = sFusionBack_{tag}, .backPicSize = MON_COORDS_SIZE(64, 64), .backPicYOffset = 0, .backAnimId = BACK_ANIM_NONE,',
         f'        .palette = sFusionPal_{tag}, .shinyPalette = sFusionPal_{tag}, .iconSprite = gMonIcon_QuestionMark, .iconPalIndex = 0,',
         '        FOOTPRINT(QuestionMark) NO_SHADOW',
         f'        .levelUpLearnset = sFusionLearn_{tag}, .teachableLearnset = sFusionTeach_{tag}, .eggMoveLearnset = sNoneEggMoveLearnset,'])
    if starter and x['evolvesTo']:
        info.append(f'        .evolutions = EVOLUTION({{EVO_LEVEL, {x["evolveLevel"]}, SPECIES_{ident(x["evolvesTo"])}}}),')
    info.append('    },')
# Expanded roster tables are versioned separately; the legacy generator still
# checks the original species, IDs and recipes, but must not overwrite these.
manifest_path=ROOT/'fusion_assets/roster155/native_manifest.json'
if manifest_path.exists():
    import hashlib
    manifest=json.loads(manifest_path.read_text())
    species=read('src/data/pokemon/species_info/fusion_species.h')
    graphics=read('src/data/pokemon/species_info/fusion_graphics_learnsets.h')
    icons=read('src/data/pokemon/species_info/fusion_icons.h')
    registered=re.findall(r'\[(SPECIES_[A-Z0-9_]+)\]',species)
    expected={'SPECIES_'+x for x in manifest['existing_ids']} | {'SPECIES_'+x.upper() for x in manifest['new_ids']}
    assert len(registered)==len(set(registered))==manifest['count']
    assert set(registered)==expected and expected <= species_constants
    assert len(manifest['asset_manifest'])==2*manifest['count']
    checked={}
    for asset in manifest['asset_manifest']:
        path=ROOT/asset['path']
        assert hashlib.sha256(path.read_bytes()).hexdigest()==asset['sha256'],path
        image=verify_sprite(path)
        key=str(path.parent)
        if key in checked:
            assert image.getpalette()==checked[key],path
        else:
            checked[key]=image.getpalette()
    for tag in expected:
        suffix=tag.removeprefix('SPECIES_')
        assert f'sFusionIcon_{suffix}[]' in icons
        assert f'sFusionIcon_{suffix},' in species
        for kind in ('Front','Back','Pal','Learn','Teach'):
            assert f'sFusion{kind}_{suffix}[]' in graphics, (suffix,kind)
    for record in manifest['native_records']:
        assert record['ability_native'] in ability_constants
        assert all(move in move_constants for _,move in record['learnset'])
        assert all(move in move_constants for move in record['tm'])
    wild=json.loads(read('src/data/wild_encounters.json'))['wild_encounter_groups'][0]['encounters']
    native=[r for r in wild if r.get('base_label','').endswith(('_FireRed','_LeafGreen'))]
    for row in native:
        for slot in ('land_mons','water_mons','fishing_mons','rock_smash_mons'):
            for mon in row.get(slot,{}).get('mons',[]):
                assert mon['species'] in expected, (row['map'],mon['species'])
    custom_recipes=ROOT/'fusion_assets/roster155/custom_recipes.json'
    if custom_recipes.exists():
        for r in json.loads(custom_recipes.read_text()):
            output=parent(r['output'])
            parents=[parent(p) for p in r['parents']]
            assert output in expected and all(p in expected for p in parents)
            allowed_self={'SPECIES_OMNIMIKO': ['SPECIES_MIMIKO']*2, 'SPECIES_TRIAVON_ASCENDANT': ['SPECIES_TRIAVON']*2}
            assert (len(parents) in (2,3) or (len(parents)==5 and output=="SPECIES_OMNISENT")) and (len(set(parents))==len(parents) or allowed_self.get(output)==parents)
            recipes.append('    {'+output+', '+str(len(parents))+', {'+', '.join(parents+['SPECIES_NONE']*(3-len(parents)))+'}},')
    # Recipe regression tests must inspect the freshly generated table.
    write('include/fusion/recipes.inc','\n'.join(recipes)+'\n')
    # Run branch-specific regression checks in the existing CI validation step.
    import runpy
    for test in ('test_custom_dex.py', 'test_research_access.py', 'test_wild_progression.py', 'test_signature_movesets.py', 'test_fusion_dex.py', 'test_postgame_fusion_teams.py'):
        runpy.run_path(str(ROOT/'fusion_assets/roster155'/test), run_name='__main__')
    print('Validated expanded native roster, all graphics, icons, move and wild encounter references.')
else:
    write('src/data/pokemon/species_info/fusion_graphics_learnsets.h','\n'.join(defs)+'\n')
    write('src/data/pokemon/species_info/fusion_species.h','\n'.join(info)+'\n')
write('include/fusion/species_ids.inc','\n'.join(ids)+'\n')
write('include/fusion/recipes.inc','\n'.join(recipes)+'\n')
print(f'Validated {len(all_species)} species and {len(all_species)*2} original sprites; generated {len(recipes)-1} recipes.')
