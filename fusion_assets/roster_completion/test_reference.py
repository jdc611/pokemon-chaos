from reference_rules import *
from PIL import Image
from math import isclose
import hashlib
def close(a,b):assert isclose(a,b,abs_tol=1e-9),(a,b)
def c(id,n='a',**kw):return Creature(id,n,**kw)
def run():
    a=json.loads((ROOT/'asset_validation.json').read_text())
    assert len(REGISTRY)==188
    assert len({r['dex']['regional_number'] for r in REGISTRY.values() if 'regional_number' in r['dex']})==182
    assert sum('shares' in r['dex'] for r in REGISTRY.values())==6
    assert len(ALL_RECIPES)==32
    assert len({r['output'] for r in ALL_RECIPES})==32
    assert all(r['output'] in REGISTRY and all(p in REGISTRY for p in r['parents']) for r in ALL_RECIPES)
    for rid,r in REGISTRY.items():
        assert len(r['stats'])==6 and sum(r['stats'])==r['bst'],rid
        assert all(1<=x<=255 for x in r['stats']),rid
        assert r['types'] and r['abilities'] and r['learnset'] and r['teachable'],rid
        assert r['catch_rate']>0 and r['exp_yield']>0 and r['gender_ratio'] and r['egg_groups'],rid
        if 'shares' not in r['dex']:assert all(r['dex'].get(k) is not None for k in ('description','category','height_dm','weight_hg','regional_number')),rid
        for field in ('front','back','shiny_front','shiny_back','party_icon','shiny_party_icon'):
            p=ROOT/r['graphics'][field];im=Image.open(p);im.load()
            assert im.mode=='P' and im.info.get('transparency')==0 and len(im.getpalette())<=48
            assert im.size==((32,64) if 'icon' in field else (64,64)),(rid,field)
            assert hashlib.sha256(p.read_bytes()).hexdigest()==a['sha256'][str(p.relative_to(ROOT))]
            if 'icon' in field:assert im.crop((0,0,32,32)).tobytes()!=im.crop((0,32,32,64)).tobytes()
    # Every new recipe: unordered selections, distinct parents, lowest parent level, exact consumption,
    # cancellation and insufficient active wins must leave input unchanged.
    for i,r in enumerate(ALL_RECIPES):
        ps=[c(p,str(j),level=40+j) for j,p in enumerate(r['parents'])]
        if r['output']=='OMNIMIKO':
            for x in ps:x.fully_evolved=False
        other=c('NIBLET','other',level=10,active_wins=0)
        party=ps+[other]
        original=list(party); selected=[x.individual_id for x in reversed(ps)]
        assert fuse(party,selected,False,'new')==(party,None)
        p,f=fuse(party,selected,True,'new')
        assert f.species==r['output'] and f.level==40 and len(p)==2 and other in p and party==original
        ps[0].active_wins=14
        try:fuse(party,selected,True,'new');assert False,'insufficient wins accepted'
        except ValueError:pass
        assert party==original
    try:fuse([c('MIMIKO','a')],['a','a'],True,'z');assert False
    except ValueError:pass
    p=c('NIBLET','b',active_wins=0);record_victory(p,True,False);assert p.active_wins==0;record_victory(p,True,True);assert p.active_wins==1
    assert dex_id('TRIAVON_ASCENDANT_HERO')=='TRIAVON_ASCENDANT' and dex_id('NIMBLO_RAIN')=='NIMBLO'
    # Recovered and new original ability behavior, including turn boundaries and status.
    b=Battle();dummy=c('NIBLET','d');v=c('VOLTAGRON');close(b.damage_multiplier(dummy,v,Move('ELECTRIC')),0);assert v.sp_attack_stage==1
    w=c('WYRMWRAITH',hp=50);close(b.damage_multiplier(w,dummy,Move('GHOST')),1.3);w.hp=51;close(b.damage_multiplier(w,dummy,Move('GHOST')),1)
    v=c('ONEIROCEAN');b.enter(v);assert not b.hostile_status(v,'stat_reduction');assert b.hostile_status(v,'major_status');b.leave(v);b.enter(v);assert not b.hostile_status(v,'major_status')
    a=c('ABYSSWING');b.weather='rain';close(b.damage_multiplier(a,dummy,Move('WATER')),1.32);close(b.damage_multiplier(a,dummy,Move('WATER')),1.2)
    a=c('THORNSTING');b.after_hit(dummy,a,Move('NORMAL','physical',True),roll=.29);assert dummy.status=='poison';dummy.status=None
    a=c('VOLTFIST');close(b.damage_multiplier(a,dummy,Move('ELECTRIC','physical')),1.2);close(b.damage_multiplier(a,dummy,Move('ELECTRIC')),1)
    a=c('CRYSTALSEAL');close(b.damage_multiplier(dummy,a,Move('FIRE'),super_effective=True),.75);close(b.damage_multiplier(dummy,a,Move('FIRE'),super_effective=True),1)
    a=c('SPOREGEIST');b.after_hit(a,dummy,Move('PSYCHIC'),roll=.2);assert dummy.confused;dummy.confused=False;b.after_hit(a,dummy,Move('PSYCHIC'),roll=.2);assert not dummy.confused
    a=c('BRAMBLEBUCK');close(b.damage_multiplier(dummy,a,Move('NORMAL','physical',True)),.75);close(b.damage_multiplier(dummy,a,Move('NORMAL','physical',True)),1)
    a=c('VOLTOTTER');close(b.damage_multiplier(a,dummy,Move('ELECTRIC')),1.2)
    a=c('DUNESPIKE');b.weather='sand';close(b.damage_multiplier(a,dummy,Move('GROUND')),1.2)
    a=c('HAUNTBREW');dummy.status='burn';close(b.damage_multiplier(a,dummy,Move('GHOST')),1.25)
    a=c('DREAMFLEECE');assert not b.hostile_status(a,'major_status');assert b.hostile_status(a,'major_status')
    a=c('REEFGLIDER');close(b.damage_multiplier(dummy,a,Move('ELECTRIC'),super_effective=True),.85)
    a=c('PRISMIND');close(b.damage_multiplier(a,dummy,Move('PSYCHIC')),1.2);a.hp-=1;close(b.damage_multiplier(a,dummy,Move('PSYCHIC')),1)
    a=c('VENOMAW');dummy.status='poison';close(b.damage_multiplier(a,dummy,Move('POISON')),1.25)
    a=c('TREMORSNOUT');assert b.ignore_positive_evasion(a,Move('GROUND'));assert not b.ignore_positive_evasion(a,Move('NORMAL'))
    a=c('NIMBUSURGE');b.weather='sun';close(b.damage_multiplier(a,dummy,Move('FIRE')),1.2);b.weather='rain';close(b.damage_multiplier(a,dummy,Move('WATER')),1.2)
    a=c('OMNISENT');assert b.guaranteed_accuracy(a,Move('PSYCHIC'));assert not b.critical_allowed(a)
    a=c('TRIAVON_ASCENDANT');b.enter(a);assert a.species=='TRIAVON_ASCENDANT';b.leave(a);b.enter(a);assert a.species=='TRIAVON_ASCENDANT_HERO';b.finish(a);assert a.species=='TRIAVON_ASCENDANT'
    a=c('OMNIMIKO');b.prepare_move(a,Move('ICE'));assert a.types==['ICE'];b.prepare_move(a,Move('FIRE'));assert a.types==['FIRE']
    b=Battle();a=c('GRAVITROVAR');b.enter(a);close(b.damage_multiplier(a,dummy,Move('DARK')),1.3);assert not b.leave(dummy)
    for _ in range(5):b.end_turn()
    assert b.leave(dummy);close(b.damage_multiplier(a,dummy,Move('DARK')),1)
    b=Battle();a=c('ETERNYX');b.enter(a);close(b.damage_multiplier(a,dummy,Move('PSYCHIC')),1.3);close(b.damage_multiplier(dummy,a,Move('FIRE')),.75)
    for _ in range(5):b.end_turn()
    close(b.damage_multiplier(dummy,a,Move('FIRE')),1)
    # Four previously registered bespoke profiles, same intended mechanics as design records.
    a=c('MAGMAVEX');dummy.status=None;b.after_hit(dummy,a,Move('NORMAL','physical',True),roll=.2);assert dummy.status=='burn'
    a=c('SEISMARCH');move=b.prepare_move(a,Move('NORMAL',sound=True));assert move.type=='GROUND';close(b.damage_multiplier(a,dummy,move),1.3)
    a=c('ECLIPSAVANT');close(b.damage_multiplier(a,dummy,Move('FAIRY')),1.25)
    a=c('CRYOVANT');close(b.damage_multiplier(a,dummy,Move('ICE','physical'),moved_first=True),1.3);close(b.damage_multiplier(a,dummy,Move('ICE','physical'),moved_first=False),1)
    print('PASS: 188 records, 182 permanent Dex entries + 6 forms; 1128 indexed graphics; all 32 custom recipes, cancellation and eligibility, 23 pending ability profiles + 4 previously registered custom mechanics; Hero and field durations.')
if __name__=='__main__':run()
