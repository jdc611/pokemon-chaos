#include "relay_save.h"
int bb_native_save(const BBCampaign *c,uint8_t out[BB_NATIVE_SAVE_SIZE]){
 if(!c||!out||c->checkpoint>BB_ENCOUNTER_COUNT)return BB_INVALID;
 if(bb_save(&c->player,out)!=BB_OK)return BB_INVALID;
 out[128]='R';out[129]='1';out[130]=c->checkpoint;out[131]=c->checkpoint^0xA5;
 return BB_OK;
}
int bb_native_load(BBCampaign *c,const uint8_t in[BB_NATIVE_SAVE_SIZE]){
 BBPartner p;
 if(!c||!in||in[128]!='R'||in[129]!='1'||in[130]>BB_ENCOUNTER_COUNT||in[131]!=(in[130]^0xA5)||bb_load(&p,in)!=BB_OK||p.identity!=1)return BB_INVALID;
 bb_campaign_init(c,p.seed,p.species);bb_campaign_checkpoint(c,in[130]);c->player=p;return BB_OK;
}
