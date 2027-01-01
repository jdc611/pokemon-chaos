#!/usr/bin/env python3
"""Compile the actual Rampage state code against small battle-engine fixtures."""
from pathlib import Path
import re, subprocess, tempfile
root=Path(__file__).resolve().parents[2]
source=(root/'src/chaos_mega.c').read_text()
source=re.sub(r'^#include.*\n','',source,flags=re.M)
stubs=r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef unsigned int u32;
typedef int bool32;
#define TRUE 1
#define FALSE 0
#define MAX_MON_MOVES 4
#define MOVE_NONE 0
#define MOVE_STRUGGLE 1
#define ABILITY_RAMPAGE 10
struct Mon { struct {u32 chaosRampageTurns, chaosRampageMove;} volatiles; u32 moves[4],pp[4],hp; } gBattleMons[4];
u32 abilities[4];
u32 GetBattlerAbility(u32 b){return abilities[b];}
bool32 IsBattleMoveStatus(u32 m){return m==2;}
'''
tests=r'''
int main(void){
 abilities[0]=ABILITY_RAMPAGE;
 gBattleMons[0].hp=100;gBattleMons[0].moves[0]=3;gBattleMons[0].pp[0]=10;
 ChaosRampageStart(0,2);assert(!gBattleMons[0].volatiles.chaosRampageTurns);
 ChaosRampageStart(0,MOVE_STRUGGLE);assert(!gBattleMons[0].volatiles.chaosRampageTurns);
 ChaosRampageStart(0,3);assert(gBattleMons[0].volatiles.chaosRampageTurns==3);
 // Repeated invocation for spread targets/called move handling cannot restart.
 ChaosRampageStart(0,3);ChaosRampageStart(0,4);
 assert(gBattleMons[0].volatiles.chaosRampageMove==3);
 ChaosRampageEndTurn(0);assert(gBattleMons[0].volatiles.chaosRampageTurns==2);
 ChaosRampageStart(0,3);ChaosRampageEndTurn(0);assert(gBattleMons[0].volatiles.chaosRampageTurns==1);
 ChaosRampageStart(0,3);ChaosRampageEndTurn(0);assert(!gBattleMons[0].volatiles.chaosRampageTurns && !gBattleMons[0].volatiles.chaosRampageMove);
 ChaosRampageStart(0,3);gBattleMons[0].pp[0]=0;ChaosRampageEndTurn(0);assert(!gBattleMons[0].volatiles.chaosRampageTurns);
 gBattleMons[0].pp[0]=5;ChaosRampageStart(0,3);abilities[0]=0;ChaosRampageEndTurn(0);assert(!gBattleMons[0].volatiles.chaosRampageTurns);
 abilities[0]=ABILITY_RAMPAGE;ChaosRampageStart(0,3);gBattleMons[0].hp=0;ChaosRampageEndTurn(0);assert(!gBattleMons[0].volatiles.chaosRampageTurns);
 ChaosRampageStart(1,3);assert(!gBattleMons[1].volatiles.chaosRampageTurns);
 puts("PASS: actual Rampage state machine, status/Struggle exclusion, three turns, spread target stability, PP exhaustion, fainting and ability loss.");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'mega.c';p.write_text(stubs+source+tests)
 subprocess.run(['cc','-std=gnu11','-Wall','-Werror',str(p),'-o',d+'/mega'],check=True)
 subprocess.run([d+'/mega'],check=True)
# Check the real integration points and transactional script paths.
assert 'UQ_4_12(1.4)' in (root/'src/battle_util.c').read_text()
assert 'ChaosRampageStart(gBattlerAttacker, gChosenMove)' in (root/'src/battle_script_commands.c').read_text()
assert 'GetBattlerAbility(se->effectBattler) == ABILITY_RAMPAGE' in (root/'src/battle_set_effect.c').read_text()
assert 'ChaosRampageEndTurn(i)' in (root/'src/battle_end_turn.c').read_text()
assert 'chaosRampageTurns > 0' in (root/'src/battle_main.c').read_text()
f=(root/'data/maps/SaffronCity_Frlg/scripts.inc').read_text()
s=f[f.index('EventScript_ChaosOakGiveNidokingite::'):f.index('EventScript_ChaosOakRewardEnd::')]
assert s.index('checkitem ITEM_NIDOKINGITE') < s.index('goto_if_eq VAR_RESULT, FALSE') < s.index('removeitem ITEM_STRANGE_FOSSIL') < s.index('setvar VAR_CHAOS_STRANGE_FOSSIL, 2')
assert 'giveitem ITEM_NIDOKINGITE' in f
assert 'ITEM_NIDOKINGITE' not in (root/'data/maps/CinnabarIsland_PokemonLab_ExperimentRoom_Frlg/scripts.inc').read_text()
assert '&& forms[i].param1 != ITEM_NIDOKINGITE' in (root/'src/chaos_progression.c').read_text()
# The Fusion campaign intentionally replaces the legacy first gym ace.
# Validate its actual postgame Mega roster instead of demanding an obsolete party.
if (root/'fusion_assets/roster155/native_manifest.json').exists():
    import runpy
    runpy.run_path(str(root/'fusion_assets/roster155/test_postgame_fusion_teams.py'), run_name='__main__')
else:
    assert 'Nidoking @ Nidokingite\nLevel: 58' in (root/'src/data/trainers_frlg.party').read_text()
print('PASS: battle integration, protected fossil transaction and Giovanni stone.')

# Exercise the actual defender modifier used by damage and AI calculations.
util=(root/'src/battle_util.c').read_text()
modifier=re.search(r'static inline uq4_12_t GetDefenderAbilitiesModifier\(.*?\n\}',util,re.S).group(0)
ability_names=sorted(set(re.findall(r'ABILITY_\w+',modifier)))
fixture='''
#include <assert.h>
#include <stdio.h>
typedef unsigned int uq4_12_t;
typedef int bool32;
#define TRUE 1
#define FALSE 0
#define UQ_4_12(x) ((uq4_12_t)((x)*4096))
#define TYPE_FIRE 1
struct DamageContext {unsigned abilities[4], holdEffects[4], battlerAtk, battlerDef, moveType, move; uq4_12_t typeEffectivenessModifier; int updateFlags;};
int records;
struct { unsigned fusionDreamTimer; } gFieldTimers;
struct { struct { unsigned fusionGuardSpent; } battlerState[4]; } battleState, *gBattleStruct = &battleState;
int DoesSubstituteBlockMove(unsigned a,unsigned b,unsigned c){return 0;}
int IsBattlerAtMaxHp(unsigned b){return 0;}
int IsMoveMakingContact(unsigned a,unsigned b,unsigned c,unsigned d,unsigned e){return 0;}
int IsSoundMove(unsigned m){return 0;}
int IsBattleMoveSpecial(unsigned m){return 0;}
void RecordAbilityBattle(unsigned b,unsigned a){records++;}
'''
fixture+='\n'.join(f'#define {name} {i+1}' for i,name in enumerate(ability_names))+'\n'+modifier+r'''
int main(void){
 struct DamageContext c={0}; c.battlerDef=1; c.abilities[1]=ABILITY_TEMPERED;
 uq4_12_t effectiveness[]={0,UQ_4_12(0.25),UQ_4_12(0.5),UQ_4_12(1),UQ_4_12(2),UQ_4_12(4)};
 for(unsigned i=0;i<6;i++){
  c.typeEffectivenessModifier=effectiveness[i]; c.updateFlags=0;
  uq4_12_t expected=i<4?UQ_4_12(1):UQ_4_12(0.75);
  assert(GetDefenderAbilitiesModifier(&c)==expected); assert(records==0);
 }
 c.updateFlags=1;c.typeEffectivenessModifier=UQ_4_12(2);
 assert(GetDefenderAbilitiesModifier(&c)==UQ_4_12(0.75));assert(records==1);
 c.abilities[1]=0;assert(GetDefenderAbilitiesModifier(&c)==UQ_4_12(1));
 puts("PASS: actual Tempered damage/AI modifier, neutral/resisted/immune/2x/4x hits and ability recording.");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'tempered.c';p.write_text(fixture)
 subprocess.run(['cc','-std=gnu11','-Wall','-Werror',str(p),'-o',d+'/tempered'],check=True)
 subprocess.run([d+'/tempered'],check=True)

# Actual send-out notice helper: base forms remain silent, permanent Mega forms announce.
message=(root/'src/battle_message.c').read_text()
notice=re.search(r'static void AppendPermanentMegaNotice\(.*?\n\}',message,re.S).group(0)
notice=notice.replace('"\\p"','"\\f"')
fixture=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef unsigned char u8;
enum BattlerId {B0,B1,B2,B3};enum Species {SPECIES_NONE=0,BASE=1,MEGA=2,NUM_SPECIES=3};
#define MON_DATA_SPECIES 1
#define COMPOUND_STRING(x) ((const u8*)(x))
struct Pokemon {enum Species species;} mons[4];
struct SpeciesInfo {int isMegaEvolution;} gSpeciesInfo[3]={{0},{0},{1}};
u8 gDisplayedStringBattle[425];
struct Pokemon* GetBattlerMon(enum BattlerId b){return &mons[b];}
enum Species GetMonData(struct Pokemon*p,int k){return p->species;}
const u8*GetSpeciesName(enum Species s){return (const u8*)"Arcanine";}
void StringAppend(u8*d,const u8*s){strcat((char*)d,(const char*)s);}
'''+notice+r'''
int main(void){
 mons[0].species=BASE;AppendPermanentMegaNotice(0);assert(!gDisplayedStringBattle[0]);
 mons[0].species=MEGA;AppendPermanentMegaNotice(0);assert(strstr((char*)gDisplayedStringBattle,"Arcanine\nhas been Mega Evolved!"));
 memset(gDisplayedStringBattle,0,sizeof(gDisplayedStringBattle));mons[1].species=MEGA;AppendPermanentMegaNotice(1);assert(gDisplayedStringBattle[0]);
 puts("PASS: actual permanent Mega notice for either side; base forms are silent.");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'notice.c';p.write_text(fixture)
 subprocess.run(['cc','-std=gnu11','-Wall','-Werror',str(p),'-o',d+'/notice'],check=True)
 subprocess.run([d+'/notice'],check=True)
