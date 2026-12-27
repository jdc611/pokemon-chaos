#ifndef BB_CORE_H
#define BB_CORE_H
#include <stdint.h>
#include <stddef.h>
enum { BB_HP, BB_ATK, BB_DEF, BB_SPA, BB_SPD, BB_SPE, BB_STATS };
enum { BB_MORFEX, BB_URSAROK, BB_SOLRAITH, BB_TIDEROOK, BB_VEYRION, BB_CINDERVEX, BB_SPECIES_COUNT };
enum { BB_NONE, BB_AFF_FLAME, BB_AFF_AQUA, BB_AFF_SURGE, BB_AFF_ALLOY, BB_AFF_FORCE, BB_AFF_MIND, BB_AFF_RADIANCE, BB_AFF_VOID, BB_TYPES };
enum { BB_PHYSICAL, BB_SPECIAL, BB_STATUS };
enum { BB_CONTACT=1, BB_SLASH=2, BB_PUNCH=4, BB_BITE=8, BB_PROJECTILE=16, BB_SOUND=32, BB_HEAL=64, BB_GUARD=128, BB_PRIORITY=256, BB_MULTI=512, BB_SLOW=1024, BB_RECOIL=2048 };
enum { BB_ABILITY_NONE, BB_BULWARK, BB_EDGE, BB_INSTINCT, BB_VENOM, BB_SPECTRAL, BB_RADIANCE, BB_TIDAL_WAVE, BB_TIDAL_BARRIER, BB_STORM, BB_OVERCHARGE, BB_EMBER, BB_CANNON };
enum { BB_INST_NONE, BB_COUNTERSTEP, BB_RESOLVE, BB_FOLLOW_THROUGH, BB_FOCUSED_GUARD, BB_STEADY_HAND, BB_INST_COUNT };
enum { BB_ITEM_NONE, BB_STANCE_BAND, BB_FOCUS_LENS, BB_GUARD_CLASP, BB_MOMENTUM_CHARM, BB_ITEM_COUNT };
enum { BB_OK, BB_INVALID, BB_LOCKED, BB_PENDING, BB_FULL };
enum { BB_EVENT_WAVE=1, BB_EVENT_BARRIER=2, BB_EVENT_MISS=4, BB_EVENT_GUARD=8, BB_EVENT_FAINT=16, BB_EVENT_HEAL=32, BB_EVENT_RESOLVE=64 };
enum { BB_MAX_LEVEL=50, BB_SLOTS=4, BB_MOVE_COUNT=48, BB_SAVE_BYTES=128, BB_CAMPAIGN_SAVE_BYTES=4+1+4+4*BB_SAVE_BYTES+4 };
typedef char BBRosterFitsMoveMask[(BB_SPECIES_COUNT<=64)?1:-1];
typedef char BBMovesFitLearnedMask[(BB_MOVE_COUNT<=64)?1:-1];
typedef struct { const char *name; uint8_t type, category, power, accuracy, min_level, rarity; uint64_t species; uint16_t tags; } BBMove;
typedef struct { const char *name,*mod; uint16_t stats[BB_STATS]; int8_t delta[BB_STATS]; uint8_t type[2],mod_type[2],ability,mod_ability,starter_attack,starter_secondary; } BBSpecies;
typedef struct {
 uint32_t seed,identity; uint64_t learned,bond_events;
 uint16_t xp,hp; int8_t variance[BB_STATS];
 uint8_t species,level,bond,mod_unlocked,mod_on,mod_unlock_level,color_on,
  training[BB_STATS],moves[BB_SLOTS],offer_index,next_move_level,
  instincts_known,instincts[2],instinct_offer_index,item,items_owned;
} BBPartner;
typedef struct { uint8_t move[2]; } BBOffer;
typedef struct {
 BBPartner *partner; uint16_t hp,max_hp; uint8_t wave,barrier,guard,resolve,clasp,last_category,last_move,focus,initiative,slow;
} BBFighter;
typedef struct { uint8_t events,hits; uint16_t damage; } BBResult;
typedef struct { BBFighter side[2][2]; uint8_t count[2],turn; } BBBattle;
typedef struct { BBPartner player, rival, friend_partner, ally; uint32_t seed; uint8_t checkpoint; } BBCampaign;
enum { BB_ENCOUNTER_COUNT=8 };
typedef struct { BBBattle battle; BBPartner allied_copy, enemies[2]; unsigned index; uint8_t finished; } BBEncounter;
extern const BBSpecies bb_species[BB_SPECIES_COUNT];
extern const BBMove bb_moves[BB_MOVE_COUNT];
extern const uint16_t bb_palettes[BB_SPECIES_COUNT][4][2][16];
const uint16_t *bb_palette(const BBPartner *p,int back);
uint32_t bb_random(uint32_t *state);
int bb_init(BBPartner *p,uint32_t seed,uint32_t identity,uint8_t species);
uint16_t bb_stat(const BBPartner *p,unsigned stat);
uint8_t bb_ability(const BBPartner *p);
uint8_t bb_type(const BBPartner *p,unsigned slot);
const char *bb_affinity_name(unsigned affinity);
/* Multipliers in sixteenths: 16 is neutral, 24 is strong. */
unsigned bb_affinity_effect(unsigned attack,unsigned defender1,unsigned defender2);
unsigned bb_move_effectiveness(const BBFighter *a,const BBFighter *d,unsigned move);
unsigned bb_training_left(const BBPartner *p);
int bb_train(BBPartner *p,unsigned stat,int delta);
int bb_mod(BBPartner *p,int on);
int bb_color(BBPartner *p,int on);
void bb_award_bond(BBPartner *p,unsigned event,unsigned amount);
void bb_level(BBPartner *p,unsigned level);
void bb_xp(BBPartner *p,unsigned amount);
int bb_move_offer(const BBPartner *p,BBOffer *offer);
int bb_learn(BBPartner *p,unsigned choice,unsigned slot);
int bb_equip_move(BBPartner *p,unsigned move,unsigned slot);
int bb_instinct_offer(const BBPartner *p,BBOffer *offer);
int bb_learn_instinct(BBPartner *p,unsigned choice);
int bb_equip_instinct(BBPartner *p,unsigned instinct,unsigned slot);
void bb_unlock_item(BBPartner *p,unsigned item);
int bb_equip_item(BBPartner *p,unsigned item);
int bb_save(const BBPartner *p,uint8_t out[BB_SAVE_BYTES]);
int bb_load(BBPartner *p,const uint8_t in[BB_SAVE_BYTES]);
int bb_campaign_save(const BBCampaign *c,uint8_t out[BB_CAMPAIGN_SAVE_BYTES]);
int bb_campaign_load(BBCampaign *c,const uint8_t in[BB_CAMPAIGN_SAVE_BYTES]);
void bb_fighter_init(BBFighter *f,BBPartner *p);
BBResult bb_attack(BBFighter *a,BBFighter *d,unsigned move,uint32_t *rng);
unsigned bb_ai_move(const BBFighter *a,const BBFighter *d);
int bb_battle_init(BBBattle *b,BBPartner *player,BBPartner *ally,BBPartner *enemy,BBPartner *enemy_ally);
int bb_battle_turn(BBBattle *b,unsigned move_slot,unsigned target,uint32_t *rng);
void bb_campaign_init(BBCampaign *c,uint32_t seed,unsigned starter);
void bb_campaign_checkpoint(BBCampaign *c,unsigned checkpoint);
int bb_campaign_begin(BBCampaign *c, BBEncounter *e,unsigned index);
int bb_campaign_finish(BBCampaign *c,BBEncounter *e);
int bb_practice_begin(BBCampaign *c,BBEncounter *e);
unsigned bb_practice_cap(const BBCampaign *c);
unsigned bb_campaign_battle_party(unsigned index);
#endif
