#include "relay_draw.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t frame[240*160], sprites[BB_SPECIES_COUNT*4*2048];
static uint16_t palette[256];
static void draw(BBRelay *r){relay_draw(r,frame,palette,sprites,1);}
int main(void){
 FILE *f=fopen("bondbound/native/sprites.bin","rb");assert(f&&fread(sprites,1,sizeof sprites,f)==sizeof sprites);fclose(f);
 for(unsigned seed=1;seed<=64;seed++)for(unsigned starter=0;starter<BB_SPECIES_COUNT;starter++){
  BBRelay r;uint8_t save[132]={0};relay_open(&r,save,seed);assert(r.screen==R_CHOOSE);draw(&r);
  for(unsigned i=0;i<starter;i++)relay_input(&r,R_DOWN);
  relay_input(&r,R_A);assert(r.c.player.species==starter&&r.c.player.hp>0);
  assert(relay_store(&r,save)==BB_OK);relay_open(&r,save,seed);assert(r.screen==R_HUB);
  for(unsigned i=1;i<8;i++){r.cursor=i;relay_input(&r,R_A);draw(&r);if(r.screen==R_EXIT)break;relay_input(&r,R_B);}
  relay_open(&r,save,seed);r.cursor=0;relay_input(&r,R_A);assert(r.screen==R_BRIEF);draw(&r);relay_input(&r,R_A);assert(r.screen==R_BATTLE);draw(&r);
  assert(r.e.enemies[0].species!=starter&&r.e.battle.side[0][0].hp);
  for(unsigned side=0;side<2;side++){int damage=0;for(unsigned move=0;move<4;move++){BBFighter a=r.e.battle.side[side][0],d=r.e.battle.side[1-side][0];BBPartner ap=*a.partner,dp=*d.partner;a.partner=&ap;d.partner=&dp;uint32_t rng=seed;for(unsigned n=0;n<20;n++){d.hp=d.max_hp;a.hp=a.max_hp;BBResult result=bb_attack(&a,&d,ap.moves[move],&rng);if(result.damage)damage=1;}}assert(damage);}
  relay_input(&r,R_B);assert(r.screen==R_HUB);assert(r.c.checkpoint==0);
  save[131]^=1;relay_open(&r,save,seed);assert(r.screen==R_ERROR);draw(&r);
 }
 puts("PASS: 384 starter seed combinations, native menu drawing, saves, trial coverage and retreat.");
}
