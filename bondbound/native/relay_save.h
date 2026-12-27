#ifndef BB_NATIVE_RELAY_SAVE_H
#define BB_NATIVE_RELAY_SAVE_H
#include "../core/bb.h"
/* Deterministically reconstruct NPC builds from the campaign seed/checkpoint.
 * Store the actual player's complete versioned record; never use old PC slots.
 * This format is separate from the full portable campaign serialization. */
#define BB_NATIVE_SAVE_SIZE 132
int bb_native_save(const BBCampaign *campaign,uint8_t out[BB_NATIVE_SAVE_SIZE]);
int bb_native_load(BBCampaign *campaign,const uint8_t in[BB_NATIVE_SAVE_SIZE]);
#endif
