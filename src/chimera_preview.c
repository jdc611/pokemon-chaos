#include "global.h"

// Original Chimera artwork, packed as count/color RGB555 pairs.
// Runs before the story engine initializes video, audio or save data.
static const u16 sFrame0[] = INCBIN_U16("chimera_art/test/frame0.rle");
static const u16 sFrame1[] = INCBIN_U16("chimera_art/test/frame1.rle");
static const u16 sFrame2[] = INCBIN_U16("chimera_art/test/frame2.rle");
static const u16 sFrame3[] = INCBIN_U16("chimera_art/test/frame3.rle");
static const u16 sFrame4[] = INCBIN_U16("chimera_art/test/frame4.rle");
static const u16 sFrame5[] = INCBIN_U16("chimera_art/test/frame5.rle");
static const u16 sFrame6[] = INCBIN_U16("chimera_art/test/frame6.rle");
static const u16 sFrame7[] = INCBIN_U16("chimera_art/test/frame7.rle");
static const u16 sFrame8[] = INCBIN_U16("chimera_art/test/frame8.rle");
static const u16 sFrame9[] = INCBIN_U16("chimera_art/test/frame9.rle");
static const u16 sFrame10[] = INCBIN_U16("chimera_art/test/frame10.rle");
static const u16 sFrame11[] = INCBIN_U16("chimera_art/test/frame11.rle");
static const u16 *const sFrames[] = {sFrame0, sFrame1, sFrame2, sFrame3, sFrame4, sFrame5, sFrame6, sFrame7, sFrame8, sFrame9, sFrame10, sFrame11};

void ChimeraPreview(void);

static void DrawPreview(u16 page)
{
    volatile u16 *const disp = (volatile u16 *)0x04000000;
    volatile u16 *dst = (volatile u16 *)0x06000000;
    const u16 *src = sFrames[page];
    u32 remaining = 240 * 160;
    *disp = 0x0080;
    while (remaining)
    {
        u16 count = *src++;
        u16 color = *src++;
        if (count == 0 || count > remaining)
            break;
        remaining -= count;
        while (count--)
            *dst++ = color;
    }
    *disp = 0x0403;
}

void ChimeraPreview(void)
{
    volatile u16 *const keys = (volatile u16 *)0x04000130;
    volatile u16 *const disp = (volatile u16 *)0x04000000;
    u16 page = 0;
    u16 pressed;
    DrawPreview(page);
    for (;;)
    {
        while ((~*keys & 0x000F) != 0) {}
        do { pressed = ~*keys & 0x000F; } while (!pressed);
        if (pressed & 8)
        {
            while ((~*keys & 0x000F) != 0) {}
            *disp = 0x0080;
            return;
        }
        if (pressed & 1)
            page ^= 1;
        else if (pressed & 2)
            page ^= 2;
        else if (pressed & 4)
            page = (page + 4) % 12;
        DrawPreview(page);
    }
}

