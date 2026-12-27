#include "field.h"
#include "../native/relay.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
 for(unsigned species=0;species<BB_SPECIES_COUNT;species++)for(unsigned seed=1;seed<=32;seed++){
  BBCampaign c,d;BBRelay r;uint8_t save[BB_NATIVE_SAVE_SIZE];bb_campaign_init(&c,seed,species);
  unsigned available=0;
  for(unsigned n=0;n<BB_FIELD_NODES;n++){
   unsigned old=c.player.bond;unsigned result=bb_field_claim(&c,n);
   if(result==BB_FIELD_NEW){available++;assert(c.player.bond==old+bb_field_nodes[n].bond);assert(bb_field_claim(&c,n)==BB_FIELD_REPEAT);assert(c.player.bond==old+bb_field_nodes[n].bond);}
   else assert(result==BB_FIELD_UNAVAILABLE&&c.player.bond==old);
  }
  assert(available==2&&c.player.bond==7);
  assert(bb_native_save(&c,save)==BB_OK);assert(bb_native_load(&d,save)==BB_OK);assert(d.player.bond_events==c.player.bond_events);
  for(unsigned cp=0;cp<=BB_ENCOUNTER_COUNT;cp++){
   bb_campaign_checkpoint(&c,cp);bb_level(&c.player,5+cp*4);assert(bb_native_save(&c,save)==BB_OK);
   relay_open_at(&r,save,seed,R_SITE_SERVICE);assert(r.screen==R_HUB);relay_input(&r,R_A);assert(r.screen==R_HUB);
   for(unsigned site=0;site<BB_ENCOUNTER_COUNT;site++){
    relay_open_at(&r,save,seed,site);
    if(cp==site){assert(r.screen==R_BRIEF);relay_input(&r,R_A);assert(r.screen==R_BATTLE&&r.e.index==cp);assert(r.e.battle.side[0][0].hp);}
    else {assert(r.screen==R_HUB);relay_input(&r,R_A);assert(r.screen==R_HUB);}
   }
  }
 }
 puts("PASS: 192 seeded partners, 1728 saved checkpoints, 13824 site locks, equal field opportunities, one-time rewards, persistent access.");
}
