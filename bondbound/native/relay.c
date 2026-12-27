#include "relay.h"
#include <string.h>
const char *const relay_chapters[8]={"First Trial","Crossing Paths","Broken Bridge","The Silent Vault","Storm Relay","Rival's Resolve","The Last Gate","The Severed Bond"};
const char *const relay_story[8]={"Voss: Show me how you work together.","Renn: Show me your new build.","Nia: We cross this bridge together.","A lone guardian blocks the vault.","Ivo: Let us restore the relay.","Renn: I need to know I can trust you.","Renn: I am with you this time.","Nia: Nobody fights alone today."};
const char *const relay_instincts[BB_INST_COUNT]={"None","Counterstep","Resolve","Follow Through","Focused Guard","Steady Hand"};
const char *const relay_items[BB_ITEM_COUNT]={"None","Stance Band","Focus Lens","Guard Clasp","Momentum Charm"};
static void rscreen(BBRelay *r,unsigned n){r->screen=n;r->cursor=0;r->notice="";}
static void rchange(BBRelay *r,int result){if(result==BB_OK){r->dirty=1;r->notice="Updated";}else r->notice=result==BB_LOCKED?"Not unlocked":result==BB_FULL?"No points left":"Not available";}
static unsigned rnext(unsigned x,unsigned n,unsigned k){if(k&R_UP)return (x+n-1)%n;if(k&R_DOWN)return (x+1)%n;return x;}
void relay_open_at(BBRelay *r,const uint8_t save[BB_NATIVE_SAVE_SIZE],uint32_t seed,unsigned site){
 memset(r,0,sizeof(*r));r->rng=seed?seed:1;r->site=site;r->notice="";
 if(save[128]=='R'||save[0]=='B'){if(bb_native_load(&r->c,save)==BB_OK)rscreen(r,site<BB_ENCOUNTER_COUNT&&site==r->c.checkpoint?R_BRIEF:R_HUB);else rscreen(r,R_ERROR);}else rscreen(r,R_CHOOSE);
}
void relay_open(BBRelay *r,const uint8_t save[BB_NATIVE_SAVE_SIZE],uint32_t seed){relay_open_at(r,save,seed,R_SITE_ANY);}
int relay_store(BBRelay *r,uint8_t save[BB_NATIVE_SAVE_SIZE]){if(!r->dirty||r->screen==R_BATTLE)return BB_PENDING;int result=bb_native_save(&r->c,save);if(result==BB_OK)r->dirty=0;return result;}
static void rbegin(BBRelay *r,int practice){if(!practice&&r->site!=R_SITE_ANY&&r->site!=r->c.checkpoint){r->notice="Travel to the next story site";return;}int n=practice?bb_practice_begin(&r->c,&r->e):bb_campaign_begin(&r->c,&r->e,r->c.checkpoint);if(n==BB_OK){rscreen(r,R_BATTLE);r->target=0;}else r->notice=practice?"Practice limit reached":"All relays completed";}
void relay_input(BBRelay *r,unsigned k){
 BBPartner *p=&r->c.player; BBOffer o;unsigned choice;
 if(r->screen==R_EXIT)return;
 if(r->screen==R_ERROR){if(k&R_B)rscreen(r,R_EXIT);return;}
 if(r->screen==R_CHOOSE){r->cursor=rnext(r->cursor,BB_SPECIES_COUNT,k);if(k&R_B)rscreen(r,R_EXIT);else if(k&R_A){bb_campaign_init(&r->c,r->rng,r->cursor);r->dirty=1;rscreen(r,R_HUB);}return;}
 if(r->screen==R_BATTLE){
  r->cursor=rnext(r->cursor,4,k);
  if((k&(R_LEFT|R_RIGHT))&&r->e.battle.count[1]==2)r->target^=1;
  if(k&R_B){p->hp=bb_stat(p,BB_HP);rscreen(r,R_HUB);r->notice="Practice or relay abandoned";return;}
  if(k&R_A){int n=bb_battle_turn(&r->e.battle,r->cursor,r->target,&r->rng);if(n>0){int result=bb_campaign_finish(&r->c,&r->e);rscreen(r,R_RESULT);r->notice=result==BB_OK?"Victory! Progress saved.":"Defeat. You can retry.";r->dirty=1;}else if(n==0)r->notice="Turn complete";}
  return;
 }
 if(r->screen==R_RESULT){if(k&(R_A|R_B))rscreen(r,r->site<BB_ENCOUNTER_COUNT?R_EXIT:R_HUB);return;}
 if(k&R_B){unsigned next=r->screen==R_HUB?R_EXIT:r->screen==R_SLOT?r->source:R_HUB;rscreen(r,next);if(next==R_LIBRARY)r->cursor=1;return;}
 switch(r->screen){
 case R_HUB:
  r->cursor=rnext(r->cursor,8,k);
  if(k&R_A){switch(r->cursor){case 0:if(r->c.checkpoint>=8)r->notice="Story complete";else if(r->site==R_SITE_ANY||r->site==r->c.checkpoint)rscreen(r,R_BRIEF);else r->notice="Travel to the next story site";break;case 1:rscreen(r,R_BUILD);break;case 2:rscreen(r,R_DRAFT);break;case 3:rscreen(r,R_LIBRARY);r->cursor=1;break;case 4:rscreen(r,R_INST);break;case 5:rscreen(r,R_ITEMS);break;case 6:rbegin(r,1);break;case 7:rscreen(r,R_EXIT);break;}}break;
 case R_BRIEF:if(k&R_A)rbegin(r,0);break;
 case R_BUILD:
  r->cursor=rnext(r->cursor,8,k);
  if(r->cursor<6){if(k&R_RIGHT)rchange(r,bb_train(p,r->cursor,1));if(k&R_LEFT)rchange(r,bb_train(p,r->cursor,-1));}
  else if(k&R_A)rchange(r,r->cursor==6?bb_mod(p,!p->mod_on):bb_color(p,!p->color_on));
  break;
 case R_DRAFT:
  r->cursor=rnext(r->cursor,2,k);if((k&R_A)&&bb_move_offer(p,&o)==BB_OK&&o.move[r->cursor]){r->choice=r->cursor;r->source=R_DRAFT;rscreen(r,R_SLOT);}break;
 case R_LIBRARY:
  if(k&(R_UP|R_DOWN)){choice=r->cursor;for(unsigned i=0;i<BB_MOVE_COUNT;i++){choice=k&R_DOWN?1+choice%(BB_MOVE_COUNT-1):1+(choice+BB_MOVE_COUNT-3)%(BB_MOVE_COUNT-1);if(p->learned&(1ull<<choice)){r->cursor=choice;break;}}}
  if((k&R_A)&&(p->learned&(1ull<<r->cursor))){r->choice=r->cursor;r->source=R_LIBRARY;rscreen(r,R_SLOT);}break;
 case R_SLOT:
  r->cursor=rnext(r->cursor,4,k);if(k&R_A){int result=r->source==R_DRAFT?bb_learn(p,r->choice,r->cursor):bb_equip_move(p,r->choice,r->cursor);if(result==BB_OK){unsigned source=r->source;rscreen(r,source);if(source==R_LIBRARY)r->cursor=1;}rchange(r,result);}break;
 case R_INST:
  r->cursor=rnext(r->cursor,2+BB_INST_COUNT*2,k);
  if(k&R_A){if(r->cursor<2){if(bb_instinct_offer(p,&o)==BB_OK){choice=o.move[r->cursor];int result=bb_learn_instinct(p,r->cursor);if(result==BB_OK){if(!p->instincts[0])bb_equip_instinct(p,choice,0);else if(!p->instincts[1])bb_equip_instinct(p,choice,1);}rchange(r,result);}else r->notice="No instinct offer yet";}
   else {choice=r->cursor-2;rchange(r,bb_equip_instinct(p,choice%BB_INST_COUNT,choice/BB_INST_COUNT));}}break;
 case R_ITEMS:
  r->cursor=rnext(r->cursor,BB_ITEM_COUNT,k);if(k&R_A)rchange(r,bb_equip_item(p,r->cursor));break;
 default:break;
 }
}
