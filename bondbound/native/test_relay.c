#include "relay_save.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 for(unsigned s=0;s<BB_SPECIES_COUNT;s++)for(unsigned seed=1;seed<=64;seed++)for(unsigned cp=0;cp<=8;cp++){
  BBCampaign a,b;uint8_t small[BB_NATIVE_SAVE_SIZE],full1[BB_CAMPAIGN_SAVE_BYTES],full2[BB_CAMPAIGN_SAVE_BYTES];
  bb_campaign_init(&a,seed,s);bb_campaign_checkpoint(&a,cp);bb_level(&a.player,5+cp*4);bb_award_bond(&a.player,1,cp*13);
  assert(bb_native_save(&a,small)==BB_OK);assert(bb_native_load(&b,small)==BB_OK);
  assert(bb_campaign_save(&a,full1)==BB_OK);assert(bb_campaign_save(&b,full2)==BB_OK);assert(!memcmp(full1,full2,sizeof full1));
  small[131]^=1;assert(bb_native_load(&b,small)==BB_INVALID);
 }
 puts("PASS: 3456 compact native saves reproduce full persistent campaign state; corruption rejected.");
}
