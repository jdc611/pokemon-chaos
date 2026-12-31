"""Original integration-neutral reference rules for acquired custom creature designs.

This module is not a ROM, not an emulator, and not a replacement for the native game.
It supplies precise event semantics and a portable test target for engine adapters.
"""
from dataclasses import dataclass, field
from collections import Counter
import json
from pathlib import Path
from typing import Optional
ROOT=Path(__file__).parent
REGISTRY={r['id']:r for r in json.loads((ROOT/'registry.json').read_text())['records']}
RECIPES=json.loads((ROOT/'recipes.json').read_text())
ALL_RECIPES=RECIPES['native_registered']+RECIPES['pending']
MAX_STAGE=6

@dataclass
class Creature:
    species: str
    individual_id: str
    level: int=40
    active_wins: int=15
    fully_evolved: bool=True
    hp: int=100
    max_hp: int=100
    types: list[str]=field(default_factory=list)
    attack_stage: int=0
    sp_attack_stage: int=0
    status: Optional[str]=None
    confused: bool=False
    entered: int=0
    left: bool=False
    used: set[str]=field(default_factory=set)
    base: Optional[str]=None
    def __post_init__(self):
        if not self.types:self.types=list(REGISTRY[self.species]['types'])
        self.base=self.base or self.species
    @property
    def ability(self):return REGISTRY[self.species]['abilities'][0]
    def below_half(self):return 2*self.hp<=self.max_hp
    def boost_special(self):self.sp_attack_stage=min(MAX_STAGE,self.sp_attack_stage+1)

@dataclass
class Move:
    type: str
    category: str='special'
    contact: bool=False
    sound: bool=False
    damaging: bool=True

