#ifndef BB_RELAY_H
#define BB_RELAY_H
#include "relay_save.h"
enum {R_A=1,R_B=2,R_SELECT=4,R_START=8,R_RIGHT=16,R_LEFT=32,R_UP=64,R_DOWN=128,R_R=256,R_L=512};
enum {R_CHOOSE,R_HUB,R_BUILD,R_DRAFT,R_SLOT,R_LIBRARY,R_INST,R_ITEMS,R_BRIEF,R_BATTLE,R_RESULT,R_ERROR,R_EXIT};
enum { R_SITE_SERVICE=254,R_SITE_ANY=255 };
typedef struct { BBCampaign c; BBEncounter e; uint32_t rng; unsigned screen,cursor,target,choice,source; unsigned dirty,site; const char *notice; } BBRelay;
void relay_open(BBRelay *r,const uint8_t save[BB_NATIVE_SAVE_SIZE],uint32_t seed);
void relay_open_at(BBRelay *r,const uint8_t save[BB_NATIVE_SAVE_SIZE],uint32_t seed,unsigned site);
void relay_input(BBRelay *r,unsigned keys);
int relay_store(BBRelay *r,uint8_t save[BB_NATIVE_SAVE_SIZE]);
extern const char *const relay_chapters[8];
extern const char *const relay_story[8];
extern const char *const relay_instincts[BB_INST_COUNT];
extern const char *const relay_items[BB_ITEM_COUNT];
#endif
