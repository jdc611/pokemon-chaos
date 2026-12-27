#include "field.h"
/* Capabilities are separate from species and typing. Any new partner can inherit
 * one or more capabilities without changing maps or event scripts. */
static const uint32_t capabilities[BB_SPECIES_COUNT][2]={
 [BB_MORFEX]={1u<<BB_FIELD_LIFT,1u<<BB_FIELD_LIFT},
 [BB_URSAROK]={1u<<BB_FIELD_BREAK,1u<<BB_FIELD_BREAK},
 [BB_SOLRAITH]={1u<<BB_FIELD_PHASE,1u<<BB_FIELD_PHASE},
 [BB_TIDEROOK]={1u<<BB_FIELD_SWIM,1u<<BB_FIELD_SWIM},
 [BB_VEYRION]={1u<<BB_FIELD_CHARGE,1u<<BB_FIELD_CHARGE},
 [BB_CINDERVEX]={1u<<BB_FIELD_HEAT,1u<<BB_FIELD_HEAT},
};
const char *const bb_field_names[BB_FIELD_COUNT]={"Magnetic lift","Rubble break","Spirit passage","Current ride","Circuit charge","Heat seal"};
const BBFieldNode bb_field_nodes[BB_FIELD_NODES]={
 {BB_FIELD_LIFT,0,3},{BB_FIELD_BREAK,0,3},{BB_FIELD_PHASE,0,3},
 {BB_FIELD_SWIM,0,3},{BB_FIELD_CHARGE,0,3},{BB_FIELD_HEAT,0,3},
 {BB_FIELD_LIFT,BB_GUARD_CLASP,4},{BB_FIELD_BREAK,BB_STANCE_BAND,4},
 {BB_FIELD_PHASE,BB_FOCUS_LENS,4},{BB_FIELD_SWIM,BB_GUARD_CLASP,4},
 {BB_FIELD_CHARGE,BB_MOMENTUM_CHARM,4},{BB_FIELD_HEAT,BB_STANCE_BAND,4},
};
uint32_t bb_field_skills(const BBPartner *p){if(!p||p->species>=BB_SPECIES_COUNT)return 0;return capabilities[p->species][!!p->mod_on];}
unsigned bb_field_claim(BBCampaign *c,unsigned node){
 if(!c||node>=BB_FIELD_NODES)return BB_FIELD_UNAVAILABLE;
 const BBFieldNode *n=&bb_field_nodes[node];
 if(!(bb_field_skills(&c->player)&(1u<<n->skill)))return BB_FIELD_UNAVAILABLE;
 unsigned event=BB_FIELD_FIRST+node;
 if(c->player.bond_events&(1ull<<event))return BB_FIELD_REPEAT;
 bb_award_bond(&c->player,event,n->bond);
 if(n->item)bb_unlock_item(&c->player,n->item);
 return BB_FIELD_NEW;
}
