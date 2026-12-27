/* Original Bondbound game systems, hosted by the native Greywake map. */
#include "global.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "gpu_regs.h"
#include "dma3.h"
#include "random.h"
#include "event_data.h"
#include "constants/vars.h"
#include "../bondbound/core/bb.c"
#include "../bondbound/core/bb_palettes.c"
#include "../bondbound/native/relay_save.c"
#include "../bondbound/native/relay.c"
#include "../bondbound/native/relay_draw.c"
#include "../bondbound/world/field.c"

static const u8 sBondSprites[] = INCBIN_U8("bondbound/native/sprites.bin");
static EWRAM_DATA BBRelay sRelay = {0};
static EWRAM_DATA u16 sBondPalette[256] = {0};
static EWRAM_DATA u8 *sBondFrame = NULL;
static EWRAM_DATA u16 sBondTick = 0;
static EWRAM_DATA u8 sBondPage = 0;
static EWRAM_DATA volatile bool8 sBondReady = FALSE;
static EWRAM_DATA MainCallback sOldCallback1 = NULL;

static void BondVBlank(void)
{
    if (sBondReady)
    {
        /* DMA to the hidden mode-4 page, then flip at VBlank. */
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        sBondPage ^= 1;
        dma[2] = 0;
        dma[0] = (u32)sBondFrame;
        dma[1] = 0x06000000 + sBondPage * 0xA000;
        dma[2] = 0x84000000 | (240 * 160 / 4);
        dma[2] = 0;
        dma[0] = (u32)sBondPalette;
        dma[1] = 0x05000000;
        dma[2] = 0x84000000 | 128;
        SetGpuReg(REG_OFFSET_DISPCNT, 0x0404 | (sBondPage << 4));
        sBondReady = FALSE;
    }
}

static void BondMain(void)
{
    unsigned keys = gMain.newKeys;
    if (keys)
        relay_input(&sRelay, keys);
    if (relay_store(&sRelay, gSaveBlock1Ptr->bondboundRelaySave) == BB_OK)
        VarSet(VAR_CHIMERA_STORY, sRelay.c.checkpoint ? 2 : 1);
    if (sRelay.screen == R_EXIT)
    {
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        *(volatile u16 *)0x04000000 = 0x0080;
        Free(sBondFrame);
        sBondFrame = NULL;
        gMain.callback1 = sOldCallback1;
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        return;
    }
    if (!sBondReady && (keys || !(sBondTick % 16)))
    {
        relay_draw(&sRelay, sBondFrame, sBondPalette, sBondSprites, sBondTick / 16);
        sBondReady = TRUE;
    }
    sBondTick++;
}

static void BondboundOpenAt(unsigned site)
{
    sBondFrame = Alloc(240 * 160);
    if (sBondFrame == NULL)
    {
        // Return through the same script-continuation path if the heap is full.
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        return;
    }
    sOldCallback1 = gMain.callback1;
    gMain.callback1 = NULL;
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    ClearDma3Requests();
    SetGpuReg(REG_OFFSET_DISPCNT, 0x0080);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    *(volatile u16 *)0x04000000 = 0x0080;
    *(volatile u16 *)0x04000020 = 0x100;
    *(volatile u16 *)0x04000022 = 0;
    *(volatile u16 *)0x04000024 = 0;
    *(volatile u16 *)0x04000026 = 0x100;
    *(volatile u32 *)0x04000028 = 0;
    *(volatile u32 *)0x0400002C = 0;
    sBondPage = 0;
    sBondTick = 1;
    relay_open_at(&sRelay, gSaveBlock1Ptr->bondboundRelaySave, Random32(), site);
    relay_draw(&sRelay, sBondFrame, sBondPalette, sBondSprites, 0);
    sBondReady = TRUE;
    SetVBlankCallback(BondVBlank);
    SetMainCallback2(BondMain);
}

/* Original field scripts use a validated save record, not old party data. */
void BondboundOpenRelay(void) { BondboundOpenAt(R_SITE_SERVICE); }
void BondboundOpenStory(void) { BondboundOpenAt(gSpecialVar_0x8004); }
u16 BondboundCheckpoint(void)
{
    BBCampaign c;
    if (bb_native_load(&c, gSaveBlock1Ptr->bondboundRelaySave) != BB_OK)
        return 0;
    return c.checkpoint + 1;
}
u16 BondboundFieldAction(void)
{
    BBCampaign c;
    if (bb_native_load(&c, gSaveBlock1Ptr->bondboundRelaySave) != BB_OK)
        return BB_FIELD_UNAVAILABLE;
    unsigned result = bb_field_claim(&c, gSpecialVar_0x8004);
    if (result == BB_FIELD_NEW && bb_native_save(&c, gSaveBlock1Ptr->bondboundRelaySave) != BB_OK)
        return BB_FIELD_UNAVAILABLE;
    return result;
}
u16 BondboundFieldCheck(void)
{
    BBCampaign c;
    unsigned node = gSpecialVar_0x8004;
    if (node >= BB_FIELD_NODES || bb_native_load(&c, gSaveBlock1Ptr->bondboundRelaySave) != BB_OK)
        return 0;
    return !!(bb_field_skills(&c.player) & (1u << bb_field_nodes[node].skill));
}
