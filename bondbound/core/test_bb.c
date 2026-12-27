#include "bb.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned count;
#define CHECK(x) do { assert(x); count++; } while(0)
static void hp(BBPartner *p){p->hp=bb_stat(p,BB_HP);}
static void give(BBPartner *p,unsigned m,unsigned slot){p->learned|=1ull<<m;CHECK(bb_equip_move(p,m,slot)==BB_OK);}
static uint32_t roll_for(unsigned target,int less){for(uint32_t i=1;i<100000;i++){uint32_t r=i;unsigned roll=bb_random(&r)%100;if((less&&roll<target)||(!less&&roll>=target))return i;}assert(0);return 1;}
static void test_partner(void){
 for(unsigned s=0;s<BB_SPECIES_COUNT;s++)for(unsigned seed=0;seed<100;seed++){
  BBPartner p,q;uint8_t bytes[BB_SAVE_BYTES],bytes2[BB_SAVE_BYTES];CHECK(bb_init(&p,seed,1,s)==BB_OK);
  CHECK(p.hp>0&&p.hp==bb_stat(&p,BB_HP));CHECK(p.mod_unlock_level>=9&&p.mod_unlock_level<=16);
  CHECK(bb_mod(&p,1)==BB_LOCKED);CHECK(bb_color(&p,1)==BB_LOCKED);
  CHECK(bb_training_left(&p)==1);CHECK(bb_train(&p,BB_ATK,1)==BB_OK);CHECK(bb_train(&p,BB_DEF,1)==BB_FULL);
  CHECK(bb_train(&p,BB_ATK,-1)==BB_OK);
  bb_level(&p,7);BBOffer a,b;CHECK(bb_move_offer(&p,&a)==BB_OK);CHECK(a.move[0]&&a.move[1]&&a.move[0]!=a.move[1]);
  CHECK(bb_save(&p,bytes)==BB_OK);CHECK(bb_load(&q,bytes)==BB_OK);
  CHECK(bb_move_offer(&q,&b)==BB_OK);CHECK(!memcmp(&a,&b,sizeof a));CHECK(bb_learn(&p,0,1)==BB_OK);CHECK(bb_learn(&q,0,1)==BB_OK);
  CHECK(p.moves[1]==a.move[0]&&q.moves[1]==a.move[0]);CHECK(bb_move_offer(&p,&a)==BB_LOCKED);
  bb_level(&p,p.mod_unlock_level);uint64_t learned=p.learned;uint8_t moves[BB_SLOTS];memcpy(moves,p.moves,BB_SLOTS);
  unsigned oldhp=p.hp;p.hp/=2;CHECK(bb_mod(&p,1)==BB_OK);CHECK(p.hp>0&&p.hp<bb_stat(&p,BB_HP));CHECK(p.learned==learned&&!memcmp(moves,p.moves,BB_SLOTS));CHECK(bb_mod(&p,0)==BB_OK);CHECK(p.hp<oldhp);
  bb_award_bond(&p,1,25);bb_award_bond(&p,1,25);CHECK(p.bond==25);CHECK(bb_instinct_offer(&p,&a)==BB_OK);CHECK(a.move[0]!=a.move[1]);CHECK(bb_learn_instinct(&p,0)==BB_OK);CHECK(bb_equip_instinct(&p,a.move[0],0)==BB_OK);CHECK(bb_equip_instinct(&p,a.move[0],1)==BB_LOCKED);
  bb_award_bond(&p,2,75);CHECK(p.bond==100);CHECK(bb_color(&p,1)==BB_OK);
  CHECK(bb_palette(&p,0)[0]==bb_palettes[s][0][0][0]); CHECK(memcmp(bb_palette(&p,0),bb_palettes[s][0][0],16*sizeof(uint16_t))!=0);
  unsigned stats[BB_STATS];for(unsigned i=0;i<BB_STATS;i++)stats[i]=bb_stat(&p,i);CHECK(bb_color(&p,0)==BB_OK);for(unsigned i=0;i<BB_STATS;i++)CHECK(stats[i]==bb_stat(&p,i));
  CHECK(bb_equip_item(&p,BB_STANCE_BAND)==BB_LOCKED);bb_unlock_item(&p,BB_STANCE_BAND);CHECK(bb_equip_item(&p,BB_STANCE_BAND)==BB_OK);
  CHECK(bb_save(&p,bytes)==BB_OK);CHECK(bb_load(&q,bytes)==BB_OK);CHECK(bb_save(&q,bytes2)==BB_OK);CHECK(!memcmp(bytes,bytes2,sizeof bytes));bytes[22]^=1;CHECK(bb_load(&q,bytes)==BB_INVALID);
 }
}
static void test_tides(void){
 BBPartner a,d;BBFighter fa,fd;BBResult r;bb_init(&a,8,1,BB_TIDEROOK);bb_init(&d,8,2,BB_SOLRAITH);
 bb_level(&a,20);bb_level(&d,20);hp(&a);hp(&d);
 bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&d);uint32_t rng=roll_for(70,0);
 r=bb_attack(&fa,&fd,1,&rng);CHECK((r.events&(BB_EVENT_WAVE|BB_EVENT_MISS))==(BB_EVENT_WAVE|BB_EVENT_MISS));CHECK(!fa.wave&&!r.damage);
 rng=roll_for(100,1);r=bb_attack(&fa,&fd,1,&rng);CHECK(r.damage>0); /* Force is neutral against Void */
 bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&d);rng=roll_for(70,1);r=bb_attack(&fa,&fd,1,&rng);CHECK(r.damage>0&&(r.events&BB_EVENT_WAVE)); /* first hit forces matchup */
 bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&d);rng=roll_for(100,1);r=bb_attack(&fa,&fd,3,&rng);CHECK(fa.wave&&r.events&BB_EVENT_GUARD);
 BBPartner defender;bb_init(&defender,9,3,BB_TIDEROOK);bb_level(&defender,20);CHECK(bb_mod(&defender,1)==BB_OK);CHECK(bb_type(&defender,0)==BB_AFF_AQUA&&bb_type(&defender,1)==BB_NONE);
 for(unsigned i=0;i<BB_STATS;i++){unsigned v=bb_stat(&defender,i);bb_mod(&defender,0);CHECK(v==bb_stat(&defender,i));bb_mod(&defender,1);}
 give(&a,17,0);hp(&a);hp(&defender);bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&defender);
 rng=roll_for(63,1);r=bb_attack(&fa,&fd,17,&rng);CHECK((r.events&BB_EVENT_BARRIER)&&!fd.barrier&&r.hits==2&&r.damage>0);
 bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&defender);rng=roll_for(63,0);r=bb_attack(&fa,&fd,17,&rng);CHECK((r.events&BB_EVENT_MISS)&&fd.barrier);
}
static void test_npcs(void){
 for(unsigned seed=1;seed<=30;seed++){BBCampaign c,d;uint8_t a[BB_CAMPAIGN_SAVE_BYTES],b[BB_CAMPAIGN_SAVE_BYTES];
 bb_campaign_init(&c,seed,seed%6);CHECK(c.rival.species!=c.player.species);CHECK(c.friend_partner.species!=c.rival.species);
 unsigned rival=c.rival.species,friend=c.friend_partner.species;bb_campaign_checkpoint(&c,4);CHECK(c.rival.species==rival&&c.friend_partner.species==friend);CHECK(c.rival.level==17&&c.friend_partner.level==17);CHECK(c.rival.mod_unlocked);
 CHECK(bb_campaign_save(&c,a)==BB_OK);CHECK(bb_campaign_load(&d,a)==BB_OK);bb_campaign_checkpoint(&c,7);bb_campaign_checkpoint(&d,7);CHECK(bb_campaign_save(&c,a)==BB_OK);CHECK(bb_campaign_save(&d,b)==BB_OK);CHECK(!memcmp(a,b,sizeof a));bb_campaign_checkpoint(&d,7);CHECK(bb_campaign_save(&d,b)==BB_OK);CHECK(!memcmp(a,b,sizeof a));}
}
static void test_battle(void){
 for(unsigned i=0;i<6;i++){
 BBCampaign c;bb_campaign_init(&c,0x1234,i);BBPartner e1,e2;bb_init(&e1,4,10,(i+1)%6);bb_init(&e2,4,11,(i+2)%6);bb_level(&c.player,15);bb_level(&c.friend_partner,15);hp(&c.player);hp(&c.friend_partner);
 BBBattle battle;CHECK(bb_battle_init(&battle,&c.player,&c.friend_partner,&e1,&e2)==BB_OK);
 uint32_t r=9823;int result=0;unsigned turns=0;while(!result&&turns++<40){unsigned t=battle.side[1][0].hp?0:1;unsigned slot=bb_ai_move(&battle.side[0][0],&battle.side[1][t]);result=bb_battle_turn(&battle,slot,t,&r);}
 CHECK(result==1);CHECK(c.player.hp==battle.side[0][0].hp);CHECK(c.friend_partner.hp==battle.side[0][1].hp);
 }
}
static void test_campaign_encounters(void){
 for(unsigned starter=0;starter<6;starter++){
  BBCampaign c;bb_campaign_init(&c,0x70+starter,starter);BBEncounter e;CHECK(bb_campaign_begin(&c,&e,1)==BB_INVALID);CHECK(bb_campaign_begin(&c,&e,0)==BB_OK);CHECK(e.enemies[0].species!=starter);CHECK(e.battle.count[0]==1);CHECK(bb_campaign_finish(&c,&e)==BB_PENDING);
  /* Exercise the reward boundary independently of the combat AI balance. */
  e.battle.side[1][0].hp=0;CHECK(bb_campaign_finish(&c,&e)==BB_OK);CHECK(c.checkpoint==1&&c.player.bond==13);CHECK(bb_campaign_finish(&c,&e)==BB_INVALID);
  CHECK(bb_campaign_begin(&c,&e,1)==BB_OK);CHECK(e.enemies[0].identity==c.rival.identity);
  e.battle.side[0][0].hp=0;CHECK(bb_campaign_finish(&c,&e)==BB_LOCKED);CHECK(c.checkpoint==1&&c.player.bond==13&&c.player.hp>0);
  CHECK(bb_campaign_begin(&c,&e,1)==BB_OK);e.battle.side[1][0].hp=0;CHECK(bb_campaign_finish(&c,&e)==BB_OK);
  CHECK(bb_campaign_begin(&c,&e,2)==BB_OK);CHECK(e.battle.count[0]==2&&e.battle.count[1]==2);CHECK(e.allied_copy.identity==c.friend_partner.identity);
  e.battle.side[1][0].hp=0;e.battle.side[1][1].hp=0;CHECK(bb_campaign_finish(&c,&e)==BB_OK);CHECK(c.checkpoint==3&&c.player.bond==39);
  unsigned startbond=c.player.bond,cp=c.checkpoint;
  while(c.player.level<bb_practice_cap(&c)){CHECK(bb_practice_begin(&c,&e)==BB_OK);e.battle.side[1][0].hp=0;CHECK(bb_campaign_finish(&c,&e)==BB_OK);CHECK(c.player.bond==startbond&&c.checkpoint==cp);}
  CHECK(bb_practice_begin(&c,&e)==BB_LOCKED);
  uint8_t data[BB_CAMPAIGN_SAVE_BYTES];BBCampaign d;CHECK(bb_campaign_save(&c,data)==BB_OK);CHECK(bb_campaign_load(&d,data)==BB_OK);CHECK(d.checkpoint==3&&d.friend_partner.identity==c.friend_partner.identity);
 }
}
static void test_affinities(void){
 const unsigned expected[8][8]={
  {16,0,16,24,16,16,16,16},{24,16,12,16,16,16,16,16},
  {16,24,16,16,12,16,16,16},{12,16,16,16,16,24,16,16},
  {16,16,24,16,24,12,16,16},{16,16,16,12,24,16,16,16},
  {16,16,16,16,16,16,16,24},{16,16,16,16,16,16,24,16}
 };
 for(unsigned a=1;a<BB_TYPES;a++)for(unsigned d=1;d<BB_TYPES;d++){
  CHECK(bb_affinity_effect(a,d,BB_NONE)==expected[a-1][d-1]);
  CHECK(bb_affinity_effect(a,d,d)==expected[a-1][d-1]);
  for(unsigned e=1;e<BB_TYPES;e++)if(e!=d)CHECK(bb_affinity_effect(a,d,e)==expected[a-1][d-1]*expected[a-1][e-1]/16);
 }
 BBPartner a,d;BBFighter fa,fd;
 bb_init(&a,1,1,BB_CINDERVEX);bb_init(&d,1,2,BB_TIDEROOK);bb_fighter_init(&fa,&a);bb_fighter_init(&fd,&d);
 CHECK(bb_move_effectiveness(&fa,&fd,12)==0);uint32_t rng=roll_for(95,1);CHECK(bb_attack(&fa,&fd,12,&rng).damage==0);
 CHECK(bb_move_effectiveness(&fa,&fd,1)==16);rng=roll_for(100,1);CHECK(bb_attack(&fa,&fd,1,&rng).damage>0);
 CHECK(bb_move_effectiveness(&fd,&fa,8)==24);CHECK(bb_move_effectiveness(&fd,&fa,3)==16);
 for(unsigned s=0;s<BB_SPECIES_COUNT;s++){BBPartner p;bb_init(&p,1,1,s);bb_level(&p,20);for(unsigned mod=0;mod<=1;mod++){CHECK(bb_mod(&p,mod)==BB_OK);CHECK(bb_type(&p,0)>0&&bb_type(&p,0)<BB_TYPES);CHECK(bb_type(&p,1)<BB_TYPES&&bb_type(&p,0)!=bb_type(&p,1));}}
 for(unsigned m=1;m<BB_MOVE_COUNT;m++)CHECK(bb_moves[m].type>0&&bb_moves[m].type<BB_TYPES);
}
int main(void){test_affinities();test_partner();test_tides();test_npcs();test_battle();test_campaign_encounters();printf("PASS: %u assertions across all six partners, save/reload, deterministic offers, bond/training, Tidal Wave/Barrier and 2v2.\n",count);return 0;}
