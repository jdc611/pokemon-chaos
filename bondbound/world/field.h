#ifndef BB_FIELD_H
#define BB_FIELD_H
#include "../core/bb.h"
enum { BB_FIELD_LIFT, BB_FIELD_BREAK, BB_FIELD_PHASE, BB_FIELD_SWIM, BB_FIELD_CHARGE, BB_FIELD_HEAT, BB_FIELD_COUNT };
enum { BB_FIELD_FIRST=16, BB_FIELD_NODES=12 };
enum { BB_FIELD_NEW=1, BB_FIELD_REPEAT=2, BB_FIELD_UNAVAILABLE=0 };
typedef struct {uint8_t skill,item,bond;} BBFieldNode;
extern const BBFieldNode bb_field_nodes[BB_FIELD_NODES];
extern const char *const bb_field_names[BB_FIELD_COUNT];
uint32_t bb_field_skills(const BBPartner *p);
unsigned bb_field_claim(BBCampaign *c,unsigned node);
#endif
