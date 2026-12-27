#include "bb.h"
#include <string.h>
/* Prototype numbers: independently authored, deliberately configurable. */
const BBSpecies bb_species[BB_SPECIES_COUNT]={
 {"Morfex","Energy Blades",{90,85,110,75,90,50},{0,30,-35,0,-20,25},{BB_MIND,BB_NONE},{BB_MIND,BB_FIGHT},BB_BULWARK,BB_EDGE},
 {"Ursarok","Ooze Armor",{95,110,85,45,75,90},{0,10,15,0,5,-30},{BB_NORMAL,BB_NONE},{BB_POISON,BB_STEEL},BB_INSTINCT,BB_VENOM},
 {"Solraith","Divine Radiance",{70,40,60,125,110,95},{0,0,0,-15,30,-15},{BB_GHOST,BB_NONE},{BB_GHOST,BB_FAIRY},BB_SPECTRAL,BB_RADIANCE},
 {"Tiderook","Tidal Barrier",{90,80,95,95,90,50},{0,0,0,0,0,0},{BB_WATER,BB_DRAGON},{BB_WATER,BB_DRAGON},BB_TIDAL_WAVE,BB_TIDAL_BARRIER},
 {"Veyrion","Overcharge",{70,75,70,110,70,105},{0,0,-15,20,-15,10},{BB_ELECTRIC,BB_FLYING},{BB_ELECTRIC,BB_FLYING},BB_STORM,BB_OVERCHARGE},
 {"Cindervex","Inferno Cannons",{75,120,75,75,65,90},{0,-45,0,45,0,0},{BB_FIRE,BB_BUG},{BB_FIRE,BB_BUG},BB_EMBER,BB_CANNON},
};
#define ALL 63
#define S(x) (1u<<(x))
#define M(n,t,c,p,a,l,r,s,f) {n,t,c,p,a,l,r,s,f}
const BBMove bb_moves[BB_MOVE_COUNT]={
 M("None",0,0,0,0,0,0,0,0),
 M("Force Tap",BB_NORMAL,BB_PHYSICAL,35,100,1,0,ALL,BB_CONTACT),
 M("Pulse Dart",BB_NORMAL,BB_SPECIAL,35,100,1,0,ALL,BB_PROJECTILE),
 M("Brace",BB_NORMAL,BB_STATUS,0,100,1,0,ALL,BB_GUARD),
 M("Mind Arc",BB_MIND,BB_SPECIAL,45,95,4,0,S(BB_MORFEX)|S(BB_URSAROK),BB_PROJECTILE),
 M("Iron Palm",BB_FIGHT,BB_PHYSICAL,45,95,4,0,S(BB_MORFEX)|S(BB_URSAROK),BB_CONTACT|BB_PUNCH),
 M("Rend",BB_NORMAL,BB_PHYSICAL,50,95,4,0,S(BB_URSAROK)|S(BB_CINDERVEX),BB_CONTACT|BB_SLASH),
 M("Veil Spark",BB_GHOST,BB_SPECIAL,45,95,4,0,S(BB_SOLRAITH),BB_PROJECTILE),
 M("Sea Lance",BB_WATER,BB_SPECIAL,45,95,4,0,S(BB_TIDEROOK),BB_PROJECTILE),
 M("Riptide Claw",BB_DRAGON,BB_PHYSICAL,45,95,4,0,S(BB_TIDEROOK),BB_CONTACT|BB_SLASH),
 M("Volt Dart",BB_ELECTRIC,BB_SPECIAL,45,95,4,0,S(BB_VEYRION),BB_PROJECTILE),
 M("Wing Cut",BB_FLYING,BB_PHYSICAL,45,95,4,0,S(BB_VEYRION),BB_CONTACT|BB_SLASH),
 M("Ember Edge",BB_FIRE,BB_PHYSICAL,45,95,4,0,S(BB_CINDERVEX),BB_CONTACT|BB_SLASH),
 M("Flare Jet",BB_FIRE,BB_SPECIAL,45,95,4,0,S(BB_CINDERVEX),BB_PROJECTILE),
 M("Recenter",BB_NORMAL,BB_STATUS,0,100,5,0,ALL,BB_HEAL),
 M("Quick Jab",BB_NORMAL,BB_PHYSICAL,30,100,5,0,ALL,BB_CONTACT|BB_PUNCH|BB_PRIORITY),
 M("Pressure Pulse",BB_NORMAL,BB_SPECIAL,50,90,8,1,ALL,BB_PROJECTILE|BB_SLOW),
 M("Twin Strike",BB_NORMAL,BB_PHYSICAL,30,90,8,1,ALL,BB_CONTACT|BB_MULTI),
 M("Mind Break",BB_MIND,BB_SPECIAL,65,90,12,1,S(BB_MORFEX),BB_PROJECTILE),
 M("Toxic Rake",BB_POISON,BB_PHYSICAL,65,90,12,1,S(BB_URSAROK),BB_CONTACT|BB_SLASH),
 M("Bright Lance",BB_FAIRY,BB_SPECIAL,65,90,12,1,S(BB_SOLRAITH),BB_PROJECTILE),
 M("Tidal Crash",BB_WATER,BB_PHYSICAL,60,85,12,1,S(BB_TIDEROOK),BB_CONTACT),
 M("Thunder Arc",BB_ELECTRIC,BB_SPECIAL,65,90,12,1,S(BB_VEYRION),BB_PROJECTILE),
 M("Furnace Burst",BB_FIRE,BB_SPECIAL,65,90,12,1,S(BB_CINDERVEX),BB_PROJECTILE),
 M("Shell Strike",BB_STEEL,BB_PHYSICAL,65,90,15,1,S(BB_URSAROK)|S(BB_MORFEX),BB_CONTACT),
 M("Echo Jet",BB_GHOST,BB_SPECIAL,75,85,18,2,S(BB_SOLRAITH),BB_SOUND),
 M("Dragon Surge",BB_DRAGON,BB_SPECIAL,75,85,18,2,S(BB_TIDEROOK),BB_PROJECTILE),
 M("Sky Surge",BB_FLYING,BB_SPECIAL,75,85,18,2,S(BB_VEYRION),BB_PROJECTILE),
 M("Searing Rake",BB_BUG,BB_PHYSICAL,75,85,18,2,S(BB_CINDERVEX),BB_SLASH|BB_CONTACT),
 M("Devastation",BB_NORMAL,BB_PHYSICAL,100,75,26,3,ALL,BB_CONTACT|BB_RECOIL),
 M("Nova Ray",BB_NORMAL,BB_SPECIAL,100,75,26,3,ALL,BB_PROJECTILE|BB_RECOIL),
 M("Quiet Force",BB_NORMAL,BB_SPECIAL,80,90,20,2,ALL,BB_SOUND),
 M("Kite Lunge",BB_NORMAL,BB_PHYSICAL,40,100,7,0,ALL,BB_CONTACT),
 M("Ripple Shot",BB_NORMAL,BB_SPECIAL,45,100,7,0,ALL,BB_PROJECTILE),
 M("Hook Sweep",BB_NORMAL,BB_PHYSICAL,45,90,11,1,ALL,BB_CONTACT|BB_SLOW),
 M("Distant Echo",BB_NORMAL,BB_SPECIAL,55,90,11,1,ALL,BB_SOUND),
 M("Cleaving Rush",BB_FIGHT,BB_PHYSICAL,55,90,15,1,S(BB_MORFEX)|S(BB_URSAROK),BB_CONTACT|BB_SLASH),
 M("Astral Thread",BB_MIND,BB_SPECIAL,60,95,15,1,S(BB_MORFEX)|S(BB_SOLRAITH),BB_PROJECTILE),
 M("Coral Pike",BB_WATER,BB_SPECIAL,65,90,15,1,S(BB_TIDEROOK),BB_PROJECTILE),
 M("Storm Feather",BB_FLYING,BB_SPECIAL,60,95,15,1,S(BB_VEYRION),BB_PROJECTILE),
 M("Cinder Lash",BB_FIRE,BB_PHYSICAL,65,90,15,1,S(BB_CINDERVEX),BB_CONTACT|BB_SLASH),
 M("Venom Volley",BB_POISON,BB_SPECIAL,60,90,15,1,S(BB_URSAROK)|S(BB_CINDERVEX),BB_PROJECTILE),
 M("Driving Blow",BB_NORMAL,BB_PHYSICAL,70,90,23,2,ALL,BB_CONTACT|BB_PUNCH),
 M("Ringing Shot",BB_NORMAL,BB_SPECIAL,70,90,23,2,ALL,BB_PROJECTILE|BB_SOUND),
 M("Rebound",BB_NORMAL,BB_PHYSICAL,80,85,27,2,ALL,BB_CONTACT|BB_RECOIL),
 M("Crest Beam",BB_NORMAL,BB_SPECIAL,85,85,31,2,ALL,BB_PROJECTILE),
 M("Twin Flash",BB_NORMAL,BB_SPECIAL,40,90,27,2,ALL,BB_MULTI|BB_PROJECTILE),
 M("Last Light",BB_NORMAL,BB_SPECIAL,90,85,39,2,ALL,BB_PROJECTILE|BB_RECOIL),
};
#undef M
static unsigned min_u(unsigned a,unsigned b){return a<b?a:b;}
static unsigned max_u(unsigned a,unsigned b){return a>b?a:b;}
uint32_t bb_random(uint32_t *s){uint32_t x=*s?*s:0x6d2b79f5u;x^=x<<13;x^=x>>17;x^=x<<5;return *s=x;}
static uint32_t mix(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
static uint32_t choice_seed(const BBPartner *p,unsigned salt){return mix(p->seed^mix(p->identity)^salt);}
const uint16_t *bb_palette(const BBPartner *p,int back){return bb_palettes[p->species][p->mod_on*2+!!back][p->color_on&&p->bond==100];}
uint8_t bb_ability(const BBPartner *p){return p->mod_on?bb_species[p->species].mod_ability:bb_species[p->species].ability;}
uint8_t bb_type(const BBPartner *p,unsigned i){return i>1?BB_NONE:(p->mod_on?bb_species[p->species].mod_type[i]:bb_species[p->species].type[i]);}
uint16_t bb_stat(const BBPartner *p,unsigned stat){
 if(stat>=BB_STATS||p->species>=BB_SPECIES_COUNT)return 0;
 const BBSpecies *s=&bb_species[p->species];int v=s->stats[stat]+p->variance[stat]+(p->mod_on?s->delta[stat]:0);
 v+=s->stats[stat]*p->training[stat]*2/100;
 if(p->item==BB_STANCE_BAND){if(stat==BB_ATK)v=v*105/100;if(stat==BB_SPA)v=v*95/100;}
 if(p->item==BB_GUARD_CLASP&&stat==BB_SPE)v=v*95/100;
 v=v*p->level*2/100+(stat==BB_HP?p->level+10:5);
 return (uint16_t)(v>0?v:1);
}
static void preserve_hp(BBPartner *p,unsigned old){unsigned now=bb_stat(p,BB_HP);if(p->hp&&old)p->hp=(uint16_t)max_u(1,min_u(now,(p->hp*now+old/2)/old));}
int bb_init(BBPartner *p,uint32_t seed,uint32_t id,uint8_t species){
 if(species>=BB_SPECIES_COUNT)return BB_INVALID;
 memset(p,0,sizeof(*p));p->seed=seed;p->identity=id;p->species=species;p->level=5;
 uint32_t r=choice_seed(p,0x11u);
 /* Ten zero-sum one-point stat transfers, with a 3% cap and no HP variation. */
 for(unsigned i=0;i<10;i++){unsigned a=1+bb_random(&r)%5,b=1+bb_random(&r)%5;
  if(a!=b&&p->variance[a]<(int)(bb_species[species].stats[a]*3/100)&&p->variance[b]>-(int)(bb_species[species].stats[b]*3/100)){p->variance[a]++;p->variance[b]--;}}
 p->mod_unlock_level=9+bb_random(&r)%8;p->next_move_level=7;
 p->moves[0]=1;p->moves[1]=species==BB_URSAROK?4:2;p->moves[2]=3;p->learned=(1ull<<1)|(1ull<<p->moves[1])|(1ull<<3);
 /* Type-matched starter attack, never an empty/ineffective initial loadout. */
 unsigned m=species==BB_MORFEX?4:species==BB_URSAROK?6:species==BB_SOLRAITH?7:species==BB_TIDEROOK?8:species==BB_VEYRION?10:12;
 p->moves[3]=m;p->learned|=1ull<<m;p->hp=bb_stat(p,BB_HP);return BB_OK;
}
unsigned bb_training_left(const BBPartner *p){unsigned n=p->level/5;for(unsigned i=0;i<BB_STATS;i++){if(p->training[i]>n)return 0;n-=p->training[i];}return n;}
int bb_train(BBPartner *p,unsigned s,int d){if(s>=BB_STATS||(d!=1&&d!=-1))return BB_INVALID;if(d==1&&(!bb_training_left(p)||p->training[s]>=4))return BB_FULL;if(d==-1&&!p->training[s])return BB_INVALID;unsigned hp=bb_stat(p,BB_HP);p->training[s]=(uint8_t)(p->training[s]+d);preserve_hp(p,hp);return BB_OK;}
int bb_mod(BBPartner *p,int on){if(on&&!p->mod_unlocked)return BB_LOCKED;unsigned hp=bb_stat(p,BB_HP);p->mod_on=!!on;preserve_hp(p,hp);return BB_OK;}
int bb_color(BBPartner *p,int on){if(on&&p->bond<100)return BB_LOCKED;p->color_on=!!on;return BB_OK;}
void bb_award_bond(BBPartner *p,unsigned event,unsigned amount){if(event>=64||(p->bond_events&(1ull<<event)))return;p->bond_events|=1ull<<event;p->bond=(uint8_t)(p->bond+min_u(amount,100u-p->bond));}
void bb_level(BBPartner *p,unsigned lv){unsigned hp=bb_stat(p,BB_HP);p->level=(uint8_t)max_u(p->level,min_u(lv,BB_MAX_LEVEL));if(p->level>=p->mod_unlock_level)p->mod_unlocked=1;preserve_hp(p,hp);}
void bb_xp(BBPartner *p,unsigned n){while(n&&p->level<BB_MAX_LEVEL){unsigned threshold=p->level*12u,remaining=threshold-p->xp;if(n<remaining){p->xp+=(uint16_t)n;return;}n-=remaining;p->xp=0;bb_level(p,p->level+1);}if(p->level==BB_MAX_LEVEL)p->xp=0;}
static int has_move(const BBPartner *p,unsigned m){return m<BB_MOVE_COUNT&&m&&(p->learned&(1ull<<m));}
int bb_move_offer(const BBPartner *p,BBOffer *out){
 if(!out||p->level<p->next_move_level||p->next_move_level>BB_MAX_LEVEL)return BB_LOCKED;
 uint32_t r=choice_seed(p,0x301u+p->offer_index*0x9e37u);
 unsigned milestone=p->next_move_level;
 for(unsigned j=0;j<2;j++){unsigned candidates[BB_MOVE_COUNT],weights[BB_MOVE_COUNT],count=0,total=0;
  unsigned rare=bb_random(&r)%1000,epic=rare<(milestone<20?5u:milestone*2u);
  for(unsigned m=1;m<BB_MOVE_COUNT;m++){const BBMove *v=&bb_moves[m];if(has_move(p,m)||!(v->species&(1u<<p->species))||(j&&m==out->move[0]))continue;
   if((v->rarity==3&&!epic)||(v->min_level>milestone&&!(v->rarity==3&&epic)))continue;
   unsigned w=v->rarity==3?10000:v->rarity==2?2:v->rarity==1?4:8;
   if(j&&v->category!=bb_moves[out->move[0]].category)w*=2;
   candidates[count]=m;weights[count++]=w;total+=w;
  }
  if(!count){out->move[j]=0;continue;}
  unsigned pos=bb_random(&r)%total,k=0;while(pos>=weights[k])pos-=weights[k++];out->move[j]=(uint8_t)candidates[k];
 }
 return out->move[0]?BB_OK:BB_FULL;
}
int bb_equip_move(BBPartner *p,unsigned m,unsigned slot){if(slot>=BB_SLOTS||!has_move(p,m))return BB_INVALID;for(unsigned i=0;i<BB_SLOTS;i++)if(i!=slot&&p->moves[i]==m)return BB_INVALID;p->moves[slot]=(uint8_t)m;return BB_OK;}
int bb_learn(BBPartner *p,unsigned choice,unsigned slot){BBOffer o;if(choice>1||slot>=BB_SLOTS||bb_move_offer(p,&o)!=BB_OK||!o.move[choice])return BB_INVALID;unsigned m=o.move[choice];p->learned|=1ull<<m;p->moves[slot]=(uint8_t)m;p->offer_index++;p->next_move_level=(uint8_t)min_u(51,p->next_move_level+4);return BB_OK;}
int bb_instinct_offer(const BBPartner *p,BBOffer *o){if(!o||p->instinct_offer_index>=3||p->bond<(p->instinct_offer_index+1)*25)return BB_LOCKED;uint8_t pool[BB_INST_COUNT];unsigned n=0;for(unsigned i=1;i<BB_INST_COUNT;i++)if(!(p->instincts_known&(1u<<i)))pool[n++]=(uint8_t)i;uint32_t r=choice_seed(p,0x510u+p->instinct_offer_index);unsigned j=bb_random(&r)%n;o->move[0]=pool[j];pool[j]=pool[--n];o->move[1]=pool[bb_random(&r)%n];return BB_OK;}
int bb_learn_instinct(BBPartner *p,unsigned c){BBOffer o;if(c>1||bb_instinct_offer(p,&o)!=BB_OK)return BB_INVALID;p->instincts_known|=1u<<o.move[c];p->instinct_offer_index++;return BB_OK;}
/* Counterstep and Steady Hand share tactics category. */
static unsigned inst_category(unsigned i){return i==BB_STEADY_HAND?BB_COUNTERSTEP:i;}
int bb_equip_instinct(BBPartner *p,unsigned i,unsigned slot){if(slot>=2||i>=BB_INST_COUNT||(i&&!(p->instincts_known&(1u<<i))))return BB_INVALID;if(i&&p->bond<(slot?50:25))return BB_LOCKED;if(i&&p->instincts[1-slot]&&inst_category(i)==inst_category(p->instincts[1-slot]))return BB_INVALID;p->instincts[slot]=(uint8_t)i;return BB_OK;}
void bb_unlock_item(BBPartner *p,unsigned i){if(i<BB_ITEM_COUNT)p->items_owned|=1u<<i;}
int bb_equip_item(BBPartner *p,unsigned i){if(i>=BB_ITEM_COUNT||(i&&!(p->items_owned&(1u<<i))))return BB_LOCKED;unsigned hp=bb_stat(p,BB_HP);p->item=(uint8_t)i;preserve_hp(p,hp);return BB_OK;}
/* Every matchup not explicitly listed is neutral. Units: 0, 1/2, 1, 2. */
static unsigned effectiveness(unsigned a,unsigned d){
 if(!d)return 2;
 switch(a){
 case BB_NORMAL: if(d==BB_GHOST)return 0;if(d==BB_STEEL)return 1;break;
 case BB_MIND: if(d==BB_FIGHT||d==BB_POISON)return 4;if(d==BB_MIND||d==BB_STEEL)return 1;break;
 case BB_FIGHT: if(d==BB_NORMAL||d==BB_STEEL)return 4;if(d==BB_GHOST)return 0;if(d==BB_POISON||d==BB_FLYING||d==BB_BUG||d==BB_FAIRY||d==BB_MIND)return 1;break;
 case BB_POISON: if(d==BB_FAIRY)return 4;if(d==BB_STEEL)return 0;if(d==BB_POISON||d==BB_GHOST)return 1;break;
 case BB_STEEL: if(d==BB_FAIRY)return 4;if(d==BB_FIRE||d==BB_WATER||d==BB_ELECTRIC||d==BB_STEEL)return 1;break;
 case BB_GHOST: if(d==BB_GHOST||d==BB_MIND)return 4;if(d==BB_NORMAL)return 0;break;
 case BB_FAIRY: if(d==BB_DRAGON||d==BB_FIGHT)return 4;if(d==BB_FIRE||d==BB_POISON||d==BB_STEEL)return 1;break;
 case BB_WATER: if(d==BB_FIRE)return 4;if(d==BB_WATER||d==BB_DRAGON)return 1;break;
 case BB_DRAGON: if(d==BB_DRAGON)return 4;if(d==BB_FAIRY)return 0;if(d==BB_STEEL)return 1;break;
 case BB_ELECTRIC: if(d==BB_WATER||d==BB_FLYING)return 4;if(d==BB_ELECTRIC||d==BB_DRAGON)return 1;break;
 case BB_FLYING: if(d==BB_BUG||d==BB_FIGHT)return 4;if(d==BB_ELECTRIC||d==BB_STEEL)return 1;break;
 case BB_FIRE: if(d==BB_BUG||d==BB_STEEL)return 4;if(d==BB_FIRE||d==BB_WATER||d==BB_DRAGON)return 1;break;
 case BB_BUG: if(d==BB_MIND)return 4;if(d==BB_FIGHT||d==BB_FIRE||d==BB_FAIRY||d==BB_STEEL||d==BB_GHOST||d==BB_POISON||d==BB_FLYING)return 1;break;
 }
 return 2;
}
static int instinct(const BBPartner *p,unsigned i){return p->instincts[0]==i||p->instincts[1]==i;}
void bb_fighter_init(BBFighter *f,BBPartner *p){
 memset(f,0,sizeof(*f));f->partner=p;f->max_hp=bb_stat(p,BB_HP);f->hp=(uint16_t)min_u(p->hp,f->max_hp);f->wave=bb_ability(p)==BB_TIDAL_WAVE;f->barrier=bb_ability(p)==BB_TIDAL_BARRIER;f->resolve=instinct(p,BB_RESOLVE);f->clasp=p->item==BB_GUARD_CLASP;f->last_category=255;
}
static unsigned accuracy(const BBFighter *a,const BBMove *m,int wave){
 unsigned ac=m->accuracy;if((m->tags&BB_PROJECTILE)&&instinct(a->partner,BB_STEADY_HAND))ac=min_u(100,ac+5);
 if((m->tags&BB_PROJECTILE)&&a->partner->item==BB_FOCUS_LENS)ac=min_u(100,ac+5);
 if(m->category==BB_STATUS&&a->focus)ac=min_u(100,ac+5);
 return wave?ac*70/100:ac;
}
static unsigned attack_damage(const BBFighter *a,const BBFighter *d,const BBMove *m,int tidal){
 unsigned atk=bb_stat(a->partner,m->category==BB_PHYSICAL?BB_ATK:BB_SPA),def=bb_stat(d->partner,m->category==BB_PHYSICAL?BB_DEF:BB_SPD);
 unsigned n=((2*a->partner->level/5+2)*m->power*atk/max_u(1,def))/50+2;
 unsigned stab=tidal||m->type==bb_type(a->partner,0)||m->type==bb_type(a->partner,1);
 unsigned type=tidal?8:effectiveness(m->type,bb_type(d->partner,0))*effectiveness(m->type,bb_type(d->partner,1));
 if(!type)return 0;
 n=n*(stab?3:2)*type/8;
 if(instinct(a->partner,BB_FOLLOW_THROUGH)&&a->last_category!=255&&a->last_category!=m->category&&a->last_category!=BB_STATUS)n=n*110/100;
 if(a->partner->item==BB_MOMENTUM_CHARM&&a->last_move&&!(bb_moves[a->last_move].tags&m->tags))n=n*105/100;
 if(a->partner->item==BB_FOCUS_LENS&&m->category==BB_PHYSICAL)n=n*95/100;
 if(bb_ability(a->partner)==BB_EDGE&&(m->tags&BB_SLASH))n=n*110/100;
 if(bb_ability(a->partner)==BB_CANNON&&(m->tags&BB_PROJECTILE))n=n*105/100;
 if(bb_ability(a->partner)==BB_EMBER&&(m->tags&BB_SLASH))n=n*105/100;
 return max_u(n,1);
}
BBResult bb_attack(BBFighter *a,BBFighter *d,unsigned id,uint32_t *rng){
 BBResult r={0,0,0};if(!a||!d||!rng||!a->hp||!id||id>=BB_MOVE_COUNT||!has_move(a->partner,id))return r;
 int active=0;for(unsigned i=0;i<BB_SLOTS;i++)if(a->partner->moves[i]==id)active=1;if(!active)return r;
 const BBMove *m=&bb_moves[id];int wave=m->category!=BB_STATUS&&a->wave;
 if(wave){a->wave=0;r.events|=BB_EVENT_WAVE;}
 unsigned ac=accuracy(a,m,wave);a->focus=0;
 if(bb_random(rng)%100>=ac){r.events|=BB_EVENT_MISS;if(instinct(d->partner,BB_COUNTERSTEP))d->initiative=1;return r;}
 if(m->category==BB_STATUS){if(m->tags&BB_GUARD){a->guard=1;if(instinct(a->partner,BB_FOCUSED_GUARD))a->focus=1;r.events|=BB_EVENT_GUARD;}
  if(m->tags&BB_HEAL){unsigned h=min_u(a->max_hp-a->hp,max_u(1,a->max_hp/4));a->hp+=h;r.events|=BB_EVENT_HEAL;}
  a->last_category=m->category;a->last_move=(uint8_t)id;return r;}
 if(!d->hp)return r;
 unsigned hits=(m->tags&BB_MULTI)?2:1;
 for(unsigned i=0;i<hits&&d->hp;i++){unsigned n=attack_damage(a,d,m,wave&&i==0);
  if(!n)continue;
  if(d->barrier){d->barrier=0;r.events|=BB_EVENT_BARRIER;r.hits++;continue;}
  if(d->guard){d->guard=0;n=max_u(1,n/2);r.events|=BB_EVENT_GUARD;}
  if(d->resolve&&d->hp*3<=d->max_hp){d->resolve=0;n=max_u(1,n*75/100);r.events|=BB_EVENT_RESOLVE;}
  if(d->clasp){d->clasp=0;n=max_u(1,n*90/100);}
  n=min_u(n,d->hp);d->hp-=n;r.damage+=(uint16_t)n;r.hits++;
 }
 if(r.damage&&(m->tags&BB_SLOW))d->slow=1;
 if(r.damage&&(m->tags&BB_RECOIL))a->hp-=(uint16_t)min_u(a->hp,max_u(1,r.damage/4));
 if(!d->hp||!a->hp)r.events|=BB_EVENT_FAINT;
 a->last_category=m->category;a->last_move=(uint8_t)id;return r;
}
unsigned bb_ai_move(const BBFighter *a,const BBFighter *d){
 unsigned best=0,score=0;for(unsigned i=0;i<BB_SLOTS;i++){unsigned id=a->partner->moves[i];if(!id)continue;const BBMove *m=&bb_moves[id];unsigned s=0;
 if(m->category==BB_STATUS){if(m->tags&BB_HEAL&&a->hp*3<a->max_hp)s=a->max_hp*15;if(m->tags&BB_GUARD&&a->hp*4<a->max_hp&&!a->guard)s=20;}
 else s=attack_damage(a,d,m,a->wave)*accuracy(a,m,a->wave);
 if(s>score){score=s;best=i;}}
 return best;
}
int bb_battle_init(BBBattle *b,BBPartner *player,BBPartner *ally,BBPartner *enemy,BBPartner *enemy_ally){
 if(!b||!player||!enemy||!player->hp||!enemy->hp||(ally&&!ally->hp)||(enemy_ally&&!enemy_ally->hp))return BB_INVALID;
 memset(b,0,sizeof(*b));b->count[0]=ally?2:1;b->count[1]=enemy_ally?2:1;bb_fighter_init(&b->side[0][0],player);bb_fighter_init(&b->side[1][0],enemy);
 if(ally)bb_fighter_init(&b->side[0][1],ally);
 if(enemy_ally)bb_fighter_init(&b->side[1][1],enemy_ally);
 return BB_OK;
}
static int living(BBBattle *b,unsigned s){for(unsigned i=0;i<b->count[s];i++)if(b->side[s][i].hp)return 1;return 0;}
int bb_battle_turn(BBBattle *b,unsigned slot,unsigned target,uint32_t *rng){
 if(!b||!rng||slot>=BB_SLOTS||target>=b->count[1]||!living(b,0)||!living(b,1))return -1;
 if(b->side[0][0].hp&&!b->side[0][0].partner->moves[slot])return -1;
 struct action{unsigned side,i,slot,target,speed;} order[4];unsigned n=0;
 for(unsigned s=0;s<2;s++)for(unsigned i=0;i<b->count[s];i++){BBFighter *f=&b->side[s][i];if(!f->hp)continue;
  unsigned t=(s==0&&i==0)?target:0;if(!b->side[1-s][t].hp)t=1-t;
  unsigned m=(s==0&&i==0)?slot:bb_ai_move(f,&b->side[1-s][t]);
  unsigned id=f->partner->moves[m],speed=bb_stat(f->partner,BB_SPE);
  if(f->slow){speed=speed*75/100;f->slow=0;}if(f->initiative){speed+=20;f->initiative=0;}if(bb_moves[id].tags&BB_PRIORITY)speed+=1000;
  order[n++]=(struct action){s,i,m,t,speed};
 }
 for(unsigned i=1;i<n;i++){struct action a=order[i];unsigned j=i;while(j&&order[j-1].speed<a.speed){order[j]=order[j-1];j--;}order[j]=a;}
 for(unsigned k=0;k<n;k++){struct action a=order[k];BBFighter *f=&b->side[a.side][a.i];if(!f->hp||!living(b,1-a.side))continue;
  unsigned t=a.target;if(!b->side[1-a.side][t].hp)t=1-t;
  bb_attack(f,&b->side[1-a.side][t],f->partner->moves[a.slot],rng);}
 b->turn++;for(unsigned s=0;s<2;s++)for(unsigned i=0;i<b->count[s];i++)b->side[s][i].partner->hp=b->side[s][i].hp;
 if(!living(b,0)&&!living(b,1))return 3;
 if(!living(b,1))return 1;
 if(!living(b,0))return 2;
 return 0;
}
static void grow_npc(BBPartner *p,unsigned checkpoint,unsigned preference){
 bb_level(p,5+checkpoint*3);bb_award_bond(p,checkpoint,12+checkpoint);
 while(bb_training_left(p)){unsigned s=preference==0?BB_ATK:preference==1?BB_SPD:BB_SPA;if(bb_train(p,s,1)!=BB_OK){for(s=0;s<BB_STATS;s++)if(bb_train(p,s,1)==BB_OK)break;if(s==BB_STATS)break;}}
 BBOffer o;while(bb_move_offer(p,&o)==BB_OK){unsigned pick=0;if(o.move[1]&&bb_moves[o.move[1]].category==preference%2)pick=1;if(bb_learn(p,pick,p->offer_index%BB_SLOTS)!=BB_OK)break;}
 while(bb_instinct_offer(p,&o)==BB_OK){unsigned pick=preference%2;if(bb_learn_instinct(p,pick)!=BB_OK)break;for(unsigned i=0;i<2;i++)if(!p->instincts[i]&&bb_equip_instinct(p,o.move[pick],i)==BB_OK)break;}
 if(p->mod_unlocked&&(choice_seed(p,0x123u)%3))bb_mod(p,1);
 if(checkpoint>=3){unsigned item=1+preference%4;bb_unlock_item(p,item);bb_equip_item(p,item);}
 if(p->bond==100)bb_color(p,1);
 p->hp=bb_stat(p,BB_HP);
}
void bb_campaign_init(BBCampaign *c,uint32_t seed,unsigned starter){
 if(starter>=BB_SPECIES_COUNT)starter=0;
 memset(c,0,sizeof(*c));c->seed=seed;bb_init(&c->player,seed,1,starter);
 unsigned avail[BB_SPECIES_COUNT-1],n=0;for(unsigned i=0;i<BB_SPECIES_COUNT;i++)if(i!=starter)avail[n++]=i;
 uint32_t r=mix(seed^0x5ea123u);
 for(unsigned i=n-1;i;i--){unsigned j=bb_random(&r)%(i+1),temp=avail[i];avail[i]=avail[j];avail[j]=temp;}
 bb_init(&c->rival,seed,2,avail[0]);bb_init(&c->friend_partner,seed,3,avail[1]);bb_init(&c->ally,seed,4,avail[2]);
}
void bb_campaign_checkpoint(BBCampaign *c,unsigned cp){cp=min_u(cp,11);while(c->checkpoint<cp){unsigned n=++c->checkpoint;grow_npc(&c->rival,n,0);grow_npc(&c->friend_partner,n,1);grow_npc(&c->ally,n,2);}}
/* Original progression slice: sequential, dedicated paired encounters.
 * Active encounter state is ephemeral; only completed checkpoint rewards persist.
 * Story/overworld adapters choose when to call these; no old maps or scripts. */
static const struct {uint8_t level,paired,companion,rival;} encounters[BB_ENCOUNTER_COUNT]={
 {3,0,0,0},{6,0,0,1},{8,1,1,0},{12,0,0,0},{16,1,2,0},{21,0,0,1},{25,1,3,0},{31,1,1,0}
};
unsigned bb_campaign_battle_party(unsigned i){return i<BB_ENCOUNTER_COUNT?(encounters[i].paired?2:1):0;}
static unsigned encounter_species(unsigned seed,unsigned avoid,unsigned salt){unsigned x=mix(seed+salt)% (BB_SPECIES_COUNT-1);return x>=avoid?x+1:x;}
int bb_campaign_begin(BBCampaign *c,BBEncounter *e,unsigned i){
 if(!c||!e||i>=BB_ENCOUNTER_COUNT||i!=c->checkpoint)return BB_INVALID;
 memset(e,0,sizeof(*e));e->index=i;unsigned lv=encounters[i].level;
 if(encounters[i].rival)e->enemies[0]=c->rival;
 else {bb_init(&e->enemies[0],c->seed,100+i*2,encounter_species(c->seed,c->player.species,i));if(i){bb_level(&e->enemies[0],max_u(5,lv));grow_npc(&e->enemies[0],i,0);}else {e->enemies[0].level=3;}}
 e->enemies[0].hp=bb_stat(&e->enemies[0],BB_HP);
 BBPartner *ally=NULL,*other=NULL;
 if(encounters[i].paired){
  BBPartner *p=encounters[i].companion==1?&c->friend_partner:encounters[i].companion==2?&c->ally:&c->rival;
  e->allied_copy=*p;e->allied_copy.hp=bb_stat(&e->allied_copy,BB_HP);ally=&e->allied_copy;
  bb_init(&e->enemies[1],c->seed,101+i*2,encounter_species(c->seed,e->enemies[0].species,i+99));
  bb_level(&e->enemies[1],max_u(5,lv));grow_npc(&e->enemies[1],i,2);e->enemies[1].hp=bb_stat(&e->enemies[1],BB_HP);other=&e->enemies[1];
 }
 c->player.hp=bb_stat(&c->player,BB_HP);
 return bb_battle_init(&e->battle,&c->player,ally,&e->enemies[0],other);
}
unsigned bb_practice_cap(const BBCampaign *c){return min_u(5+4*c->checkpoint+3,BB_MAX_LEVEL);}
int bb_practice_begin(BBCampaign *c,BBEncounter *e){
 if(!c||!e||c->player.level>=bb_practice_cap(c))return BB_LOCKED;
 memset(e,0,sizeof(*e));e->index=255;unsigned s=encounter_species(c->seed,c->player.species,500+c->player.level);
 bb_init(&e->enemies[0],c->seed,999,s);bb_level(&e->enemies[0],max_u(5,c->player.level-2));e->enemies[0].hp=bb_stat(&e->enemies[0],BB_HP);
 c->player.hp=bb_stat(&c->player,BB_HP);return bb_battle_init(&e->battle,&c->player,NULL,&e->enemies[0],NULL);
}
int bb_campaign_finish(BBCampaign *c,BBEncounter *e){
 if(!c||!e||e->finished||(e->index!=255&&e->index!=c->checkpoint))return BB_INVALID;
 int won=living(&e->battle,0)&&!living(&e->battle,1),lost=!living(&e->battle,0);
 if(!won&&!lost)return BB_PENDING;
 e->finished=1;
 if(!won){c->player.hp=bb_stat(&c->player,BB_HP);return BB_LOCKED;}
 if(e->index==255){if(c->player.level<bb_practice_cap(c))bb_xp(&c->player,c->player.level*12u-c->player.xp);c->player.hp=bb_stat(&c->player,BB_HP);return BB_OK;}
 bb_award_bond(&c->player,32+e->index,13);
 /* Prototype slice has a small number of major encounters; 4 levels per clear. */
 unsigned growth=0;for(unsigned lv=c->player.level;lv<min_u(c->player.level+4u,BB_MAX_LEVEL);lv++)growth+=lv*12u;
 bb_xp(&c->player,growth);
 if(e->index==2)bb_unlock_item(&c->player,BB_STANCE_BAND);
 if(e->index==4)bb_unlock_item(&c->player,BB_FOCUS_LENS);
 if(e->index==6){bb_unlock_item(&c->player,BB_GUARD_CLASP);bb_unlock_item(&c->player,BB_MOMENTUM_CHARM);}
 bb_campaign_checkpoint(c,e->index+1);c->player.hp=bb_stat(&c->player,BB_HP);return BB_OK;
}
/* Stable little-endian save payload, checksum and field validation. */
static uint32_t hash(const uint8_t *p,unsigned n){uint32_t h=2166136261u;while(n--)h=(h^*p++)*16777619u;return h;}
static void put(uint8_t **p,uint64_t v,unsigned n){while(n--){*(*p)++=(uint8_t)v;v>>=8;}}
static uint64_t get(const uint8_t **p,unsigned n){uint64_t v=0;for(unsigned i=0;i<n;i++)v|=(uint64_t)*(*p)++<<(8*i);return v;}
int bb_save(const BBPartner *p,uint8_t out[BB_SAVE_BYTES]){
 if(!p||!out)return BB_INVALID;
 memset(out,0,BB_SAVE_BYTES);memcpy(out,"BBP1",4);uint8_t *q=out+4;
 #define PUT(f,n) put(&q,p->f,n)
 PUT(seed,4);PUT(identity,4);PUT(learned,8);PUT(bond_events,8);PUT(xp,2);PUT(hp,2);
 for(unsigned i=0;i<BB_STATS;i++)put(&q,(uint8_t)p->variance[i],1);
 PUT(species,1);PUT(level,1);PUT(bond,1);PUT(mod_unlocked,1);PUT(mod_on,1);PUT(mod_unlock_level,1);PUT(color_on,1);
 for(unsigned i=0;i<BB_STATS;i++)put(&q,p->training[i],1);
 for(unsigned i=0;i<BB_SLOTS;i++)put(&q,p->moves[i],1);
 PUT(offer_index,1);PUT(next_move_level,1);PUT(instincts_known,1);PUT(instincts[0],1);PUT(instincts[1],1);PUT(instinct_offer_index,1);PUT(item,1);PUT(items_owned,1);
 #undef PUT
 q=out+BB_SAVE_BYTES-4;put(&q,hash(out,BB_SAVE_BYTES-4),4);return BB_OK;
}
int bb_load(BBPartner *p,const uint8_t in[BB_SAVE_BYTES]){
 if(!p||!in||memcmp(in,"BBP1",4))return BB_INVALID;
 const uint8_t *q=in+BB_SAVE_BYTES-4;if(get(&q,4)!=hash(in,BB_SAVE_BYTES-4))return BB_INVALID;
 BBPartner t;memset(&t,0,sizeof(t));q=in+4;
 #define GET(f,n) t.f=get(&q,n)
 GET(seed,4);GET(identity,4);GET(learned,8);GET(bond_events,8);GET(xp,2);GET(hp,2);
 for(unsigned i=0;i<BB_STATS;i++)t.variance[i]=(int8_t)get(&q,1);
 GET(species,1);GET(level,1);GET(bond,1);GET(mod_unlocked,1);GET(mod_on,1);GET(mod_unlock_level,1);GET(color_on,1);
 for(unsigned i=0;i<BB_STATS;i++)t.training[i]=(uint8_t)get(&q,1);
 for(unsigned i=0;i<BB_SLOTS;i++)t.moves[i]=(uint8_t)get(&q,1);
 GET(offer_index,1);GET(next_move_level,1);GET(instincts_known,1);GET(instincts[0],1);GET(instincts[1],1);GET(instinct_offer_index,1);GET(item,1);GET(items_owned,1);
 #undef GET
 if(t.species>=BB_SPECIES_COUNT||t.level<5||t.level>BB_MAX_LEVEL||t.bond>100||t.mod_on>1||t.mod_unlocked>1||t.color_on>1||(!t.mod_unlocked&&t.mod_on)||(t.bond<100&&t.color_on)||t.mod_unlock_level<9||t.mod_unlock_level>16||t.mod_unlocked!=(t.level>=t.mod_unlock_level)||t.item>=BB_ITEM_COUNT||(t.item&&!(t.items_owned&(1u<<t.item)))||t.hp>bb_stat(&t,BB_HP)||t.next_move_level<7||t.next_move_level>51||t.instinct_offer_index>3||t.xp>=t.level*12u)return BB_INVALID;
 unsigned total=0;for(unsigned i=0;i<BB_STATS;i++){if(t.training[i]>4||t.variance[i]<-4||t.variance[i]>4)return BB_INVALID;total+=t.training[i];}if(total>t.level/5)return BB_INVALID;
 for(unsigned i=0;i<BB_SLOTS;i++){if(t.moves[i]&&!has_move(&t,t.moves[i]))return BB_INVALID;for(unsigned j=i+1;j<BB_SLOTS;j++)if(t.moves[i]&&t.moves[i]==t.moves[j])return BB_INVALID;}
 for(unsigned i=0;i<2;i++)if(t.instincts[i]>=BB_INST_COUNT||(t.instincts[i]&&!(t.instincts_known&(1u<<t.instincts[i]))))return BB_INVALID;
 *p=t;return BB_OK;
}
int bb_campaign_save(const BBCampaign *c,uint8_t out[BB_CAMPAIGN_SAVE_BYTES]){
 if(!c||!out)return BB_INVALID;
 memset(out,0,BB_CAMPAIGN_SAVE_BYTES);memcpy(out,"BBC1",4);uint8_t *q=out+4;put(&q,c->checkpoint,1);put(&q,c->seed,4);
 const BBPartner *p[]={&c->player,&c->rival,&c->friend_partner,&c->ally};
 for(unsigned i=0;i<4;i++){if(bb_save(p[i],q)!=BB_OK)return BB_INVALID;q+=BB_SAVE_BYTES;}put(&q,hash(out,BB_CAMPAIGN_SAVE_BYTES-4),4);return BB_OK;
}
int bb_campaign_load(BBCampaign *c,const uint8_t in[BB_CAMPAIGN_SAVE_BYTES]){
 if(!c||!in||memcmp(in,"BBC1",4))return BB_INVALID;
 const uint8_t *q=in+BB_CAMPAIGN_SAVE_BYTES-4;if(get(&q,4)!=hash(in,BB_CAMPAIGN_SAVE_BYTES-4))return BB_INVALID;
 BBCampaign t;memset(&t,0,sizeof(t));q=in+4;t.checkpoint=(uint8_t)get(&q,1);t.seed=(uint32_t)get(&q,4);if(t.checkpoint>11)return BB_INVALID;
 BBPartner *p[]={&t.player,&t.rival,&t.friend_partner,&t.ally};
 for(unsigned i=0;i<4;i++){if(bb_load(p[i],q)!=BB_OK||p[i]->seed!=t.seed||p[i]->identity!=i+1)return BB_INVALID;q+=BB_SAVE_BYTES;}
 *c=t;return BB_OK;
}