@dataclass
class Battle:
    weather: Optional[str]=None
    field_name: Optional[str]=None
    field_turns: int=0
    field_owner: Optional[str]=None
    def enter(self,c:Creature):
        c.entered+=1;c.used.clear()
        if c.ability=='HERO_AWAKENING' or (c.species in ('TRIAVON','TRIAVON_HERO') and c.ability=='ZERO_TO_HERO'):
            if c.left and c.entered>=2:
                target={'TRIAVON_ASCENDANT':'TRIAVON_ASCENDANT_HERO','TRIAVON':'TRIAVON_HERO'}.get(c.species)
                if target:c.species=target;c.types=list(REGISTRY[target]['types'])
        if c.ability=='GRAVITY_CORE':self.field_name='gravity';self.field_turns=5;self.field_owner=c.individual_id
        if c.ability=='DREAMSCAPE':self.field_name='dream';self.field_turns=5;self.field_owner=c.individual_id
    def leave(self,c:Creature,forced=False):
        if not forced and self.field_name=='gravity' and self.field_turns>0:return False
        c.left=True
        c.types=list(REGISTRY[c.species]['types'])
        return True
    def end_turn(self):
        self.field_turns=max(0,self.field_turns-1)
        if self.field_turns==0:self.field_name=None;self.field_owner=None
    def finish(self,c:Creature):
        c.species=c.base;c.types=list(REGISTRY[c.base]['types']);c.left=False;c.entered=0;c.used.clear()
    def prepare_move(self,att:Creature,m:Move):
        # Return a copy; move-specific type changes may not persist on the move object.
        t=m.type
        if m.damaging and att.ability=='SEISMIC_RESONANCE' and m.sound and t=='NORMAL':t='GROUND'
        if m.damaging and att.ability=='PROTEAN':att.types=[t]
        return Move(t,m.category,m.contact,m.sound,m.damaging)
    def guaranteed_accuracy(self,att:Creature,m:Move):
        return att.ability=='OMNISCIENCE'
    def ignore_positive_evasion(self,att:Creature,m:Move):
        return att.ability=='TREMOR_SENSE' and m.damaging and m.type=='GROUND'
    def critical_allowed(self,defender:Creature):
        return defender.ability!='OMNISCIENCE'
    def hostile_status(self,target:Creature,kind:str):
        if kind not in ('major_status','stat_reduction'):raise ValueError(kind)
        a=target.ability
        if ((a=='DREAMVEIL' and kind in ('major_status','stat_reduction')) or (a=='DREAM_FLEECE' and kind=='major_status')) and 'veil' not in target.used:
            target.used.add('veil');return False
        return True
    def damage_multiplier(self,att:Creature,defn:Creature,m:Move,*,super_effective=False,moved_first=False,roll=1.0):
        if not m.damaging:return 1.0
        # Damage multiplier excludes engine STAB/type matchup/critical. It handles only the specified ability effects.
        a,b=att.ability,defn.ability;t=m.type;mul=1.0
        if b=='OVERCHARGE' and t=='ELECTRIC':defn.boost_special();return 0.0
        if b=='LEVITATE' and t=='GROUND':return 0.0
        if a=='SOULFIRE' and t=='GHOST' and att.below_half():mul*=1.30
        if a=='RIPTIDE' and t=='WATER':
            if self.weather=='rain':mul*=1.20
            if 'riptide' not in att.used:mul*=1.10;att.used.add('riptide')
        if a=='STATIC_FIST' and m.category=='physical' and t=='ELECTRIC':mul*=1.20
        if a=='CURRENT_DRIVE' and self.weather=='rain' and t=='ELECTRIC':mul*=1.20
        if a=='SANDBARB' and self.weather=='sand' and t=='GROUND':mul*=1.20
        if a=='HEX_BREW' and defn.status and t=='GHOST':mul*=1.25
        if a=='PRISMATIC_FOCUS' and att.hp==att.max_hp and t=='PSYCHIC':mul*=1.20
        if a=='VENOM_CURRENT' and defn.status in ('poison','toxic') and t=='POISON':mul*=1.25
        if a=='WEATHER_MANTLE' and ((self.weather=='sun' and t=='FIRE') or (self.weather=='rain' and t=='WATER')):mul*=1.20
        if a=='FROSTSTEP' and moved_first and m.category=='physical' and t=='ICE':mul*=1.30
        if a=='SEISMIC_RESONANCE' and m.sound:mul*=1.30
        if a=='ECLIPSE' and t in ('FAIRY','DARK'):mul*=1.25
        if b=='CRYSTAL_VEIL' and super_effective and 'crystal' not in defn.used:mul*=.75;defn.used.add('crystal')
        if b=='BRAMBLEGUARD' and m.contact and 'bramble' not in defn.used:mul*=.75;defn.used.add('bramble')
        if b=='REEF_GUARD' and super_effective:mul*=.85
        if b=='FILTER' and super_effective:mul*=.75
        if self.field_turns and self.field_name=='gravity' and t in ('STEEL','DARK'):mul*=1.30
        if self.field_turns and self.field_name=='dream' and t=='PSYCHIC':mul*=1.30
        if self.field_turns and self.field_name=='dream' and defn.individual_id==self.field_owner:mul*=.75
        return mul
    def after_hit(self,att:Creature,defn:Creature,m:Move,*,roll=1.0):
        """Call only after a successful damaging hit; roll must use the engine's random source."""
        if not m.damaging:return
        if m.contact and defn.ability=='TOXIC_THORNS' and roll<.30 and not att.status:att.status='poison'
        if m.contact and defn.ability=='MOLTEN_ARMOR' and roll<.30 and not att.status:att.status='burn'
        if m.type=='PSYCHIC' and att.ability=='MINDSPORE':
            key='mindspore:'+defn.individual_id
            if key not in att.used:
                att.used.add(key)
                if roll<.30:defn.confused=True

def record_victory(c:Creature,active:bool,successful_move:bool):
    if active and successful_move:c.active_wins+=1

def fuse(party:list[Creature],chosen:list[str],confirmed:bool,new_id:str):
    """Validate first, commit once, preserve party on cancel/errors."""
    if not confirmed: return list(party),None
    if len(chosen)!=len(set(chosen)):raise ValueError('distinct parent individuals required')
    byid={c.individual_id:c for c in party}
    if len(byid)!=len(party) or new_id in byid:raise ValueError('invalid individual identity')
    try:parents=[byid[x] for x in chosen]
    except KeyError:raise ValueError('selected individual not in party')
    matched=[r for r in ALL_RECIPES if Counter(r['parents'])==Counter(c.species for c in parents)]
    if len(matched)!=1:raise ValueError('unregistered combination')
    recipe=matched[0]
    for c in parents:
        exception=(recipe['output']=='OMNIMIKO' and c.species=='MIMIKO')
        if c.level<40 or c.active_wins<15 or (not c.fully_evolved and not exception):raise ValueError('parent eligibility')
    fused=Creature(recipe['output'],new_id,min(c.level for c in parents),0,True)
    return [c for c in party if c.individual_id not in chosen]+[fused],fused

def dex_id(species):return REGISTRY[species]['dex'].get('shares',species)
